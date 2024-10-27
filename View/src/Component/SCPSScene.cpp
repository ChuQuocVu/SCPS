#include<Component/SCPSScene.h>

SCPSScene::SCPSScene(QWidget *_parent, WidgetBase *_ref, const std::string &_id) :
    QWidget(_parent),
    WidgetBase(_ref, _id)
{
    m_type = ecWidgetType::Scene;
}

bool SCPSScene::onInitialize(const std::string & _inputStr)
{
    // Load CSS Map from CSS File
    this->loadCSSMap(readContentFromFile(_inputStr).toStdString());

    // Set main format from CSS Style
    this->setMainFormat();
    m_mainFormat.mFigmaHeigh = WINDOW_HEIGHT;
    m_mainFormat.mFigmaWidth = WINDOW_WIDTH;

#ifdef WINDOW_RUNNING
    this->setFixedSize(WINDOW_WIDTH + 20, WINDOW_HEIGHT - 50);
#else
    // With Scene, it must be fit to actual screen of device
    this->fitToScreen();
#endif

    if (!this->makeChildList(m_cssMap))
    {
        qDebug() << "Failed to create child list of Scene: " << m_id.c_str();
        return false;
    }

    if (!this->initChilds())
    {
        qDebug() << "Failed to init child list of Scene: " << m_id.c_str();
        return false;
    }

    return true;
}

void SCPSScene::onUpdate()
{

}

void SCPSScene::onFinalize()
{
    for (auto child : m_childs)
    {
        child->onFinalize();
        SCPS_FREE_MEMORY(child)
    }
}
