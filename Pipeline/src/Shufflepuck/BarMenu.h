#pragma once
#include <memory>
#include <string>
#include <vector>

struct cpu_entity;
struct cpu_mesh;
struct cpu_font;
struct cpu_texture;
struct cpu_material;

// Boutons 3D du bar, surlignes en rouge quand le curseur les survole.
class BarMenu {
public:
	BarMenu();
	~BarMenu();

	void create(cpu_mesh* _pCube, cpu_font* _pFont);

	// Met a jour le survol. Renvoie l'index du bouton survole, -1 sinon.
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
