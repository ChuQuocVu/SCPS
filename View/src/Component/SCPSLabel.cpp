#include<Component/SCPSLabel.h>
#include<Interface/WidgetBase.h>

SCPSLabel::SCPSLabel(QWidget *_parent, WidgetBase *_ref, const std::string &_id) :
    QLabel(_parent),
    WidgetBase(_ref, _id)
{
    m_type = ecWidgetType::Label;
}

bool SCPSLabel::onInitialize(const std::string & _inputStr)
{
    // Load CSS Map from CSS File
    this->loadCSSMap(_inputStr);

    // Set main format from CSS Style
    this->initMainFormat();

    //Set content label
    this->setText(QString(m_mainFormat.mContent.c_str()));

    //Set font
    QString _fontForLabel;
    int fontId = QFontDatabase::addApplicationFont(QString(m_mainFormat.mFontFamily.c_str()));
    QStringList fontFamilies = QFontDatabase::applicationFontFamilies(fontId);
    if (!fontFamilies.isEmpty()) {
        _fontForLabel = fontFamilies.at(0);
    }

    QFont customFont = QFontDatabase::font(_fontForLabel, QString(m_mainFormat.mFontType.c_str()), m_mainFormat.mFontSize);
    this->setFont(customFont);
    this->setAlignment(m_mainFormat.mTextAlign);
    this->adjustSize();
    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    this->setWordWrap(true);

    // Make StyleSheet
    if (!this->makeStyleSheet())
    {
        qDebug() << "Do not make styleSheet";
    }

    // Activate StyleSheet
    this->activateStyleSheet();

    // Move widget to correct location
    this->setPosition(m_mainFormat.mTopPadding, m_mainFormat.mLeftPadding, m_mainFormat.mBottomPadding, m_mainFormat.mRightPadding);

    if (!this->makeChildList(m_cssMap))
    {
        qDebug() << "Failed to create child list of Frame: " << m_id.c_str();
        return false;
    }

    if (!this->initChilds())
    {
        qDebug() << "Failed to init child list of Frame: " << m_id.c_str();
        return false;
    }
    this->setVisible(m_mainFormat.mVisible);

    return true;
}

void SCPSLabel::onUpdate()
{

}

void SCPSLabel::onFinalize()
{
    for (auto child : m_childs)
    {
        child->onFinalize();
        SCPS_FREE_MEMORY(child)
    }
}
