#include "pch.h"
#include "GameScene.h"

void GameScene::OnStart()
{


	//Font
	m_font.Create(cpuDevice.GetHeight() <= 512 ? 14 : 28);

	m_mesh["RedCube"].CreateCube(0.5f, CPU_RED);
	m_mesh["BlueCube"].CreateCube(0.5f, CPU_BLUE);
	m_mesh["WhiteCylinder"].CreateCylinder(0.1f, 0.2f, 32, true, true, CPU_WHITE);
	m_mesh["GreenCylinder"].CreateCylinder(0.1f, 0.2f, 32, true, true, CPU_GREEN);

	cpu_entity* table = cpuEngine.CreateEntity();
	table->pMesh = &m_mesh["RedCube"];

	//Scale Table
	table->transform.sca.x = 3.0f;
	table->transform.sca.y = 1.0f;
	table->transform.sca.z = 5.0f;


	//scale de la table / 2
	m_min = { -1.5f, -2.5f };
	m_max = { 1.5f, 2.5f };

	m_playershuffle = cpuEngine.CreateEntity();
	m_playershuffle->pMesh = &m_mesh["WhiteCylinder"];
	m_playershuffle->transform.pos.y = 0.7f;

	m_puck.entity = cpuEngine.CreateEntity();
	m_puck.entity->pMesh = &m_mesh["GreenCylinder"];
	m_puck.entity->transform.pos.y = 0.7f;
	m_puck.entity->transform.pos.z = -1.f;
	m_puck.setMinMax(m_min, m_max);

	//Camera
	cpuEngine.GetCamera()->transform.pos.x = 0.0f;
	cpuEngine.GetCamera()->transform.pos.y = 6.2f;
	cpuEngine.GetCamera()->transform.pos.z = -7.0f;
	cpuEngine.GetCamera()->transform.LookAt(0.0f, 0.0f, 0.0f);

	//Color
	cpuEngine.m_skyColor = { 0.f,0.f,0.f };
	cpuEngine.m_groundColor = { 0.f,0.f,0.f };


	//hide cursor
	m_emptyTexture = new cpu_texture();
	cpuEngine.SetCursor(m_emptyTexture);

}

void GameScene::OnUpdate()
{
	float dt = cpuTime.delta;


	XMFLOAT2 mousePos;
	cpuEngine.GetCursor(mousePos);

	XMFLOAT2 deltaMousePos;
	DirectX::XMStoreFloat2(&deltaMousePos, XMLoadFloat2(&m_lastMousePos) - XMLoadFloat2(&mousePos));
	m_lastMousePos = mousePos;


	deltaMousePos.x /= 100;
	deltaMousePos.y /= 100;

	m_playershuffle->transform.pos.x = std::clamp(m_playershuffle->transform.pos.x -= deltaMousePos.x, m_min.x, m_max.x);
	m_playershuffle->transform.pos.z = std::clamp(m_playershuffle->transform.pos.z += deltaMousePos.y, m_min.y, (m_min.y + m_max.y) / 2); // que la moitier du terrain
	
	m_puck.update();
}

void GameScene::OnExit()
{
	delete(m_emptyTexture);
	if (m_actualEnemy) {
		delete(m_actualEnemy);
	}
}

void GameScene::OnRender(int pass)
{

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
