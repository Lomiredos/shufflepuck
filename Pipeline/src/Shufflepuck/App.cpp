#include "pch.h"

#include "Pablo.h"

cpu_hit CheckCollideFromTwoSphere(const cpu_sphere& _s1, const cpu_sphere& _s2) {
	cpu_hit data;
	data.dist = sqrt((_s1.center.x - _s2.center.x)*(_s1.center.x - _s2.center.x) + (_s1.center.z - _s2.center.z) * (_s1.center.z - _s2.center.z));
	data.pt = { _s1.center.x - _s2.center.x, 0, _s1.center.z - _s2.center.z };
	
	XMFLOAT2 pt = { data.pt.x, data.pt.z };
	
	DirectX::XMStoreFloat2(&pt, XMVector2Normalize(XMLoadFloat2(&pt)));
	data.pt = { -pt.x, 0, -pt.y };
	return data;
}

App::App()
{
	s_pApp = this;
	CPU_CALLBACK_START(OnStart);
	CPU_CALLBACK_UPDATE(OnUpdate);
	CPU_CALLBACK_EXIT(OnExit);
	CPU_CALLBACK_RENDER(OnRender);
}

App::~App()
{
}

void App::OnStart()
{
	//Color
	cpuEngine.m_skyColor = { 0.f,0.f,0.f };
	cpuEngine.m_groundColor = { 0.f,0.f,0.f };

	m_pemptyTexMex = new cpu_texture();

	//Font
	m_font.Create(cpuDevice.GetHeight() <= 512 ? 14 : 28);

	//Table
	m_cubeMeshR.CreateCube(0.5f, CPU_RED);
	m_cubeMeshB.CreateCube(0.5f, CPU_BLUE);
	m_cylinderMeshW.CreateCylinder(0.1f, 0.2f, 32, true, true, CPU_WHITE);
	m_cylinderMeshG.CreateCylinder(0.1f, 0.2f, 32, true, true, CPU_GREEN);

	m_pTable = cpuEngine.CreateEntity();
	m_pTable->pMesh = &m_cubeMeshR;
	m_pTable->pMaterial = &m_materialTable;

	m_pTable->transform.pos.x = 0.0f;
	m_pTable->transform.pos.y = 0.0f;
	m_pTable->transform.pos.z = 0.0f;

	/*
	//Rebords
	m_pPledges1 = cpuEngine.CreateEntity();
	m_pPledges1->pMesh = &m_cubeMeshB;
	m_pPledges1->pMaterial = &m_materialPledges;

	m_pPledges1->transform.pos.x = 2.0f;
	m_pPledges1->transform.pos.y = 0.0f;
	m_pPledges1->transform.pos.z = 0.0f;

	m_pPledges2 = cpuEngine.CreateEntity();
	m_pPledges2->pMesh = &m_cubeMeshB;
	m_pPledges2->pMaterial = &m_materialPledges;

	m_pPledges2->transform.pos.x = -2.0f;
	m_pPledges2->transform.pos.y = 0.0f;
	m_pPledges2->transform.pos.z = 0.0f;
	*/

	//Scale Table
	m_pTable->transform.sca.x = 3.0f;
	m_pTable->transform.sca.y = 1.0f;
	m_pTable->transform.sca.z = 5.0f;

	/*
	//Scale Rebords
	m_pPledges1->transform.sca.x = 1.0f;
	m_pPledges1->transform.sca.y = 2.0f;
	m_pPledges1->transform.sca.z = 5.0f;

	m_pPledges2->transform.sca.x = 1.0f;
	m_pPledges2->transform.sca.y = 2.0f;
	m_pPledges2->transform.sca.z = 5.0f;
	*/


	m_playershuffle = cpuEngine.CreateEntity();
	m_playershuffle->pMesh = &m_cylinderMeshW;
	m_playershuffle->transform.pos.y = 1.f;

	m_puck.entity = cpuEngine.CreateEntity();
	m_puck.entity->pMesh = &m_cylinderMeshG;
	m_puck.entity->transform.pos.y = 1.f;
	m_puck.entity->transform.pos.z = -1.f;

	//Camera
	cpuEngine.GetCamera()->transform.pos.x = 0.0f;
	cpuEngine.GetCamera()->transform.pos.y = 6.2f;
	cpuEngine.GetCamera()->transform.pos.z = -7.0f;

	cpuEngine.GetCamera()->transform.LookAt(0.0f, 0.0f, 0.0f);
	cpuEngine.SetCursor(m_pemptyTexMex);

	XMFLOAT2 min = { m_pTable->transform.pos.x - m_pTable->transform.sca.x + 1.5f, m_pTable->transform.pos.z - m_pTable->transform.sca.z + 2.f };
	XMFLOAT2 max = { m_pTable->transform.pos.x + m_pTable->transform.sca.x - 1.5f, m_pTable->transform.pos.z + m_pTable->transform.sca.z - 3.f };

	m_puck.setMinMax(min, max);
	setEnemy<Pablo>();

	cpuInput.MapActionForVI(0, VK_ESCAPE);
}

