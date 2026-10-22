#include "pch.h"
#include "GameScene.h"
#include "MeshUtils.h"

static const XMFLOAT3 TABLE_VIEW_POS = { -24.f, 16.2f, 7.f };
static const XMFLOAT3 TABLE_VIEW_LOOK = { -24.f, 10.0f, 21.f };

static const XMFLOAT3 BAR_VIEW_POS = { -30.f, 14.2f, 16.f };
static const XMFLOAT3 BAR_VIEW_LOOK = { -40.f, 12.2f, 16.f };

// porte dans le mur derriere le joueur
static const XMFLOAT3 DOOR_FRONT_POS = { -30.f, 11.f, 11.f };
static const XMFLOAT3 DOOR_LOOK = { -30.f, 10.5f, 0.f };
static const XMFLOAT3 OUTSIDE_POS = { -30.f, 10.5f, 1.f };
static const XMFLOAT3 OUTSIDE_LOOK = { -30.f, 10.5f, -10.f };

// credits : on passe devant la table, derriere il y aura un npc
static const XMFLOAT3 CREDITS_PATH_1 = { -31.f, 13.5f, 10.f };
static const XMFLOAT3 CREDITS_PATH_2 = { -16.f, 13.f, 10.f };
static const XMFLOAT3 CREDITS_VIEW_POS = { -15.f, 12.f, 24.f };
static const XMFLOAT3 CREDITS_VIEW_LOOK = { -6.5f, 8.f, 29.5f };

static const float CAMERA_SPEED = 10.f;
static const float DOOR_SPEED = 6.f;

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
	m_creditsFont.Create(cpuDevice.GetHeight() <= 512 ? 24 : 40);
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

	m_camera.place(TABLE_VIEW_POS, TABLE_VIEW_LOOK);

	cpuEngine.m_skyColor = { 0, 0, 25 };
	cpuEngine.m_groundColor = { 0, 0, 25 };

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

	float goalMarkRadiusX = m_table.goalHalfWidth / (2.f * m_table.halfX) * m_tableTexture.width;
	float goalMarkRadiusY = m_table.goalMarkDepth / (2.f * m_table.halfZ) * m_tableTexture.height;
	fillEllipse(&m_tableTexture, m_tableTexture.width * 0.5f, 0.f, goalMarkRadiusX, goalMarkRadiusY, 255, 0, 0);
	fillEllipse(&m_tableTexture, m_tableTexture.width * 0.5f, (float)m_tableTexture.height, goalMarkRadiusX, goalMarkRadiusY, 255, 0, 0);
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void GameScene::goToBar(bool _canResume)
{
	m_state = SceneState::Moving;
	m_canResume = _canResume;
	m_match.setPaused(true);
	m_menu.showResume(_canResume);

	m_camera.queueTo(BAR_VIEW_POS, BAR_VIEW_LOOK, CAMERA_SPEED, [this]() {
		ShowCursor(TRUE);
		m_environment.setAnim(m_environment.barmanIndex(), "Idle_Talking");
		m_state = SceneState::BarMenu;
	});
}

void GameScene::goToTable()
{
	m_state = SceneState::Moving;
	m_menu.clearHover();
	ShowCursor(FALSE);
	m_environment.setAnim(m_environment.barmanIndex(), "Dance");

	m_camera.queueTo(TABLE_VIEW_POS, TABLE_VIEW_LOOK, CAMERA_SPEED, [this]() {
		m_player.reset();
		m_match.setPaused(false);
		m_state = SceneState::Playing;
	});
}

void GameScene::newGame()
{
	m_match.restart();
	m_recordSaved = false;
	m_scoreboard.setTime(0);
	m_scoreboard.setScore(0, 0);
	goToTable();
}

void GameScene::goToCredits()
{
	m_state = SceneState::Moving;
	m_menu.clearHover();

	m_camera.queueTo(CREDITS_PATH_1, { CREDITS_PATH_1.x, 12.5f, 0.f }, CAMERA_SPEED);
	m_camera.queueTo(CREDITS_PATH_2, CREDITS_VIEW_LOOK, CAMERA_SPEED);
	m_camera.queueTo(CREDITS_VIEW_POS, CREDITS_VIEW_LOOK, CAMERA_SPEED, [this]() {
		m_state = SceneState::Credits;
	});
}

void GameScene::backFromCredits()
{
	m_state = SceneState::Moving;

	m_camera.queueTo(CREDITS_PATH_2, CREDITS_PATH_1, CAMERA_SPEED);
	m_camera.queueTo(CREDITS_PATH_1, BAR_VIEW_LOOK, CAMERA_SPEED);
	m_camera.queueTo(BAR_VIEW_POS, BAR_VIEW_LOOK, CAMERA_SPEED, [this]() {
		m_state = SceneState::BarMenu;
	});
}

