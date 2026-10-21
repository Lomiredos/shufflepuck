#include "pch.h"
#include "Pablo.h"
#include "Puck.h"
#include "Enemy.h"
#include "MeshUtils.h"

//grave long (chi*nt) de passer par vector
static XMFLOAT2 add(const XMFLOAT2& a, const XMFLOAT2& b) { return { a.x + b.x, a.y + b.y }; }
static XMFLOAT2 sub(const XMFLOAT2& a, const XMFLOAT2& b) { return { a.x - b.x, a.y - b.y }; }
static XMFLOAT2 scale(const XMFLOAT2& a, float s) { return { a.x * s, a.y * s }; }
static float dot(const XMFLOAT2& a, const XMFLOAT2& b) { return a.x * b.x + a.y * b.y; }
static float length(const XMFLOAT2& a) { return sqrtf(dot(a, a)); }

static XMFLOAT2 normalize(const XMFLOAT2& a, const XMFLOAT2& fallback = { 0.f, -1.f }) {
	float len = length(a);
	if (len <= CPU_EPSILON) return fallback;
	return scale(a, 1.f / len);
}

static float distanceToSegment(const XMFLOAT2& p, const XMFLOAT2& a, const XMFLOAT2& b) {
	XMFLOAT2 ab = sub(b, a);
	float lenSq = dot(ab, ab);
	float t = lenSq > CPU_EPSILON ? std::clamp(dot(sub(p, a), ab) / lenSq, 0.f, 1.f) : 0.f;
	return length(sub(p, add(a, scale(ab, t))));
}
//


std::vector<XMFLOAT2> genererLemniscate(double a, int nbPointsTotal, float centerZ, float centerX) {
	std::vector<XMFLOAT2> points;
	points.reserve(nbPointsTotal);

	std::pair<double, double> intervalles[4] = {
		{0.0, -XM_PI / 4.0},
		{3.0 * XM_PI / 4.0, XM_PI},
		{XM_PI, 5.0 * XM_PI / 4.0},
		{XM_PI / 4.0, 0.0}
	};

	for (int i = 0; i < 4; ++i) {
		double start = intervalles[i].first;
		double end = intervalles[i].second;
		int ptsParSegment = nbPointsTotal / 4 + (i < nbPointsTotal % 4 ? 1 : 0);

		for (int j = 0; j < ptsParSegment; ++j) {
			double ratio = ptsParSegment > 1 ? (double)j / (ptsParSegment - 1) : 0.0;
			double t = start + ratio * (end - start);

			double cosValue = 2.0 * std::cos(2.0 * t);
			double r = a * std::sqrt(std::max(0.0, cosValue));

			XMFLOAT2 p;
			p.x = static_cast<float>(r * std::cos(t)) + centerX;
			p.y = static_cast<float>(r * std::sin(t)) + centerZ;

			points.push_back(p);
		}
	}

	return points;
}

Pablo::Pablo(shuffle* _pshuffle, Puck* _pPuck, shuffle* _pOpponent, float _shuffleRadius, const PabloTuning& _tuning) : Enemy(_pshuffle) {

	tuning = _tuning;
	pPuck = _pPuck;
	pOpponent = _pOpponent;
	shuffleRadius = _shuffleRadius;
	m_pFSM = cpuEngine.CreateFSM(this);
	m_pFSM->Add<StatePabloGlobal>();
	m_pFSM->Add<StatePabloAttack>();
	m_pFSM->Add<StatePabloControl>();
	m_pFSM->ToState(CPU_ID(StatePabloGlobal));

}

Pablo::~Pablo() {

	m_pFSM = cpuEngine.Release(m_pFSM);

}

//better getter
XMFLOAT2 Pablo::getPos() const {
	return { pshuffle->transform.pos.x, pshuffle->transform.pos.z };
}

XMFLOAT2 Pablo::getPuckPos() const {
	return { pPuck->getPosX(), pPuck->getPosZ() };
}

XMFLOAT2 Pablo::getPuckVelocity() const {
	return pPuck->getVelocity();
}

float Pablo::getContactDistance() const {
	return pPuck->m_size + shuffleRadius;
}

float Pablo::predictPuckX(float z) const {

	XMFLOAT2 pos = getPuckPos();
	XMFLOAT2 dir = normalize(pPuck->dir, { 0.f, 0.f });
	if (dir.y <= CPU_EPSILON || pos.y >= z) return pos.x;

	float left = pPuck->min.x + pPuck->m_size;
	float right = pPuck->max.x - pPuck->m_size;
	float width = right - left;
	if (width <= CPU_EPSILON) return pos.x;

	float x = pos.x + dir.x * (z - pos.y) / dir.y - left;
	float period = 2.f * width;
	x = fmodf(x, period);
	if (x < 0.f) x += period;
	if (x > width) x = period - x;
	return left + x;
}

