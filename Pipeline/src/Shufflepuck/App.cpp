#include "pch.h"


#include <iostream>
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

	//XMFLOAT2 tl = { 0.0f, 0.0f };					// top-left
	//XMFLOAT2 tr = { 1.0f, 0.0f };					// top-right
	//XMFLOAT2 br = { 1.0f, 1.0f };                 // bottom-right
	//XMFLOAT2 bl = { 0.0f, 1.0f };					// bottom-left

	//Table
	m_cubeMeshR.CreateCube(0.5f, CPU_RED);
	m_cubeMeshB.CreateCube(0.5f, CPU_BLUE);
	m_cylinderMesh.CreateCylinder(0.1f, 0.2f, 32);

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


	m_shuffle = cpuEngine.CreateEntity();
	m_shuffle->pMesh = &m_cylinderMesh;
	m_shuffle->transform.pos.y = 1.f;

	//Camera

	cpuEngine.GetCamera()->transform.pos.x = 0.0f;
	cpuEngine.GetCamera()->transform.pos.y = 6.2f;
	cpuEngine.GetCamera()->transform.pos.z = -7.0f;

	cpuEngine.GetCamera()->transform.LookAt(0.0f, 0.0f, 0.0f);
	cpuEngine.SetCursor(m_pemptyTexMex);

}

void App::OnUpdate()
{
	float dt = cpuTime.delta;

	XMFLOAT2 mousePos;
	cpuEngine.GetCursor(mousePos);

	XMFLOAT2 deltaMousePos;
	XMStoreFloat2(&deltaMousePos, XMLoadFloat2(&m_lastMousePos) - XMLoadFloat2(&mousePos));
	XMFLOAT2 zz(cpuEngine.GetWindow()->GetWidth() / 2, cpuEngine.GetWindow()->GetHeight() / 2);
	m_lastMousePos = zz;
	cpuEngine.SetCursor(zz);
	deltaMousePos.x /= 100;
	deltaMousePos.y /= 100;

	m_shuffle->transform.pos.x = std::min(std::max(m_pTable->transform.pos.x - m_pTable->transform.sca.x +1.5f, m_shuffle->transform.pos.x -= deltaMousePos.x), m_pTable->transform.pos.x + m_pTable->transform.sca.x -1.5f);
	m_shuffle->transform.pos.z = std::min(std::max(m_pTable->transform.pos.z - m_pTable->transform.sca.z + 2.f, m_shuffle->transform.pos.z += deltaMousePos.y), m_pTable->transform.pos.z -1);

}

void App::OnExit()
{
	delete(m_pemptyTexMex);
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