#pragma once
#include <memory>
#include <string>
#include <vector>

struct cpu_entity;
struct cpu_mesh;
struct cpu_font;
struct cpu_texture;
struct cpu_material;

class BarMenu {
public:
	BarMenu();
	~BarMenu();

	void create(cpu_mesh* _pCube, cpu_font* _pFont);

	// -1 si rien
	int update();

private:
	std::vector<std::string> m_choices = { "Refaire une partie !", "Donne des infos !", "Partir d'ici !" };
	std::vector<std::unique_ptr<cpu_texture>> m_textures;
	std::vector<std::unique_ptr<cpu_material>> m_materials;
	std::vector<cpu_entity*> m_buttons;
	cpu_font* m_pFont = nullptr;
	int m_hovered = -1;

	int findHovered() const;
	void drawButton(int _index, bool _hovered);
};
