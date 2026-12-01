#include "CactasDummyDownState.h"

#include"../../CactasDummy.h"

#include"CactasDummyReturnState.h"

void CactasDummyDownState::OnStart(CactasDummy* cactas)
{
	cactas->StartDown();
	cactas->PlayAnimation(CactasAnimationType::Idle);
}

void CactasDummyDownState::OnUpdate(CactasDummy* cactas)
{
	// 復活する時間になったら、通常状態へ戻る
	if (cactas->UpdateDown())
	{
		m_pMachine->ChangeState<CactasDummyReturnState>();
	}
}

void CactasDummyDownState::OnExit(CactasDummy* cactas)
{

}
