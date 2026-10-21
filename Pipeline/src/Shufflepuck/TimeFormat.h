#pragma once
#include <cstdio>
#include <string>

// 75 -> "01:15", valeur negative -> "--:--"
inline std::string formatMinSec(int seconds)
{
	if (seconds < 0) return "--:--";
	char buffer[16];
	snprintf(buffer, sizeof(buffer), "%02d:%02d", seconds / 60, seconds % 60);
	return buffer;
}
