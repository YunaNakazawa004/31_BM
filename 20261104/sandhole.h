//========================================================================
// 
// 穴ヘッダー [ sandhole.h ]
// Author : Nakazawa Yuna
// 
//========================================================================
#ifndef _SANDHOLE_H_		// このマクロ定義がされていなかったら
#define _SANDHOLE_H_		// 2重インクルード防止のマクロを定義する

#include "main.h"
#include "object.h"
#include "objectX.h"

//************************************************************************
// 前方宣言
//************************************************************************
class CShadowSt;

//************************************************************************
// 穴クラス
//************************************************************************
class CSandHole : public CObjectX
{
public:
	CSandHole(const int nPriority = PRIORITY_3);
	~CSandHole();

	static HRESULT Load(const char* pFilename);
	static void Unload(void);
	static CSandHole* Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const int nIdxModel);
	HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot);
	void Uninit(void);
	void Update(void);
	void Draw(void);

private:
	static int m_nIdxModel;		// モデルのインデックス
	CShadowSt* m_pShadowSt;		// ステンシルシャドウ
	int m_nCounter;				// 汎用カウンター
};

#endif