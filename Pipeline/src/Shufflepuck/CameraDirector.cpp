#include "pch.h"
#include "CameraDirector.h"

static const float CAMERA_MOVE_DURATION = 1.f;
static const float CAMERA_ROTATE_DURATION = 1.f;

static XMFLOAT3 interpolate(const XMFLOAT3& _from, const XMFLOAT3& _to, float _t) {
	XMFLOAT3 result;
	XMStoreFloat3(&result, XMVectorLerp(XMLoadFloat3(&_from), XMLoadFloat3(&_to), _t));
	return result;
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

void CameraDirector::queue(const CameraMove& _move)
{
	m_moves.push_back(_move);
}

void CameraDirector::update(float _dt)
{
	if (m_moves.empty()) return;

	cpu_camera* cam = cpuEngine.GetCamera();
	CameraMove& move = m_moves.front();

	// Position et point vise s'interpolent en parallele, chacun sur sa propre duree
	if (move.endPos.has_value()) {
		if (m_tPos == 0.f)
			m_startPos = cam->transform.pos;
		m_tPos = std::min(m_tPos + _dt / CAMERA_MOVE_DURATION, 1.f);
		cam->transform.pos = interpolate(m_startPos, *move.endPos, m_tPos);
		if (move.endLookAt.has_value() == false)
			lookAt(m_lookAt);
		if (m_tPos >= 1.f) {
			m_tPos = 0.f;
			move.endPos = std::nullopt;
		}
	}

	if (move.endLookAt.has_value()) {
		if (m_tLookAt == 0.f)
			m_startLookAt = m_lookAt;
		m_tLookAt = std::min(m_tLookAt + _dt / CAMERA_ROTATE_DURATION, 1.f);
		lookAt(interpolate(m_startLookAt, *move.endLookAt, m_tLookAt));
		if (m_tLookAt >= 1.f) {
			m_tLookAt = 0.f;
			move.endLookAt = std::nullopt;
		}
	}

	if (move.endPos.has_value() == false && move.endLookAt.has_value() == false) {
		std::function<void()> onDone = std::move(move.onDone);
		m_moves.pop_front();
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
