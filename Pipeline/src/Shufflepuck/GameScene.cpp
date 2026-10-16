#include "pch.h"
#include "GameScene.h"
#include "Pablo.h"
#include "MeshUtils.h"
#include <optional>

static void fillRect(cpu_texture* pTexture, int x, int y, int w, int h)
{
	int x1 = std::min(x + w, pTexture->width);
	int y1 = std::min(y + h, pTexture->height);
	for (int py = std::max(y, 0); py < y1; ++py)
	{
		for (int px = std::max(x, 0); px < x1; ++px)
		{
			byte* p = &pTexture->bgra[(py * pTexture->width + px) * 4];
			p[0] = 0;
			p[1] = 0;
			p[2] = 0;
			p[3] = 255;
		}
	}
}

static const int SCORE_MARGIN = 8;
static const int SCORE_HALF_W = 256;
static const float epsilon = 1e-6f;



std::optional<SweepHit> SweepCircleCircle(const MovingCircle& _a, const MovingCircle& _b) {


	XMVECTOR P0; // position de depart de _a - pos de depart de _b
	P0 = XMVectorSubtract(XMLoadFloat2(&_a.lastPos), XMLoadFloat2(&_b.lastPos));

	XMVECTOR D; // deplacement relatif
	{
		XMVECTOR Da; // deplacement A
		XMVECTOR Db; // deplacement B
		Da = XMVectorSubtract(XMLoadFloat2(&_a.newPos), XMLoadFloat2(&_a.lastPos));
		Db = XMVectorSubtract(XMLoadFloat2(&_b.newPos), XMLoadFloat2(&_b.lastPos));

		D = XMVectorSubtract(Da, Db);
	}
	float R = _a.radius + _b.radius; //somme de rayons


	float a = XMVectorGetX(XMVector2LengthSq(D));
	float b = 2.0f * XMVectorGetX(XMVector2Dot(P0, D));
	float c = XMVectorGetX(XMVector2LengthSq(P0)) - R * R;

	if (a < epsilon) return std::nullopt;
	if (c <= 0.0f)   return std::nullopt;

	float delta = b * b - 4.0f * a * c;
	if (delta < 0.0f) return std::nullopt;

	float t = (-b - std::sqrt(delta)) / (2.0f * a);
	if (t < 0.0f || t > 1.0f) return std::nullopt;

	
	XMVECTOR BtoA = XMVectorMultiplyAdd(D, XMVectorReplicate(t), P0);
	XMVECTOR n = XMVector2Normalize(XMVectorNegate(BtoA));

	SweepHit hit;
	hit.t = t;
	XMStoreFloat2(&hit.normal, n); 
	return hit;

}

void GameScene::score(bool _positif) {

	m_puck.entity->transform.pos = { 0, 0.7f, 0.f };
	m_puck.dir = {0, 0 };

	//confetie/particule
	


	setEnemy<Pablo>();
	m_playershuffle->transform.pos = { 0, 0.7f, -1.f };

}

