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

#include <vector>

//************************************************************************
// マクロ定義
//************************************************************************

//************************************************************************
// マップクラス
//************************************************************************
class CMap : public CMeshFieldM
{
public:
	// 描画の種類
	enum TYPE
	{
		TYPE_NORMAL = 0,		// 通常
		TYPE_ALPHA,				// 透明度基準
		TYPE_ADD,				// 加算合成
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

	void SetType(const int type) { m_type = type; }

private:
	static int m_aIdxTexture[2];	// テクスチャのインデックス
	int m_type;		// 描画方法
};

#endif