#include "BeholderIntroState.h"

#include"../../Beholder.h"
#include"BeholderNormalState.h"

#include"../../../../../Gimmick/Room/Room.h"
#include"../../../../../Gimmick/Room/RoomManager.h"


void BeholderIntroState::OnStart(Beholder* beholder)
{
	beholder->PlayAnimation(BeholderAnimationType::Idle);

	beholder->SetEyeTracking(false);
}

void BeholderIntroState::OnUpdate(Beholder * beholder)
{
	if (m_introPhase != Phase::WaitStart)
	{
		beholder->UpdateFacingDirection();
	}

	switch (m_introPhase)
	{
	case BeholderIntroState::Phase::WaitStart:

		if (beholder->IsIntroRequested())
		{
			beholder->StartCameraIntro();
			m_introPhase = BeholderIntroState::Phase::WaitCamera;
		}
		break;
	case BeholderIntroState::Phase::WaitCamera:

		// カメラが位置に着いたら
		if (beholder->IsCameraIntroHold())
		{
			// 咆哮のアニメーションがまだないので、NormalAttackで代用
			beholder->PlayAnimation(BeholderAnimationType::NormalAttack);
			m_introPhase = BeholderIntroState::Phase::Roar;
		}
		break;

	case BeholderIntroState::Phase::Roar:

		if (!m_isRoar)
		{
			beholder->StartCameraRoar();

			// 咆哮SEを再生
			KdAudioManager::Instance().PlaySE("Asset/Data/Sound/SE/Boss/Mage/Roar/Roar.wav");

			KdEffekseerManager::Instance().Play("Boss/Mage/Roar/Roar.efkefc", beholder->GetPos() + Math::Vector3(0.0f, 1.4f, 1.5f), 1.0f, 0.3f);

			m_isRoar = true;
		}

		if (beholder->IsAnimationFinished())
		{
			m_introPhase = BeholderIntroState::Phase::WaitEnd;
			beholder->PlayAnimation(BeholderAnimationType::Idle);
		}

		break;
	case BeholderIntroState::Phase::WaitEnd:

		// イントロが終了したら
		if (!beholder->IsBossIntroPlaying())
		{
			m_pMachine->ChangeState<BeholderNormalState>();

			// 現在いる部屋を取得
			auto room = RoomManager::Instance().GetCurrentRoom();

			if (!room) { return; }

			room->FinishIntro();

			return;
		}

		break;
	}
}

void BeholderIntroState::OnExit(Beholder * beholder)
{
	// 攻撃のカウントが進んでいるのでカウントをリセット
	beholder->EndAttack();

	beholder->RequestSummon();

	beholder->CreateHPBar();

	beholder->SetEyeTracking(false);
}