void GameScene::OnStart()
{


	//Font
	m_font.Create(cpuDevice.GetHeight() <= 512 ? 14 : 28);


	m_meshs["RedCube"].CreateCube(0.5f, CPU_RED);
	m_meshs["BlueCube"].CreateCube(0.5f, CPU_BLUE);
	m_meshs["WhiteCube"].CreateCube(0.5f, CPU_WHITE);
	m_meshs["WhiteCylinder"].CreateCylinder(0.1f, m_shuffleRadius, 32, true, true, CPU_WHITE);
	m_meshs["GreenCylinder"].CreateCylinder(0.1f, 0.2f, 32, true, true, CPU_GREEN);


	float TableSizeX = 4.5f;
	float TableSizeZ = 7.5f;
	createRoundedBox(m_meshs["Table"], TableSizeX, 0.5f, TableSizeZ, m_tableCornerRadius, 8, CPU_WHITE);

	cpu_entity* table = cpuEngine.CreateEntity();
	table->pMesh = &m_meshs["Table"];

	m_tableTexture = new cpu_texture();
	m_tableTexture->Load("../../assets/table.png");

	m_tableMaterial.pTexture = m_tableTexture;
	table->pMaterial = &m_tableMaterial;

	//scale de la table +-
	m_min = { -TableSizeX, -TableSizeZ };
	m_max = { TableSizeX, TableSizeZ };



	m_scorePanel = cpuEngine.CreateEntity();
	m_scorePanel->pMesh = &m_meshs["WhiteCube"];

	m_scorePanel->transform.sca.x = 1.f;
	m_scorePanel->transform.sca.y = 2.5f;
	m_scorePanel->transform.sca.z = 4.5f;

	m_scorePanel->transform.pos.x = -7.f;
	m_scorePanel->transform.pos.y = 1.75f;
	m_scorePanel->transform.SetYPR(0.4f, 0, 0.3f);
	
	cpu_entity* outScorePanel = cpuEngine.CreateEntity();
	outScorePanel->pMesh = &m_meshs["WhiteCube"];

	outScorePanel->transform.sca.x = 1.f;
	outScorePanel->transform.sca.y = m_scorePanel->transform.sca.y + 0.1f;
	outScorePanel->transform.sca.z = m_scorePanel->transform.sca.z + 0.1f;

	outScorePanel->transform.pos.x = m_scorePanel->transform.pos.x - 0.1f;
	outScorePanel->transform.pos.y = m_scorePanel->transform.pos.y;
	outScorePanel->transform.SetYPR(0.4f, 0, 0.3f);

	
	cpu_light* light= new cpu_light();
	light->ambient = 0.5f;
	cpuDevice.SetLight(light);
	m_playershuffle = cpuEngine.CreateEntity();
	m_playershuffle->pMesh = &m_meshs["WhiteCylinder"];
	m_playershuffle->transform.pos.y = 0.7f;

	m_puck.entity = cpuEngine.CreateEntity();
	m_puck.entity->pMesh = &m_meshs["GreenCylinder"];
	m_puck.entity->transform.pos.y = 0.7f;
	m_puck.entity->transform.pos.z = -1.f;
	m_puck.setMinMax(m_min, m_max, m_tableCornerRadius);

	//Camera
	cpuEngine.GetCamera()->transform.pos.x = 0.0f;
	cpuEngine.GetCamera()->transform.pos.y = 12.2f;
	cpuEngine.GetCamera()->transform.pos.z = -16.0f;
	cpuEngine.GetCamera()->transform.LookAt(0.0f, 0.0f, 0.0f);

	//Color
	cpuEngine.m_skyColor = { 0.f,0.f,0.f };
	cpuEngine.m_groundColor = { 0.f,0.f,0.f };


	//hide cursor
	m_emptyTexture = new cpu_texture();
	cpuEngine.SetCursor(m_emptyTexture);

	setEnemy<Pablo>();

	
	//Score
	m_scoreFont.Create(64);
	m_scoreTexture = new cpu_texture();

	m_scoreTexture->width = 512;
	m_scoreTexture->height = 256;
	m_scoreTexture->count = m_scoreTexture->width * m_scoreTexture->height;
	m_scoreTexture->size = m_scoreTexture->count * 4;
	m_scoreTexture->bgra = new byte[m_scoreTexture->size];

	m_scoreMaterial.pTexture = m_scoreTexture;
	m_scorePanel->pMaterial = &m_scoreMaterial;

	updateTime("00:00");
	updateName("GUESS", "PABLO");
	updateScore(0, 0);

}

bool GameScene::CollideCircle(shuffle* shuffle)
{
	XMFLOAT2 pos = { shuffle->transform.pos.x, shuffle->transform.pos.z };
	dirSP = { posPuck.x - pos.x, posPuck.y - pos.y };
	Collide = sqrt((dirSP.x) * (dirSP.x) + (dirSP.y) * (dirSP.y));
	Radius = m_puck.m_size + 0.2f;

	return Collide < Radius;
}

void GameScene::updateTime(const std::string& time)
{
	XMFLOAT3 white = { 1.f, 1.f, 1.f };
	fillRect(m_scoreTexture, 0, 0, m_scoreTexture->width, 96);
	drawTextInRect(m_scoreTexture, &m_scoreFont, time.c_str(), SCORE_MARGIN, SCORE_MARGIN, m_scoreTexture->width - 2 * SCORE_MARGIN, 88, CPU_TEXT_CENTER, &white);
}

void GameScene::updateName(const std::string& _rightName, const std::string& _leftName)
{
	XMFLOAT3 yellow = { 1.f, 1.f, 0.f };
	fillRect(m_scoreTexture, 0, 96, m_scoreTexture->width, 56);
	drawTextInRect(m_scoreTexture, &m_scoreFont, _leftName.c_str(), SCORE_MARGIN, 100, SCORE_HALF_W - 2 * SCORE_MARGIN, 50, CPU_TEXT_CENTER, &yellow);
	drawTextInRect(m_scoreTexture, &m_scoreFont, _rightName.c_str(), SCORE_HALF_W + SCORE_MARGIN, 100, SCORE_HALF_W - 2 * SCORE_MARGIN, 50, CPU_TEXT_CENTER, &yellow);
}

