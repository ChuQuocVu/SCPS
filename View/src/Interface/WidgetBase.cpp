#include <Interface/WidgetBase.h>
#include <Component/SCPSFrame.h>
#include <Component/SCPSScene.h>
#include <Component/SCPSLabel.h>
#include <Component/SCPSButton.h>
#include <Component/SCPSTextField.h>
#include <ListView/View/SCPSListOTP.h>
#include <Factory/Creator.h>
#include <Common/SCPSResource.h>
#include <Common/SCPSEnumDeclare.h>
#include <ListView/View/SCPSListView.h>
#include <ListView/View/SCPSListCar.h>
#include <ListView/Delegate/SCPSListItem.h>

WidgetBase::~WidgetBase()
{
}

void WidgetBase::setPosition(const double &_top, const double &_left, const double &_bottom, const double &_right)
{
    double parentWidth = m_parent->toWidgetInterface()->width();
    double parentHeigh = m_parent->toWidgetInterface()->height();

    double parentFigmaWidth = (m_parent->getType() == ecWidgetType::Scene) ? m_parent->m_mainFormat.mFigmaWidth : parentWidth;
    double parentFigmaHeight = (m_parent->getType() == ecWidgetType::Scene) ? m_parent->m_mainFormat.mFigmaHeigh : parentHeigh;

    // Get dynamic align base on actual device size
    double left_align = (parentWidth * _left) / parentFigmaWidth;
    double right_align = (parentWidth * _right) / parentFigmaWidth;
    double top_align = (parentHeigh * _top) / parentFigmaHeight;
    double bottom_align = (parentHeigh * _bottom) / parentFigmaHeight;

    // Get width, height of widget
    double dynamicWidth = parentWidth - left_align - right_align;
    double dynamicHeight = parentHeigh - top_align - bottom_align;

    // Set widget location
    toWidgetInterface()->setGeometry(left_align, top_align, dynamicWidth, dynamicHeight);
}

void WidgetBase::fitToScreen()
{
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenGeometry = screen->availableGeometry();

    // Set the size of the main window to fit the screen
    toWidgetInterface()->resize(screenGeometry.width(), screenGeometry.height());

    // Optionally, move the window to the top-left corner of the screen
    toWidgetInterface()->move(0, 0);
}

void WidgetBase::setZOder(const std::string &_zString)
{
    if (_zString.compare("raise") == 0)
    {
        toWidgetInterface()->raise();
    }
}

QWidget *WidgetBase::toWidgetInterface()
{
    QWidget *pWidget = nullptr;
    switch (m_type)
    {
    case ecWidgetType::Scene:
    {
        pWidget = dynamic_cast<SCPSScene *>(this);
        break;
    }
    case ecWidgetType::Frame:
    {
        pWidget = dynamic_cast<SCPSFrame *>(this);
        break;
    }
    case ecWidgetType::Button:
    {
        pWidget = dynamic_cast<SCPSButton *>(this);
        break;
    }
    case ecWidgetType::Label:
    {
        pWidget = dynamic_cast<SCPSLabel *>(this);
        break;
    }
    case ecWidgetType::ListOTP:
    {
        pWidget = dynamic_cast<SCPSListOTP *>(this);
        break;
    }
    case ecWidgetType::ListCar:
    {
        pWidget = dynamic_cast<SCPSListCar *>(this);
        break;
    }
    case ecWidgetType::ListView:
    {
        pWidget = dynamic_cast<SCPSListView *>(this);
        break;
    }
    case ecWidgetType::ListItem:
    {
        pWidget = dynamic_cast<SCPSListItem *>(this);
        break;
    }
    case ecWidgetType::TextField:
    {
        pWidget = dynamic_cast<SCPSTextField *>(this);
        break;
    }
    default:
        qDebug() << "Unknown type!";
        break;
    }

    return pWidget;
}

WidgetBase *WidgetBase::toWidgetBaseInterface(QWidget *_widget, const ecWidgetType &_type)
{
    WidgetBase *pRef = nullptr;

    switch (_type)
    {
    case ecWidgetType::Scene:
    {
        pRef = dynamic_cast<SCPSScene *>(_widget);
        break;
    }
    case ecWidgetType::Frame:
    {
        pRef = dynamic_cast<SCPSFrame *>(_widget);
        break;
    }
    case ecWidgetType::Button:
    {
        pRef = dynamic_cast<SCPSButton *>(_widget);
        break;
    }
    case ecWidgetType::Label:
    {
        pRef = dynamic_cast<SCPSLabel *>(_widget);
        break;
    }
    case ecWidgetType::ListView:
    {
        pRef = dynamic_cast<SCPSListView *>(_widget);
        break;
    }
    case ecWidgetType::ListItem:
    {
        pRef = dynamic_cast<SCPSListItem *>(_widget);
        break;
    }
    case ecWidgetType::TextField:
    {
        pRef = dynamic_cast<SCPSTextField *>(_widget);
        break;
    }
    default:
        qDebug() << "Unknown type!";
        break;
    }

    return pRef;
}

