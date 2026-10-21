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

static void fillEllipse(cpu_texture* pTexture, float centerX, float centerY, float radiusX, float radiusY, byte r, byte g, byte b)
{
	if (pTexture->bgra == nullptr || radiusX <= 0.f || radiusY <= 0.f) return;

	int x0 = std::max((int)floorf(centerX - radiusX), 0);
	int x1 = std::min((int)ceilf(centerX + radiusX) + 1, pTexture->width);
	int y0 = std::max((int)floorf(centerY - radiusY), 0);
	int y1 = std::min((int)ceilf(centerY + radiusY) + 1, pTexture->height);
	for (int py = y0; py < y1; ++py)
	{
		float dy = (py + 0.5f - centerY) / radiusY;
		for (int px = x0; px < x1; ++px)
		{
			float dx = (px + 0.5f - centerX) / radiusX;
			if (dx * dx + dy * dy > 1.f) continue;
			byte* p = &pTexture->bgra[(py * pTexture->width + px) * 4];
			p[0] = b;
			p[1] = g;
			p[2] = r;
			p[3] = 255;
		}
	}
}

XMFLOAT3 interpolate(const XMFLOAT3& _actu, const XMFLOAT3& _next, float _t) {

	XMFLOAT3 result;
	XMStoreFloat3(&result, DirectX::XMVectorLerp(XMLoadFloat3(&_actu), XMLoadFloat3(&_next), _t));
	return result;
}

static const int SCORE_MARGIN = 8;
static const int SCORE_HALF_W = 256;
static const float epsilon = 1e-6f;
static const float RESTITUTION = 0.9f;
static const float PLAYER_VELOCITY_SMOOTHING = 30.f;
static const float SERVE_DISTANCE = 2.f;
static const float PLAYER_START_Z = 5.f;
static const float PAD_SPEED = 6.f;
static const float BOOST_MULTIPLIER = 2.5f;
static const float BOOST_DURATION = 0.2f;
static const float BOOST_COOLDOWN = 0.6f;
static const float GOAL_RUMBLE_CONCEDED = 1.f;
static const float GOAL_RUMBLE_SCORED = 0.5f;
static const float GOAL_RUMBLE_DURATION = 0.4f;

static const float CAMERA_MOVE_DURATION = 1.f;
static const float CAMERA_ROTATE_DURATION = 1.f;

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

void GameScene::WinOLoose() {

	float dt = cpuTime.delta;


	//time counter
	m_count += dt;
	if (m_count >= 1.f) {
		while (m_count >= 1.f) {
			m_count -= 1.f;
			m_second++;
		}
	}

	
	if (m_scores.first == 2) {

		std::ifstream ReadW("../../src/Win.txt");
		std::string w;
		getline(ReadW, w);

		if ( std::stoi(w) > m_second)
		{
			std::ofstream WhriteW("../../src/Win.txt");
			WhriteW << m_second;
			WhriteW.close();
		}	

		ReadW.close();
		SetPause();
	}
	else if (m_scores.second == 2) {

		std::ifstream ReadL("../../src/Lose.txt");
		std::string l;
		getline(ReadL, l);

		if (std::stoi(l) > m_second)
		{
			std::ofstream WhriteL("../../src/Win.txt");
			WhriteL << m_second;
			WhriteL.close();
		}

		ReadL.close();
		SetPause();
	}
	
}
void GameScene::score(bool _playerConceded) {

	if (_playerConceded)
		SetColor(0, 0, 0, 255, 0, 0, m_pParticle);
	else
		SetColor(0, 0, 255, 0, 255, 0, m_pParticle);

	WinOLoose();

	m_puck.entity->transform.pos = { -24.f, 10.5f , _playerConceded ? 21.f - SERVE_DISTANCE : 21.f + SERVE_DISTANCE };
	m_puck.dir = { 0, 0 };
	m_puck.speed = 0.f;


	m_pParticle->active = true;

	setEnemy<Pablo>();
	m_playershuffle->transform.pos = { -24.f, 10.5f, 21.f - PLAYER_START_Z };
	m_playerVelocity = { 0.f, 0.f };
	m_boostTimer = 0.f;


}

