//========================================================================
// 
// 壁 [ wallM.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "wallM.h"

#include "renderer.h"
#include "manager.h"
#include "input.h"
#include "texture.h"
#include "debugproc.h"

#include "line.h"

//************************************************************************
// マクロ定義
//************************************************************************

//************************************************************************
// 静的メンバ変数宣言
//************************************************************************
int CWallM::m_nIdxTexture = {};			// テクスチャのインデックス

//========================================================================
// テクスチャの生成
//========================================================================
HRESULT CWallM::Load(const char* pFilename)
{
	// ローカル変数宣言
	CTexture* pTexture = CManager::GetTexture();			// テクスチャへのポインタ

	// テクスチャの設定
	m_nIdxTexture = pTexture->Register(pFilename);

	if (m_nIdxTexture == -1)
	{// テクスチャが設定できていない
		OutputDebugStringA("! ! ! テクスチャの設定に失敗しました ! ! !\n");

		return E_FAIL;
	}

	return S_OK;
}

//========================================================================
// テクスチャの破棄
//========================================================================
void CWallM::Unload(void)
{
	// テクスチャのインデックスを削除
	memset(&m_nIdxTexture, -1, sizeof m_nIdxTexture);
}

//========================================================================
// 壁クラスの生成処理
//========================================================================
CWallM* CWallM::Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const D3DXVECTOR2 block, const D3DXVECTOR2 size)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return nullptr;
	}
#endif

	CWallM* pWallM = nullptr;

	if (pWallM == nullptr)
	{// NULLチェック
		// 壁の生成
		pWallM = new CWallM;
	}

	if (pWallM != nullptr)
	{// NULLチェック
		// テクスチャを設定
		pWallM->BindTexture(m_nIdxTexture);

		// 初期化処理
		if (FAILED(pWallM->Init(pos, rot, block, size)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! 壁の初期化に失敗しました ! ! !\n");

			return nullptr;
		}

		// 種類を設定
		pWallM->SetType(TYPE_MESHWALL);

		return pWallM;
	}

	OutputDebugStringA("! ! ! 壁の生成に失敗しました ! ! !\n");

	return nullptr;
}

//========================================================================
// 壁クラスのコンストラクタ
//========================================================================
CWallM::CWallM(const int nPriority) : CMeshWall(nPriority)
{
	// 壁クラスの値をクリア
}

//========================================================================
// 壁クラスのデストラクタ
//========================================================================
CWallM::~CWallM()
{
}

//========================================================================
// 壁クラスの初期化処理
//========================================================================
HRESULT CWallM::Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const D3DXVECTOR2 block, const D3DXVECTOR2 size)
{
	// 初期化処理
	CMeshWall::Init(pos, rot, block, size);

	SetColor(COLOR_GRAY);

	return S_OK;
}

//========================================================================
// 壁クラスの終了処理
//========================================================================
void CWallM::Uninit(void)
{
	// 終了処理
	CMeshWall::Uninit();
}

//========================================================================
// 壁クラスの更新処理
//========================================================================
void CWallM::Update(void)
{
}

//========================================================================
// 壁クラスの描画処理
//========================================================================
void CWallM::Draw(void)
{
	CRenderer* pRenderer = CManager::GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ

	// ライティングオフ
	pDevice->SetRenderState(D3DRS_LIGHTING, FALSE);

	// 描画処理
	CMeshWall::Draw();

	// ライティングオン
	pDevice->SetRenderState(D3DRS_LIGHTING, TRUE);
}