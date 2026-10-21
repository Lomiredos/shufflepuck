#pragma once
#include <memory>
#include <optional>
#include <string>
#include <vector>

struct cpu_entity;
struct cpu_mesh;
struct cpu_font;
struct cpu_texture;
struct cpu_material;

enum class MenuChoice {
	Resume,
	NewGame,
	Credits,
	Quit,
	Count
};

class BarMenu {
public:
	BarMenu();
	~BarMenu();

	void create(cpu_mesh* _pCube, cpu_font* _pFont);

	// "Reprendre" seulement si on est venu avec echap
	void showResume(bool _visible);

	std::optional<MenuChoice> update();
	void clearHover();

private:
	struct Button {
		MenuChoice choice;
		std::string label;
		cpu_entity* entity = nullptr;
		std::unique_ptr<cpu_texture> texture;
		std::unique_ptr<cpu_material> material;
		bool visible = true;
	};

	std::vector<Button> m_buttons;
	cpu_font* m_pFont = nullptr;
	int m_hovered = -1;

	void layout();
	int findHovered() const;
	void drawButton(int _index, bool _hovered);
};
