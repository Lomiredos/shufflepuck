#pragma once

#include "Puck.h"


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

private:
	inline static App* s_pApp = nullptr;


	XMFLOAT2 m_lastMousePos ={(float)cpuEngine.GetWindow()->GetWidth() / 2, (float)cpuEngine.GetWindow()->GetHeight() / 2};
	shuffle* m_shuffle;

	cpu_font m_font;
	Puck m_puck;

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

	
};

