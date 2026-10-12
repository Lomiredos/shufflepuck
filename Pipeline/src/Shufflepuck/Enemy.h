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
	cpu_fsm<Enemy>* GetFSM() const { return m_pFSM; }


	template<typename T>
	void setPostGlobal(T);

	template<typename T>
	void addFSM(T);

protected:
	cpu_entity* m_pEntity;
	cpu_fsm<Enemy>* m_pFSM;


};