#include "pch.h"
#include "MeshUtils.h"

void createRoundedBox(cpu_mesh& mesh, float halfX, float halfY, float halfZ, float radius, int segments, XMFLOAT3 color)
{
	mesh.Clear();

	radius = std::clamp(radius, 0.f, std::min(halfX, halfZ));
	segments = std::max(segments, 1);

	std::vector<XMFLOAT2> outline;
	const XMFLOAT2 centers[4] = {
		{  halfX - radius,  halfZ - radius },
		{ -halfX + radius,  halfZ - radius },
		{ -halfX + radius, -halfZ + radius },
		{  halfX - radius, -halfZ + radius },
	};
	for (int c = 0; c < 4; ++c)
	{
		float start = c * XM_PIDIV2;
		for (int i = 0; i <= segments; ++i)
		{
			float a = start + XM_PIDIV2 * i / segments;
			outline.push_back({ centers[c].x + cosf(a) * radius, centers[c].y + sinf(a) * radius });
		}
	}

	auto uvOf = [&](float x, float z) -> XMFLOAT2 {
		return { (x + halfX) / (2.f * halfX), (halfZ - z) / (2.f * halfZ) };
	};

	XMFLOAT3 topCenter = { 0.f, halfY, 0.f };
	XMFLOAT3 bottomCenter = { 0.f, -halfY, 0.f };
	XMFLOAT2 centerUV = uvOf(0.f, 0.f);

	int count = (int)outline.size();
	mesh.vertices.reserve(mesh.vertices.size() + count * 12);

	for (int i = 0; i < count; ++i)
	{
		XMFLOAT2 p = outline[i];
		XMFLOAT2 n = outline[(i + 1) % count];

		XMFLOAT3 pTop = { p.x, halfY, p.y };
		XMFLOAT3 nTop = { n.x, halfY, n.y };
		XMFLOAT3 pBottom = { p.x, -halfY, p.y };
		XMFLOAT3 nBottom = { n.x, -halfY, n.y };

		XMFLOAT2 pUV = uvOf(p.x, p.y);
		XMFLOAT2 nUV = uvOf(n.x, n.y);

		mesh.AddTriangle(topCenter, pTop, nTop, centerUV, pUV, nUV, color);			
		mesh.AddTriangle(bottomCenter, nBottom, pBottom, centerUV, nUV, pUV, color);	

		if (p.x != n.x || p.y != n.y)
			mesh.AddFace(pBottom, nBottom, nTop, pTop, pUV, nUV, nUV, pUV, color);
	}

	mesh.Optimize();
}

bool pushInsideRoundedRect(XMFLOAT2& pos, const XMFLOAT2& min, const XMFLOAT2& max, float radius, float margin, XMFLOAT2* outNormal)
{
	XMFLOAT2 a = { min.x + margin, min.y + margin };
	XMFLOAT2 b = { max.x - margin, max.y - margin };
	float r = std::max(radius - margin, 0.f);
	r = std::min(r, std::max(0.f, std::min(b.x - a.x, b.y - a.y) * 0.5f));

	XMFLOAT2 c = {
		std::clamp(pos.x, a.x + r, b.x - r),
		std::clamp(pos.y, a.y + r, b.y - r),
	};

	float dx = pos.x - c.x;
	float dy = pos.y - c.y;
	float len = sqrtf(dx * dx + dy * dy);
	if (len <= r)
		return false;

	XMFLOAT2 n = { dx / len, dy / len };
	pos = { c.x + n.x * r, c.y + n.y * r };
	if (outNormal)
		*outNormal = n;
	return true;
}
