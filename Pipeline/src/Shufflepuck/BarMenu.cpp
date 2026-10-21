#include "pch.h"
#include "BarMenu.h"

static const XMFLOAT3 BUTTON_POSITIONS[] = { { -47.f, 16.f, 16.f }, { -47.f, 14.f, 16.f }, { -47.f, 12.f, 16.f } };

// Definis ici car cpu_texture / cpu_material sont incomplets dans le header
BarMenu::BarMenu() = default;
BarMenu::~BarMenu() = default;

void BarMenu::create(cpu_mesh* _pCube, cpu_font* _pFont)
{
	m_pFont = _pFont;

	for (size_t i = 0; i < m_choices.size(); i++) {
		m_textures.push_back(std::make_unique<cpu_texture>());
		m_materials.push_back(std::make_unique<cpu_material>());
		m_materials.back()->pTexture = m_textures.back().get();

		cpu_entity* e = cpuEngine.CreateEntity();
		e->pMesh = _pCube;
		e->pMaterial = m_materials.back().get();
		e->transform.pos = BUTTON_POSITIONS[i];
		e->transform.sca.z = 5.f;
		e->transform.sca.x = 0.01f;
		m_buttons.push_back(e);

		drawButton((int)i, false);
	}
}

int BarMenu::findHovered() const
{
	cpu_ray ray;
	cpuEngine.GetCursorRay(ray);
	cpu_hit hit;
	cpu_entity* pEntity = cpuEngine.HitEntity(hit, ray);

	for (int i = 0; i < (int)m_buttons.size(); i++) {
		if (m_buttons[i] == pEntity)
			return i;
	}
	return -1;
}

int BarMenu::update()
{
	int hovered = findHovered();
	if (hovered == m_hovered)
		return hovered;

	// On ne redessine que les boutons qui changent d'etat
	if (m_hovered != -1) drawButton(m_hovered, false);
	if (hovered != -1) drawButton(hovered, true);
	m_hovered = hovered;
	return hovered;
}

void BarMenu::drawButton(int _index, bool _hovered)
{
	XMFLOAT3 color = _hovered ? XMFLOAT3{ 1.f, 0.f, 0.f } : XMFLOAT3{ 1.f, 1.f, 1.f };
	createTextureWithText(m_textures[_index].get(), m_pFont, m_choices[_index].c_str(), 0, &color);
}
