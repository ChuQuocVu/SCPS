#include<Component/SCPSFrame.h>
#include<Interface/WidgetBase.h>

SCPSFrame::SCPSFrame(QWidget *_parent, WidgetBase *_ref, const std::string &_id) :
    QFrame(_parent),
    WidgetBase(_ref, _id)
{
    m_type = ecWidgetType::Frame;
}

bool SCPSFrame::onInitialize(const std::string & _inputStr)
{
    this->loadCSSMap(readContentFromFile(_inputStr));


}
