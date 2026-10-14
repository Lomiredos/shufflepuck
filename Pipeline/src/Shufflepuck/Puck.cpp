#include "pch.h"
#include "Puck.h"
#include "MeshUtils.h"

float Puck::getPosX() const
{
	return entity->transform.pos.x;
}

float Puck::getPosZ() const
{
	return entity->transform.pos.z;
}

float Puck::getRatioX()
{
	float lenght = max.x - min.x;

	return (getPosX() + lenght / 2 ) /lenght;
}

float Puck::getRatioZ()
{
	float lenght = max.y - min.y;

	return (getPosZ() + lenght / 2 ) / lenght;
}

XMFLOAT2 Puck::getVelocity() const
{
	return velocity;
}

void Puck::setMinMax(const XMFLOAT2& _min, const XMFLOAT2& _max, float _cornerRadius) {
	min = _min;
	max = _max;
	cornerRadius = _cornerRadius;
}

GoalInfo Puck::update() {
	float dt = cpuTime.delta;

	entity->transform.pos.x += velocity.x*dt * speed;
	entity->transform.pos.z += velocity.y * dt * speed;

	// but que si on touche le plat
	bool inGoalWidth = entity->transform.pos.x >= min.x + cornerRadius && entity->transform.pos.x <= max.x - cornerRadius;
	if (inGoalWidth) {
		if (entity->transform.pos.z - m_size <= min.y && velocity.y < 0) {
			return GoalInfo::Player;
		}
		if (entity->transform.pos.z + m_size >= max.y && velocity.y > 0) {
			return GoalInfo::Enemy;
		}
	}

	XMFLOAT2 pos = { entity->transform.pos.x, entity->transform.pos.z };
	XMFLOAT2 normal;
	if (pushInsideRoundedRect(pos, min, max, cornerRadius, m_size, &normal)) {
		entity->transform.pos.x = pos.x;
		entity->transform.pos.z = pos.y;

		float dot = velocity.x * normal.x + velocity.y * normal.y;
		if (dot > 0) {
			velocity.x -= 2.f * dot * normal.x;
			velocity.y -= 2.f * dot * normal.y;
		}
	}

	speed *= 0.95f;
	
	if (speed <= 0.001f) speed = 0.f;
	
	return GoalInfo::None;
}




