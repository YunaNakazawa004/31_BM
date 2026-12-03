//========================================================================
// 
// 鳥 [ bird.cpp ]
// Author : Nakazawa Yuna
// 
//========================================================================
#include "bird.h"

#include "renderer.h"
#include "manager.h"
#include "debugproc.h"
#include "input.h"
#include "sound.h"
#include "texture.h"

#include "camera.h"
#include "model.h"
#include "bone.h"
#include "motion.h"

#include "effect3D.h"
#include "particle3D.h"
#include "object3D.h"
#include "shadowSt.h"
#include "light.h"

#include <iostream>
#include <fstream>
#include <string>

//************************************************************************
// マクロ定義
//************************************************************************
#define BONE_INFO		(2)			// ボーンの追加情報

//========================================================================
// 鳥クラスの生成処理
//========================================================================
CBird* CBird::Create(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot)
{
#ifndef LIST
	if (CObject::GetNumAll() >= MAX_OBJECT)
	{// 最大数のオブジェクトが存在する
		OutputDebugStringA("! ! ! オブジェクトの最大数に達しています ! ! !\n");

		return NULL;
	}
#endif

	CBird* pBird = NULL;

	if (pBird == NULL)
	{// NULLチェック
		// 鳥の生成
		pBird = new CBird;
	}

	if (pBird != NULL)
	{// NULLチェック
		// 初期化処理
		if (FAILED(pBird->Init(pos, rot)))
		{// もし失敗した場合
			OutputDebugStringA("! ! ! 鳥の初期化に失敗しました ! ! !\n");

			return NULL;
		}

		// 種類を設定
		pBird->SetType(TYPE_WIND);

		return pBird;
	}

	OutputDebugStringA("! ! ! 鳥の生成に失敗しました ! ! !\n");

	return NULL;
}

//========================================================================
// 鳥クラスのコンストラクタ
//========================================================================
CBird::CBird(const int nPriority) :CObject(nPriority)
{
	// 鳥クラスの値をクリア
	m_pVtxBuff = nullptr;
	m_pIdxBuff = nullptr;
	m_vpBone.clear();
	m_pPosOff = nullptr;
	m_pIdxRef = nullptr;
	m_pWeightValue = nullptr;
	m_nNumBone = 0;
	m_nNumVtx = 0;
	m_nNumIdx = 0;
	m_pMotion = nullptr;
	m_pos = DEFAULT_VECTOR3;
	m_posOld = DEFAULT_VECTOR3;
	m_move = DEFAULT_VECTOR3;
	m_rot = DEFAULT_VECTOR3;
	m_rotDest = DEFAULT_VECTOR3;
	m_scale = DEFAULT_VECTOR3;
	m_block = DEFAULT_VECTOR2;
	m_col = COLOR_WHITE;
	m_fRadius = 0.0f;
	m_fHeight = 0.0f;
	m_vpShadow.clear();
	m_nNumShadow = 0;
	m_state = STATE_NONE;
	m_nCounterState = 0;
	m_bDisp = true;
}

//========================================================================
// 鳥クラスのデストラクタ
//========================================================================
CBird::~CBird()
{
}

//========================================================================
// 鳥クラスの初期化処理(オーバーロード)
//========================================================================
HRESULT CBird::Init(const D3DXVECTOR3 pos, const D3DXVECTOR3 rot)
{
	CRenderer* pRenderer = CManager::GetRenderer();				// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();			// デバイスへのポインタ

	// 鳥の情報の初期化
	m_pos = pos;
	m_posOld = pos;
	m_rot = rot;
	m_rotDest = rot;
	m_scale = D3DXVECTOR3(1.0f, 1.0f, 1.0f);
	m_col = D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f);
	m_state = STATE_APPEAR;

	// モーションを生成/初期化
	if (m_pMotion == NULL)
	{// NULLチェック
		m_pMotion = CMotion::Create();
	}

	// 鳥を設定
	if (FAILED(SetBone("data\\bird.txt")))
	{// もし失敗したら
		OutputDebugStringA("! ! ! 鳥の設定に失敗しました ! ! !\n");

		return E_FAIL;
	}

	// モーションに必要なボーンの設定
	m_pMotion->SetPart((CPart**)&m_vpBone.at(0), m_nNumBone);

	// 初期モーションの設定
	m_pMotion->Set(MOTIONTYPE_NEUTRAL, false, 0);

	return S_OK;
}

//========================================================================
// 鳥クラスの終了処理
//========================================================================
void CBird::Uninit(void)
{
	// ボーンの破棄
	for (int nCntBone = 0; nCntBone < m_nNumBone; nCntBone++)
	{
		if (m_vpBone.at(nCntBone) != nullptr)
		{// NULLチェック
			// 終了処理
			m_vpBone.at(nCntBone)->Uninit();

			delete m_vpBone.at(nCntBone);
			m_vpBone.at(nCntBone) = nullptr;
		}
	}

	// オフセット位置の破棄
	if (m_pPosOff != nullptr)
	{// NULLチェック
		delete[] m_pPosOff;
		m_pPosOff = nullptr;
	}

	// ボーン番号の破棄
	if (m_pIdxRef != nullptr)
	{// NULLチェック
		delete[] m_pIdxRef;
		m_pIdxRef = nullptr;
	}

	// ウェイトの破棄
	if (m_pWeightValue != nullptr)
	{// NULLチェック
		delete[] m_pWeightValue;
		m_pWeightValue = nullptr;
	}

	// モーションの破棄
	if (m_pMotion != nullptr)
	{// NULLチェック
		// 終了処理
		m_pMotion->Uninit();

		delete m_pMotion;
		m_pMotion = nullptr;
	}

	// 影の破棄
	for (int nCntShadow = 0; nCntShadow < m_nNumShadow; nCntShadow++)
	{
		if (m_vpShadow.at(nCntShadow) != nullptr)
		{// NULLチェック
			delete m_vpShadow.at(nCntShadow);
			m_vpShadow.at(nCntShadow) = nullptr;
		}
	}

	// 頂点バッファの破棄
	if (m_pVtxBuff != nullptr)
	{
		m_pVtxBuff->Release();
		m_pVtxBuff = nullptr;
	}

	// インデックスバッファの破棄
	if (m_pIdxBuff != nullptr)
	{
		m_pIdxBuff->Release();
		m_pIdxBuff = nullptr;
	}

	// 自分自身を破棄
	CObject::Release();
}

