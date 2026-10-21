#pragma once
#include <map>
#include <memory>
#include <string>
#include <vector>

struct cpu_entity;
struct cpu_mesh;
struct cpu_texture;
struct cpu_material;

// Personnage anime image par image (un mesh .obj par frame).
struct AnimatedCharacter {
	cpu_entity* entity = nullptr;
	std::string animName;
	int frame = 0;
	int frameCount = 1;
	float frameDuration = 0.06f;
	float timer = 0.f;
};

// Decor du bar (.obj textures) et personnages animes (clients + barman).
class BarEnvironment {
public:
	BarEnvironment();
	~BarEnvironment();

	void create();
	void update(float _dt);

	void setAnim(int _index, const std::string& _animName);
	int barmanIndex() const { return m_barmanIndex; }

private:
	std::map<std::string, cpu_mesh> m_meshes;
	std::vector<std::unique_ptr<cpu_texture>> m_textures;
	std::vector<std::unique_ptr<cpu_material>> m_materials;

	std::vector<AnimatedCharacter> m_characters;
	int m_barmanIndex = -1;

	void createDecor();
	void createCharacters();
	int addCharacter(const std::string& _animName, const XMFLOAT3& _pos, float _scale, float _yaw);
};