void Pablo::clampToZone(XMFLOAT2& pos) const {
	float middle = (pPuck->min.y + pPuck->max.y) * 0.5f;
	pos.y = std::max(pos.y, middle + shuffleRadius);
	pushInsideRoundedRect(pos, pPuck->min, pPuck->max, pPuck->cornerRadius, shuffleRadius);
}

void Pablo::setPaused(bool _paused) {
	m_paused = _paused;
	velocity = { 0.f, 0.f };
}

void Pablo::applyVelocity(float dt) {
	if (m_paused) {
		velocity = { 0.f, 0.f };
		return;
	}

	XMFLOAT2 pos = getPos();
	XMFLOAT2 next = add(pos, scale(velocity, dt));
	XMFLOAT2 clamped = next;
	clampToZone(clamped);
	if (dt > CPU_EPSILON && (clamped.x != next.x || clamped.y != next.y))
		velocity = scale(sub(clamped, pos), 1.f / dt);
	pshuffle->transform.pos.x = clamped.x;
	pshuffle->transform.pos.z = clamped.y;
}

void Pablo::steerVelocity(const XMFLOAT2& desiredVelocity, float acceleration, float dt) {
	XMFLOAT2 delta = sub(desiredVelocity, velocity);
	float deltaLength = length(delta);
	float maxDelta = acceleration * dt;
	if (deltaLength > maxDelta && deltaLength > CPU_EPSILON)
		delta = scale(delta, maxDelta / deltaLength);
	velocity = add(velocity, delta);
	applyVelocity(dt);
}

void Pablo::steerTo(const XMFLOAT2& target, float maxSpeed, float acceleration, float dt) {
	XMFLOAT2 clampedTarget = target;
	clampToZone(clampedTarget);

	XMFLOAT2 toTarget = sub(clampedTarget, getPos());
	float distance = length(toTarget);

	XMFLOAT2 desired = { 0.f, 0.f };
	if (distance > CPU_EPSILON) {
		float speed = std::min(maxSpeed, sqrtf(2.f * acceleration * distance));
		if (dt > CPU_EPSILON)
			speed = std::min(speed, distance / dt);
		desired = scale(toTarget, speed / distance);
	}
	steerVelocity(desired, acceleration, dt);
}



//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void StatePabloGlobal::OnEnter(Pablo& cur, int from, void* pParam) {

	constexpr int lemniscatePoints = 64;

	if (m_isInit == false) {
		float centerX = (cur.pPuck->min.x + cur.pPuck->max.x) * 0.5f;
		float centerZ = (cur.pPuck->min.y + cur.pPuck->max.y) * 0.5f + cur.tuning.idle.lemniscateOffsetZ;
		m_points = genererLemniscate(cur.tuning.idle.lemniscateSize, lemniscatePoints, centerZ, centerX);
		m_isInit = true;
	}

	XMFLOAT2 pos = cur.getPos();
	float best = FLT_MAX;
	for (int i = 0; i < (int)m_points.size(); ++i) {
		float d = length(sub(m_points[i], pos));
		if (d < best) {
			best = d;
			m_index = i;
		}
	}
}

void StatePabloGlobal::OnExecute(Pablo& cur) {

	constexpr float waypointDistance = 0.35f;

	float dt = cpuTime.delta;

	if (cur.pPuck == nullptr) return;

	if (cur.pPuck->getRatioZ() > 0.5f)
	{
		if (cur.getPuckVelocity().y > cur.tuning.control.enterSpeedY)
			cur.GetFSM()->ToState(CPU_ID(StatePabloControl));
		else
			cur.GetFSM()->ToState(CPU_ID(StatePabloAttack));
		return;
	}

	if (cur.pshuffle == nullptr || m_points.empty()) return;

	XMFLOAT2 toTarget = sub(m_points[m_index], cur.getPos());
	if (length(toTarget) < waypointDistance) {
		m_index = (m_index + 1) % (int)m_points.size();
		toTarget = sub(m_points[m_index], cur.getPos());
	}

	cur.steerVelocity(scale(normalize(toTarget, { 0.f, 0.f }), cur.tuning.idle.speed), cur.tuning.idle.acceleration, dt);

}

void StatePabloGlobal::OnExit(Pablo& cur, int to) {

}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void StatePabloControl::OnEnter(Pablo& cur, int from, void* pParam) {

}

