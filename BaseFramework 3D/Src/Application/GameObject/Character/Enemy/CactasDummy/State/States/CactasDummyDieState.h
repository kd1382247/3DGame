#pragma once

class CactasDummy;

#include"../../../../StateMachine/StateBase.h"

// 課題をクリアして消える時の状態 (やられモーションが終わったら、煙を出してDestroyする)
class CactasDummyDieState :public StateBase<CactasDummy>
{
public:

	void OnStart(CactasDummy* dummy)override;
	void OnUpdate(CactasDummy* dummy)override;
	void OnExit(CactasDummy* dummy)override;

};
