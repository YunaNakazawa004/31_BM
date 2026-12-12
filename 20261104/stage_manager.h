//=============================================================================
// 
// ステージ管理ヘッダー [ stage_manager.h ]
// Author : Nakazawa Yuna
// 
//=============================================================================
#ifndef _STAGE_MANAGER_H_		// このマクロ定義がされていなかったら
#define _STAGE_MANAGER_H_		// 2重インクルード防止のマクロを定義する

#include "main.h"

//*****************************************************************************
// ステージ管理クラス
//*****************************************************************************
class CStageManager
{
public:
	// ステージ
	enum STAGE
	{
		STAGE_TUTORIAL = 0,		// チュートリアル
		STAGE_GRASS,			// 草原
		STAGE_SAND,				// 砂場
		STAGE_WATER,			// 水場
		STAGE_ROCK,				// 岩場
		STAGE_GOAL,				// ゴール
		STAGE_MAX
	};

	CStageManager();
	~CStageManager();

	static HRESULT Load(void);
	static void Unload(void);
	HRESULT Init(void);
	void Uninit(void);
	void Update(void);

	void Transition(const float fEnd);
	void Set(const int stage);

	void GoalCamera(void);
	int GetStage(void) { return m_stage; }
	int GetStageCamera(void) { return m_stageCam; }

	void Reset(void);

private:
	HRESULT ReadData(const char* pFilename);

	static int m_nMapTexIdx[STAGE_MAX][2];		// マップのテクスチャ
	int m_stage;				// 現在のステージ
	int m_stageCam;				// カメラだけで移動するステージ
	int m_nTransCounter;		// 遷移カウンター
	int m_nCounter;				// 汎用カウンター
	bool m_bModel;				// 模型を出しているかどうか
	bool m_bGoalCam;			// ゴールを示したかどうか
};

#endif