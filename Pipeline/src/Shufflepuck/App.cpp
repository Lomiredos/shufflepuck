#include "pch.h"



/*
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
*/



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

	float dt = cpuTime.delta;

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
