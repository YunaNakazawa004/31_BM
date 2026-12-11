//========================================================================
// 
// 球マネージャー [ ball_manager.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "ball_manager.h"

#include "renderer.h"
#include "MTrenderer.h"
#include "manager.h"
#include "input.h"
#include "sound.h"
#include "texture.h"
#include "XModel.h"
#include "debugproc.h"

#include "camera.h"
#include "ball.h"
#include "wind.h"
#include "goal.h"
#include "map_object.h"
#include "particleX.h"
#include "stage_manager.h"
#include "flower.h"
#include "shadow.h"

//************************************************************************
// マクロ定義
//************************************************************************
#define ERROR_NUM			(9999)				// 試行回数エラー
#define FIRST_DIST			(400.0f)			// はじめの距離
#define MAX_SEPRATION		(3)					// 分離ループ数
#define BALL_COR			(0.8f)				// 反発係数

//========================================================================
// 球マネージャークラスの生成処理
//========================================================================
CBallManager* CBallManager::Create(const float fRadius, const float fSpeed, const float fSpeedInertia)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return nullptr;
	}
#endif

	CBallManager* pBallManager = nullptr;

	if (pBallManager == nullptr)
	{// NULLチェック
		// 球マネージャーの生成
		pBallManager = new CBallManager;
	}

	if (pBallManager != nullptr)
	{// NULLチェック
		// 初期化処理
		if (FAILED(pBallManager->Init(fRadius, fSpeed, fSpeedInertia)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! 球マネージャーの初期化に失敗しました ! ! !\n");

			return nullptr;
		}

		// オブジェクトの種類を設定
		pBallManager->SetType(TYPE_BALLMANAGER);

		return pBallManager;
	}

	OutputDebugStringA("! ! ! 球マネージャーの生成に失敗しました ! ! !\n");

	return nullptr;
}

//========================================================================
// 球マネージャークラスのコンストラクタ
//========================================================================
CBallManager::CBallManager(const int nPriority) :CObject(nPriority)
{
	// 球マネージャークラスの値をクリア
	m_vpBall.clear();
	m_nNumBall = 0;
	m_fRadius = 0.0f;
	m_fSpeed = 0.0f;
	m_fSpeedInertia = 0.0f;
	m_bMove = false;
	m_pos = DEFAULT_VECTOR3;
	m_pWindLeft = nullptr;
	m_pWindRight = nullptr;
}

//========================================================================
// 球マネージャークラスのデストラクタ
//========================================================================
CBallManager::~CBallManager()
{
}

//========================================================================
// 球マネージャークラスの初期化処理
//========================================================================
HRESULT CBallManager::Init(const float fRadius, const float fSpeed, const float fSpeedInertia)
{
	// 球マネージャークラスの値を初期化
	m_vpBall.clear();
	m_nNumBall = 0;
	m_pos = DEFAULT_VECTOR3;
	m_fRadius = fRadius;
	m_fSpeed = fSpeed;
	m_fSpeedInertia = fSpeedInertia;
	m_bMove = false;

	CManager::GetCamera()->SetFollow(this);

	return S_OK;
}

//========================================================================
// 球マネージャークラスの終了処理
//========================================================================
void CBallManager::Uninit(void)
{
	// 自分自身を破棄
	CObject::Release();
}

