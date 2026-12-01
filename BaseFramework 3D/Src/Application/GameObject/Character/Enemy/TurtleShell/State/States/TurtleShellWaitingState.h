#pragma once

class TurtleShell;

#include"../../../../StateMachine/StateBase.h"

// 戦闘が始まる前の待機状態(一定の範囲をランダムに歩く)
class TurtleShellWaitingState :public StateBase<TurtleShell>
{
public:

	void OnStart(TurtleShell* turtleShell)override;
	void OnUpdate(TurtleShell* turtleShell)override;
	void OnExit(TurtleShell* turtleShell)override;

};