void App::OnUpdate()
{
	if (cpuInput.IsActionPressed(0)) m_isPaused = !m_isPaused;


	if (m_isPaused) {
		return;
	}

	float dt = cpuTime.delta;


	///////////////////////////////////////////////////////
	XMFLOAT2 mousePos;
	cpuEngine.GetCursor(mousePos);

	if (cursorHistory.size() < 10)
		cursorHistory.push_back(mousePos);
	else
	{
		cursorHistory.erase(cursorHistory.begin());
		std::rotate(cursorHistory.begin(), cursorHistory.begin() + 1, cursorHistory.end());
		cursorHistory.push_back(mousePos);
	}
	
	XMFLOAT2 diff = { m_playershuffle->transform.pos.x - cursorHistory.at(0).x, m_playershuffle->transform.pos.y - cursorHistory.at(0).y};
	float speed = sqrt(diff.x * diff.x + diff.y * diff.y);




	/////////////////////////////////////////////////////////
	XMFLOAT2 VectEnemy = { m_enemyShuffle->transform.pos.x,  m_enemyShuffle->transform.pos.z};

	if (EnemyPosHistory.size() < 10)
		EnemyPosHistory.push_back(VectEnemy);
	else
	{
		EnemyPosHistory.erase(EnemyPosHistory.begin());
		std::rotate(EnemyPosHistory.begin(), EnemyPosHistory.begin() + 1, EnemyPosHistory.end());
		EnemyPosHistory.push_back(VectEnemy);
	}

	XMFLOAT2 VectGuest = { VectEnemy.x - EnemyPosHistory.at(0).x, VectEnemy.y - EnemyPosHistory.at(0).y };
	float lenghtEnemy = sqrt(VectGuest.x * VectGuest.x + VectGuest.y * VectGuest.y);
	/////////////////////////////////////////////////////////



	XMFLOAT2 deltaMousePos;
	DirectX::XMStoreFloat2(&deltaMousePos, XMLoadFloat2(&m_lastMousePos) - XMLoadFloat2(&mousePos));
	XMFLOAT2 zz(cpuEngine.GetWindow()->GetWidth() / 2, cpuEngine.GetWindow()->GetHeight() / 2);
	m_lastMousePos = zz;

		cpuEngine.SetCursor(zz);

	deltaMousePos.x /= 100;
	deltaMousePos.y /= 100;
	
	m_playershuffle->transform.pos.x = std::min(std::max(m_pTable->transform.pos.x - m_pTable->transform.sca.x +1.5f, m_playershuffle->transform.pos.x -= deltaMousePos.x), m_pTable->transform.pos.x + m_pTable->transform.sca.x -1.5f);
	m_playershuffle->transform.pos.z = std::min(std::max(m_pTable->transform.pos.z - m_pTable->transform.sca.z + 2.f, m_playershuffle->transform.pos.z += deltaMousePos.y), m_pTable->transform.pos.z -1.f);

	

	m_puck.update();

	cpu_hit hit = CheckCollideFromTwoSphere(m_playershuffle->sphere, m_puck.entity->sphere);
	if (hit.dist < m_puck.m_size + m_playershuffle->sphere.radius) {
		
		m_puck.velocity = { hit.pt.x, hit.pt.z };
		m_puck.speed += speed * 0.02f;
	}

	if (m_actualEnemy) {
		hit = CheckCollideFromTwoSphere(m_enemyShuffle->sphere, m_puck.entity->sphere);
		if (hit.dist < m_puck.m_size + m_enemyShuffle->sphere.radius) {
			m_puck.velocity = { hit.pt.x, hit.pt.z };
			m_puck.speed += lenghtEnemy * 0.02f;
		}
	}



	if (cpuInput.IsDownPressed()) {
		resetPos();
	}

}

void App::resetPos() {
	m_puck.entity->transform.pos.y = 1.f;
	m_puck.entity->transform.pos.z = -1.f;
}

void App::OnExit()
{
	delete(m_pemptyTexMex);
	if (m_actualEnemy) {
		delete(m_actualEnemy);
	}
}

void App::OnRender(int pass)
{
	// YOUR CODE HERE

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
void App::MyPixelShader(cpu_ps_io& io)
{
	io.color = io.p.color;
}