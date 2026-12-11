//========================================================================
// 
// ゴール [	goal.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "goal.h"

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
#include "particleX.h"
#include "particle_batching.h"
#include "stage_manager.h"

//************************************************************************
// マクロ定義
//************************************************************************
#define RADIUS		(500.0f)								// 半径
#define LEAFSIZE	(D3DXVECTOR3(12.0f, 15.0f, 12.0f))		// 葉のサイズ
#define DESTCOLOR	(D3DXCOLOR(0.3f, 0.1f, 0.0f,1.0f))		// 目標の色
#define MAX_NURT	(500.0f)								// 必要な栄養分

//************************************************************************
// 静的メンバ変数宣言
//************************************************************************
int CGoal::m_nIdxModel = {};			// モデルのインデックス

//========================================================================
// モデルのロード処理
//========================================================================
HRESULT CGoal::Load(const char* pFilename)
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
void CGoal::Unload(void)
{
	// モデルのインデックスを削除
	memset(&m_nIdxModel, -1, sizeof m_nIdxModel);
}

//========================================================================
// ゴールクラスの生成処理
//========================================================================
CGoal* CGoal::Create(const D3DXVECTOR3 pos)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return nullptr;
	}
#endif

	CGoal* pGoal = nullptr;

	if (pGoal == nullptr)
	{// NULLチェック
		// ゴールの生成
		pGoal = new CGoal;
	}

	if (pGoal != nullptr)
	{// NULLチェック
		// モデルファイル設定
		pGoal->BindModel(m_nIdxModel);

		// 初期化処理
		if (FAILED(pGoal->Init(pos)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! ゴールの初期化に失敗しました ! ! !\n");

			return nullptr;
		}

		// 種類を設定
		pGoal->SetType(TYPE_GOAL);

		return pGoal;
	}

	OutputDebugStringA("! ! ! ゴールの生成に失敗しました ! ! !\n");

	return nullptr;
}

//========================================================================
// ゴールクラスのコンストラクタ
//========================================================================
CGoal::CGoal(const int nPriority) :CObjectX(nPriority)
{
	// ゴールクラスの値をクリア
	m_fRadius = 0.0f;
	m_nCounter = 0;
	m_nNearVtx = 0;
	m_pLeaf = nullptr;
	m_firstCol = COLOR_WHITE;
	m_bGoal = false;
	m_bGoalAnim = false;
	m_nGrow = 0;
	m_fNutrition = 0.0f;
	m_fWater = 0.0f;
	m_fEnergy = 0.0f;
}

//========================================================================
// ゴールクラスのデストラクタ
//========================================================================
CGoal::~CGoal()
{
}

//========================================================================
// ゴールクラスの初期化処理
//========================================================================
HRESULT CGoal::Init(const D3DXVECTOR3 pos)
{
	// 初期化処理
	CObjectX::Init(pos, DEFAULT_VECTOR3);

	// ゴールの初期化
	m_fRadius = RADIUS;
	m_nCounter = 0;
	m_bGoal = false;
	m_bGoalAnim = false;
	m_nGrow = 0;
	m_firstCol = GetColor();
	m_fNutrition = 0;
	m_fWater = 0;
	m_fEnergy = 0;

	// 位置を調整
	HeightCalc();

	m_nNearVtx = CManager::GetMap()->GetNearestVtx(GetPosition(), m_fRadius);

	// 葉を生成
	if (m_pLeaf == nullptr)
	{// NULLチェック
		m_pLeaf = CObjectX::Create(D3DXVECTOR3(pos.x, pos.y + 400.0f, pos.z), DEFAULT_VECTOR3,
			CObject::TYPE_GOAL, "data\\MODEL\\goalleaf.x", 3);

		m_pLeaf->SetScale(D3DXVECTOR3(0.0f, 0.0f, 0.0f));
	}

	return S_OK;
}

//========================================================================
// ゴールクラスの終了処理
//========================================================================
void CGoal::Uninit(void)
{
	// 終了処理
	CObjectX::Uninit();
}

