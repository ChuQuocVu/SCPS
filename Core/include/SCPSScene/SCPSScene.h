#pragma once

#include <pch.h>

enum class SCPSScene
{
    None = 0,
    StartUpScene
};

class SCPSBaseScene : public QWidget {
public:
    SCPSBaseScene(QWidget* parent = nullptr) : QWidget(parent) {}
    virtual ~SCPSBaseScene() = default;
    virtual bool init() = 0;
};
