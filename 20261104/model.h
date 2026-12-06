//========================================================================
// 
// モデルヘッダー [ model.h ]
// Author : Nakazawa Yuna
// 
//========================================================================
#ifndef _MODEL_H_		// このマクロ定義がされていなかったら
#define _MODEL_H_		// 2重インクルード防止のマクロを定義する

#include "main.h"
#include "part.h"

//************************************************************************
// マクロ定義
//************************************************************************
#define MAX_MODEL_TEXTURE		(16)		// モデルの最大テクスチャ

//************************************************************************
// モデルクラス
//************************************************************************
class CModel : public CPart
{
public:
	CModel();
	~CModel();

	static CModel* Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const int nIdxModel);
	HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot);
	void Uninit(void);
	void Update(void);
	void Draw(void);

	void SetParent(CModel* pModel) { m_pParent = pModel; }

	void BindModel(const int nIdxModel) { m_nIdxModel = nIdxModel; }

	D3DXVECTOR3 GetVtxMax(void) { return m_VtxMax; }
	D3DXVECTOR3 GetVtxMin(void) { return m_VtxMin; }
	void SetColor(const D3DXCOLOR col);
	D3DXCOLOR GetColor(void) { return m_col; }
	void SetDisp(const bool bDisp) { m_bDisp = bDisp; }
	void SwapDisp(void) { m_bDisp = m_bDisp ? false : true; }

	bool Collision(const D3DXVECTOR3 posMe, const D3DXVECTOR3 rotMe, const D3DXVECTOR3 scaleMe, D3DXVECTOR3* pPos, D3DXVECTOR3* pPosOld, D3DXVECTOR3* pMove,
		const float fRadius, const float fHeight);

private:
	int m_nIdxModel;						// モデルファイルのインデックス
	int m_aTexture[MAX_MODEL_TEXTURE];		// モデルのテクスチャ
	D3DXVECTOR3 m_VtxMax;		// モデルの最大値
	D3DXVECTOR3 m_VtxMin;		// モデルの最小値
	D3DXCOLOR m_col;			// 色
	bool m_bDisp;				// 表示するかどうか
	CModel* m_pParent;			// 親モデルへのポインタ
};

#endif