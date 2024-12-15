#pragma once
#include <pch.h>
#include <Common/SCPSDef.h>
#include <Interface/WidgetBase.h>

class WidgetBase;
class SCPS_API SCPSListParkingSpot : public QWidget, public WidgetBase
{
	Q_OBJECT
public:
	SCPSListParkingSpot(QWidget* _parent = nullptr, WidgetBase* _ref = nullptr, const std::string& _id = "");
	virtual ~SCPSListParkingSpot() = default;

	virtual bool onInitialize(const std::string&) override;
	virtual void onUpdate() override;
	virtual void onFinalize() override;

	virtual WidgetBase* getFieldAt(const int&);
	void clearOTP();

protected:
	virtual bool makeChildList(CSS_MAP) override;
	virtual bool initChilds() override;

	void autoFocusNext(WidgetBase*);
	void autoFocusPrev(WidgetBase*);

private:
	int m_fieldNum; // Number of input field
	QList<WidgetBase*> m_fields;
	int m_currentFocusIdx{ 0 }; // Tracking current focused field
};