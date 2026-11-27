//========================================================================
// 
// 葉ヘッダー [ leaf.h ]
// Author : Nakazawa Yuna
// 
//========================================================================
#ifndef _LEAF_H_		// このマクロ定義がされていなかったら
#define _LEAF_H_		// 2重インクルード防止のマクロを定義する

#include "main.h"

#include <vector>

//************************************************************************
// 葉クラス
//************************************************************************
class CLeaf
{
public:
	CLeaf();
	virtual ~CLeaf();

	static HRESULT Load(const char* pFilename);
	static void Unload(void);
	static void SetModelFile(const char* pFilename) { m_Filename = pFilename; }
	static CLeaf* Create(const int nMax);
	HRESULT Init(const int nMax);
	void Uninit(void);
	void Update(void);
	void Draw(void);

	void Set(const D3DXVECTOR3 pos);

	void Random(const int nValue);
	bool CollisionAll(const D3DXVECTOR3 pos, const float fRadius, const bool bMe);
	void Collision(const D3DXVECTOR3 pos, const int nIdx);

	void SetStartFlow(const D3DXVECTOR3 start, const D3DXVECTOR3 rot);
	void Flow(void);

	void Reset(void);

private:
	static const char* m_Filename;			// ファイル名
	static int m_nIdxTexture;				// テクスチャのインデックス
	LPDIRECT3DVERTEXBUFFER9 m_pVtxBuff;		// 頂点バッファへのポインタ
	LPDIRECT3DINDEXBUFFER9 m_pIdxBuff;		// インデックスバッファへのポインタ
	int m_nMax;								// 最大数
	int m_nNumUse;							// 使用数
	std::vector<D3DXMATRIX> m_vMtxWorld;	// ワールドマトリックス
	std::vector<D3DXVECTOR3> m_vPos;		// 位置
	std::vector<D3DXVECTOR3> m_vRot;		// 向き
	std::vector<D3DXVECTOR3> m_vRotShake;	// 揺れる向き
	std::vector<D3DXVECTOR3> m_vRotOff;		// 向きのオフセット
	std::vector<D3DXVECTOR3> m_vRotOffW;	// 風による向きのオフセット
	std::vector<D3DXCOLOR> m_vCol;			// 色
	std::vector<float> m_vfRadius;			// 半径
	std::vector<float> m_vfShake;			// 揺れ
	std::vector<bool> m_vbUpdate;			// 更新するかどうか

	std::vector<D3DXVECTOR2> m_vStart;		// 波紋の開始位置
	std::vector<D3DXVECTOR2> m_vNor;		// 波紋の指向性
	std::vector<float> m_vfFlow;			// 波紋の値
	std::vector<bool> m_vbFinish;			// 波紋が終わったかどうか
	int m_nNumFlow;							// 波紋の数
};

#endif