#include<Event/SCPSEventHandler.h>
#include<Event/SCPSEventDispatcher.h>
#include <Common/SCPSDef.h>

std::string convertReceiverIdToString(const ecReceiverId& _receiverId)
{
    std::string result = "";
    switch((int)_receiverId)
    {
    case(int)ecReceiverId::Core:
        result = "CoreSerivce";
        break;
    default:
        MODBUSLOG_FATAL("ReceiverId is None or not supported");
        break;
    }

    return result;
}

SCPSEventHandler* SCPSEventHandler::m_instance = nullptr;

SCPSEventHandler::SCPSEventHandler()
{
    m_dispatcher = nullptr;
}

SCPSEventHandler* SCPSEventHandler::getInstance()
{
    if(!m_instance)
    {
        m_instance = new SCPSEventHandler();
    }
    return m_instance;
}

bool SCPSEventHandler::onInitialize()
{
    if(!m_dispatcher)
    {
        m_dispatcher = new SCPSEventDispatcher();
        if(!m_dispatcher)
        {
            MODBUSLOG_ERROR("Failed to create dispatcher!");
            return false;
        }
    }

    if(!m_dispatcher->onInitialize())
    {
        MODBUSLOG_ERROR("Failed to initialize dispatcher!");
        return false;
    }

    return true;
}

void SCPSEventHandler::onFinalize()
{
    if(!m_dispatcher)
    {
        MODBUSLOG_ERROR("Dispatcher is NULL!");
        return;
    }

    m_receivers.clear();
    std::list<SCPSEventReceiver*>().swap(m_receivers);
    m_dispatcher->onFinalize();
    SCPS_FREE_MEMORY(m_dispatcher)
}

void SCPSEventHandler::addEvent(const ecReceiverId& _receiverId, ModBusEventBase* _event, const ecEventRun& _eventRun)
{
    if(!m_dispatcher)
    {
        MODBUSLOG_ERROR("Dispatcher is NULL!");
        return;
    }

    m_dispatcher->addEvent(_receiverId, _event, _eventRun);
}

void SCPSEventHandler::dispatchEvent()
{
    if(!m_dispatcher)
    {
        MODBUSLOG_ERROR("Dispatcher is NULL!");
        return;
    }

    m_dispatcher->dispatchEvent();
}

void SCPSEventHandler::getReceivers(const ecReceiverId& _receiverId, std::list<SCPSEventReceiver*>& _listReceiver)
{
    std::lock_guard<std::mutex> lock(m_eventLock);
    for(auto receiver : m_receivers)
    {
        if(_receiverId == receiver->getRecevierId())
        {
            _listReceiver.push_back(receiver);
        }
    }
}

void SCPSEventHandler::clearEvent()
{
    if(!m_dispatcher)
    {
        MODBUSLOG_ERROR("Dispatcher is NULL!");
        return;
    }

    m_dispatcher->clearEvent();
}

bool SCPSEventHandler::addReceiver(SCPSEventReceiver* _receiver)
{
    bool bRtn = false;
    if(!_receiver || ecReceiverId::None == _receiver->getRecevierId())
    {
        MODBUSLOG_ERROR("Receiver is invalid!");
        return bRtn;
    }

    if(m_receivers.end() == std::find(m_receivers.begin(), m_receivers.end(), _receiver))
    {
        std::lock_guard<std::mutex> lock(m_eventLock);
        m_receivers.push_back(_receiver);
        bRtn = true;
    }
    else
    {
        MODBUSLOG_FATAL("Receiver is already existed!");
    }
    return bRtn;
}

bool SCPSEventHandler::removeReceiver(SCPSEventReceiver* _receiver)
{
    std::lock_guard<std::mutex> lock(m_eventLock);
    if(m_receivers.end() != std::find(m_receivers.begin(), m_receivers.end(), _receiver))
    {
        m_receivers.remove(_receiver);
        return true;
    }

    MODBUSLOG_ERROR("Recevier is not existed!");
    return false;
}
