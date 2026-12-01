#include "CactasDummyNormalState.h"

#include"../../CactasDummy.h"

#include"CactasDummyAttackState.h"
#include"CactasDummyReturnState.h"

void CactasDummyNormalState::OnStart(CactasDummy* cactas)
{
	cactas->PlayAnimation(CactasAnimationType::Idle);
}

void CactasDummyNormalState::OnUpdate(CactasDummy* cactas)
{
	// プレイヤーに到達したかを調べて、向きを更新する
	cactas->UpdateReach();
	cactas->UpdateFacing();

	cactas->UpdateAttack();

	// ノックバックで元の位置から離れて、しばらく経ったら元の位置へ戻る
	if (cactas->UpdateAwayTimer())
	{
		m_pMachine->ChangeState<CactasDummyReturnState>();
		return;
	}

	if (cactas->IsAttack())
	{
		m_pMachine->ChangeState<CactasDummyAttackState>();
		return;
	}
}

void CactasDummyNormalState::OnExit(CactasDummy* cactas)
{

}
