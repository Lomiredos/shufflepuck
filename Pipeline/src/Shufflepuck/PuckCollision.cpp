#include "pch.h"
#include "PuckCollision.h"

static const float epsilon = 1e-6f;
static const float RESTITUTION = 0.9f;

std::optional<SweepHit> sweepCircleCircle(const MovingCircle& _a, const MovingCircle& _b) {

	XMVECTOR P0; // position de depart de _a - pos de depart de _b
	P0 = XMVectorSubtract(XMLoadFloat2(&_a.lastPos), XMLoadFloat2(&_b.lastPos));

	XMVECTOR D; // deplacement relatif
	{
		XMVECTOR Da; // deplacement A
		XMVECTOR Db; // deplacement B
		Da = XMVectorSubtract(XMLoadFloat2(&_a.newPos), XMLoadFloat2(&_a.lastPos));
		Db = XMVectorSubtract(XMLoadFloat2(&_b.newPos), XMLoadFloat2(&_b.lastPos));

		D = XMVectorSubtract(Da, Db);
	}
	float R = _a.radius + _b.radius; //somme de rayons

	float a = XMVectorGetX(XMVector2LengthSq(D));
	float b = 2.0f * XMVectorGetX(XMVector2Dot(P0, D));
	float c = XMVectorGetX(XMVector2LengthSq(P0)) - R * R;

	if (a < epsilon) return std::nullopt;
	if (c <= 0.0f)   return std::nullopt;

	float delta = b * b - 4.0f * a * c;
	if (delta < 0.0f) return std::nullopt;

	float t = (-b - std::sqrt(delta)) / (2.0f * a);
	if (t < 0.0f || t > 1.0f) return std::nullopt;

	XMVECTOR BtoA = XMVectorMultiplyAdd(D, XMVectorReplicate(t), P0);
	XMVECTOR n = XMVector2Normalize(XMVectorNegate(BtoA));

	SweepHit hit;
	hit.t = t;
	XMStoreFloat2(&hit.normal, n);
	return hit;
}

GoalInfo resolvePuckCollision(Puck& _puck, MovingCircle& _puckCircle, const MovingCircle& _other, const XMFLOAT2& _otherVelocity, float _dt)
{
	XMVECTOR n;
	XMVECTOR contactPos;
	float remainingTime = 0.0f;
	bool swept = false;

	if (std::optional<SweepHit> hit = sweepCircleCircle(_puckCircle, _other); hit.has_value())
	{
		n = XMLoadFloat2(&hit->normal);
		contactPos = XMVectorLerp(XMLoadFloat2(&_puckCircle.lastPos), XMLoadFloat2(&_puckCircle.newPos), hit->t);
		remainingTime = (1.0f - hit->t) * _dt;
		swept = true;
	}
	else
	{
		XMVECTOR otherPos = XMLoadFloat2(&_other.newPos);
		XMVECTOR otherToPuck = XMVectorSubtract(XMLoadFloat2(&_puckCircle.newPos), otherPos);
		float distance = XMVectorGetX(XMVector2Length(otherToPuck));
		float R = _puckCircle.radius + _other.radius;
		if (distance >= R)
			return GoalInfo::None;

		if (distance > epsilon)
			n = XMVectorScale(otherToPuck, -1.0f / distance);
		else
			n = XMVectorSet(0.f, _other.newPos.y < 0.f ? -1.f : 1.f, 0.f, 0.f);
		contactPos = XMVectorSubtract(otherPos, XMVectorScale(n, R));
	}

	XMVECTOR puckVel = XMVectorScale(XMLoadFloat2(&_puck.dir), _puck.speed);
	XMVECTOR vRel = XMVectorSubtract(puckVel, XMLoadFloat2(&_otherVelocity));

	float vn = XMVectorGetX(XMVector2Dot(vRel, n));

	if (swept && vn <= 0.0f) // les cercles se rapprochent si > 0, ils s'eloignent si < 0
		return GoalInfo::None;

	XMVECTOR newVel = puckVel;
	if (vn > 0.0f)
		newVel = XMVectorSubtract(puckVel, XMVectorScale(n, (1.0f + RESTITUTION) * vn));

	XMFLOAT2 finalPos;
	XMStoreFloat2(&finalPos, XMVectorMultiplyAdd(newVel, XMVectorReplicate(remainingTime), contactPos));
	_puck.entity->transform.pos.x = finalPos.x;
	_puck.entity->transform.pos.z = finalPos.y;

	float newSpeed = XMVectorGetX(XMVector2Length(newVel));
	if (newSpeed > epsilon)
	{
		_puck.speed = newSpeed;
		XMStoreFloat2(&_puck.dir, XMVectorScale(newVel, 1.0f / newSpeed));
	}
	else
	{
		_puck.speed = 0.0f;
	}

	GoalInfo info = _puck.constrain();
	_puckCircle.newPos = { _puck.getPosX(), _puck.getPosZ() };
	return info;
}
