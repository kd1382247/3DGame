#include "MageAnimation.h"

void MageAnimation::Init(std::shared_ptr<KdModelWork>& model)
{
	m_spModel = model;
	m_spAnimator = std::make_shared<KdAnimator>();
}

void MageAnimation::Play(MageAnimationType animType)
{
	if (m_currentAnimation == animType)
	{
		return;
	}

	Animations(animType);
	m_currentAnimation = animType;
}

void MageAnimation::RePlay(MageAnimationType animType)
{

	// 同じアニメーションでも強制的に0から再生
	Animations(animType);
	m_currentAnimation = animType;

}

void MageAnimation::Animations(MageAnimationType animType)
{
	switch (animType)
	{
	case MageAnimationType::None:
		break;
	case MageAnimationType::Attack1:
		m_spAnimator->SetAnimation(m_spModel->GetAnimation("Attack1"), false, 0.21f);
		m_animSpeed = 1.4f;
		break;
	case MageAnimationType::Attack2:
		m_spAnimator->SetAnimation(m_spModel->GetAnimation("Attack2"), false, 0.25f);
		m_animSpeed = 1.0f;
		break;
	case MageAnimationType::BeamChant:
		m_spAnimator->SetAnimation(m_spModel->GetAnimation("BeamChant"), false, 0.25f);
		m_animSpeed = 1.2f;
		break;
	case MageAnimationType::BeamST:
		m_spAnimator->SetAnimation(m_spModel->GetAnimation("BeamST"), false, 0.1f);
		m_animSpeed = 1.0f;
		break;
	case MageAnimationType::BeamRPT:
		m_spAnimator->SetAnimation(m_spModel->GetAnimation("BeamRPT"), true, 0.08f);
		m_animSpeed = 1.0f;
		break;
	case MageAnimationType::BeamEND:
		m_spAnimator->SetAnimation(m_spModel->GetAnimation("BeamEND"), false, 0.16f);
		m_animSpeed = 1.0f;
		break;
	case MageAnimationType::AreaWideMagic:
		m_spAnimator->SetAnimation(m_spModel->GetAnimation("AreaWideMagic"), false, 0.20f);
		m_animSpeed = 1.2f;
		break;
	case MageAnimationType::EnemySpawnChant:
		m_spAnimator->SetAnimation(m_spModel->GetAnimation("EnemySpawnChant"), false, 0.20f);
		m_animSpeed = 1.2f;
		break;
	case MageAnimationType::GetHit:
		m_spAnimator->SetAnimation(m_spModel->GetAnimation("GetHit"), false, 0.21f);
		m_animSpeed = 0.8f;
		break;
	case MageAnimationType::Roar:
		m_spAnimator->SetAnimation(m_spModel->GetAnimation("Roar"), false, 0.25f);
		m_animSpeed = 1.0f;
		break;
	case MageAnimationType::Die:
		m_spAnimator->SetAnimation(m_spModel->GetAnimation("Die"), false, 0.25f);
		m_animSpeed = 0.6f;
		break;
	case MageAnimationType::Idle:
		m_spAnimator->SetAnimation(m_spModel->GetAnimation("Idle"), true, 0.21f);
		m_animSpeed = 1.0f;
		break;
	case MageAnimationType::Walk:
		m_spAnimator->SetAnimation(m_spModel->GetAnimation("Walk"), true, 0.21f);
		m_animSpeed = 1.0f;
		break;
	}
}
