#include<Event/SCPSEventDispatcher.h>
#include<Event/MethodEvent.h>

SCPSEventDispatcher::SCPSEventDispatcher() :
    m_eventCommands(),
    m_playingCommands()
{

}

SCPSEventDispatcher::SCPSEventDispatcher() :
    SCPSEventDispatcher()
{

}

bool SCPSEventDispatcher::onInitialize()
{
    // Do nothing at this moment.
    return true;
}

void SCPSEventDispatcher::onFinalize()
{
    this->clearEvent();
}

void SCPSEventDispatcher::addEvent(const ecReceiverId& _receiverId, EventBase* _event, const ecEventRun& _eventRun/*=ecEventRun::AddBack*/)
{
    if(!_event)
    {
        MODBUSLOG_ERROR("[Added event failed] Event is NULL!");
        return;
    }

    if(ecEventRun::AddBack == _eventRun)
    {
        m_lock.lock();
        m_eventCommands.emplace_back(EventCommand(_receiverId, _event));
        m_lock.unlock();
    }
    else if(ecEventRun::AddFront == _eventRun)
    {
        m_lock.lock();
        m_eventCommands.emplace_front(EventCommand(_receiverId, _event));
        m_lock.unlock();
    }
    else if(ecEventRun::RunNow == _eventRun)
    {
        m_lock.lock();
        m_eventCommands.emplace_back(EventCommand(_receiverId, _event));
        m_lock.unlock();
        this->dispatchEvent();
    }
    else if(ecEventRun::SingleShot == _eventRun)
    {
        m_lock.lock();
        m_eventCommands.emplace_back(EventCommand(_receiverId, _event));
        m_lock.unlock();

        std::list<SCPSEventReceiver*> receivers;
        SCPSEventHandler::getInstance()->getReceivers(_receiverId, receivers);

        if(!receivers.empty())
        {
            for(auto receiver : receivers)
            {
                receiver->dispatchEvent(_event);
            }
        }
        else
        {
            std::stringstream ss;
            ss << "There is no receivers match receiverId " << convertReceiverIdToString(_receiverId) << " !\n";
            MODBUSLOG_INFO(ss.str().c_str());
        }

        SCPS_FREE_MEMORY(_event)
        receivers.clear();
        std::list<SCPSEventReceiver*>().swap(receivers);
    }
    else
    {
        MODBUSLOG_ERROR("[Added event failed] EventRun is not supported!");
        SCPS_FREE_MEMORY(_event);
    }
}

void SCPSEventDispatcher::dispatchEvent()
{
    std::list<EventCommand> eventCommands;
    if(!m_eventCommands.empty())
    {
        std::lock_guard<std::mutex> lock(m_lock);
        eventCommands.assign(m_eventCommands.begin(), m_eventCommands.end());
        m_playingCommands.assign(m_eventCommands.begin(), m_eventCommands.end());
        m_eventCommands.clear();
        std::list<EventCommand>().swap(m_eventCommands);
    }

    std::list<SCPSEventReceiver*> receivers;

    for(auto eventCommand : eventCommands)
    {
        if(!eventCommand.m_event)
        {
            MODBUSLOG_ERROR("Event is NULL!");
            continue;
        }

        std::list<SCPSEventReceiver*> receivers;
        SCPSEventHandler::getInstance()->getReceivers(eventCommand.m_receiverId, receivers);

        if(!receivers.empty())
        {
            for(auto receiver : receivers)
            {
                receiver->dispatchEvent(eventCommand.m_event);
            }
        }
        else
        {
            std::stringstream ss;
            ss << "There is no receivers match receiverId " << convertReceiverIdToString(eventCommand.m_receiverId) << " !\n";
            MODBUSLOG_INFO(ss.str().c_str());
        }
        SCPS_FREE_MEMORY(eventCommand.m_event)
    }
}

void SCPSEventDispatcher::clearEvent()
{
    std::lock_guard<std::mutex> lock(m_lock);
    if(!m_eventCommands.empty())
    {
        for(auto eventCommand : m_eventCommands)
        {
            if(eventCommand.m_event)
            {
                SCPS_FREE_MEMORY(eventCommand.m_event);
            }
        }
        m_eventCommands.clear();
        std::list<EventCommand>().swap(m_eventCommands);
    }

    if(!m_playingCommands.empty())
    {
        m_playingCommands.clear();
        std::list<EventCommand>().swap(m_playingCommands);
    }
}

bool SCPSEventDispatcher::checkEventList(const ecReceiverId& _recevierId, const ecEventType& _eventType, const int& _arg)
{
    bool bRtn = false;
    if(ecReceiverId::None == _recevierId || ecEventType::None == _eventType)
    {
        MODBUSLOG_ERROR("Invalid ReceiverId or EventType");
        return bRtn;
    }

    std::lock_guard<std::mutex> lock(m_lock);

    switch((int)_eventType)
    {
    case(int)ecEventType::Method:
        for(auto eventCommand : m_playingCommands)
        {
            if(ecEventType::Method == eventCommand.m_event->getType())
            {
                if(0 !=((int)_recevierId &(int)eventCommand.m_receiverId))
                {
                    MethodEvent* pEvent = dynamic_cast<MethodEvent*>(eventCommand.m_event);
                    if(pEvent)
                    {
                        if(_arg ==(int)pEvent->m_methodId)
                        {
                            bRtn = true;
                            break;
                        }
                    }
                    else
                    {
                        MODBUSLOG_ERROR("Convert to method event failed!");
                    }
                }
            }
        }
        break;
//    case(int)ecEventType::Popup:
//        MODBUSLOG_ERROR("EventType Popup is not supported yet!");
//        break;
//    case(int)ecEventType::Notify:
//        MODBUSLOG_ERROR("EventType Notify is not supported yet!");
//        break;
//    case(int)ecEventType::Transition:
//        MODBUSLOG_ERROR("EventType Transition is not supported yet!");
//        break;
    default:
        MODBUSLOG_ERROR("EventType is not supported yet!");
        break;
    }

    return bRtn;
}
