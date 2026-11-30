//========================================================================
// 
// 倒木ヘッダー [ fallentree.h ]
// Author : Nakazawa Yuna
// 
//========================================================================
#ifndef _FALLENTREE_H_		// このマクロ定義がされていなかったら
#define _FALLENTREE_H_		// 2重インクルード防止のマクロを定義する

#include "main.h"
#include "object.h"
#include "objectX.h"

#include <vector>

//************************************************************************
// 前方宣言
//************************************************************************
class CShadowSt;

//************************************************************************
// 倒木クラス
//************************************************************************
class CFallenTree : public CObjectX
{
public:
	CFallenTree(const int nPriority = PRIORITY_3);
	~CFallenTree();

	static HRESULT Load(const char* pFilename);
	static void Unload(void);
	static CFallenTree* Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const int nIdxModel);
	HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot);
	void Uninit(void);
	void Update(void);
	void Draw(void);

	void UpdateShadow(void);

private:
	static int m_nIdxModel;		// モデルのインデックス
	std::vector<D3DXVECTOR3> m_vVtxPos;		// 頂点座標
	std::vector<int> m_vnVtx;				// 影に使う頂点
	int m_nNumVtx;				// 影に使う頂点の数
	CShadowSt* m_pShadowSt;		// ステンシルシャドウ
	int m_nCounter;				// 汎用カウンター
};

#endif