#include "stdafx.h"
#include "GameObject.h"
#include "GraphicsPipeline.h"

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
inline float RandF(float fMin, float fMax)
{
	return(fMin + ((float)rand() / (float)RAND_MAX) * (fMax - fMin));
}

XMVECTOR RandomUnitVectorOnSphere()
{
	XMVECTOR xmvOne = XMVectorSet(1.0f, 1.0f, 1.0f, 1.0f);
	XMVECTOR xmvZero = XMVectorZero();

	while (true)
	{
		XMVECTOR v = XMVectorSet(RandF(-1.0f, 1.0f), RandF(-1.0f, 1.0f), RandF(-1.0f, 1.0f), 0.0f);
		if (!XMVector3Greater(XMVector3LengthSq(v), xmvOne)) return(XMVector3Normalize(v));
	}
}


CGameObject::~CGameObject(void)
{
	if (m_pMesh) m_pMesh->Release();
}

void CGameObject::SetPosition(float x, float y, float z)
{
	m_xmf4x4World._41 = x;
	m_xmf4x4World._42 = y;
	m_xmf4x4World._43 = z;
}

void CGameObject::SetPosition(XMFLOAT3& xmf3Position)
{
	m_xmf4x4World._41 = xmf3Position.x;
	m_xmf4x4World._42 = xmf3Position.y;
	m_xmf4x4World._43 = xmf3Position.z;
}

XMFLOAT3 CGameObject::GetPosition()		//월드변환행렬의 평행이동 좌표 => 결국 월드좌표계상 좌표라고 봐도 무방.
{
	return(XMFLOAT3(m_xmf4x4World._41, m_xmf4x4World._42, m_xmf4x4World._43));
}

XMFLOAT3 CGameObject::GetLook()	//z축 방향 가져오기(로컬 좌표계 기준이다, 월드 좌표게의 x,y,z축은 고정이니까 실제로 오브젝트가 갖는 방향은 로컬 좌표계의 방향이다.)
{
	XMFLOAT3 xmf3LookAt(m_xmf4x4World._31, m_xmf4x4World._32, m_xmf4x4World._33);
	xmf3LookAt = Vector3::Normalize(xmf3LookAt);
	return(xmf3LookAt);
}

XMFLOAT3 CGameObject::GetUp()	//로컬 좌표계의 y축 방향벡터
{
	XMFLOAT3 xmf3Up(m_xmf4x4World._21, m_xmf4x4World._22, m_xmf4x4World._23);
	xmf3Up = Vector3::Normalize(xmf3Up);
	return(xmf3Up);
}

XMFLOAT3 CGameObject::GetRight()	//로컬 좌표계의 x축 방향벡터.
{
	XMFLOAT3 xmf3Right(m_xmf4x4World._11, m_xmf4x4World._12, m_xmf4x4World._13);
	xmf3Right = Vector3::Normalize(xmf3Right);
	return(xmf3Right);
}

void CGameObject::SetRotationTransform(XMFLOAT4X4* pmxf4x4Transform)
{
	m_xmf4x4World._11 = pmxf4x4Transform->_11; m_xmf4x4World._12 = pmxf4x4Transform->_12; m_xmf4x4World._13 = pmxf4x4Transform->_13;
	m_xmf4x4World._21 = pmxf4x4Transform->_21; m_xmf4x4World._22 = pmxf4x4Transform->_22; m_xmf4x4World._23 = pmxf4x4Transform->_23;
	m_xmf4x4World._31 = pmxf4x4Transform->_31; m_xmf4x4World._32 = pmxf4x4Transform->_32; m_xmf4x4World._33 = pmxf4x4Transform->_33;
}

void CGameObject::MoveStrafe(float fDistance)	//오브젝트의 로컬좌표계 x축 방향으로 이동.
{
	XMFLOAT3 xmf3Position = GetPosition();	//월드 좌표계상의 좌표값 가져오기
	XMFLOAT3 xmf3Right = GetRight();			//현재 오브젝트의 로컬 x축 방향 가져오기
	xmf3Position = Vector3::Add(xmf3Position, Vector3::ScalarProduct(xmf3Right, fDistance));	//벡터 덧셈을 통해서 이동을 하는데 스칼라곱을 해주는 이유는 xm3f3Right는 단위벡터이기 때문에.

	CGameObject::SetPosition(xmf3Position);
}