void GameScene::CreateWorld()
{

	std::vector<std::pair<std::string, std::string>> trucbidule = { {"BARREL.obj", "Barrel.png"}, {"FLOOR.obj", "Floor.png"}, {"STAIR.obj", "Stair.png"}, {"STOOL.obj", "Stool.png"} ,{"TABLE.obj", "Table.png"}, {"WALL.obj", "Wall.png"}, {"BAR.obj", "Table.png"}};

	for (size_t i = 0; i < trucbidule.size(); i++) {

		std::string path = "../../assets/Object/";
		std::string texturePath = "../../assets/Textures/";

		m_textureHouse.push_back(new cpu_texture());
		texturePath += trucbidule[i].second;

		bool ok = m_textureHouse.back()->Load(texturePath.c_str());

		m_materialHouse.push_back(new cpu_material());
		m_materialHouse.back()->pTexture = m_textureHouse[i];

		m_meshes[trucbidule[i].first.substr(0, trucbidule[i].first.length() - 4)].LoadObj((path + trucbidule[i].first).c_str());
		cpu_entity* e = cpuEngine.CreateEntity();

		e->pMesh = &m_meshes[trucbidule[i].first.substr(0, trucbidule[i].first.length() - 4)];
		e->transform.sca = { 3.f, 3.f, 3.f };
		e->transform.LookAt(e->transform.pos.x, e->transform.pos.y, e->transform.pos.z - 1.f);
		e->pMaterial = m_materialHouse.back();

	}

}
void GameScene::SetPause()
{
	m_isPaused = true;

	CameraMovingData toTable;
	toTable.cameraEndPos = XMFLOAT3{ -30.f, 14.2f, 16.f };
	toTable.cameraEndRot = XMFLOAT3{ -40.f, 12.2f, 16.f };
	toTable.callBack = [&](){ShowCursor(1); m_animateBoys[m_barmanIndex].animName = "Idle_Talking";};
	m_cameraTransform.push_back(toTable);
}

void GameScene::cameraLookAt(const XMFLOAT3& lookOn)
{
	m_cameraLookOn = lookOn;
	cpuEngine.GetCamera()->transform.LookAt(lookOn.x, lookOn.y, lookOn.z);
}

void GameScene::SetColor(float r, float g, float b, float r1, float g1, float b1, cpu_particle_emitter* emitter)
{
	emitter->colorMin = { r, g, b };
	emitter->colorMax = { r1, g1, b1 };
}

