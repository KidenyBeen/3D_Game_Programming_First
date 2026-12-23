#pragma once

#include "GameObject.h"
#include "Camera.h"
#include "Player.h"

class CScene
{
public:
	CScene(CPlayer *pPlayer);
	virtual ~CScene();

private:
	int							m_nObjects = 0;	//¹Ú½ºµé °´Ã¼ °¹¼ö
	int							m_ItemObjects = 0; //¾ÆÀÌÅÛ °¹¼ö
	CGameObject					**m_ppObjects = NULL;
	
	CHeartObject					**m_HpItemObjects = NULL;

	StartObject*				m_pStartObject = NULL;

	CWallsObject*				m_pWallsObject = NULL;

	CPlayer*					m_pPlayer = NULL;

	ShieldObject* m_pShieldObject = NULL;

	int					HP_X = 0;


#ifdef _WITH_DRAW_AXIS
	CGameObject*				m_pWorldAxis = NULL;
#endif

public:
	virtual void BuildObjects();
	virtual void ReleaseObjects();

	void CheckObjectByObjectCollisions();
	void CheckObjectByWallCollisions();
	void CheckPlayerByWallCollision();
	void CheckObjectByBulletCollisions();
	void CheckStartByBulletCollisions();
	void CheckPlayerByEnemyCollisions();
	void CheckPlayerByEnemyBulletCollisions();
	void CheckPlayerByHPItemCollisions();

	virtual void Animate(float fElapsedTime);
	virtual void Render(HDC hDCFrameBuffer, CCamera* pCamera);

	virtual void OnProcessingMouseMessage(HWND hWnd, UINT nMessageID, WPARAM wParam, LPARAM lParam);
	virtual void OnProcessingKeyboardMessage(HWND hWnd, UINT nMessageID, WPARAM wParam, LPARAM lParam);

	CGameObject* PickObjectPointedByCursor(int xClient, int yClient, CCamera* pCamera);
};

