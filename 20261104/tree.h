//========================================================================
// 
// 木ヘッダー [	tree.h ]
// Author : Nakazawa Yuna
// 
//========================================================================
#ifndef _TREE_H_		// このマクロ定義がされていなかったら
#define _TREE_H_		// 2重インクルード防止のマクロを定義する

#include "main.h"
#include "object.h"
#include "objectX.h"

//************************************************************************
// 前方宣言
//************************************************************************
class CShadowSt;

//************************************************************************
// 木クラス
//************************************************************************
class CTree : public CObjectX
{
public:
	CTree(const int nPriority = PRIORITY_3);
	~CTree();

	static HRESULT Load(const char* pFilename);
	static void Unload(void);
	static CTree* Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const int nIdxModel);
	HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot);
	void Uninit(void);
	void Update(void);
	void Draw(void);

private:
	static int m_nIdxModel;		// モデルのインデックス
	CShadowSt* m_pSSBase;		// 幹のステンシルシャドウ
	CShadowSt* m_pSSLeaf1;		// 葉１のステンシルシャドウ
	CShadowSt* m_pSSLeaf2;		// 葉１のステンシルシャドウ
	int m_nCounter;				// 汎用カウンター
};

#endif