#include <ListView/View/SCPSListCar.h>
#include <Common/SCPSEnumDeclare.h>
//#include <Common/SCPSLogger.h>
#include <Common/SCPSShareData.h>
#include <Component/SCPSFrame.h>
#include <Component/SCPSLabel.h>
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

    // Set origin size
    m_originWidth = this->width();
    m_originHeigh = this->height();

    // Set field's number
    m_carNum = m_mainFormat.mDelegateNum;

    // Create scroll area
    if (m_mainFormat.mScrollable)
    {
        m_pScrollArea = new QScrollArea(this->getParent()->toWidgetInterface());
        m_pScrollArea->setFixedSize(this->width() + 10, this->height());
        m_pScrollArea->move(m_mainFormat.mLeftPadding, m_mainFormat.mTopPadding);
        m_pScrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff); // Disable horizontal scrollbar
        m_pScrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);   // Disable vertical scrollbar

        // Enable kinetic (swipe) scrolling
        m_pScrollArea->setWidgetResizable(false); // Ensure the widget inside resizes properly
        QScroller::grabGesture(m_pScrollArea->viewport(), QScroller::LeftMouseButtonGesture); // For mouse-based testing
        //QScroller::grabGesture(m_pScrollArea->viewport(), QScroller::TouchGesture);          // For touch devices

        // Optional: Customize scrolling behavior (e.g., speed, friction)
        m_scroller = QScroller::scroller(m_pScrollArea->viewport());
        QScrollerProperties properties = m_scroller->scrollerProperties();
        //properties.setScrollMetric(QScrollerProperties::ScrollMetric::HorizontalOvershootPolicy, QScrollerProperties::OvershootAlwaysOff);
        //properties.setScrollMetric(QScrollerProperties::ScrollMetric::VerticalOvershootPolicy, QScrollerProperties::OvershootAlwaysOff);
        m_scroller->setScrollerProperties(properties);
        m_pScrollArea->setStyleSheet("QScrollArea { border: none; }");
        m_pScrollArea->setWidget(this);
        m_pScrollArea->show();
    }

    // Set ListItem
    this->makeChildList(m_cssMap);

    // Init List Item
    if (!this->initChilds())
    {
        LOG_ERROR("SCPSListCar::onInitialize -- Failed to init Child!");
        return false;
    }


    return true;
}

void SCPSListCar::onUpdate()
{
    // If Car Num has changed
    if (m_carList.size() != m_carNum)
    {
        // Update m_carNum
        m_carNum = m_carList.size();
        if (!m_carNum)
        {
            this->resize(this->width(), 0);
        }
        else
        {
            double eleHeigh = m_carList.at(0)->toWidgetInterface()->height();
            double totalSize = m_carNum * eleHeigh + (m_carNum - 1) * m_mainFormat.mSpacing;
            this->resize(this->width(), totalSize);
        }
    }
}

