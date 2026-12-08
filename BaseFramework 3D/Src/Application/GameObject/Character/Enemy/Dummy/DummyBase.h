#pragma once

#include"../EnemyBase.h"

//==================================================================
// チュートリアル用のダミー敵の共通クラス
//  ・その場から動かない(プレイヤーがある程度近づいたら、その方を向く。離れたら元の向きに戻る)
//  ・HPが0になってもDieStateにならず、数秒後にHPが全回復して復活する
//    (HPが0の間は攻撃を受け付けない)
//==================================================================
class DummyBase :public EnemyBase
{
public:

	DummyBase() {}
	~DummyBase()override {}

	// ダミーは動かない
	float GetMoveSpeed()const override { return 0.0f; }

	//===============Home===============//

	// 元の位置と元の向きを記録する(Updateから毎フレーム呼ぶ。プレイ中は最初の1回だけ記録し、エディタ編集中は配置に追従する)
	void UpdateHomePos();

	const Math::Vector3& GetHomePos()const { return m_homePos; }

	// 元の位置からの水平距離
	float GetDistanceFromHome()const;

	//===============Reach / Facing===============//

	// プレイヤーに到達したかを更新する(m_hasReachedTarget。攻撃を始めるきっかけになる)
	void UpdateReach();

	// 向きを更新する(プレイヤーが GetFaceDistance() 以内ならプレイヤーの方を向き、離れていたら元の向きに戻る)
	void UpdateFacing();

	// プレイヤーの方を向き始める距離 [m]
	virtual float GetFaceDistance()const = 0;

	//===============Hit===============//

	// 被弾を受け付けるか(HPが0の間は受け付けない)
	// (出てきている最中と、消えている最中も受け付けない)
	bool CanReceiveHit()const { return !GetHealth().IsDead() && !m_isVanishing && !m_isSpawning; }

	//===============HitRecord===============//

	// 被弾した時に、プレイヤーのどの攻撃で当てられたかを記録する (OnHit から、HPを減らす前に呼ぶ)
	// ・コンボの最後(三段目)の攻撃で当てられた回数
	// ・最後に当てられた回転切りの番号 (1回の回転切りで何度当たっても、同じ番号)
	void RecordHit();

	// 三段目の攻撃で当てられた回数
	int GetFinisherHitCount()const { return m_finisherHitCount; }

	// 最後に当てられた回転切りの番号 (まだ当てられていなければ0)
	int GetLastSpinHitId()const { return m_lastSpinHitId; }

	//===============Down===============//

	// HPが0になった時に呼ぶ(復活までの時間を数え始める)
	void StartDown();

	// 復活までの時間を進める。時間が来たらHPを全回復して true を返す
	bool UpdateDown();

	// HPが0になってから復活するまでの時間 [秒]
	virtual float GetReviveTime()const = 0;

	//===============Spawn===============//

	// 出てくる動きを始める (足元から大きくなって出てくる。Init()の後、シーンに追加する前に呼ぶ。呼ばなければ最初から元の大きさ)
	void StartSpawn();

	// 出てきている最中か
	bool IsSpawning()const { return m_isSpawning; }

	// 出てくる動きを進める (Updateの最初で、出てきている間だけ呼ぶ)
	void UpdateSpawn();

	//===============Vanish===============//

	// 課題をクリアして、消え始める (やられ状態になり、やられモーションが終わったら、自分でDestroy()する)
	// 消え始めたあとは、攻撃も被弾もしなくなる。何度呼んでも1回だけ始まる
	void StartVanish();

	// 消え始めたか
	bool IsVanishing()const { return m_isVanishing; }

	//===============AutoHeal===============//

	// HPが減っている間、最後の被弾からの時間を数える。時間が来たらHPを全回復する
	void UpdateAutoHeal();

	// 回復までの時間をやり直す(被弾した時に呼ぶ)
	void ResetHealTimer() { m_healTimer = 0.0f; }

	// 最後の被弾から、HPが全回復するまでの時間 [秒]
	virtual float GetHealWaitTime()const = 0;

	//===============Return===============//

	// 元の位置から離れている時間を数える。戻り始める時間になったら true を返す
	bool UpdateAwayTimer();

	// 離れている時間をやり直す(被弾した時などに呼ぶ)
	void ResetAwayTimer() { m_awayTimer = 0.0f; }

	// 元の位置へ戻る動きを始める
	void StartReturn();

	// 元の位置へ、lerpで少しずつ戻る。戻り終わったら true を返す
	bool UpdateReturn();

	// 元の位置からこの距離より離れたら、戻るまでの時間を数え始める [m]
	virtual float GetReturnStartDistance()const = 0;

	// 離れてから、元の位置へ戻り始めるまでの待ち時間 [秒]
	virtual float GetReturnWaitTime()const = 0;

	// 元の位置へlerpで戻るのにかける時間 [秒]
	virtual float GetReturnDuration()const = 0;


	//===============Effect===============//

	void PlayPurpleSmokeEffect();
	void PlayWhiteSmokeEffect();

protected:

	// 消え始める時に呼ばれる。各ダミーが、自分のやられ状態(DieState)へ切り替える
	virtual void OnStartVanish() = 0;

	// 元の位置と、元の向き(水平方向)
	Math::Vector3 m_homePos = {};
	Math::Vector3 m_homeFacingDir = Math::Vector3::Forward;
	bool          m_isHomeRecorded = false;

	// コンボの三段目で当てられた回数
	int           m_finisherHitCount = 0;

	// 最後に当てられた回転切りの番号
	int           m_lastSpinHitId = 0;

	// 出てくるのにかける時間 [秒]
	static constexpr float kSpawnDuration = 0.5f;

	// 出てきている最中か / 出てきてからの経過時間 [秒]
	bool          m_isSpawning = false;
	float         m_spawnTimer = 0.0f;

	// 消え始めたか
	bool          m_isVanishing = false;

	// Downになってからの経過時間 [秒]
	float         m_downTimer = 0.0f;

	// 最後の被弾からの経過時間 [秒](HPが減っている間だけ数える)
	float         m_healTimer = 0.0f;

	// 元の位置から離れている時間 [秒]
	float         m_awayTimer = 0.0f;

	// 戻り始めた位置と、戻り始めてからの経過時間 [秒]
	Math::Vector3 m_returnStartPos = {};
	float         m_returnTimer = 0.0f;
};
