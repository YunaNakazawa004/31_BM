//========================================================================
// 
// 水面 [ water.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "water.h"

#include "renderer.h"
#include "manager.h"
#include "texture.h"
#include "input.h"
#include "debugproc.h"

//************************************************************************
// マクロ定義
//************************************************************************
#define MOVE_ENABLE			// 水面を動かすか
#undef MOVE_ENABLE

//************************************************************************
// 静的メンバ変数宣言
//************************************************************************
int CWater::m_aIdxTexture[FIELD_TEXTURE_NUM] = {};				// テクスチャのインデックス

//========================================================================
// テクスチャの生成
//========================================================================
HRESULT CWater::Load(void)
{
	// ローカル変数宣言
	CTexture* pTexture = CManager::GetTexture();			// テクスチャへのポインタ

	// テクスチャの設定
	m_aIdxTexture[0] = pTexture->Register("data\\TEXTURE\\sea.jpg");
	m_aIdxTexture[1] = pTexture->Register("data\\TEXTURE\\watersurface.jpg");

	if (m_aIdxTexture[0] == -1 || m_aIdxTexture[1] == -1)
	{// テクスチャが設定できていない
		OutputDebugStringA("! ! ! テクスチャの設定に失敗しました ! ! !\n");

		return E_FAIL;
	}

	return S_OK;
}

//========================================================================
// テクスチャの破棄
//========================================================================
void CWater::Unload(void)
{
	// テクスチャのインデックスを削除
	memset(&m_aIdxTexture[0], -1, sizeof m_aIdxTexture);
}

//========================================================================
// 水面クラスの生成処理
//========================================================================
CWater* CWater::Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const D3DXVECTOR2 block,
	const D3DXVECTOR2 size)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return NULL;
	}
#endif

	CWater* pWater = NULL;

	if (pWater == NULL)
	{// NULLチェック
		// 水面の生成
		pWater = new CWater;
	}

	if (pWater != NULL)
	{// NULLチェック
		// 初期化処理
		if (FAILED(pWater->Init(pos, rot, block, size)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! 水面の初期化に失敗しました ! ! !\n");

			return NULL;
		}

		// 種類を設定
		pWater->SetType(TYPE_MESH);

		// テクスチャを設定
		pWater->BindTexture(&m_aIdxTexture[0]);

		return pWater;
	}

	OutputDebugStringA("! ! ! 水面の生成に失敗しました ! ! !\n");

	return NULL;
}

//========================================================================
// 水面クラスのコンストラクタ
//========================================================================
CWater::CWater(const int nPriority) :CMeshFieldM(nPriority)
{
	// 水面クラスの値をクリア
	m_fWave = 0.0f;
}

//========================================================================
// 水面クラスのデストラクタ
//========================================================================
CWater::~CWater()
{
}

//========================================================================
// 水面クラスの初期化処理(オーバーロード)
//========================================================================
HRESULT CWater::Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot,
	const D3DXVECTOR2 block, const D3DXVECTOR2 size)
{
	// 初期化処理
	CMeshFieldM::Init(pos, rot, block, size);

	// 色設定
	SetColor(D3DXCOLOR(0.8f, 0.7f, 0.4f, 0.8f));

	return S_OK;
}

//========================================================================
// 水面クラスの終了処理
//========================================================================
void CWater::Uninit(void)
{
	// 終了処理
	CMeshFieldM::Uninit();
}

//========================================================================
// 水面クラスの更新処理
//========================================================================
void CWater::Update(void)
{
#ifdef MOVE_ENABLE
	m_fWave += 0.01f;

	for (int nCnt = 0; nCnt < GetNumVtx(); nCnt++)
	{
		D3DXVECTOR3 pos = GetPosVtx(nCnt);
		D3DXVECTOR3 posDest = DEFAULT_VECTOR3;
		D3DXVECTOR3 dist = -pos;
		float fDist = D3DXVec3Length(&dist);

		// 波の動き
		posDest.y = cosf(fDist + m_fWave) * 0.1f;

		// 頂点座標設定
		SetPosVtx(nCnt, pos + posDest);

		// テクスチャ移動
		SetTexScroll(nCnt, 0.0000f, 0.001f);
		SetTexMScroll(nCnt, 0.0000f, 0.0005f);
	}
#endif
}

//========================================================================
// 水面クラスの描画処理
//========================================================================
void CWater::Draw(void)
{
	// ローカル変数宣言
	CRenderer* pRenderer = CManager::GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ

	// テクスチャステージステート0の設定
	pDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
	pDevice->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	pDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_CURRENT);

	// テクスチャステージステート1の設定
	pDevice->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
	pDevice->SetTextureStageState(1, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	pDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_ADD);

	// 描画処理
	CMeshFieldM::Draw();

	// テクスチャステージステートの設定			
	pDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
}