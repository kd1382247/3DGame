#pragma once

class CactasDummy;

#include"../../../../StateMachine/StateBase.h"

// HPが0の間の状態(攻撃を受けず、待機モーションのまま、数秒後にHPが全回復して復活する)
class CactasDummyDownState :public StateBase<CactasDummy>
{
public:

	void OnStart(CactasDummy* cactas)override;
	void OnUpdate(CactasDummy* cactas)override;
	void OnExit(CactasDummy* cactas)override;

};
