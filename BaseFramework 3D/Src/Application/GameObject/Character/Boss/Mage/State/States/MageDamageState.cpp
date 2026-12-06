#include "MageDamageState.h"

#include"../../Mage.h"
#include"MageNormalState.h"

void MageDamageState::OnStart(Mage* mage)
{
	// 連続で被弾したときも、最初から再生し直す
	mage->RePlayAnimation(MageAnimationType::GetHit);
}

void MageDamageState::OnUpdate(Mage* mage)
{
	mage->UpdateAttack();

	// 攻撃フラグがたったら
	if (mage->IsAttack())
	{
		m_pMachine->ChangeState<MageNormalState>();
	}

	// ひるみのアニメが終わったら通常状態に戻る
	if (mage->IsAnimationFinished())
	{
		m_pMachine->ChangeState<MageNormalState>();
	}
}

void MageDamageState::OnExit(Mage* mage)
{

}
