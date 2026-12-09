//========================================================================
// 
// 草ヘッダー [ grass.h ]
// Author : Nakazawa Yuna
// 
//========================================================================
#ifndef _GRASS_H_		// このマクロ定義がされていなかったら
#define _GRASS_H_		// 2重インクルード防止のマクロを定義する

#include "main.h"
#include "object.h"
#include "objectX.h"

#include <vector>

//************************************************************************
// マクロ定義
//************************************************************************
#define NUM_GRASS		(3)													// 草モデルの種類
#define DEFAULT_COLOR	(D3DXCOLOR(0.8958f, 0.8679f, 0.641f, 1.0f))			// 既定の色
#define GRASS_COLOR		(D3DXCOLOR(0.606f, 0.8124f, 0.2492f, 1.0f))			// 緑地の色

//************************************************************************
// 前方宣言
//************************************************************************
class CLeaf;

//************************************************************************
// 草クラス
//************************************************************************
class CGrass
{
public:
	CGrass();
	~CGrass();

	static HRESULT Load(void);
	static void Unload(void);
	static CGrass* Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, VERTEX_3D* pVtx);
	HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, VERTEX_3D* pVtx);
	void Uninit(void);
	void Update(void);
	void Draw(void);

	D3DXVECTOR3 GetPosition(void) { return m_pos; }
	D3DXVECTOR3 GetRotation(void) { return m_rot; }
	D3DXMATRIX GetMatrix(void) { return m_mtxWorld; }
	float GetRadius(void) { return m_fRadius; }
	static int GetNum(void) { return m_nNumGrass; }

	void SetColor(D3DXCOLOR col);
	void SetColorWOAlpha(D3DXCOLOR col);
	D3DXCOLOR GetColor(void) { return m_col; }

	void SetVertex(VERTEX_3D* pVtx, const bool bAll);
	void HeightCalc(void);

	bool GetUpdate(void) { return m_bUpdate; }

	void Collision(const D3DXVECTOR3 pos, const float fRadius);

	static HRESULT ReadData(const char* pFilename);

private:

	static int m_aIdxModel[NUM_GRASS];				// 草モデルのインデックス
	static std::vector<int> m_vModelInfo;			// 草のモデル情報
	static std::vector<D3DXVECTOR3> m_vPosInfo;		// 草の位置情報
	static std::vector<D3DXVECTOR3> m_vRotInfo;		// 草の向き情報
	static int m_nNumGrass;							// 一個あたりの草の数
	D3DXVECTOR3 m_pos;					// 基準の位置
	D3DXVECTOR3 m_rot;					// 向き
	D3DXMATRIX m_mtxWorld;				// ワールドマトリックス
	D3DXCOLOR m_col;					// 草の色
	D3DXCOLOR m_colOld;					// 前回の草の色
	float m_fRadius;					// 半径
	bool m_bUpdate;						// 更新の可否
	bool m_bMove;						// 動いているかどうか
	std::vector<CLeaf*> m_vpGrass;		// 草一本
};

#endif