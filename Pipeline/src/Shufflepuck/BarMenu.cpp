#include "pch.h"
#include "BarMenu.h"

static const XMFLOAT3 FIRST_BUTTON_POS = { -47.f, 16.f, 16.f };
static const float BUTTON_SPACING = 2.f;

BarMenu::BarMenu() = default;
BarMenu::~BarMenu() = default;

void BarMenu::create(cpu_mesh* _pCube, cpu_font* _pFont)
{
	m_pFont = _pFont;

	const std::pair<MenuChoice, const char*> choices[] = {
		{ MenuChoice::Resume,  "Reprendre la partie !" },
		{ MenuChoice::NewGame, "Refaire une partie !" },
		{ MenuChoice::Credits, "Donne des infos !" },
		{ MenuChoice::Quit,    "Partir d'ici !" },
	};

	for (const auto& [choice, label] : choices) {
		Button button;
		button.choice = choice;
		button.label = label;
		button.texture = std::make_unique<cpu_texture>();
		button.material = std::make_unique<cpu_material>();
		button.material->pTexture = button.texture.get();

		button.entity = cpuEngine.CreateEntity();
		button.entity->pMesh = _pCube;
		button.entity->pMaterial = button.material.get();
		button.entity->transform.sca.z = 5.f;
		button.entity->transform.sca.x = 0.01f;

		m_buttons.push_back(std::move(button));
		drawButton((int)m_buttons.size() - 1, false);
	}

	showResume(false);
}

void BarMenu::showResume(bool _visible)
{
	for (Button& button : m_buttons) {
		if (button.choice == MenuChoice::Resume)
			button.visible = _visible;
	}
	layout();
}

void BarMenu::layout()
{
	int slot = 0;
	for (Button& button : m_buttons) {
		button.entity->visible = button.visible;
		button.entity->transform.pos = FIRST_BUTTON_POS;
		if (button.visible == false) {
			button.entity->transform.pos.y = -1000.f; // sous le sol
			continue;
		}


		button.entity->transform.pos.y -= slot * BUTTON_SPACING;
		slot++;
	}
}

int BarMenu::findHovered() const
{
	cpu_ray ray;
	cpuEngine.GetCursorRay(ray);
	cpu_hit hit;
	cpu_entity* pEntity = cpuEngine.HitEntity(hit, ray);

	for (int i = 0; i < (int)m_buttons.size(); i++) {
		if (m_buttons[i].visible && m_buttons[i].entity == pEntity)
			return i;
	}
	return -1;
}

std::optional<MenuChoice> BarMenu::update()
{
	int hovered = findHovered();
	if (hovered != m_hovered) {
		if (m_hovered != -1) drawButton(m_hovered, false);
		if (hovered != -1) drawButton(hovered, true);
		m_hovered = hovered;
	}

	if (m_hovered != -1 && cpuInput.vi.IsKeyPressed(VK_LBUTTON))
		return m_buttons[m_hovered].choice;
	return std::nullopt;
}

void BarMenu::clearHover()
{
	if (m_hovered != -1) drawButton(m_hovered, false);
	m_hovered = -1;
}

void BarMenu::drawButton(int _index, bool _hovered)
{
	XMFLOAT3 color = _hovered ? XMFLOAT3{ 1.f, 0.f, 0.f } : XMFLOAT3{ 1.f, 1.f, 1.f };
	Button& button = m_buttons[_index];
	createTextureWithText(button.texture.get(), m_pFont, button.label.c_str(), 0, &color);
}
