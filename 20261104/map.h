//========================================================================
// 
// マップヘッダー [ map.h ]
// Author : Nakazawa Yuna
// 
//========================================================================
#ifndef _MAP_H_		// このマクロ定義がされていなかったら
#define _MAP_H_		// 2重インクルード防止のマクロを定義する

#include "main.h"
#include "meshfieldM.h"

//************************************************************************
// マクロ定義
//************************************************************************

//************************************************************************
// マップクラス
//************************************************************************
class CMap : public CMeshFieldM
{
public:
	// テクスチャの種類
	enum TYPE
	{
		TYPE_SAND = 0,			// 砂
		TYPE_OTHER,				// 砂
		TYPE_MAX
	};

	CMap(const int nPriority = PRIORITY_3);
	virtual ~CMap();

	static HRESULT Load(const char* pFilename1, const char* pFilename2);
	static void Unload(void);
	static CMap* Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const D3DXVECTOR2 block, const D3DXVECTOR2 size);
	HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const D3DXVECTOR2 block, const D3DXVECTOR2 size);
	void Uninit(void);
	void Update(void);
	void Draw(void);

private:
	static int m_aIdxTexture[TYPE_MAX];	// テクスチャのインデックス
};

#endif