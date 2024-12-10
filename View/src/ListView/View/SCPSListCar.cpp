#include <ListView/View/SCPSListCar.h>
#include <Common/SCPSEnumDeclare.h>
#include <Common/SCPSLogger.h>
#include <Common/SCPSShareData.h>
#include <Component/SCPSFrame.h>
#include <Factory/Creator.h>

SCPSListCar::SCPSListCar(QWidget* _parent, WidgetBase* _ref, const std::string& _id) :
    QWidget(_parent),
    WidgetBase(_ref, _id)
{
    m_type = ecWidgetType::ListCar;
}

bool SCPSListCar::onInitialize(const std::string& _cssStyle)
{
    std::string sType = SCPSEnumDeclare::getInstance()->convertToWidgetTypeString(m_type);

    // Load CSS Map from CSS File
    this->loadCSSMap(_cssStyle);

    // Set main format from CSS Style
    this->initMainFormat();

    // Move widget to correct location
    this->setPosition(m_mainFormat.mTopPadding, m_mainFormat.mLeftPadding, m_mainFormat.mBottomPadding, m_mainFormat.mRightPadding);

    // Set field's number
    m_carNum = m_mainFormat.mDelegateNum;

    // Create scroll area
    if (m_mainFormat.mScrollable)
    {
        m_pScrollArea = new QScrollArea(this);
        m_pScrollArea->setFixedSize(this->size());
    }

    // Set ListItem
    this->makeChildList(m_cssMap);

    // Init List Item
    if (!this->initChilds())
    {
        LOG_ERROR("SCPSListCar::onInitialize -- Failed to init Child!");
        return false;
    }

    if (m_pScrollArea) m_pScrollArea->show();

    return true;
}

void SCPSListCar::onUpdate()
{

}

void SCPSListCar::onFinalize()
{
    // Cleanning memory
    for (auto field : m_carList)
    {
        field->onFinalize();
        SCPS_FREE_MEMORY(field)
    }
}

bool SCPSListCar::makeChildList(CSS_MAP _cssMap)
{
    bool bRtn = true;

    // Get delegate CSS style
    auto iter = _cssMap.find(".frame-car");
    WidgetBase* pChild = nullptr;
    if (iter != _cssMap.end())
    {
        for (int i = 0; i < m_carNum; i++)
        {
            pChild = g_pCreator->createComponent(ecWidgetType::Frame, (*iter).first.substr(1), this, this);
            if (pChild)
            {
                m_carList.emplace_back(pChild);
            }
            else
            {
                std::string msg = "Failed to create delegates index:" + std::to_string(i) + " in Car List";
                LOG_ERROR(msg);
                bRtn = false;
                break;
            }
        }
    }
    else
    {
        LOG_ERROR("Cannot find frame-car in CSSMAP");
        bRtn = false;
    }

    return bRtn;
}

bool SCPSListCar::initChilds()
{
    bool bRtn = true;
    if (m_carList.empty())
    {
        qDebug() << "Widget does not have any child!";
    }
    else
    {
        int i = 0;
        for (i = 0; i < m_carList.size(); i++)
        {
            SCPSFrame* pChild = dynamic_cast<SCPSFrame*>(m_carList.at(i));
            if (pChild)
            {
                std::string sCSSStyle = m_cssMap[std::string(".").append(pChild->getId())];
                if (!pChild->onInitialize(sCSSStyle))
                {
                    qDebug() << "Failed to init component " << pChild->getId().c_str();
                    pChild->onFinalize();
                    SCPS_FREE_MEMORY(pChild)
                    m_carList.removeAt(i);
                    bRtn = false;
                }

                double moveFactorY = (double)i * (pChild->height() + m_mainFormat.mSpacing);
                pChild->move(0, moveFactorY);

                // Add Widget to scroll area
                if (m_pScrollArea) m_pScrollArea->setWidget(pChild);
            }
            else
            {
                LOG_ERROR("SCPSListCar::initChilds -- Failed to get SCPSFrame* from WidgetBase*");
                // Clean child's memory
                pChild->onFinalize();
                SCPS_FREE_MEMORY(pChild)
                m_carList.removeAt(i);
                bRtn = false;
            }
        }
    }

    return bRtn;
}

WidgetBase* SCPSListCar::getCarAt(const int& _index)
{
    WidgetBase* pCar = nullptr;

    if (_index < m_carNum && _index >= 0)
    {
        pCar = m_carList.at(_index);
        if (!pCar)
        {
            std::string msg = "SCPSListCar::getCarAt -- Field at index: " + std::to_string(_index) + " is NULL or Invalid!";
            LOG_ERROR(msg);
        }
    }
    else
    {
        LOG_ERROR("SCPSListCar::getCarAt -- Index is invalid");
    }

    return pCar;
}
