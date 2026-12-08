#include "TutorialUI.h"

#include"../../../System/TimeManager/TimeManager.h"

namespace
{
	// 課題ごとの画像 (Combo / Spin / Parry の順)
	const char* const kTaskPath[3] =
	{
		"Asset/Textures/UI/Tutorial/tutorial_task_triple_attack.png",
		"Asset/Textures/UI/Tutorial/tutorial_task_spin_slash.png",
		"Asset/Textures/UI/Tutorial/tutorial_task_parry.png",
	};

	const char* const kKeyPath[3] =
	{
		"Asset/Textures/UI/Tutorial/tutorial_key_left_click.png",
		"Asset/Textures/UI/Tutorial/tutorial_key_left_hold.png",
		"Asset/Textures/UI/Tutorial/tutorial_key_parry.png",
	};

	// 画像の幅 (高さは、課題の名前が36、操作の説明が70で共通)
	constexpr int kTaskWidth[3] = { 233, 208, 258 };
	constexpr int kKeyWidth[3]  = { 179, 179, 289 };

	// 段階から、配列の番号にする (Combo=0 Spin=1 Parry=2)
	int ToIndex(const TutorialManager::Step step)
	{
		return static_cast<int>(step) - static_cast<int>(TutorialManager::Step::Combo);
	}
}

void TutorialUI::Init()
{
	InitTexture(m_spPanelTex, "Asset/Textures/UI/Tutorial/tutorial_panel_400x200.png");

	for (int i = 0; i < 3; i++)
	{
		InitTexture(m_spTaskTex[i], kTaskPath[i]);
		InitTexture(m_spKeyTex[i], kKeyPath[i]);
	}

	InitTexture(m_spDigitsTex, "Asset/Textures/UI/Tutorial/tutorial_digits.png");
	InitTexture(m_spSlashTex, "Asset/Textures/UI/Tutorial/tutorial_digit_slash.png");

	m_alpha = 0.0f;
}

void TutorialUI::Update()
{
	auto spManager = m_wpManager.lock();

	// 進行役がいなくなったら、このUIも消える
	if (!spManager || spManager->IsExpired())
	{
		Destroy();

		return;
	}

	const TutorialManager::Step step = spManager->GetStep();

	const bool isShow = IsTaskStep(step);

	if (isShow)
	{
		// 出している課題の内容を覚えておく (消えていく間も、同じ絵を出すため)
		m_drawStep     = step;
		m_drawCount    = spManager->GetStepCount();
		m_drawRequired = spManager->GetRequiredCount();
	}

	// 出す時は濃く、出さない時は薄く (ゲームの時間の進み方に関係なく、実時間で進める)
	const float dt = TimeManager::Instance().GetUnscaleeDeltaTime() / kFadeDuration;

	m_alpha = std::clamp(m_alpha + (isShow ? dt : -dt), 0.0f, 1.0f);
}

void TutorialUI::DrawSprite()
{
	if (m_alpha <= 0.0f)
	{
		return;
	}

	// パネル
	DrawImage(m_spPanelTex, kPanelLeft, kPanelCenterY, kPanelW, kPanelH, m_alpha);

	// パネルの中身
	DrawTask(m_alpha);
}

void TutorialUI::InitTexture(std::shared_ptr<KdTexture>& tex, const std::string& filePath)
{
	if (tex) { return; }

	tex = std::make_shared<KdTexture>();
	tex->Load(filePath);
}

void TutorialUI::DrawImage(const std::shared_ptr<KdTexture>& tex, const int x, const int y, const int w, const int h, const float alpha)
{
	if (!tex)
	{
		return;
	}

	Math::Color color = { 1.0f,1.0f,1.0f,alpha };

	KdShaderManager::Instance().m_spriteShader.DrawTex(
		tex,
		x, y,
		w, h,
		nullptr, &color, m_pivot);
}

int TutorialUI::DrawNumber(const int value, const int x, const int y, const float alpha)
{
	if (!m_spDigitsTex)
	{
		return 0;
	}

	const std::string text = std::to_string(std::max(value, 0));

	Math::Color color = { 1.0f,1.0f,1.0f,alpha };

	int drawX = x;

	for (const char ch : text)
	{
		const int digit = ch - '0';

		// 数字画像から、この数字の部分だけを切り出す
		Math::Rectangle rc = { digit * kDigitW, 0, kDigitW, kDigitH };

		KdShaderManager::Instance().m_spriteShader.DrawTex(
			m_spDigitsTex,
			drawX, y,
			kDigitW, kDigitH,
			&rc, &color, m_pivot);

		drawX += kDigitW;
	}

	return drawX - x;
}

void TutorialUI::DrawTask(const float alpha)
{
	const int index = ToIndex(m_drawStep);

	if (index < 0 || index >= 3)
	{
		return;
	}

	const int left = kPanelLeft + kInnerLeft;

	// 課題の名前
	DrawImage(m_spTaskTex[index], left, kPanelCenterY + kTitleOffsetY, kTaskWidth[index], kTaskH, alpha);

	// 操作の説明
	DrawImage(m_spKeyTex[index], left, kPanelCenterY + kKeyOffsetY, kKeyWidth[index], kKeyH, alpha);

	// 達成回数 (今の回数 / 必要な回数)
	const int counterY = kPanelCenterY + kCounterOffsetY;

	int x = left;

	x += DrawNumber(m_drawCount, x, counterY, alpha);

	DrawImage(m_spSlashTex, x, counterY, kDigitW, kDigitH, alpha);
	x += kDigitW;

	DrawNumber(m_drawRequired, x, counterY, alpha);
}

bool TutorialUI::IsTaskStep(const TutorialManager::Step step)
{
	return step == TutorialManager::Step::Combo
		|| step == TutorialManager::Step::Spin
		|| step == TutorialManager::Step::Parry;
}