void CGameObject::MoveUp(float fDistance)	//오브젝트의 로컬좌표계 y축 방향으로 이동.
{
	XMFLOAT3 xmf3Position = GetPosition();
	XMFLOAT3 xmf3Up = GetUp();
	xmf3Position = Vector3::Add(xmf3Position, Vector3::ScalarProduct(xmf3Up, fDistance));

	CGameObject::SetPosition(xmf3Position);
}

void CGameObject::MoveForward(float fDistance)		//오브젝트의 로컬좌표계 z축 방향으로 이동.
{
	XMFLOAT3 xmf3Position = GetPosition();
	XMFLOAT3 xmf3LookAt = GetLook();
	xmf3Position = Vector3::Add(xmf3Position, Vector3::ScalarProduct(xmf3LookAt, fDistance));

	CGameObject::SetPosition(xmf3Position);
}

void CGameObject::Rotate(float fPitch, float fYaw, float fRoll)	//해당하는 축의 회전값을 직접 받아서 계산해주는 Rotate
{
	XMFLOAT4X4 mtxRotate = Matrix4x4::RotationYawPitchRoll(fPitch, fYaw, fRoll);
	m_xmf4x4World = Matrix4x4::Multiply(mtxRotate, m_xmf4x4World);
}

void CGameObject::Rotate(XMFLOAT3& xmf3RotationAxis, float fAngle) //해당하는 축의 방향과 회전 각을 받아서 계산해주는 Rotate
{
	XMFLOAT4X4 mtxRotate = Matrix4x4::RotationAxis(xmf3RotationAxis, fAngle);
	m_xmf4x4World = Matrix4x4::Multiply(mtxRotate, m_xmf4x4World);
}

void CGameObject::Move(XMFLOAT3& vDirection, float fSpeed)	//평행이동 (오브젝트의 방향 상관없이)
{
	SetPosition(m_xmf4x4World._41 + vDirection.x * fSpeed, m_xmf4x4World._42 + vDirection.y * fSpeed, m_xmf4x4World._43 + vDirection.z * fSpeed);
}

/// <summary>
/// 우선 내용만 봤을땐 카메라 변환 행렬을 만드는건데 구현만해두고 쓰진 않는거 같다.
/// </summary>
/// <param name="xmf3LookTo"></param>
/// <param name="xmf3Up"></param>
void CGameObject::LookTo(XMFLOAT3& xmf3LookTo, XMFLOAT3& xmf3Up)		
{
	XMFLOAT4X4 xmf4x4View = Matrix4x4::LookToLH(GetPosition(), xmf3LookTo, xmf3Up);
	m_xmf4x4World._11 = xmf4x4View._11; m_xmf4x4World._12 = xmf4x4View._21; m_xmf4x4World._13 = xmf4x4View._31;
	m_xmf4x4World._21 = xmf4x4View._12; m_xmf4x4World._22 = xmf4x4View._22; m_xmf4x4World._23 = xmf4x4View._32;
	m_xmf4x4World._31 = xmf4x4View._13; m_xmf4x4World._32 = xmf4x4View._23; m_xmf4x4World._33 = xmf4x4View._33;
}

void CGameObject::LookAt(XMFLOAT3& xmf3LookAt, XMFLOAT3& xmf3Up)
{
	XMFLOAT4X4 xmf4x4View = Matrix4x4::LookAtLH(GetPosition(), xmf3LookAt, xmf3Up);
	m_xmf4x4World._11 = xmf4x4View._11; m_xmf4x4World._12 = xmf4x4View._21; m_xmf4x4World._13 = xmf4x4View._31;
	m_xmf4x4World._21 = xmf4x4View._12; m_xmf4x4World._22 = xmf4x4View._22; m_xmf4x4World._23 = xmf4x4View._32;
	m_xmf4x4World._31 = xmf4x4View._13; m_xmf4x4World._32 = xmf4x4View._23; m_xmf4x4World._33 = xmf4x4View._33;
}

/// <summary>
/// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// </summary>
void CGameObject::UpdateBoundingBox()
{
	if (m_pMesh)
	{
		m_pMesh->m_xmOOBB.Transform(m_xmOOBB, XMLoadFloat4x4(&m_xmf4x4World));
		XMStoreFloat4(&m_xmOOBB.Orientation, XMQuaternionNormalize(XMLoadFloat4(&m_xmOOBB.Orientation)));
	}
}

