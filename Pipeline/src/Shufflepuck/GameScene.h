#pragma once
#include "SceneManager.h"
#include <map>

using shuffle = cpu_entity;

class GameScene : public Scene {
private:

	cpu_font m_font;
	
	Puck m_puck;
	
	shuffle* m_playershuffle = nullptr;
	shuffle* m_enemyShuffle = nullptr;

	cpu_texture* m_emptyTexture = nullptr;

	XMFLOAT2 m_lastMousePos;

	std::map<std::string, cpu_mesh> m_mesh;

	Enemy* m_actualEnemy = nullptr;



	XMFLOAT2 m_min;
	XMFLOAT2 m_max;


	template<typename T>
	void setEnemy() {
		if (m_enemyShuffle == nullptr) {
			m_enemyShuffle = cpuEngine.CreateEntity();
			m_enemyShuffle->pMesh = &m_mesh["WhiteCylinder"];
		}

		m_enemyShuffle->transform.pos.x = 0.f;
		m_enemyShuffle->transform.pos.y = 1.f;
		m_enemyShuffle->transform.pos.z = 1.5f;
		m_actualEnemy = new T(m_enemyShuffle);
		static_cast<T*>(m_actualEnemy)->GetFSM()->ToState(0, (void*)(&m_puck));
		m_enemyShuffle->transform.Scale(m_actualEnemy->puckSize / 0.2f);
	}


	void resetPos();


public:
	void OnStart() override;
	void OnUpdate() override;
	void OnExit() override;
	void OnRender(int pass) override;
};