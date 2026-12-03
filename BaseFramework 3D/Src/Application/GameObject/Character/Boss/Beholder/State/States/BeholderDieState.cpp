#include "BeholderDieState.h"

#include"../../../../../Gimmick/Room/Room.h"
#include"../../../../../Gimmick/Room/RoomManager.h"

void BeholderDieState::OnStart(Beholder* owner)
{
	// 目の追従を止める
	owner->SetEyeTracking(false);

	owner->CancelChargeSparkBullet();
	owner->CancelSparkBullet();

	owner->PlayAnimation(BeholderAnimationType::Die);

	// 部屋に、ボスを倒したことを知らせる
	// (部屋が撃破演出に入り、部屋の中の敵が、ボスと同時に全員倒される)
	if (auto room = RoomManager::Instance().GetCurrentRoom())
	{
		room->StartBossDefeat();
	}

}

void BeholderDieState::OnUpdate(Beholder* owner)
{

	owner->UpdateGravity();

	if (owner->IsAnimationFinished()&&owner->IsGrounded())
	{
		owner->Destroy();
		owner->PlayDeathSmoke();
	}
}

void BeholderDieState::OnExit(Beholder* owner)
{

}