void CGameObject::Animate(float fElapsedTime)
{
	if (m_fMovingSpeed != 0.0f && m_moveActive) Move(m_xmf3MovingDirection, m_fMovingSpeed * fElapsedTime);	//이건 게임내 cube들 움직임.
	else
	{
		if (Vector3::Distance(m_xmTargetPosition, GetPosition())>30)
		{
			Move(m_xmTargetDirection, m_fMovingSpeed * fElapsedTime);
		}
	}

	UpdateBoundingBox();	//충돌 판정 obb박스를 회전마다 재정의 해주는 함수.
}

void CGameObject::Render(HDC hDCFrameBuffer, XMFLOAT4X4* pxmf4x4World, CMesh* pMesh)
{
	if (pMesh)
	{
		CGraphicsPipeline::SetWorldTransform(pxmf4x4World);

		HPEN hPen = ::CreatePen(PS_SOLID, 0, m_dwColor);
		HPEN hOldPen = (HPEN)::SelectObject(hDCFrameBuffer, hPen);
		pMesh->Render(hDCFrameBuffer);
		::SelectObject(hDCFrameBuffer, hOldPen);
		::DeleteObject(hPen);
	}
}

void CGameObject::Render(HDC hDCFrameBuffer, CCamera* pCamera)	//이건 player.cpp에서도, scene에서도 사용.
{
	if (pCamera->IsInFrustum(m_xmOOBB)) CGameObject::Render(hDCFrameBuffer, &m_xmf4x4World, m_pMesh);	//카메라의 뷰포트 내부에 포함되어있으면 true값을 받아서 그 것들을 그려낸다.
}

void CGameObject::GenerateRayForPicking(XMVECTOR& xmvPickPosition, XMMATRIX& xmmtxView, XMVECTOR& xmvPickRayOrigin, XMVECTOR& xmvPickRayDirection)
{
	XMMATRIX xmmtxToModel = XMMatrixInverse(NULL, XMLoadFloat4x4(&m_xmf4x4World) * xmmtxView);

	XMFLOAT3 xmf3CameraOrigin(0.0f, 0.0f, 0.0f);
	xmvPickRayOrigin = XMVector3TransformCoord(XMLoadFloat3(&xmf3CameraOrigin), xmmtxToModel);
	xmvPickRayDirection = XMVector3TransformCoord(xmvPickPosition, xmmtxToModel);
	xmvPickRayDirection = XMVector3Normalize(xmvPickRayDirection - xmvPickRayOrigin);
}

