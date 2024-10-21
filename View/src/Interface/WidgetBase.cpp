#include<Interface/WidgetBase.h>
#include<Component/SCPSScene.h>
#include<Factory/Creator.h>

void WidgetBase::setPosition(const double& _top, const double& _left, const double& _bottom, const double& _right)
{
    // Get dynamic align base on actual device size
    double left_align = (this->width()  * _left) / WINDOW_WIDTH;
    double right_align = (this->width()  * _right) / WINDOW_WIDTH;
    double top_align = (this->height()  * _top) / WINDOW_HEIGHT;
    double bottom_align = (this->height()  * _bottom) / WINDOW_HEIGHT;

    // Get width, height of widget
    double childWidth = this->width() - left_align - right_align;
    double childHeight = this->height() - top_align - bottom_align;

    // Set widget location
    childWidget->setGeometry(left_align, top_align, childWidth, childHeight);
}

void WidgetBase::fitToScreen()
{
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();

    // Set the size of the main window to fit the screen
    resize(screenGeometry.width(), screenGeometry.height());

    // Optionally, move the window to the top-left corner of the screen
    this->move(0, 0);
}

QWidget* WidgetBase::toWidgetInterface()
{
    QWidget* pWidget = nullptr;
    switch (m_type) {
    case ecWidgetType::Scene:
    {
        pWidget = dynamic_cast<SCPSScene*>(this);
        break;
    }
    case ecWidgetType::Frame:
    {
        qDebug() << "Frame type is not support yet!";
        break;
    }
    case ecWidgetType::Button:
    {
        qDebug() << "Button type is not support yet!";
        break;
    }
    case ecWidgetType::Label:
    {
        qDebug() << "Label type is not support yet!";
        break;
    }
    case ecWidgetType::List:
    {
        qDebug() << "List type is not support yet!";
        break;
    }
    default:
        qDebug() << "Unknown type!";
        break;
    }

    return pWidget;
}

WidgetBase* WidgetBase::toWidgetBaseInterface(QWidget * _widget, const ecWidgetType & _type)
{
    WidgetBase* pRef = nullptr;

    switch (_type) {
    case ecWidgetType::Scene:
    {
        pRef = dynamic_cast<SCPSScene*>(_widget);
        break;
    }
    case ecWidgetType::Frame:
    {
        qDebug() << "Frame type is not support yet!";
        break;
    }
    case ecWidgetType::Button:
    {
        qDebug() << "Button type is not support yet!";
        break;
    }
    case ecWidgetType::Label:
    {
        qDebug() << "Label type is not support yet!";
        break;
    }
    case ecWidgetType::List:
    {
        qDebug() << "List type is not support yet!";
        break;
    }
    default:
        qDebug() << "Unknown type!";
        break;
    }

    return pRef;
}

bool WidgetBase::makeChildList(const CSS_MAP& _cssMap)
{
    if (_cssMap.empty())
    {
        qDebug() << "CSS Map is empty!";
        return false;
    }

    for (auto pair : _cssMap)
    {
        if (pair.first.compare("main") == 0)
        {
            continue;
        }
        WidgetBase* child = nullptr;
        std::string sPivotStr = "type: ";
        int nFirstTypeIdx = pair.second.find(sPivotStr);
        if (nFirstTypeIdx == std::string::npos)
        {
            qDebug() << "CSS format missing 'Type' property!";
            return false;
        }

        // Get 2 more characters behind "type: "
        std::string sCheckType = pair.second.substr(nFirstTypeIdx, sPivotStr.length() + 2);

        // Create child widget base on it's specified type
        if (sCheckType.compare("type: Fr") == 0)
        {
            child = g_pCreator->createComponent(ecWidgetType::Frame, pair.first.substr(1), this->toWidgetInterface(), this);
        }
        else if (sCheckType.compare("type: Sc") == 0)
        {
            child = g_pCreator->createComponent(ecWidgetType::Scene, pair.first.substr(1), this->toWidgetInterface(), this);
        }
        else if (sCheckType.compare("type: Bu") == 0)
        {
            child = g_pCreator->createComponent(ecWidgetType::Button, pair.first.substr(1), this->toWidgetInterface(), this);
        }
        // vuchu: Currently, Image and Label widget are cheated as the same
        else if (sCheckType.compare("type: La") == 0)
        {
            child = g_pCreator->createComponent(ecWidgetType::Label, pair.first.substr(1), this->toWidgetInterface(), this);
        }
        else if (sCheckType.compare("type: Te") == 0)
        {
            qDebug() << "TextField widget is not supported yet!";
        }
        else
        {
            qDebug() << "Style is missing type property!";
            return false;
        }

        if (child)
        {
            m_childs.emplace_back(child);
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
        for (auto pChild : m_childs)
        {
            std::string sCSSStyle = m_cssMap[std::string(".").append(pChild->m_id)];
            if (!pChild->onInitialize(sCSSStyle))
            {
                qDebug() << "Failed to init component " << pChild->m_id;
                bRtn = false;
                break;
            }
        }
    }

    return bRtn;
}

QString WidgetBase::readContentFromFile(const std::string & _filePath)
{
    QFile* pCSSFile = new QFile(QString(_filePath.c_str()));
    QTextStream* pTextStream = nullptr;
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

void WidgetBase::loadCSSMap(const std::string & _cssStyle)
{
    QRegularExpression ruleRegex(CSS_REGEX_RULE);
    QRegularExpressionMatchIterator iter = ruleRegex.globalMatch(_cssStyle);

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
