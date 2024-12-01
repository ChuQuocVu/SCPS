#pragma once
#include<pch.h>
#include<Interface/WidgetBase.h>

class SCPSTextField : public QLineEdit, public WidgetBase
{
    Q_OBJECT 
public:
    SCPSTextField(QWidget* _parent = nullptr, WidgetBase* _ref = nullptr, const std::string& _id = "");
    virtual ~SCPSTextField() = default;

    virtual bool onInitialize(const std::string&) override;
    virtual void onUpdate() override;
    virtual void onFinalize() override;
    void setType();
    void setValid(const bool&);
    bool isValid(); // Get valid status

signals:
    void validChanged();

public slots:
    void onValidStatusChanged();
    // Slot call whenever text in TextField changed
    void onTextChanged();

//protected:
//    void focusInEvent(QFocusEvent* event) override;

private:
    // This flag used to check if content in textfield is valid or not
    void setValidate(const std::string&);
    bool m_bIsValid{ true };
};
