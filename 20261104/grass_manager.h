//========================================================================
// 
// 草マネージャーヘッダー [ grass_manager.h ]
// Author : Nakazawa Yuna
// 
//========================================================================
#ifndef _GRASS_MANAGER_H_		// このマクロ定義がされていなかったら
#define _GRASS_MANAGER_H_		// 2重インクルード防止のマクロを定義する

#include "main.h"
#include "object.h"

#include <vector>

//************************************************************************
// 前方宣言
//************************************************************************
class CGrass;

//************************************************************************
// 草マネージャークラス
//************************************************************************
class CGrassManager : public CObject
{
public:
	CGrassManager(const int nPriority = PRIORITY_3);
	~CGrassManager();

	static CGrassManager* Create(const int nValue);
	HRESULT Init(void) { return S_OK; }
	HRESULT Init(const int nValue);
	void Uninit(void);
	void Update(void);
	void Draw(void);

	D3DXVECTOR3 GetPosition(void) { return DEFAULT_VECTOR3; }
	D3DXVECTOR3 GetRotation(void) { return DEFAULT_VECTOR3; }
	D3DXMATRIX GetMatrix(void);

	void SetVertexAll(void);
	bool CollisionAll(const D3DXVECTOR3 pos, const float fRadius);
	void HeightCalcAll(void);

	void Random(const int nValue);

private:
	LPDIRECT3DVERTEXBUFFER9 m_pVtxBuff;		// 頂点バッファへのポインタ
	std::vector<CGrass*> m_vpGrass;			// 草
	int m_nNumGrass;						// 草の数
};

#endif