void GameScene::updateScore(int leftScore, int rightScore)
{
	XMFLOAT3 red = { 1.f, 0.f, 0.f };
	fillRect(m_scoreTexture, 0, 152, m_scoreTexture->width, m_scoreTexture->height - 152);
	drawTextInRect(m_scoreTexture, &m_scoreFont, std::to_string(leftScore).c_str(), SCORE_MARGIN, 152, SCORE_HALF_W - 2 * SCORE_MARGIN, 96, CPU_TEXT_CENTER, &red);
	drawTextInRect(m_scoreTexture, &m_scoreFont, std::to_string(rightScore).c_str(), SCORE_HALF_W + SCORE_MARGIN, 152, SCORE_HALF_W - 2 * SCORE_MARGIN, 96, CPU_TEXT_CENTER, &red);
}

void GameScene::OnUpdate()
{
	float dt = cpuTime.delta;

	posPuck = { m_puck.entity->transform.pos.x, m_puck.entity->transform.pos.z };

	m_count += dt;
	if (m_count > 1) {
		m_count -= 1;
		m_second++;
		int minutes = m_second / 60;
		std::string data = minutes < 10 ? "0" + std::to_string(minutes) : std::to_string(minutes);
		data += ":";
		int sec = m_second % 60;
		data += sec < 10 ? "0" + std::to_string(sec) : std::to_string(sec);
		updateTime(data);
	}

	XMFLOAT2 mousePos;
	cpuEngine.GetCursor(mousePos);

	XMFLOAT2 deltaMousePos;
	DirectX::XMStoreFloat2(&deltaMousePos, XMLoadFloat2(&m_lastMousePos) - XMLoadFloat2(&mousePos));
	m_lastMousePos = mousePos;


	deltaMousePos.x /= 100;
	deltaMousePos.y /= 100;

	XMFLOAT2 lastShufflePos = { m_playershuffle->transform.pos.x, m_playershuffle->transform.pos.z };

	XMFLOAT2 shufflePos = { m_playershuffle->transform.pos.x - deltaMousePos.x, m_playershuffle->transform.pos.z + deltaMousePos.y };
	shufflePos.y = std::min(shufflePos.y, (m_min.y + m_max.y) / 2); // que la moitier du terrain
	pushInsideRoundedRect(shufflePos, m_min, m_max, m_tableCornerRadius, m_shuffleRadius);
	m_playershuffle->transform.pos.x = shufflePos.x;
	m_playershuffle->transform.pos.z = shufflePos.y;
	
	XMFLOAT2 actualEnemyPos = { m_actualEnemy->pshuffle->transform.pos.x, m_actualEnemy->pshuffle->transform.pos.z };




	XMFLOAT2 puckLastPos = { m_puck.getPosX(), m_puck.getPosZ() };

	GoalInfo info = m_puck.update();

	XMFLOAT2 puckNewPos = { m_puck.getPosX(), m_puck.getPosZ() };

	MovingCircle puck{ puckLastPos, puckNewPos, m_puck.m_size };
	MovingCircle shuffle{ lastShufflePos, shufflePos, m_shuffleRadius};
	MovingCircle enemy{ m_lastEnemyPos, actualEnemyPos, m_shuffleRadius };


	if (std::optional<SweepHit> hit = SweepCircleCircle(puck, shuffle); hit.has_value())
	{
		if (dt > epsilon) 
		{
			XMVECTOR n = XMLoadFloat2(&hit->normal);

			XMVECTOR shuffleVel = XMVectorScale(
				XMVectorSubtract(XMLoadFloat2(&shufflePos), XMLoadFloat2(&lastShufflePos)), 1.0f / dt);
			XMVECTOR puckVel = XMVectorScale(XMLoadFloat2(&m_puck.dir), m_puck.speed);
			XMVECTOR vRel = XMVectorSubtract(puckVel, shuffleVel);

			float vn = XMVectorGetX(XMVector2Dot(vRel, n));

			if (vn > 0.0f) // les cercles se rapprochent si < 0 ils s'eloignent
			{
				XMVECTOR newVel = XMVectorSubtract(
					puckVel, XMVectorScale(n, (1.0f + 0.9f) * vn));

				XMVECTOR contactPos = XMVectorLerp(
					XMLoadFloat2(&puck.lastPos), XMLoadFloat2(&puck.newPos), hit->t);
				XMVECTOR finalPos = XMVectorMultiplyAdd(
					newVel, XMVectorReplicate((1.0f - hit->t) * dt), contactPos);
				XMFLOAT2 finalPosF;
				XMStoreFloat2(&finalPosF, finalPos);
				m_puck.entity->transform.pos.x = finalPosF.x;
				m_puck.entity->transform.pos.z = finalPosF.y;

				float newSpeed = XMVectorGetX(XMVector2Length(newVel));
				if (newSpeed > epsilon)
				{
					m_puck.speed = newSpeed;
					XMStoreFloat2(&m_puck.dir, XMVectorScale(newVel, 1.0f / newSpeed));
				}
				else
				{
					m_puck.speed = 0.0f;
				}
			}
		}
	}

	if (std::optional<SweepHit> hit = SweepCircleCircle(puck, enemy); hit.has_value())
	{
		if (dt > epsilon)
		{
			XMVECTOR n = XMLoadFloat2(&hit->normal);

			XMVECTOR shuffleVel = XMVectorScale(
				XMVectorSubtract(XMLoadFloat2(&shufflePos), XMLoadFloat2(&lastShufflePos)), 1.0f / dt);
			XMVECTOR puckVel = XMVectorScale(XMLoadFloat2(&m_puck.dir), m_puck.speed);
			XMVECTOR vRel = XMVectorSubtract(puckVel, shuffleVel);

			float vn = XMVectorGetX(XMVector2Dot(vRel, n));

			if (vn > 0.0f) // les cercles se rapprochent si < 0 ils s'eloignent
			{
				XMVECTOR newVel = XMVectorSubtract(
					puckVel, XMVectorScale(n, (1.0f + 0.9f) * vn));

				XMVECTOR contactPos = XMVectorLerp(
					XMLoadFloat2(&puck.lastPos), XMLoadFloat2(&puck.newPos), hit->t);
				XMVECTOR finalPos = XMVectorMultiplyAdd(
					newVel, XMVectorReplicate((1.0f - hit->t) * dt), contactPos);
				XMFLOAT2 finalPosF;
				XMStoreFloat2(&finalPosF, finalPos);
				m_puck.entity->transform.pos.x = finalPosF.x;
				m_puck.entity->transform.pos.z = finalPosF.y;

				float newSpeed = XMVectorGetX(XMVector2Length(newVel));
				if (newSpeed > epsilon)
				{
					m_puck.speed = newSpeed;
					XMStoreFloat2(&m_puck.dir, XMVectorScale(newVel, 1.0f / newSpeed));
				}
				else
				{
					m_puck.speed = 0.0f;
				}
			}
		}
	}




	m_lastEnemyPos = actualEnemyPos;
	if (info == GoalInfo::None || info == GoalInfo::Count) return;

	if (info == GoalInfo::Player) {
		m_scores.first++;
	}
	else if (info == GoalInfo::Enemy) {
		m_scores.second++;
	}
	updateScore(m_scores.first, m_scores.second);

	score(info == GoalInfo::Player);

}

