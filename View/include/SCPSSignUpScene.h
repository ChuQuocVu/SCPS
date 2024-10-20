#pragma once
#include <pch.h>
#include <SCPSScene/SCPSScene.h>

class SCPS_API SCPSSSignUpScene : public SCPSBaseScene
{
public:
	SCPSSSignUpScene(QWidget* parent = nullptr);
    ~SCPSSSignUpScene() = default;
    bool init() override;
    void updateChildStartUp(QWidget* childWidget, const double&, const double&, const double&, const double&);
    void fitToScreen();
private:

};