//========================================================================
// 球マネージャークラスの更新処理
//========================================================================
void CBallManager::Update(void)
{
	if (m_pWindLeft != nullptr && m_pWindRight != nullptr)
	{// NULLチェック
		CCamera* pCamera = CManager::GetCamera();
		CDebugProc* pDebug = CManager::GetDebugProc();
		D3DXVECTOR3 rot = pCamera->GetRotation();
		D3DXVECTOR3 vecU = pCamera->GetVecU();

		if (CManager::GetStageManager()->GetStage() == CStageManager::STAGE_GOAL)
		{// ゴールになった
			m_pWindLeft->SetStrength(4.5f);
			m_pWindLeft->SetSpeed(0.5f);
			m_pWindRight->SetStrength(4.5f);
			m_pWindRight->SetSpeed(0.5f);
		}
		
		if (m_bMove == true)
		{// 動けるとき
			// 風の移動
			m_pWindLeft->StickControll(CInputJoypad::JOYKEY_LEFTSTICK);
			m_pWindRight->StickControll(CInputJoypad::JOYKEY_RIGHTSTICK);
		}

		// 距離/向きの計算
		D3DXVECTOR3 dist = m_pWindLeft->GetPosition() - m_pWindRight->GetPosition();

		pDebug->Print("位置 %f %f %f\n", m_pos.x, m_pos.y, m_pos.z);

		// カメラ設定
		if (pCamera->GetType() == CCamera::TYPE_FOLLOW)
		{// 追従モードのとき
			if (CManager::GetStageManager()->GetStage() == CStageManager::STAGE_GOAL)
			{// ゴール
				// それぞれの向きをカメラ向き基準にする
				rot.y = atan2f(dist.x, dist.z) + D3DX_PI * 0.5f;

				// カメラに設定
				pCamera->SetVecU(D3DXVECTOR3(0.0f, 1.0f, 0.0f));
				pCamera->SetRotation(rot);
			}
			else
			{// ゴール以外
				float fDist = D3DXVec3Length(&dist);
				float rotLeft = m_pWindLeft->GetRotation().y;
				float rotRight = m_pWindRight->GetRotation().y;
				float rotSum = rotLeft + rotRight;

				vecU.x = rotSum * 0.05f;

				// カメラに設定
				pCamera->SetVecU(vecU);
				pCamera->SetViewAngle(45.0f + ((FIRST_DIST - fDist) * -0.01f));
				pCamera->SetAngle(0.5f + ((FIRST_DIST - fDist) * 0.0007f));

				// 自動移動
				m_pWindLeft->AutoMove(D3DXVECTOR3(0.0f, 0.0f, 0.5f));
				m_pWindRight->AutoMove(D3DXVECTOR3(0.0f, 0.0f, 0.5f));
			}
		}

		for (int nCntBall = 0; nCntBall < m_nNumBall; nCntBall++)
		{
			// 花との当たり判定
			if (CFlower::Collision(m_vpBall.at(nCntBall)->GetPosition(), m_fRadius) != nullptr)
			{// 花と当たった
				m_vpBall.at(nCntBall)->SetEnergy(m_vpBall.at(nCntBall)->GetEnergy() + 1.0f);
			}

			if (m_vpBall.at(nCntBall)->GetWater() > 0.0f && m_nCounter % 20 == 0)
			{// 水を持っているとき
				// ゴールとの当たり判定
				if (CManager::GetGoal()->Collision(m_vpBall.at(nCntBall)->GetPosition(), m_vpBall.at(nCntBall)->GetRadius()) == true)
				{// 当たった
					D3DXVECTOR3 shadowPos = m_vpBall.at(nCntBall)->GetPosition();
					shadowPos.x += (float)(rand() % 30 - 15);
					shadowPos.y = 0.0f;
					shadowPos.z += (float)(rand() % 30 - 15);

					// 地面に水の影を生成する
					CShadow::Create(shadowPos, (float)(rand() % (int)(m_vpBall.at(nCntBall)->GetRadius() * 0.5f)) + (m_vpBall.at(nCntBall)->GetRadius() * 0.5f),
						m_vpBall.at(nCntBall)->GetWater() - (m_vpBall.at(nCntBall)->GetWater() - 5.0f));

					// パラメータをリセット
					m_vpBall.at(nCntBall)->SetWater(m_vpBall.at(nCntBall)->GetWater() - 5.0f);
					m_vpBall.at(nCntBall)->SetRadius(m_vpBall.at(nCntBall)->GetRadius() - 2.0f);
					m_vpBall.at(nCntBall)->SetEnergy(0.0f);
				}
			}

			if (m_vpBall.at(nCntBall)->GetState() == CBall::STATE_REFLECT)
			{// 反射状態ならスキップ
				continue;
			}

			// 風の計算用
			float fSumL = 0.0f, fSumR = 0.0f;
			float fAddValueRotL = 0.0f, fAddValueRotR = 0.0f;
			bool bWindL = m_pWindLeft->WindAffect(m_vpBall.at(nCntBall), &fSumL, &fAddValueRotL);
			bool bWindR = m_pWindRight->WindAffect(m_vpBall.at(nCntBall), &fSumR, &fAddValueRotR);

			if (bWindL == true || bWindR == true)
			{// 有効な風があった
				// 目標を移動ベクトルとして合成
				D3DXVECTOR3 dirSum = D3DXVECTOR3(0.0f, 0.0f, 0.0f);

				if (bWindL == true)
				{// 左の風が有効だった 
					dirSum += D3DXVECTOR3(-sinf(fSumL), 0.0f, -cosf(fSumL));
				}

				if (bWindR == true)
				{// 右の風が有効だった 
					dirSum += D3DXVECTOR3(-sinf(fSumR), 0.0f, -cosf(fSumR));
				}

				if (D3DXVec3Length(&dirSum) > 0.0001f)
				{// 値がある
					D3DXVECTOR3 rotDest = m_vpBall.at(nCntBall)->GetRotDest();
					float fTarget = atan2f(-dirSum.x, -dirSum.z);
					CorrectAngle(&fTarget, fTarget - rotDest.y);

					float fAffect = 0.0f;
					int nWind = 0;

					// それぞれの影響力
					if (bWindL == true)
					{// 左の風が有効だった 
						fAffect += m_pWindLeft->GetAffect(); nWind++;
					}

					if (bWindR == true)
					{// 右の風が有効だった 
						fAffect += m_pWindRight->GetAffect(); nWind++;
					}

					// 目的の向きを算出
					rotDest.y += (fTarget - rotDest.y) * (fAffect / (float)nWind);
					m_vpBall.at(nCntBall)->SetRotDest(rotDest);
				}
			}

			// 回転量を設定
			m_vpBall.at(nCntBall)->AddValueRot(fAddValueRotL + fAddValueRotR);
		}

		// 2つの風の中心座標
		m_pos = (m_pWindLeft->GetPosition() + m_pWindRight->GetPosition()) * 0.5f;

		if (m_nNumBall <= 0)
		{// 球がなくなった
			return;
		}

		for (int nCntBall = 0; nCntBall < m_nNumBall; nCntBall++)
		{
			D3DXVECTOR3 pos = m_vpBall.at(nCntBall)->GetPosition();
			D3DXVECTOR3 posOld = m_vpBall.at(nCntBall)->GetPosOld();
			D3DXVECTOR3 rot = m_vpBall.at(nCntBall)->GetRotation();
			D3DXVECTOR3 rotDest = m_vpBall.at(nCntBall)->GetRotDest();
			D3DXVECTOR3 move = m_vpBall.at(nCntBall)->GetVelocity();
			D3DXVECTOR3 vecAxis = m_vpBall.at(nCntBall)->GetVecAxis();
			float fValueRot = m_vpBall.at(nCntBall)->GetValueRot();

			if (CManager::GetStageManager()->GetStage() == CStageManager::STAGE_GOAL)
			{// ゴールのときだけ
				if (CManager::GetGoal()->Reflect(&pos, &posOld, &move, &rotDest, &vecAxis, &fValueRot, 0.0f) == true)
				{// 反射した
					// 値を設定
					m_vpBall.at(nCntBall)->SetPosition(pos);
					m_vpBall.at(nCntBall)->SetMove(move);
					m_vpBall.at(nCntBall)->SetRotation(rotDest);
					m_vpBall.at(nCntBall)->SetRotDest(rotDest);
					m_vpBall.at(nCntBall)->SetVecAxis(vecAxis);
					m_vpBall.at(nCntBall)->SetValueRot(fValueRot);
				}
			}

			if (CManager::GetMapObject()->Collision(&pos, &posOld, &move, &rotDest, &vecAxis, &fValueRot, m_vpBall.at(nCntBall)->GetRadius()) == true)
			{// 配置オブジェクトとの当たり判定
				// 値を設定
				m_vpBall.at(nCntBall)->SetPosition(pos);
				m_vpBall.at(nCntBall)->SetMove(move);
				m_vpBall.at(nCntBall)->SetRotation(rotDest);
				m_vpBall.at(nCntBall)->SetRotDest(rotDest);
				m_vpBall.at(nCntBall)->SetVecAxis(vecAxis);
				m_vpBall.at(nCntBall)->SetValueRot(fValueRot);
			}
		}

		for (int nCntSep = 0; nCntSep < MAX_SEPRATION; nCntSep++)
		{
			// 重なり確認
			bool bOverLap = false;

			for (int nCntBall = 0; nCntBall < m_nNumBall - 1; nCntBall++)
			{
				for (int nCntBall2 = nCntBall + 1; nCntBall2 < m_nNumBall; nCntBall2++)
				{
					if (ResolveBallCollision(m_vpBall.at(nCntBall), m_vpBall.at(nCntBall2), nCntSep) == true)
					{// 重なっていた
						bOverLap = true;
					}
				}
			}

			if (bOverLap == false)
			{// もう重なっていないなら抜ける
				break;
			}
		}
	}

	m_nCounter++;
}

