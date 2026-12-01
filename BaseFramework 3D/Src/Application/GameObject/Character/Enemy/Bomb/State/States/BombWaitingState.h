#pragma once

class Bomb;

#include"../../../../StateMachine/StateBase.h"

// 戦闘が始まる前の待機状態(一定の範囲をランダムに歩く)
class BombWaitingState :public StateBase<Bomb>
{
public:

	void OnStart(Bomb* bomb)override;
	void OnUpdate(Bomb* bomb)override;
	void OnExit(Bomb* bomb)override;

};
