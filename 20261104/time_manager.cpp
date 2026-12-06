//========================================================================
// 
// タイム管理 [ time_manager.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "time_manager.h"

#include "renderer.h"
#include "manager.h"
#include "input.h"
#include "debugproc.h"
#include "object.h"

#include "light.h"

//************************************************************************
// マクロ定義
//************************************************************************
#define MORNING		(-2.62f)		// 朝のライトの傾き
#define NOON		(-1.07f)		// 昼のライトの傾き
#define AFTERNOON	(-0.84f)		// 夕方のライトの傾き

//========================================================================
// タイム管理クラスのコンストラクタ
//========================================================================
CTimeManager::CTimeManager()
{
	// 値のクリア
	m_nTime = 0;
	m_nTimeCount = 0;
	m_CurrentTime = TIME_MORNING;
	memset(&m_aTime[0], 0, sizeof m_aTime);
}

//========================================================================
// タイム管理クラスのデストラクタ
//========================================================================
CTimeManager::~CTimeManager()
{
}

//========================================================================
// タイム管理の初期化処理
//========================================================================
HRESULT CTimeManager::Init(void)
{
	// 初期化
	m_nTime = 0;
	m_nTimeCount = 1;
	m_CurrentTime = TIME_MORNING;

	// 時間ごとの情報を設定
	m_aTime[0].fRotV = MORNING;
	m_aTime[0].col = D3DXCOLOR(0.6429f, 0.6056f, 0.7309f, 1.0f);

	m_aTime[1].fRotV = NOON;
	m_aTime[1].col = D3DXCOLOR(0.6734f, 0.8409f, 0.9269f, 1.0f);

	m_aTime[2].fRotV = AFTERNOON;
	m_aTime[2].col = D3DXCOLOR(0.8567f, 0.4143f, 0.1646f, 1.0f);

	// ライトの位置を設定
	CManager::GetLight()->SetRotV(MORNING);
	CManager::GetLight()->SetColor(D3DXCOLOR(0.6429f, 0.6056f, 0.7309f, 1.0f));
	CManager::GetRenderer()->SetColor(D3DXCOLOR(0.6429f, 0.6056f, 0.7309f, 1.0f));

	return S_OK;
}

//========================================================================
// タイム管理の終了処理
//========================================================================
void CTimeManager::Uninit(void)
{
}

//========================================================================
// タイム管理の更新処理
//========================================================================
void CTimeManager::Update(void)
{
	// ローカル変数
	CInputKeyboard* pInputKeyboard = CManager::GetInputKeyboard();		// キーボード入力の取得
	CDebugProc* pDebug = CManager::GetDebugProc();
	CLight* pLight = CManager::GetLight();
	CRenderer* pRenderer = CManager::GetRenderer();
	D3DXCOLOR col = pLight->GetColor();
	float fRotV = pLight->GetRotV();
	static float fDevide = 0.01f;
	static bool bUpdate = true;

	fRotV = m_aTime[m_CurrentTime].fRotV + (m_aTime[m_CurrentTime + 1].fRotV - m_aTime[m_CurrentTime].fRotV) * ((float)m_nTime / (10000.0f * fDevide));
	col = m_aTime[m_CurrentTime].col + (m_aTime[m_CurrentTime + 1].col - m_aTime[m_CurrentTime].col) * ((float)m_nTime / (10000.0f * fDevide));

	if (fRotV > m_aTime[m_CurrentTime + 1].fRotV)
	{// 次の時間の傾きを越えた
		m_CurrentTime = (m_CurrentTime + 1) % TIME_MAX;
		m_nTime = 10;
	}

	if (pInputKeyboard->GetTrigger(DIK_M))
	{
		fDevide *= 10.0f;
	}
	else if (pInputKeyboard->GetTrigger(DIK_N))
	{
		fDevide *= 0.1f;
	}

	if (pInputKeyboard->GetTrigger(DIK_T))
	{
		bUpdate = bUpdate ? false : true;
	}

	if (bUpdate == true)
	{// 更新する場合
		// 時間を進める
		m_nTime += m_nTimeCount;
	}

	// 傾き/色を設定
	pLight->SetRotV(fRotV);
	pLight->SetColor(col);
	pRenderer->SetColor(col);
}

//========================================================================
// リセット
//========================================================================
void CTimeManager::Reset(void)
{
	// リセット
	m_nTime = 0;
	m_nTimeCount = 1;
	m_CurrentTime = TIME_MORNING;

	// ライトの位置を設定
	CManager::GetLight()->SetRotV(MORNING);
	CManager::GetLight()->SetColor(D3DXCOLOR(0.6429f, 0.6056f, 0.7309f, 1.0f));
}