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

std::optional<SweepHit> sweepCircleCircle(const MovingCircle& _a, const MovingCircle& _b);

GoalInfo resolvePuckCollision(Puck& _puck, MovingCircle& _puckCircle, const MovingCircle& _other, const XMFLOAT2& _otherVelocity, float _dt);
