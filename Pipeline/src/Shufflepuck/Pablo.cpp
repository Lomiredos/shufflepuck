#include "pch.h"
#include "Pablo.h"
#include "Puck.h"
#include "Enemy.h"

constexpr float AN_OBJECTIVE_VALUE = 0.5f;
constexpr float PI = 3.1415926535;


std::vector<XMFLOAT2> genererLemniscate(double a, int nbPointsTotal) {
	std::vector<XMFLOAT2> points;
	points.reserve(nbPointsTotal);

	std::pair<double, double> intervalles[4] = {
		{0.0, -PI / 4.0},      
		{3.0 * PI / 4.0, PI},      
		{PI, 5.0 * PI / 4.0},      
		{PI / 4.0, 0.0}
	};

	int ptsParSegment = nbPointsTotal / 4;

	for (int i = 0; i < 4; ++i) {
		double start = intervalles[i].first;
		double end = intervalles[i].second;

		for (int j = 0; j < ptsParSegment; ++j) {
			double t = start + j * (end - start) / (ptsParSegment - 1);

			double cosValue = 2.0 * std::cos(2.0 * t);
			double r = a * std::sqrt(std::max(0.0, cosValue));

			XMFLOAT2 p;
			p.x = static_cast<float>(r * std::cos(t));
			p.y = static_cast<float>(r * std::sin(t)) + 1.5f;

			points.push_back(p);
		}
	}

	return points;
}

float GetYaw(const XMFLOAT4& _quat) {
	float siny_c = 2.0 * (_quat.w * _quat.y - _quat.z * _quat.x);

	float yaw_radians;

	if (std::abs(siny_c) >= 1.0) {
		yaw_radians = std::copysign(PI / 2.0, siny_c);
	}
	else {
		yaw_radians = std::asin(siny_c);
	}

	return yaw_radians * (180.0 / PI);
}



Pablo::Pablo(shuffle* _pshuffle) : Enemy(_pshuffle) {

	m_pFSM = cpuEngine.CreateFSM(this);
	m_pFSM->Add<StatePabloGlobal>();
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
	cur.pPuck = reinterpret_cast<Puck*>(pParam);
	if (m_isInit == false) {
		m_points = genererLemniscate(0.6f, 50);
		m_isInit = true;
		m_index = 12;
	}
}

void StatePabloGlobal::OnExecute(Pablo& cur) {


	if (cur.pPuck == nullptr) return;

	if (cur.pPuck->getRatioZ() > 0.3f && cur.pPuck->getVelocity().y < AN_OBJECTIVE_VALUE)
	{
		cur.GetFSM()->ToState(CPU_ID(StatePabloAttack));
		return;
	}


	if (cur.pPuck->getRatioZ() > 0.3f && cur.pPuck->getVelocity().y > AN_OBJECTIVE_VALUE)
	{
		cur.GetFSM()->ToState(CPU_ID(StatePabloControl));
		return;
	}

	if (cur.pshuffle == nullptr) return;

	XMFLOAT3 vecDir = { m_points[m_index].x - cur.pshuffle->transform.pos.x, 0, m_points[m_index].y - cur.pshuffle->transform.pos.z };
	
	float lenght = sqrt(vecDir.x * vecDir.x + vecDir.z * vecDir.z);
	
	if (lenght < 0.1f) {
		m_index++;
		if (m_index == m_points.size()) m_index = 0;
	}


	cur.pshuffle->transform.LookTo(vecDir);
	cur.pshuffle->transform.Move(cur.speed * cpuTime.delta);

	
}

void StatePabloGlobal::OnExit(Pablo& cur, int to) {

}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void StatePabloAttack::OnEnter(Pablo& cur, int from, void* pParam) {

	


}

void StatePabloAttack::OnExecute(Pablo& cur) {



	if (cur.pPuck == nullptr) return;
	if (cur.pPuck->getRatioZ() < 0.5f) {
		cur.GetFSM()->ToState(CPU_ID(StatePabloGlobal));
		return;
	}
}

void StatePabloAttack::OnExit(Pablo& cur, int to) {

}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void StatePabloControl::OnEnter(Pablo& cur, int from, void* pParam) {

	float puckdir = GetYaw(cur.pPuck->entity->transform.quat);
	XMFLOAT2 pos = {cur.pPuck->entity->transform.pos.x, cur.pPuck->entity->transform.pos.z};


	//float Zgoal = 

}

void StatePabloControl::OnExecute(Pablo& cur) {



	if (cur.pPuck == nullptr) return;
	if (cur.pPuck->getVelocity().y < AN_OBJECTIVE_VALUE) {
		cur.GetFSM()->ToState(CPU_ID(StatePabloAttack));
		return;
	}
}

void StatePabloControl::OnExit(Pablo& cur, int to) {

}