//========================================================================
// 球マネージャークラスの描画処理
//========================================================================
void CBallManager::Draw(void)
{
}

//========================================================================
// ランダム生成処理
//========================================================================
void CBallManager::Random(const int nValue, const D3DXVECTOR3 center, const float fRadius)
{
	if (nValue <= 0)
	{// 0以下なら抜ける
		return;
	}

	// ローカル変数
	D3DXVECTOR3 pos = DEFAULT_VECTOR3;	// 設置する位置
	float fLengthX = (fRadius * 2.0f);	// 設置できる最大距離（X方向）
	float fLengthZ = (fRadius * 2.0f);	// 設置できる最大距離（Z方向)
	int nLoopNum = 0;	// 試行回数

	do
	{// 必要数設置できるまで繰り返す
		// 位置を決める
		pos.x = center.x + ((float)(rand() % (int)(fLengthX))) - fRadius;
		pos.y = center.y;
		pos.z = center.z + ((float)(rand() % (int)(fLengthZ))) - fRadius;

		// 重なり確認
		if (Collision(pos, m_fRadius, nullptr) == nullptr)
		{// ぶつかる距離に球がない
			// 生成
			m_vpBall.push_back(CBall::Create(pos, m_fRadius, m_fSpeed, m_fSpeedInertia, true));
			m_nNumBall++;
		}

		nLoopNum++;		// 試行回数をカウント

		if (nLoopNum > ERROR_NUM)
		{// 試行回数が多くなりすぎた
			OutputDebugStringA("! ! ! ランダム生成が完了しませんでした ! ! !\n");

			break;
		}
	} while (m_nNumBall < nValue);

	// 風の生成
	if (m_pWindLeft == nullptr)
	{// NULLチェック
		m_pWindLeft = CWind::Create(D3DXVECTOR3(center.x - 400.0f, center.y, center.z), D3DXVECTOR3(0.0f, D3DX_PI * 0.5f, 0.0f), 
			D3DXVECTOR3(0.0f, 0.0f, -1.0f), 3.0f, 0.5f, true);
	}

	if (m_pWindRight == nullptr)
	{// NULLチェック
		m_pWindRight = CWind::Create(D3DXVECTOR3(center.x + 400.0f, center.y, center.z), D3DXVECTOR3(0.0f, -D3DX_PI * 0.5f, 0.0f),
			D3DXVECTOR3(0.0f, 0.0f, -1.0f), 3.0f, 0.5f, true);
	}

	// 2つの風の中心座標
	m_pos = (m_pWindLeft->GetPosition() + m_pWindRight->GetPosition()) * 0.5f;

	// カメラ設定
	CManager::GetCamera()->SetPosition(D3DXVECTOR3(m_pos.x, m_pos.y + 600.0f, m_pos.z - 100.0f), m_pos, DEFAULT_VECTOR3, CCamera::TYPE_STOP);
}