void GameScene::OnStart()
{
	
	AnimationStockage& animLoad = AnimationStockage::getInstance();
	
	std::ifstream ReadW("../../src/Win.txt");
	std::string w;
	getline(ReadW, w);
	ReadW.close();

	std::ifstream ReadL("../../src/Lose.txt");
	std::string l;
	getline(ReadL, l);
	ReadL.close();

	//Font
	m_font.Create(cpuDevice.GetHeight() <= 512 ? 14 : 28);

	m_meshes["RedCube"].CreateCube(0.5f, CPU_RED);
	m_meshes["BlueCube"].CreateCube(0.5f, CPU_BLUE);
	m_meshes["WhiteCube"].CreateCube(0.5f, CPU_WHITE);
	m_meshes["WhiteCylinder"].CreateCylinder(0.1f, m_shuffleRadius, 32, true, true, CPU_MAGENTA);
	m_meshes["GreenCylinder"].CreateCylinder(0.1f, m_puck.m_size, 32, true, true, CPU_GREEN);

	CreateWorld();


	float TableSizeX = 4.5f;
	float TableSizeZ = 7.5f;
	createRoundedBox(m_meshes["Table"], TableSizeX, 0.5f, TableSizeZ, m_tableCornerRadius, 8, CPU_WHITE);

	m_ptable = cpuEngine.CreateEntity();
	m_ptable->pMesh = &m_meshes["Table"];

	m_tableTexture = new cpu_texture();
	m_tableTexture->Load("../../assets/table.png");

	
	animBoy animTest;
	animTest.entity = cpuEngine.CreateEntity();
	animTest.animName = "Sitting_Idle";
	animTest.maxFrame = animLoad.getAnim(animTest.animName).size();
	animTest.entity->transform.pos = { -10.f, 6.25f, 28.95f};
	animTest.entity->transform.Scale(3.f);
	animTest.entity->transform.SetYPR(-1.5f, 0.f, 0.f);
	m_animateBoys.push_back(animTest);

	animTest.entity = cpuEngine.CreateEntity();
	animTest.animName = "Sitting_Talking";
	animTest.maxFrame = animLoad.getAnim(animTest.animName).size();
	animTest.entity->transform.pos = { -6.75f, 6.25f, 32.5f };
	animTest.entity->transform.Scale(3.f);
	m_animateBoys.push_back(animTest);

	animTest.entity = cpuEngine.CreateEntity();
	animTest.animName = "Sitting_Idle";
	animTest.maxFrame = animLoad.getAnim(animTest.animName).size();
	animTest.entity->transform.pos = { -3.f, 6.25f, 28.90f};
	animTest.entity->transform.Scale(3.f);
	animTest.entity->transform.SetYPR(1.5f, 0.f, 0.f);
	m_animateBoys.push_back(animTest);

	animTest.animName = "Dance";
	animTest.maxFrame = animLoad.getAnim(animTest.animName).size();
	animTest.entity->transform.pos = { -47.f, 6.f, 10.f };
	animTest.entity->transform.Scale(2.f);
	animTest.entity->transform.SetYPR(-1.5f, 0.f, 0.f);
	m_animateBoys.push_back(animTest);
	m_barmanIndex = 3;
	
	animTest.entity = cpuEngine.CreateEntity();
	animTest.animName = "Idle";
	animTest.maxFrame = animLoad.getAnim(animTest.animName).size();
	animTest.entity->transform.pos = { -24.25f, 7.f, 29.5f };
	animTest.entity->transform.Scale(4.f);
	m_animateBoys.push_back(animTest);

	std::vector<XMFLOAT3> poss = { {-47, 16, 16}, {-47, 14, 16}, {-47, 12, 16} };

	int i = 0;
	for (const std::string& c : m_choices) {
		cpu_texture* texture = new cpu_texture();
		createTextureWithText(texture, &m_font, c.c_str());
		m_choicesTexture.push_back(texture);
		cpu_material* material = new cpu_material();
		material->pTexture = texture;
		m_choicesMaterial.push_back(material);

		cpu_entity* e = cpuEngine.CreateEntity();
		e->pMesh = &m_meshes["WhiteCube"];
		e->pMaterial = material;
		e->transform.pos = poss[i];
		e->transform.sca.z = 5;
		e->transform.sca.x = 0.01;
		i++;
	}

	m_tableMaterial.pTexture = m_tableTexture;
	m_ptable->pMaterial = &m_tableMaterial;

	m_ptable->transform.pos = { -24.f, 10.f, 21.f };

	//scale de la table +-
	m_min = { -24.f - TableSizeX, 21.f - TableSizeZ };
	m_max = { -24.f + TableSizeX, 21.f + TableSizeZ };

	float goalMarkRadiusX = m_goalHalfWidth / (m_max.x - m_min.x) * m_tableTexture->width;
	float goalMarkRadiusY = m_goalMarkDepth / (m_max.y - m_min.y) * m_tableTexture->height;
	fillEllipse(m_tableTexture, m_tableTexture->width * 0.5f, 0.f, goalMarkRadiusX, goalMarkRadiusY, 255, 0, 0);
	fillEllipse(m_tableTexture, m_tableTexture->width * 0.5f, (float)m_tableTexture->height, goalMarkRadiusX, goalMarkRadiusY, 255, 0, 0);
	
	//ScorePanel
	m_scorePanel = cpuEngine.CreateEntity();
	m_scorePanel->pMesh = &m_meshes["WhiteCube"];

	m_scorePanel->transform.sca.x = 2.f;
	m_scorePanel->transform.sca.y = 4.5f;
	m_scorePanel->transform.sca.z = 5.5f;

	m_scorePanel->transform.pos.x = -31.f;
	m_scorePanel->transform.pos.y = 12.f;
	m_scorePanel->transform.pos.z = 32.f;
	m_scorePanel->transform.SetYPR(1.f, 0.f, 0.f);

	cpu_entity* outScorePanel = cpuEngine.CreateEntity();
	outScorePanel->pMesh = &m_meshes["WhiteCube"];

	outScorePanel->transform.sca.x = m_scorePanel->transform.sca.x;
	outScorePanel->transform.sca.y = m_scorePanel->transform.sca.y + 0.1f;
	outScorePanel->transform.sca.z = m_scorePanel->transform.sca.z + 0.1f;

	outScorePanel->transform.pos.x = m_scorePanel->transform.pos.x - 0.1f;
	outScorePanel->transform.pos.y = m_scorePanel->transform.pos.y;
	outScorePanel->transform.pos.z = m_scorePanel->transform.pos.z + 0.1f;
	outScorePanel->transform.SetYPR(1.f, 0.f, 0.f);

	//RecordPanel
	m_recordPanel = cpuEngine.CreateEntity();
	m_recordPanel->pMesh = &m_meshes["WhiteCube"];

	m_recordPanel->transform.sca.x = 1.f;
	m_recordPanel->transform.sca.y = 2.5f;
	m_recordPanel->transform.sca.z = 4.5f;

	m_recordPanel->transform.pos.x = -42.f;
	m_recordPanel->transform.pos.y = 14.f;
	m_recordPanel->transform.pos.z = 20.f;
	m_recordPanel->transform.SetYPR(1.f, 0.f, 0.f);

	cpu_entity* outRecordPanel = cpuEngine.CreateEntity();
	outRecordPanel->pMesh = &m_meshes["WhiteCube"];
	outRecordPanel->transform.sca.x = m_recordPanel->transform.sca.x;
	outRecordPanel->transform.sca.y = m_recordPanel->transform.sca.y + 0.1f;
	outRecordPanel->transform.sca.z = m_recordPanel->transform.sca.z + 0.1f;

	outRecordPanel->transform.pos.x = m_recordPanel->transform.pos.x - 0.1f;
	outRecordPanel->transform.pos.y = m_recordPanel->transform.pos.y;
	outRecordPanel->transform.pos.z = m_recordPanel->transform.pos.z + 0.1f;
	outRecordPanel->transform.SetYPR(1.f, 0.f, 0.f);

	m_light.ambient = 0.5f;
	cpuDevice.SetLight(&m_light);
	m_playershuffle = cpuEngine.CreateEntity();
	m_playershuffle->pMesh = &m_meshes["WhiteCylinder"];
	m_playershuffle->transform.pos.x = -24.f;
	m_playershuffle->transform.pos.y = 10.5f;
	m_playershuffle->transform.pos.z = 21.f - PLAYER_START_Z;

	m_puck.entity = cpuEngine.CreateEntity();
	m_puck.entity->pMesh = &m_meshes["GreenCylinder"];
	m_puck.entity->transform.pos.x = -24.f;
	m_puck.entity->transform.pos.y = 10.5f;
	m_puck.entity->transform.pos.z = 21.f;
	m_puck.setMinMax(m_min, m_max, m_tableCornerRadius, m_goalHalfWidth);

	//Camera


	cpuEngine.GetCamera()->transform.pos.x = -24.0f;
	cpuEngine.GetCamera()->transform.pos.y = 16.2f;
	cpuEngine.GetCamera()->transform.pos.z = 7.f;
	cameraLookAt({ -24.f, 10.0f, 21.f });


	//Color
	cpuEngine.m_skyColor = { 0, 191, 255 };
	cpuEngine.m_groundColor = { 0, 191, 255 };


	ShowCursor(0);
	resetMouse();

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

	updateTime(m_scoreTexture, "00:00");
	updateName(m_scoreTexture, "GUEST", "PABLO", 100);
	updateScore(m_scoreTexture, 0, 0);

	//Record
	m_scoreFont.Create(64);
	m_recordTexture = new cpu_texture();

	m_recordTexture->width = 512;
	m_recordTexture->height = 256;
	m_recordTexture->count = m_recordTexture->width * m_recordTexture->height;
	m_recordTexture->size = m_recordTexture->count * 4;
	m_recordTexture->bgra = new byte[m_recordTexture->size];

	m_recordMaterial.pTexture = m_recordTexture;
	m_recordPanel->pMaterial = &m_recordMaterial;

	updateRecordName(m_recordTexture, "Win", "Loose", 40);
	updateRecord(m_recordTexture, w, l);

	//Particle
	m_pParticle->active = false;

	cpuEngine.GetParticleData()->Create(100000);
	m_pParticle->rate = 1.0f;
	m_pParticle->pos.x = -24.f;
	m_pParticle->pos.y = 10.5f;
	m_pParticle->pos.z = 21.f;
	m_pParticle->durationMax = 1.0f;
	m_pParticle->spread = 1.0f;
	m_pParticle->spawnRadius = 15.f;
}

