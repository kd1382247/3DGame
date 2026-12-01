#pragma once

class CactasDummy;

#include"../../../../StateMachine/StateBase.h"

// ノックバックで離れた元の位置へ、lerpで戻る状態
class CactasDummyReturnState :public StateBase<CactasDummy>
{
public:

	void OnStart(CactasDummy* cactas)override;
	void OnUpdate(CactasDummy* cactas)override;
	void OnExit(CactasDummy* cactas)override;

};
