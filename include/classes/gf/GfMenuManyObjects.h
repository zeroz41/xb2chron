#ifndef CLASSES_GF_GFMENUMANYOBJECTS_H
#define CLASSES_GF_GFMENUMANYOBJECTS_H

#include "classes/mm/mtl/PtrSingleton.h"
#include "mm/mtl/Vector.h"
#include "fw/Allocator.h"

namespace fw { class UpdateInfo; }
namespace gf { class GfSetupParam; }

// gf_menu_many_objects.h as the object folder's files include it: the queues' allocations cite it
#define GF_MENU_MANY_OBJECTS_PATH \
    "D:/Monolithsoft/BF2/prog/application/BF2/gf/menu/object/../gf_menu_many_objects.h"

namespace gf {
// table 0x7100B5ED80; its destructor is its singleton's
class GfMenuManyObjects : public ::mm::mtl::PtrSingleton<GfMenuManyObjects> {
public:
    class InfoType;
    GfMenuManyObjects(const GfSetupParam& param);
    virtual ~GfMenuManyObjects();  // slot 0
    void initialize(const GfSetupParam& param);
    static void build(const GfSetupParam& param);
    static void destroy();
    void finalize();
    static bool isInitialized();
    void postUpdate(const fw::UpdateInfo& info);
    // the queue of a kind's open objects (its info T), none past the eighth or before createQueue. Switch 2's is a
    // vector (0x20 bytes: begin, end, capacity end, allocator; its growth throws "vector"), Switch 1's was a ring queue
    template <typename T>
    static mm::mtl::Vector<T>* getQueue(unsigned int index) {
        return static_cast<mm::mtl::Vector<T>*>(get()->m_queues[index]);
    }
    // a kind's queue with room for capacity (its menu object's initialize makes it; out of line on Switch 2, e.g.
    // fn_7100460780 for GfMenuObjDamageBuff's; the name is not the original's)
    template <typename T>
    static bool createQueue(unsigned int index, unsigned int capacity);
    // whether a kind's queue holds as many objects as it has room for (add drops its oldest then)
    template <typename T>
    static bool isFull(const mm::mtl::Vector<T>& queue) {
        return !queue.empty() && queue.size() >= queue.capacity();
    }
    // closes a kind's objects and drops its queue (its menu object's destructor; 1.0.0's and 3.0.1's
    // destroy<GfMenuObjExpGet::ExpGetInfo>(unsigned int) name it and check the index as remove does)
    template <typename T>
    static void destroy(unsigned int index);
    // the object of that handle off its kind's queue (disposed)
    template <typename T>
    static void remove(unsigned int index, unsigned int handle);
    // every object off its kind's queue, each handed to close first (when there is one) and disposed
    template <typename T>
    static void closeAll(unsigned int index, void (*close)(unsigned int));
    // queues a kind's new object; when the queue is full its oldest goes first, handed to close and disposed
    // (inlined into GfMenuObjPopup::open and GfMenuObjChainIcon::open; the name is not the original's). The info
    // comes by value: GfMenuObjChainIcon::open's temporary takes its own stack slot below every other local
    // (a reference-bound temporary shares the slot of the icon's position)
    template <typename T>
    static void add(unsigned int index, T info, void (*close)(unsigned int));
    // 2.0.0's symbols name it. Its one instance (PopupInfo, kind 7) sits in gf_menu_obj_popup between that unit's
    // callers of it. What it does: disposes and erases the element `position` places after the queue's first; answers
    // false when the queue is missing or empty or holds fewer elements.
    template <typename T>
    static bool removeIndex(unsigned int index, unsigned int position);
    bool m_initialized;  // set by initialize, cleared by finalize
    // remove and closeAll (templates on the kind of object) index the first eight: each a queue of that kind's
    // open objects, or none
    void* m_queues[8];
    // per kind: set while the kind's opens wait (GfMenuObjPopup's reciveEvent sets kind 7's, seqExecContinue clears
    // it and open holds a new popup back while it is set); the name is not the original's
    bool m_hold[8];
};

template <typename T>
bool GfMenuManyObjects::createQueue(unsigned int index, unsigned int capacity) {
    if (index >= 8) {
        return false;
    }
    GfMenuManyObjects* objects = get();
    if (objects->m_queues[index] != nullptr) {
        return false;
    }
    mm::mtl::IAllocator* allocator = fw::Allocator::getProcAllocator();
    if (allocator == nullptr) {
        return false;
    }
    mm::mtl::Vector<T>* queue = new (allocator, 16, MM_NEW_FILE, MM_NEW_LINE) mm::mtl::Vector<T>(allocator);
    queue->reserve(capacity);
    objects->m_queues[index] = queue;
    return true;
}

template <typename T>
void GfMenuManyObjects::destroy(unsigned int index) {
    if (index < 8) {
        GfMenuManyObjects* objects = get();
        mm::mtl::Vector<T>* queue = static_cast<mm::mtl::Vector<T>*>(objects->m_queues[index]);
        if (queue != nullptr) {
            closeAll<T>(index, nullptr);
            delete queue;
            objects->m_queues[index] = nullptr;
        }
    }
}

template <typename T>
void GfMenuManyObjects::remove(unsigned int index, unsigned int handle) {
    if (index < 8) {
        mm::mtl::Vector<T>* queue = getQueue<T>(index);
        if (queue != nullptr) {
            for (typename mm::mtl::Vector<T>::iterator it = queue->begin(); it != queue->end(); ++it) {
                if ((*it).m_handle == handle) {
                    (*it).dispose();
                    it = queue->erase(it);
                    return;
                }
            }
        }
    }
}

template <typename T>
void GfMenuManyObjects::closeAll(unsigned int index, void (*close)(unsigned int)) {
    if (index < 8) {
        mm::mtl::Vector<T>* queue = getQueue<T>(index);
        if (queue != nullptr) {
            typename mm::mtl::Vector<T>::iterator it = queue->begin();
            while (it != queue->end()) {
                if (close != nullptr) {
                    close((*it).m_handle);
                }
                (*it).dispose();
                it = queue->erase(it);
            }
        }
    }
}
template <typename T>
void GfMenuManyObjects::add(unsigned int index, T info, void (*close)(unsigned int)) {
    mm::mtl::Vector<T>* queue = getQueue<T>(index);
    if (queue != nullptr) {
        if (isFull(*queue)) {
            T old = queue->front();
            queue->erase(queue->begin());
            close(old.m_handle);
            old.dispose();
        }
        queue->push_back(info);
    }
}
// noinline: the original keeps an out-of-line copy that remove and removeBlade call; our build would inline it
template <typename T>
__attribute__((noinline)) bool GfMenuManyObjects::removeIndex(unsigned int index, unsigned int position) {
    if (index >= 8) {
        return false;
    }
    mm::mtl::Vector<T>* queue = getQueue<T>(index);
    if (queue == nullptr || queue->empty()) {
        return false;
    }
    for (typename mm::mtl::Vector<T>::iterator it = queue->begin(); it != queue->end(); ++it, --position) {
        if (position == 0) {
            (*it).dispose();
            queue->erase(it);
            return true;
        }
    }
    return false;
}
}  // namespace gf

#endif
