#pragma once
#include <pch.h>
#include <Common/SCPSDef.h>
#include <Interface/WidgetBase.h>

class WidgetBase;
class SCPS_API SCPSListCar : public QWidget, public WidgetBase
{
	Q_OBJECT
public:
	SCPSListCar(QWidget* _parent = nullptr, WidgetBase* _ref = nullptr, const std::string& _id = "");
	virtual ~SCPSListCar() = default;

	virtual bool onInitialize(const std::string&) override;
	virtual void onUpdate() override;
	virtual void onFinalize() override;

	virtual WidgetBase* getCarAt(const int&);

protected:
	virtual bool makeChildList(CSS_MAP) override;
	virtual bool initChilds() override;

private:
	int m_carNum; // Number of input field
	QList<WidgetBase*> m_carList;
	QScrollArea* m_pScrollArea{ nullptr };
};