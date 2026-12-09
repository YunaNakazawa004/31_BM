//========================================================================
// 
// フォグヘッダー [ fog.h ]
// Author : Nakazawa Yuna
// 
//========================================================================
#ifndef _FOG_H_		// このマクロ定義がされていなかったら
#define _FOG_H_		// 2重インクルード防止のマクロを定義する

#include "main.h"

//************************************************************************
// マクロ定義
//************************************************************************

//************************************************************************
// フォグクラス
//************************************************************************
class CFog
{
public:
	CFog();
	~CFog();

	HRESULT Init(const D3DXCOLOR col, const float fStart, const float fEnd);
	void Uninit(void);
	void Update(void);
	void Draw(void);

	void SetColor(const D3DXCOLOR col);
	D3DXCOLOR GetColor(void) { return m_col; }
	void SetRadius(const float fStart, const float fEnd);
	void SetRadiusDest(const float fStart, const float fEnd);
	float GetStart(void) { return m_fStart; }
	float GetEnd(void) { return m_fEnd; }
	void Set(void);

	void Swap(void);
	void SetEnable(const bool bFog) { m_bFog = bFog; }
	bool GetEnable(void) { return m_bFog; }

private:
	D3DXCOLOR m_col;		// 色
	float m_fStart;			// 開始位置
	float m_fStartDest;		// 目的の開始位置
	float m_fEnd;			// 終了位置
	float m_fEndDest;		// 目的の終了位置
	bool m_bFog;			// フォグをかけるかどうか
};

#endif