//========================================================================
// 鳥クラスの更新処理
//========================================================================
void CBird::Update(void)
{
	CInputKeyboard* pInputKeyboard = CManager::GetInputKeyboard();		// キーボード入力の取得

	if (pInputKeyboard->GetPress(DIK_W))
	{
		m_pos.z += 5.0f;
	}
	else if (pInputKeyboard->GetPress(DIK_S))
	{
		m_pos.z += -5.0f;
	}

	if (pInputKeyboard->GetPress(DIK_A))
	{
		m_pos.x += -5.0f;
	}
	else if (pInputKeyboard->GetPress(DIK_D))
	{
		m_pos.x += 5.0f;
	}

	// モーションの更新処理
	m_pMotion->Update();

	for (int nCntShadow = 0; nCntShadow < m_nNumShadow; nCntShadow++)
	{
		// 影の位置設定
		m_vpShadow.at(nCntShadow)->pShadow->SetPosition(m_pos);
		m_vpShadow.at(nCntShadow)->pShadow->SetRotation(m_rot);
		m_vpShadow.at(nCntShadow)->pShadow->SetColor(COLOR_WHITE_ALPHA);
	}
}

//========================================================================
// 鳥クラスの描画処理
//========================================================================
void CBird::Draw(void)
{
	if (m_bDisp == false)
	{// 表示しない場合
		return;
	}

	// ローカル変数宣言
	CRenderer* pRenderer = CManager::GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ
	CTexture* pTexture = CManager::GetTexture();			// テクスチャへのポインタ
	D3DXMATRIX mtxRot, mtxTrans, mtxScale, mtxBone;			// 計算用マトリックス
	VERTEX_3D* pVtx;

	// ワールドマトリックスの初期化
	D3DXMatrixIdentity(&m_mtxWorld);

	// スケールを反映
	D3DXMatrixScaling(&mtxScale, m_scale.x, m_scale.y, m_scale.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxScale);

	// 向きを反映
	D3DXMatrixRotationYawPitchRoll(&mtxRot, m_rot.y, m_rot.x, m_rot.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxRot);

	// 位置を反映
	D3DXMatrixTranslation(&mtxTrans, m_pos.x, m_pos.y, m_pos.z);
	D3DXMatrixMultiply(&m_mtxWorld, &m_mtxWorld, &mtxTrans);

	D3DXVECTOR3* pPosCorrect = new D3DXVECTOR3[m_nNumVtx];

	// 初期化
	for (int nCntVtx = 0; nCntVtx < m_nNumVtx; nCntVtx++)
	{
		pPosCorrect[nCntVtx] = DEFAULT_VECTOR3;
	}

	for (int nCntBone = 0; nCntBone < m_nNumBone; nCntBone++)
	{
		// ボーンの描画（マトリックスの計算）
		m_vpBone.at(nCntBone)->Draw();

		// ボーンのマトリックスを取得
		mtxBone = m_vpBone.at(nCntBone)->GetMtxWorld();

		// 全頂点データの算出
		for (int nCntVtx = 0; nCntVtx < m_nNumVtx; nCntVtx++)
		{
			if (m_pIdxRef[(0 * m_nNumVtx) + nCntVtx] != nCntBone && m_pIdxRef[(1 * m_nNumVtx) + nCntVtx] != nCntBone)
			{// 全く影響しない頂点は飛ばす
				continue;
			}

			// 計算した位置
			D3DXVECTOR3 pos = DEFAULT_VECTOR3;
			D3DXVECTOR3 posAdd = DEFAULT_VECTOR3;

			// 頂点座標に変換
			D3DXVec3TransformCoord(&pos, &m_pPosOff[(nCntBone * m_nNumVtx) + nCntVtx], &mtxBone);

			// 頂点データの合計値を算出
			if (m_pIdxRef[(0 * m_nNumVtx) + nCntVtx] == nCntBone)
			{// 1つ目のボーン番号
				posAdd += pos * m_pWeightValue[(0 * m_nNumVtx) + nCntVtx];
				pPosCorrect[nCntVtx] += pos * m_pWeightValue[(0 * m_nNumVtx) + nCntVtx];
			}
			else if (m_pIdxRef[1 * m_nNumVtx + nCntVtx] == nCntBone)
			{// 2つ目のボーン番号
				posAdd += pos * m_pWeightValue[(1 * m_nNumVtx) + nCntVtx];
				pPosCorrect[nCntVtx] += pos * m_pWeightValue[(1 * m_nNumVtx) + nCntVtx];
			}
		}
	}

	// 頂点バッファをロックし、頂点情報へのポインタを取得
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	// 頂点座標を設定
	for (int nCntVtx = 0; nCntVtx < m_nNumVtx; nCntVtx++)
	{
		pVtx[nCntVtx].pos = pPosCorrect[nCntVtx];
	}

	if (pPosCorrect != nullptr)
	{// NULLチェック
		delete[] pPosCorrect;
		pPosCorrect = nullptr;
	}

	// 頂点バッファをアンロックする
	m_pVtxBuff->Unlock();

	// ワールドマトリックスの設定
	pDevice->SetTransform(D3DTS_WORLD, &m_mtxWorld);

	// 頂点バッファをデータストリームに設定
	pDevice->SetStreamSource(0, m_pVtxBuff, 0, sizeof(VERTEX_3D));

	// インデックスバッファをデータストリームに設定
	pDevice->SetIndices(m_pIdxBuff);

	// 頂点フォーマットの設定
	pDevice->SetFVF(FVF_VERTEX_3D);

	// テクスチャの設定
	pDevice->SetTexture(0, nullptr);

	// ポリゴンの描画
	pDevice->DrawIndexedPrimitive(D3DPT_TRIANGLESTRIP, 0, 0, m_nNumVtx, 0,
		m_nNumIdx - 2);

	// 影の更新
	UpdateShadow();
}

