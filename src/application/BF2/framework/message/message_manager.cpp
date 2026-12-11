#include "classes/fw/PointerMap.h"
#include "fw/HandlePtr.h"
#include "mm/mtl/UniquePtr.h"
#include "classes/fw/MessageManager.h"
#include "classes/fw/MessageManager/Impl.h"
#include "classes/fw/MessageObject.h"
#include "classes/mm/mtl/IAllocator.h"
#include "fw/Message.h"
#include "fw/UpdateInfo.h"

namespace fw {

void MessageManager::Impl::update(const UpdateInfo& info) {
    // the messages still waiting keep their order at the front of m_used
    unsigned int kept = 0;
    for (unsigned int i = 0; i < m_usedCount; ++i) {
        unsigned int index = m_used[i];
        if (index == INVALID_INDEX) {
            continue;
        }
        MessageInfo& message = m_infos[index];
        if (!message.m_used) {
            continue;
        }
        message.m_delay -= info.m_deltaTime;
        if (message.m_delay <= 0.0f) {
            MessageObject* to = message.m_to.get();
            MessageObject* from = message.m_from.get();
            if (to != nullptr) {
                if (message.m_inline) {
                    to->recieveMessage(from, *message.getRoom());
                } else if (message.m_message != nullptr) {
                    to->recieveMessage(from, *message.m_message);
                }
            }
            release(index);
        } else {
            m_used[kept++] = index;
        }
    }
    m_usedCount = kept;
    for (unsigned int i = kept; i < MESSAGE_MAX; ++i) {
        m_used[i] = INVALID_INDEX;
    }
}

unsigned int MessageManager::Impl::push(MessageObject* from, MessageObject* to, const Message* msg, unsigned int size,
                                        CopyFunc copy, DestroyFunc destroy, float delay) {
    if (msg == nullptr || copy == nullptr || destroy == nullptr || size > MESSAGE_SIZE) {
        return 0;
    }
    // a full queue drops its oldest message
    if (m_usedCount >= MESSAGE_MAX) {
        release(m_used[0]);
        for (unsigned int i = 1; i < m_usedCount; ++i) {
            m_used[i - 1] = m_used[i];
        }
        m_used[--m_usedCount] = INVALID_INDEX;
    }
    if (m_freeCount == 0) {
        return 0;
    }
    unsigned int index = m_free[--m_freeCount];
    // the ids wrap to the first past the last or below the first
    unsigned int id = m_lastId + 1;
    unsigned int first = m_firstId;
    MessageInfo& message = m_infos[index];
    if (id > m_lastIdMax) {
        id = first;
    } else if (id < first) {
        id = first;
    }
    message.m_used = true;
    message.m_inline = true;
    message.m_delay = delay;
    message.m_message = nullptr;
    m_lastId = id;
    message.m_destroy = destroy;
    message.m_id = id;
    // the handles field by field (Switch 2 stores each before it loads the next)
    if (from != nullptr) {
        message.m_from.m_index = from->m_registId;
        message.m_from.m_map = from->m_pointerMap;
    }
    if (to != nullptr) {
        message.m_to.m_index = to->m_registId;
        message.m_to.m_map = to->m_pointerMap;
    }
    copy(message.getRoom(), *msg);
    m_used[m_usedCount++] = index;
    return message.m_id;
}

MessageManager::MessageManager(mm::mtl::IAllocator* allocator)
    : m_impl(new (allocator, 16, MM_NEW_FILE, MM_NEW_LINE) Impl(allocator)) {}

MessageManager::~MessageManager() {}

bool MessageManager::initialize() {
    return true;
}

bool MessageManager::finalize() {
    m_impl.reset();
    return true;
}

void MessageManager::update(const UpdateInfo& info) {
    if (isFinalized()) {
        return;
    }
    m_impl->update(info);
}

void MessageManager::tail(const UpdateInfo& info) {
    if (isFinalized()) {
        return;
    }
}

void MessageManager::registObject(MessageObject* object) {
    m_impl->registObject(object);
}

void MessageManager::removeObject(MessageObject* object) {
    m_impl->removeObject(object);
}

unsigned int MessageManager::push(MessageObject* from, MessageObject* to, const Message* msg, unsigned int size,
                                  CopyFunc copy, DestroyFunc destroy, float delay) {
    return m_impl->push(from, to, msg, size, copy, destroy, delay);
}

const char* MessageManager::getName() const {
    return "MessageManager";
}

MessageManager::Impl::~Impl() {
    destroy();
}

}  // namespace fw
