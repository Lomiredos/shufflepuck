#pragma once

struct cpu_mesh;
struct cpu_texture;
struct cpu_entity;
template<typename T>
struct cpu_fsm;


class Enemy {

public:
	virtual ~Enemy();
	Enemy();

	void Create(cpu_mesh* _pMesh, cpu_texture* _ptexture);
	void Destroy();

	void Update();

	cpu_entity* GetEntity() const { return m_pEntity; }


	float puckSize = 0.2f;

protected:
	cpu_entity* m_pEntity;


};