void GameScene::resetMouse()
{
	XMFLOAT2 center = { cpuDevice.GetWidth() * 0.5f, cpuDevice.GetHeight() * 0.5f };
	cpuEngine.SetCursor(center);
	cpuEngine.GetCursor(m_lastMousePos);
}

XMFLOAT2 GameScene::gamepadMovement(float dt)
{
	XMFLOAT2 stick = cpuInput.xi.GetLeftStick();
	float stickLength = sqrtf(stick.x * stick.x + stick.y * stick.y);
	if (stickLength > 1.f)
	{
		stick.x /= stickLength;
		stick.y /= stickLength;
		stickLength = 1.f;
	}

	m_boostTimer = std::max(0.f, m_boostTimer - dt);
	m_boostCooldown = std::max(0.f, m_boostCooldown - dt);

	bool boostPressed = cpuInput.xi.IsButtonPressed(CPU_XINPUT_A) || cpuInput.xi.IsButtonPressed(CPU_XINPUT_B);
	if (boostPressed && m_boostCooldown <= 0.f)
	{
		m_boostDir = { 0.f, 1.f };
		m_boostTimer = BOOST_DURATION;
		m_boostCooldown = BOOST_COOLDOWN;
	}

	if (m_boostTimer > 0.f)
	{
		if (stickLength > epsilon)
			m_boostDir = { stick.x / stickLength, stick.y / stickLength };
		float boostStep = PAD_SPEED * BOOST_MULTIPLIER * dt;
		return { m_boostDir.x * boostStep, -m_boostDir.y * boostStep };
	}

	return { stick.x * PAD_SPEED * dt, -stick.y * PAD_SPEED * dt };
}

