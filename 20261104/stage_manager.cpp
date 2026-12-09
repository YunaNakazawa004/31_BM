//========================================================================
// 
// ステージ管理 [ stage_manager.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "stage_manager.h"

#include "renderer.h"
#include "manager.h"
#include "input.h"
#include "debugproc.h"
#include "object.h"
#include "texture.h"

#include "ball_manager.h"
#include "grass_manager.h"
#include "map.h"
#include "fog.h"

//************************************************************************
// マクロ定義
//************************************************************************
#define TRANS_COUNT			(30)		// 遷移するカウント

//************************************************************************
// 静的メンバ変数宣言
//************************************************************************
int CStageManager::m_nMapTexIdx[STAGE_MAX][2] = {};			// マップのテクスチャ

//========================================================================
// テクスチャの生成
//========================================================================
HRESULT CStageManager::Load(void)
{
	// ローカル変数宣言
	CTexture* pTexture = CManager::GetTexture();			// テクスチャへのポインタ

	// テクスチャの設定
	m_nMapTexIdx[STAGE_TUTORIAL][0] = pTexture->Register("data\\TEXTURE\\grass.jpg");
	m_nMapTexIdx[STAGE_TUTORIAL][1] = pTexture->Register("data\\TEXTURE\\grass.jpg");
	m_nMapTexIdx[STAGE_GRASS][0] = pTexture->Register("data\\TEXTURE\\grass.jpg");
	m_nMapTexIdx[STAGE_GRASS][1] = pTexture->Register("data\\TEXTURE\\grass.jpg");
	m_nMapTexIdx[STAGE_SAND][0] = pTexture->Register("data\\TEXTURE\\sand.jpg");
	m_nMapTexIdx[STAGE_SAND][1] = pTexture->Register("data\\TEXTURE\\sand.jpg");
	m_nMapTexIdx[STAGE_WATER][0] = pTexture->Register("data\\TEXTURE\\grass.jpg");
	m_nMapTexIdx[STAGE_WATER][1] = pTexture->Register("data\\TEXTURE\\grass.jpg");
	m_nMapTexIdx[STAGE_ROCK][0] = pTexture->Register("data\\TEXTURE\\gray.jpg");
	m_nMapTexIdx[STAGE_ROCK][1] = pTexture->Register("data\\TEXTURE\\gray.jpg");
	m_nMapTexIdx[STAGE_GOAL][0] = pTexture->Register("data\\TEXTURE\\sand.jpg");
	m_nMapTexIdx[STAGE_GOAL][1] = pTexture->Register("data\\TEXTURE\\sand.jpg");

	if (m_nMapTexIdx[0][0] == -1 || m_nMapTexIdx[0][1] == -1)
	{// テクスチャが設定できていない
		OutputDebugStringA("! ! ! テクスチャの設定に失敗しました ! ! !\n");

		return E_FAIL;
	}

	return S_OK;
}

//========================================================================
// テクスチャの破棄
//========================================================================
void CStageManager::Unload(void)
{
	// テクスチャのインデックスを削除
	memset(&m_nMapTexIdx[0], -1, sizeof m_nMapTexIdx);
}

//========================================================================
// ステージ管理クラスのコンストラクタ
//========================================================================
CStageManager::CStageManager()
{
	// 値のクリア
	m_stage = 0;
	m_nTransCounter = 0;
}

//========================================================================
// ステージ管理クラスのデストラクタ
//========================================================================
CStageManager::~CStageManager()
{
}

//========================================================================
// ステージ管理の初期化処理
//========================================================================
HRESULT CStageManager::Init(void)
{
	// 初期化
	m_stage = 0;
	m_nTransCounter = 0;

	// ステージを設定
	Set(m_stage);

	return S_OK;
}

//========================================================================
// ステージ管理の終了処理
//========================================================================
void CStageManager::Uninit(void)
{
}

