//========================================================================
// 
// 草ヘッダー [ grass.h ]
// Author : Nakazawa Yuna
// 
//========================================================================
#ifndef _GRASS_H_		// このマクロ定義がされていなかったら
#define _GRASS_H_		// 2重インクルード防止のマクロを定義する

#include "main.h"
#include "meshfield.h"

//************************************************************************
// マクロ定義
//************************************************************************
#define MAX_BOUND		(3)			// 跳ね返ったときの反応の最大数

//************************************************************************
// 草クラス
//************************************************************************
class CGrass : public CMeshField
{
public:
	CGrass(const int nPriority = PRIORITY_3);
	~CGrass();

	static HRESULT Load(void);
	static void Unload(void);
	static CGrass* Create(const D3DXVECTOR3 pos, const D3DXVECTOR2 block, const D3DXVECTOR2 size);
	HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR2 block, const D3DXVECTOR2 size);
	void Uninit(void);
	void Update(void);
	void Draw(void);

	void SetStartFlow(const D3DXVECTOR2 start, const D3DXVECTOR2 nor);
	static void CollisionAll(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot);
	void Flow(void);
	void Reset(void);

private:
	static int m_nIdxTexture;			// テクスチャインデックス
	D3DXVECTOR2 m_start[MAX_BOUND];		// 波紋の原点
	float m_fFlowSpeed;					// 波紋の速さ
	float m_fFlowDepth;					// 波紋の幅
	float m_fFlowRadius;				// 波紋の半径
	float m_fFlow[MAX_BOUND];			// 波紋の値
	D3DXVECTOR2 m_nor[MAX_BOUND];		// 波紋の指向性
};

#endif