#pragma once
#include <memory>
#include "TableConfig.h"
#include "Puck.h"
#include "Enemy.h"

struct cpu_entity;
struct cpu_mesh;
using shuffle = cpu_entity;

// Une partie : palet, poignees, adversaire, scores et chrono.
class Match {
public:
	static constexpr int WIN_SCORE = 10;

	Match();
	~Match();

	void create(const TableConfig& _table, cpu_mesh* _pShuffleMesh, cpu_mesh* _pPuckMesh);

	// Avance la partie d'une frame. _playerMove : deplacement voulu de la poignee du joueur.
	GoalInfo update(float _dt, const XMFLOAT2& _playerMove);

	// Applique un but : score, remise en jeu, nouvel adversaire.
	void onGoal(GoalInfo _goal);

	int seconds() const { return m_seconds; }
	int playerScore() const { return m_playerScore; }
	int enemyScore() const { return m_enemyScore; }
	bool isOver() const { return m_playerScore >= WIN_SCORE || m_enemyScore >= WIN_SCORE; }
	bool playerWon() const { return m_playerScore >= WIN_SCORE; }

private:
	TableConfig m_table;

	Puck m_puck;
	shuffle* m_playerShuffle = nullptr;
	shuffle* m_enemyShuffle = nullptr;
	std::unique_ptr<Enemy> m_enemy;

	XMFLOAT2 m_playerVelocity = { 0.f, 0.f };
	XMFLOAT2 m_lastEnemyPos = { 0.f, 0.f };

	int m_playerScore = 0;
	int m_enemyScore = 0;
	float m_clock = 0.f;
	int m_seconds = 0;

	template<typename T>
	void spawnEnemy();

	void serve(bool _playerConceded);
	void constrainShuffle(XMFLOAT2& _pos, bool _playerSide) const;
	void updatePlayerVelocity(const XMFLOAT2& _lastPos, const XMFLOAT2& _newPos, float _dt);
};