void GameScene::constrainShuffle(XMFLOAT2& pos, bool playerSide) const
{
	float middle = (m_min.y + m_max.y) * 0.5f;
	if (playerSide)
		pos.y = std::min(pos.y, middle - m_shuffleRadius); // que la moitié du terrain
	else
		pos.y = std::max(pos.y, middle + m_shuffleRadius);
	pushInsideRoundedRect(pos, m_min, m_max, m_tableCornerRadius, m_shuffleRadius);
}

GoalInfo GameScene::resolvePuckCollision(MovingCircle& puck, const MovingCircle& other, const XMFLOAT2& otherVelocity, float dt)
{
	XMVECTOR n;
	XMVECTOR contactPos;
	float remainingTime = 0.0f;
	bool swept = false;

	if (std::optional<SweepHit> hit = SweepCircleCircle(puck, other); hit.has_value())
	{
		n = XMLoadFloat2(&hit->normal);
		contactPos = XMVectorLerp(XMLoadFloat2(&puck.lastPos), XMLoadFloat2(&puck.newPos), hit->t);
		remainingTime = (1.0f - hit->t) * dt;
		swept = true;
	}

	else
	{
		XMVECTOR otherPos = XMLoadFloat2(&other.newPos);
		XMVECTOR otherToPuck = XMVectorSubtract(XMLoadFloat2(&puck.newPos), otherPos);
		float distance = XMVectorGetX(XMVector2Length(otherToPuck));
		float R = puck.radius + other.radius;
		if (distance >= R)
			return GoalInfo::None;

		if (distance > epsilon)
			n = XMVectorScale(otherToPuck, -1.0f / distance);
		else
			n = XMVectorSet(0.f, other.newPos.y < 0.f ? -1.f : 1.f, 0.f, 0.f);
		contactPos = XMVectorSubtract(otherPos, XMVectorScale(n, R));
	}

	XMVECTOR puckVel = XMVectorScale(XMLoadFloat2(&m_puck.dir), m_puck.speed);
	XMVECTOR vRel = XMVectorSubtract(puckVel, XMLoadFloat2(&otherVelocity));

	float vn = XMVectorGetX(XMVector2Dot(vRel, n));

	if (swept && vn <= 0.0f) // les cercles se rapprochent si > 0, ils s'eloignent si < 0
		return GoalInfo::None;

	XMVECTOR newVel = puckVel;
	if (vn > 0.0f)
		newVel = XMVectorSubtract(puckVel, XMVectorScale(n, (1.0f + RESTITUTION) * vn));

	XMFLOAT2 finalPos;
	XMStoreFloat2(&finalPos, XMVectorMultiplyAdd(newVel, XMVectorReplicate(remainingTime), contactPos));
	m_puck.entity->transform.pos.x = finalPos.x;
	m_puck.entity->transform.pos.z = finalPos.y;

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

	GoalInfo info = m_puck.constrain();
	puck.newPos = { m_puck.getPosX(), m_puck.getPosZ() };
	return info;
}