//========================================================================
// 位置設定
//========================================================================
void CBird::SetPosition(const D3DXVECTOR3 pos)
{
	// 位置を変更
	m_pos = pos;
}

//========================================================================
// スケール設定
//========================================================================
void CBird::SetScale(const D3DXVECTOR3 scale)
{
	// スケールを変更
	m_scale = scale;
}

//========================================================================
// 角度設定
//========================================================================
void CBird::SetRotation(const D3DXVECTOR3 rot)
{
	// 向きを変更
	m_rot = rot;
	m_rotDest = rot;

	// X向きを調整
	CorrectAngle(&m_rot.x, m_rot.x);

	// Y向きを調整
	CorrectAngle(&m_rot.y, m_rot.y);

	// Z向きを調整
	CorrectAngle(&m_rot.z, m_rot.z);
}

//========================================================================
// 頂点カラー設定
//========================================================================
void CBird::SetColor(const D3DXCOLOR col)
{
	// 色を変更
	m_col = col;
}

//========================================================================
// 影の更新
//========================================================================
void CBird::UpdateShadow(void)
{
	CRenderer* pRenderer = CManager::GetRenderer();			// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();		// デバイスへのポインタ
	CLight* pLight = CManager::GetLight();					// ライトの取得
	D3DLIGHT9 light;				// ライト情報
	D3DXVECTOR3 vecLight;			// ライトのベクトル
	D3DXVECTOR3 rotShadow;			// 影の向き

	// ライトの位置を設定
	pDevice->GetLight(0, &light);
	vecLight.x = light.Direction.x;
	vecLight.y = light.Direction.y;
	vecLight.z = light.Direction.z;
	D3DXVec3Normalize(&vecLight, &vecLight);

	// 自分の向きを合成
	rotShadow.x = pLight->GetRotV();
	rotShadow.y = pLight->GetRotH() - m_rot.y;
	rotShadow.z = 0.0f;

	// ライトの向きを補正
	vecLight.x = sinf(rotShadow.y) * sinf((D3DX_PI * 0.5f) - rotShadow.x);
	vecLight.y = cosf((D3DX_PI * 0.5f) - rotShadow.x);
	vecLight.z = cosf(rotShadow.y) * sinf((D3DX_PI * 0.5f) - rotShadow.x);
	D3DXVec3Normalize(&vecLight, &vecLight);		// ベクトルを正規化する

	VERTEX_3D* pVtx;					// 頂点情報へのポインタ

	// 頂点バッファをロックし、頂点情報へのポインタを取得
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	for (int nCntShadow = 0; nCntShadow < m_nNumShadow; nCntShadow++)
	{
		for (int nCntShadowVtx = 0; nCntShadowVtx < m_vpShadow.at(nCntShadow)->pShadow->GetVtxNum(); nCntShadowVtx++)
		{
			int nIdx = m_vpShadow.at(nCntShadow)->vnShadowVtx.at(nCntShadowVtx % m_vpShadow.at(nCntShadow)->nNumShadowVtx);

			if (nIdx < 0 || nIdx >= m_nNumVtx)
			{// 範囲外の数値
				continue;
			}

			if (m_vpShadow.at(nCntShadow)->pShadow != nullptr)
			{// NULLチェック
				D3DXVECTOR3 pos = pVtx[nIdx].pos;

				if (nCntShadowVtx / m_vpShadow.at(nCntShadow)->nNumShadowVtx == 1)
				{// 下側の頂点の設定
					pos.x += vecLight.x * 1000.0f;
					pos.y += vecLight.y * 1000.0f;
					pos.z += vecLight.z * 1000.0f;
				}

				m_vpShadow.at(nCntShadow)->pShadow->SetVtxPos(nCntShadowVtx, pos);
			}
		}
	}

	// 頂点バッファをアンロックする
	m_pVtxBuff->Unlock();
}

