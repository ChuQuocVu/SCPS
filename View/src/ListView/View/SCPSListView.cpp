#include<ListView/View/SCPSListView.h>
#include<ListView/Model/SCPSModel.h>
#include<ListView/Delegate/SCPSDelegate.h>
#include<ListView/Delegate/SCPSListItem.h>
// Factory include
#include<Factory/Creator.h>
// Common include
#include<Common/SCPSDef.h>
#include<Common/SCPSEnumDeclare.h>

SCPSListView::SCPSListView(QWidget *_parent, WidgetBase *_ref, const std::string &_id) :
    QListView(_parent),
    WidgetBase(_ref, _id)
{
    m_type = ecWidgetType::ListView;
}

bool SCPSListView::onInitialize(const std::string& _cssStyle)
{
    std::string sType = SCPSEnumDeclare::getInstance()->convertToWidgetTypeString(m_type);

    // Load CSS Map from CSS File
    this->loadCSSMap(_cssStyle);

    // Set main format from CSS Style
    this->initMainFormat();

    // Move widget to correct location
    this->setPosition(m_mainFormat.mTopPadding, m_mainFormat.mLeftPadding, m_mainFormat.mBottomPadding, m_mainFormat.mRightPadding);

    // Make StyleSheet
    if (!this->makeStyleSheet())
    {
        return false;
    }

    // Activate StyleSheet
    this->activateStyleSheet();

    // Set model
    this->setModel(new SCPSModel(this));

    // Init Delegate and Item
    this->setItemDelegate(new SCPSDelegate(this));

    // Set ListItem
    this->makeChildList(m_cssMap);

    return true;
}

void SCPSListView::onUpdate()
{

}

void SCPSListView::onFinalize()
{

}

void SCPSListView::setModel(QAbstractItemModel *model)
{
    if (!model)
    {
        LOG_ERROR("-- setModel -- Model is NULL or invalid!");
        return;
    }

    m_model = dynamic_cast<SCPSModel*>(model);
    QListView::setModel(model);
}

SCPSModel* SCPSListView::getModel()
{
    return m_model;
}

int SCPSListView::getCurrentRow()
{
    return m_currentRow;
}

bool SCPSListView::makeChildList(CSS_MAP _cssStyle)
{
    bool bRtn = true;

    if (m_model)
    {
        // Register all list items in order
        std::string sIndexing = _cssStyle[".indexing"];
        std::string sDelegate = _cssStyle[".list-item-car"];
        if (sIndexing.compare("") == 0 || sDelegate.compare("") == 0)
        {
            std::string msg = "-- makeChildList -- StyleSheet of list: " + std::string(m_id.c_str()) + " missing indexing property: .indexing or .delegate";
            LOG_ERROR(msg.c_str());
            bRtn = false;
        }
        else
        {
            std::priority_queue<std::pair<SCPSListItem*, int>, std::vector<std::pair<SCPSListItem*, int>>, Priority> itemQueue;
            std::vector<std::string> itemArr = CommonFunc::splitString(sIndexing, ';');

            for (auto item : itemArr)
            {
                auto pivot = item.find(':');
                WidgetBase* pItem = g_pCreator->createComponent(ecWidgetType::ListItem, item.substr(pivot+1), this->toWidgetInterface(), this);
                if (pItem)
                {
                    itemQueue.emplace(dynamic_cast<SCPSListItem*>(pItem), std::stoi(item.substr(0, pivot)));
                }
                else
                {
                    std::string mgs = "-- makeChildList -- Cannot create item: " + std::string(item.substr(pivot+1).c_str());
                    LOG_ERROR(mgs.c_str());
                    bRtn = false;
                    break;
                }
            }

            if (bRtn)
            {
                QList<SCPSListItem*>* itemList = m_model->getItemList();
                int index = 0;
                while(!itemQueue.empty())
                {
                    SCPSListItem* pItem = itemQueue.top().first;
                    itemQueue.pop();
                    if (pItem->onInitialize(sDelegate))
                    {
                        itemList->emplace_back(pItem);
                        this->setIndexWidget(m_model->index(index), pItem);
                    }
                    else
                    {
                        std::string msg = "-- makeChildList -- Cannot init item: " + std::string(pItem->getId().c_str());
                        LOG_ERROR(msg.c_str());
                        bRtn = false;
                        break;
                    }
                }
            }
        }
    }
    else
    {
        LOG_ERROR("Model is null or invalid!");
        bRtn = false;
    }

    return bRtn;
}

void SCPSListView::applyItemFromModel()
{
    std::string msg = "-- applyItemFromModel -- Start apply item from model to list: " + std::string(m_id.c_str());
    LOG_INFO(msg.c_str());

    if(m_model)
    {
        QList<SCPSListItem*>* itemList = m_model->getItemList();

        for (int i = 0; i < itemList->size(); i++)
        {
            SCPSListItem* item = itemList->at(i);
            if (!item)
            {
                std::string msg = "Item at index: " + std::to_string(i) + " is NULL or invalid!";
                LOG_ERROR(msg.c_str());
                continue;
            }

            this->setIndexWidget(m_model->index(i), item);
        }

        // Set startup index is 0
        this->setCurrentIndex(m_model->index(0));
    }
    else
    {
        LOG_ERROR("Model is invalid!");
    }
}

void SCPSListView::currentChanged(const QModelIndex &current, const QModelIndex &previous)
{
    SCPSListItem* pCurrentItem = dynamic_cast<SCPSListItem*>(this->indexWidget(current));
    SCPSListItem* pPreviousItem = dynamic_cast<SCPSListItem*>(this->indexWidget(previous));

    // Update focus flag of current & previous item when focus status changed.
    if (pCurrentItem && pPreviousItem)
    {
        //pCurrentItem->setFocus(true);
        //pPreviousItem->setFocus(false);
    }
    else
    {
        LOG_ERROR("-- currentChanged -- Current/Previous item is NULL or invalid!");
    }
}
