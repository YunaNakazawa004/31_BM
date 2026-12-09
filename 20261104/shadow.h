//========================================================================
// 
// 影ヘッダー [ shadow.h ]
// Author : Nakazawa Yuna
// 
//========================================================================
#ifndef _SHADOW_H_		// このマクロ定義がされていなかったら
#define _SHADOW_H_		// 2重インクルード防止のマクロを定義する

#include "main.h"
#include "object3D.h"

//************************************************************************
// マクロ定義
//************************************************************************

//************************************************************************
// 影クラス
//************************************************************************
class CShadow : public CObject3D
{
public:
	// 状態
	enum STATE
	{
		FADE_NONE = 0,		// なし
		FADE_IN,			// フェードイン
		FADE_OUT,			// フェードアウト
		FADE_MAX
	};

	CShadow(const int nPriority = PRIORITY_4);
	~CShadow();

	static HRESULT Load(void);
	static void Unload(void);
	static CShadow* Create(const D3DXVECTOR3 pos, const float fRadius, const float fWater);

	HRESULT Init(const D3DXVECTOR3 pos, const float fRadius, const float fWater);
	void Uninit(void);
	void Update(void);
	void Draw(void);

private:
	static int m_nIdxTexture;	// テクスチャのインデックス
	float m_fRadius;			// 半径
	float m_fWater;				// 水分
	int m_state;				// 状態
	int m_nCounterState;		// 状態カウンター
};

#endif