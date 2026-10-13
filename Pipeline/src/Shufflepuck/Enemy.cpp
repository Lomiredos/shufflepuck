#include "pch.h"
#include "Enemy.h"

Enemy::Enemy(shuffle* _pshuffle)
{
	m_pEntity = nullptr;
	pshuffle = _pshuffle;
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


}


void Enemy::Destroy()
{
	m_pEntity = cpuEngine.Release(m_pEntity);
}

void Enemy::Update()
{
	float dt = cpuTime.delta;

}
