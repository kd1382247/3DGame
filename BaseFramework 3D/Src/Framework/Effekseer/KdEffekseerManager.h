#pragma once

class KdEffekseerObject;

class KdEffekseerManager
{
public:

	void Create(int w, int h);

	void Update();
	void Draw();

	struct PlayEfkInfo
	{
		std::string FileName = "";
		Math::Vector3 Pos = Math::Vector3::Zero;
		Math::Vector3 Size = Math::Vector3::One;
		Math::Vector3 Rotate = Math::Vector3::Zero;
		float Speed = 1.0f;
		int   StartFrame = 0;
		int   EndFrame = -1; // -1なら終了フレームを指定しない
		bool IsLoop = false;
	};

	// Effekseerエフェクト再生
	std::weak_ptr<KdEffekseerObject> Play(const std::string& effName, const DirectX::SimpleMath::Vector3& pos, const float size = 1, const float speed = 1, const bool isLoop = false,const int startFrame=0,const int endFrame=-1, const Math::Vector3& rotate = Math::Vector3::Zero);

	void StopAllEffect();
	void StopEffect(const std::string& name);
	void StopEffect(const Effekseer::Handle& handle);

	
	// エフェクト更新の　停止/再開
	void SetPause(bool pause) { m_isPause = pause; }

	void Release();
	void Reset();

	void SetPos(const int handle, const Math::Vector3& pos);
	void SetRotation(const int handle, const Math::Vector3& axis, const float angle);
	void SetRotation(const int handle, const Math::Vector3& rotation);

	void SetWorldMatrix(const int handle, const Math::Matrix& mWorld);

	void SetScale(const int handle, const Math::Vector3& scale);
	void SetScale(const int handle, const float scale);

	void SetSpeed(const int handle, const float speed = 1.0f);

	void SetPause(const int handle, const bool isPause);

	// 再生中かどうか
	const bool IsPlaying(const int handle) const;

	// 指定ハンドルの再生が終了しているかどうか
	// (ハンドルは値そのものなので、KdEffekseerObjectが既に破棄されていても、
	//  そもそも一度も再生していない(無効なハンドルの)場合でも安全に判定できる)
	bool HasEffectFinished(const Effekseer::Handle& handle) const;

	// カメラセット
	void SetCamera(const std::shared_ptr<KdCamera>& camera)
	{
		m_wpCamera = camera;
	}

	void LoadEffekseer(const std::string& fileName);

private:

	const Effekseer::Vector3D GetEfkVec3D(const Math::Vector3& vec) const
	{
		return Effekseer::Vector3D(vec.x, vec.y, vec.z);
	}

	// Effekseerエフェクトの再生
	std::weak_ptr<KdEffekseerObject> Play(const PlayEfkInfo& info);
	std::weak_ptr<KdEffekseerObject> Play(const std::shared_ptr<KdEffekseerObject>& spObject);

	void UpdateEffekseerEffect();
	void UpdateEkfCameraMatrix();

	// エフェクトのレンダラー
	EffekseerRendererDX11::RendererRef m_efkRenderer = nullptr;

	// エフェクトのマネージャー
	Effekseer::ManagerRef m_efkManager = nullptr;

	// エフェクトリスト
	std::unordered_map<std::string, std::shared_ptr<KdEffekseerObject>> m_effectMap{};
	std::list<std::shared_ptr<KdEffekseerObject>>						m_nowEffectPlayList{};

	// カメラ
	std::weak_ptr<KdCamera> m_wpCamera;

	bool m_isPause = false;

public:

	static KdEffekseerManager& Instance()
	{
		static KdEffekseerManager instance;

		return instance;
	}

private:

	KdEffekseerManager() {}
	~KdEffekseerManager() { Release(); }
};

class KdEffekseerObject
{
public:

	// 再生中か
	bool IsPlaying();

	//エフェクトを止める
	void StopEffect()
	{
		SetLoop(false);
		KdEffekseerManager::Instance().StopEffect(GetHandle());
	}

	// 再生登録したマネージャー設定
	void SetParentManager(Effekseer::ManagerRef& parentManager)
	{
		m_parentManager = parentManager;
	}

	// 再生するエフェクト設定
	void SetEffect(Effekseer::EffectRef& effect) { m_effect = effect; }

	// ハンドル設定
	void SetHandle(Effekseer::Handle& handle) { m_handle = handle; }

	// 座標設定
	void SetPos(const Math::Vector3& pos);

	// 回転設定
	void SetRotation(const Math::Vector3& rotarion);

	// サイズ設定
	void SetScale(const Math::Vector3 scale = { 1.0f, 1.0f, 1.0f });
	void SetScale(const float scale = 1.0f);

	// 速度設定
	void SetSpeed(const float speed = 1.0f);

	// ワールド行列設定
	void SetWorldMatrix(const Math::Matrix& mWorld);

	// ループ設定
	void SetLoop(const bool isLoop = false) { m_info.IsLoop = isLoop; }

	// 再生するエフェクトの各種情報設定
	void SetPlayEfkInfo(const KdEffekseerManager::PlayEfkInfo& info) { m_info = info; }

	// エフェクト取得
	Effekseer::EffectRef& WorkEffect() { return m_effect; }
	const Effekseer::EffectRef& GetEffect() const { return m_effect; }

	// ハンドル取得
	const Effekseer::Handle& GetHandle() const { return m_handle; }

	// 座標取得
	const Math::Vector3 GetPos() { return m_info.Pos; }

	// サイズ取得
	const Math::Vector3 GetSize() const { return m_info.Size; }

	// 速度取得
	const float GetSpeed() const { return m_info.Speed; }

	// ループするかどうか
	const bool IsLoop() const { return m_info.IsLoop; }

	// エフェクトの各種情報取得
	KdEffekseerManager::PlayEfkInfo& WorkPlayEfkInfo()				{ return m_info; }
	const KdEffekseerManager::PlayEfkInfo& GetPlayEfkInfo() const	{ return m_info; }

	void AdvanceFrames(float frames)
	{
		m_elapsedFrames += frames;
	}

	bool HasReachedEndFrame() const
	{
		// 終了指定なし、または不正な範囲なら区間終了を判定しない
		if (m_info.EndFrame <= m_info.StartFrame)
		{
			return false;
		}

		return m_elapsedFrames >=
			static_cast<float>(m_info.EndFrame - m_info.StartFrame);
	}

	float GetProgress() const
	{
		// 終了指定なし、または不正な範囲なら0.0fを返す
		if (m_info.EndFrame <= m_info.StartFrame)
		{
			return 0.0f;
		}

		float rate = m_elapsedFrames/(m_info.EndFrame- m_info.StartFrame);

		// 0.0f～1.0fの範囲に収める
		return std::clamp(rate,0.0f,1.0f);
	}

private:

	Effekseer::ManagerRef				m_parentManager = nullptr;
	Effekseer::EffectRef				m_effect = nullptr;
	Effekseer::Handle					m_handle = -1;

	KdEffekseerManager::PlayEfkInfo		m_info = {};

	// 開始フレームから、追加で進んだフレーム数
	float m_elapsedFrames = 0.0f;

};

#define EffekseerPath "Asset/Data/Effect/"