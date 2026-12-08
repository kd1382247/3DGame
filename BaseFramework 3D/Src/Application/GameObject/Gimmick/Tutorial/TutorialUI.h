#pragma once

#include"TutorialManager.h"

// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// /////
// チュートリアルの表示 (画面の左に、今の課題のパネルを出す)
// ----- ----- ----- ----- ----- ----- ----- ----- ----- -----
// ・TutorialManager が作る。進行は TutorialManager が持ち、ここは状態を読んで描くだけ
// ・パネルの中身 : 課題の名前 / 操作の説明 / 達成回数 (今の回数 / 必要な回数)
// ・課題が始まったら出て、全部終わったら消える (ふわっと出入りする)
// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// /////
class TutorialUI :public KdGameObject
{
public:

	TutorialUI() {}
	~TutorialUI()override {}

	void Init()override;
	void Update()override;
	void DrawSprite()override;

	void SetManager(const std::shared_ptr<TutorialManager>& spManager) { m_wpManager = spManager; }

private:

	void InitTexture(std::shared_ptr<KdTexture>& tex, const std::string& filePath);

	// 画像を、そのままの大きさで描く (xは左端、yは縦の中央)
	void DrawImage(const std::shared_ptr<KdTexture>& tex, const int x, const int y, const int w, const int h, const float alpha);

	// 数字を左端から描く。描いた幅を返す
	int DrawNumber(const int value, const int x, const int y, const float alpha);

	// 今の段階の課題を描く
	void DrawTask(const float alpha);

	// 表示する段階か (課題の最中だけ表示する)
	static bool IsTaskStep(const TutorialManager::Step step);

private:

	std::weak_ptr<TutorialManager> m_wpManager;

	// 画像
	std::shared_ptr<KdTexture> m_spPanelTex;

	std::shared_ptr<KdTexture> m_spTaskTex[3];		// 課題の名前 (Combo / Spin / Parry の順)
	std::shared_ptr<KdTexture> m_spKeyTex[3];		// 操作の説明 (同じ順)

	std::shared_ptr<KdTexture> m_spDigitsTex;		// 0〜9が横一列に並んだ画像
	std::shared_ptr<KdTexture> m_spSlashTex;

	// 今の表示の濃さ (0:消えている 1:出ている)
	float m_alpha = 0.0f;

	// 表示している段階 (消えていく間も、この課題の絵を出し続ける)
	TutorialManager::Step m_drawStep = TutorialManager::Step::Combo;

	// 表示している課題の達成回数と必要な回数 (消えていく間も、この値を出し続ける)
	int m_drawCount = 0;
	int m_drawRequired = 0;

	// ===== 画面上の大きさ・位置(解像度 1280 x 720、画面中心が原点、上がプラス) =====
	// パネル (画像と同じ大きさ)
	static constexpr int kPanelW = 400;
	static constexpr int kPanelH = 200;

	// パネルの左端と、縦の中央
	static constexpr int kPanelLeft    = -610;
	static constexpr int kPanelCenterY = 200;

	// パネルの中の、左端の余白
	static constexpr int kInnerLeft = 24;

	// パネルの中の、各行の縦の中央 (パネルの中央からのずれ。上がプラス)
	static constexpr int kTitleOffsetY   = 62;		// 課題の名前
	static constexpr int kKeyOffsetY     = -3;		// 操作の説明
	static constexpr int kCounterOffsetY = -66;		// 達成回数

	// 課題の名前の画像の高さ
	static constexpr int kTaskH = 36;

	// 操作の説明の画像の高さ
	static constexpr int kKeyH = 70;

	// 数字1つぶんの大きさ (digits画像は、22 x 36 が10個並んでいる)
	static constexpr int kDigitW = 22;
	static constexpr int kDigitH = 36;

	// 出入りにかける時間 [秒]
	static constexpr float kFadeDuration = 0.3f;

	// Texture描画の基準点(左端・縦の中央)
	const Math::Vector2 m_pivot = { 0.0f,0.5f };
};
