#include "CactasDummyDieState.h"

#include"../../CactasDummy.h"

void CactasDummyDieState::OnStart(CactasDummy* dummy)
{
	dummy->PlayAnimation(CactasAnimationType::Die);
}

void CactasDummyDieState::OnUpdate(CactasDummy* dummy)
{
	// アニメーションが終わったかつ地面に着いていたら、煙を出して消える
	if (dummy->IsAnimationFinished() && dummy->IsGrounded())
	{
		dummy->CreateDeathSmoke();
		dummy->Destroy();
	}
}

void CactasDummyDieState::OnExit(CactasDummy* dummy)
{

}
