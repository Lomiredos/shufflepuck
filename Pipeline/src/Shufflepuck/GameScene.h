#pragma once
#include <map>
#include <string>
#include "SceneManager.h"
#include "TableConfig.h"
#include "BarEnvironment.h"
#include "CameraDirector.h"
#include "BarMenu.h"
#include "Scoreboard.h"
#include "RecordStore.h"
#include "PlayerController.h"
#include "Match.h"
#include "GoalFx.h"

enum class SceneState {
	Playing,
	Moving,	// cam en mouvement, pas d'input
	BarMenu,
	Credits
};

class GameScene : public Scene {
private:
	TableConfig m_table;

	std::map<std::string, cpu_mesh> m_meshes;
	cpu_texture m_tableTexture;
	cpu_material m_tableMaterial;
	cpu_font m_font;
	cpu_font m_creditsFont;
	cpu_light m_light;

	BarEnvironment m_environment;
	CameraDirector m_camera;
	BarMenu m_menu;
	Scoreboard m_scoreboard;
	RecordStore m_records;
	PlayerController m_player;
	Match m_match;
	GoalFx m_goalFx;

	SceneState m_state = SceneState::Playing;
	bool m_canResume = false;
	bool m_recordSaved = false;

	void createMeshes();
	void createTable();

	void updatePlaying(float _dt);
	void updateBarMenu();
	void updateCredits();
	void handleGoal(GoalInfo _goal);

	void goToBar(bool _canResume);
	void goToTable();
	void goToCredits();
	void backFromCredits();
	void drawCredits();
	void leaveBar();
	void newGame();

	bool isClickOrEscape() const;
	void drawCredits();

public:
	void OnStart() override;
	
	void OnUpdate() override;
	void OnExit() override;
	void OnRender(int pass) override;
};
