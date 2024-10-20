#pragma once
#include <pch.h>
#include <SCPSScene/SCPSScene.h>
const double W = 375;
const double H= 812;
const double t= 207;
const double l= 89;
const double b= 411;
const double r= 87;

class SCPS_API SCPSStartUpScene : public SCPSBaseScene
{
    Q_OBJECT
public:
	SCPSStartUpScene(QWidget* parent = nullptr);
    ~SCPSStartUpScene() = default;
    bool init() override;
    void updateChildStartUp(QWidget *childWidget,const double&,const double&,const double&,const double&);
    void fitToScreen();

signals:
    void StartUpSceneFinished();

private slots:
    void onTimerStartupScene();

private:
    QFrame* pFrameLogoStart;
    QFrame* pFrameNameLogo;
    QLabel* pNameApp;
    QFont robotoFont;
};
