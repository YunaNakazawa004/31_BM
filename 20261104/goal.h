//========================================================================
// 
// ゴールヘッダー [	goal.h ]
// Author : Nakazawa Yuna
// 
//========================================================================
#ifndef _GOAL_H_		// このマクロ定義がされていなかったら
#define _GOAL_H_		// 2重インクルード防止のマクロを定義する

#include "main.h"
#include "object.h"
#include "objectX.h"

//************************************************************************
// 前方宣言
//************************************************************************

//************************************************************************
// マクロ定義
//************************************************************************

//************************************************************************
// ゴールクラス
//************************************************************************
class CGoal : public CObjectX
{
public:
	CGoal(const int nPriority = PRIORITY_3);
	~CGoal();

	static HRESULT Load(const char* pFilename);
	static void Unload(void);
	static CGoal* Create(const D3DXVECTOR3 pos);
	HRESULT Init(const D3DXVECTOR3 pos);
	void Uninit(void);
	void Update(void);
	void Draw(void);

	float GetRadius(void) { return m_fRadius; }
	bool Collision(const D3DXVECTOR3 pos, const float fRadius);
	void SetGoal(void);

	void SetNutrition(const float fWater, const float fEnergy);

private:
	static int m_nIdxModel;		// モデルのインデックス
	float m_fRadius;			// 半径
	int m_nCounter;				// 汎用カウンター
	int m_nNearVtx;				// マップ上の頂点
	CObjectX* m_pLeaf;			// 葉部分
	D3DXCOLOR m_firstCol;		// 最初の色
	bool m_bGoal;				// ゴール
	bool m_bGoalAnim;			// ゴールのアニメーションを始めた
	int m_nGrow;				// 成長度
	float m_fNutrition;			// 栄養分
	float m_fWater;				// 水分
	float m_fEnergy;			// 養分
};

#endif