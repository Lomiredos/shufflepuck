#include "pch.h"
#include "Puck.h"
#include "MeshUtils.h"

static constexpr float FRICTION_PER_FRAME = 0.99f;
static constexpr float FRICTION_REFERENCE_FPS = 60.f;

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
	float length = max.x - min.x;

	return (getPosX() - min.x) / length;
}

float Puck::getRatioZ()
{
	float length = max.y - min.y;

	return (getPosZ() - min.y) / length;
}

XMFLOAT2 Puck::getVelocity() const
{
	return { dir.x * speed, dir.y * speed };
}

void Puck::setMinMax(const XMFLOAT2& _min, const XMFLOAT2& _max, float _cornerRadius, float _goalHalfWidth) {
	min = _min;
	max = _max;
	cornerRadius = _cornerRadius;
	goalHalfWidth = _goalHalfWidth;
}

GoalInfo Puck::constrain() {
	// but que si on touche le plat
	float goalCenter = (min.x + max.x) * 0.5f;
	bool inGoalWidth = fabsf(entity->transform.pos.x - goalCenter) <= goalHalfWidth - m_size;
	if (inGoalWidth) {
		if (entity->transform.pos.z - m_size <= min.y && dir.y < 0) {
			return GoalInfo::Player;
		}
		if (entity->transform.pos.z + m_size >= max.y && dir.y > 0) {
			return GoalInfo::Enemy;
		}
	}

	XMFLOAT2 pos = { entity->transform.pos.x, entity->transform.pos.z };
	XMFLOAT2 normal;
	if (pushInsideRoundedRect(pos, min, max, cornerRadius, m_size, &normal)) {
		entity->transform.pos.x = pos.x;
		entity->transform.pos.z = pos.y;

		float dot = dir.x * normal.x + dir.y * normal.y;
		if (dot > 0) {
			dir.x -= 2.f * dot * normal.x;
			dir.y -= 2.f * dot * normal.y;
		}
	}

	return GoalInfo::None;
}

GoalInfo Puck::update() {
	float dt = cpuTime.delta;

	entity->transform.pos.x += dir.x * dt * speed;
	entity->transform.pos.z += dir.y * dt * speed;

	GoalInfo info = constrain();
	if (info != GoalInfo::None)
		return info;

	speed *= powf(FRICTION_PER_FRAME, dt * FRICTION_REFERENCE_FPS);

	if (speed <= 0.001f) speed = 0.f;

	return GoalInfo::None;
}