//========================================================================
// ステージ管理の更新処理
//========================================================================
void CStageManager::Update(void)
{
	// ローカル変数
	CInputKeyboard* pInputKeyboard = CManager::GetInputKeyboard();		// キーボード入力の取得
	CDebugProc* pDebug = CManager::GetDebugProc();
	CBallManager* pBallManager = CManager::GetBallManager();

	if (pBallManager->GetPosition().z + 30.0f > ((CManager::GetCenter().z + CManager::GetLimit().y) / (float)STAGE_MAX) * (m_stage + 1) &&
		m_stage != STAGE_GOAL)
	{// ステージの境目に到着しそう/ゴールにつくまで
		// フォグを遷移
		Transition();

		m_nTransCounter++;

		if (pBallManager->GetPosition().z > ((CManager::GetCenter().z + CManager::GetLimit().y) / (float)STAGE_MAX) * (m_stage + 1) &&
			m_nTransCounter > TRANS_COUNT)
		{// ステージの境目に到着した
			m_stage++;		// ステージを進める

			// ステージを設定
			Set(m_stage);
		}
	}

	// デバッグ表示
	pDebug->Print("\n< STAGE >\n");
	pDebug->Print("現在のステージ : %s\n", (m_stage == STAGE_TUTORIAL) ? "チュートリアル" :
		(m_stage == STAGE_GRASS) ? "草原" :
		(m_stage == STAGE_SAND) ? "砂場" :
		(m_stage == STAGE_ROCK) ? "岩場" :
		(m_stage == STAGE_WATER) ? "水場" : "ゴール");
}

//========================================================================
// フォグでの遷移
//========================================================================
void CStageManager::Transition(void)
{
	// フォグを取得
	CFog* pFog = CManager::GetFog();

	if (pFog == nullptr)
	{// NULLチェック
		return;
	}

	pFog->SetColor(D3DXCOLOR(0.95f, 0.95f, 0.95f, 1.0f));
	pFog->SetRadiusDest(0.0f, 500.0f);
}

//========================================================================
// ステージ設定
//========================================================================
void CStageManager::Set(const int stage)
{
	// マップのテクスチャを更新
	CManager::GetMap()->BindTexture(m_nMapTexIdx[m_stage]);

	// マップの描画方法を設定
	CManager::GetMap()->SetType(CMap::TYPE_NORMAL);

	// 遷移カウンターリセット
	m_nTransCounter = 0;

	// フォグを取得
	CFog* pFog = CManager::GetFog();
	bool bFog = pFog->GetEnable();

	if (pFog == nullptr)
	{// NULLチェック
		return;
	}

	// フォグを設定
	switch (m_stage)
	{
	case STAGE_TUTORIAL:		// チュートリアル
		pFog->SetColor(D3DXCOLOR(0.8737f, 0.8144f, 0.8956f, 1.0f));
		pFog->SetRadiusDest(300.0f, 1500.0f);

		break;

	case STAGE_GRASS:			// 草原
		pFog->SetColor(D3DXCOLOR(0.5621f, 0.697f, 0.51f, 1.0f));
		pFog->SetRadiusDest(2000.0f, 3000.0f);

		break;

	case STAGE_SAND:			// 砂場
		pFog->SetColor(D3DXCOLOR(0.7952f, 0.7735f, 0.6532f, 1.0f));
		pFog->SetRadiusDest(1500.0f, 2500.0f);

		break;

	case STAGE_ROCK:			// 岩場
		pFog->SetColor(D3DXCOLOR(0.702f, 0.702f, 0.702f, 1.0f));
		pFog->SetRadiusDest(1500.0f, 3000.0f);

		break;

	case STAGE_WATER:			// 水場
		pFog->SetColor(D3DXCOLOR(0.734f, 0.7861f, 0.7979f, 1.0f));
		pFog->SetRadiusDest(500.0f, 2000.0f);

		break;

	case STAGE_GOAL:			// ゴール
		pFog->SetColor(D3DXCOLOR(0.7868f, 0.7244f, 0.6488f, 1.0f));
		pFog->SetRadiusDest(2000.0f, 3000.0f);

		CManager::GetMap()->ReadData("data\\goal.bin");
		CManager::GetGrassManager()->HeightCalcAll();
		CManager::GetGrassManager()->SetVertexAll();

		break;
	}

	// フォグの状態を元に戻す
	pFog->SetEnable(bFog);
}

//========================================================================
// リセット
//========================================================================
void CStageManager::Reset(void)
{
	// リセット
	m_stage = 0;

	// ステージを設定
	Set(m_stage);
}