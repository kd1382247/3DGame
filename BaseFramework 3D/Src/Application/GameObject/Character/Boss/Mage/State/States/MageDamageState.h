#pragma once

class Mage;

#include"../../../../StateMachine/StateBase.h"

// 被弾(ひるみ)状態 : GetHitアニメーションが終わったら通常状態に戻る
class MageDamageState :public StateBase<Mage>
{
public:

	void OnStart(Mage* mage)override;
	void OnUpdate(Mage* mage)override;
	void OnExit(Mage* mage)override;

};
