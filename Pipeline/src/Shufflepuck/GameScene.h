#pragma once
#include "SceneManager.h"
#include <map>

using shuffle = cpu_entity;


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
	
	std::map<std::string, cpu_mesh> m_meshs;

	Puck m_puck;
	shuffle* m_playershuffle = nullptr;
	shuffle* m_enemyShuffle = nullptr;

	cpu_entity* m_scorePanel = nullptr;

	cpu_texture* m_emptyTexture = nullptr;
	cpu_texture* m_tableTexture = nullptr;
	cpu_texture* m_scoreTexture = nullptr;

	cpu_material m_scoreMaterial;
	cpu_material m_tableMaterial;

	Enemy* m_actualEnemy = nullptr;


	XMFLOAT2 m_lastMousePos;
	XMFLOAT2 m_lastEnemyPos = { 0.f, 0.f };
	XMFLOAT2 m_min;
	XMFLOAT2 m_max;
	float m_tableCornerRadius = 0.5f; // coins arrondis : mesh + collisions
	float m_shuffleRadius = 0.35f;     // rayon du cylindre WhiteCylinder

	XMFLOAT2 dirSP = { 0.0f, 0.0f };
	float Radius = m_puck.m_size + 0.2f;
	float Collide = 0.0f;
	XMFLOAT2 posPuck = { 0.0f, 0.0f };


	template<typename T>
	void setEnemy() {
		if (m_enemyShuffle == nullptr) {
			m_enemyShuffle = cpuEngine.CreateEntity();
			m_enemyShuffle->pMesh = &m_meshs["WhiteCylinder"];
		}

		m_enemyShuffle->transform.pos.x = 0.f;
		m_enemyShuffle->transform.pos.y = 1.f;
		m_enemyShuffle->transform.pos.z = 1.5f;
		if (m_actualEnemy)
			delete(m_actualEnemy);
		m_actualEnemy = new T(m_enemyShuffle);
		static_cast<T*>(m_actualEnemy)->GetFSM()->ToState(0, (void*)(&m_puck));
	
	}


	void resetPos();
	bool CollideCircle(shuffle* shuffle);
	void updateName(const std::string& _rightName, const std::string& _leftName);
	void updateScore(int leftScore, int rightScore);
	void updateTime(const std::string& time);
	void score(bool _positif);

public:
	void OnStart() override;
	void OnUpdate() override;
	void OnExit() override;
	void OnRender(int pass) override;
};