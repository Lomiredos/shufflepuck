#include "pch.h"
#include "Enemy.h"

Enemy::Enemy()
{
	m_pEntity = nullptr;
	m_pFSM = nullptr;
}

Enemy::~Enemy()
{
}

void Enemy::Create(cpu_mesh* _pMesh, cpu_texture* _pTexture)
{
	
	m_pEntity = cpuEngine.CreateEntity();
	m_pEntity->pMesh = _pMesh;
	m_pEntity->transform.pos.z = 5.0f;
	m_pEntity->transform.pos.y = -3.0f;
	//##TODO spawnTexture

	m_pFSM = cpuEngine.CreateFSM(this);
}

template<typename T>
void Enemy::setPostGlobal(T) {
	m_pFSM->SetPostGlobal<T>();
}

template<typename T>
void Enemy::addFSM(T) {
	m_pFSM->Add<T>();
}

void Enemy::Destroy()
{
	m_pFSM = cpuEngine.Release(m_pFSM);
	m_pEntity = cpuEngine.Release(m_pEntity);
}

void Enemy::Update()
{
	float dt = cpuTime.delta;

}
