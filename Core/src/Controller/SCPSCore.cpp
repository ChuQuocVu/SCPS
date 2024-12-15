#include<Controller/SCPSCore.h>
#include<Event/SCPSEventHandler.h>
#include<Event/MethodEvent.h>
#include<Event/TransitionEvent.h>
#include<Factory/Creator.h>
#include<Controller/SCPSMethod.h>
#include<Controller/SCPSSceneManager.h>
#include<Common/SCPSShareData.h>

SCPSCore::SCPSCore() : SCPSEventReceiver(ecReceiverId::Core)
{

}

bool SCPSCore::onInitialize()
{
    if(!SCPSEventHandler::getInstance()->addReceiver(this))
    {
        LOG_ERROR("Failed to register Screen to receiver list");
        return false;
    }

    m_pMethod = new SCPSMethod();
    if (m_pMethod)
    {
        if (!m_pMethod->onInitialize())
        {
            LOG_ERROR("Failed to init SCPSMethod!");
            return false;
        }
    }
    else
    {
        LOG_ERROR("Failed to create SCPSMethod!");
        return false;
    }

    return true;
}

void SCPSCore::onFinalize()
{
    if(!SCPSEventHandler::getInstance()->removeReceiver(this))
    {
        LOG_ERROR("Failed to unregister Screen from receiver list!");
    }

    if(m_pMethod)
    {
        m_pMethod->onFinalize();
        SCPS_FREE_MEMORY(m_pMethod)
    }
}

void SCPSCore::onUpdate()
{
    // Nothing to do at this moment
}

void SCPSCore::dispatchEvent(EventBase* _event)
{
    if(!_event || ecEventType::None == _event->getType())
    {
        LOG_ERROR("Event is invalid");
        return;
    }

    switch(_event->getType())
    {
    case ecEventType::Method:
    {
        MethodEvent* pMethodEvent = dynamic_cast<MethodEvent*>(_event);
        if (pMethodEvent)
        {
            dispatchMethodEvent(pMethodEvent);
        }
        else
        {
            LOG_ERROR("Failed to get MethodEvent!");
            return;
        }
        break;
    }
    case ecEventType::Transition:
    {
        TransitionEvent* pTransitionEvent = dynamic_cast<TransitionEvent*>(_event);
        if (pTransitionEvent)
        {
            dispatchTransitionEvent(pTransitionEvent);
        }
        else
        {
            LOG_ERROR("Failed to get TransitionEvent!");
            return;
        }
        break;
    }
    default:
        break;
    }
}

void SCPSCore::dispatchMethodEvent(MethodEvent* _methodEvent)
{
    if(_methodEvent)
    {
        m_pMethod->runMethod(_methodEvent->m_methodId,_methodEvent->m_object, _methodEvent->m_objectName, _methodEvent->m_keyWord, _methodEvent->m_arg1, _methodEvent->m_arg2);
    }
    else
    {
        LOG_ERROR("MethodEvent is invalid!");
    }
}

void SCPSCore::dispatchTransitionEvent(TransitionEvent* _transitionEvent)
{
    SCPS_ASSERT(_transitionEvent && "Transition event is NULL or Invalid");
    SCPSSceneManager* pSceneMgr = SCPSSceneManager::getInstance();

    if (_transitionEvent->m_transitionType == ecTransitionType::None || _transitionEvent->m_transitionType == ecTransitionType::MAX)
    {
        LOG_WARNING("Transition event type is not valid!");
        return;
    }

    switch (_transitionEvent->m_transitionType)
    {
    // Handle for normal transition
    case ecTransitionType::Transition:
    {
        ecSCPSScene currentSceneId = SharedData::getInstance()->getCurrentScene();
        if (currentSceneId != ecSCPSScene::SCPSStartup)
        {
            // Only push Scene to Scene Stack in case normal click
            if (_transitionEvent->m_transitionSubType != ecTransitionSubType::Transition_Forward_Force)
            {
                std::lock_guard<std::mutex> lock(m_lock);
                pSceneMgr->pushSceneToStack(currentSceneId);
            }
            // In case transition base on event
            else
            {
                ecSCPSScene currentScene = _transitionEvent->m_currentSceneId;
                // If force move to Scene Home/Notification/Profile -> Clear all Stack Scene
                if (currentScene == ecSCPSScene::SCPSHome || currentScene == ecSCPSScene::SCPSProfile || currentScene == ecSCPSScene::SCPSSCeneNotifications)
                {
                    pSceneMgr->clearSceneStack();
                }
                else
                {
                    pSceneMgr->clearSceneStack(currentScene);
                }
            }
        }

        pSceneMgr->switchToScene(_transitionEvent->m_currentSceneId);

        break;
    }
    // Handle for transition back
    case ecTransitionType::Transition_Back:
    {
        if (_transitionEvent->m_currentSceneId == ecSCPSScene::None)
        {
            LOG_ERROR("There is no previous display of empty stack");
            return;
        }
        else
        {
            pSceneMgr->switchToScene(_transitionEvent->m_currentSceneId);
        }
        break;
    }
    default:
        break;
    }
}
