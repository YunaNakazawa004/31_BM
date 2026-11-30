//========================================================================
// 
// 穴 [ sandhole.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "sandhole.h"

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
int CSandHole::m_nIdxModel = {};			// モデルのインデックス

//========================================================================
// モデルのロード処理
//========================================================================
HRESULT CSandHole::Load(const char* pFilename)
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
void CSandHole::Unload(void)
{
	// モデルのインデックスを削除
	memset(&m_nIdxModel, -1, sizeof m_nIdxModel);
}

//========================================================================
// 穴クラスの生成処理
//========================================================================
CSandHole* CSandHole::Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot, const int nIdxModel)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return nullptr;
	}
#endif

	CSandHole* pSandHole = nullptr;

	if (pSandHole == nullptr)
	{// NULLチェック
		// 穴の生成
		pSandHole = new CSandHole;
	}

	if (pSandHole != nullptr)
	{// NULLチェック
		// モデルファイル設定
		m_nIdxModel = nIdxModel;
		pSandHole->BindModel(m_nIdxModel);

		// 初期化処理
		if (FAILED(pSandHole->Init(pos, rot)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! 穴の初期化に失敗しました ! ! !\n");

			return nullptr;
		}

		// 種類を設定
		pSandHole->SetType(TYPE_MAPOBJECT);

		return pSandHole;
	}

	OutputDebugStringA("! ! ! 穴の生成に失敗しました ! ! !\n");

	return nullptr;
}

//========================================================================
// 穴クラスのコンストラクタ
//========================================================================
CSandHole::CSandHole(const int nPriority) :CObjectX(nPriority)
{
	// 穴クラスの値をクリア
	m_pShadowSt = nullptr;
	m_nCounter = 0;
}

//========================================================================
// 穴クラスのデストラクタ
//========================================================================
CSandHole::~CSandHole()
{
}

//========================================================================
// 穴クラスの初期化処理
//========================================================================
HRESULT CSandHole::Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot)
{
	// 初期化処理
	CObjectX::Init(pos, rot);

	// 穴の初期化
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
// 穴クラスの終了処理
//========================================================================
void CSandHole::Uninit(void)
{
	// 終了処理
	CObjectX::Uninit();
}

//========================================================================
// 穴クラスの更新処理
//========================================================================
void CSandHole::Update(void)
{
}

//========================================================================
// 穴クラスの描画処理
//========================================================================
void CSandHole::Draw(void)
{
	// 描画処理
	CObjectX::Draw();
}