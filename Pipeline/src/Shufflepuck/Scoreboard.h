#pragma once
#include <string>

struct cpu_mesh;
struct cpu_entity;

// Panneau score (temps, noms, scores) et panneau des records, dessines dans des textures.
class Scoreboard {
public:
	void create(cpu_mesh* _pCube);

	void setTime(int _seconds);
	void setNames(const std::string& _left, const std::string& _right);
	void setScore(int _left, int _right);
	void setRecords(int _winSeconds, int _loseSeconds);

private:
	cpu_font m_font;

	cpu_texture m_scoreTexture;
	cpu_texture m_recordTexture;
	cpu_material m_scoreMaterial;
	cpu_material m_recordMaterial;

	int m_displayedTime = -1;

	static void initTexture(cpu_texture& _texture, int _width, int _height);
	static cpu_entity* createPanel(cpu_mesh* _pCube, const XMFLOAT3& _pos, const XMFLOAT3& _scale, float _yaw, cpu_material* _pMaterial);
	void drawNames(cpu_texture& _texture, const std::string& _left, const std::string& _right, int _y);
};
