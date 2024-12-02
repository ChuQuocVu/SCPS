#include<Component/SCPSTextField.h>
#include<Interface/WidgetBase.h>

SCPSTextField::SCPSTextField(QWidget* _parent, WidgetBase* _ref, const std::string& _id) :
    QLineEdit(_parent),
    WidgetBase(_ref, _id)
{
    m_type = ecWidgetType::TextField;
}

bool SCPSTextField::onInitialize(const std::string& _inputStr)
{
    // Register all signals and specific slots
    QObject::connect(this, &SCPSTextField::validChanged, this, &SCPSTextField::onValidStatusChanged);
    QObject::connect(this, &SCPSTextField::textChanged, this, &SCPSTextField::onTextChanged);

    // Load CSS Map from CSS File
    this->loadCSSMap(_inputStr);

    // Set main format from CSS Style
    this->initMainFormat();

    // Move widget to correct location
    this->setPosition(m_mainFormat.mTopPadding, m_mainFormat.mLeftPadding, m_mainFormat.mBottomPadding, m_mainFormat.mRightPadding);

    //Set Placeholdertext
    this->setPlaceholderText(QString(m_mainFormat.mPlaceContent.c_str()));
    QPalette t = this->palette();
    t.setColor(QPalette::PlaceholderText, QColor("#989898"));
    this->setPalette(t);

    //Set font for text field
    QString _fontForLabel;
    int fontId = QFontDatabase::addApplicationFont(QString(m_mainFormat.mFontFamily.c_str()));
    QStringList fontFamilies = QFontDatabase::applicationFontFamilies(fontId);
    if (!fontFamilies.isEmpty()) {
        _fontForLabel = fontFamilies.at(0);
    }
    QFont customFont = QFontDatabase::font(_fontForLabel, QString(m_mainFormat.mFontType.c_str()), (qMin(this->width(), this->height())/4));
    this->setFont(customFont);

    //Set for type password
    this->setEchoMode(m_mainFormat.mTypeTextField);
    
    //Disable text field
    this->setReadOnly(m_mainFormat.mReadOnly);

    // Make StyleSheet
    if (!this->makeStyleSheet())
    {
        return false;
    }

    // Activate StyleSheet
    this->activateStyleSheet();

    // Set Main Text Alignment --> Default is center
    this->setAlignment(m_mainFormat.mTextAlign);

    // Set validator
    this->setValidate(m_mainFormat.mValidator);

    // Set text's max length
    if (m_mainFormat.mMaxLength)
    {
        this->setMaxLength(m_mainFormat.mMaxLength);
    }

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

    return true;
}

void SCPSTextField::onUpdate()
{

}

void SCPSTextField::onFinalize()
{
    for (auto child : m_childs)
    {
        child->onFinalize();
        SCPS_FREE_MEMORY(child)
    }
}

void SCPSTextField::setType()
{
    QLineEdit::EchoMode mode = this->echoMode() == QLineEdit::Normal ? QLineEdit::Password : QLineEdit::Normal;
    this->setEchoMode(mode);
}

void SCPSTextField::setValid(const bool& _bValid)
{
    // If valid is not changed -> Skip
    if (m_bIsValid != _bValid)
    {
        m_bIsValid = _bValid;
        // Notify valid status was changed
        emit validChanged();
    }
}

void SCPSTextField::onValidStatusChanged()
{
    // Get current border color base on m_bIsValid flag
    std::string sBorderColor = m_bIsValid ? COLOR_TEXTFILED_DEFAULT : COLOR_INVALID;
    // Get previous border color base on m_bIsValid flag
    std::string sPre_BorderColor = m_bIsValid ? COLOR_INVALID : COLOR_TEXTFILED_DEFAULT;

    std::string qssStyle = m_mainFormat.mStyle.toStdString();
    // Replace previous border color by current
    CommonFunc::replaceSubString(qssStyle, sPre_BorderColor, sBorderColor);

    // Update new qss to mainformat
    m_mainFormat.mStyle = QString(qssStyle.c_str());

    // Set new border color
    this->activateStyleSheet(qssStyle);
}

void SCPSTextField::onTextChanged()
{
    // Reset valid status of TextField whenever user changed text
    this->setValid(true);
}

bool SCPSTextField::isValid()
{
    return m_bIsValid;
}

void SCPSTextField::setValidate(const std::string& _sValidator)
{
    // Dont perform any action if validate property is empy string
    if (_sValidator.compare("") == 0) return;

    if (_sValidator.compare("digit-only") == 0)
    {
        // Only digit is allowed in this texfield
        this->setValidator(new QIntValidator(0, 9, this));
    }
    else
    {
        std::string msg = "Could not recognize validate property: " + _sValidator;
        LOG_WARNING(msg);
    }
}

void SCPSTextField::keyPressEvent(QKeyEvent* event)
{
    // Handle for OTP textfield only
    if (m_id.compare("textField-otp") == 0)
    {
        if (event->key() == Qt::Key::Key_Backspace)
        {
            // Trigger TextEdit even when textfield is blank
            emit textEdited(this->text());
        }
        else
        {
            // Handle normal behavior for normal key pressed
            QLineEdit::keyPressEvent(event);
        }
    }
    else
    {
        // Normal TextField
        QLineEdit::keyPressEvent(event);
    }
}
