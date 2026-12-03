//=============================================================================
// 
// タイム管理ヘッダー [ time_manager.h ]
// Author : Nakazawa Yuna
// 
//=============================================================================
#ifndef _TIME_MANAGER_H_		// このマクロ定義がされていなかったら
#define _TIME_MANAGER_H_		// 2重インクルード防止のマクロを定義する

#include "main.h"

//*****************************************************************************
// タイム管理クラス
//*****************************************************************************
class CTimeManager
{
public:
	// 時間
	enum TIME
	{
		TIME_MORNING = 0,		// 朝
		TIME_NOON,				// 昼
		TIME_AFTERNOON,			// 夕
		TIME_MAX
	};

	CTimeManager();
	~CTimeManager();

	HRESULT Init(void);
	void Uninit(void);
	void Update(void);

	void Reset(void);

private:
	// 時間ごとに設定するもの
	typedef struct
	{
		float fRotV;			// 基準の傾き
		D3DXCOLOR col;			// 光の色
	}Time;

	int m_nTime;				// 現在の時間
	int m_nTimeCount;			// 1フレームに進む時間
	Time m_aTime[TIME_MAX];		// 時間の情報
	int m_CurrentTime;			// 現在の時間
};

#endif