//========================================================================
// 法線を設定
//========================================================================
void CBird::SetNor(void)
{
	VERTEX_3D* pVtx;					// 頂点情報へのポインタ
	D3DXVECTOR3 nor, nor1, nor2, nor3, nor4, nor5, nor6, vec1, vec2;

	// 頂点バッファをロックし、頂点情報へのポインタを取得
	m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

	// 法線の設定
	for (int nCntY = 0; nCntY < (int)m_block.y + 1; nCntY++)
	{
		for (int nCntX = 0; nCntX < (int)m_block.x + 1; nCntX++)
		{
			// 頂点番号
			int nVtx = nCntX + (nCntY * ((int)m_block.x + 1));

			D3DXVECTOR3 vec1, vec2;
			D3DXVECTOR3 nor, norA, norB, norC, norD, norE, norF;

			nor = D3DXVECTOR3(0.0f, 1.0f, 0.0f);

			// 法線の設定
			if ((nCntY == 0 && nCntX == (int)m_block.x))
			{// 法線ひとつ(右上)(▽)
				vec1 = pVtx[nVtx + ((int)m_block.x + 1)].pos - pVtx[nVtx].pos;
				vec2 = pVtx[nVtx - 1].pos - pVtx[nVtx].pos;

				// 外積
				D3DXVec3Cross(&nor, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&nor, &nor);
			}
			else if (nCntY == (int)m_block.y && nCntX == 0)
			{// 法線ひとつ(左下)(△)
				vec1 = pVtx[nVtx - ((int)m_block.x + 1)].pos - pVtx[nVtx].pos;
				vec2 = pVtx[nVtx + 1].pos - pVtx[nVtx].pos;

				// 外積
				D3DXVec3Cross(&nor, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&nor, &nor);
			}
			else if (nCntY == 0 && nCntX == 0)
			{// 法線ふたつ(左上)
				// (△)
				int nMainVtx = nVtx + ((int)m_block.x + 1);		// 真下の頂点に主頂点を設定

				vec1 = pVtx[nMainVtx - ((int)m_block.x + 1)].pos - pVtx[nMainVtx].pos;
				vec2 = pVtx[nMainVtx + 1].pos - pVtx[nMainVtx].pos;

				// 外積
				D3DXVec3Cross(&norA, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norA, &norA);

				// (▽)
				nMainVtx = nVtx + 1;							// 真右の頂点に主頂点を設定

				vec1 = pVtx[nMainVtx + ((int)m_block.x + 1)].pos - pVtx[nMainVtx].pos;
				vec2 = pVtx[nMainVtx - 1].pos - pVtx[nMainVtx].pos;

				// 外積
				D3DXVec3Cross(&norB, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norB, &norB);

				nor = (norA + norB) / 2.0f;		// 最終的な法線方向
			}
			else if (nCntY == (int)m_block.y && nCntX == (int)m_block.x)
			{// 法線ふたつ(右下)
				// (△)
				int nMainVtx = nVtx - 1;						// 真左の頂点に主頂点を設定

				vec1 = pVtx[nMainVtx - ((int)m_block.x + 1)].pos - pVtx[nMainVtx].pos;
				vec2 = pVtx[nMainVtx + 1].pos - pVtx[nMainVtx].pos;

				// 外積
				D3DXVec3Cross(&norA, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norA, &norA);

				// (▽)
				nMainVtx = nVtx - ((int)m_block.x + 1);			// 真上の頂点に主頂点を設定

				vec1 = pVtx[nMainVtx + ((int)m_block.x + 1)].pos - pVtx[nMainVtx].pos;
				vec2 = pVtx[nMainVtx - 1].pos - pVtx[nMainVtx].pos;

				// 外積
				D3DXVec3Cross(&norB, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norB, &norB);

				nor = (norA + norB) / 2.0f;		// 最終的な法線方向
			}
			else if (nCntY == 0)
			{// 法線みっつ(上の辺)
				// (▽)
				vec1 = pVtx[nVtx + ((int)m_block.x + 1)].pos - pVtx[nVtx].pos;
				vec2 = pVtx[nVtx - 1].pos - pVtx[nVtx].pos;

				// 外積
				D3DXVec3Cross(&norA, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norA, &norA);

				// (△)
				int nMainVtx = nVtx + ((int)m_block.x + 1);		// 真下の頂点に主頂点を設定

				vec1 = pVtx[nMainVtx - ((int)m_block.x + 1)].pos - pVtx[nMainVtx].pos;
				vec2 = pVtx[nMainVtx + 1].pos - pVtx[nMainVtx].pos;

				// 外積
				D3DXVec3Cross(&norB, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norB, &norB);

				// (▽)
				nMainVtx = nVtx + 1;							// 真右の頂点に主頂点を設定

				vec1 = pVtx[nMainVtx + ((int)m_block.x + 1)].pos - pVtx[nMainVtx].pos;
				vec2 = pVtx[nMainVtx - 1].pos - pVtx[nMainVtx].pos;

				// 外積
				D3DXVec3Cross(&norC, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norC, &norC);

				nor = (norA + norB + norC) / 3.0f;		// 最終的な法線方向
			}
			else if (nCntY == (int)m_block.y)
			{// 法線みっつ(下の辺)
				// (△)
				vec1 = pVtx[nVtx - ((int)m_block.x + 1)].pos - pVtx[nVtx].pos;
				vec2 = pVtx[nVtx + 1].pos - pVtx[nVtx].pos;

				// 外積
				D3DXVec3Cross(&norA, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norA, &norA);

				// (△)
				int nMainVtx = nVtx - 1;						// 真左の頂点に主頂点を設定

				vec1 = pVtx[nMainVtx - ((int)m_block.x + 1)].pos - pVtx[nMainVtx].pos;
				vec2 = pVtx[nMainVtx + 1].pos - pVtx[nMainVtx].pos;

				// 外積
				D3DXVec3Cross(&norB, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norB, &norB);

				// (▽)
				nMainVtx = nVtx - ((int)m_block.x + 1);			// 真上の頂点に主頂点を設定

				vec1 = pVtx[nMainVtx + ((int)m_block.x + 1)].pos - pVtx[nMainVtx].pos;
				vec2 = pVtx[nMainVtx - 1].pos - pVtx[nMainVtx].pos;

				// 外積
				D3DXVec3Cross(&norC, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norC, &norC);

				nor = (norA + norB + norC) / 3.0f;		// 最終的な法線方向
			}
			else if (nCntX == 0)
			{// 法線みっつ(左の辺)
				// (△)
				vec1 = pVtx[nVtx - ((int)m_block.x + 1)].pos - pVtx[nVtx].pos;
				vec2 = pVtx[nVtx + 1].pos - pVtx[nVtx].pos;

				// 外積
				D3DXVec3Cross(&norA, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norA, &norA);

				// (△)
				int nMainVtx = nVtx + ((int)m_block.x + 1);		// 真下の頂点に主頂点を設定

				vec1 = pVtx[nMainVtx - ((int)m_block.x + 1)].pos - pVtx[nMainVtx].pos;
				vec2 = pVtx[nMainVtx + 1].pos - pVtx[nMainVtx].pos;

				// 外積
				D3DXVec3Cross(&norB, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norB, &norB);

				// (▽)
				nMainVtx = nVtx + 1;							// 真右の頂点に主頂点を設定

				vec1 = pVtx[nMainVtx + ((int)m_block.x + 1)].pos - pVtx[nMainVtx].pos;
				vec2 = pVtx[nMainVtx - 1].pos - pVtx[nMainVtx].pos;

				// 外積
				D3DXVec3Cross(&norC, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norC, &norC);

				nor = (norA + norB + norC) / 3.0f;		// 最終的な法線方向
			}
			else if (nCntX == (int)m_block.x)
			{// 法線みっつ(右の辺)
				// (▽)
				vec1 = pVtx[nVtx + ((int)m_block.x + 1)].pos - pVtx[nVtx].pos;
				vec2 = pVtx[nVtx - 1].pos - pVtx[nVtx].pos;

				// 外積
				D3DXVec3Cross(&norA, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norA, &norA);

				// (△)
				int nMainVtx = nVtx - 1;						// 真左の頂点に主頂点を設定

				vec1 = pVtx[nMainVtx - ((int)m_block.x + 1)].pos - pVtx[nMainVtx].pos;
				vec2 = pVtx[nMainVtx + 1].pos - pVtx[nMainVtx].pos;

				// 外積
				D3DXVec3Cross(&norB, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norB, &norB);

				// (▽)
				nMainVtx = nVtx - ((int)m_block.x + 1);			// 真上の頂点に主頂点を設定

				vec1 = pVtx[nMainVtx + ((int)m_block.x + 1)].pos - pVtx[nMainVtx].pos;
				vec2 = pVtx[nMainVtx - 1].pos - pVtx[nMainVtx].pos;

				// 外積
				D3DXVec3Cross(&norC, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norC, &norC);

				nor = (norA + norB + norC) / 3.0f;		// 最終的な法線方向
			}
			else
			{// 中心部
				// (右上△)
				vec1 = pVtx[nVtx - ((int)m_block.x + 1)].pos - pVtx[nVtx].pos;
				vec2 = pVtx[nVtx + 1].pos - pVtx[nVtx].pos;

				// 外積
				D3DXVec3Cross(&norA, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norA, &norA);

				// (左下▽)
				vec1 = pVtx[nVtx + ((int)m_block.x + 1)].pos - pVtx[nVtx].pos;
				vec2 = pVtx[nVtx - 1].pos - pVtx[nVtx].pos;

				// 外積
				D3DXVec3Cross(&norB, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norB, &norB);

				// (左上△)
				int nMainVtx = nVtx - 1;						// 真左の頂点に主頂点を設定

				vec1 = pVtx[nMainVtx - ((int)m_block.x + 1)].pos - pVtx[nMainVtx].pos;
				vec2 = pVtx[nMainVtx + 1].pos - pVtx[nMainVtx].pos;

				// 外積
				D3DXVec3Cross(&norC, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norC, &norC);

				// (左上▽)
				nMainVtx = nVtx - ((int)m_block.x + 1);			// 真上の頂点に主頂点を設定

				vec1 = pVtx[nMainVtx + ((int)m_block.x + 1)].pos - pVtx[nMainVtx].pos;
				vec2 = pVtx[nMainVtx - 1].pos - pVtx[nMainVtx].pos;

				// 外積
				D3DXVec3Cross(&norD, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norD, &norD);

				// (右下△)
				nMainVtx = nVtx + ((int)m_block.x + 1);		// 真下の頂点に主頂点を設定

				vec1 = pVtx[nMainVtx - ((int)m_block.x + 1)].pos - pVtx[nMainVtx].pos;
				vec2 = pVtx[nMainVtx + 1].pos - pVtx[nMainVtx].pos;

				// 外積
				D3DXVec3Cross(&norE, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norE, &norE);

				// (右下▽)
				nMainVtx = nVtx + 1;							// 真右の頂点に主頂点を設定

				vec1 = pVtx[nMainVtx + ((int)m_block.x + 1)].pos - pVtx[nMainVtx].pos;
				vec2 = pVtx[nMainVtx - 1].pos - pVtx[nMainVtx].pos;

				// 外積
				D3DXVec3Cross(&norF, &vec1, &vec2);

				// 正規化
				D3DXVec3Normalize(&norF, &norF);

				nor = (norA + norB + norC + norD + norE + norF) / 6.0f;		// 最終的な法線方向
			}

			pVtx[nVtx].nor = nor;
		}
	}

	// 頂点バッファをアンロックする
	m_pVtxBuff->Unlock();
}

