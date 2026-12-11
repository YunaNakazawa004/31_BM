//========================================================================
// 
// ステージ模型ヘッダー [ stagemodel.h ]
// Author : Nakazawa Yuna
// 
//========================================================================
#ifndef _STAGEMODEL_H_		// このマクロ定義がされていなかったら
#define _STAGEMODEL_H_		// 2重インクルード防止のマクロを定義する

#include "main.h"
#include "objectX.h"

//************************************************************************
// 前方宣言
//************************************************************************

//************************************************************************
// マクロ定義
//************************************************************************

//************************************************************************
// ステージ模型クラス
//************************************************************************
class CStageModel : public CObjectX
{
public:
	CStageModel(const int nPriority = PRIORITY_3);
	~CStageModel();

	static HRESULT Load(const char* pFilename);
	static void Unload(void);
	static CStageModel* Create(const D3DXVECTOR3 pos);
	HRESULT Init(const D3DXVECTOR3 pos);
	void Uninit(void);
	void Update(void);
	void Draw(void);

private:
	static int m_nIdxModel;		// モデルのインデックス
};

#endif