#include "CactasDummyAttackState.h"

#include"CactasDummyNormalState.h"

#include"../../CactasDummy.h"

void CactasDummyAttackState::OnStart(CactasDummy* cactas)
{
	cactas->StartAttack();
	cactas->PlayAnimation(CactasAnimationType::Attack);
}

void CactasDummyAttackState::OnUpdate(CactasDummy* cactas)
{
	cactas->UpdateAttackCollision();

	if (cactas->IsAnimationFinished())
	{
		m_pMachine->ChangeState<CactasDummyNormalState>();
		return;
	}
}

void CactasDummyAttackState::OnExit(CactasDummy* cactas)
{
	cactas->EndAttack();
}
