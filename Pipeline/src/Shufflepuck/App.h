#pragma once

#include "Puck.h"
#include "Enemy.h"

using shuffle = cpu_entity;

struct Capsule {
	XMFLOAT2 A;
	XMFLOAT2 B;
	float radius;

	//float dot(const XMFLOAT2& v) const { return x * v.x  + z * v.z; }
	//float lengthSq() const { return dot(*this); }
};

class App : public Capsule
{
public:
	bool checkCapsuleSphereCollision(const Capsule& capsule);
	float Strength(shuffle* shuffle);
	bool CollideCircle(shuffle* shuffle);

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

	
	XMFLOAT2 posPre = { 0.0f, 0.0f };
	XMFLOAT2 posPreEnemy = { 0.0f, 0.0f };

	XMFLOAT2 posPuck = { 0.0f, 0.0f };
	XMFLOAT2 dirSS = { 0.0f, 0.0f };
	XMFLOAT2 dirSP = { 0.0f, 0.0f };

	float Collide;
	float Radius;
};