bool WidgetBase::makeChildList(CSS_MAP _cssMap)
{
    if (_cssMap.empty())
    {
        qDebug() << "CSS Map is empty!";
        return false;
    }

    for (auto pair : _cssMap)
    {
        if (pair.first.compare(".main") == 0)
        {
            continue;
        }
        WidgetBase *child = nullptr;
        std::string sPivotStr = "type: ";
        int nFirstTypeIdx = pair.second.find(sPivotStr);
        if (nFirstTypeIdx == std::string::npos)
        {
            qDebug() << "CSS format missing 'Type' property!";
            return false;
        }

        int nFirstSemiColIdx = pair.second.find(";");
        // Get type of Component as string
        std::string sCheckType = pair.second.substr(nFirstTypeIdx + sPivotStr.length(), nFirstSemiColIdx - nFirstTypeIdx - sPivotStr.length());

        // Create child widget base on it's specified type
        if (sCheckType.compare("Frame") == 0)
        {
            child = g_pCreator->createComponent(ecWidgetType::Frame, pair.first.substr(1), this->toWidgetInterface(), this);
        }
        else if (sCheckType.compare("Scene") == 0)
        {
            child = g_pCreator->createComponent(ecWidgetType::Scene, pair.first.substr(1), this->toWidgetInterface(), this);
        }
        else if (sCheckType.compare("Button") == 0)
        {
            child = g_pCreator->createComponent(ecWidgetType::Button, pair.first.substr(1), this->toWidgetInterface(), this);
        }
        // vuchu: Currently, Image and Label widget are cheated as the same
        else if (sCheckType.compare("Label") == 0)
        {
            child = g_pCreator->createComponent(ecWidgetType::Label, pair.first.substr(1), this->toWidgetInterface(), this);
        }
        else if (sCheckType.compare("TextField") == 0)
        {
            child = g_pCreator->createComponent(ecWidgetType::TextField, pair.first.substr(1), this->toWidgetInterface(), this);
        }
        else if (sCheckType.compare("ListOTP") == 0)
        {
            child = g_pCreator->createComponent(ecWidgetType::ListOTP, pair.first.substr(1), this->toWidgetInterface(), this);
        }
        else if (sCheckType.compare("ListCar") == 0)
        {
            child = g_pCreator->createComponent(ecWidgetType::ListCar, pair.first.substr(1), this->toWidgetInterface(), this);
        }
        else
        {
            qDebug() << "Style is missing type property!";
            return false;
        }

        if (child)
        {
            m_childs.push_back(child);
        }
    }

    return true;
}

bool WidgetBase::initChilds()
{
    bool bRtn = true;
    if (m_childs.empty())
    {
        qDebug() << "Widget does not have any child!";
    }
    else
    {
        for (int i = 0; i < m_childs.size(); i++)
        {
            WidgetBase *pChild = m_childs.at(i);
            std::string sCSSStyle = m_cssMap[std::string(".").append(pChild->m_id)];
            if (!pChild->onInitialize(sCSSStyle))
            {
                qDebug() << "Failed to init component " << pChild->m_id.c_str();
                pChild->onFinalize();
                SCPS_FREE_MEMORY(pChild)
                m_childs.removeAt(i);
                bRtn = false;
            }
        }
    }

    return bRtn;
}

QString WidgetBase::readContentFromFile(const std::string &_filePath)
{
    QFile *pCSSFile = new QFile(QString(_filePath.c_str()));
    QTextStream *pTextStream = nullptr;
    QString styleSheet = QString("");

    // Tring to open CSS file
    if (!pCSSFile->open(QFile::Text | QFile::ReadOnly))
    {
        // If open file css failed -> return error
        qDebug() << "Failed to open CSS file!";
    }
    else
    {
        // If open file css successfully -> Read all contents in css file and set into styleSheet
        pTextStream = new QTextStream(pCSSFile);
        styleSheet = pTextStream->readAll();
        if ("" == styleSheet)
        {
            qDebug() << "StyleSheet is Empty! CSS file is empty or something went wrong while read StyleSheet!";
        }
        pCSSFile->close();
    }

    // Free memory
    SCPS_FREE_MEMORY(pCSSFile)
    SCPS_FREE_MEMORY(pTextStream)

    return styleSheet;
}

