#pragma once

#include "Puck.h"
#include "Enemy.h"

using shuffle = cpu_entity;



class App
{
public:
	App();
	virtual ~App();

	static App& GetInstance() { return *s_pApp; }

	void OnStart();
	void OnUpdate();
	void OnExit();
	void OnRender(int pass);

	static void MyPixelShader(cpu_ps_io& io);

	template<typename T>
	void setEnemy() {
		if (m_enemyShuffle== nullptr) {
			m_enemyShuffle = cpuEngine.CreateEntity();
			m_enemyShuffle->pMesh = &m_cylinderMeshW;
		}

		m_enemyShuffle->transform.pos.x = 0.f;
		m_enemyShuffle->transform.pos.y = 1.f;
		m_enemyShuffle->transform.pos.z = 1.5f;
		m_actualEnemy = new T(m_enemyShuffle);
		static_cast<T*>(m_actualEnemy)->GetFSM()->ToState(0, (void*)(&m_puck));
		m_enemyShuffle->transform.Scale(m_actualEnemy->puckSize / 0.2f);
	}

private:

	void resetPos();
	inline static App* s_pApp = nullptr;


	XMFLOAT2 m_lastMousePos ={(float)cpuEngine.GetWindow()->GetWidth() / 2, (float)cpuEngine.GetWindow()->GetHeight() / 2};

	cpu_font m_font;
	Puck m_puck;
	shuffle* m_playershuffle = nullptr;
	shuffle* m_enemyShuffle = nullptr;

	cpu_texture* m_pemptyTexMex = nullptr;
	cpu_texture m_textureTable;
	cpu_texture m_Rebords;

	cpu_entity* m_pTable = nullptr;
	cpu_entity* m_pPledges1 = nullptr;
	cpu_entity* m_pPledges2 = nullptr;

	cpu_mesh m_cylinderMeshW;
	cpu_mesh m_cylinderMeshG;
	cpu_mesh m_cubeMeshR;
	cpu_mesh m_cubeMeshB;

	cpu_material m_materialTable;
	cpu_material m_materialPledges;

	Enemy* m_actualEnemy = nullptr;

	std::vector<XMFLOAT2> cursorHistory;
	std::vector<XMFLOAT2> EnemyPosHistory;
	

	bool m_isPaused = false;
	
};

