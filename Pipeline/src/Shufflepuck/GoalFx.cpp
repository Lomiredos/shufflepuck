#include "pch.h"
#include "GoalFx.h"

static const int MAX_PARTICLES = 100000;
static const float PARTICLE_DURATION = 1.f;
static const float GOAL_RUMBLE_CONCEDED = 1.f;
static const float GOAL_RUMBLE_SCORED = 0.5f;
static const float GOAL_RUMBLE_DURATION = 0.4f;

void GoalFx::create(const XMFLOAT3& _pos)
{
	cpuEngine.GetParticleData()->Create(MAX_PARTICLES);

	m_pEmitter = cpuEngine.CreateParticleEmitter();
	m_pEmitter->active = false;
	m_pEmitter->rate = 1.0f;
	m_pEmitter->pos = _pos;
	m_pEmitter->durationMax = 1.0f;
	m_pEmitter->spread = 1.0f;
	m_pEmitter->spawnRadius = 15.f;
}

void GoalFx::setColor(const XMFLOAT3& _min, const XMFLOAT3& _max)
{
	m_pEmitter->colorMin = _min;
	m_pEmitter->colorMax = _max;
}

void GoalFx::trigger(bool _playerConceded)
{
	if (_playerConceded)
		setColor({ 0, 0, 0 }, { 255, 0, 0 });
	else
		setColor({ 0, 0, 255 }, { 0, 255, 0 });

	m_pEmitter->active = true;
	m_timer = PARTICLE_DURATION;

	float rumble = _playerConceded ? GOAL_RUMBLE_CONCEDED : GOAL_RUMBLE_SCORED;
	cpuInput.xi.ForceFeedback(rumble, rumble, GOAL_RUMBLE_DURATION);
}

void GoalFx::update(float _dt)
{
	if (m_timer <= 0.f) return;

	m_timer -= _dt;
	if (m_timer <= 0.f)
		m_pEmitter->active = false;
}

void GoalFx::stop()
{
	if (m_pEmitter) m_pEmitter->active = false;
	m_timer = 0.f;
	cpuInput.xi.ResetForceFeedback();
}
