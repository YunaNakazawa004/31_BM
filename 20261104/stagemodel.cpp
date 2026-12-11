//========================================================================
// 
// ステージ模型 [ stagemodel.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "stagemodel.h"

#include "renderer.h"
#include "MTrenderer.h"
#include "manager.h"
#include "input.h"
#include "sound.h"
#include "texture.h"
#include "XModel.h"
#include "debugproc.h"

#include "camera.h"
#include "map.h"
#include "fog.h"
#include "stage_manager.h"

//************************************************************************
// マクロ定義
//************************************************************************

//************************************************************************
// 静的メンバ変数宣言
//************************************************************************
int CStageModel::m_nIdxModel = {};			// モデルのインデックス

//========================================================================
// モデルのロード処理
//========================================================================
HRESULT CStageModel::Load(const char* pFilename)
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
void CStageModel::Unload(void)
{
	// モデルのインデックスを削除
	memset(&m_nIdxModel, -1, sizeof m_nIdxModel);
}

//========================================================================
// ステージ模型クラスの生成処理
//========================================================================
CStageModel* CStageModel::Create(const D3DXVECTOR3 pos)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return nullptr;
	}
#endif

	CStageModel* pStageModel = nullptr;

	if (pStageModel == nullptr)
	{// NULLチェック
		// ステージ模型の生成
		pStageModel = new CStageModel;
	}

	if (pStageModel != nullptr)
	{// NULLチェック
		// モデルファイル設定
		pStageModel->BindModel(m_nIdxModel);

		// 初期化処理
		if (FAILED(pStageModel->Init(pos)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! ステージ模型の初期化に失敗しました ! ! !\n");

			return nullptr;
		}

		// 種類を設定
		pStageModel->SetType(TYPE_GOAL);

		return pStageModel;
	}

	OutputDebugStringA("! ! ! ステージ模型の生成に失敗しました ! ! !\n");

	return nullptr;
}

//========================================================================
// ステージ模型クラスのコンストラクタ
//========================================================================
CStageModel::CStageModel(const int nPriority) :CObjectX(nPriority)
{
	// ステージ模型クラスの値をクリア
}

//========================================================================
// ステージ模型クラスのデストラクタ
//========================================================================
CStageModel::~CStageModel()
{
}

//========================================================================
// ステージ模型クラスの初期化処理
//========================================================================
HRESULT CStageModel::Init(const D3DXVECTOR3 pos)
{
	// 初期化処理
	CObjectX::Init(pos, DEFAULT_VECTOR3);

	// ステージ模型の初期化

	return S_OK;
}

//========================================================================
// ステージ模型クラスの終了処理
//========================================================================
void CStageModel::Uninit(void)
{
	// 終了処理
	CObjectX::Uninit();
}

//========================================================================
// ステージ模型クラスの更新処理
//========================================================================
void CStageModel::Update(void)
{
	D3DXVECTOR3 rot = GetRotation();

	// 回す
	rot.y += 0.01f;

	SetRotation(rot);
}

//========================================================================
// ステージ模型クラスの描画処理
//========================================================================
void CStageModel::Draw(void)
{
	// 描画処理
	CObjectX::Draw();
}