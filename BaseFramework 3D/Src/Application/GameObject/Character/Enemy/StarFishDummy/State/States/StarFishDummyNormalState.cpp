#include "StarFishDummyNormalState.h"

#include"../../StarFishDummy.h"

#include"StarFishDummyAttackState.h"
#include"StarFishDummyReturnState.h"

void StarFishDummyNormalState::OnStart(StarFishDummy* starFish)
{
	starFish->PlayAnimation(StarFishAnimationType::Idle);
}

void StarFishDummyNormalState::OnUpdate(StarFishDummy* starFish)
{
	// プレイヤーに到達したかを調べて、向きを更新する
	starFish->UpdateReach();
	starFish->UpdateFacing();

	starFish->UpdateAttack();


	// ノックバックで元の位置から離れて、しばらく経ったら元の位置へ戻る
	if (starFish->UpdateAwayTimer())
	{
		m_pMachine->ChangeState<StarFishDummyReturnState>();
		return;
	}

	if (starFish->IsAttack())
	{
		m_pMachine->ChangeState<StarFishDummyAttackState>();
		return;
	}
}

void StarFishDummyNormalState::OnExit(StarFishDummy* starFish)
{
	starFish->EndAttack();
}
