#include "pch.h"
#include "BarEnvironment.h"

static const char* DECOR_PATH = "../../assets/Object/";
static const char* TEXTURE_PATH = "../../assets/Textures/";
static const float DECOR_SCALE = 3.f;

struct DecorPiece {
	const char* mesh;		// sans extension, dans DECOR_PATH
	const char* texture;	// dans TEXTURE_PATH
};

static const DecorPiece DECOR[] = {
	{ "BARREL", "Barrel.png" },
	{ "FLOOR",  "Floor.png" },
	{ "STAIR",  "Stair.png" },
	{ "STOOL",  "Stool.png" },
	{ "TABLE",  "Table.png" },
	{ "WALL",   "Wall.png" },
	{ "BAR",    "Table.png" },
};

// Definis ici car cpu_texture / cpu_material sont incomplets dans le header
BarEnvironment::BarEnvironment() = default;
BarEnvironment::~BarEnvironment() = default;

void BarEnvironment::create()
{
	createDecor();
	createCharacters();
}

void BarEnvironment::createDecor()
{
	for (const DecorPiece& piece : DECOR) {

		m_textures.push_back(std::make_unique<cpu_texture>());
		m_textures.back()->Load((std::string(TEXTURE_PATH) + piece.texture).c_str());

		m_materials.push_back(std::make_unique<cpu_material>());
		m_materials.back()->pTexture = m_textures.back().get();

		cpu_mesh& mesh = m_meshes[piece.mesh];
		mesh.LoadObj((std::string(DECOR_PATH) + piece.mesh + ".obj").c_str());

		cpu_entity* e = cpuEngine.CreateEntity();
		e->pMesh = &mesh;
		e->pMaterial = m_materials.back().get();
		e->transform.SetScaling(DECOR_SCALE);
		e->transform.LookAt(e->transform.pos.x, e->transform.pos.y, e->transform.pos.z - 1.f);
	}
}

void BarEnvironment::createCharacters()
{
	addCharacter("Sitting_Idle", { -10.f, 6.25f, 28.95f }, 3.f, -1.5f);
	addCharacter("Sitting_Talking", { -6.75f, 6.25f, 32.5f }, 3.f, 0.f);
	addCharacter("Sitting_Idle", { -3.f, 6.25f, 28.90f }, 3.f, 1.5f);
	m_barmanIndex = addCharacter("Dance", { -47.f, 6.f, 10.f }, 6.f, -1.5f);
}

int BarEnvironment::addCharacter(const std::string& _animName, const XMFLOAT3& _pos, float _scale, float _yaw)
{
	AnimatedCharacter character;
	character.entity = cpuEngine.CreateEntity();
	character.entity->transform.pos = _pos;
	character.entity->transform.SetScaling(_scale);
	if (_yaw != 0.f)
		character.entity->transform.SetYPR(_yaw, 0.f, 0.f);
	m_characters.push_back(character);

	int index = (int)m_characters.size() - 1;
	setAnim(index, _animName);
	return index;
}

void BarEnvironment::setAnim(int _index, const std::string& _animName)
{
	AnimatedCharacter& character = m_characters[_index];
	const std::vector<cpu_mesh*>& frames = AnimationStockage::getInstance().getAnim(_animName);

	character.animName = _animName;
	character.frameCount = std::max(1, (int)frames.size());
	character.frame = 0;
	character.timer = 0.f;
	character.entity->pMesh = frames.empty() ? nullptr : frames[0];
}

void BarEnvironment::update(float _dt)
{
	AnimationStockage& anims = AnimationStockage::getInstance();

	for (AnimatedCharacter& character : m_characters) {
		character.timer += _dt;
		if (character.timer < character.frameDuration) continue;

		character.timer = 0.f;
		character.frame = (character.frame + 1) % character.frameCount;

		const std::vector<cpu_mesh*>& frames = anims.getAnim(character.animName);
		if (character.frame < (int)frames.size())
			character.entity->pMesh = frames[character.frame];
	}
}