//========================================================================
// ゴールクラスの更新処理
//========================================================================
void CGoal::Update(void)
{
	if (CManager::GetStageManager()->GetStage() != CStageManager::STAGE_GOAL && 
		CManager::GetCamera()->IsInside(GetPosition(), m_fRadius) == false)
	{// 更新の可否
		SetUpdate(false);

		return;
	}

	// 更新する
	SetUpdate(true);

	if (CManager::GetCamera()->GetAnimFinish() == true && m_bGoalAnim == true)
	{// カメラアニメーションが終わった
		m_bGoal = true;
	}

	if (m_bGoal == true)
	{// ゴールした
		if (m_nCounter <= 100.0f)
		{// 目標の成長度に到達してないとき
			m_pLeaf->SetScale(m_pLeaf->GetScale() + (LEAFSIZE - m_pLeaf->GetScale()) * ((float)m_nCounter / 100.0f));
		}
		else
		{// 到達したとき
			//CParticleX::Create("data\\MODEL\\leaf000.x", GetPosition(), 1, 3, D3DXVECTOR3(0.0f, 1.0f, 0.0f), D3DXVECTOR3(FULL_PI * 0.1f, FULL_PI * 0.2f, FULL_PI * 0.1f),
			//	D3DXVECTOR3(5.0f, 5.0f, 5.0f), 0.97f, CParticleX::TYPE_NORMAL, 2.0f, 100, 5.0f, true, 300.0f);
			//CParticleX::Create("data\\MODEL\\leaf001.x", GetPosition(), 1, 2, D3DXVECTOR3(0.0f, 1.0f, 0.0f), D3DXVECTOR3(FULL_PI * 0.1f, FULL_PI * 0.2f, FULL_PI * 0.1f),
			//	D3DXVECTOR3(5.0f, 5.0f, 5.0f), 0.97f, CParticleX::TYPE_NORMAL, 2.0f, 100, 3.0f, true, 300.0f);
		}

		m_nCounter++;
	}

	if (m_fNutrition < MAX_NURT)
	{// まだ足りてないとき
		// 現在の色
		D3DXCOLOR colCorrect = GetColor();
		SetColor(colCorrect + (DESTCOLOR - m_firstCol) * ((m_fWater + m_fEnergy) / MAX_NURT));

		// 加算
		m_fNutrition += m_fWater + m_fEnergy;

		// 使ったらリセット
		m_fWater = 0.0f;
		m_fEnergy = 0.0f;
	}
	else if(m_fNutrition >= MAX_NURT && m_fNutrition < 1000.0f)
	{// 十分な栄養を得た
		// ゴールを設定
		SetGoal();

		m_fNutrition = 1000.0f;
	}

	CDebugProc* pDebug = CManager::GetDebugProc();
	pDebug->Print("m_fNutrition %f\n", m_fNutrition);
}

//========================================================================
// ゴールクラスの描画処理
//========================================================================
void CGoal::Draw(void)
{
	// 描画処理
	CObjectX::Draw();
}

//========================================================================
// 当たり判定
//========================================================================
bool CGoal::Collision(const D3DXVECTOR3 pos, const float fRadius)
{
	D3DXVECTOR3 dist = GetPosition() - pos;
	float fDist = D3DXVec3Length(&dist);

	if (fDist < fRadius + m_fRadius)
	{// 近い
		return true;
	}

	return false;
}

//========================================================================
// ゴールを設定
//========================================================================
void CGoal::SetGoal(void)
{
	// カメラの設定
	CCamera* pCamera = CManager::GetCamera();

	// 種類変更
	pCamera->SetType(CCamera::TYPE_ANIM);

	// カメラアニメーションリセット
	pCamera->ResetAnimFinish();

	// 視点位置変更
	D3DXVECTOR3 posVDest = pCamera->GetPositionV();
	D3DXVECTOR3 posRDest = CManager::GetGoal()->GetPosition();
	posVDest.y -= 200.0f;
	posRDest.y += 300.0f;

	pCamera->SetPosDest(posVDest, posRDest, 0.05f);
	pCamera->SetDistance(400.0f);

	m_bGoalAnim = true;
}

//========================================================================
// 水分や養分を設定
//========================================================================
void CGoal::SetNutrition(const float fWater, const float fEnergy)
{
	// 各パラメータの増加によってパーティクルを出す
	if (fWater > 0.0f)
	{// 水分を回復
		CParticleBatching::Create(GetPosition(), 3, 100, D3DXVECTOR3(0.0f, 1.0f, 0.0f), D3DXVECTOR3(FULL_PI * 0.1f, FULL_PI * 0.2f, FULL_PI * 0.1f),
			3.0f, -0.01f, 0.01f, CParticleBatching::TYPE_SAND, CEffectBatching::TYPE_ADD, 1.0f, 0.0f, 100, 1.0f, 1.0f,
			COLOR_CYAN, 200.0f);
	}
	
	if (fEnergy > 0.0f)
	{// 養分を回復
		CParticleX::Create("data\\MODEL\\leaf000.x", GetPosition(), 1, 3, D3DXVECTOR3(0.0f, 1.0f, 0.0f), D3DXVECTOR3(FULL_PI * 0.1f, FULL_PI * 0.2f, FULL_PI * 0.1f),
			D3DXVECTOR3(5.0f, 5.0f, 5.0f), 0.97f, CParticleX::TYPE_EARTH, 2.0f, 100, 5.0f, true, 300.0f);
		CParticleX::Create("data\\MODEL\\leaf001.x", GetPosition(), 1, 2, D3DXVECTOR3(0.0f, 1.0f, 0.0f), D3DXVECTOR3(FULL_PI * 0.1f, FULL_PI * 0.2f, FULL_PI * 0.1f),
			D3DXVECTOR3(5.0f, 5.0f, 5.0f), 0.97f, CParticleX::TYPE_EARTH, 2.0f, 100, 3.0f, true, 300.0f);
	}

	m_fWater += fWater;
	m_fEnergy += fEnergy;
}