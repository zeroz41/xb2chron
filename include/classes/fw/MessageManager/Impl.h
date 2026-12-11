#ifndef CLASSES_FW_MESSAGEMANAGER_IMPL_H
#define CLASSES_FW_MESSAGEMANAGER_IMPL_H

#include "classes/fw/MessageManager.h"
#include "classes/fw/MessageObject.h"
#include "classes/fw/PointerMap.h"
#include "fw/HandlePtr.h"
#include "fw/Message.h"

namespace fw { class Message; }
namespace fw { class MessageObject; }
namespace fw { class UpdateInfo; }

namespace fw {
// a class with no table (0x64070 bytes and 16-aligned, the constructor's allocation): the map of the objects' handles
// and the messages queued for them. Switch 2 queues them in a fixed pool of MESSAGE_MAX rooms instead of Switch 1's
// List<MessageInfo>: m_used lists the queued rooms in push order, m_free the empty ones. The field names are not the
// original's.
class MessageManager::Impl {
public:
    // the pool's rooms, and the room for a message's copy (push refuses a larger one; the names are not the original's)
    static const unsigned int MESSAGE_MAX = 0x800;
    static const unsigned int MESSAGE_SIZE = 0x80;
    static const unsigned int INVALID_INDEX = 0xFFFFFFFF;  // an m_used slot with no room

    // one queued message (0xC0 bytes): push copies the message into m_room with the caller's copy function and keeps
    // its destroy function; a message held on the heap (m_inline false) is deleted instead
    class MessageInfo {
    public:
        MessageInfo()
            : m_used(false), m_inline(false), m_delay(0.0f), m_id(0), m_message(nullptr), m_destroy(nullptr),
              m_room() {}

        // the copy of the message in m_room (the name is not the original's)
        fw::Message* getRoom() { return reinterpret_cast<fw::Message*>(m_room); }
        // the message destroyed and the room emptied (the name is not the original's)
        void destroy() {
            if (m_inline) {
                if (m_destroy != nullptr) {
                    m_destroy(getRoom());
                }
            } else if (m_message != nullptr) {
                delete m_message;
            }
            *this = MessageInfo();
        }

        bool m_used;  // a queued message is in the room
        bool m_inline;  // the message is the copy in m_room, not m_message
        float m_delay;  // what is left of push's delay: update takes each frame's time step off it
        fw::HandlePtr<fw::MessageObject> m_from;  // the sender, handed to the receiver's recieveMessage
        fw::HandlePtr<fw::MessageObject> m_to;  // the receiver
        unsigned int m_id;  // push's answer
        fw::Message* m_message;  // a message on the heap (push leaves it null)
        MessageManager::DestroyFunc m_destroy;  // push's: destroys the copy in m_room
        alignas(16) unsigned char m_room[MESSAGE_SIZE];  // push's copy of the message
    };

    // inline, as registObject and removeObject are: 3.0.1 has no out-of-line copy of them
    explicit Impl(mm::mtl::IAllocator* allocator)
        : m_allocator(allocator), m_pointerMap(allocator), m_lastId(0), m_firstId(1), m_lastIdMax(0xFFFFFFFF),
          m_used(), m_usedCount(0), m_free(), m_freeCount(MESSAGE_MAX) {
        m_pointerMap.reserve(0x600);
        for (unsigned int i = 0; i < MESSAGE_MAX; ++i) {
            m_infos[i] = MessageInfo();
            m_used[i] = INVALID_INDEX;
            m_free[i] = MESSAGE_MAX - 1 - i;
        }
    }
    ~Impl();
    // the queue emptied and the map's room given back (1.0.0's; inline: 3.0.1 has no out-of-line copy)
    void destroy() {
        for (unsigned int i = 0; i < MESSAGE_MAX; ++i) {
            release(i);
            m_used[i] = INVALID_INDEX;
            m_free[i] = MESSAGE_MAX - 1 - i;
        }
        m_usedCount = 0;
        m_freeCount = MESSAGE_MAX;
        m_pointerMap.destroy();
    }
    // the message in room index destroyed and the room given back to m_free (inline: 3.0.1 has no out-of-line
    // copy; the name is not the original's)
    void release(unsigned int index) {
        if (index < MESSAGE_MAX && m_infos[index].m_used) {
            m_infos[index].destroy();
            m_free[m_freeCount++] = index;
        }
    }
    void update(fw::UpdateInfo const& info);
    // its handle from the map, kept in the object
    void registObject(fw::MessageObject* object) {
        object->m_registId = m_pointerMap.regist(object);
        object->m_pointerMap = &m_pointerMap;
    }
    // its handle back to the map (both fields read before the test: Switch 2 loads them together)
    void removeObject(fw::MessageObject* object) {
        unsigned int id = object->m_registId;
        fw::PointerMap* map = object->m_pointerMap;
        if (id != 0 && map != nullptr) {
            map->remove(id);
        }
    }
    unsigned int push(fw::MessageObject* from, fw::MessageObject* to, const fw::Message* msg, unsigned int size,
                      MessageManager::CopyFunc copy, MessageManager::DestroyFunc destroy, float delay);

    mm::mtl::IAllocator* m_allocator;  // the constructor's
    fw::PointerMap m_pointerMap;  // the objects' handles (registObject)
    // the messages' ids: the last one given and the range they run in (push wraps to the first)
    unsigned int m_lastId;
    unsigned int m_firstId;
    unsigned int m_lastIdMax;
    MessageInfo m_infos[MESSAGE_MAX];  // the rooms
    unsigned int m_used[MESSAGE_MAX];  // the queued rooms in push order (INVALID_INDEX past m_usedCount)
    unsigned int m_usedCount;
    unsigned int m_free[MESSAGE_MAX];  // the empty rooms, a stack
    unsigned int m_freeCount;
};
}  // namespace fw

#endif