void SCPSListCar::onFinalize()
{
    // Cleanning memory
    for (auto field : m_carList)
    {
        field->onFinalize();
        SCPS_FREE_MEMORY(field)
    }

    SCPS_FREE_MEMORY(m_pScrollArea)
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
        double totalHeigh = 0;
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
                totalHeigh += (pChild->height() + m_mainFormat.mSpacing);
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

        // Resize List upto actual element in list
        this->resize(this->width(), totalHeigh);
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

bool SCPSListCar::addNewCar(WidgetBase* _newCar)
{
    bool bRtn = true;
    if (!_newCar || _newCar->getId().compare("frame-car") != 0)
    {
        LOG_ERROR("SCPSListCar::addNewCar -- New Car is NULL or Invalid!");
        bRtn = false;
    }
    else
    {
        std::string sCSSStyle = m_cssMap[std::string(".").append(_newCar->getId())];
        if (!_newCar->onInitialize(sCSSStyle))
        {
            qDebug() << "Failed to init component " << _newCar->getId().c_str();
            _newCar->onFinalize();
            SCPS_FREE_MEMORY(_newCar)
            bRtn = false;
        }

        double moveFactorY = (double)m_carNum * (_newCar->toWidgetInterface()->height() + m_mainFormat.mSpacing);
        _newCar->toWidgetInterface()->move(0, moveFactorY);

        // If New Car is valid -> Add new Car into List
        m_carList.emplace_back(_newCar);
    }
    
    return bRtn;
}

bool SCPSListCar::addNewCar(const std::string& _licensePlate, const std::string& _brand, const bool& _bApproval)
{
    bool bRtn = true;
    WidgetBase* pNewCar = g_pCreator->createComponent(ecWidgetType::Frame, "frame-car", this->toWidgetInterface(), this);

    // Resize list to origin size before add new element
    this->resize(m_originWidth, m_originHeigh);

    if (pNewCar)
    {
        std::string sCSSStyle = m_cssMap[std::string(".").append(pNewCar->getId())];
        if (!pNewCar->onInitialize(sCSSStyle))
        {
            qDebug() << "Failed to init component " << pNewCar->getId().c_str();
            pNewCar->onFinalize();
            SCPS_FREE_MEMORY(pNewCar)
            bRtn = false;
        }
        double newCarItemHeight = pNewCar->toWidgetInterface()->height();
        double moveFactorY = (double)m_carNum * (newCarItemHeight + m_mainFormat.mSpacing);
        pNewCar->toWidgetInterface()->move(0, moveFactorY);
    }
    else
    {
        LOG_ERROR("Failed to alocated New Car memory!");
        bRtn = false;
    }

    if (bRtn)
    {
        WidgetBase* pWidget = nullptr;

        // Set Information for new Car
        pWidget = pNewCar->getChild(ID_MY_CAR_ELEMENT_LICENSE_PLATE);
        dynamic_cast<SCPSLabel*>(pWidget)->setText(QString(_licensePlate.c_str()));
        pWidget = pNewCar->getChild(ID_MY_CAR_ELEMENT_BRAND);
        std::string sBrand = "Brand: " + _brand;
        dynamic_cast<SCPSLabel*>(pWidget)->setText(QString(sBrand.c_str()));
        pWidget = pNewCar->getChild(ID_MY_CAR_ELEMENT_APPROVAL);
        std::string sApproval = _bApproval ? "Approved" : "Not Approved";
        dynamic_cast<SCPSLabel*>(pWidget)->setText(QString(sApproval.c_str()));

        // If New Car is valid -> Add new Car into List
        m_carList.emplace_back(pNewCar);
        stCarInfo carInfor;
        carInfor.mLicensePlate = _licensePlate;
        carInfor.mBrand = _brand;
        carInfor.mIsApproved = _bApproval ? "Approved" : "Not Approved";

        std::vector<stCarInfo> vCarInfor = SharedData::getInstance()->getDBCarInformation();
        vCarInfor.emplace_back(carInfor);
        SharedData::getInstance()->setDBCarInformation(vCarInfor);
    }

    return bRtn;
}

bool SCPSListCar::addNewCar(stBookingRecord _bookingRecord)
{
    bool bRtn = true;
    WidgetBase* pNewCar = g_pCreator->createComponent(ecWidgetType::Frame, "frame-car", this->toWidgetInterface(), this);

    // Resize list to origin size before add new element
    this->resize(m_originWidth, m_originHeigh);

    if (pNewCar)
    {
        std::string sCSSStyle = m_cssMap[std::string(".").append(pNewCar->getId())];
        if (!pNewCar->onInitialize(sCSSStyle))
        {
            qDebug() << "Failed to init component " << pNewCar->getId().c_str();
            pNewCar->onFinalize();
            SCPS_FREE_MEMORY(pNewCar)
                bRtn = false;
        }
        double newCarItemHeight = pNewCar->toWidgetInterface()->height();
        double moveFactorY = (double)m_carNum * (newCarItemHeight + m_mainFormat.mSpacing);
        pNewCar->toWidgetInterface()->move(0, moveFactorY);
    }
    else
    {
        LOG_ERROR("Failed to alocated New Car memory!");
        bRtn = false;
    }

    if (bRtn)
    {
        WidgetBase* pWidget = nullptr;

        // Set Information for new Car
        pWidget = pNewCar->getChild(ID_MY_BOOKNG_LABEL_LICENSE_PLATE);
        dynamic_cast<SCPSLabel*>(pWidget)->setText(QString(_bookingRecord.mLicensePlate.c_str()));

        pWidget = pNewCar->getChild(ID_MY_BOOKNG_LABEL_PARKING_SPOTID);
        std::string sParkingSpotID = "ParkingSpotID - " + _bookingRecord.mParkingSpotID;
        dynamic_cast<SCPSLabel*>(pWidget)->setText(sParkingSpotID.c_str());

        pWidget = pNewCar->getChild(ID_MY_BOOKNG_LABEL_EXPIRED_TIME);
        std::string sExpiredTime = "Expiry Time: " + _bookingRecord.calculateExpiredTime();
        dynamic_cast<SCPSLabel*>(pWidget)->setText(sExpiredTime.c_str());

        pWidget = pNewCar->getChild(ID_MY_BOOKNG_LABEL_STATUS_PARKING);
        dynamic_cast<SCPSLabel*>(pWidget)->setText("Status: Paid");

        pWidget = pNewCar->getChild(ID_MY_BOOKNG_LABEL_EXPIRED_STATUS);
        QDateTime dateTime = QDateTime::fromString(_bookingRecord.calculateExpiredTime().c_str(), DB_TIME_FORMAT);
        std::string sStatus = (dateTime < QDateTime::currentDateTime()) ? "Yes" : "No";
        std::string sExpiredStatus = "Expired: " + sStatus;
        dynamic_cast<SCPSLabel*>(pWidget)->setText(sExpiredStatus.c_str());

        pWidget = pNewCar->getChild(ID_MY_BOOKNG_LABEL_TIME_START);
        QDateTime startTime = QDateTime::fromString(_bookingRecord.mStartTime.c_str(), DB_TIME_FORMAT);
        std::string sStartTime = startTime.toString(DB_TIME_BOOKING_RECORD).toStdString();
        dynamic_cast<SCPSLabel*>(pWidget)->setText(sStartTime.c_str());

        // If New Car is valid -> Add new Car into List
        m_carList.emplace_back(pNewCar);
    }

    return bRtn;
}

bool SCPSListCar::addNewCar(stInvoice _invoice)
{
    bool bRtn = true;
    WidgetBase* pNewCar = g_pCreator->createComponent(ecWidgetType::Frame, "frame-car", this->toWidgetInterface(), this);

    // Resize list to origin size before add new element
    this->resize(m_originWidth, m_originHeigh);

    if (pNewCar)
    {
        std::string sCSSStyle = m_cssMap[std::string(".").append(pNewCar->getId())];
        if (!pNewCar->onInitialize(sCSSStyle))
        {
            qDebug() << "Failed to init component " << pNewCar->getId().c_str();
            pNewCar->onFinalize();
            SCPS_FREE_MEMORY(pNewCar)
                bRtn = false;
        }
        double newCarItemHeight = pNewCar->toWidgetInterface()->height();
        double moveFactorY = (double)m_carNum * (newCarItemHeight + m_mainFormat.mSpacing);
        pNewCar->toWidgetInterface()->move(0, moveFactorY);
    }
    else
    {
        LOG_ERROR("Failed to alocated New Car memory!");
        bRtn = false;
    }

    if (bRtn)
    {
        WidgetBase* pWidget = nullptr;

        // Set Information for new Car
        pWidget = pNewCar->getChild(ID_INVOICE_LABEL_INVOICE_ID);
        std::string sInvoiceID = "Invoice: " + _invoice.mInvoiceID;
        dynamic_cast<SCPSLabel*>(pWidget)->setText(sInvoiceID.c_str());

        pWidget = pNewCar->getChild(ID_INVOICE_LABEL_BOOKING_ID);
        std::string sBookingID = "BookingID: " + _invoice.mBookingID;
        dynamic_cast<SCPSLabel*>(pWidget)->setText(sBookingID.c_str());

        pWidget = pNewCar->getChild(ID_INVOICE_LABEL_AMOUNT);
        std::string sAmount = _invoice.mAmount + "000 VND";
        dynamic_cast<SCPSLabel*>(pWidget)->setText(sAmount.c_str());

        pWidget = pNewCar->getChild(ID_INVOICE_LABEL_PAYMENT_STATUS);
        std::string payStatus = _invoice.mPaymentStatus == "1" ? "Paid" : "Not Paid";
        dynamic_cast<SCPSLabel*>(pWidget)->setText(payStatus.c_str());

        // If New Car is valid -> Add new Car into List
        m_carList.emplace_back(pNewCar);
    }

    return bRtn;
}

void SCPSListCar::removeCar(WidgetBase* _car)
{
    for (auto iter = m_carList.begin(); iter != m_carList.end(); iter++)
    {
        if (*iter == _car)
        {
            (*iter)->onFinalize();
            m_carList.erase(iter);
            SCPS_FREE_MEMORY((*iter))
        }
    }
}

void SCPSListCar::removeCar(const std::string& _lisencePlate)
{
    for (auto car : m_carList)
    {
        SCPSLabel* pWidget = dynamic_cast<SCPSLabel*>(car->getChild(ID_MY_CAR_ELEMENT_LICENSE_PLATE));
        if (pWidget->text().toStdString().compare(_lisencePlate) == 0)
        {
            car->onFinalize();
            int index = m_carList.indexOf(car);
            m_carList.removeAt(index);
            SCPS_FREE_MEMORY(car)
        }
    }
}

void SCPSListCar::removeCarAt(const int& _index)
{
    if (_index >= 0 && _index < m_carNum)
    {
        WidgetBase* pWidget = m_carList.at(_index);
        if (pWidget)
        {
            SCPSFrame* carItem = dynamic_cast<SCPSFrame*>(pWidget);
            std::string licenseplate = dynamic_cast<SCPSLabel*>(carItem->getChild(ID_MY_CAR_ELEMENT_LICENSE_PLATE))->text().toStdString();
            std::vector<stCarInfo> carInfor = SharedData::getInstance()->getDBCarInformation();
            for (auto iter = carInfor.begin(); iter != carInfor.end(); iter++)
            {
                if (iter->mLicensePlate.compare(licenseplate) == 0)
                {
                    carInfor.erase(iter);
                    break;
                }
            }
            SharedData::getInstance()->setDBCarInformation(carInfor);
            pWidget->onFinalize();
            SCPS_FREE_MEMORY(pWidget);
            m_carList.removeAt(_index);
            for (int i = _index; i < m_carList.size(); i++)
            {
                // Move each widget up to replace to removed one
                pWidget = m_carList.at(i);
                double currentY = pWidget->toWidgetInterface()->y();
                double currentHeight = pWidget->toWidgetInterface()->height();
                pWidget->toWidgetInterface()->move(0, currentY - currentHeight - m_mainFormat.mSpacing);
            }
        }
    }
}

int SCPSListCar::carIndex(WidgetBase* _pCar)
{
    if (!_pCar)
    {
        LOG_ERROR("Widget is NULL or Invalid!");
        return -1;
    }

    return m_carList.indexOf(_pCar);
}

void SCPSListCar::refreshList(QList<stBookingRecord> _bookingRecordList)
{
    this->reset();
    for (auto bookingRecord : _bookingRecordList)
    {
        this->addNewCar(bookingRecord);
        this->onUpdate();
    }
}

void SCPSListCar::refreshList(QList<stInvoice> _invoiceList)
{
    this->reset();
    for (auto invoice : _invoiceList)
    {
        this->addNewCar(invoice);
        this->onUpdate();
    }
}

void SCPSListCar::reset()
{
    // Cleanning memory
    for (auto field : m_carList)
    {
        field->onFinalize();
        SCPS_FREE_MEMORY(field)
    }

    m_carList.clear();
    QList<WidgetBase*>().swap(m_carList);
    m_carNum = 0;
}