void GameScene::drawCredits()
{
	const char* lines[] = {
		"Dev : Barrault Timeo et Baudoin Eliott",
		"Made on cpuEngine",
	};

	int centerX = cpuDevice.GetWidth() / 2;
	int y = cpuDevice.GetHeight() / 3;
	XMFLOAT3 shadow = { 0.f, 0.f, 0.f };
	XMFLOAT3 white = { 1.f, 1.f, 1.f };

	for (const char* line : lines) {
		cpuDevice.DrawText(&m_creditsFont, line, centerX + 2, y + 2, CPU_TEXT_CENTER, &shadow);
		cpuDevice.DrawText(&m_creditsFont, line, centerX, y, CPU_TEXT_CENTER, &white);
		y += m_creditsFont.cellH + 10;
	}

	y += 20;
	cpuDevice.DrawText(&m_font, "(clic ou echap pour revenir)", centerX + 1, y + 1, CPU_TEXT_CENTER, &shadow);
	cpuDevice.DrawText(&m_font, "(clic ou echap pour revenir)", centerX, y, CPU_TEXT_CENTER, &white);
}

void GameScene::leaveBar()
{
	m_state = SceneState::Moving;
	m_menu.clearHover();

	m_camera.queueTo(DOOR_FRONT_POS, DOOR_LOOK, DOOR_SPEED);
	m_camera.queueTo(OUTSIDE_POS, OUTSIDE_LOOK, DOOR_SPEED, []() {
		cpuEngine.Quit();
	});
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool GameScene::isClickOrEscape() const
{
	return cpuInput.vi.IsKeyPressed(VK_ESCAPE) || cpuInput.vi.IsKeyPressed(VK_LBUTTON);
}

void GameScene::handleGoal(GoalInfo _goal)
{
	bool playerConceded = _goal == GoalInfo::Player;

	m_match.onGoal(_goal);
	m_player.reset();
	m_scoreboard.setScore(m_match.playerScore(), m_match.enemyScore());
	m_goalFx.trigger(playerConceded);

	if (m_match.isOver() == false) return;

	if (m_recordSaved == false) {
		m_recordSaved = true;
		if (m_records.submit(m_match.playerWon(), m_match.seconds())) {
			Records records = m_records.load();
			m_scoreboard.setRecords(records.win, records.lose);
		}
	}

	// partie finie -> bar, sans reprendre
	goToBar(false);
}

void GameScene::updatePlaying(float _dt)
{
	m_camera.updateDebug();

	if (cpuInput.vi.IsKeyPressed(VK_ESCAPE)) {
		goToBar(true);
		return;
	}

	XMFLOAT2 playerMove = m_player.readMovement(_dt, 2.f * m_table.halfX);
	GoalInfo goal = m_match.update(_dt, playerMove);
	m_scoreboard.setTime(m_match.seconds());

	if (goal != GoalInfo::None)
		handleGoal(goal);
}

void GameScene::updateBarMenu()
{
	if (m_canResume && cpuInput.vi.IsKeyPressed(VK_ESCAPE)) {
		goToTable();
		return;
	}

	std::optional<MenuChoice> choice = m_menu.update();
	if (choice.has_value() == false) return;

	switch (*choice)
	{
	case MenuChoice::Resume:  goToTable(); break;
	case MenuChoice::NewGame: newGame(); break;
	case MenuChoice::Credits: goToCredits(); break;
	case MenuChoice::Quit:    leaveBar(); break;
	default: break;
	}
}

void GameScene::updateCredits()
{
	if (isClickOrEscape())
		backFromCredits();
}

void GameScene::OnUpdate()
{
	float dt = cpuTime.delta;

	m_camera.update(dt);
	m_environment.update(dt);
	m_goalFx.update(dt);

	switch (m_state)
	{
	case SceneState::Playing: updatePlaying(dt); break;
	case SceneState::BarMenu: updateBarMenu(); break;
	case SceneState::Credits: updateCredits(); break;
	case SceneState::Moving:  break;
	}
}

void GameScene::OnExit()
{
	m_goalFx.stop();
	cpuDevice.SetDefaultLight();
}

void GameScene::drawCredits()
{
	const char* lines[] = {
		"Dev : Barrault Timeo et Baudoin Eliott",
		"Made on cpuEngine",
	};

	int centerX = cpuDevice.GetWidth() / 2;
	int y = cpuDevice.GetHeight() / 3;
	XMFLOAT3 shadow = { 0.f, 0.f, 0.f };
	XMFLOAT3 white = { 1.f, 1.f, 1.f };

	for (const char* line : lines) {
		cpuDevice.DrawText(&m_creditsFont, line, centerX + 2, y + 2, CPU_TEXT_CENTER, &shadow);
		cpuDevice.DrawText(&m_creditsFont, line, centerX, y, CPU_TEXT_CENTER, &white);
		y += m_creditsFont.cellH + 10;
	}

	y += 20;
	cpuDevice.DrawText(&m_font, "(clic ou echap pour revenir)", centerX + 1, y + 1, CPU_TEXT_CENTER, &shadow);
	cpuDevice.DrawText(&m_font, "(clic ou echap pour revenir)", centerX, y, CPU_TEXT_CENTER, &white);
}

void GameScene::OnRender(int pass)
{
	if (pass != CPU_PASS_UI_END) return;

	std::string info = CPU_STR(cpuTime.fps) + " fps";
	XMFLOAT3 tint = { 1.0f, 1.0f, 0.8f };
	cpuDevice.DrawText(&m_font, info.c_str(), (int)(cpuDevice.GetWidth() * 0.05f), 10, CPU_TEXT_CENTER, &tint);

	if (m_state == SceneState::Credits)
		drawCredits();
}