//========================================================================
// マトリックスを取得
//========================================================================
D3DXMATRIX CBallManager::GetMatrix(void)
{
	D3DXMATRIX mtx;		// 単位行列

	return mtx;
}

//========================================================================
// 当たり判定
//========================================================================
CBall* CBallManager::Collision(const D3DXVECTOR3 pos, const float fRadius, const CBall* pOwn)
{
	for (int nCntBall = 0; nCntBall < m_nNumBall; nCntBall++)
	{
		if (pOwn == m_vpBall.at(nCntBall))
		{// 自分自身は判定しない
			continue;
		}

		D3DXVECTOR3 posBall, dist;

		// 球の位置を取得
		posBall = m_vpBall.at(nCntBall)->GetPosition();

		// 距離を計算
		dist = pos - posBall;

		if ((D3DXVec3Length(&dist) < m_vpBall.at(nCntBall)->GetRadius() + fRadius))
		{// 球と重なった
			return m_vpBall.at(nCntBall);
		}
	}

	return nullptr;
}

//========================================================================
// 球どうしの当たり判定
//========================================================================
bool CBallManager::ResolveBallCollision(CBall* pColl, CBall* pHit, const int nCntSep)
{
	// 重なっていたかどうか
	bool bOverlap = false;

	// それぞれの情報
	D3DXVECTOR3 posColl = pColl->GetPosition();
	D3DXVECTOR3 posHit = pHit->GetPosition();
	D3DXVECTOR3 moveColl = pColl->GetMove();
	D3DXVECTOR3 moveHit = pHit->GetMove();
	float fRadiusColl = pColl->GetRadius();
	float fRadiusHit = pHit->GetRadius();

	// 重なっている距離を計算
	D3DXVECTOR2 dist = D3DXVECTOR2(posColl.x - posHit.x, posColl.z - posHit.z);
	float fDist = D3DXVec2Length(&dist);
	float fOverlap = (fRadiusColl + fRadiusHit) - fDist;

	if (fOverlap > 0.0f)
	{// 重なっている
		// 分離方向
		D3DXVECTOR2 sep = (fDist > 0.0f) ? (dist / fDist) : D3DXVECTOR2(1.0f, 0.0f);

		// 位置の分離
		posColl.x += sep.x * (fOverlap + 0.1f) * 0.5f;
		posColl.z += sep.y * (fOverlap + 0.1f) * 0.5f;
		posHit.x -= sep.x * (fOverlap + 0.1f) * 0.5f;
		posHit.z -= sep.y * (fOverlap + 0.1f) * 0.5f;

		if (nCntSep == 0)
		{// 一度だけ
			// 法線方向の速度
			D3DXVECTOR2 velRel = D3DXVECTOR2(moveColl.x - moveHit.x, moveColl.z - moveHit.z);
			float fVsep = D3DXVec2Dot(&velRel, &sep);

			if (fVsep < 0.0f)
			{// 近づいているときだけ
				// 法線成分を交換
				float fImpulse = -(1.0f + BALL_COR) * fVsep * 0.5f;
				moveColl.x += sep.x * fImpulse;
				moveColl.z += sep.y * fImpulse;
				moveHit.x -= sep.x * fImpulse;
				moveHit.z -= sep.y * fImpulse;

				// 反射状態にする
				pColl->SetState(CBall::STATE_REFLECT);
				pHit->SetState(CBall::STATE_REFLECT);
			}

			// 更新された向き
			D3DXVECTOR3 rotColl = D3DXVECTOR3(0.0f, atan2f(moveColl.x, moveColl.z) + D3DX_PI, 0.0f);
			D3DXVECTOR3 rotHit = D3DXVECTOR3(0.0f, atan2f(moveHit.x, moveHit.z) + D3DX_PI, 0.0f);

			// 回転量を計算
			float fSpeedColl = sqrtf(moveColl.x * moveColl.x + moveColl.z * moveColl.z);
			float fSpeedHit = sqrtf(moveHit.x * moveHit.x + moveHit.z * moveHit.z);
			float fValueRotColl = fSpeedColl / fRadiusColl;
			float fValueRotHit = fSpeedHit / fRadiusHit;

			// 向きを設定
			if (fSpeedColl > 0.0f)
			{// 移動量があるとき
				pColl->SetRotation(rotColl);
				pColl->SetRotDest(rotColl);
			}

			if (fSpeedHit > 0.0f)
			{// 移動量があるとき
				pHit->SetRotation(rotHit);
				pHit->SetRotDest(rotHit);
			}

			// 移動量を設定
			pColl->SetMove(moveColl);
			pHit->SetMove(moveHit);

			// 上限
			if (fValueRotColl > 1.0f)
			{// クランプ
				fValueRotColl = 1.0f;
			}

			if (fValueRotHit > 1.0f)
			{// クランプ
				fValueRotHit = 1.0f;
			}

			// 回転量を設定
			pColl->SetValueRot(fValueRotColl);
			pHit->SetValueRot(fValueRotHit);
		}

		// 位置を設定
		pColl->SetPosition(posColl);
		pHit->SetPosition(posHit);

		bOverlap = true;
	}

	return bOverlap;
}

//========================================================================
// 画面に映っている数を求める
//========================================================================
int CBallManager::GetBallNum(void)
{
	int nNumBall = 0;

	for (int nCntBall = 0; nCntBall < m_nNumBall; nCntBall++)
	{
		if (m_vpBall.at(nCntBall)->GetUpdate() == true)
		{// カメラに映っている
			nNumBall++;
		}
	}

	return nNumBall;
}