//========================================================================
// 外部ファイルからボーンデータを読み込む
//========================================================================
HRESULT CBird::SetBone(const char* pFilename)
{
	// ローカル変数宣言
	CRenderer* pRenderer = CManager::GetRenderer();				// レンダラーへのポインタ
	LPDIRECT3DDEVICE9 pDevice = pRenderer->GetDevice();			// デバイスへのポインタ
	VERTEX_3D* pVtx;
	DWORD* pIdx;
	std::string filename = pFilename;	// 読み込むファイル名
	std::fstream file(filename);		// ファイル
	std::string line = {};				// テキストを読み込む

	// テクスチャ読み込み用の変数
	int nNumTexture = 0;				// テクスチャ総数
	int nCntTexture = 0;				// 
	std::string TextureName = {};		// テクスチャの名前

	// ボーンセット用の変数
	int nNumBone = 0;					// 読み込むボーン数
	int nIdxParent = -1;				// 親のボーン番号
	D3DXVECTOR3 pos = DEFAULT_VECTOR3;	// 位置
	D3DXVECTOR3 rot = DEFAULT_VECTOR3;	// 向き

	// 頂点設定用の変数
	int nNumVtx = 0;						// 頂点の数
	D3DXVECTOR2 block = DEFAULT_VECTOR2;	// 分割数
	int nNumIdx = 0;						// インデックスの数
	D3DXVECTOR3 posVtx = DEFAULT_VECTOR3;	// 位置
	int nBoneRef[2] = {};					// 影響を受けるボーン番号
	float fWeightValue[2] = {};				// ボーンごとのウェイト
	D3DXVECTOR2 texVtx = DEFAULT_VECTOR2;	// テクスチャ座標
	int nNumShadow = 0;						// 影の数
	int nNumShadowVtx = 0;					// 影の頂点の数
	int nShadowIdx = -1;					// 影の頂点番号

	// モーションセット用の変数
	CMotion::INFO info = {};	// モーション情報
	int nLoop = 0;				// ループするかどうか
	int nNumKey = 0;			// キーの総数
	int nFrame = 0;				// 再生フレーム数
	int nCntMotion = 0;			// モーション番号
	CMotion::KEY key = {};		// キー要素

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

			if (line.find("NUM_TEXTURE") != std::string::npos)
			{// テクスチャ数
				file >> line;				// =
				file >> nNumTexture;		// 数字

				continue;
			}

			if (line.find("TEXTURE_FILENAME") != std::string::npos && nCntTexture < nNumTexture)
			{// テクスチャの名前
				file >> line;				// =
				file >> TextureName;		// テクスチャの名前

				nCntTexture++;		// 読み込んだテクスチャ数をカウントアップ

				continue;
			}

			if (line.find("NUM_BONE") != std::string::npos)
			{// モデル数
				file >> line;				// =
				file >> nNumBone;		// 数字

				m_nNumBone = nNumBone;

				continue;
			}

			if (line.find("BONESET") != std::string::npos)
			{// キャラクターの設定
				file >> line;				// 次の情報

				if (line.find("RADIUS") != std::string::npos)
				{// キャラクターの半径
					file >> line;				// =
					file >> m_fRadius;			// 半径

					file >> line;				// 次の文字列

					if (line.find("#") != std::string::npos)
					{// コメント
						std::getline(file, line);

						// 次の文字列を読み込む
						file >> line;			// 次の文字列
					}
				}

				if (line.find("HEIGHT") != std::string::npos)
				{// キャラクターの高さ
					file >> line;				// =
					file >> m_fHeight;			// 高さ

					file >> line;				// 次の文字列

					if (line.find("#") != std::string::npos)
					{// コメント
						std::getline(file, line);

						// 次の文字列を読み込む
						file >> line;			// 次の文字列
					}
				}

				// ボーン読み込み
				for (int nCntBone = 0; nCntBone < nNumBone; nCntBone++)
				{
					if (line.find("BONE") != std::string::npos)
					{// BONE
						file >> line;				// ボーン設定
					}

					if (line.find("PARENT") != std::string::npos)
					{// 親のボーン番号
						file >> line;				// =
						file >> nIdxParent;			// 親のボーン番号

						file >> line;				// 次の文字列

						if (line.find("#") != std::string::npos)
						{// コメント
							std::getline(file, line);

							// 次の文字列を読み込む
							file >> line;			// 次の文字列
						}
					}

					if (line.find("POS") != std::string::npos)
					{// ボーンの位置(オフセット)
						file >> line;				// =
						file >> pos.x;				// 位置(オフセット)x
						file >> pos.y;				// 位置(オフセット)y
						file >> pos.z;				// 位置(オフセット)y

						file >> line;				// 次の文字列

						if (line.find("#") != std::string::npos)
						{// コメント
							std::getline(file, line);

							// 次の文字列を読み込む
							file >> line;			// 次の文字列
						}
					}

					if (line.find("ROT") != std::string::npos)
					{// ボーンの向き
						file >> line;				// =
						file >> rot.x;				// 向き(オフセット)x
						file >> rot.y;				// 向き(オフセット)y
						file >> rot.z;				// 向き(オフセット)y

						file >> line;				// 次の文字列

						if (line.find("#") != std::string::npos)
						{// コメント
							std::getline(file, line);

							// 次の文字列を読み込む
							file >> line;			// 次の文字列
						}
					}

					if (line.find("END_BONE") != std::string::npos)
					{// END_BONE
						file >> line;				// 次の文字列
					}

					// ボーンを生成
					m_vpBone.push_back(CBone::Create(pos, rot));

					// 親の設定
					if (m_vpBone.at(nCntBone) != nullptr)
					{// NULLチェック
						if (nIdxParent < 0 || nIdxParent >= nNumBone)
						{// 親がいない場合
							m_vpBone.at(nCntBone)->SetParent(nullptr);
						}
						else
						{// 親がいる場合
							m_vpBone.at(nCntBone)->SetParent(m_vpBone.at(nIdxParent));
						}
					}
				}

				continue;
			}

			if (line.find("VERTEXSET") != std::string::npos)
			{// 頂点設定
				file >> line;				// 次の情報

				if (line.find("NUM_VERTEX") != std::string::npos)
				{// 頂点数
					file >> line;				// =
					file >> nNumVtx;			// 数字

					m_nNumVtx = nNumVtx;

					// 頂点に関連する情報を生成
					m_pPosOff = new D3DXVECTOR3[m_nNumBone * m_nNumVtx];
					m_pIdxRef = new int[BONE_INFO * m_nNumVtx];
					m_pWeightValue = new float[BONE_INFO * m_nNumVtx];

					if (m_pVtxBuff == nullptr)
					{// NULLチェック
						// 頂点バッファを生成
						if (FAILED(pDevice->CreateVertexBuffer(sizeof(VERTEX_3D) * nNumVtx,
							D3DUSAGE_WRITEONLY,
							FVF_VERTEX_3D,
							D3DPOOL_MANAGED,
							&m_pVtxBuff,
							nullptr)))
						{// もし失敗したら
							OutputDebugStringA("! ! ! 頂点バッファの生成に失敗しました ! ! !\n");

							continue;
						}
					}

					file >> line;				// 次の情報
				}

				if (line.find("BLOCK") != std::string::npos)
				{// 分割数
					file >> line;				// =
					file >> block.x;			// 分割数
					file >> block.y;			// 分割数

					m_block = block;

					file >> line;				// 次の情報
				}

				// 頂点バッファをロックし、頂点情報へのポインタを取得
				m_pVtxBuff->Lock(0, 0, (void**)&pVtx, 0);

				// 頂点情報読み込み
				for (int nCntVtx = 0; nCntVtx < nNumVtx; nCntVtx++)
				{
					if (line.find("VERTEX") != std::string::npos)
					{// VERTEX
						file >> line;				// 頂点情報

						if (line.find("#") != std::string::npos)
						{// コメント
							std::getline(file, line);

							// 次の文字列を読み込む
							file >> line;			// 次の文字列
						}
					}

					if (line.find("POS") != std::string::npos)
					{// 頂点の位置
						file >> line;				// =
						file >> pos.x;				// 頂点の位置x
						file >> pos.y;				// 頂点の位置y
						file >> pos.z;				// 頂点の位置y

						file >> line;				// 次の文字列

						if (line.find("#") != std::string::npos)
						{// コメント
							std::getline(file, line);

							// 次の文字列を読み込む
							file >> line;			// 次の文字列
						}
					}

					if (line.find("BONE_REF") != std::string::npos)
					{// 影響を受けるボーン番号
						file >> line;				// =
						file >> nBoneRef[0];		// 影響を受けるボーン番号
						file >> nBoneRef[1];		// 影響を受けるボーン番号

						file >> line;				// 次の文字列

						if (line.find("#") != std::string::npos)
						{// コメント
							std::getline(file, line);

							// 次の文字列を読み込む
							file >> line;			// 次の文字列
						}
					}

					if (line.find("WEIGHT_VALUE") != std::string::npos)
					{// ボーンごとのウェイト
						file >> line;				// =
						file >> fWeightValue[0];	// ボーンごとのウェイト
						file >> fWeightValue[1];	// ボーンごとのウェイト

						file >> line;				// 次の文字列

						if (line.find("#") != std::string::npos)
						{// コメント
							std::getline(file, line);

							// 次の文字列を読み込む
							file >> line;			// 次の文字列
						}
					}

					if (line.find("TEX") != std::string::npos)
					{// テクスチャ座標
						file >> line;				// =
						file >> texVtx.x;			// テクスチャ座標
						file >> texVtx.y;			// テクスチャ座標

						file >> line;				// 次の文字列

						if (line.find("#") != std::string::npos)
						{// コメント
							std::getline(file, line);

							// 次の文字列を読み込む
							file >> line;			// 次の文字列
						}
					}

					if (line.find("END_VERTEX") != std::string::npos)
					{// END_VERTEX
						file >> line;				// 次の文字列
					}

					// 頂点情報を設定
					pVtx[nCntVtx].pos = pos;
					pVtx[nCntVtx].nor = D3DXVECTOR3(0.0f, 0.0f, -1.0f);
					pVtx[nCntVtx].col = D3DXCOLOR(0.6f, 0.2f, 0.0f, 1.0f);
					pVtx[nCntVtx].tex = texVtx;

					// 各頂点の追加情報を設定
					for (int nCntBone = 0; nCntBone < nNumBone; nCntBone++)
					{
						D3DXMATRIX mtxBone, mtxWorld;

						m_vpBone.at(nCntBone)->Draw();
						mtxWorld = m_vpBone.at(nCntBone)->GetMtxWorld();

						D3DXMatrixInverse(&mtxBone, nullptr, &mtxWorld);
						D3DXVec3TransformCoord(&m_pPosOff[(nCntBone * m_nNumVtx) + nCntVtx], &pos, &mtxBone);
					}

					// 各頂点の追加情報を設定
					for (int nCntBone = 0; nCntBone < BONE_INFO; nCntBone++)
					{
						m_pIdxRef[(nCntBone * m_nNumVtx) + nCntVtx] = nBoneRef[nCntBone];
						m_pWeightValue[(nCntBone * m_nNumVtx) + nCntVtx] = fWeightValue[nCntBone];
					}
				}

				// 頂点バッファをアンロックする
				m_pVtxBuff->Unlock();

				// 法線を設定
				SetNor();

				continue;
			}

			if (line.find("INDEXSET") != std::string::npos)
			{// インデックス設定
				file >> line;				// 次の情報

				if (line.find("NUM_INDEX") != std::string::npos)
				{// 頂点数
					file >> line;				// =
					file >> nNumIdx;			// 数字

					m_nNumIdx = nNumIdx;

					if (m_pIdxBuff == nullptr)
					{// NULLチェック
						// インデックスバッファの生成
						if (FAILED(pDevice->CreateIndexBuffer(sizeof(DWORD) * m_nNumIdx,
							D3DUSAGE_WRITEONLY,
							D3DFMT_INDEX32,
							D3DPOOL_MANAGED,
							&m_pIdxBuff,
							NULL)))
						{
							OutputDebugStringA("! ! ! インデックスバッファの生成に失敗しました ! ! !\n");

							continue;
						}

					}

					file >> line;				// 次の情報
				}

				// インデックスバッファをロックし、頂点情報へのポインタを取得
				m_pIdxBuff->Lock(0, 0, (void**)&pIdx, 0);

				// インデックス情報読み込み
				for (int nCntIdx = 0; nCntIdx < nNumIdx; nCntIdx++)
				{
					if (line.find("INDEX") != std::string::npos)
					{// インデックス番号
						int nIdx = -1;

						file >> line;				// =
						file >> nIdx;				// インデックス番号

						pIdx[nCntIdx] = nIdx;

						file >> line;				// 次の文字列

						if (line.find("#") != std::string::npos)
						{// コメント
							std::getline(file, line);

							// 次の文字列を読み込む
							file >> line;			// 次の文字列
						}
					}
				}

				// インデックスバッファをアンロックする
				m_pIdxBuff->Unlock();

				continue;
			}

			if (line.find("SHADOWSET") != std::string::npos)
			{// 影設定
				file >> line;				// 次の情報

				if (line.find("NUM_SHADOW") != std::string::npos)
				{// 頂点数
					file >> line;				// =
					file >> nNumShadow;			// 影の数

					m_nNumShadow = nNumShadow;

					file >> line;				// 次の情報

					for (int nCntShadow = 0; nCntShadow < m_nNumShadow; nCntShadow++)
					{
						if (line.find("SHADOW") != std::string::npos)
						{// 影
							file >> line;				// 次の情報

							Shadow* pShadow = new Shadow;

							if (line.find("NUM_SHADOW_VTX") != std::string::npos)
							{// 頂点数
								file >> line;				// =
								file >> nNumShadowVtx;		// 数字

								pShadow->nNumShadowVtx = nNumShadowVtx;

								file >> line;				// 次の情報

								for (int nCntShadowIdx = 0; nCntShadowIdx < pShadow->nNumShadowVtx; nCntShadowIdx++)
								{
									file >> line;				// =
									file >> nShadowIdx;			// 影の頂点番号

									// 生成
									pShadow->vnShadowVtx.push_back(nShadowIdx);

									file >> line;				// 次の文字列
								}
							}

							if (line.find("END_SHADOW") != std::string::npos)
							{// 影終了
								m_vpShadow.push_back(pShadow);

								// 影を生成
								m_vpShadow.at(nCntShadow)->pShadow = CShadowSt::Create(DEFAULT_VECTOR3, 1);

								if (m_vpShadow.at(nCntShadow)->pShadow != nullptr)
								{// NULLチェック
									m_vpShadow.at(nCntShadow)->pShadow->CreateCylinder(pos,
										D3DXVECTOR2((float)m_vpShadow.at(nCntShadow)->nNumShadowVtx - 1.0f, 1.0f));
								}
							}
						}

						file >> line;				// 次の文字列
					}
				}

				continue;
			}

			if (line.find("MOTIONSET") != std::string::npos)
			{// モーションの設定
				file >> line;				// 次の文字列

				if (line.find("#") != std::string::npos)
				{// コメント
					std::getline(file, line);

					// 次の文字列を読み込む
					file >> line;			// 次の文字列
				}

				if (line.find("LOOP") != std::string::npos)
				{// ループするかどうか
					file >> line;				// =
					file >> nLoop;				// ループするかどうか

					// ループの真偽を代入
					if (nLoop == 0)
					{// false
						info.bLoop = false;
					}
					else if (nLoop == 1)
					{// true
						info.bLoop = true;
					}

					file >> line;				// 次の文字列

					if (line.find("#") != std::string::npos)
					{// コメント
						std::getline(file, line);

						// 次の文字列を読み込む
						file >> line;			// 次の文字列
					}
				}

				if (line.find("NUM_KEY") != std::string::npos)
				{// キーの総数
					file >> line;				// =
					file >> nNumKey;			// キーの総数

					// キーの総数を代入
					info.nNumKey = nNumKey;

					file >> line;				// 次の文字列

					if (line.find("#") != std::string::npos)
					{// コメント
						std::getline(file, line);

						// 次の文字列を読み込む
						file >> line;			// 次の文字列
					}
				}

				// キー読み込み
				for (int nCntKey = 0; nCntKey < nNumKey; nCntKey++)
				{
					if (line.find("KEYSET") != std::string::npos)
					{// KEYSET
						file >> line;				// 次の文字列

						if (line.find("#") != std::string::npos)
						{// コメント
							std::getline(file, line);

							// 次の文字列を読み込む
							file >> line;			// 次の文字列
						}
					}

					if (line.find("FRAME") != std::string::npos)
					{// 再生フレーム数
						file >> line;				// =
						file >> nFrame;				// 再生フレーム数

						info.aKeyInfo[nCntKey].nFrame = nFrame;

						file >> line;				// 次の文字列

						if (line.find("#") != std::string::npos)
						{// コメント
							std::getline(file, line);

							// 次の文字列を読み込む
							file >> line;			// 次の文字列
						}
					}

					// パーツごとに読み込み
					for (int nCntBoneKey = 0; nCntBoneKey < nNumBone; nCntBoneKey++)
					{
						if (line.find("KEY") != std::string::npos)
						{// KEY
							file >> line;				// 次の文字列

							if (line.find("#") != std::string::npos)
							{// コメント
								std::getline(file, line);

								// 次の文字列を読み込む
								file >> line;			// 次の文字列
							}
						}

						if (line.find("POS") != std::string::npos)
						{// パーツの位置(オフセット)
							file >> line;				// =
							file >> key.fPosX;			// 位置(オフセット)x
							file >> key.fPosY;			// 位置(オフセット)y
							file >> key.fPosZ;			// 位置(オフセット)y

							file >> line;				// 次の文字列

							if (line.find("#") != std::string::npos)
							{// コメント
								std::getline(file, line);

								// 次の文字列を読み込む
								file >> line;			// 次の文字列
							}
						}

						if (line.find("ROT") != std::string::npos)
						{// パーツの向き
							file >> line;				// =
							file >> key.fRotX;			// 向き(オフセット)x
							file >> key.fRotY;			// 向き(オフセット)y
							file >> key.fRotZ;			// 向き(オフセット)y

							file >> line;				// 次の文字列

							if (line.find("#") != std::string::npos)
							{// コメント
								std::getline(file, line);

								// 次の文字列を読み込む
								file >> line;			// 次の文字列
							}
						}

						if (line.find("END_KEY") != std::string::npos)
						{// END_KEY
							file >> line;				// 次の文字列
						}

						// モーション情報に代入
						info.aKeyInfo[nCntKey].aKey[nCntBoneKey] = key;
					}

					if (line.find("END_KEYSET") != std::string::npos)
					{// END_KEYSET
						file >> line;				// 次の文字列
					}
				}

				nCntMotion++;

				if (m_pMotion != nullptr)
				{// NULLチェック
					// モーション情報を設定
					m_pMotion->SetInfo(info);
				}

				continue;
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