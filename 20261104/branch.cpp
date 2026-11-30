//========================================================================
// 
// 枝 [ branch.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "branch.h"

#include "renderer.h"
#include "MTrenderer.h"
#include "manager.h"
#include "input.h"
#include "sound.h"
#include "texture.h"
#include "XModel.h"
#include "debugproc.h"

#include "shadowSt.h"
#include "map_object.h"

//************************************************************************
// マクロ定義
//************************************************************************

//************************************************************************
// 静的メンバ変数宣言
//************************************************************************
int CBranch::m_nIdxModel = {};			// モデルのインデックス

//========================================================================
// モデルのロード処理
//========================================================================
HRESULT CBranch::Load(const char* pFilename)
{
	// ローカル変数宣言
	CXModel* pXModel = CManager::GetXModel();			// モデル管理へのポインタ

	// テクスチャの設定
	m_nIdxModel = pXModel->Register(pFilename);

	if (m_nIdxModel == -1)
	{// モデルが設定できていない
		OutputDebugStringA("! ! ! モデルの設定に失敗しました ! ! !\n");

		return E_FAIL;
	}

	return S_OK;
}

//========================================================================
// モデルのアンロード処理
//========================================================================
void CBranch::Unload(void)
{
	// モデルのインデックスを削除
	memset(&m_nIdxModel, -1, sizeof m_nIdxModel);
}

//========================================================================
// 枝クラスの生成処理
//========================================================================
CBranch* CBranch::Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const int nIdxModel)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return nullptr;
	}
#endif

	CBranch* pBranch = nullptr;

	if (pBranch == nullptr)
	{// NULLチェック
		// 枝の生成
		pBranch = new CBranch;
	}

	if (pBranch != nullptr)
	{// NULLチェック
		// モデルファイル設定
		m_nIdxModel = nIdxModel;
		pBranch->BindModel(m_nIdxModel);

		// 初期化処理
		if (FAILED(pBranch->Init(pos, rot)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! 枝の初期化に失敗しました ! ! !\n");

			return nullptr;
		}

		// 種類を設定
		pBranch->SetType(TYPE_MAPOBJECT);

		return pBranch;
	}

	OutputDebugStringA("! ! ! 枝の生成に失敗しました ! ! !\n");

	return nullptr;
}

//========================================================================
// 枝クラスのコンストラクタ
//========================================================================
CBranch::CBranch(const int nPriority) :CObjectX(nPriority)
{
	// 枝クラスの値をクリア
	m_pShadowSt = nullptr;
	m_nCounter = 0;
}

//========================================================================
// 枝クラスのデストラクタ
//========================================================================
CBranch::~CBranch()
{
}

//========================================================================
// 枝クラスの初期化処理
//========================================================================
HRESULT CBranch::Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot)
{
	// 初期化処理
	CObjectX::Init(pos, rot);

	// 枝の初期化
	m_nCounter = 0;

	// ステンシルシャドウを生成
	if (m_pShadowSt == nullptr)
	{// NULLチェック
		m_pShadowSt = CShadowSt::Create(pos);

		if (m_pShadowSt != nullptr)
		{// NULLチェック
			m_pShadowSt->Load("data\\MODEL\\shadowSt.x");
		}
	}

	return S_OK;
}

//========================================================================
// 枝クラスの終了処理
//========================================================================
void CBranch::Uninit(void)
{
	// 終了処理
	CObjectX::Uninit();
}

//========================================================================
// 枝クラスの更新処理
//========================================================================
void CBranch::Update(void)
{
}

//========================================================================
// 枝クラスの描画処理
//========================================================================
void CBranch::Draw(void)
{
	// 描画処理
	CObjectX::Draw();
}