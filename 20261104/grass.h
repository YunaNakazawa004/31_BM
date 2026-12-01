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
// 草クラス
//************************************************************************
class CGrass : public CObject
{
public:
	CGrass(const int nPriority = PRIORITY_3);
	~CGrass();

	static HRESULT Load(void);
	static void Unload(void);
	static CGrass* Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot);
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot);
	void Uninit(void);
	void Update(void);
	void Draw(void);

	D3DXVECTOR3 GetPosition(void) { return m_pos; }
	D3DXVECTOR3 GetRotation(void) { return m_rot; }
	D3DXMATRIX GetMatrix(void) { return m_mtxWorld; }
	float GetRadius(void) { return m_fRadius; }

	void SetColor(D3DXCOLOR col);
	void SetColorWOAlpha(D3DXCOLOR col);
	void SetColorGrass(const int nIdxGrass, D3DXCOLOR col);
	void SetColorVtx(const int nIdxVtx, D3DXCOLOR col);

	void SetUpdate(const bool bUpdate);

private:
	HRESULT SetData(const char* pFilename);

	// 草一本
	typedef struct
	{
		CObjectX* pGrass;		// 草オブジェクト
		std::vector<D3DXVECTOR3> vVtxPos;	// 頂点座標
		std::vector<D3DXCOLOR> vVtxCol;		// 頂点カラー
		int nNumVtx;						// 頂点数
		float fShake;						// 常時揺れ
		D3DXVECTOR3 rotShake;				// 常時揺れの向き
	}Grass;

	static int m_aIdxModel[NUM_GRASS];	// 草モデルのインデックス
	D3DXVECTOR3 m_pos;			// 基準の位置
	D3DXVECTOR3 m_rot;			// 向き
	D3DXMATRIX m_mtxWorld;		// ワールドマトリックス
	float m_fRadius;			// 半径
	std::vector<Grass*> m_vpGrass;		// 草一本
	int m_nNumGrass;			// 草の数
};

#endif