#pragma once

#include <pch.h>

enum class SCPSScene
{
    None = 0,
    StartUpScene,
    SignUpScene
};

class SCPSBaseScene : public QWidget 
{
    Q_OBJECT
public:
    SCPSBaseScene(QWidget* parent = nullptr) : QWidget(parent) {}
    virtual ~SCPSBaseScene() = default;
    virtual bool init() = 0;
};
