#pragma once
#include "Enemy.h"
#include "Puck.h"



class Pablo : public Enemy {


public:
	~Pablo();
	Pablo(shuffle* _pshuffle);

	Puck* pPuck = nullptr;
	
	float speed = 2.f;
	cpu_fsm<Pablo>* GetFSM() const { return m_pFSM; }


private:
	cpu_fsm<Pablo>* m_pFSM = nullptr;

};

struct StatePabloGlobal {
private:
	std::vector<XMFLOAT2> m_points;
	int m_index = 0;
	bool m_isInit = false;
public:
	void OnEnter(Pablo& cur, int from, void* pParam);
	void OnExecute(Pablo& cur);
	void OnExit(Pablo& cur, int to);
};

struct StatePabloControl {
private:
	float m_x = 0;
	float m_z = 0;

public:
	void OnEnter(Pablo& cur, int from, void* pParam);
	void OnExecute(Pablo& cur);
	void OnExit(Pablo& cur, int to);
};

struct StatePabloAttack {
	void OnEnter(Pablo& cur, int from, void* pParam);
	void OnExecute(Pablo& cur);
	void OnExit(Pablo& cur, int to);
};