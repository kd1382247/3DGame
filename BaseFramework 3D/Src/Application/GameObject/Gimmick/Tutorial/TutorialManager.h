#pragma once

#include"../StageGimmick.h"
#include"../Room/RoomLink.h"

class Player;
class DummyBase;
class TutorialUI;

// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// /////
// チュートリアルの進行役 (Tutorialタイプの部屋に紐づけて、エディタで置く)
// ----- ----- ----- ----- ----- ----- ----- ----- ----- -----
// 進行 : 待機 → 三段攻撃 → 回転切り → パリィ → 終了
// ・部屋が戦闘中になったら始める (クリア済みの部屋では始めない)
// ・課題ごとに、前のダミーを消してから、次のダミーを出す
//     三段攻撃 : CactasDummy 1体   → 三段目を当てた回数
//     回転切り : CactasDummy 3体   → 回転切りを使った回数 (3体に当たっても1回)
//     パリィ   : StarFishDummy 1体 → パリィに成功した回数
// ・全部の課題が終わったら、ダミーを消して、部屋をクリア後の演出(Outro)へ進める
// ・当たった数は、ダミー(DummyBase)とプレイヤー(PlayerParry)が数えたものを読む
// ・表示(UI)はここには持たない。UIは、GetStep() と IsStepCleared() を読んで表示する
// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// /////
class TutorialManager :public StageGimmick
{
public:

	// チュートリアルの段階 (並びは進む順。IsStepClearedが大小で比べるので、順番を変えない)
	enum class Step
	{
		Waiting,	// 待機 (部屋が戦闘中になるのを待っている)
		Combo,		// 三段攻撃の課題
		Spin,		// 回転切りの課題
		Parry,		// パリィの課題
		Finished	// 終了
	};

	TutorialManager() {}
	~TutorialManager()override {}

	void Init()override;
	void Update()override;

	void DrawDebug()override;

	void DrawInspectorHeader()override;
	void DrawInspector()override;

	void SetUpReference()override;

	nlohmann::json SaveData()const override;
	void LoadData(const nlohmann::json& json)override;

	//===============UIが読む情報===============//

	// 今の段階
	Step GetStep()const { return m_step; }

	// その課題をクリアしたか (Combo / Spin / Parry を渡す。終了した後は、すべてtrue)
	bool IsStepCleared(const Step step)const
	{
		return static_cast<int>(m_step) > static_cast<int>(step);
	}

	// チュートリアルが全部終わったか
	bool IsFinished()const { return m_step == Step::Finished; }

	// 今の課題の達成回数と、必要な回数 (課題の外では 0)
	int GetStepCount()const { return m_stepCount; }
	int GetRequiredCount()const
	{
		switch (m_step)
		{
		case Step::Combo: return m_requiredCombo;
		case Step::Spin:  return m_requiredSpin;
		case Step::Parry: return m_requiredParry;
		default:          return 0;
		}
	}

private:

	// 段階ごとの毎フレームの処理
	void UpdateWaiting(const std::shared_ptr<Room>& spRoom, const std::shared_ptr<Player>& spPlayer);

	// 課題の達成回数を数える。必要な回数に届いたら true を返す
	bool UpdateCombo();
	bool UpdateSpin();
	bool UpdateParry(const std::shared_ptr<Player>& spPlayer);

	// 段階を始める (最初の課題を始める時に使う。ダミーを出す)
	void StartStep(const Step step, const std::shared_ptr<Room>& spRoom, const std::shared_ptr<Player>& spPlayer);

	// その段階のダミーを出す (StartStepと、ダミーが消え終わった後から呼ぶ)
	void SpawnStepDummies(const Step step, const std::shared_ptr<Room>& spRoom, const std::shared_ptr<Player>& spPlayer);

	// 消えるのを待っているダミーが、全部消えたら、次の課題のダミーを出す (最後なら、Outroへ進める)
	void UpdateVanishWait(const std::shared_ptr<Room>& spRoom, const std::shared_ptr<Player>& spPlayer);

	// 今の課題をクリアして、次の段階へ進む (ダミーを消し始める)
	void AdvanceStep(const std::shared_ptr<Room>& spRoom, const std::shared_ptr<Player>& spPlayer);

	// 全部の課題が終わった (最後のダミーが消え終わったら呼ぶ。部屋をクリア後の演出へ進める)
	void FinishTutorial(const std::shared_ptr<Room>& spRoom);

	// ダミーを1体出す。ワールド位置は、呼ぶ側が決めて渡す
	void SpawnDummy(const std::string& className, const Math::Vector3& pos);

	// 出しているダミーを、すべてシーンから外す (消える演出が終わった後に呼ぶ)
	void ClearDummies();

	// 部屋の中心からのずれを、ワールド位置にする (Yは、プレイヤーがいる地面の高さに合わせる)
	Math::Vector3 CalcSpawnPos(const std::shared_ptr<Room>& spRoom, const std::shared_ptr<Player>& spPlayer,
		const Math::Vector3& offset)const;

private:

	// 紐づける部屋
	RoomLink m_roomLink;

	std::weak_ptr<Player> m_wpPlayer;

	// この進行役が作った、表示用のUI
	std::weak_ptr<TutorialUI> m_wpUI;

	// 今の段階
	Step m_step = Step::Waiting;

	// 今の段階で出しているダミー
	std::vector<std::weak_ptr<DummyBase>> m_wpDummies;

	// 今の課題の達成回数
	int m_stepCount = 0;

	// 回転切りで、数え終わった番号 (これより大きい番号が当たったら、新しい回転切りとして数える)
	int m_countedSpinId = 0;

	// パリィの段階を始めた時の、パリィ成功数 (ここからの増え方で数える)
	int m_parryBaseCount = 0;

	// 課題をクリアして、ダミーが消えるのを待っているか (待っている間は、数えない)
	bool m_isWaitingVanish = false;

	// 部屋がTutorialタイプではないと知らせたか (ログを1回だけ出す)
	bool m_warnedWrongRoomType = false;

	// 部屋が選ばれていないと知らせたか (ログを1回だけ出す)
	bool m_warnedNoLink = false;

	//===============エディタで決める値(JSONに保存する)===============//

	// 課題ごとの必要な回数
	int m_requiredCombo = 3;
	int m_requiredSpin  = 3;
	int m_requiredParry = 3;

	// ダミーを出す位置 (部屋の中心からのずれ。部屋の向きを基準にする)
	Math::Vector3 m_comboDummyOffset = Math::Vector3::Zero;
	Math::Vector3 m_spinDummyOffset  = Math::Vector3::Zero;	// 3体の真ん中
	Math::Vector3 m_parryDummyOffset = Math::Vector3::Zero;

	// 回転切りの3体を並べる間隔 (真ん中から、左右へこの距離)
	float m_spinDummySpacing = 3.0f;
};
