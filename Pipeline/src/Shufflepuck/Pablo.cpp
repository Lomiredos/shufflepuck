#include "pch.h"
#include "Pablo.h"
#include "Puck.h"
#include "Enemy.h"

constexpr auto AN_OBJECTIVE_VALUE = 0.5f;

Pablo::Pablo() : Enemy() {

	m_pFSM = cpuEngine.CreateFSM(this);
	m_pFSM->SetPostGlobal<StatePabloGlobal>();
	m_pFSM->Add<StatePabloAttack>();
	m_pFSM->Add<StatePabloControl>();
	puckSize = 0.35f;
}

Pablo::~Pablo() {

	m_pFSM = cpuEngine.Release(m_pFSM);

}


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


//AATTTTENTIONNNN PPARAM DOIT ETRE PUCK SINON CRASH
void StatePabloGlobal::OnEnter(Pablo& cur, int from, void* pParam) {
	cur.pPlayerPuck = reinterpret_cast<Puck*>(pParam);
}

void StatePabloGlobal::OnExecute(Pablo& cur) {


	if (cur.pPlayerPuck == nullptr) return;

	if (cur.pPlayerPuck->getRatioZ() > 0.5f && cur.pPlayerPuck->getVelocity().y < AN_OBJECTIVE_VALUE)
	{
		cur.GetFSM()->ToState(CPU_ID(StatePabloAttack));
		return;
	}


	if (cur.pPlayerPuck->getRatioZ() > 0.5f && cur.pPlayerPuck->getVelocity().y > AN_OBJECTIVE_VALUE)
	{
		cur.GetFSM()->ToState(CPU_ID(StatePabloControl));
		return;
	}

}

void StatePabloGlobal::OnExit(Pablo& cur, int to) {

}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void StatePabloAttack::OnEnter(Pablo& cur, int from, void* pParam) {

}

void StatePabloAttack::OnExecute(Pablo& cur) {



	if (cur.pPlayerPuck == nullptr) return;
	if (cur.pPlayerPuck->getRatioZ() < 0.5f) {
		cur.GetFSM()->ToState(CPU_ID(StatePabloGlobal));
		return;
	}
}

void StatePabloAttack::OnExit(Pablo& cur, int to) {

}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void StatePabloControl::OnEnter(Pablo& cur, int from, void* pParam) {

}

void StatePabloControl::OnExecute(Pablo& cur) {



	if (cur.pPlayerPuck == nullptr) return;
	if (cur.pPlayerPuck->getVelocity().y < AN_OBJECTIVE_VALUE) {
		cur.GetFSM()->ToState(CPU_ID(StatePabloAttack));
		return;
	}
}

void StatePabloControl::OnExit(Pablo& cur, int to) {

}

