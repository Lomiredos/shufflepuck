#include "pch.h"
#include "Match.h"
#include "Pablo.h"
#include "MeshUtils.h"
#include "PuckCollision.h"

static const float epsilon = 1e-6f;
static const float PLAYER_VELOCITY_SMOOTHING = 30.f;

// Definis ici car Enemy est incomplet pour unique_ptr dans le header
Match::Match() = default;
Match::~Match() = default;

void Match::create(const TableConfig& _table, cpu_mesh* _pShuffleMesh, cpu_mesh* _pPuckMesh)
{
	m_table = _table;

	m_playerShuffle = cpuEngine.CreateEntity();
	m_playerShuffle->pMesh = _pShuffleMesh;
	m_playerShuffle->transform.pos = m_table.onSurface(-m_table.playerStartOffsetZ);

	m_enemyShuffle = cpuEngine.CreateEntity();
	m_enemyShuffle->pMesh = _pShuffleMesh;

	m_puck.entity = cpuEngine.CreateEntity();
	m_puck.entity->pMesh = _pPuckMesh;
	m_puck.entity->transform.pos = m_table.onSurface(0.f);
	m_puck.m_size = m_table.puckRadius;
	m_puck.setMinMax(m_table.min(), m_table.max(), m_table.cornerRadius, m_table.goalHalfWidth);

	spawnEnemy<Pablo>();
}

template<typename T>
void Match::spawnEnemy()
{
	m_enemyShuffle->transform.pos = m_table.onSurface(m_table.playerStartOffsetZ);
	m_lastEnemyPos = { m_enemyShuffle->transform.pos.x, m_enemyShuffle->transform.pos.z };
	m_enemy = std::make_unique<T>(m_enemyShuffle, &m_puck, m_playerShuffle, m_table.shuffleRadius);
}

void Match::constrainShuffle(XMFLOAT2& _pos, bool _playerSide) const
{
	float middle = m_table.center.z;
	if (_playerSide)
		_pos.y = std::min(_pos.y, middle - m_table.shuffleRadius); // que la moitie du terrain
	else
		_pos.y = std::max(_pos.y, middle + m_table.shuffleRadius);
	pushInsideRoundedRect(_pos, m_table.min(), m_table.max(), m_table.cornerRadius, m_table.shuffleRadius);
}

void Match::updatePlayerVelocity(const XMFLOAT2& _lastPos, const XMFLOAT2& _newPos, float _dt)
{
	XMFLOAT2 instantVelocity = { (_newPos.x - _lastPos.x) / _dt, (_newPos.y - _lastPos.y) / _dt };
	float smoothing = 1.f - expf(-PLAYER_VELOCITY_SMOOTHING * _dt);
	m_playerVelocity.x += (instantVelocity.x - m_playerVelocity.x) * smoothing;
	m_playerVelocity.y += (instantVelocity.y - m_playerVelocity.y) * smoothing;
}

GoalInfo Match::update(float _dt, const XMFLOAT2& _playerMove)
{
	// chrono
	m_clock += _dt;
	while (m_clock >= 1.f) {
		m_clock -= 1.f;
		m_seconds++;
	}

	// poignee du joueur
	XMFLOAT2 lastPlayerPos = { m_playerShuffle->transform.pos.x, m_playerShuffle->transform.pos.z };
	XMFLOAT2 playerPos = { lastPlayerPos.x + _playerMove.x, lastPlayerPos.y + _playerMove.y };
	constrainShuffle(playerPos, true);
	m_playerShuffle->transform.pos.x = playerPos.x;
	m_playerShuffle->transform.pos.z = playerPos.y;

	// poignee adverse (deplacee par sa machine a etats)
	XMFLOAT2 enemyPos = { m_enemyShuffle->transform.pos.x, m_enemyShuffle->transform.pos.z };
	constrainShuffle(enemyPos, false);
	m_enemyShuffle->transform.pos.x = enemyPos.x;
	m_enemyShuffle->transform.pos.z = enemyPos.y;

	XMFLOAT2 enemyVelocity = { 0.f, 0.f };
	if (_dt > epsilon) // no divide by ~~ 0
	{
		updatePlayerVelocity(lastPlayerPos, playerPos, _dt);
		enemyVelocity = { (enemyPos.x - m_lastEnemyPos.x) / _dt, (enemyPos.y - m_lastEnemyPos.y) / _dt };
	}

	// palet
	XMFLOAT2 puckLastPos = { m_puck.getPosX(), m_puck.getPosZ() };
	GoalInfo info = m_puck.update();
	XMFLOAT2 puckNewPos = { m_puck.getPosX(), m_puck.getPosZ() };

	MovingCircle puck{ puckLastPos, puckNewPos, m_puck.m_size };
	MovingCircle player{ lastPlayerPos, playerPos, m_table.shuffleRadius };
	MovingCircle enemy{ m_lastEnemyPos, enemyPos, m_table.shuffleRadius };

	if (info == GoalInfo::None)
		info = resolvePuckCollision(m_puck, puck, player, m_playerVelocity, _dt);
	if (info == GoalInfo::None)
		info = resolvePuckCollision(m_puck, puck, enemy, enemyVelocity, _dt);

	m_lastEnemyPos = enemyPos;

	if (info == GoalInfo::Count)
		return GoalInfo::None;
	return info;
}

void Match::onGoal(GoalInfo _goal)
{
	bool playerConceded = _goal == GoalInfo::Player;
	if (playerConceded)
		m_enemyScore++;
	else
		m_playerScore++;

	serve(playerConceded);
}

void Match::serve(bool _playerConceded)
{
	// le palet repart du cote de celui qui a encaisse
	m_puck.entity->transform.pos = m_table.onSurface(_playerConceded ? -m_table.serveDistance : m_table.serveDistance);
	m_puck.dir = { 0, 0 };
	m_puck.speed = 0.f;

	spawnEnemy<Pablo>();
	m_playerShuffle->transform.pos = m_table.onSurface(-m_table.playerStartOffsetZ);
	m_playerVelocity = { 0.f, 0.f };
}