void GameScene::OnExit()
{
	delete(m_emptyTexture);
	delete(m_scoreTexture);
	delete(m_tableTexture);
	if (m_actualEnemy) {
		delete(m_actualEnemy);
	}
}

void GameScene::OnRender(int pass)
{

	switch (pass)
	{
	case CPU_PASS_PARTICLE_BEGIN:
	{
		// Blur particles
		//cpuEngine.SetRT(m_rts[0]);
		//cpuEngine.ClearColor();
		break;
	}
	case CPU_PASS_PARTICLE_END:
	{
		// Blur particles
		//cpuEngine.Blur(10);
		//cpuEngine.SetMainRT();
		//cpuEngine.AlphaBlend(m_rts[0]);
		break;
	}
	case CPU_PASS_UI_END:
	{
		cpu_stats& stats = *cpuEngine.GetStats();
		std::string info = CPU_STR(cpuTime.fps) + " fps, ";



		//Tu m'aimerais si j'était un papillon ?
		//OUIOOUPIIOOIOIOUOUOIUOUOIUOI
		


		XMFLOAT3 tint = { 1.0f, 1.0f, 0.8f };
		cpuDevice.DrawText(&m_font, info.c_str(), (int)(cpuDevice.GetWidth() * 0.5f), 10, CPU_TEXT_CENTER, &tint);
		break;
	}
	}
}
