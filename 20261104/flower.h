//========================================================================
// 
// 花ヘッダー [ flower.h ]
// Author : Nakazawa Yuna
// 
//========================================================================
#ifndef _FLOWER_H_		// このマクロ定義がされていなかったら
#define _FLOWER_H_		// 2重インクルード防止のマクロを定義する

#include "main.h"
#include "objectX.h"

//************************************************************************
// 前方宣言
//************************************************************************
class CShadowSt;

//************************************************************************
// 花クラス
//************************************************************************
class CFlower : public CObjectX
{
public:
	// 種類
	enum TYPE
	{
		TYPE_CLOSE = 0,		// つぼみ
		TYPE_OPEN,			// 開花
		TYPE_MAX
	};

	CFlower(const int nPriority = PRIORITY_3);
	~CFlower();

	static HRESULT Load(void);
	static void Unload(void);
	static CFlower* Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot);
	HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot);
	void Uninit(void);
	void Update(void);
	void Draw(void);
	
	int GetType(void) { return m_type; }

	static CFlower* Collision(const D3DXVECTOR3 pos, const float fRadius);

private:
	static int m_aIdxModel[TYPE_MAX];		// モデルのインデックス
	static int m_nNumClose;		// つぼみ状態の花の数
	CShadowSt* m_pShadowSt;		// ステンシルシャドウ
	float m_fRadius;			// 半径
	int m_type;					// 現在の種類
	int m_nCounter;				// 汎用カウンター
};

#endif