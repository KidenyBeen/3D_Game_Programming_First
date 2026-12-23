#include "stdafx.h"
#include "Scene.h"
#include "GraphicsPipeline.h"

CScene::CScene(CPlayer* pPlayer)
{
	m_pPlayer = pPlayer;
}

CScene::~CScene()
{
}

void CScene::BuildObjects()	//큐브와 벽을 만드는 함수.
{
	CExplosiveObject::PrepareExplosion();

	float fHalfWidth = 200.0f, fHalfHeight = 200.0f, fHalfDepth = 200.0f;
	CWallMesh* pWallCubeMesh = new CWallMesh(fHalfWidth * 2.0f, fHalfHeight * 2.0f, fHalfDepth * 2.0f, 30);

	m_pWallsObject = new CWallsObject();
	m_pWallsObject->SetPosition(0.0f, 0.0f, 0.0f);
	m_pWallsObject->SetMesh(pWallCubeMesh);
	m_pWallsObject->SetColor(RGB(10, 10, 10));
	m_pWallsObject->m_pxmf4WallPlanes[0] = XMFLOAT4(+1.0f, 0.0f, 0.0f, fHalfWidth);
	m_pWallsObject->m_pxmf4WallPlanes[1] = XMFLOAT4(-1.0f, 0.0f, 0.0f, fHalfWidth);
	m_pWallsObject->m_pxmf4WallPlanes[2] = XMFLOAT4(0.0f, +1.0f, 0.0f, fHalfHeight);
	m_pWallsObject->m_pxmf4WallPlanes[3] = XMFLOAT4(0.0f, -1.0f, 0.0f, fHalfHeight);
	m_pWallsObject->m_pxmf4WallPlanes[4] = XMFLOAT4(0.0f, 0.0f, +1.0f, fHalfDepth);
	m_pWallsObject->m_pxmf4WallPlanes[5] = XMFLOAT4(0.0f, 0.0f, -1.0f, fHalfDepth);
	m_pWallsObject->m_xmOOBBPlayerMoveCheck = BoundingOrientedBox(XMFLOAT3(0.0f, 0.0f, 0.0f), XMFLOAT3(fHalfWidth, fHalfHeight, fHalfDepth * 0.05f), XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f));

	CStartMesh* start = new CStartMesh(1.0f, 1.0f, 1.0f);		//Start 문구.
	m_pStartObject = new StartObject();
	m_pStartObject->SetPosition(0.0f, 0.0f, 5.0f);
	m_pStartObject->SetMesh(start);
	m_pStartObject->SetColor(RGB(255,0,0));
	m_pStartObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	m_pStartObject->SetRotationSpeed(30.0f);
	

	CShieldMesh* shield = new CShieldMesh(4.0f, 4.0f, 4.0f);	//쉴드
	m_pShieldObject = new ShieldObject();
	m_pShieldObject->SetPosition(m_pPlayer->m_xmf3Position.x, m_pPlayer->m_xmf3Position.y, m_pPlayer->m_xmf3Position.z);
	m_pShieldObject->SetMesh(shield);
	m_pShieldObject->SetColor(RGB(0, 0, 0));
	m_pShieldObject->m_bActive = FALSE;

	CHeartMesh* cHeartMesh = new CHeartMesh(1.0f,2.0f,1.0f);
	m_ItemObjects = 5;
	m_HpItemObjects = new CHeartObject * [m_ItemObjects];

	CHeartObject* pHeartObject = new CHeartObject();
	pHeartObject->SetMesh(cHeartMesh);
	pHeartObject->SetColor(RGB(255, 192, 203));
	pHeartObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pHeartObject->SetRotationSpeed(30.0f);
	pHeartObject->SetMovingDirection(XMFLOAT3(0.0f, 0.0f, 0.0f));
	pHeartObject->SetMovingSpeed(0.0f);
	pHeartObject->SetPosition(100.0f, 100.0f, 100.0f);
	m_HpItemObjects[0] = pHeartObject;

	pHeartObject = new CHeartObject();
	pHeartObject->SetMesh(cHeartMesh);
	pHeartObject->SetColor(RGB(255, 192, 203));
	pHeartObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pHeartObject->SetRotationSpeed(30.0f);
	pHeartObject->SetMovingDirection(XMFLOAT3(0.0f, 0.0f, 0.0f));
	pHeartObject->SetMovingSpeed(0.0f);
	pHeartObject->SetPosition(-100.0f, 100.0f, 100.0f);
	m_HpItemObjects[1] = pHeartObject;

	pHeartObject = new CHeartObject();
	pHeartObject->SetMesh(cHeartMesh);
	pHeartObject->SetColor(RGB(255, 192, 203));
	pHeartObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pHeartObject->SetRotationSpeed(30.0f);
	pHeartObject->SetMovingDirection(XMFLOAT3(0.0f, 0.0f, 0.0f));
	pHeartObject->SetMovingSpeed(0.0f);
	pHeartObject->SetPosition(100.0f, -100.0f, 100.0f);
	m_HpItemObjects[2] = pHeartObject;

	pHeartObject = new CHeartObject();
	pHeartObject->SetMesh(cHeartMesh);
	pHeartObject->SetColor(RGB(255, 192, 203));
	pHeartObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pHeartObject->SetRotationSpeed(30.0f);
	pHeartObject->SetMovingDirection(XMFLOAT3(0.0f, 0.0f, 0.0f));
	pHeartObject->SetMovingSpeed(0.0f);
	pHeartObject->SetPosition(100.0f, 100.0f, -100.0f);
	m_HpItemObjects[3] = pHeartObject;

	pHeartObject = new CHeartObject();
	pHeartObject->SetMesh(cHeartMesh);
	pHeartObject->SetColor(RGB(255, 192, 203));
	pHeartObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pHeartObject->SetRotationSpeed(30.0f);
	pHeartObject->SetMovingDirection(XMFLOAT3(0.0f, 0.0f, 0.0f));
	pHeartObject->SetMovingSpeed(0.0f);
	pHeartObject->SetPosition(-100.0f, -100.0f, 100.0f);
	m_HpItemObjects[4] = pHeartObject;


	CCubeMesh* pCubeMesh = new CCubeMesh(4.0f, 4.0f, 4.0f);

	m_nObjects = 10;
	m_ppObjects = new CGameObject * [m_nObjects];

	CExplosiveObject *pExplosiveObject = new CExplosiveObject();
	pExplosiveObject->SetMesh(pCubeMesh);
	pExplosiveObject->SetColor(RGB(255, 0, 0));
	pExplosiveObject->SetDefaultColor(RGB(255, 0, 0));
	pExplosiveObject->SetPosition(100.0f, 0.0f, -100.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 1.0f));
	pExplosiveObject->SetRotationSpeed(90.0f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(1.0f, 0.0f, 0.0f));
	pExplosiveObject->SetMovingSpeed(5.5f);
	m_ppObjects[0] = pExplosiveObject;

	pExplosiveObject = new CExplosiveObject();
	pExplosiveObject->SetMesh(pCubeMesh);
	pExplosiveObject->SetColor(RGB(0, 0, 255));
	pExplosiveObject->SetDefaultColor(RGB(0, 0, 255));
	pExplosiveObject->SetPosition(100.0f, 0.0f, 100.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(1.0f, 1.0f, 0.0f));
	pExplosiveObject->SetRotationSpeed(180.0f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(-1.0f, 0.0f, 0.0f));
	pExplosiveObject->SetMovingSpeed(5.8f);
	m_ppObjects[1] = pExplosiveObject;

	pExplosiveObject = new CExplosiveObject();
	pExplosiveObject->SetMesh(pCubeMesh);
	pExplosiveObject->SetColor(RGB(0, 255, 0));
	pExplosiveObject->SetDefaultColor(RGB(0, 255, 0));
	pExplosiveObject->SetPosition(100.0f, 100.0f, 0.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(1.0f, 1.0f, 0.0f));
	pExplosiveObject->SetRotationSpeed(30.15f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(1.0f, -1.0f, 0.0f));
	pExplosiveObject->SetMovingSpeed(5.8f);
	m_ppObjects[2] = pExplosiveObject;

	pExplosiveObject = new CExplosiveObject();
	pExplosiveObject->SetMesh(pCubeMesh);
	pExplosiveObject->SetColor(RGB(0, 255, 255));
	pExplosiveObject->SetDefaultColor(RGB(0, 255, 255));
	pExplosiveObject->SetPosition(100.0f, -100.0f, 0.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 1.0f));
	pExplosiveObject->SetRotationSpeed(40.6f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(0.0f, 0.0f, 1.0f));
	pExplosiveObject->SetMovingSpeed(5.8f);
	m_ppObjects[3] = pExplosiveObject;

	pExplosiveObject = new CExplosiveObject();
	pExplosiveObject->SetMesh(pCubeMesh);
	pExplosiveObject->SetColor(RGB(128, 0, 255));
	pExplosiveObject->SetDefaultColor(RGB(128, 0, 255));
	pExplosiveObject->SetPosition(100.0f, 100.0f, 100.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetRotationSpeed(50.06f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(0.0f, 1.0f, 1.0f));
	pExplosiveObject->SetMovingSpeed(5.8f);
	m_ppObjects[4] = pExplosiveObject;

	pExplosiveObject = new CExplosiveObject();
	pExplosiveObject->SetMesh(pCubeMesh);
	pExplosiveObject->SetColor(RGB(255, 0, 255));
	pExplosiveObject->SetDefaultColor(RGB(255, 0, 255));
	pExplosiveObject->SetPosition(0.0f, 100.0f, 100.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetRotationSpeed(60.06f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(1.0f, 0.0f, 1.0f));
	pExplosiveObject->SetMovingSpeed(5.8f);
	m_ppObjects[5] = pExplosiveObject;

	pExplosiveObject = new CExplosiveObject();
	pExplosiveObject->SetMesh(pCubeMesh);
	pExplosiveObject->SetColor(RGB(255, 0, 255));
	pExplosiveObject->SetDefaultColor(RGB(255, 0, 255));
	pExplosiveObject->SetPosition(0.0f, 100.0f, -100.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetRotationSpeed(60.06f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(1.0f, 1.0f, 1.0f));
	pExplosiveObject->SetMovingSpeed(5.8f);
	m_ppObjects[6] = pExplosiveObject;

	pExplosiveObject = new CExplosiveObject();
	pExplosiveObject->SetMesh(pCubeMesh);
	pExplosiveObject->SetColor(RGB(255, 0, 128));
	pExplosiveObject->SetDefaultColor(RGB(255, 0, 128));
	pExplosiveObject->SetPosition(0.0f, -100.0f, -100.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(0.0f, 1.0f, 0.0f));
	pExplosiveObject->SetRotationSpeed(70.06f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(-1.0f, 1.0f, 1.0f));
	pExplosiveObject->SetMovingSpeed(5.8f);
	m_ppObjects[7] = pExplosiveObject;

	pExplosiveObject = new CExplosiveObject();
	pExplosiveObject->SetMesh(pCubeMesh);
	pExplosiveObject->SetColor(RGB(128, 0, 255));
	pExplosiveObject->SetDefaultColor(RGB(128, 0, 255));
	pExplosiveObject->SetPosition(-100.0f, 100.0f, 100.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(1.0f, 1.0f, 0.0f));
	pExplosiveObject->SetRotationSpeed(90.06f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(0.0f, 0.0f, -1.0f));
	pExplosiveObject->SetMovingSpeed(5.8f);
	m_ppObjects[8] = pExplosiveObject;

	pExplosiveObject = new CExplosiveObject();
	pExplosiveObject->SetMesh(pCubeMesh);
	pExplosiveObject->SetColor(RGB(255, 64, 64));
	pExplosiveObject->SetDefaultColor(RGB(255, 64, 64));
	pExplosiveObject->SetPosition(0.0f, 50.0f, 50.0f);
	pExplosiveObject->SetRotationAxis(XMFLOAT3(1.0f, 1.0f, 0.0f));
	pExplosiveObject->SetRotationSpeed(90.06f);
	pExplosiveObject->SetMovingDirection(XMFLOAT3(-0.0f, 0.0f, -1.0f));
	pExplosiveObject->SetMovingSpeed(5.8f);
	m_ppObjects[9] = pExplosiveObject;

	

#ifdef _WITH_DRAW_AXIS
	m_pWorldAxis = new CGameObject();
	CAxisMesh* pAxisMesh = new CAxisMesh(0.5f, 0.5f, 0.5f);
	m_pWorldAxis->SetMesh(pAxisMesh);
#endif
}

void CScene::ReleaseObjects()	//오브젝트를 없애는 함수같은데 사용되고 있는 부분은 없다.
{
	if (CExplosiveObject::m_pExplosionMesh) CExplosiveObject::m_pExplosionMesh->Release();

	for (int i = 0; i < m_nObjects; i++) if (m_ppObjects[i]) delete m_ppObjects[i];
	if (m_ppObjects) delete[] m_ppObjects;

	if (m_pWallsObject) delete m_pWallsObject;

#ifdef _WITH_DRAW_AXIS
	if (m_pWorldAxis) delete m_pWorldAxis;
#endif
}

void CScene::OnProcessingMouseMessage(HWND hWnd, UINT nMessageID, WPARAM wParam, LPARAM lParam)
{

}

void CScene::OnProcessingKeyboardMessage(HWND hWnd, UINT nMessageID, WPARAM wParam, LPARAM lParam)
{
	CPShieldMesh* shieldMesh = new CPShieldMesh(6.0f, 6.0f, 1.0f);
	switch (nMessageID)
	{
	case WM_KEYDOWN:
		switch (wParam)
		{
		/*case '1':
		case '2':
		case '3':
		case '4':
		case '5':
		case '6':
		case '7':
		case '8':
		case '9':
		{
			CExplosiveObject* pExplosiveObject = (CExplosiveObject*)m_ppObjects[int(wParam - '1')];
			pExplosiveObject->m_bBlowingUp = true;
			break;
		}*/
		/*case 'Z':
			for (int i = 0; i < m_nObjects; i++)
			{
				CExplosiveObject* pExplosiveObject = (CExplosiveObject*)m_ppObjects[i];
				pExplosiveObject->m_bBlowingUp = true;
			}
			break;*/
		case 'E':
			m_pPlayer->SetMesh(shieldMesh);
			m_pPlayer->ShieldActive = true;
			break;
		default:
			break;
		}
		break;
	default:
		break;
	}
}

CGameObject* CScene::PickObjectPointedByCursor(int xClient, int yClient, CCamera* pCamera)	//그래픽스파이프라인 거꾸로 역변환을 해서 월드 좌표계에 접근시키는거.
{
	XMFLOAT3 xmf3PickPosition;
	xmf3PickPosition.x = (((2.0f * xClient) / (float)pCamera->m_Viewport.m_nWidth) - 1) / pCamera->m_xmf4x4PerspectiveProject._11;
	xmf3PickPosition.y = -(((2.0f * yClient) / (float)pCamera->m_Viewport.m_nHeight) - 1) / pCamera->m_xmf4x4PerspectiveProject._22;
	xmf3PickPosition.z = 1.0f;

	XMVECTOR xmvPickPosition = XMLoadFloat3(&xmf3PickPosition);
	XMMATRIX xmmtxView = XMLoadFloat4x4(&pCamera->m_xmf4x4View);

	int nIntersected = 0;
	float fNearestHitDistance = FLT_MAX;
	CGameObject* pNearestObject = NULL;
	for (int i = 0; i < m_nObjects; i++)
	{
		float fHitDistance = FLT_MAX;
		nIntersected = m_ppObjects[i]->PickObjectByRayIntersection(xmvPickPosition, xmmtxView, &fHitDistance);
		if ((nIntersected > 0) && (fHitDistance < fNearestHitDistance))
		{
			fNearestHitDistance = fHitDistance;
			pNearestObject = m_ppObjects[i];
		}
	}
	return(pNearestObject);
}

void CScene::CheckObjectByObjectCollisions()		//오브젝트끼리 충돌.
{
	for (int i = 0; i < m_nObjects; i++) m_ppObjects[i]->m_pObjectCollided = NULL;
	for (int i = 0; i < m_nObjects; i++)	//오브젝트 갯수 만큼 반복 시킨다( 모든 오브젝트의 충돌 판정을 위해서)
	{
		for (int j = (i + 1); j < m_nObjects; j++)	// 모든 오브젝트들이 최대한 중복 없이 검사를 위해서 하나씩 인덱스 값을 늘린다.  EX) 0번은 모든 애들이랑 검사, 1번은 0번을 제외하고 모두 이런식으로 최소화
		{
			if (m_ppObjects[i]->m_xmOOBB.Intersects(m_ppObjects[j]->m_xmOOBB))	//충돌을 관련 정보를 Intersects로 bool 값 판정을 받아들인다. 충돌시 true
			{
				m_ppObjects[i]->m_pObjectCollided = m_ppObjects[j];
				m_ppObjects[j]->m_pObjectCollided = m_ppObjects[i];
			}
		}
	}
	for (int i = 0; i < m_nObjects; i++)
	{
		if (m_ppObjects[i]->m_pObjectCollided)		//충돌한 객체 끼리는 여기 값이 NULL이 아니다. 서로 속도 방향 값을 교환해서 간단한 충돌 시 반사 운동을 구현
		{
			XMFLOAT3 xmf3MovingDirection = m_ppObjects[i]->m_xmf3MovingDirection;
			float fMovingSpeed = m_ppObjects[i]->m_fMovingSpeed;
			m_ppObjects[i]->m_xmf3MovingDirection = m_ppObjects[i]->m_pObjectCollided->m_xmf3MovingDirection;
			m_ppObjects[i]->m_fMovingSpeed = m_ppObjects[i]->m_pObjectCollided->m_fMovingSpeed;
			m_ppObjects[i]->m_pObjectCollided->m_xmf3MovingDirection = xmf3MovingDirection;
			m_ppObjects[i]->m_pObjectCollided->m_fMovingSpeed = fMovingSpeed;
			m_ppObjects[i]->m_pObjectCollided->m_pObjectCollided = NULL;
			m_ppObjects[i]->m_pObjectCollided = NULL;
		}
	}
}

void CScene::CheckObjectByWallCollisions()			//오브젝트와 벽의 충돌 검사.
{
	for (int i = 0; i < m_nObjects; i++)		//오브젝트의 갯수 만큼 루프를 돈다. ( 이 방식은 사실 오브젝트 갯수가 많아지면 비효율적임)
	{
		ContainmentType containType = m_pWallsObject->m_xmOOBB.Contains(m_ppObjects[i]->m_xmOOBB);		//월객체의 obb와 일반적인 큐브객체의 obb 충돌 검사 판정
		switch (containType)
		{
		case DISJOINT:			//벽 바깥쪽으로 벗어난 경우.
		{
			int nPlaneIndex = -1;
			for (int j = 0; j < 6; j++)
			{
				PlaneIntersectionType intersectType = m_ppObjects[i]->m_xmOOBB.Intersects(XMLoadFloat4(&m_pWallsObject->m_pxmf4WallPlanes[j]));	//현재 어느 폴리곤 평면쪽으로 나갔는지 판정
				if (intersectType == BACK)
				{
					nPlaneIndex = j;
					break;
				}
			}
			if (nPlaneIndex != -1)			//해당하는 평면의 반사벡터로 안으로 다시 들여보내는거.
			{
				XMVECTOR xmvNormal = XMVectorSet(m_pWallsObject->m_pxmf4WallPlanes[nPlaneIndex].x, m_pWallsObject->m_pxmf4WallPlanes[nPlaneIndex].y, m_pWallsObject->m_pxmf4WallPlanes[nPlaneIndex].z, 0.0f);
				XMVECTOR xmvReflect = XMVector3Reflect(XMLoadFloat3(&m_ppObjects[i]->m_xmf3MovingDirection), xmvNormal);		//반사
				XMStoreFloat3(&m_ppObjects[i]->m_xmf3MovingDirection, xmvReflect);
			}
			break;
		}
		case INTERSECTS:		//걸쳐져있는 경우에도 똑같은 결과를 만들어 낸다. ==> 2가지를 따지는 이유는 박스의 속도가 빨라서 걸치는 판정 이전의 통과할 수도 있으니까.
		{
			int nPlaneIndex = -1;
			for (int j = 0; j < 6; j++)
			{
				PlaneIntersectionType intersectType = m_ppObjects[i]->m_xmOOBB.Intersects(XMLoadFloat4(&m_pWallsObject->m_pxmf4WallPlanes[j]));
				if (intersectType == INTERSECTING)
				{
					nPlaneIndex = j;
					break;
				}
			}
			if (nPlaneIndex != -1)
			{
				XMVECTOR xmvNormal = XMVectorSet(m_pWallsObject->m_pxmf4WallPlanes[nPlaneIndex].x, m_pWallsObject->m_pxmf4WallPlanes[nPlaneIndex].y, m_pWallsObject->m_pxmf4WallPlanes[nPlaneIndex].z, 0.0f);
				XMVECTOR xmvReflect = XMVector3Reflect(XMLoadFloat3(&m_ppObjects[i]->m_xmf3MovingDirection), xmvNormal);
				XMStoreFloat3(&m_ppObjects[i]->m_xmf3MovingDirection, xmvReflect);
			}
			break;
		}
		case CONTAINS:	
			break;
		}
	}
}

void CScene::CheckPlayerByWallCollision()		//플레이어와 벽과 충돌검사
{
	//BoundingOrientedBox xmOOBBPlayerMoveCheck;
	//m_pWallsObject->m_xmOOBBPlayerMoveCheck.Transform(xmOOBBPlayerMoveCheck, XMLoadFloat4x4(&m_pWallsObject->m_xmf4x4World));
	//XMStoreFloat4(&xmOOBBPlayerMoveCheck.Orientation, XMQuaternionNormalize(XMLoadFloat4(&xmOOBBPlayerMoveCheck.Orientation)));

	//if (!xmOOBBPlayerMoveCheck.Intersects(m_pPlayer->m_xmOOBB)) m_pWallsObject->SetPosition(m_pPlayer->m_xmf3Position);	// 충돌할시에 벽의 위치를 플레이어의 위치로 업데이트한다는 소리 즉 플레이어가 직접 부딪친게 아니라 그냥 벽이 움직인거.
}

void CScene::CheckObjectByBulletCollisions()		//총알이랑 오브젝트 충돌검사.
{
	CBulletObject** ppBullets = ((CAirplanePlayer*)m_pPlayer)->m_ppBullets;
	for (int i = 0; i < m_nObjects; i++)
	{
		for (int j = 0; j < BULLETS; j++)
		{
			if (ppBullets[j]->m_bActive && m_ppObjects[i]->m_bActive  && !m_pStartObject->m_bActive&& m_ppObjects[i]->m_xmOOBB.Intersects(ppBullets[j]->m_xmOOBB)) //총알 오브젝트 active 상태 이고 충돌시 true 아 총알 오브젝트는 실제로 사라지거나 그런거 x, Reset이 선언되면 충돌판정이 없어지기도 하고 모든
			{																																//값이 모두 초기화된다.
				CExplosiveObject* pExplosiveObject = (CExplosiveObject*)m_ppObjects[i];
				pExplosiveObject->m_bBlowingUp = true;  //오브젝트의 폭발 효과를 구현.
				
				ppBullets[j]->Reset(); //충돌한 총알은 제거한다.
			}
		}
	}
}
void CScene::CheckStartByBulletCollisions()
{
	CBulletObject** ppBullets = ((CAirplanePlayer*)m_pPlayer)->m_ppBullets;
	for (int i = 0; i < BULLETS; i++)
	{
		if (ppBullets[i]->m_bActive && m_pStartObject->m_bActive&& m_pStartObject->m_xmOOBB.Intersects(ppBullets[i]->m_xmOOBB))
		{
			m_pStartObject->m_bActive = FALSE;
			ppBullets[i]->Reset();
		}
	}
}
void CScene::CheckPlayerByEnemyCollisions()	//플레이어가 오브젝트의 범위 내에 들어가면 따라가게 하는 함수.
{
	for (int i = 0; i < 10; i++)
	{
		CExplosiveObject* pExplosiveObject = (CExplosiveObject*)m_ppObjects[i];
		ContainmentType containType = pExplosiveObject->m_bbox.Contains(m_pPlayer->m_xmOOBB);
		switch (containType)
		{
		case DirectX::DISJOINT:
			m_ppObjects[i]->SetColor(m_ppObjects[i]->m_dwDefaultColor);
			m_ppObjects[i]->m_moveActive = true;
			break;
		case DirectX::INTERSECTS:
			m_ppObjects[i]->SetColor(RGB(255, 0, 0));
			m_ppObjects[i]->m_moveActive = false;
			
			XMFLOAT3 x = XMFLOAT3(m_ppObjects[i]->m_xmf4x4World._41, m_ppObjects[i]->m_xmf4x4World._42, m_ppObjects[i]->m_xmf4x4World._43);
			XMVECTOR v = XMVector3Normalize(XMVectorSubtract(XMLoadFloat3(&m_pPlayer->m_xmf3Position),XMLoadFloat3(&x) ));
			XMStoreFloat3(&m_ppObjects[i]->m_xmTargetDirection,v);

			break;
		case DirectX::CONTAINS:
			m_ppObjects[i]->SetColor(RGB(255,0 , 0));
			m_ppObjects[i]->m_moveActive = false;
			XMFLOAT3 x1 = XMFLOAT3(m_ppObjects[i]->m_xmf4x4World._41, m_ppObjects[i]->m_xmf4x4World._42, m_ppObjects[i]->m_xmf4x4World._43);
			XMVECTOR v1= XMVector3Normalize(XMVectorSubtract(XMLoadFloat3(&m_pPlayer->m_xmf3Position), XMLoadFloat3(&x1)));
			XMStoreFloat3(&m_ppObjects[i]->m_xmTargetDirection, v1);

			break;
		default:
			break;
		}
	}
}
void CScene::CheckPlayerByEnemyBulletCollisions()
{
	CBulletObject** ppBullets;
	for (int i = 0; i < 10; i++)
	{
		ppBullets = ((CExplosiveObject*)m_ppObjects[i])->m_ppBullets;
		for (int j = 0; j < 10; j++)
		{
			if (!m_pPlayer->ShieldActive&&ppBullets[j]->m_bActive && m_pPlayer->m_bActive && m_pPlayer->m_xmOOBB.Intersects(ppBullets[j]->m_xmOOBB))
			{
				if (!m_pPlayer->m_playerHurtDelay)
				{
					m_pPlayer->m_playerHP--;
					m_pPlayer->m_playerHurtDelay = true;
				}
				if (m_pPlayer->m_playerHP <= 0)
				{
					m_pPlayer->m_bActive = false;
				}
				ppBullets[j]->Reset();
			}
			else if (m_pPlayer->ShieldActive && ppBullets[j]->m_bActive && m_pPlayer->m_bActive && m_pPlayer->m_xmOOBB.Intersects(ppBullets[j]->m_xmOOBB))
			{
				m_pPlayer->SetColor(RGB(0, 0, 255));
				ppBullets[j]->Reset();
			}
		}
	}
}
void CScene::CheckPlayerByHPItemCollisions()
{
	for (int i = 0; i < m_ItemObjects; i++)
	{
		if (m_HpItemObjects[i]->m_bActive && m_HpItemObjects[i]->m_xmOOBB.Intersects(m_pPlayer->m_xmOOBB))
		{
			m_HpItemObjects[i]->m_bActive = false;
			m_pPlayer->m_playerHP++;
		}
	}
}
void CScene::Animate(float fElapsedTime)		//각각의 오브젝트의 Animate를 실행시켜준다.
{
	for (int i = 0; i < 10; i++)	//위치를 연동 받는 부분.
	{
		m_ppObjects[i]->m_xmTargetPosition = m_pPlayer->GetPosition();
	}
	m_pWallsObject->Animate(fElapsedTime);		//벽이 플레이어를 따라서 이동해서 무한한 공간을 만들어 낸다거나 할 때 쓸 수 도 있지

	for (int i = 0; i < m_nObjects; i++) m_ppObjects[i]->Animate(fElapsedTime);
	for (int i = 0; i < m_ItemObjects; i++)
	{
		if(m_HpItemObjects[i]->m_bActive)
			m_HpItemObjects[i]->Animate(fElapsedTime);
	}
	m_pStartObject->Animate(fElapsedTime);
	m_pShieldObject->Animate(fElapsedTime, m_pPlayer);
	//CheckPlayerByWallCollision();					//충돌 처리

	CheckObjectByWallCollisions();

	CheckObjectByObjectCollisions();

	CheckObjectByBulletCollisions();

	CheckStartByBulletCollisions();

	if (!m_pStartObject->m_bActive)
	{
		CheckPlayerByEnemyCollisions();

		CheckPlayerByEnemyBulletCollisions();
		if(m_pPlayer->m_playerHP <5)
			CheckPlayerByHPItemCollisions();
	}
}

void CScene::Render(HDC hDCFrameBuffer, CCamera* pCamera)	//카메라 뷰포트 내에 들어온 것들 Render 해준다.
{
	HPEN hPen, oldPen;
	HBRUSH hBrush, oldBrush;
	HP_X = 400;
	for (int i = 0; i < m_pPlayer->m_playerHP; i++)	//HP바
	{
		hPen = CreatePen(NULL, 2, RGB(255, 0, 0));
		oldPen = (HPEN)SelectObject(hDCFrameBuffer, hPen);
		hBrush = CreateSolidBrush(RGB(255, 0, 0));
		oldBrush = (HBRUSH)SelectObject(hDCFrameBuffer, hBrush);
		Rectangle(hDCFrameBuffer, HP_X, 10, HP_X+40, 40);
		SelectObject(hDCFrameBuffer,oldPen);
		SelectObject(hDCFrameBuffer,oldBrush);
		DeleteObject(hPen);
		DeleteObject(hBrush);
		HP_X += 40;
	}

	CGraphicsPipeline::SetViewport(&pCamera->m_Viewport);
	CGraphicsPipeline::SetViewPerspectiveProjectTransform(&pCamera->m_xmf4x4ViewPerspectiveProject);
	if (m_pPlayer->m_bActive)
	{
		if (!m_pStartObject->m_bActive)
			m_pWallsObject->Render(hDCFrameBuffer, pCamera);	//벽을 그린다.

		if (m_pStartObject->m_bActive)m_pStartObject->Render(hDCFrameBuffer, pCamera);	//글자를 그린다.
		for (int i = 0; i < m_nObjects; i++)
		{
			if (!m_pStartObject->m_bActive)
					m_ppObjects[i]->Render(hDCFrameBuffer, pCamera);		//박스를 그린다.
		}
		for (int i = 0; i < m_ItemObjects; i++)	//HP아이템을 그린다.
		{
			if(!m_pStartObject->m_bActive && m_HpItemObjects[i]->m_bActive)
				m_HpItemObjects[i]->Render(hDCFrameBuffer, pCamera);
		}

		if (m_pPlayer) m_pPlayer->Render(hDCFrameBuffer, pCamera);	//플레이어를 그린다.
	}


//UI
#ifdef _WITH_DRAW_AXIS
	CGraphicsPipeline::SetViewOrthographicProjectTransform(&pCamera->m_xmf4x4ViewOrthographicProject);
	m_pWorldAxis->SetRotationTransform(&m_pPlayer->m_xmf4x4World);
	m_pWorldAxis->Render(hDCFrameBuffer, pCamera);
#endif
}
