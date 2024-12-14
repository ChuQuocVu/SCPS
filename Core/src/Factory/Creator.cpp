#include <Factory/Creator.h>
// Components/SCPSLists
#include <Component/SCPSScene.h>
#include <Component/SCPSFrame.h>
#include <Component/SCPSLabel.h>
#include <Component/SCPSButton.h>
#include <Component/SCPSTextField.h>
#include <ListView/View/SCPSListOTP.h>
#include <ListView/View/SCPSListView.h>
#include <ListView/View/SCPSListCar.h>
#include <ListView/Delegate/SCPSListItem.h>
// Services
#include <SceneService.h>
#include <SearchService.h>
#include <BookingService.h>
#include <Controller/SCPSCore.h>
// DB
#include <DataBase/SCPSDBManager.h>

SCPSCreator *g_pCreator = nullptr;
SCPSCore *g_pCore = nullptr;
SCPSDBManager* g_pDBManager = nullptr;
std::unordered_map<ecServiceId, ServiceBase *> g_servicePtrList = {};
std::unordered_map<ecSCPSScene, std::function<WidgetBase *()>> g_sceneFactory = {};

SCPSCreator *createSCPSCreator()
{
    if (!g_pCreator)
    {
        g_pCreator = new SCPSCreator();
    }
    return g_pCreator;
}

void destroySCPSCreator(){
    SCPS_FREE_MEMORY(g_pCreator)}

WidgetBase *SCPSCreator::createComponent(const ecWidgetType &_type, const std::string &_id, QWidget *_parent, WidgetBase *_ref)
{
    WidgetBase *component = nullptr;
    if ((!_parent && _type != ecWidgetType::Scene) || ecWidgetType::None == _type)
    {
        qDebug() << "Parent widget is null or Component type is None!";
        return component;
    }

    switch (_type)
    {
    case ecWidgetType::Button:
        component = new SCPSButton(_parent, _ref, _id);
        break;
    case ecWidgetType::Label:
        component = new SCPSLabel(_parent, _ref, _id);
        break;
    case ecWidgetType::Frame:
        component = new SCPSFrame(_parent, _ref, _id);
        break;
    case ecWidgetType::Scene:
        component = new SCPSScene(_parent, _ref, _id);
        break;
    case ecWidgetType::TextField:
        component = new SCPSTextField(_parent, _ref, _id);
        break;
    case ecWidgetType::ListOTP:
        component = new SCPSListOTP(_parent, _ref, _id);
        break;
    case ecWidgetType::ListCar:
        component = new SCPSListCar(_parent, _ref, _id);
        break;
    case ecWidgetType::ListView:
        // Implement create ListView here...
        component = new SCPSListView(_parent, _ref, _id);
        break;
    case ecWidgetType::ListItem:
        // Implement create ListView here...
        component = new SCPSListItem(_parent, _ref, _id);
        break;
    default:
        qDebug() << "Invalid component type!";
        break;
    }

    return component;
}

void SCPSCreator::destroyComponent(WidgetBase *_widget){
    SCPS_FREE_MEMORY(_widget)}

ServiceBase *SCPSCreator::getServicePtr(const ecServiceId &_serviceType)
{
    auto iter = g_servicePtrList.find(_serviceType);
    if (g_servicePtrList.end() != iter)
    {
        return (*iter).second;
    }

    LOG_FATAL("Cannot find service in serviceList");
    return nullptr;
}

bool SCPSCreator::addServicePtr(ServiceBase *_service)
{
    for (auto servicePtr : g_servicePtrList)
    {
        if (_service == servicePtr.second)
        {
            LOG_INFO("Service is allready registered");
            return false;
        }
    }
    g_servicePtrList.emplace(_service->getServiceId(), _service);
    return true;
}

bool SCPSCreator::createService()
{
    bool bRtn = true;
    for (int i = (int)ecServiceId::None; i < (int)ecServiceId::MAX; i++)
    {
        ecServiceId servicePtr = static_cast<ecServiceId>(i);
        switch (servicePtr)
        {
        case ecServiceId::Scene:
            if (!addServicePtr(new SceneService()))
            {
                LOG_ERROR("Failed to add SystemService");
                bRtn = false;
            }
            break;
        case ecServiceId::Search:
            if (!addServicePtr(new SearchService()))
            {
                LOG_ERROR("Failed to add SystemService");
                bRtn = false;
            }
            break;
        case ecServiceId::Booking:
            if (!addServicePtr(new BookingService()))
            {
                LOG_ERROR("Failed to add SystemService");
                bRtn = false;
            }
            break;
        default:
            break;
        }
    }
    return bRtn;
}

void SCPSCreator::destroyService()
{
    for (auto servicePtr : g_servicePtrList)
    {
        if (servicePtr.second)
        {
            servicePtr.second->onFinalize();
            SCPS_FREE_MEMORY(servicePtr.second)
        }
    }

    // Clear service map
    g_servicePtrList.clear();
    std::unordered_map<ecServiceId, ServiceBase *>().swap(g_servicePtrList);
}

bool SCPSCreator::initService()
{
    for (auto servicePtr : g_servicePtrList)
    {
        if (servicePtr.second)
        {
            if (!servicePtr.second->onInitialize())
            {
                return false;
            }
        }
        else
        {
            LOG_FATAL("There are one or some Services is NULL!");
            return false;
        }
    }
    return true;
}

void SCPSCreator::createCore()
{
    if (!g_pCore)
    {
        g_pCore = new SCPSCore();
    }
}

void SCPSCreator::destroyCore()
{
    SCPS_FREE_MEMORY(g_pCore)
}

void SCPSCreator::createScenesFactory()
{
    for (const auto pair : g_vSCPSSceneList)
    {
        std::string id = pair.second;
        g_sceneFactory[pair.first] = [id, this]()
        {
            return createComponent(ecWidgetType::Scene, id, nullptr, nullptr);
        };
    }
}

void SCPSCreator::createDBManager()
{
    if (!g_pDBManager)
    {
        g_pDBManager = new SCPSDBManager();
    }
}

void SCPSCreator::destroyDBManager(SCPSDBManager* _dbManager)
{
    _dbManager->onFinalize();
    SCPS_FREE_MEMORY(_dbManager)
}
