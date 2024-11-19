#pragma once
#include<pch.h>
#include<Common/SCPSDef.h>

class WidgetBase
{
public:
    WidgetBase(WidgetBase* _parent = nullptr, const std::string& _id = "") : m_parent(_parent), m_id(_id) {}
    virtual ~WidgetBase();

    virtual bool onInitialize(const std::string&) = 0;
    virtual void onUpdate() = 0;
    virtual void onFinalize() = 0;

    virtual ecWidgetType getType() {return m_type;}
    virtual std::string getId() {return m_id;}
    virtual WidgetBase* getChild(const std::string&);
    virtual WidgetBase* getParent(){return m_parent;}
    virtual QList<WidgetBase*> getChildLists() {return m_childs;}
    virtual CSS_MAP getCSSMap() {return m_cssMap;}
    virtual void initMainFormat();
    virtual stFormat getMainFormat();
    virtual void setMainFormat(const stFormat&);
    virtual bool makeStyleSheet();
    virtual void activateStyleSheet(); // Set Widget's StyleSheet with style in MainFormat
    virtual void activateStyleSheet(const std::string&); // Set Widget's StyleSheet with specific style 
    virtual void setZOder(const std::string&);

    QWidget* toWidgetInterface();
    static WidgetBase* toWidgetBaseInterface(QWidget*, const ecWidgetType&);

    /*
        Set position for widget:
        Parameter order padding: Top, Left, Bottom, Right
    */
    virtual void setPosition(const double& _top, const double& _left, const double& _bottom, const double& _right);
    virtual void fitToScreen();

protected:
    virtual bool makeChildList(CSS_MAP);
    virtual void loadCSSMap(const std::string&);
    virtual QString readContentFromFile(const std::string&);
    virtual bool initChilds();

protected:
    std::string m_id;
    ecWidgetType m_type {ecWidgetType::None};
    std::string m_mainStyle;
    WidgetBase* m_parent;
    QList<WidgetBase*> m_childs;
    CSS_MAP m_cssMap;
    stFormat m_mainFormat;
};
