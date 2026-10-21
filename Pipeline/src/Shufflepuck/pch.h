#ifndef PCH_H
#define PCH_H

#ifdef _DEBUG
	#pragma comment(lib, "../../cpulib/lib/cpu-core-debug.lib")
	#pragma comment(lib, "../../cpulib/lib/cpu-engine-debug.lib")
	#pragma comment(lib, "../../cpulib/lib/cpu-render-debug.lib")
#else
	#pragma comment(lib, "../../cpulib/lib/cpu-core.lib")
	#pragma comment(lib, "../../cpulib/lib/cpu-engine.lib")
	#pragma comment(lib, "../../cpulib/lib/cpu-render.lib")
#endif

#include "TextTexture.h"


#include "../../cpulib/include/cpu-engine/cpu-engine.h"
#include "App.h"
#include "Puck.h"
#include "Enemy.h"
#include "SceneManager.h"
#include "GameScene.h"
#include "AnimationStockage.h"
#include <fstream>

#endif