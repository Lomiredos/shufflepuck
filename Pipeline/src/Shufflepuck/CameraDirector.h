#pragma once
#include <deque>
#include <functional>
#include <optional>

// Un deplacement de camera : position et/ou point vise, puis callback optionnel a la fin.
struct CameraMove {
	std::optional<XMFLOAT3> endPos;
	std::optional<XMFLOAT3> endLookAt;
	std::function<void()> onDone;
};

// Joue une file de deplacements de camera, l'un apres l'autre.
class CameraDirector {
public:
	void place(const XMFLOAT3& _pos, const XMFLOAT3& _lookAt);
	void lookAt(const XMFLOAT3& _target);
	void queue(const CameraMove& _move);
	bool isBusy() const { return m_moves.empty() == false; }

	void update(float _dt);

	// Camera libre au clavier, uniquement en Debug.
	void updateDebug();

private:
	std::deque<CameraMove> m_moves;
	XMFLOAT3 m_lookAt = { 0.f, 0.f, 0.f };

	XMFLOAT3 m_startPos = { 0.f, 0.f, 0.f };
	XMFLOAT3 m_startLookAt = { 0.f, 0.f, 0.f };
	float m_tPos = 0.f;
	float m_tLookAt = 0.f;
};
