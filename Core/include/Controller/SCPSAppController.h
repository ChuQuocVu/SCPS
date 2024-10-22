#pragma once

#include<pch.h>

class SCPSScene;
class WidgetBase;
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
//	SCPSInitScene* pSCPSSceneInit;
//    SCPSBaseScene* pStartUpScene;
//	SCPSBaseScene* pSignUpScene;
    WidgetBase* pStartUpScene;
};