void StatePabloControl::OnExecute(Pablo& cur) {

	constexpr float cushionDistance = 1.5f;
	constexpr float cushionAlignGain = 6.f;
	constexpr float defenseMargin = 0.5f;

	const PabloTuning::Control& tuning = cur.tuning.control;
	float dt = cpuTime.delta;

	if (cur.pPuck == nullptr) return;
	if (cur.pPuck->getRatioZ() < 0.5f) {
		cur.GetFSM()->ToState(CPU_ID(StatePabloGlobal));
		return;
	}

	XMFLOAT2 puckVelocity = cur.getPuckVelocity();
	if (puckVelocity.y < tuning.exitSpeedY) {
		cur.GetFSM()->ToState(CPU_ID(StatePabloAttack));
		return;
	}

	XMFLOAT2 pos = cur.getPos();
	XMFLOAT2 puckPos = cur.getPuckPos();
	float contact = cur.getContactDistance();
	float gap = pos.y - puckPos.y;

	if (gap > 0.f && gap < contact + cushionDistance) {
		float alignX = std::clamp((cur.predictPuckX(pos.y) - pos.x) * cushionAlignGain, -tuning.speed, tuning.speed);
		XMFLOAT2 desired = { alignX, puckVelocity.y * tuning.cushionFactor };
		cur.steerVelocity(desired, tuning.acceleration, dt);
		return;
	}

	XMFLOAT2 min = cur.pPuck->min;
	XMFLOAT2 max = cur.pPuck->max;
	float defenseZ = min.y + (max.y - min.y) * tuning.defenseZRatio;
	defenseZ = std::max(defenseZ, puckPos.y + contact + defenseMargin);
	defenseZ = std::min(defenseZ, max.y - cur.shuffleRadius - defenseMargin);

	cur.steerTo({ cur.predictPuckX(defenseZ), defenseZ }, tuning.speed, tuning.acceleration, dt);

}

void StatePabloControl::OnExit(Pablo& cur, int to) {

}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

XMFLOAT2 StatePabloAttack::chooseAim(const Pablo& cur) const {

	constexpr int aimCandidates = 5;
	constexpr float reachTolerance = 0.25f;

	XMFLOAT2 puckPos = cur.getPuckPos();
	float puckRadius = cur.pPuck->m_size;
	XMFLOAT2 min = cur.pPuck->min;
	XMFLOAT2 max = cur.pPuck->max;
	float corner = cur.pPuck->cornerRadius;

	float goalZ = min.y;
	float goalCenter = (min.x + max.x) * 0.5f;
	float goalHalfWidth = std::max(0.f, cur.pPuck->goalHalfWidth - 2.f * puckRadius);
	float goalLeft = goalCenter - goalHalfWidth;
	float goalRight = goalCenter + goalHalfWidth;
	float leftWall = min.x + puckRadius;
	float rightWall = max.x - puckRadius;

	bool hasOpponent = cur.pOpponent != nullptr;
	XMFLOAT2 opponent = hasOpponent ? XMFLOAT2{ cur.pOpponent->transform.pos.x, cur.pOpponent->transform.pos.z } : XMFLOAT2{ 0.f, 0.f };

	XMFLOAT2 bestAim = { 0.f, goalZ };
	float bestScore = -FLT_MAX;

	for (int i = 0; i < aimCandidates; ++i) {
		float x = goalLeft + (goalRight - goalLeft) * i / (aimCandidates - 1);

		for (int bank = 0; bank < 3; ++bank) {
			XMFLOAT2 aim = { x, goalZ };
			float wall = 0.f;
			if (bank == 1) wall = leftWall;
			if (bank == 2) wall = rightWall;
			if (bank != 0) {
				aim.x = 2.f * wall - x;
				float t = (wall - puckPos.x) / (aim.x - puckPos.x);
				float bounceZ = puckPos.y + t * (aim.y - puckPos.y);
				if (t <= 0.f || t >= 1.f || bounceZ < min.y + corner + puckRadius) continue;
			}

			XMFLOAT2 dir = normalize(sub(aim, puckPos));
			XMFLOAT2 strikePos = sub(puckPos, scale(dir, cur.getContactDistance() + cur.tuning.attack.windupDistance));
			XMFLOAT2 reachable = strikePos;
			cur.clampToZone(reachable);
			if (length(sub(reachable, strikePos)) > reachTolerance) continue;

			float score = 0.f;
			if (hasOpponent) {
				score = distanceToSegment(opponent, puckPos, aim);
				if (bank != 0) {
					XMFLOAT2 mirrored = { 2.f * wall - opponent.x, opponent.y };
					score = std::min(score, distanceToSegment(mirrored, puckPos, aim));
				}
			}
			if (bank != 0) score -= cur.tuning.attack.bankPenalty;

			if (score > bestScore) {
				bestScore = score;
				bestAim = aim;
			}
		}
	}

	return bestAim;
}

