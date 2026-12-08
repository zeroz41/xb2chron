#ifndef CLASSES_GMK_GMKGOBEVENTLISTENER_H
#define CLASSES_GMK_GMKGOBEVENTLISTENER_H

namespace gf { class GF_OBJ_HANDLE; }
#include "classes/gf/IGfObjListener.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfObjManager.h"

namespace gmk {
// table 0x7100B6BE80
class GmkGobEventListener : public ::gf::IGfObjListener {
public:
    // out of line on Switch 2 (0x71006689B0): registers itself with the object manager
    GmkGobEventListener();
    // one more gimmick list shares the listener: the first one creates and registers it (every TGmkList
    // constructor inlines it; the name is not the original's)
    static void addRef();
    // one list less shares the listener: the last one deletes it (every TGmkList destructor inlines it; the name is
    // not the original's)
    static void release();
    virtual void listenerGfObj(gf::IGfObjListener::OBJEVT, gf::GF_OBJ_HANDLE*, unsigned int);  // slot 0
    virtual ~GmkGobEventListener();  // slot 1
    // how many gimmick lists share it: each list's constructor adds one, TGmkList's destructor releases one and
    // deletes it at none (the name is not the original's)
    int m_refCount;
};
// the listener every gimmick list shares, none before the first list (internal: the lists reach it without the
// GOT; the name is not the original's)
static GmkGobEventListener* s_gobEventListener;
inline void GmkGobEventListener::addRef() {
    if (s_gobEventListener == nullptr) {
        s_gobEventListener = new (gf::getAllocator(gf::ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GmkGobEventListener();
    }
    s_gobEventListener->m_refCount++;
}
inline void GmkGobEventListener::release() {
    if (--s_gobEventListener->m_refCount <= 0 && s_gobEventListener != nullptr) {
        delete s_gobEventListener;
        s_gobEventListener = nullptr;
    }
}
}  // namespace gmk

#endif
