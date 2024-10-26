#pragma once
#include<pch.h>
#include<Component/SCPSFrame.h>

enum eState;
class SCPSListItem : public SCPSFrame
{
    Q_OBJECT
public:
    SCPSListItem(QWidget* parent = nullptr, WidgetBase* _ref = nullptr, const std::string& _id = "");
    virtual ~SCPSListItem() = default;

    void setFocus(const bool&);

public slots:
    void onFocusChanged();

signals:
    void focusChanged();

private:
    bool m_bIsFocus = false;
    std::unordered_map<eState, std::string> m_colorCode;
};
