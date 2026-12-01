#pragma once

class Slime;

#include"../../../../StateMachine/StateBase.h"

// 戦闘が始まる前の待機状態(一定の範囲をランダムに歩く)
class SlimeWaitingState :public StateBase<Slime>
{
public:

	void OnStart(Slime* slime)override;
	void OnUpdate(Slime* slime)override;
	void OnExit(Slime* slime)override;

};
