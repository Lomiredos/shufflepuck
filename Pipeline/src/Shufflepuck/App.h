#pragma once
#include "SceneManager.h"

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

private:

	SceneManager m_sceneManager;
	inline static App* s_pApp = nullptr;

};

