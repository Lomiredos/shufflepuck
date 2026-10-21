#pragma once
#include "Enemy.h"
#include "Puck.h"

struct PabloTuning {
	struct Idle {
		float lemniscateSize = 2.2f;
		float lemniscateOffsetZ = 4.5f;
		float speed = 2.5f;
		float acceleration = 8.f;
	} idle;

	struct Control {
		float enterSpeedY = 2.f;
		float exitSpeedY = 1.f;
		float speed = 6.f;
		float acceleration = 20.f;
		float defenseZRatio = 0.8f;
		float cushionFactor = 0.45f;
	} control;

	struct Attack {
		float approachSpeed = 4.5f;
		float approachAcceleration = 18.f;
		float windupDistance = 0.7f;
		float strikeSpeed = 9.f;
		float strikeAcceleration = 70.f;
		float aimRefresh = 0.3f;
		float bankPenalty = 0.25f;
	} attack;
};

class Pablo : public Enemy {


public:
	~Pablo();
	Pablo(shuffle* _pshuffle, Puck* _pPuck, shuffle* _pOpponent, float _shuffleRadius, const PabloTuning& _tuning = PabloTuning());

	PabloTuning tuning;

	Puck* pPuck = nullptr;
	shuffle* pOpponent = nullptr;
	float shuffleRadius = 0.2f;

	XMFLOAT2 velocity = { 0.f, 0.f };

	cpu_fsm<Pablo>* GetFSM() const { return m_pFSM; }

	// la fsm tourne meme en pause, on bloque juste le deplacement
	void setPaused(bool _paused) override;

	XMFLOAT2 getPos() const;
	XMFLOAT2 getPuckPos() const;
	XMFLOAT2 getPuckVelocity() const;
	float getContactDistance() const;
	float predictPuckX(float z) const;

	void clampToZone(XMFLOAT2& pos) const;
	void steerTo(const XMFLOAT2& target, float maxSpeed, float acceleration, float dt);
	void steerVelocity(const XMFLOAT2& desiredVelocity, float acceleration, float dt);


private:
	cpu_fsm<Pablo>* m_pFSM = nullptr;
	bool m_paused = false;

	void applyVelocity(float dt);

};

struct StatePabloGlobal {
private:
	std::vector<XMFLOAT2> m_points;
	int m_index = 0;
	bool m_isInit = false;
public:
	void OnEnter(Pablo& cur, int from, void* pParam);
	void OnExecute(Pablo& cur);
	void OnExit(Pablo& cur, int to);
};

struct StatePabloControl {
public:
	void OnEnter(Pablo& cur, int from, void* pParam);
	void OnExecute(Pablo& cur);
	void OnExit(Pablo& cur, int to);
};

struct StatePabloAttack {
private:
	enum class Phase {
		Approach,
		Strike,
		Recover
	};

	Phase m_phase = Phase::Approach;
	float m_timer = 0.f;
	float m_aimTimer = 0.f;
	XMFLOAT2 m_aim = { 0.f, 0.f };
	XMFLOAT2 m_strikeDir = { 0.f, -1.f };
	float m_strikePuckSpeedY = 0.f;

	XMFLOAT2 chooseAim(const Pablo& cur) const;
	void startStrike(Pablo& cur, const XMFLOAT2& dir);

public:
	void OnEnter(Pablo& cur, int from, void* pParam);
	void OnExecute(Pablo& cur);
	void OnExit(Pablo& cur, int to);
};
