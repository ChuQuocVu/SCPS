#pragma once 

#include<pch.h>
#include<SCPSScene/SCPSInitScene.h>

class SCPS_API SCPSAppController : public QObject
{
	Q_OBJECT
public:
	SCPSAppController(QStackedWidget* stackedWidget);
    ~SCPSAppController() = default;
    bool onInitialize();
	void run();
    void onFinalize();
public slots:
	void onStartUpSceneFinished();
private:
	QStackedWidget* pListSceneSCPS;
	SCPSInitScene* pSCPSSceneInit;
    SCPSBaseScene* pStartUpScene;
	SCPSBaseScene* pSignUpScene;
};
