#ifndef PCH_H
#define PCH_H

#ifdef _DEBUG
	#pragma comment(lib, "x64/Debug/cpu-core.lib")
	#pragma comment(lib, "x64/Debug/cpu-render.lib")
	#pragma comment(lib, "x64/Debug/cpu-engine.lib")
#else
	#pragma comment(lib, "x64/Release/cpu-core.lib")
	#pragma comment(lib, "x64/Release/cpu-render.lib")
	#pragma comment(lib, "x64/Release/cpu-engine.lib")
#endif

#include <iostream>

#include "../cpu-engine/cpu-engine.h"
#include "App.h"
#include "Puck.h"
#include "Enemy.h"


#endif