void GameScene::updateTime(cpu_texture* texture, const std::string& time)
{
	XMFLOAT3 white = { 1.f, 1.f, 1.f };
	fillRect(texture, 0, 0, texture->width, 96);
	drawTextInRect(texture, &m_scoreFont, time.c_str(), SCORE_MARGIN, SCORE_MARGIN, texture->width - 2 * SCORE_MARGIN, 88, CPU_TEXT_CENTER, &white);
}

void GameScene::updateName(cpu_texture* texture, const std::string& _leftName, const std::string& _rightName, int y)
{
	XMFLOAT3 yellow = { 1.f, 1.f, 0.f };
	fillRect(texture, 0, 96, texture->width, 96);
	drawTextInRect(texture, &m_scoreFont, _leftName.c_str(), SCORE_MARGIN, y, SCORE_HALF_W - 2 * SCORE_MARGIN, 50, CPU_TEXT_CENTER, &yellow);
	drawTextInRect(texture, &m_scoreFont, _rightName.c_str(), SCORE_HALF_W + SCORE_MARGIN, y, SCORE_HALF_W - 2 * SCORE_MARGIN, 50, CPU_TEXT_CENTER, &yellow);
}

void GameScene::updateScore(cpu_texture* texture, int leftScore, int rightScore)
{
	XMFLOAT3 red = { 1.f, 0.f, 0.f };
	fillRect(texture, 0, 152, texture->width, texture->height - 152);
	drawTextInRect(texture, &m_scoreFont, std::to_string(leftScore).c_str(), SCORE_MARGIN, 152, SCORE_HALF_W - 2 * SCORE_MARGIN, 96, CPU_TEXT_CENTER, &red);
	drawTextInRect(texture, &m_scoreFont, std::to_string(rightScore).c_str(), SCORE_HALF_W + SCORE_MARGIN, 152, SCORE_HALF_W - 2 * SCORE_MARGIN, 96, CPU_TEXT_CENTER, &red);
}

void GameScene::updateRecord(cpu_texture* texture, const std::string& leftRecord, const std::string& rightRecord)
{
	int left = std::stoi(leftRecord);
	
	int minutes = left / 60;
	std::string data = minutes < 10 ? "0" + std::to_string(minutes) : std::to_string(minutes);
	data += ":";
	int sec = left % 60;
	data += sec < 10 ? "0" + std::to_string(sec) : std::to_string(sec);
	
	XMFLOAT3 red = { 1.f, 0.f, 0.f };
	fillRect(texture, 0, 152, texture->width, texture->height - 152);
	drawTextInRect(texture, &m_scoreFont, data.c_str(), SCORE_MARGIN, 100, SCORE_HALF_W - 2 * SCORE_MARGIN, 96, CPU_TEXT_CENTER, &red);
	
	int right = std::stoi(rightRecord);
	minutes = right / 60;
	data = minutes < 10 ? "0" + std::to_string(minutes) : std::to_string(minutes);
	data += ":";
	sec = right % 60;
	data += sec < 10 ? "0" + std::to_string(sec) : std::to_string(sec);

	drawTextInRect(texture, &m_scoreFont, data.c_str(), SCORE_HALF_W + SCORE_MARGIN, 100, SCORE_HALF_W - 2 * SCORE_MARGIN, 96, CPU_TEXT_CENTER, &red);
}

