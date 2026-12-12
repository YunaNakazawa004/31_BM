//========================================================================
// 
// ステージ管理 [ stage_manager.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "stage_manager.h"

#include "renderer.h"
#include "MTrenderer.h"
#include "manager.h"
#include "input.h"
#include "debugproc.h"
#include "object.h"
#include "texture.h"

#include "ball_manager.h"
#include "grass_manager.h"
#include "stagemodel.h"
#include "camera.h"
#include "goal.h"
#include "map.h"
#include "fog.h"

#include <iostream>
#include <fstream>
#include <string>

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
	m_stageCam = 0;
	m_nTransCounter = 0;
	m_nCounter = 0;
	m_bModel = true;
	m_bGoalCam = false;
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
	m_stageCam = 0;
	m_nTransCounter = 0;
	m_nCounter = 0;
	m_bModel = true;
	m_bGoalCam = false;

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
	CInputJoypad* pInputJoypad = CManager::GetInputJoypad();			// ジョイパッド入力の取得
	CDebugProc* pDebug = CManager::GetDebugProc();
	CBallManager* pBallManager = CManager::GetBallManager();
	CCamera* pCamera = CManager::GetCamera();

	if (m_bModel == true)
	{// 模型が注視されている
		if (pInputKeyboard->GetAnyTrigger() == true ||
			pInputJoypad->GetAnyTrigger(0) == true)
		{// いずれかのキーが押された
			D3DXVECTOR3 posDest = pBallManager->GetPosition();

			// カメラアニメーション設定
			pCamera->ResetAnimFinish();
			pCamera->SetType(CCamera::TYPE_ANIM);
			pCamera->SetPosDest(D3DXVECTOR3(posDest.x, posDest.y + 300.0f, posDest.z - 300.0f), posDest, 0.05f);

			// フォグを遷移
			Transition(10.0f);
		}

		if (pCamera->GetAnimFinish() == true)
		{// カメラアニメーションが終わった
			// カメラを追従に設定
			pCamera->SetType(CCamera::TYPE_FOLLOW);

			// ステージを設定
			Set(m_stage);

			m_bModel = false;

			// モーションブラー
			CManager::GetMTRenderer()->SetMultiRendering(false);

			// 動かし始める
			CManager::GetBallManager()->SetMoveEnable(true);
		}
	}

	if (m_bGoalCam == true)
	{// ゴールの場所を示す
		m_nCounter--;

		if (m_nCounter < 0)
		{// 一定時間経過
			m_nCounter = 0;

			if (m_stageCam == STAGE_GOAL && pCamera->GetAnimFinish() == true)
			{// 最初だけ
				// フラグリセット
				pCamera->ResetAnimFinish();

				// スプラインアニメーションスタート
				pCamera->StartSpline(15.0f);			}
		}

		if (m_nCounter == 0 && pCamera->GetAnimFinish() == false)
		{// 遷移
			if (pCamera->GetPositionV().z - 500.0f < ((CManager::GetCenter().z + CManager::GetLimit().y) / (float)STAGE_MAX) * (m_stageCam) &&
				m_stageCam != 1)
			{// ステージの境目に到着しそう/ゴールにつくまで/ムービー中じゃないとき
				// フォグを遷移
				Transition(500.0f);

				if (pCamera->GetPositionV().z < ((CManager::GetCenter().z + CManager::GetLimit().y) / (float)STAGE_MAX) * (m_stageCam))
				{// ステージの境目に到着した
					m_stageCam--;		// ステージを遡る

					// ステージを設定
					Set(m_stageCam);
				}
			}
		}

		if (pCamera->GetSplineFinish() == true && m_stageCam == 1)
		{// アニメーションが終わった
			// ステージを設定
			Set(m_stage);

			m_bGoalCam = false;

			// カメラタイプ切り替え
			pCamera->SetType(CCamera::TYPE_FOLLOW);

			// 動けるようにする
			pBallManager->SetMoveEnable(true);
		}
	}

	if (pBallManager->GetPosition().z + 30.0f > ((CManager::GetCenter().z + CManager::GetLimit().y) / (float)STAGE_MAX) * (m_stage + 1) &&
		m_stage != STAGE_GOAL && m_bModel == false && m_bGoalCam == false)
	{// ステージの境目に到着しそう/ゴールにつくまで/ムービー中じゃないとき
		// フォグを遷移
		Transition(500.0f);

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
	pDebug->Print("m_stageCam : %s\n", (m_stageCam == STAGE_TUTORIAL) ? "チュートリアル" :
		(m_stageCam == STAGE_GRASS) ? "草原" :
		(m_stageCam == STAGE_SAND) ? "砂場" :
		(m_stageCam == STAGE_ROCK) ? "岩場" :
		(m_stageCam == STAGE_WATER) ? "水場" : "ゴール");
}

