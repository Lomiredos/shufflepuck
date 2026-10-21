#include "pch.h"
#include "PlayerController.h"

static const float epsilon = 1e-6f;
static const float PAD_SPEED = 6.f;
static const float BOOST_MULTIPLIER = 2.5f;
static const float BOOST_DURATION = 0.2f;
static const float BOOST_COOLDOWN = 0.6f;

void PlayerController::reset()
{
	recenterMouse();
	m_boostTimer = 0.f;
}

XMFLOAT2 PlayerController::readMovement(float _dt, float _tableWidth)
{
	XMFLOAT2 mouse = mouseMovement(_tableWidth);
	XMFLOAT2 pad = gamepadMovement(_dt);
	return { mouse.x + pad.x, mouse.y + pad.y };
}

void PlayerController::recenterMouse()
{
	XMFLOAT2 center = { cpuDevice.GetWidth() * 0.5f, cpuDevice.GetHeight() * 0.5f };
	cpuEngine.SetCursor(center);
	cpuEngine.GetCursor(m_lastMousePos);
}

XMFLOAT2 PlayerController::mouseMovement(float _tableWidth)
{
	XMFLOAT2 mousePos;
	cpuEngine.GetCursor(mousePos);

	XMFLOAT2 delta = { m_lastMousePos.x - mousePos.x, m_lastMousePos.y - mousePos.y };
	recenterMouse();

	// la largeur de l'ecran correspond a la largeur de la table
	float sensitivity = _tableWidth / cpuDevice.GetWidth();
	return { -delta.x * sensitivity, delta.y * sensitivity };
}

XMFLOAT2 PlayerController::gamepadMovement(float _dt)
{
	XMFLOAT2 stick = cpuInput.xi.GetLeftStick();
	float stickLength = sqrtf(stick.x * stick.x + stick.y * stick.y);
	if (stickLength > 1.f)
	{
		stick.x /= stickLength;
		stick.y /= stickLength;
		stickLength = 1.f;
	}

	m_boostTimer = std::max(0.f, m_boostTimer - _dt);
	m_boostCooldown = std::max(0.f, m_boostCooldown - _dt);

	bool boostPressed = cpuInput.xi.IsButtonPressed(CPU_XINPUT_A) || cpuInput.xi.IsButtonPressed(CPU_XINPUT_B);
	if (boostPressed && m_boostCooldown <= 0.f)
	{
		m_boostDir = { 0.f, 1.f };
		m_boostTimer = BOOST_DURATION;
		m_boostCooldown = BOOST_COOLDOWN;
	}

	if (m_boostTimer > 0.f)
	{
		if (stickLength > epsilon)
			m_boostDir = { stick.x / stickLength, stick.y / stickLength };
		float boostStep = PAD_SPEED * BOOST_MULTIPLIER * _dt;
		return { m_boostDir.x * boostStep, -m_boostDir.y * boostStep };
	}

	return { stick.x * PAD_SPEED * _dt, -stick.y * PAD_SPEED * _dt };
}
