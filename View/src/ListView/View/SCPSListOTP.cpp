#include <ListView/View/SCPSListOTP.h>
#include <Common/SCPSEnumDeclare.h>
//#include <Common/SCPSLogger.h>
#include <Common/SCPSShareData.h>
#include <Component/SCPSTextField.h>
#include <Factory/Creator.h>

SCPSListOTP::SCPSListOTP(QWidget* _parent, WidgetBase* _ref, const std::string& _id) :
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
        for (int i = 0; i < m_fieldNum + 1; i++)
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
        int i = 0;
        for (i = 0; i < m_fields.size(); i++)
        {
            SCPSTextField* pChild = dynamic_cast<SCPSTextField*>(m_fields.at(i));
            if (pChild)
            {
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

                //Connect signal to handle auto update focus whenever textChanged
                QObject::connect(pChild, &QLineEdit::textEdited, this, [=]()
                    {
                        autoFocusNext(pChild);
                    });

                QObject::connect(pChild, &SCPSTextField::backSpacePressed, this, [=]()
                    {
                        autoFocusPrev(pChild);
                    });

                // Disbale focusIn by Mouse Press or Tapping
                pChild->setFocusPolicy(Qt::TabFocus);
            }
            else
            {
                LOG_ERROR("SCPSListOTP::initChilds -- Failed to get SCPSTextField* from WidgetBase*");
                // Clean child's memory
                pChild->onFinalize();
                SCPS_FREE_MEMORY(pChild)
                m_fields.removeAt(i);
                bRtn = false;
            }
        }

        // Hide the last temp OTP field
        m_fields.at(i - 1)->toWidgetInterface()->move(9999, 0);
    }

    return bRtn;
}

void SCPSListOTP::autoFocusNext(WidgetBase* _pWidget)
{
    int size = m_fields.size();
    SCPSTextField* pField = dynamic_cast<SCPSTextField*>(_pWidget);

    if (pField)
    {
        std::string sFieldValue = pField->text().toStdString();
        // If field was input by user and field is not the last field
        if (sFieldValue.compare("") != 0 && m_currentFocusIdx < size - 1)
        {
            m_currentFocusIdx++;
            SCPSTextField* pNextField = dynamic_cast<SCPSTextField*>(m_fields.at((long long)m_currentFocusIdx)->toWidgetInterface());
            // Set focus to the next field in list
            pNextField->setFocus();

            // Only Update Otp value if current focus is not the last one (The temp field is hidden)
            std::string sOtpVal = SharedData::getInstance()->getOTPValue();
            sOtpVal[m_currentFocusIdx - 1] = '0' + std::stoi(sFieldValue);
            SharedData::getInstance()->setOTPValue(sOtpVal);
        }
    }
    else
    {
        LOG_ERROR("Cannot convert WidgetBase* to SCPSTextField*!");
    }
}

void SCPSListOTP::autoFocusPrev(WidgetBase* _pWidget)
{
    int size = m_fields.size();
    SCPSTextField* pField = dynamic_cast<SCPSTextField*>(_pWidget);

    if (pField)
    {
        // Handle for BackSpace key pressed
        if (m_currentFocusIdx > 0)
        {
            m_currentFocusIdx--;
            // Set focus to the previous field in list if user press backspace
            SCPSTextField* pPrevField = dynamic_cast<SCPSTextField*>(m_fields.at(m_currentFocusIdx)->toWidgetInterface());
            pPrevField->setFocus();
            pPrevField->setText("");
            // Update Otp value
            std::string sOtpVal = SharedData::getInstance()->getOTPValue();
            sOtpVal[m_currentFocusIdx] = 'X'; // Set Otp char at _index to Unknown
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


WidgetBase* SCPSListOTP::getFieldAt(const int& _index)
{
    WidgetBase* pField = nullptr;

    if (_index < m_fieldNum && _index >= 0)
    {
        pField = m_fields.at(_index);
        if (!pField)
        {
            std::string msg = "SCPSListOTP::getFieldAt -- Field at index: " + std::to_string(_index) + " is NULL or Invalid!";
            LOG_ERROR(msg);
        }
    }
    else
    {
        LOG_ERROR("SCPSListOTP::getFieldAt -- Index is invalid");
    }

    return pField;
}

void SCPSListOTP::clearOTP()
{
    for (auto field : m_fields)
    {
        SCPSTextField* pField = dynamic_cast<SCPSTextField*>(field);
        if (pField)
        {
            // Clear text in OTP fields
            pField->setText("");
        }
        else
        {
            LOG_ERROR("Failed to get pointer SCPSTextField from OTP Field!");
        }
    }

    // Set value OTP in SharedData to default
    SharedData::getInstance()->setOTPValue("XXXX");

    // Set focus to first field
    m_currentFocusIdx = 0;
    m_fields.at(m_currentFocusIdx)->toWidgetInterface()->setFocus();
}
