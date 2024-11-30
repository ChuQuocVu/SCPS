#include <ListView/View/SCPSListOTP.h>
#include <Common/SCPSEnumDeclare.h>
#include <Common/SCPSLogger.h>
#include <Common/SCPSShareData.h>
#include <Component/SCPSTextField.h>
#include <Factory/Creator.h>

SCPSListOTP::SCPSListOTP(QWidget *_parent, WidgetBase *_ref, const std::string &_id) :
    QWidget(_parent),
    WidgetBase(_ref, _id)
{
    m_type = ecWidgetType::ListOTP;
}

bool SCPSListOTP::onInitialize(const std::string & _cssStyle)
{
    std::string sType = SCPSEnumDeclare::getInstance()->convertToWidgetTypeString(m_type);

    // Load CSS Map from CSS File
    this->loadCSSMap(_cssStyle);

    // Set main format from CSS Style
    this->initMainFormat();

    // Move widget to correct location
    this->setPosition(m_mainFormat.mTopPadding, m_mainFormat.mLeftPadding, m_mainFormat.mBottomPadding, m_mainFormat.mRightPadding);

    // Set field's number
    m_fieldNum = m_mainFormat.mDelegateNum;

    // Set ListItem
    this->makeChildList(m_cssMap);

    // Init List Item
    if (!this->initChilds())
    {
        LOG_ERROR("SCPSListOTP::onInitialize -- Failed to init Child!");
        return false;
    }

    return true;
}

void SCPSListOTP::onUpdate()
{

}

void SCPSListOTP::onFinalize()
{
    // Cleanning memory
    for (auto field : m_fields)
    {
        field->onFinalize();
        SCPS_FREE_MEMORY(field)
    }
}

bool SCPSListOTP::makeChildList(CSS_MAP _cssMap)
{
    bool bRtn = true;

    // Get delegate CSS style
    auto iter = _cssMap.find(".textField-otp");
    WidgetBase* pChild = nullptr;
    if (iter != _cssMap.end())
    {
        for (int i = 0; i < m_fieldNum; i++)
        {
            pChild = g_pCreator->createComponent(ecWidgetType::TextField, (*iter).first.substr(1), this, this);
            if (pChild)
            {
                m_fields.emplace_back(pChild);
            }
            else
            {
                std::string msg = "Failed to create delegates index:" + std::to_string(i) + " in OTP List";
                LOG_ERROR(msg);
                bRtn = false;
                break;
            }
        }
    }
    else
    {
        LOG_ERROR("Cannot find textField-otp in CSSMAP");
        bRtn = false;
    }
    
    return bRtn;
}

bool SCPSListOTP::initChilds()
{
    bool bRtn = true;
    if (m_fields.empty())
    {
        qDebug() << "Widget does not have any child!";
    }
    else
    {
        for (int i = 0; i < m_fields.size(); i++)
        {
            SCPSTextField* pChild = dynamic_cast<SCPSTextField*>(m_fields.at(i));
            std::string sCSSStyle = m_cssMap[std::string(".").append(pChild->getId())];
            if (!pChild->onInitialize(sCSSStyle))
            {
                qDebug() << "Failed to init component " << pChild->getId().c_str();
                pChild->onFinalize();
                SCPS_FREE_MEMORY(pChild)
                m_fields.removeAt(i);
                bRtn = false;
            }

            // Calculate move factor (Move by x) of each field in OTP List (List expand horizontal)
            /*
                w: Field's width
                s: Spacing
                    w
                |<---->|
                 ______       ______        ______
                |      |  s  |      |      |      |
                |   9  |<--->|   6  |      |   7  |
                |______|     |______|      |______|
            */
            double moveFactorX = (double)i * (pChild->width() + m_mainFormat.mSpacing);
            pChild->move(moveFactorX, 0);

            // Connect signal to handle auto update focus whenever textChanged
            QObject::connect(pChild, &QLineEdit::textChanged, this, [=]()
                {
                    autoFocus(pChild, i);
                });
        }
    }

    return bRtn;
}

void SCPSListOTP::autoFocus(WidgetBase* _pWidget, const int& _index)
{
    int size = m_fields.size();
    SCPSTextField* pField = dynamic_cast<SCPSTextField*>(_pWidget);

    if (pField)
    {
        std::string sFieldValue = pField->text().toStdString();
        // If field was input by user and field is not the last field
        if (sFieldValue.compare("") != 0 && _index < (size - 1))
        {
            // Set focus to the next field in list
            m_fields.at((long)(_index + 1))->toWidgetInterface()->setFocus();

            // Update Otp value
            std::string sOtpVal = SharedData::getInstance()->getOTPValue();
            sOtpVal[_index] = '0' + std::stoi(sFieldValue);
            SharedData::getInstance()->setOTPValue(sOtpVal);
        }
        else if (sFieldValue.compare("") == 0 && _index > 0)
        {
            // Set focus to the previous field in list if user press backspace
            m_fields.at((long)(_index - 1))->toWidgetInterface()->setFocus();

            // Update Otp value
            std::string sOtpVal = SharedData::getInstance()->getOTPValue();
            sOtpVal[_index] = 'X'; // Set Otp char at _index to Unknown
            SharedData::getInstance()->setOTPValue(sOtpVal);
        }
        else
        {
            // No action
        }
    }
    else
    {
        LOG_ERROR("Cannot convert WidgetBase* to SCPSTextField*!");
    }
}