void WidgetBase::loadCSSMap(const std::string &_filePath)
{
    QRegularExpression ruleRegex(CSS_REGEX_RULE);
    QRegularExpressionMatchIterator iter = ruleRegex.globalMatch(QString(_filePath.c_str()));

    while (iter.hasNext())
    {
        QRegularExpressionMatch matchCase = iter.next();
        std::string selector = matchCase.captured(1).trimmed().toStdString();
        std::string rule = matchCase.captured(2).trimmed().toStdString();
        m_cssMap.emplace(selector, rule);

        // Set mainStyle for this format
        if (selector.compare(".main") == 0)
        {
            m_mainStyle = rule;
        }
    }
}

void WidgetBase::initMainFormat()
{
    if (m_type == ecWidgetType::Scene)
    {
        this->toWidgetInterface()->setStyleSheet("background-color: #FAFAFA;");
        return;
    }

    std::vector<std::string> properties = CommonFunc::splitString(m_mainStyle, ';');
    for (auto prop : properties)
    {
        std::vector<std::string> vTemp = CommonFunc::splitString(prop, ':');
        if (vTemp.at(0).compare("type") == 0)
        {
            continue;
        }

        if (vTemp.at(0).compare("padding") == 0)
        {
            std::vector<std::string> paddingArr = CommonFunc::splitString(vTemp.at(1), ' ');
            m_mainFormat.mTopPadding = std::stod(paddingArr.at(ePaddingIndex::Top));
            m_mainFormat.mLeftPadding = std::stod(paddingArr.at(ePaddingIndex::Left));
            m_mainFormat.mBottomPadding = std::stod(paddingArr.at(ePaddingIndex::Bottom));
            m_mainFormat.mRightPadding = std::stod(paddingArr.at(ePaddingIndex::Right));
        }
        else if (vTemp.at(0).compare("color") == 0)
        {
            m_mainFormat.mTextColor = vTemp.at(1);
        }
        else if (vTemp.at(0).compare("text-align") == 0)
        {
            if (vTemp.at(1).compare("center") == 0)
            {
                m_mainFormat.mTextAlign = Qt::AlignHCenter;
            }
            else if (vTemp.at(1).compare("left") == 0)
            {
                m_mainFormat.mTextAlign = Qt::AlignLeft;
            }
            else if (vTemp.at(1).compare("right") == 0)
            {
                m_mainFormat.mTextAlign = Qt::AlignRight;
            }
            else
            {
                qDebug() << "Alignment " << vTemp.at(1).c_str() << " does not support yet!";
            }
        }
        else if (vTemp.at(0).compare("font-size") == 0)
        {
            m_mainFormat.mFontSize = std::stod(vTemp.at(1));
        }
        else if (vTemp.at(0).compare("font-type") == 0)
        {
            m_mainFormat.mFontType = vTemp.at(1);
        }
        else if (vTemp.at(0).compare("font-family") == 0)
        {
            m_mainFormat.mFontFamily = RESOURCE_PREFIX + std::string("Fonts/") + vTemp.at(1);
        }
        else if (vTemp.at(0).compare("content") == 0)
        {
            m_mainFormat.mContent = vTemp.at(1);
        }
        else if (vTemp.at(0).compare("place-content") == 0)
        {
            m_mainFormat.mPlaceContent = vTemp.at(1);
        }
        else if (vTemp.at(0).compare("z-oder") == 0)
        {
            m_mainFormat.mZ_Oder = vTemp.at(1);
        }
        else if (vTemp.at(0).compare("figma-size") == 0)
        {
            std::vector<std::string> tokens = CommonFunc::splitString(vTemp.at(1), ' ');
            m_mainFormat.mFigmaWidth = std::stod(tokens.at(0));
            m_mainFormat.mFigmaHeigh = std::stod(tokens.at(1));
        }
        else if (vTemp.at(0).compare("type-textField") == 0)
        {
            if (vTemp.at(1) == "password")
            {
                m_mainFormat.mTypeTextField = QLineEdit::Password;
            }
        }
        else if (vTemp.at(0).compare("visibility") == 0)
        {
            if (vTemp.at(1) == "true")
            {
                m_mainFormat.mVisible = true;
            }
            else
            {
                m_mainFormat.mVisible = false;
            }
        }
        else if (vTemp.at(0).compare("content-text") == 0)
        {
            m_mainFormat.mContentButton = vTemp.at(1);
        }
        else if (vTemp.at(0).compare("readOnly") == 0)
        {
            if (vTemp.at(1) == "true")
            {
                m_mainFormat.mReadOnly = true;
            }
            else
            {
                m_mainFormat.mReadOnly = false;
            }
        }
        else if (vTemp.at(0).compare("validator") == 0)
        {
            m_mainFormat.mValidator = vTemp.at(1);
        }
        else if (vTemp.at(0).compare("max-length") == 0)
        {
            m_mainFormat.mMaxLength = std::stoi(vTemp.at(1));
        }
        else if (vTemp.at(0).compare("spacing") == 0)
        {
            m_mainFormat.mSpacing = std::stod(vTemp.at(1));
        }
        else if (vTemp.at(0).compare("delegate-num") == 0)
        {
            m_mainFormat.mDelegateNum = std::stoi(vTemp.at(1));
        }
        else if (vTemp.at(0).compare("clickable") == 0)
        {
            m_mainFormat.mClickable = (vTemp.at(1).compare("true") == 0) ? true : false;
        }
        else if (vTemp.at(0).compare("scroll") == 0)
        {
            m_mainFormat.mScrollable = (vTemp.at(1).compare("true") == 0) ? true : false;
        }
        else if (vTemp.at(0).compare("wrap") == 0)
        {
            m_mainFormat.mWrapable = (vTemp.at(1).compare("true") == 0) ? true : false;
        }
        else
        {
            qDebug() << "Invalid propety!" << vTemp.at(0).c_str();
        }
    }
}

