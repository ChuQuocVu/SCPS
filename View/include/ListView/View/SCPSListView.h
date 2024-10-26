#pragma once
#include<pch.h>
#include<Interface/WidgetBase.h>

class SCPSListItem;
struct Priority
{
    // This function check priority -> higher pair.second mean higher priority
    bool operator()(const std::pair<SCPSListItem*, int>& _later, const std::pair<SCPSListItem*, int>& _first)
    {
        return _first.second > _later.second;
    }
};

class SCPSModel;
class SCPSListView : public QListView, public WidgetBase
{
public:
    SCPSListView(QWidget* _parent = nullptr, WidgetBase* _ref = nullptr, const std::string& _id = "");
    virtual ~SCPSListView() = default;

    virtual bool onInitialize(const std::string&) override;
    virtual void onUpdate() override;
    virtual void onFinalize() override;
    virtual void setModel(QAbstractItemModel *model) override;

    virtual void applyItemFromModel();
    virtual SCPSModel* getModel();
    virtual int getCurrentRow();

protected:
    virtual bool makeChildList(CSS_MAP&) override;
    void currentChanged(const QModelIndex &current, const QModelIndex &previous) override;

private:
    int m_currentRow;
    SCPSModel* m_model;
};