void StatePabloAttack::startStrike(Pablo& cur, const XMFLOAT2& dir) {
	m_phase = Phase::Strike;
	m_timer = 0.f;
	m_strikeDir = dir;
	m_strikePuckSpeedY = cur.getPuckVelocity().y;
}

void StatePabloAttack::OnEnter(Pablo& cur, int from, void* pParam) {

	m_phase = Phase::Approach;
	m_timer = 0.f;
	m_aimTimer = 0.f;

}

void StatePabloAttack::OnExecute(Pablo& cur) {

	constexpr float strikeDuration = 0.4f;
	constexpr float strikeHitSpeedChange = 2.f;
	constexpr float strikeReadyDistance = 0.25f;
	constexpr float approachTimeout = 3.f;

	const PabloTuning::Attack& tuning = cur.tuning.attack;
	float dt = cpuTime.delta;

	if (cur.pPuck == nullptr) return;
	if (cur.pPuck->getRatioZ() < 0.5f) {
		cur.GetFSM()->ToState(CPU_ID(StatePabloGlobal));
		return;
	}

	XMFLOAT2 pos = cur.getPos();
	XMFLOAT2 puckPos = cur.getPuckPos();
	XMFLOAT2 puckVelocity = cur.getPuckVelocity();
	float contact = cur.getContactDistance();
	m_timer += dt;

	if (m_phase == Phase::Recover) {
		cur.steerVelocity({ 0.f, 0.f }, tuning.approachAcceleration, dt);
		if (m_timer > strikeDuration) {
			m_phase = Phase::Approach;
			m_timer = 0.f;
			m_aimTimer = 0.f;
		}
		return;
	}

	if (m_phase == Phase::Strike) {
		XMFLOAT2 through = add(puckPos, scale(m_strikeDir, contact));
		cur.steerVelocity(scale(normalize(sub(through, pos), m_strikeDir), tuning.strikeSpeed), tuning.strikeAcceleration, dt);

		bool hit = puckVelocity.y < m_strikePuckSpeedY - strikeHitSpeedChange;
		bool passed = dot(sub(pos, puckPos), m_strikeDir) > 0.f;
		if (hit || passed || m_timer > strikeDuration) {
			m_phase = Phase::Recover;
			m_timer = 0.f;
		}
		return;
	}

	if (puckVelocity.y > cur.tuning.control.enterSpeedY) {
		cur.GetFSM()->ToState(CPU_ID(StatePabloControl));
		return;
	}

	if (puckVelocity.y < -cur.tuning.control.enterSpeedY) {
		XMFLOAT2 min = cur.pPuck->min;
		XMFLOAT2 max = cur.pPuck->max;
		float defenseZ = min.y + (max.y - min.y) * cur.tuning.control.defenseZRatio;
		cur.steerTo({ puckPos.x, defenseZ }, tuning.approachSpeed, tuning.approachAcceleration, dt);
		return;
	}

	m_aimTimer -= dt;
	if (m_aimTimer <= 0.f) {
		m_aim = chooseAim(cur);
		m_aimTimer = tuning.aimRefresh;
	}

	XMFLOAT2 dir = normalize(sub(m_aim, puckPos));
	XMFLOAT2 strikePos = sub(puckPos, scale(dir, contact + tuning.windupDistance));
	XMFLOAT2 rel = sub(pos, puckPos);
	float along = dot(rel, dir);
	bool behind = along <= -contact * 0.5f;

	XMFLOAT2 target = strikePos;
	if (!behind) {
		XMFLOAT2 perp = { -dir.y, dir.x };
		float side = dot(rel, perp) >= 0.f ? 1.f : -1.f;
		target = sub(add(puckPos, scale(perp, side * (contact + cur.shuffleRadius))), scale(dir, contact));
	}

	cur.steerTo(target, tuning.approachSpeed, tuning.approachAcceleration, dt);

	XMFLOAT2 reachableStrikePos = strikePos;
	cur.clampToZone(reachableStrikePos);
	if (behind && length(sub(cur.getPos(), reachableStrikePos)) < strikeReadyDistance)
		startStrike(cur, dir);
	else if (m_timer > approachTimeout)
		startStrike(cur, normalize(sub(puckPos, cur.getPos())));

}

void StatePabloAttack::OnExit(Pablo& cur, int to) {

}
