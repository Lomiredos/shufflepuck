#pragma once
#include "Enemy.h"
#include "Puck.h"

class Pablo : public Enemy {


public:
	~Pablo();
	Pablo();

	Puck* pPlayerPuck = nullptr;

	cpu_fsm<Pablo>* GetFSM() const { return m_pFSM; }


private:
	cpu_fsm<Pablo>* m_pFSM = nullptr;

};

struct StatePabloGlobal {
	void OnEnter(Pablo& cur, int from, void* pParam);
	void OnExecute(Pablo& cur);
	void OnExit(Pablo& cur, int to);
};

struct StatePabloControl {
	void OnEnter(Pablo& cur, int from, void* pParam);
	void OnExecute(Pablo& cur);
	void OnExit(Pablo& cur, int to);
};

struct StatePabloAttack {
	void OnEnter(Pablo& cur, int from, void* pParam);
	void OnExecute(Pablo& cur);
	void OnExit(Pablo& cur, int to);
};