#pragma once

#include"../StageGimmick.h"

class Player;

class CameraBase;

class Room :public StageGimmick
{
public:

	enum class RoomType
	{
		Normal,   // 通常部屋  
		Boss,     // ボス部屋
		NextState, // 次のステージに進む 
		Tutorial   // チュートリアル(演出なしですぐ戦闘中になり、チュートリアルが終わるまで続く)
	};

	// 部屋の状態
	enum class RoomState
	{
		Unvisited,	// 未訪問
		Intro,		// 戦闘前の演出中(ボス部屋に限らず、全部の部屋で通る)
		InCombat,	// 戦闘中
		Tutorial,  // チュートリアル
		BossDefeat,	// ボスを倒した演出中(ボス部屋だけ通る)
		Outro,		// クリア後の演出中(扉が開く演出。全部の部屋で通る)
		Cleared		// クリア済み
	};


	Room() { SetSwapScaleOnOddQuarter(true); }
	~Room() = default;

	void Init()override;
	void Update()override;

	void DrawDebug()override;

	void DrawInspectorHeader()override;
	void DrawInspector()override;

	void SetUpReference()override;

	nlohmann::json SaveData()const override;
	void LoadData(const nlohmann::json& json) override;

	DirectX::BoundingBox GetBox()const;

	// 次に進むステージ名を返す
	const std::string& GetNextStageName()const { return m_nextStageName; }

	// 箱の中にいるか
	bool IsInside(const Math::Vector3& pos)const;
	bool IsInsideCore(const Math::Vector3& pos,float bodyRadius)const;

	// 内側の箱。marginの分だけ、X/Zを両側から縮める(体の半径を入れる)
	DirectX::BoundingBox GetCoreBox(float margin)const;

	// 次のステージに進む箱 (NextStageの部屋だけで使う。この箱に入ると、次のステージへ進む)
	// 部屋の中心からのずれと大きさを、親ステージの回転に合わせて回した箱を返す
	DirectX::BoundingBox GetNextStageBox()const;

	// 部屋の中心からのずれ(部屋の向きを基準にした値)を、親ステージの回転に合わせて回したワールド位置にして返す
	// (部屋に置くものの位置を決めるために使う。チュートリアルのダミーの位置など)
	Math::Vector3 GetPosFromRoomOffset(const Math::Vector3& localOffset)const;

	void SetRoomType(const RoomType type) { m_roomType = type; }
	RoomType GetRoomType()const { return m_roomType; }

	void SetRoomType(const std::string& typeName);
	std::string GetRoomTypeName()const { return m_roomTypeName[static_cast<int>(GetRoomType())]; }

	// 部屋は大きな箱なので、中にあるギミックを選べるように優先度を下げる
	int GetSelectPriority() const override { return -1; }

	// 戦闘開始かどうか
	bool IsCombat()const { return m_roomState == RoomState::InCombat; }
	
	// チュートリアルかどうか
	bool IsTutorial()const { return m_roomState == RoomState::Tutorial; }

	// ボス戦かどうか
	bool IsBossCombat()const { return m_roomState == RoomState::InCombat && m_roomType == RoomType::Boss; }

	// 戦闘前の演出中なのか(ミッションの文字・ボスの登場演出。プレイヤーが操作できない)
	bool IsIntro()const { return m_roomState == RoomState::Intro; }

	bool IsOutro()const { return m_roomState == RoomState::Outro; }

	// ボスのイントロ中なのか
	bool IsBossIntro()const { return m_roomState == RoomState::Intro && m_roomType == RoomType::Boss; }

	// ボスを倒した演出中なのか
	bool IsBossDefeat()const { return m_roomState == RoomState::BossDefeat && m_roomType == RoomType::Boss; }

	RoomState GetRoomState()const { return m_roomState; }

	// 部屋をクリアしているのか
	bool IsCleared()const { return m_roomState == RoomState::Cleared; }

	// アウトロを始める
	void StartOutro() { ChangeState(RoomState::Outro); }

	// クリア済みの状態にする (チェックポイントから再開するとき、クリアしていた部屋に使う)
	// 演出は飛ばして、部屋の中に置いてある敵は、倒した後なので消す
	void RestoreCleared();

	// デバッグ用 : この部屋を、すぐにクリアにする (Playerのデバッグキーから呼ぶ)
	// 部屋の中の敵は倒れて、扉が開く演出に進む。戦闘中ではなくなるので、スポナーも止まる
	// ボス部屋(クリアがゲームクリアになる)と、戦闘のない次のステージに進む部屋は、何もしない
	void DebugForceClear();

	// 戦闘前の演出が終わったことを知らせる(演出の仕組みができたら、そこから呼ぶ)
	void FinishIntro();

