#pragma once
#include <deque>
#include <functional>

struct CameraMove {
	XMFLOAT3 pos;
	XMFLOAT3 lookAt;
	float duration = 1.f;
	bool easeIn = true;
	bool easeOut = true;
	std::function<void()> onDone;
};

class CameraDirector {
public:
	void place(const XMFLOAT3& _pos, const XMFLOAT3& _lookAt);
	void lookAt(const XMFLOAT3& _target);

	void queue(const CameraMove& _move);
	void queueTo(const XMFLOAT3& _pos, const XMFLOAT3& _lookAt, float _speed, std::function<void()> _onDone = nullptr);
	void clear();

	bool isBusy() const { return m_moves.empty() == false; }
	XMFLOAT3 position() const;

	void update(float _dt);

	//debug
	void updateDebug();

private:
	std::deque<CameraMove> m_moves;
	XMFLOAT3 m_lookAt = { 0.f, 0.f, 0.f };

	XMFLOAT3 m_startPos = { 0.f, 0.f, 0.f };
	float m_startYaw = 0.f;
	float m_startPitch = 0.f;
	float m_t = 0.f;
	bool m_started = false;
};
