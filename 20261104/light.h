//=============================================================================
// 
// ライトヘッダー [ light.h ]
// Author : Nakazawa Yuna
// 
//=============================================================================
#ifndef _LIGHT_H_		// このマクロ定義がされていなかったら
#define _LIGHT_H_		// 2重インクルード防止のマクロを定義する

#include "main.h"

//*****************************************************************************
// マクロ定義
//*****************************************************************************
#define NUM_LIGHT		(3)			// ライトの数

//*****************************************************************************
// ライトクラス
//*****************************************************************************
class CLight
{
public:
	CLight();
	~CLight();

	HRESULT Init(void);
	void Uninit(void);
	void Update(void);

	void SetColor(D3DXCOLOR col);
	void SetColor(int nIdx, D3DXCOLOR col);
	D3DXCOLOR GetColor(void);

	void SetRotH(const float fRotH);
	void SetRotV(const float fRotV);
	float GetRotH(void) { return m_fRotH; }
	float GetRotV(void) { return m_fRotV; }

private:
	D3DLIGHT9 m_aLight[NUM_LIGHT];			// ライト情報
	float m_fRotH;		// 水平角度
	float m_fRotV;		// 垂直角度
};

#endif