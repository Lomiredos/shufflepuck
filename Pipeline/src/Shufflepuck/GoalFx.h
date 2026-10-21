#pragma once

struct cpu_particle_emitter;

// Effets d'un but : gerbe de particules et vibration de la manette.
class GoalFx {
public:
	void create(const XMFLOAT3& _pos);
	void trigger(bool _playerConceded);
	void update(float _dt);
	void stop();

private:
	cpu_particle_emitter* m_pEmitter = nullptr;
	float m_timer = 0.f;

	void setColor(const XMFLOAT3& _min, const XMFLOAT3& _max);
};
