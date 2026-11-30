//========================================================================
// 
// 岩 [	rock.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "rock.h"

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
#define DEFAULT_SIZE		(10.0f)			// 規定のサイズ

//************************************************************************
// 静的メンバ変数宣言
//************************************************************************
int CRock::m_nIdxModel = {};			// モデルのインデックス

//========================================================================
// モデルのロード処理
//========================================================================
HRESULT CRock::Load(const char* pFilename)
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
void CRock::Unload(void)
{
	// モデルのインデックスを削除
	memset(&m_nIdxModel, -1, sizeof m_nIdxModel);
}

//========================================================================
// 岩クラスの生成処理
//========================================================================
CRock* CRock::Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const int nIdxModel)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return nullptr;
	}
#endif

	CRock* pRock = nullptr;

	if (pRock == nullptr)
	{// NULLチェック
		// 岩の生成
		pRock = new CRock;
	}

	if (pRock != nullptr)
	{// NULLチェック
		// モデルファイル設定
		m_nIdxModel = nIdxModel;
		pRock->BindModel(m_nIdxModel);

		// 初期化処理
		if (FAILED(pRock->Init(pos, rot)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! 岩の初期化に失敗しました ! ! !\n");

			return nullptr;
		}

		// 種類を設定
		pRock->SetType(TYPE_MAPOBJECT);

		return pRock;
	}

	OutputDebugStringA("! ! ! 岩の生成に失敗しました ! ! !\n");

	return nullptr;
}

//========================================================================
// 岩クラスのコンストラクタ
//========================================================================
CRock::CRock(const int nPriority) :CObjectX(nPriority)
{
	// 岩クラスの値をクリア
	m_pShadowSt = nullptr;
	m_nCounter = 0;
}

//========================================================================
// 岩クラスのデストラクタ
//========================================================================
CRock::~CRock()
{
}

//========================================================================
// 岩クラスの初期化処理
//========================================================================
HRESULT CRock::Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot)
{
	// 初期化処理
	CObjectX::Init(pos, rot);

	// 岩の初期化
	m_nCounter = 0;

	// ステンシルシャドウを生成
	if (m_pShadowSt == nullptr)
	{// NULLチェック
		m_pShadowSt = CShadowSt::Create(pos);

		if (m_pShadowSt != nullptr)
		{// NULLチェック
			m_pShadowSt->Load("data\\MODEL\\shadowSt.x");
			m_pShadowSt->SetScale(D3DXVECTOR3(GetRadius() / DEFAULT_SIZE, GetRadius() / DEFAULT_SIZE, GetRadius() / DEFAULT_SIZE));
		}
	}

	return S_OK;
}

//========================================================================
// 岩クラスの終了処理
//========================================================================
void CRock::Uninit(void)
{
	// 終了処理
	CObjectX::Uninit();
}

//========================================================================
// 岩クラスの更新処理
//========================================================================
void CRock::Update(void)
{
}

//========================================================================
// 岩クラスの描画処理
//========================================================================
void CRock::Draw(void)
{
	// 描画処理
	CObjectX::Draw();
}