	// ボスを倒した時に、撃破演出をするか(ボス部屋だけで使う。OFFなら、すぐ扉が開く演出に進む)
	bool IsBossDefeatDirectionEnabled()const { return m_playBossDefeatDirection; }

	// ボスを倒したことを知らせる(ボス撃破の演出を始める。戦闘中のボス部屋だけ受け付ける)
	// 部屋の中の敵は、ボスと同時に全員倒される
	void StartBossDefeat();

	// ボスを倒した演出が終わったことを知らせる(ボス撃破の演出から呼ぶ)
	void FinishBossDefeat();

	// 扉が開く演出が終わったことを知らせる(演出の仕組みができたら、そこから呼ぶ)
	void FinishOutro();

	// 柵(RoomGate)を閉じておく状態か。柵が見る用
	// 閉じる:戦闘前の演出中・戦闘中・ボス撃破の演出中 / 開く:未訪問・扉の演出中・クリア済み
	bool ShouldCloseGate()const
	{
		return m_roomState == RoomState::Intro
			|| m_roomState == RoomState::InCombat
		    || m_roomState == RoomState::Tutorial
			|| m_roomState == RoomState::BossDefeat;
	}

	// 部屋の箱の中にいる、生きている敵の数を数える
	int CountAliveEnemies()const;

private:

	void UpdateRoomState();

	// 次のステージへの切り替えを、GameSceneに頼む
	void RequestNextStage();

	// NextStageの部屋の毎フレームの処理 (Coreに入った後、次に進む箱に入ったかを調べる)
	void UpdateNextStage();

	// Coreに入った後の、カメラのZ軸の追従を止める / 再開する
	void SetCameraFollowLockZ(bool isLock);


	// ボスに登場演出の開始を伝える
	bool StartBossIntro();

	// 戦闘前の演出中、マウスでのカメラ回転を止める / 再開する
	void SetCameraLock(bool isLock);

	// 状態を変える(ログも出す)
	void ChangeState(RoomState next);

	// 状態ごとの毎フレームの処理
	void UpdateIntro();
	void UpdateCombat();
	void UpdateBossDefeat();
	void UpdateOutro();

	bool SpawnerFinished();


	// 部屋にいる敵を倒す
	void InRoomEnemyDestroy();

	std::weak_ptr<Player>m_wpPlayer;
	std::weak_ptr<CameraBase>m_wpCamera;
	bool m_isPlayerInside = false;

	// 内側の箱(バトル開始の判定範囲)。部屋の中心からのずれと、大きさ(幅・高さ・奥行き)
	// 壁沿いに歩いても必ず通る場所に置く(抜け道ができないようにする)
	Math::Vector3 m_coreOffset = Math::Vector3::Zero;
	Math::Vector3 m_coreSize = { 8.0f,6.0f,8.0f };

	bool  m_isPlayerInCore = false;

	// プレイヤーの半径(Editではプレイヤーがいないので、内側の箱の表示用に初期値を入れておく)
	float m_bodyRadius=0.5f;

	RoomType m_roomType = RoomType::Normal;

	const std::string m_roomTypeName[4] = { { "Normal" },{ "Boss" },{ "NextStage" },{ "Tutorial" } };


	RoomState m_roomState = RoomState::Unvisited;

	// 演出の長さ(秒)。演出の仕組みができるまでの仮の待ち時間
	float m_introDuration = 2.0f;		// 戦闘前の演出
	float m_bossDefeatDuration = 3.0f;	// ボスを倒した演出(ボス部屋だけ)
	float m_outroDuration = 2.0f;		// 扉が開く演出

	// 今の状態になってからの経過時間(状態が変わるたびに0に戻る)
	float m_stateTimer = 0.0f;

	bool  m_waitBossIntro = false;

	// ボスの撃破演出が終わる(FinishBossDefeatが呼ばれる)のを待っているか
	bool  m_waitBossDefeat = false;

	// ボスを倒した時に、撃破演出をするか(ボス部屋だけで使う。Inspectorで変えられて、ボス部屋だけJSONに保存する)
	bool  m_playBossDefeatDirection = true;

	// 次に進むステージ名 (次のステージに進む部屋だけで使う)
	std::string m_nextStageName = {};

	// 次に進む箱の、部屋の中心からのずれと、大きさ(幅・高さ・奥行き)
	Math::Vector3 m_nextStageBoxOffset = Math::Vector3::Zero;
	Math::Vector3 m_nextStageBoxSize   = { 4.0f,4.0f,4.0f };

	// Coreに入ったか (入った後だけ、次に進む箱が有効になる。部屋の外に出ると戻る)
	bool m_isNextStageEntered = false;

};