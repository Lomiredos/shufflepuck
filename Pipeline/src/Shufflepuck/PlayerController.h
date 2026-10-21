#pragma once

class PlayerController {
public:
	void reset();

	XMFLOAT2 readMovement(float _dt, float _tableWidth);

private:
	XMFLOAT2 m_lastMousePos = { 0.f, 0.f };
	XMFLOAT2 m_boostDir = { 0.f, 1.f };
	float m_boostTimer = 0.f;
	float m_boostCooldown = 0.f;

	void recenterMouse();
	XMFLOAT2 mouseMovement(float _tableWidth);
	XMFLOAT2 gamepadMovement(float _dt);
};
