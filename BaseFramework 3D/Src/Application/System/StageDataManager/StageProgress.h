#pragma once

#include<string>

// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// /////
// ステージの進み具合 (シングルトン)
// ----- ----- ----- ----- ----- ----- ----- ----- ----- -----
// ・今のステージ名と、そのステージを始めた時点のプレイ時間を覚える
// ・シーンを作り直しても消えない (次のステージへの切り替えや、リトライで使う)
// ・最初から始めるとき(タイトルから)や、クリアしたときは、Reset()で戻す
// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// ///// /////
class StageProgress
{
public:

	// 最初のステージに戻す
	void Reset()
	{
		m_currentStageName = kFirstStageName;
		m_stageStartPlayTime = 0.0f;
	}

	// 次のステージへ進める
	// stageName : Asset/Data/Stage/ の中のフォルダー名
	// playTime  : ここまでのプレイ時間(秒)
	void Advance(const std::string& stageName, const float playTime)
	{
		m_currentStageName = stageName;
		m_stageStartPlayTime = playTime;
	}

	const std::string& GetCurrentStageName()const { return m_currentStageName; }

	float GetStageStartPlayTime()const { return m_stageStartPlayTime; }

private:

	// 最初のステージ名
	static constexpr const char* kFirstStageName = "Stage01";

	// 今のステージ名
	std::string m_currentStageName = kFirstStageName;

	// 今のステージを始めた時点のプレイ時間 (秒)
	float m_stageStartPlayTime = 0.0f;

private:

	StageProgress() = default;
	~StageProgress() = default;

public:

	static StageProgress& Instance()
	{
		static StageProgress instance;
		return instance;
	}

};
