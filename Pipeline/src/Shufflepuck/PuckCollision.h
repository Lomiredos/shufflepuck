#pragma once
#include <optional>
#include "Puck.h"

struct MovingCircle {
	XMFLOAT2 lastPos;
	XMFLOAT2 newPos;
	float radius;
};

struct SweepHit {
	float t;
	XMFLOAT2 normal;
};

// Premier instant de contact (0..1) entre deux cercles en mouvement sur la frame.
std::optional<SweepHit> sweepCircleCircle(const MovingCircle& _a, const MovingCircle& _b);

// Fait rebondir le palet sur un cercle (poignee) et met a jour sa position/vitesse.
GoalInfo resolvePuckCollision(Puck& _puck, MovingCircle& _puckCircle, const MovingCircle& _other, const XMFLOAT2& _otherVelocity, float _dt);
