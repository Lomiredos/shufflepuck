#pragma once
#include "pch.h"
#include "Puck.h"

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

private:
    inline static App* s_pApp = nullptr;

	cpu_font m_font;

	cpu_texture m_textureTable;
	cpu_texture m_Rebords;
	cpu_texture m_Puck;

	cpu_entity* m_pTable = nullptr;
	cpu_entity* m_pPledges1 = nullptr;
	cpu_entity* m_pPledges2 = nullptr;
	Puck m_pPuck;

	cpu_mesh m_meshTable;
	cpu_mesh m_meshPledges1;
	cpu_mesh m_meshPledges2;
	cpu_mesh m_meshPuck;

	cpu_material m_materialTable;
	cpu_material m_materialPledges;
	cpu_material m_materialPuck;

};

