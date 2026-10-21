#include "pch.h"
#include "GameScene.h"
#include "MeshUtils.h"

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

void GameScene::OnStart()
{
	AnimationStockage::getInstance();

	m_font.Create(cpuDevice.GetHeight() <= 512 ? 14 : 28);
	createMeshes();

	m_environment.create();
	createTable();
	m_menu.create(&m_meshes["WhiteCube"], &m_font);

	m_scoreboard.create(&m_meshes["WhiteCube"]);
	m_scoreboard.setTime(0);
	m_scoreboard.setNames("GUEST", "PABLO");
	m_scoreboard.setScore(0, 0);
	Records records = m_records.load();
	m_scoreboard.setRecords(records.win, records.lose);

	m_match.create(m_table, &m_meshes["WhiteCylinder"], &m_meshes["GreenCylinder"]);
	m_goalFx.create(m_table.onSurface(0.f));

	m_light.ambient = 0.5f;
	cpuDevice.SetLight(&m_light);

	m_camera.place({ m_table.center.x, 14.2f, 7.f }, { m_table.center.x, 14.2f, 7.f });

	cpuEngine.m_skyColor = { 0, 191, 255 };
	cpuEngine.m_groundColor = { 0, 191, 255 };

	ShowCursor(FALSE);
	m_player.reset();
}

void GameScene::createMeshes()
{
	m_meshes["WhiteCube"].CreateCube(0.5f, CPU_WHITE);
	m_meshes["WhiteCylinder"].CreateCylinder(0.1f, m_table.shuffleRadius, 32, true, true, CPU_MAGENTA);
	m_meshes["GreenCylinder"].CreateCylinder(0.1f, m_table.puckRadius, 32, true, true, CPU_GREEN);
	createRoundedBox(m_meshes["Table"], m_table.halfX, m_table.halfY, m_table.halfZ, m_table.cornerRadius, 8, CPU_WHITE);
}

void GameScene::createTable()
{
	m_tableTexture.Load("../../assets/table.png");
	m_tableMaterial.pTexture = &m_tableTexture;

	cpu_entity* table = cpuEngine.CreateEntity();
	table->pMesh = &m_meshes["Table"];
	table->pMaterial = &m_tableMaterial;
	table->transform.pos = m_table.center;

	// marques rouges des buts, en haut et en bas de la texture
	float goalMarkRadiusX = m_table.goalHalfWidth / (2.f * m_table.halfX) * m_tableTexture.width;
	float goalMarkRadiusY = m_table.goalMarkDepth / (2.f * m_table.halfZ) * m_tableTexture.height;
	fillEllipse(&m_tableTexture, m_tableTexture.width * 0.5f, 0.f, goalMarkRadiusX, goalMarkRadiusY, 255, 0, 0);
	fillEllipse(&m_tableTexture, m_tableTexture.width * 0.5f, (float)m_tableTexture.height, goalMarkRadiusX, goalMarkRadiusY, 255, 0, 0);
}

void GameScene::setPause()
{
	m_isPaused = true;

	CameraMove toBar;
	toBar.endPos = XMFLOAT3{ -30.f, 14.2f, 16.f };
	toBar.endLookAt = XMFLOAT3{ -40.f, 12.2f, 16.f };
	toBar.onDone = [this]() {
		ShowCursor(TRUE);
		m_environment.setAnim(m_environment.barmanIndex(), "Idle_Talking");
	};
	m_camera.queue(toBar);
}

void GameScene::handleGoal(GoalInfo _goal)
{
	bool playerConceded = _goal == GoalInfo::Player;

	m_match.onGoal(_goal);
	m_player.reset();
	m_scoreboard.setScore(m_match.playerScore(), m_match.enemyScore());
	m_goalFx.trigger(playerConceded);

	if (m_match.isOver() && m_recordSaved == false) {
		m_recordSaved = true;
		if (m_records.submit(m_match.playerWon(), m_match.seconds())) {
			Records records = m_records.load();
			m_scoreboard.setRecords(records.win, records.lose);
		}
	}
}

void GameScene::OnUpdate()
{
	float dt = cpuTime.delta;

	m_camera.update(dt);
	m_environment.update(dt);
	m_menu.update();

	if (m_isPaused) return;

	m_camera.updateDebug();
	if (cpuInput.vi.IsKey(VK_ESCAPE)) {
		setPause();
		return;
	}

	XMFLOAT2 playerMove = m_player.readMovement(dt, 2.f * m_table.halfX);
	GoalInfo goal = m_match.update(dt, playerMove);

	m_goalFx.update(dt);
	m_scoreboard.setTime(m_match.seconds());

	if (goal != GoalInfo::None)
		handleGoal(goal);
}

void GameScene::OnExit()
{
	m_goalFx.stop();
	cpuDevice.SetDefaultLight();
}

void GameScene::OnRender(int pass)
{
	if (pass != CPU_PASS_UI_END) return;

	std::string info = CPU_STR(cpuTime.fps) + " fps";
	XMFLOAT3 tint = { 1.0f, 1.0f, 0.8f };
	cpuDevice.DrawText(&m_font, info.c_str(), (int)(cpuDevice.GetWidth() * 0.05f), 10, CPU_TEXT_CENTER, &tint);
}
