#include "CactasDummyDamageState.h"

#include"../../CactasDummy.h"

#include"CactasDummyNormalState.h"

void CactasDummyDamageState::OnStart(CactasDummy* cactas)
{
	cactas->PlayAnimation(CactasAnimationType::GetHit);
}

void CactasDummyDamageState::OnUpdate(CactasDummy* cactas)
{
	if (cactas->IsAnimationFinished())
	{
		m_pMachine->ChangeState<CactasDummyNormalState>();
	}
}

void CactasDummyDamageState::OnExit(CactasDummy* cactas)
{
	cactas->EndAttack();
}