//========================================================================
// フォグでの遷移
//========================================================================
void CStageManager::Transition(const float fEnd)
{
	// フォグを取得
	CFog* pFog = CManager::GetFog();

	if (pFog == nullptr)
	{// NULLチェック
		return;
	}

	pFog->SetColor(D3DXCOLOR(0.95f, 0.95f, 0.95f, 1.0f));
	pFog->SetRadiusDest(0.0f, fEnd);
}

//========================================================================
// ステージ設定
//========================================================================
void CStageManager::Set(const int stage)
{
	if (m_bGoalCam == false && stage == 1)
	{// まだゴールの場所を示してない/ひとつ目のステージ
		// ゴールの場所を示す
		GoalCamera();

		return;
	}

	// マップのテクスチャを更新
	CManager::GetMap()->BindTexture(m_nMapTexIdx[stage]);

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
	switch (stage)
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
// ゴールを示すカメラ挙動
//========================================================================
void CStageManager::GoalCamera(void)
{
	CCamera* pCamera = CManager::GetCamera();

	// ゴールの場所
	D3DXVECTOR3 posGoal = CManager::GetGoal()->GetPosition();
	posGoal.y += 100.0f;

	// カメラの場所をゴールへ
	pCamera->SetPosition(D3DXVECTOR3(posGoal.x, posGoal.y + 300.0f, posGoal.z - 500.0f), posGoal, DEFAULT_VECTOR3, CCamera::TYPE_ANIM);
	pCamera->SetPosDest(D3DXVECTOR3(posGoal.x, posGoal.y + 400.0f, posGoal.z - 700.0f), posGoal, 0.05f);

	// ゴールを設定
	m_stageCam = STAGE_GOAL;
	Set(m_stageCam);

	// いったん止める
	CManager::GetBallManager()->SetMoveEnable(false);

	// スプライン曲線を設定
	ReadData("data\\goalCamera.txt");

	m_nCounter = 60;
	m_bGoalCam = true;
}

//========================================================================
// リセット
//========================================================================
void CStageManager::Reset(void)
{
	// リセット
	m_stage = 0;
	m_stageCam = 0;
	m_nTransCounter = 0;
	m_nCounter = 0;
	m_bModel = true;
	m_bGoalCam = false;
}

//========================================================================
// スプライン情報読み込み
//========================================================================
HRESULT CStageManager::ReadData(const char* pFilename)
{
	CCamera* pCamera = CManager::GetCamera();
	pCamera->ResetSpline();				// リセット
	std::fstream file(pFilename);		// ファイル
	std::string line = {};				// テキストを読み込む

	if (file.is_open() == true)
	{// ファイルが開けた
		// ファイルの内容を読み込む
		while (file >> line)
		{
			if (line.find("#") != std::string::npos)
			{// コメント
				std::getline(file, line);

				continue;
			}

			if (line.find("NUM_POINT") != std::string::npos)
			{// スプラインの数
				int nNumSpline = 0;						// スプライン曲線の総数
				D3DXVECTOR3 posV = DEFAULT_VECTOR3;		// 位置V
				D3DXVECTOR3 posR = DEFAULT_VECTOR3;		// 位置R

				file >> line;					// =
				file >> nNumSpline;				// 総数

				file >> line;					// 次の文字

				for (int nCntSpline = 0; nCntSpline < nNumSpline; nCntSpline++)
				{
					if (line.find("SET_SPLINE") != std::string::npos)
					{// スプライン設定
						file >> line;				// 次の文字
					}

					if (line.find("POSV") != std::string::npos)
					{// 位置V
						file >> line;				// =
						file >> posV.x;				// 位置V
						file >> posV.y;				// 位置V
						file >> posV.z;				// 位置V

						file >> line;				// 次の文字
					}
					
					if (line.find("POSR") != std::string::npos)
					{// 位置R
						file >> line;				// =
						file >> posR.x;				// 位置R
						file >> posR.y;				// 位置R
						file >> posR.z;				// 位置R

						file >> line;				// 次の文字
					}

					if (line.find("END_SPLINE") != std::string::npos)
					{// スプライン設定を終わる
						pCamera->AddSpline(posV, posR);

						file >> line;				// 次の文字
					}
				}
			}

			if (line.find("END_SCRIPT") != std::string::npos)
			{// ファイルの読み込みが完了
				break;
			}
		}

		// ファイルを閉じる
		file.close();
	}
	else
	{// ファイルが開けなかった
		OutputDebugStringA("! ! ! ファイルを開けませんでした ! ! !\n");

		return E_FAIL;
	}

	return S_OK;
}