void GameScene::updateRecordName(cpu_texture* texture, const std::string& _leftName, const std::string& _rightName, int y)
{
	XMFLOAT3 yellow = { 1.f, 1.f, 0.f };
	fillRect(texture, 0, 0, texture->width, 200);
	drawTextInRect(texture, &m_scoreFont, _leftName.c_str(), SCORE_MARGIN, y, SCORE_HALF_W - 2 * SCORE_MARGIN, 50, CPU_TEXT_CENTER, &yellow);
	drawTextInRect(texture, &m_scoreFont, _rightName.c_str(), SCORE_HALF_W + SCORE_MARGIN, y, SCORE_HALF_W - 2 * SCORE_MARGIN, 50, CPU_TEXT_CENTER, &yellow);
}
void GameScene::OnUpdate()
{
	float dt = cpuTime.delta;
	cpu_camera* cam = cpuEngine.GetCamera();


	if (m_cameraTransform.empty() == false) {
		CameraMovingData& data = m_cameraTransform.front();
		if (data.cameraEndPos.has_value()) {
			if (m_tT == 0.f)
				data.cameraStartPos = cam->transform.pos;
			m_tT = std::min(m_tT + dt / CAMERA_MOVE_DURATION, 1.f);
			cam->transform.pos = interpolate(data.cameraStartPos, *data.cameraEndPos, m_tT);
			if (data.cameraEndRot.has_value() == false)
				cameraLookAt(m_cameraLookOn);
			if (m_tT >= 1.f) {
				m_tT = 0.f;
				data.cameraEndPos = std::nullopt;
			}
		}

		if (data.cameraEndRot.has_value()) {
			if (m_tR == 0.f)
				data.cameraStartRot = m_cameraLookOn;
			m_tR = std::min(m_tR + dt / CAMERA_ROTATE_DURATION, 1.f);
			XMFLOAT3 look = interpolate(data.cameraStartRot, *data.cameraEndRot, m_tR);
			cameraLookAt(look);
			if (m_tR >= 1.f) {
				m_tR = 0.f;
				data.cameraEndRot = std::nullopt;
			}
		}


		if (data.cameraEndPos.has_value() == false && data.cameraEndRot.has_value() == false) {
			
			if (data.callBack.has_value()) data.callBack.value()();
			m_cameraTransform.pop_front();
			
		}

	}

	for (animBoy& boy : m_animateBoys)
	{
		boy.timer += dt;
		if (boy.timer >= boy.inter) {
			boy.timer = 0.f;
			boy.count++;
			if (boy.count >= boy.maxFrame) boy.count = 0;
			boy.entity->pMesh = AnimationStockage::getInstance().getAnim(boy.animName)[boy.count];
		}
	}

	
	if (m_isPaused == true) return;



	//get mouse movement
	XMFLOAT2 mousePos;
	cpuEngine.GetCursor(mousePos);

	XMFLOAT2 deltaMousePos;
	DirectX::XMStoreFloat2(&deltaMousePos, XMLoadFloat2(&m_lastMousePos) - XMLoadFloat2(&mousePos));
	resetMouse();

	float mouseSensitivity = (m_max.x - m_min.x) / cpuDevice.GetWidth();
	deltaMousePos.x *= mouseSensitivity;
	deltaMousePos.y *= mouseSensitivity;


	//get pad movement
	XMFLOAT2 padMovement = gamepadMovement(dt);




	//time counter
	m_count += dt;
	if (m_count >= 1.f) {
		while (m_count >= 1.f) {
			m_count -= 1.f;
			m_second++;
		}
		int minutes = m_second / 60;
		std::string data = minutes < 10 ? "0" + std::to_string(minutes) : std::to_string(minutes);
		data += ":";
		int sec = m_second % 60;
		data += sec < 10 ? "0" + std::to_string(sec) : std::to_string(sec);
		updateTime(m_scoreTexture, data);

	}

	//update shuffles pos
	XMFLOAT2 lastShufflePos = { m_playershuffle->transform.pos.x, m_playershuffle->transform.pos.z };
	XMFLOAT2 shufflePos = { m_playershuffle->transform.pos.x - deltaMousePos.x + padMovement.x, m_playershuffle->transform.pos.z + deltaMousePos.y + padMovement.y };
	constrainShuffle(shufflePos, true);
	m_playershuffle->transform.pos.x = shufflePos.x;
	m_playershuffle->transform.pos.z = shufflePos.y;

	XMFLOAT2 actualEnemyPos = { m_actualEnemy->pshuffle->transform.pos.x, m_actualEnemy->pshuffle->transform.pos.z };
	constrainShuffle(actualEnemyPos, false);
	m_actualEnemy->pshuffle->transform.pos.x = actualEnemyPos.x;
	m_actualEnemy->pshuffle->transform.pos.z = actualEnemyPos.y;


	//debug, ##TODO: Remove
	if (cpuInput.IsUp()) {
		cpuEngine.GetCamera()->transform.pos.z += 0.1f;
	}

	if (cpuInput.IsDown()) {
		cpuEngine.GetCamera()->transform.pos.z += -0.1f;
	}

	if (cpuInput.IsLeft()) {
		cpuEngine.GetCamera()->transform.pos.x += -0.1f;
	}

	if (cpuInput.IsRight()) {
		cpuEngine.GetCamera()->transform.pos.x += 0.1f;
	}

	if (cpuInput.vi.IsKey(VK_SPACE)) {
		cpuEngine.GetCamera()->transform.pos.y += 0.1f;
	}

	if (cpuInput.vi.IsKey('C')) {
		cpuEngine.GetCamera()->transform.pos.y -= 0.1f;
	}

	if (cpuInput.vi.IsKey('U')) {
		cpuEngine.GetCamera()->transform.AddYPR(0.f, -0.01f, 0.f);
	}
	if (cpuInput.vi.IsKey('Y')) {
		cpuEngine.GetCamera()->transform.AddYPR(-0.01f, 0.f, 0.f);
	}
	if (cpuInput.vi.IsKey('I')) {
		cpuEngine.GetCamera()->transform.AddYPR(0.f, 0.f, -0.01f);
	}



	if (cpuInput.vi.IsKey(VK_ESCAPE)) {
		SetPause();
	}

	


	XMFLOAT2 enemyVelocity = { 0.f, 0.f };
	if (dt > epsilon) // no devide by ~~ 0
	{
		XMFLOAT2 instantVelocity = { (shufflePos.x - lastShufflePos.x) / dt, (shufflePos.y - lastShufflePos.y) / dt };
		float smoothing = 1.f - expf(-PLAYER_VELOCITY_SMOOTHING * dt);
		m_playerVelocity.x += (instantVelocity.x - m_playerVelocity.x) * smoothing;
		m_playerVelocity.y += (instantVelocity.y - m_playerVelocity.y) * smoothing;

		enemyVelocity = { (actualEnemyPos.x - m_lastEnemyPos.x) / dt, (actualEnemyPos.y - m_lastEnemyPos.y) / dt };
	}


	XMFLOAT2 puckLastPos = { m_puck.getPosX(), m_puck.getPosZ() };

	//puck movement
	GoalInfo info = m_puck.update();


	//particule
	if (m_particuleTimer > 0)
	{
		m_particuleTimer -= dt;
		if (m_particuleTimer <= 0.f)
			m_pParticle->active = false;
	}



	XMFLOAT2 puckNewPos = { m_puck.getPosX(), m_puck.getPosZ() };

	//collider detection data
	MovingCircle puck{ puckLastPos, puckNewPos, m_puck.m_size };
	MovingCircle player{ lastShufflePos, shufflePos, m_shuffleRadius };
	MovingCircle enemy{ m_lastEnemyPos, actualEnemyPos, m_shuffleRadius };

	if (info == GoalInfo::None)
		info = resolvePuckCollision(puck, player, m_playerVelocity, dt);
	if (info == GoalInfo::None)
		info = resolvePuckCollision(puck, enemy, enemyVelocity, dt);


	m_lastEnemyPos = actualEnemyPos;
	if (info == GoalInfo::None || info == GoalInfo::Count) return;

	if (info == GoalInfo::Player) {
		m_scores.second++;
	}
	else if (info == GoalInfo::Enemy) {
		m_scores.first++;
	}
	updateScore(m_scoreTexture, m_scores.first, m_scores.second);

	m_particuleTimer = 1.f;
	float rumble = info == GoalInfo::Player ? GOAL_RUMBLE_CONCEDED : GOAL_RUMBLE_SCORED;
	cpuInput.xi.ForceFeedback(rumble, rumble, GOAL_RUMBLE_DURATION);

	score(info == GoalInfo::Player);

}

void GameScene::OnExit()
{
	cpuInput.xi.ResetForceFeedback();
	cpuDevice.SetDefaultLight();
	delete(m_emptyTexture);
	delete(m_scoreTexture);
	delete(m_recordTexture);
	delete(m_tableTexture);
	m_emptyTexture = nullptr;
	m_scoreTexture = nullptr;
	m_recordTexture = nullptr;
	m_tableTexture = nullptr;
	if (m_actualEnemy) {
		delete(m_actualEnemy);
		m_actualEnemy = nullptr;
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
		std::string info = CPU_STR(cpuTime.fps) + " fps";

		info += CPU_STR(m_tT);


		//Tu m'aimerais si j'étais un papillon ?
		//OUIOOUPIIOOIOIOUOUOIUOUOIUOI



		XMFLOAT3 tint = { 1.0f, 1.0f, 0.8f };
		cpuDevice.DrawText(&m_font, info.c_str(), (int)(cpuDevice.GetWidth() * 0.05f), 10, CPU_TEXT_CENTER, &tint);
		break;
	}
	}
}
