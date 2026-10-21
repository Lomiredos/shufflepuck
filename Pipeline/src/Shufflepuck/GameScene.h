#pragma once
#include "SceneManager.h"
#include "Puck.h"
#include "Enemy.h"
#include <map>
#include <deque>
#include <optional>

using shuffle = cpu_entity;



struct animBoy {
	cpu_entity* entity = nullptr;
	std::string animName;
	int count = 0;
	int maxFrame = 1;
	float inter = 0.06f;
	float timer = 0.f;
};

struct CameraMovingData {
	XMFLOAT3 cameraStartPos;
	std::optional<XMFLOAT3> cameraEndPos;
	XMFLOAT3 cameraStartRot;
	std::optional<XMFLOAT3> cameraEndRot;

	std::optional<std::function<void()>> callBack;
};

struct MovingCircle {
	XMFLOAT2 lastPos;
	XMFLOAT2 newPos;
	float radius;
};

struct SweepHit {
	float t;
	XMFLOAT2 normal;
};


class GameScene : public Scene {
private:

	int m_second = 0;
	float m_count = 0.f;

	std::pair<int, int> m_scores = { 0, 0 };

	cpu_font m_font;
	cpu_font m_scoreFont;

	std::map<std::string, cpu_mesh> m_meshes;


	int m_barmanIndex;
	Puck m_puck;
	shuffle* m_playershuffle = nullptr;
	shuffle* m_enemyShuffle = nullptr;

	cpu_entity* m_scorePanel = nullptr;
	cpu_entity* m_recordPanel = nullptr;
	cpu_entity* House = nullptr;
	cpu_entity* m_ptable = nullptr;

	cpu_texture* m_emptyTexture = nullptr;
	cpu_texture* m_tableTexture = nullptr;
	cpu_texture* m_scoreTexture = nullptr;
	cpu_texture* m_recordTexture = nullptr;
	cpu_texture* m_houseTexture = nullptr;
	
	std::vector<std::string> m_choices = { "Refaire une partie !", "Donne des infos !", "Partir d'ici !" };
	std::vector<cpu_texture*> m_choicesTexture;
	std::vector<cpu_material*> m_choicesMaterial;
	cpu_material m_scoreMaterial;
	cpu_material m_recordMaterial;
	cpu_material m_tableMaterial;
	cpu_material m_houseMaterial;

	cpu_light m_light;

	Enemy* m_actualEnemy = nullptr;

	std::vector<animBoy> m_animateBoys;

	XMFLOAT2 m_lastMousePos = { 0.f, 0.f };
	XMFLOAT2 m_lastEnemyPos = { 0.f, 0.f };
	XMFLOAT2 m_playerVelocity = { 0.f, 0.f };
	XMFLOAT2 m_boostDir = { 0.f, 1.f };
	float m_boostTimer = 0.f;
	float m_boostCooldown = 0.f;
	XMFLOAT2 m_min;
	XMFLOAT2 m_max;
	float m_tableCornerRadius = 0.5f; 
	float m_shuffleRadius = 0.35f;     
	float m_goalHalfWidth = 1.5f;
	float m_goalMarkDepth = 1.f;

	cpu_particle_emitter* m_pParticle = cpuEngine.CreateParticleEmitter();

	std::deque<CameraMovingData> m_cameraTransform;
	XMFLOAT3 m_cameraLookOn = { 0.f, 0.f, 0.f };

	float m_tT = 0.f;
	float m_tR = 0.f;

	float timer = 0.0f;

	std::vector<cpu_texture*> m_textureHouse;
	std::vector<cpu_material*> m_materialHouse;
	float m_particuleTimer = 0.0f;

	bool m_isPaused;

	template<typename T>
	void setEnemy() {
		if (m_enemyShuffle == nullptr) {
			m_enemyShuffle = cpuEngine.CreateEntity();
			m_enemyShuffle->pMesh = &m_meshes["WhiteCylinder"];
		}

		m_enemyShuffle->transform.pos.x = -24.f;
		m_enemyShuffle->transform.pos.y = 10.5f;
		m_enemyShuffle->transform.pos.z = 21.f + 5.f;
		m_lastEnemyPos = { m_enemyShuffle->transform.pos.x, m_enemyShuffle->transform.pos.z };
		if (m_actualEnemy)
			delete(m_actualEnemy);
		m_actualEnemy = new T(m_enemyShuffle, &m_puck, m_playershuffle, m_shuffleRadius);
	}

	void resetMouse();
	XMFLOAT2 gamepadMovement(float dt);
	void constrainShuffle(XMFLOAT2& pos, bool playerSide) const;
	GoalInfo resolvePuckCollision(MovingCircle& puck, const MovingCircle& other, const XMFLOAT2& otherVelocity, float dt);
	void updateName(cpu_texture* texture, const std::string& _leftName, const std::string& _rightName, int y);
	void updateScore(cpu_texture* texture, int leftScore, int rightScore);
	void updateTime(cpu_texture* texture, const std::string& time);
	void updateRecord(cpu_texture* texture, const std::string& leftScore, const std::string& rightScore);
	void updateRecordName(cpu_texture* texture, const std::string& _leftName, const std::string& _rightName, int y);
	void SetColor(float r, float g, float b, float r1, float g1, float b1, cpu_particle_emitter* emitter);
	void WinOLoose();
	void score(bool _playerConceded);

	void SetAnimationBoys(std::string animName, XMFLOAT3 position, float scale, XMFLOAT3 YPR);
	void CreateWorld();

	void SetPause();
	void cameraLookAt(const XMFLOAT3& lookOn);

public:
	void OnStart() override;
	
	void OnUpdate() override;
	void OnExit() override;
	void OnRender(int pass) override;
};
