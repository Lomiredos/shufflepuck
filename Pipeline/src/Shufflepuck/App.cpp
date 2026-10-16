#include "pch.h"



cpu_hit CheckCollideFromTwoSphere(const cpu_sphere& _s1, const cpu_sphere& _s2) {
	cpu_hit data;
	data.dist = sqrt((_s1.center.x - _s2.center.x) * (_s1.center.x - _s2.center.x) + (_s1.center.z - _s2.center.z) * (_s1.center.z - _s2.center.z));
	data.pt = { _s1.center.x - _s2.center.x, 0, _s1.center.z - _s2.center.z };

	XMFLOAT2 pt = { data.pt.x, data.pt.z };

	DirectX::XMStoreFloat2(&pt, XMVector2Normalize(XMLoadFloat2(&pt)));
	data.pt = { -pt.x, 0, -pt.y };
	return data;
}


bool App::checkCapsuleSphereCollision(const Capsule& capsule)
{
	//Calcul du vecteur du segment (B - A)
	float segX = capsule.B.x - capsule.A.x;
	float segY = capsule.B.y - capsule.A.y;

	// Vecteur allant du point A au centre du cercle
	float toCircleX = m_puck.entity->transform.pos.x - capsule.A.x;
	float toCircleY = m_puck.entity->transform.pos.z - capsule.A.y;

	//Longueur au carré du segment 
	float segmentLengthSq = (segX * segX) + (segY * segY);

	if (segmentLengthSq == 0) segmentLengthSq = 0.000001f;

	float t = 0.0f;
	if (segmentLengthSq > 0.0f) {
		float dotProduct = (toCircleX * segX) + (toCircleY * segY);
		t = dotProduct / segmentLengthSq;
		t = std::clamp(t, 0.0f, 1.0f);
	}
	//Trouver le point le plus proche sur le segment
	float closestX = capsule.A.x + (segX * t);
	float closestY = capsule.A.y + (segY * t);

	//Calcul de la distance au carré entre le cercle et ce point proche
	float distX = m_puck.entity->transform.pos.x - closestX;
	float distY = m_puck.entity->transform.pos.z - closestY;

	float distanceSq = (distX * distX) + (distY * distY);

	//Comparaison avec la somme des rayons au carré
	float combinedRadius = capsule.radius + m_puck.m_size;

	return distanceSq <= (combinedRadius * combinedRadius);
}

float App::Strength(shuffle* shuffle)
{
	XMFLOAT2 posShuffle = { shuffle->transform.pos.x + dirSS.x * shuffle->sphere.radius, shuffle->transform.pos.z + dirSS.y * shuffle->sphere.radius };
	//XMFLOAT2 dir = { posShuffle.x - posPuck.x ,posShuffle.y - posPuck.y };

	float distSquared = posShuffle.x * posShuffle.x + posShuffle.y * posShuffle.y;

	return distSquared;
}

bool App::CollideCircle(shuffle* shuffle)
{
	XMFLOAT2 pos = { shuffle->transform.pos.x, shuffle->transform.pos.z };
	dirSP = { posPuck.x - pos.x, posPuck.y - pos.y };
	Collide = sqrt((posPuck.x - pos.x) * (posPuck.x - pos.x) + (posPuck.y - pos.y) * (posPuck.y - pos.y));
	Radius = m_puck.m_size + 0.2f;

	return Collide < Radius;
}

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

	XMFLOAT2 act = { m_playershuffle->transform.pos.x, m_playershuffle->transform.pos.z };
	XMFLOAT2 actEnemy = { m_enemyShuffle->transform.pos.x, m_enemyShuffle->transform.pos.z };

	float dt = cpuTime.delta;

	posPuck = { m_puck.entity->transform.pos.x, m_puck.entity->transform.pos.z };

	///////////////////////////////////////////////////////
	XMFLOAT2 mousePos;
	cpuEngine.GetCursor(mousePos);


	XMFLOAT2 deltaMousePos;
	DirectX::XMStoreFloat2(&deltaMousePos, XMLoadFloat2(&m_lastMousePos) - XMLoadFloat2(&mousePos));
	XMFLOAT2 zz(cpuEngine.GetWindow()->GetWidth() / 2, cpuEngine.GetWindow()->GetHeight() / 2);
	m_lastMousePos = zz;
	cpuEngine.SetCursor(zz);
	deltaMousePos.x /= 100;
	deltaMousePos.y /= 100;

	m_playershuffle->transform.pos.x = std::min(std::max(m_pTable->transform.pos.x - m_pTable->transform.sca.x + 1.5f, m_playershuffle->transform.pos.x -= deltaMousePos.x), m_pTable->transform.pos.x + m_pTable->transform.sca.x - 1.5f);
	m_playershuffle->transform.pos.z = std::min(std::max(m_pTable->transform.pos.z - m_pTable->transform.sca.z + 2.f, m_playershuffle->transform.pos.z += deltaMousePos.y), m_pTable->transform.pos.z - 1.f);

	if (CollideCircle(m_playershuffle))
	{
		float dif = Radius - Collide;
		m_puck.entity->transform.pos.x += dif * dirSP.x;
		m_puck.entity->transform.pos.z += dif * dirSP.y;
		//if (checkCapsuleSphereCollision({ {act.x, act.y}, {posPre.x, posPre.y}, m_playershuffle->sphere.radius }))
		m_puck.velocity = { dirSP.x, dirSP.y };
		m_puck.speed += dif * 25;
	}




	/*
	if (m_actualEnemy) {
		//hit = CheckCollideFromTwoSphere(m_enemyShuffle->sphere, m_puck.entity->sphere);
		if (checkCapsuleSphereCollision({ {actEnemy.x, act.y}, {posPreEnemy.x, posPreEnemy.y}, m_puck.m_size })) {
			dir = { actEnemy.x - posPre.x , actEnemy.y - posPre.y };
			float speed = Strength(m_enemyShuffle);
			m_puck.velocity = { dir.x, dir.y };
			m_puck.speed += speed;
		}
	}
	*/



	if (cpuInput.IsDownPressed()) {
		resetPos();
	}


	m_puck.update();
	posPre = act;
	posPreEnemy = actEnemy;
}

void App::resetPos() {
	m_puck.entity->transform.pos.y = 1.f;
	m_puck.entity->transform.pos.z = -1.5f;

	m_sceneManager.OnUpdate();

}

void App::OnExit()
{
	m_sceneManager.OnExit();
}

void App::OnRender(int pass)
{

	// YOUR CODE HERE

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


		XMFLOAT3 tint = { 1.0f, 1.0f, 0.8f };
		cpuDevice.DrawText(&m_font, info.c_str(), (int)(cpuDevice.GetWidth() * 0.5f), 10, CPU_TEXT_CENTER, &tint);
		break;
	}
	}

	m_sceneManager.OnRender(pass);

}
