#include "pch.h"
#include "CameraDirector.h"

static const float MIN_MOVE_DURATION = 0.4f;

static XMFLOAT3 interpolate(const XMFLOAT3& _from, const XMFLOAT3& _to, float _t) {
	XMFLOAT3 result;
	XMStoreFloat3(&result, XMVectorLerp(XMLoadFloat3(&_from), XMLoadFloat3(&_to), _t));
	return result;
}

static float distance(const XMFLOAT3& _a, const XMFLOAT3& _b) {
	return XMVectorGetX(XMVector3Length(XMVectorSubtract(XMLoadFloat3(&_a), XMLoadFloat3(&_b))));
}

static void toYawPitch(const XMFLOAT3& _from, const XMFLOAT3& _to, float& _yaw, float& _pitch) {
	float dx = _to.x - _from.x;
	float dy = _to.y - _from.y;
	float dz = _to.z - _from.z;
	_yaw = atan2f(dx, dz);
	_pitch = atan2f(dy, sqrtf(dx * dx + dz * dz));
}

// sinon la cam fait un tour complet
static float angleDelta(float _from, float _to) {
	float delta = fmodf(_to - _from + XM_PI, XM_2PI);
	if (delta < 0.f) delta += XM_2PI;
	return delta - XM_PI;
}

static float ease(float _t, bool _in, bool _out) {
	if (_in && _out) return _t * _t * (3.f - 2.f * _t);
	if (_in) return 1.f - cosf(_t * XM_PIDIV2);
	if (_out) return sinf(_t * XM_PIDIV2);
	return _t;
}

void CameraDirector::place(const XMFLOAT3& _pos, const XMFLOAT3& _lookAt)
{
	cpuEngine.GetCamera()->transform.pos = _pos;
	lookAt(_lookAt);
}

void CameraDirector::lookAt(const XMFLOAT3& _target)
{
	m_lookAt = _target;
	cpuEngine.GetCamera()->transform.LookAt(_target.x, _target.y, _target.z);
}

XMFLOAT3 CameraDirector::position() const
{
	return cpuEngine.GetCamera()->transform.pos;
}

void CameraDirector::queue(const CameraMove& _move)
{
	m_moves.push_back(_move);
}

void CameraDirector::queueTo(const XMFLOAT3& _pos, const XMFLOAT3& _lookAt, float _speed, std::function<void()> _onDone)
{
	CameraMove move;
	move.pos = _pos;
	move.lookAt = _lookAt;
	move.onDone = _onDone;

	XMFLOAT3 from = position();
	if (m_moves.empty() == false) {
		// pas d'arret entre deux points
		CameraMove& previous = m_moves.back();
		previous.easeOut = false;
		move.easeIn = false;
		from = previous.pos;
	}
	move.duration = std::max(distance(from, _pos) / _speed, MIN_MOVE_DURATION);
	queue(move);
}

void CameraDirector::clear()
{
	m_moves.clear();
	m_t = 0.f;
	m_started = false;
}

void CameraDirector::update(float _dt)
{
	if (m_moves.empty()) return;

	cpu_camera* cam = cpuEngine.GetCamera();
	CameraMove& move = m_moves.front();

	if (m_started == false) {
		m_started = true;
		m_t = 0.f;
		m_startPos = cam->transform.pos;
		toYawPitch(m_startPos, m_lookAt, m_startYaw, m_startPitch);
	}

	m_t = std::min(m_t + _dt / move.duration, 1.f);
	float t = ease(m_t, move.easeIn, move.easeOut);

	XMFLOAT3 pos = interpolate(m_startPos, move.pos, t);
	cam->transform.pos = pos;

	// on tourne la cam au lieu de bouger le point regarde, sinon ca flip
	float endYaw, endPitch;
	toYawPitch(move.pos, move.lookAt, endYaw, endPitch);
	float yaw = m_startYaw + angleDelta(m_startYaw, endYaw) * t;
	float pitch = m_startPitch + (endPitch - m_startPitch) * t;
	XMFLOAT3 dir = { sinf(yaw) * cosf(pitch), sinf(pitch), cosf(yaw) * cosf(pitch) };
	lookAt({ pos.x + dir.x * 10.f, pos.y + dir.y * 10.f, pos.z + dir.z * 10.f });

	if (m_t >= 1.f) {
		lookAt(move.lookAt);
		std::function<void()> onDone = std::move(move.onDone);
		m_moves.pop_front();
		m_started = false;
		if (onDone) onDone();
	}
}

void CameraDirector::updateDebug()
{
#ifdef _DEBUG
	cpu_transform& t = cpuEngine.GetCamera()->transform;

	if (cpuInput.IsUp())    t.pos.z += 0.1f;
	if (cpuInput.IsDown())  t.pos.z -= 0.1f;
	if (cpuInput.IsLeft())  t.pos.x -= 0.1f;
	if (cpuInput.IsRight()) t.pos.x += 0.1f;

	if (cpuInput.vi.IsKey(VK_SPACE)) t.pos.y += 0.1f;
	if (cpuInput.vi.IsKey('C'))      t.pos.y -= 0.1f;

	if (cpuInput.vi.IsKey('U')) t.AddYPR(0.f, -0.01f, 0.f);
	if (cpuInput.vi.IsKey('Y')) t.AddYPR(-0.01f, 0.f, 0.f);
	if (cpuInput.vi.IsKey('I')) t.AddYPR(0.f, 0.f, -0.01f);
#endif
}
