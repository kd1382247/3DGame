#pragma once

class StarFishDummy;

#include"../../../../StateMachine/StateBase.h"

// HPが0の間の状態(攻撃を受けず、待機モーションのまま、数秒後にHPが全回復して復活する)
class StarFishDummyDownState :public StateBase<StarFishDummy>
{
public:

	void OnStart(StarFishDummy* starFish)override;
	void OnUpdate(StarFishDummy* starFish)override;
	void OnExit(StarFishDummy* starFish)override;

};
