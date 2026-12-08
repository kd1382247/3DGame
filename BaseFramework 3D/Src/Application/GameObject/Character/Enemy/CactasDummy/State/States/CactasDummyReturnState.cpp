#include "CactasDummyReturnState.h"

#include"../../CactasDummy.h"

#include"CactasDummyNormalState.h"

void CactasDummyReturnState::OnStart(CactasDummy* cactas)
{
	cactas->StartReturn();
	cactas->PlayAnimation(CactasAnimationType::Walk);
}

void CactasDummyReturnState::OnUpdate(CactasDummy* cactas)
{
	// 元の位置へ戻り終わったら、通常状態へ戻る
	if (cactas->UpdateReturn())
	{
		m_pMachine->ChangeState<CactasDummyNormalState>();
	}
}

void CactasDummyReturnState::OnExit(CactasDummy* cactas)
{
	cactas->EndAttack();
}
