#pragma once
#include <pch.h>
#include <Common/SCPSDef.h>
#include <Interface/WidgetBase.h>

class WidgetBase;
struct stBookingRecord;
struct stInvoice;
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
	int carIndex(WidgetBase*);

	// Modified APIs
	virtual bool addNewCar(WidgetBase*);
	virtual bool addNewCar(const std::string&, const std::string&, const bool&);
	virtual bool addNewCar(stBookingRecord);
	virtual bool addNewCar(stInvoice);
	virtual void removeCarAt(const int&);		// Remove Car by index
	virtual void removeCar(WidgetBase*);		// Remove Car by Object
	virtual void removeCar(const std::string&);	// Remove Car by License Plate
	virtual void reset();						// clear all list
	virtual void refreshList(QList<stBookingRecord>);
	virtual void refreshList(QList<stInvoice>);

protected:
	virtual bool makeChildList(CSS_MAP) override;
	virtual bool initChilds() override;

private:
	int m_carNum; // Number of input field
	double m_originWidth;
	double m_originHeigh;
	QList<WidgetBase*> m_carList;
	QScrollArea* m_pScrollArea{ nullptr };
	QScroller* m_scroller{ nullptr };
};