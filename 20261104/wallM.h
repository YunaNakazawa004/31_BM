//========================================================================
// 
// 壁ヘッダー [ wallM.h ]
// Author : Nakazawa Yuna
// 
//========================================================================
#ifndef _WALLM_H_		// このマクロ定義がされていなかったら
#define _WALLM_H_		// 2重インクルード防止のマクロを定義する

#include "main.h"
#include "meshwall.h"

//************************************************************************
// マクロ定義
//************************************************************************
#define MAX_BOUND		(3)			// 跳ね返ったときの反応の最大数

//************************************************************************
// 壁クラス
//************************************************************************
class CWallM : public CMeshWall
{
public:
	CWallM(const int nPriority = PRIORITY_3);
	virtual ~CWallM();

	static HRESULT Load(const char* pFilename);
	static void Unload(void);
	static CWallM* Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const D3DXVECTOR2 block, const D3DXVECTOR2 size);
	HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const D3DXVECTOR2 block, const D3DXVECTOR2 size);
	void Uninit(void);
	void Update(void);
	void Draw(void);

private:
	static int m_nIdxTexture;	// テクスチャのインデックス
};

#endif