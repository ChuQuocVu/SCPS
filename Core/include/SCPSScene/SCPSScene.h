#pragma once

#include <pch.h>

enum class SCPSScene
{
	StartUpScene,
};

class SCPSBaseScene : public QWidget {
public:
    SCPSBaseScene(QWidget* parent = nullptr) : QWidget(parent) {}
    virtual ~SCPSBaseScene() = default;
    virtual void init() = 0;
};
