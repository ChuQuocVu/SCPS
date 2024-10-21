#pragma once
#include<pch.h>

/* Figma size Definition */
#define WINDOW_WIDTH 375
#define WINDOW_HEIGHT 812

/* ---------------- UI Definition ---------------- */

#define CSS_MAP std::unordered_map<std::string, std::string>
#define CSS_REGEX_RULE R"(([^{}]+)\{([^{}]+)\})"
#define RESOURCE_PREFIX ":/Resource/Assest/"

#define DEFAULT_STATE_STR "DEFAULT"
#define PRESSED_STATE_STR "PRESSED"
#define LOADING_STATE_STR "LOADING"
#define DISABLE_STATE_STR "DISABLE"

// Type of all widget in SPCS
enum class ecWidgetType
{
    None = 0,
    Scene,
    Frame,
    Button,
    Label,
    List,
    MAX
};

// Main format of widget
struct stFormat
{
    // These value must be read from figma
    double mTopPadding;
    double mLeftPadding;
    double mBottomPadding;
    double mRightPadding;
    QString mStyle;
    std::string mBackgroundUrl;
    std::string mQSSUrl;

    stComponentFormat():
        mTopPadding(0),
        mLeftPadding(0),
        mBottomPadding(0),
        mRightPadding(0),
        mStyle(QString()),
        mBackgroundUrl(""),
        mQSSUrl("")
    {
    }

    ~stComponentFormat()
    {
    }
};

/* ---------------- Core Definition ---------------- */

// MethodId definition
enum class ecMethodId
{
    None = 0,

    // Clicked Widget method...
};

/* ---------------- Common Definition ---------------- */
//#define LOG(##content) qDebug() << #content

namespace CommonFunc {
std::vector<std::string> splitString(const std::string& _originStr, const char& _delimiter);
void replaceSubString(std::string& _originString, const std::string& _oldString, const std::string& _newString);
}
