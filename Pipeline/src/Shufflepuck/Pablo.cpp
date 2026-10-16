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
	
	if (cur.pPuck == nullptr)
		cur.pPuck = reinterpret_cast<Puck*>(pParam);
	if (m_isInit == false) {
		m_points = genererLemniscate(0.6f, 50);
		m_isInit = true;
		m_index = 12;
	}
}

void StatePabloGlobal::OnExecute(Pablo& cur) {


	if (cur.pPuck == nullptr) return;

	if (cur.pPuck->getRatioZ() > 0.5f && (cur.pPuck->getVelocity().y < AN_OBJECTIVE_VALUE || cur.pPuck->getVelocity().x > 0))
	{
		cur.GetFSM()->ToState(CPU_ID(StatePabloAttack));
		return;
	}


	if (cur.pPuck->getRatioZ() > 0.5f && (cur.pPuck->getVelocity().y > AN_OBJECTIVE_VALUE || cur.pPuck->getVelocity().x > 0))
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

	float dt = cpuTime.delta;

	if (cur.pPuck == nullptr) return;
	if (cur.pPuck->getRatioZ() < 0.5f) {
		cur.GetFSM()->ToState(CPU_ID(StatePabloGlobal));
		return;
	}

	cur.pshuffle->transform.LookAt(cur.pPuck->entity->transform.pos.x, cur.pshuffle->transform.pos.y, cur.pPuck->entity->transform.pos.z);
	cur.pshuffle->transform.Move(cur.speed*dt);


}

void StatePabloAttack::OnExit(Pablo& cur, int to) {

}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void StatePabloControl::OnEnter(Pablo& cur, int from, void* pParam) {

	XMFLOAT2 dir = { cur.pPuck->entity->transform.dir.x,cur.pPuck->entity->transform.dir.z};
	XMFLOAT2 pos = {cur.pPuck->entity->transform.pos.x, cur.pPuck->entity->transform.pos.z};
	float radius = cur.pPuck->entity->sphere.radius;

	XMFLOAT2 min = cur.pPuck->min;
	XMFLOAT2 max = cur.pPuck->max;

	float lenght = max.y - min.y;
	float Zgoal = max.y - lenght * 0.2f;


	while (pos.y < Zgoal) {
		pos.x += dir.x;
		pos.y += dir.y;

		if (pos.x - radius < min.x && dir.x < 0) dir.x *= -1;
		if (pos.x + radius > max.x && dir.x > 0) dir.x *= -1;
	}

	m_x = pos.x;
	m_z = Zgoal;




}

void StatePabloControl::OnExecute(Pablo& cur) {

	float dt = cpuTime.delta;

	if (cur.pPuck == nullptr) return;
	if (cur.pPuck->getVelocity().y < AN_OBJECTIVE_VALUE || cur.pPuck->getVelocity().x < 0) {
		cur.GetFSM()->ToState(CPU_ID(StatePabloAttack));
		return;
	}

	if ((m_x - cur.pshuffle->transform.pos.x) * (m_x - cur.pshuffle->transform.pos.x) + (m_z - cur.pshuffle->transform.pos.z) * (m_z - cur.pshuffle->transform.pos.z) > 0.1f) {
		cur.pshuffle->transform.LookAt(m_x, cur.pshuffle->transform.pos.y, m_z);
		cur.pshuffle->transform.Move(cur.speed * dt);
	}
	else {
		cur.pshuffle->transform.LookAt(cur.pPuck->getPosX(), cur.pshuffle->transform.pos.y, cur.pPuck->getPosZ());
	}

}

void StatePabloControl::OnExit(Pablo& cur, int to) {

}

