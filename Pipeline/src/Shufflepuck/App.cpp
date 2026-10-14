#include "pch.h"

#include "GameScene.h"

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
	m_sceneManager.setScene<GameScene>();
}

void App::OnUpdate()
{
	m_sceneManager.OnUpdate();
}

void App::OnExit()
{
	m_sceneManager.OnExit();
}

void App::OnRender(int pass)
{
	m_sceneManager.OnRender(pass);
}