stFormat WidgetBase::getMainFormat()
{
    return m_mainFormat;
}

void WidgetBase::setMainFormat(const stFormat &_format)
{
    m_mainFormat = _format;
}

bool WidgetBase::makeStyleSheet()
{
    std::string qssFullPath = SCPSResource::getInstance()->getQSSPath(m_type, m_id);
    bool bRtn = true;

    QTextStream *pQSSTextStream = nullptr;
    QFile *pQSSFile = new QFile(QString(qssFullPath.c_str()));
    if (!pQSSFile->open(QFile::Text | QFile::ReadOnly))
    {
        qDebug() << "Cannot open qssFile!";
        bRtn = false;
    }
    else
    {
        pQSSTextStream = new QTextStream(pQSSFile);

        if (!pQSSTextStream)
        {
            qDebug() << "Cannot set qss text stream!";
            bRtn = false;
        }
        else
        {
            // Read all contents in css file
            QString styleSheet = pQSSTextStream->readAll();
            pQSSFile->close();

            if ("" == styleSheet)
            {
                qDebug() << "QSS StyleSheet is Empty! QSS file is empty or something went wrong while read StyleSheet!";
                bRtn = false;
            }
            else
            {
                /* Replace BackGround Url in QSS StyleSheet
                Ex: border-image: url(DEFAULT) 0 0 0 0 stretch stretch
                 -> border-image: url(file:///Resource/Image/Frame/frame-main-content/frame-main-content-default.png) 0 0 0 0 stretch stretch;
                */
                std::string sTargetImagePath[3];
                SCPSResource::getInstance()->getImagePath(m_type, m_id, sTargetImagePath);
                // Get temp string as std::string class from styleSheet
                std::string sTmp = styleSheet.toStdString();

                // Replace all state as specific image's path
                CommonFunc::replaceSubString(sTmp, DEFAULT_STATE_STR, sTargetImagePath[eState::DEFAULT]);
                CommonFunc::replaceSubString(sTmp, PRESSED_STATE_STR, sTargetImagePath[eState::PRESSED]);
                CommonFunc::replaceSubString(sTmp, DISABLE_STATE_STR, sTargetImagePath[eState::DISABLE]);

                // Covert std::string sTmp back to styleSheet as QString
                styleSheet = QString(sTmp.c_str());

                // Apply styleSheet to main format
                m_mainFormat.mStyle = styleSheet;
            }
        }
    }

    // Free memories
    SCPS_FREE_MEMORY(pQSSTextStream)
    SCPS_FREE_MEMORY(pQSSFile)

    return bRtn;
}

void WidgetBase::activateStyleSheet()
{
    toWidgetInterface()->setStyleSheet(m_mainFormat.mStyle);
}

void WidgetBase::activateStyleSheet(const std::string &_styleSheet)
{
    toWidgetInterface()->setStyleSheet(_styleSheet.c_str());
}

WidgetBase *WidgetBase::getChild(const std::string &_id)
{
    WidgetBase *pResult = nullptr;
    for (auto pChild : m_childs)
    {
        if (pChild->m_id == _id)
        {
            pResult = pChild;
            break;
        }
    }

    return pResult;
}
