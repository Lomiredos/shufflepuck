#pragma once

struct cpu_mesh;

void createRoundedBox(cpu_mesh& mesh, float halfX, float halfY, float halfZ, float radius, int segments = 8, XMFLOAT3 color = CPU_WHITE);

bool pushInsideRoundedRect(XMFLOAT2& pos, const XMFLOAT2& min, const XMFLOAT2& max, float radius, float margin, XMFLOAT2* outNormal = nullptr);
