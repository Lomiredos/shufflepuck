#pragma once

struct cpu_mesh;
struct cpu_texture;
struct cpu_entity;
using shuffle = cpu_entity;

class Enemy {

public:
	virtual ~Enemy();
	Enemy(shuffle* _pshuffle);

	void Create(cpu_mesh* _pMesh, cpu_texture* _ptexture);
	void Destroy();

	void Update();

	virtual void setPaused(bool _paused) {}

	cpu_entity* GetEntity() const { return m_pEntity; }


	shuffle* pshuffle = nullptr;

protected:
	cpu_entity* m_pEntity;


};