int CGameObject::PickObjectByRayIntersection(XMVECTOR& xmvPickPosition, XMMATRIX& xmmtxView, float* pfHitDistance)
{
	int nIntersected = 0;
	if (m_pMesh)
	{
		XMVECTOR xmvPickRayOrigin, xmvPickRayDirection;
		GenerateRayForPicking(xmvPickPosition, xmmtxView, xmvPickRayOrigin, xmvPickRayDirection);
		nIntersected = m_pMesh->CheckRayIntersection(xmvPickRayOrigin, xmvPickRayDirection, pfHitDistance);
	}
	return(nIntersected);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
CRotatingObject::CRotatingObject()
{
}

CRotatingObject::~CRotatingObject()
{
}

void CRotatingObject::Animate(float fElapsedTime) 
{
	if (m_fRotationSpeed != 0.0f) Rotate(m_xmf3RotationAxis, m_fRotationSpeed * fElapsedTime);	//회전

	CGameObject::Animate(fElapsedTime);	//평행이동
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
CWallsObject::CWallsObject()
{
}

CWallsObject::~CWallsObject()
{
}

void CWallsObject::Render(HDC hDCFrameBuffer, CCamera* pCamera)
{
	CGameObject::Render(hDCFrameBuffer, &m_xmf4x4World, m_pMesh);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
XMFLOAT3 CExplosiveObject::m_pxmf3SphereVectors[EXPLOSION_DEBRISES];
CMesh* CExplosiveObject::m_pExplosionMesh = NULL;

CExplosiveObject::CExplosiveObject()
{
	CCubeMesh* pBulletMesh = new CCubeMesh(1.0f, 1.0f, 3.0f);	//총알의 형태는 큐브당.
	for (int i = 0; i < 10; i++)
	{
		m_ppBullets[i] = new CBulletObject(m_fBulletEffectiveRange);
		m_ppBullets[i]->SetMesh(pBulletMesh);
		m_ppBullets[i]->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
		m_ppBullets[i]->SetRotationSpeed(0.0f);		//
		m_ppBullets[i]->SetMovingSpeed(10.0f);		//아 이거 움직이는 속도
		m_ppBullets[i]->SetActive(false);
	}
}

CExplosiveObject::~CExplosiveObject()
{

}

void CExplosiveObject::PrepareExplosion()
{
	for (int i = 0; i < EXPLOSION_DEBRISES; i++) XMStoreFloat3(&m_pxmf3SphereVectors[i], ::RandomUnitVectorOnSphere());

	m_pExplosionMesh = new CCubeMesh(0.5f, 0.5f, 0.5f);
}

void CExplosiveObject::Animate(float fElapsedTime)
{

	if (m_bBlowingUp)		
	{
		m_fElapsedTimes += fElapsedTime;
		if (m_fElapsedTimes <= m_fDuration)
		{
			XMFLOAT3 xmf3Position = GetPosition();
			for (int i = 0; i < EXPLOSION_DEBRISES; i++)
			{
				m_pxmf4x4Transforms[i] = Matrix4x4::Identity();
				m_pxmf4x4Transforms[i]._41 = xmf3Position.x + m_pxmf3SphereVectors[i].x * m_fExplosionSpeed * m_fElapsedTimes;
				m_pxmf4x4Transforms[i]._42 = xmf3Position.y + m_pxmf3SphereVectors[i].y * m_fExplosionSpeed * m_fElapsedTimes;
				m_pxmf4x4Transforms[i]._43 = xmf3Position.z + m_pxmf3SphereVectors[i].z * m_fExplosionSpeed * m_fElapsedTimes;
				m_pxmf4x4Transforms[i] = Matrix4x4::Multiply(Matrix4x4::RotationAxis(m_pxmf3SphereVectors[i], m_fExplosionRotation * m_fElapsedTimes), m_pxmf4x4Transforms[i]);
			}
		}
		else
		{
			m_bBlowingUp = false;
			m_bActive = false;
			m_fElapsedTimes = 0.0f;
			SetColor(m_dwDefaultColor);
		}
	}
	else
	{
		XMFLOAT3 position = XMFLOAT3(m_xmf4x4World._41, m_xmf4x4World._42, m_xmf4x4World._43);	//영역 범위 지정.
		XMFLOAT3 extents = XMFLOAT3(70.0f, 70.0f, 70.0f);
		m_bbox.Center = position;
		m_bbox.Extents = extents;
		CRotatingObject::Animate(fElapsedTime);	//회전 => 평행이동 자전과 같은 효과(평행이동 위치에서 제자리 회전을 구현한다고 볼 수있다.)
	}

	if (!m_moveActive && m_bActive)	// 이 친구는 플레이어가 해당 오브젝트 범위에 들어왔을때 false값을 갖고있기에
	{
		m_fElapsedTimesB += fElapsedTime;
		if (m_fElapsedTimesB > m_fireDelay)	//일정 이상 초가 지나면 0.0f로 다시 초기화.
		{
			CBulletObject* pBulletObject = NULL;
			for (int i = 0; i < 10; i++)
			{
				if (!m_ppBullets[i]->m_bActive)
				{
					pBulletObject = m_ppBullets[i];
					break;
				}
			}

			if (pBulletObject)
			{
				XMFLOAT3 xmf3Position = GetPosition();
				XMFLOAT3 xmf3Direction;
				XMStoreFloat3(&xmf3Direction, XMVector3Normalize(XMVectorSubtract(XMLoadFloat3(&m_xmTargetPosition), XMLoadFloat3(&xmf3Position))));
				XMFLOAT3 xmf3FirePosition = Vector3::Add(xmf3Position, Vector3::ScalarProduct(xmf3Direction, 4.0f, false));
				
				pBulletObject->m_xmf4x4World = m_xmf4x4World;
				XMFLOAT3 target = Vector3::Subtract(GetPosition(), m_xmTargetPosition);
				XMFLOAT3 xmRotation = Vector3::CrossProduct(GetLook(), m_xmf3MovingDirection);
				float rotationAxisLength = XMVectorGetX(XMVector3Length(XMLoadFloat3(&xmRotation)));
				if (rotationAxisLength < 0.00001f);
				else
				{
					float angle = XMVectorGetX(XMVector3Dot(XMLoadFloat3(&GetLook()), XMLoadFloat3(&target)));
					float rotationAngle = atan2(rotationAxisLength, angle);
					Rotate(xmRotation, rotationAngle);
				}
				pBulletObject->SetFirePosition(xmf3FirePosition);
				pBulletObject->SetMovingDirection(xmf3Direction);
				pBulletObject->SetColor(RGB(255, 0, 0));
				pBulletObject->SetActive(true);
			}
			m_fElapsedTimesB = 0.0f;
		}

	}
	for (int i = 0; i < 10; i++)
	{
		if (m_ppBullets[i]->m_bActive)
		{
			m_ppBullets[i]->m_moveActive = m_moveActive;
			m_ppBullets[i]->m_xmTargetPosition = m_xmTargetPosition;
			m_ppBullets[i]->playerorAnime = false;
			m_ppBullets[i]->Animate(fElapsedTime);

		}
	}
}

void CExplosiveObject::Render(HDC hDCFrameBuffer, CCamera* pCamera)		
{
	if (m_bActive)
	{
		if (m_bBlowingUp)
		{
			for (int i = 0; i < EXPLOSION_DEBRISES; i++)
			{
				CGameObject::Render(hDCFrameBuffer, &m_pxmf4x4Transforms[i], m_pExplosionMesh);
			}
		}
		else
		{
			CGameObject::Render(hDCFrameBuffer, pCamera);
		}
	}
	for (int i = 0; i < 10; i++) if (m_ppBullets[i]->m_bActive) m_ppBullets[i]->Render(hDCFrameBuffer, pCamera);
}

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
CBulletObject::CBulletObject(float fEffectiveRange)
{
	m_fBulletEffectiveRange = fEffectiveRange;
}

CBulletObject::~CBulletObject()
{
}

void CBulletObject::SetFirePosition(XMFLOAT3 xmf3FirePosition)
{
	m_xmf3FirePosition = xmf3FirePosition;
	SetPosition(xmf3FirePosition);
}

void CBulletObject::Reset()
{
	m_pLockedObject = NULL;	// 조준 되어있는 오브젝트를 NULL로 바꿔준다.
	m_fElapsedTimeAfterFire = 0;	//시간 초기화
	m_fMovingDistance = 0;	// 사정거리 초기화
	m_fRotationAngle = 0.0f;	// 발사 방향 초기화.
	playerorAnime = true;
	m_bActive = false;		//총알의 Active상태를 false로 바꿔준다.
}

/*
void CBulletObject::Animate(float fElapsedTime)
{
	m_fElapsedTimeAfterFire += fElapsedTime;

	float fDistance = m_fMovingSpeed * fElapsedTime;

	if ((m_fElapsedTimeAfterFire > m_fLockingDelayTime) && m_pLockedObject)
	{
		XMFLOAT3 xmf3Position = GetPosition();
		XMVECTOR xmvPosition = XMLoadFloat3(&xmf3Position);

		XMFLOAT3 xmf3LockedObjectPosition = m_pLockedObject->GetPosition();
		XMVECTOR xmvLockedObjectPosition = XMLoadFloat3(&xmf3LockedObjectPosition);
		XMVECTOR xmvToLockedObject = xmvLockedObjectPosition - xmvPosition;
		xmvToLockedObject = XMVector3Normalize(xmvToLockedObject);

		XMVECTOR xmvMovingDirection = XMLoadFloat3(&m_xmf3MovingDirection);
		xmvMovingDirection = XMVector3Normalize(XMVectorLerp(xmvMovingDirection, xmvToLockedObject, 0.25f));
		XMStoreFloat3(&m_xmf3MovingDirection, xmvMovingDirection);
	}
#ifdef _WITH_VECTOR_OPERATION
	XMFLOAT3 xmf3Position = GetPosition();

	m_fRotationAngle += m_fRotationSpeed * fElapsedTime;
	if (m_fRotationAngle > 360.0f) m_fRotationAngle = m_fRotationAngle - 360.0f;

	XMFLOAT4X4 mtxRotate1 = Matrix4x4::RotationYawPitchRoll(0.0f, m_fRotationAngle, 0.0f);

	XMFLOAT3 xmf3RotationAxis = Vector3::CrossProduct(m_xmf3RotationAxis, m_xmf3MovingDirection, true);
	float fDotProduct = Vector3::DotProduct(m_xmf3RotationAxis, m_xmf3MovingDirection);
	float fRotationAngle = ::IsEqual(fDotProduct, 1.0f) ? 0.0f : (float)XMConvertToDegrees(acos(fDotProduct));
	XMFLOAT4X4 mtxRotate2 = Matrix4x4::RotationAxis(xmf3RotationAxis, fRotationAngle);

	m_xmf4x4World = Matrix4x4::Multiply(mtxRotate1, mtxRotate2);

	XMFLOAT3 xmf3Movement = Vector3::ScalarProduct(m_xmf3MovingDirection, fDistance, false);
	xmf3Position = Vector3::Add(xmf3Position, xmf3Movement);
	SetPosition(xmf3Position);
#else
	XMFLOAT4X4 mtxRotate = Matrix4x4::RotationYawPitchRoll(0.0f, m_fRotationSpeed * fElapsedTime, 0.0f);
	m_xmf4x4World = Matrix4x4::Multiply(mtxRotate, m_xmf4x4World);
	XMFLOAT3 xmf3Movement = Vector3::ScalarProduct(m_xmf3MovingDirection, fDistance, false);
	XMFLOAT3 xmf3Position = GetPosition();
	xmf3Position = Vector3::Add(xmf3Position, xmf3Movement);
	SetPosition(xmf3Position);
	m_fMovingDistance += fDistance;
#endif

	CGameObject::Animate(fElapsedTime);

	if ((m_fMovingDistance > m_fBulletEffectiveRange) || (m_fElapsedTimeAfterFire > m_fLockingTime)) Reset();
}
*/
void CBulletObject::Animate(float fElapsedTime)
{
	m_fElapsedTimeAfterFire += fElapsedTime;

	float fDistance = m_fMovingSpeed * fElapsedTime;

	if (!playerorAnime)
	{
		XMFLOAT3 xmf3Position = GetPosition();	//총알의 좌표
		XMVECTOR xmvPosition = XMLoadFloat3(&xmf3Position);	//계산을 빨리하기위해 Load

		XMFLOAT3 xmf3LockedObjectPosition = m_xmTargetPosition;	//락온된 오브젝트의 좌표
		XMVECTOR xmvLockedObjectPosition = XMLoadFloat3(&xmf3LockedObjectPosition);//계산을 위해 여기도 Load
		XMVECTOR xmvToLockedObject = xmvLockedObjectPosition - xmvPosition;	//둘의 벡터를 가지고 방향벡터 계산.
		xmvToLockedObject = XMVector3Normalize(xmvToLockedObject);	//정규화처리를 하여 벡터의 방향성만 중시.

		XMVECTOR xmvMovingDirection = XMLoadFloat3(&m_xmf3MovingDirection);
		xmvMovingDirection = XMVector3Normalize(XMVectorLerp(xmvMovingDirection, xmvToLockedObject, 0.25f));	//선형보간계산 현재 나아가는 방향과 락온된 오브젝트를향한 방향벡터의 중간값을 찾는것. 부드럽게 움직이기 위해서.
		XMStoreFloat3(&m_xmf3MovingDirection, xmvMovingDirection);

		m_xmf4x4World._31 = m_xmf3MovingDirection.x, m_xmf4x4World._32 = m_xmf3MovingDirection.y, m_xmf4x4World._33 = m_xmf3MovingDirection.z;
	}

	else if ((m_fElapsedTimeAfterFire > m_fLockingDelayTime) && m_pLockedObject && playerorAnime)		//락된 오브젝트가 있다면 이거 판정은 
	{
		XMFLOAT3 xmf3Position = GetPosition();	//총알의 좌표
		XMVECTOR xmvPosition = XMLoadFloat3(&xmf3Position);	//계산을 빨리하기위해 Load

		XMFLOAT3 xmf3LockedObjectPosition = m_pLockedObject->GetPosition();	//락온된 오브젝트의 좌표
		XMVECTOR xmvLockedObjectPosition = XMLoadFloat3(&xmf3LockedObjectPosition);//계산을 위해 여기도 Load
		XMVECTOR xmvToLockedObject = xmvLockedObjectPosition - xmvPosition;	//둘의 벡터를 가지고 방향벡터 계산.
		xmvToLockedObject = XMVector3Normalize(xmvToLockedObject);	//정규화처리를 하여 벡터의 방향성만 중시.

		XMVECTOR xmvMovingDirection = XMLoadFloat3(&m_xmf3MovingDirection);
		xmvMovingDirection = XMVector3Normalize(XMVectorLerp(xmvMovingDirection, xmvToLockedObject, 0.25f));	//선형보간계산 현재 나아가는 방향과 락온된 오브젝트를향한 방향벡터의 중간값을 찾는것. 부드럽게 움직이기 위해서.
		XMStoreFloat3(&m_xmf3MovingDirection, xmvMovingDirection);
	}
#ifdef _WITH_VECTOR_OPERATION
	XMFLOAT3 xmf3Position = GetPosition();

	m_fRotationAngle += m_fRotationSpeed * fElapsedTime;
	if (m_fRotationAngle > 360.0f) m_fRotationAngle = m_fRotationAngle - 360.0f;

	XMFLOAT4X4 mtxRotate1 = Matrix4x4::RotationYawPitchRoll(0.0f, m_fRotationAngle, 0.0f);

	XMFLOAT3 xmf3RotationAxis = Vector3::CrossProduct(m_xmf3RotationAxis, m_xmf3MovingDirection, true);
	float fDotProduct = Vector3::DotProduct(m_xmf3RotationAxis, m_xmf3MovingDirection);
	float fRotationAngle = ::IsEqual(fDotProduct, 1.0f) ? 0.0f : (float)XMConvertToDegrees(acos(fDotProduct));
	XMFLOAT4X4 mtxRotate2 = Matrix4x4::RotationAxis(xmf3RotationAxis, fRotationAngle);

	m_xmf4x4World = Matrix4x4::Multiply(mtxRotate1, mtxRotate2);

	XMFLOAT3 xmf3Movement = Vector3::ScalarProduct(m_xmf3MovingDirection, fDistance, false);
	xmf3Position = Vector3::Add(xmf3Position, xmf3Movement);
	SetPosition(xmf3Position);
#else
	XMMATRIX xmRotate = XMMatrixRotationRollPitchYaw(XMConvertToRadians(0.0f), XMConvertToRadians(m_fRotationSpeed * fElapsedTime), XMConvertToRadians(0.0f));
	XMStoreFloat4x4(&m_xmf4x4World, xmRotate * XMLoadFloat4x4(&m_xmf4x4World));
	XMFLOAT3 xmf3Position = GetPosition();
	XMStoreFloat3(&xmf3Position, XMLoadFloat3(&xmf3Position) + (XMLoadFloat3(&m_xmf3MovingDirection) * fDistance));
	m_xmf4x4World._41 = xmf3Position.x; m_xmf4x4World._42 = xmf3Position.y; m_xmf4x4World._43 = xmf3Position.z;
	m_fMovingDistance += fDistance;
#endif

	CGameObject::Animate(fElapsedTime);

	if ((m_fMovingDistance > m_fBulletEffectiveRange) || (m_fElapsedTimeAfterFire > m_fLockingTime)) Reset();

}

/////////////////////////////////////////////////////////////////////////////////////////////////////
//
void CAxisObject::Render(HDC hDCFrameBuffer, CCamera* pCamera)
{
	CGraphicsPipeline::SetWorldTransform(&m_xmf4x4World);

	m_pMesh->Render(hDCFrameBuffer);
}
/////////////////////////////////////////////////////////////////////////////////////////////////////
StartObject::StartObject()
{

}
StartObject::~StartObject()
{

}

CHeartObject::CHeartObject()
{}
CHeartObject::~CHeartObject()
{}
////////////////////////////////////////////////////////////////////////////////////////////////////
//ShieldObject::ShieldObject()
//{
//
//}
//void ShieldObject::Animate(float fElapsedTime)
//{
//	
//}
//ShieldObject::~ShieldObject()
//{
//
//}

