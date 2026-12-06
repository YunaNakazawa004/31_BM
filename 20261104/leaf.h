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
// マクロ定義
//************************************************************************
#define MAX_LEAF_TEXTURE		(16)		// 葉の最大テクスチャ
#define NUM_VTX					(3)			// 頂点数

//************************************************************************
// 葉クラス
//************************************************************************
class CLeaf
{
public:
	CLeaf();
	~CLeaf();

	static CLeaf* Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const int nIdxModel);
	HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot);
	void Uninit(void);
	void Update(void);
	void Draw(D3DXMATRIX mtxParent);

	void BindModel(const int nIdxModel) { m_nIdxModel = nIdxModel; }

	void SetMtxWorld(D3DXMATRIX mtxWorld) { m_mtxWorld = mtxWorld; }
	D3DXMATRIX GetMtxWorld(void) { return m_mtxWorld; }
	D3DXMATRIX MatrixCalc(D3DXMATRIX mtxParent);
	void SetPosition(const D3DXVECTOR3 pos);
	D3DXVECTOR3 GetPosition(void) { return m_pos; }
	void SetRotation(const D3DXVECTOR3 rot);
	D3DXVECTOR3 GetRotation(void) { return m_rot; }
	void SetRotColl(const D3DXVECTOR3 rotColl);
	D3DXVECTOR3 GetRotColl(void) { return m_rotColl; }
	void SetScale(const D3DXVECTOR3 scale);
	D3DXVECTOR3 GetScale(void) { return m_scale; }
	void SetColor(const D3DXCOLOR col);
	void SetColor(const int nIdx, const D3DXCOLOR col);
	void SetColorWOAlpha(const D3DXCOLOR col);
	void SetDisp(const bool bDisp) { m_bDisp = bDisp; }
	void SwapDisp(void) { m_bDisp = m_bDisp ? false : true; }

	void HeightCalc(D3DXMATRIX mtxParent);
	void SetVertex(D3DXMATRIX mtxParent, VERTEX_3D* pVtx);
	void SetVertexPos(D3DXMATRIX mtxParent, VERTEX_3D* pVtx);
	void SetVertexCol(VERTEX_3D* pVtx);

	int GetColorOff(void);
	HRESULT GetVtx(void);
	void SetVtxColor(void);

	static HRESULT ReadData(const char* pFilename);

private:
	static std::vector<int> m_vIdxInfo;				// 色情報の頂点番号
	static D3DXCOLOR m_DefColInfo;					// 既定の色情報
	static std::vector<D3DXCOLOR> m_vColInfo;		// 各頂点の色情報
	static const D3DXVECTOR3 m_aDefPos[NUM_VTX];	// 既定の頂点位置
	int m_nIdxModel;					// モデルファイルのインデックス
	int m_aTexture[MAX_LEAF_TEXTURE];	// モデルのテクスチャ
	D3DXMATRIX m_mtxWorld;				// ワールドマトリックス
	D3DXVECTOR3 m_pos;					// 位置
	D3DXVECTOR3 m_rot;					// 向き
	D3DXVECTOR3 m_rotShake;				// 常時揺れの向き
	D3DXVECTOR3 m_rotColl;				// 当たり判定揺れの向き
	D3DXVECTOR3 m_scale;				// スケール
	bool m_bDisp;						// 表示するかどうか
	VERTEX_3D m_aVtx[NUM_VTX];			// 頂点情報
	std::vector<D3DXVECTOR3> m_vVtxPos;	// 頂点座標
	std::vector<D3DXCOLOR> m_vVtxCol;	// 頂点カラー
	int m_nNumVtx;						// 頂点数
	float m_fShake;						// 常時揺れ
};

#endif