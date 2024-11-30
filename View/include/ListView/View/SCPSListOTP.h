#pragma once
#include <pch.h>
#include <Common/SCPSDef.h>
#include <Interface/WidgetBase.h>

class WidgetBase;
class SCPS_API SCPSListOTP : public QWidget, public WidgetBase
{
public:
	SCPSListOTP(QWidget* _parent = nullptr, WidgetBase* _ref = nullptr, const std::string& _id = "");
	virtual ~SCPSListOTP() = default;
	
    virtual bool onInitialize(const std::string&) override;
    virtual void onUpdate() override;
    virtual void onFinalize() override;

protected:
	virtual bool makeChildList(CSS_MAP) override;
	virtual bool initChilds() override;

protected:
	void autoFocus(WidgetBase*, const int&);

private:
	int m_fieldNum; // Number of input field
	QList<WidgetBase*> m_fields;
};