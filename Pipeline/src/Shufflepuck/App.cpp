#include "pch.h"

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

	//Font
	m_font.Create(cpuDevice.GetHeight() <= 512 ? 14 : 28);

	//XMFLOAT2 tl = { 0.0f, 0.0f };					// top-left
	//XMFLOAT2 tr = { 1.0f, 0.0f };					// top-right
	//XMFLOAT2 br = { 1.0f, 1.0f };                 // bottom-right
	//XMFLOAT2 bl = { 0.0f, 1.0f };					// bottom-left

	//Table
	m_meshTable.CreateCube(0.5f, CPU_RED);
	m_pTable = cpuEngine.CreateEntity();
	m_pTable->pMesh = &m_meshTable;
	m_pTable->pMaterial = &m_materialTable;

	m_pTable->transform.pos.x = 0.0f;
	m_pTable->transform.pos.y = 0.0f;
	m_pTable->transform.pos.z = 0.0f;

	//Rebords
	m_meshPledges1.CreateCube(0.5f, CPU_BLUE);
	m_pPledges1 = cpuEngine.CreateEntity();
	m_pPledges1->pMesh = &m_meshPledges1;
	m_pPledges1->pMaterial = &m_materialPledges;

	m_pPledges1->transform.pos.x = 2.0f;
	m_pPledges1->transform.pos.y = 0.0f;
	m_pPledges1->transform.pos.z = 0.0f;

	m_meshPledges2.CreateCube(0.5f, CPU_BLUE);
	m_pPledges2 = cpuEngine.CreateEntity();
	m_pPledges2->pMesh = &m_meshPledges2;
	m_pPledges2->pMaterial = &m_materialPledges;

	m_pPledges2->transform.pos.x = -2.0f;
	m_pPledges2->transform.pos.y = 0.0f;
	m_pPledges2->transform.pos.z = 0.0f;

	//Puck
	m_meshPuck.CreateCylinder(0.5f, 0.5f, 30);
	m_pPuck.entity = cpuEngine.CreateEntity();
	m_pPuck.entity->pMesh = &m_meshPuck;
	m_pPuck.entity->pMaterial = &m_materialPuck;

	m_pPuck.entity->transform.pos.x = 0.0f;
	m_pPuck.entity->transform.pos.y = 0.25f;
	m_pPuck.entity->transform.pos.z = 0.0f;

	
	//Scale Table
	m_pTable->transform.sca.x = 3.0f;
	m_pTable->transform.sca.y = 1.0f;
	m_pTable->transform.sca.z = 5.0f;

	//Scale Rebords
	m_pPledges1->transform.sca.x = 1.0f;
	m_pPledges1->transform.sca.y = 2.0f;
	m_pPledges1->transform.sca.z = 5.0f;

	m_pPledges2->transform.sca.x = 1.0f;
	m_pPledges2->transform.sca.y = 2.0f;
	m_pPledges2->transform.sca.z = 5.0f;

	//Scale Puck

	m_pPuck.entity->transform.sca.x = 0.5f;
	m_pPuck.entity->transform.sca.y = 1.0f;
	m_pPuck.entity->transform.sca.z = 0.5f;

	//Camera

	cpuEngine.GetCamera()->transform.pos.x = 0.0f;
	cpuEngine.GetCamera()->transform.pos.y = 4.2f;
	cpuEngine.GetCamera()->transform.pos.z = -5.0f;

	cpuEngine.GetCamera()->transform.LookAt(0.0f, 0.0f, 0.0f);

}

void App::OnUpdate()
{
	float dt = cpuTime.delta;
}

void App::OnExit()
{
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

		// Ray cast
		cpu_ray ray;
		cpuEngine.GetCursorRay(ray);
		cpu_hit hit;
		cpu_entity* pEntity = cpuEngine.HitEntity(hit, ray);
		if (pEntity)
		{
			info += "\nHIT: ";
			info += CPU_STR(pEntity->index).c_str();
		}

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