#ifndef CLASSES_EVENT_CHARAPARTUPDATER_H
#define CLASSES_EVENT_CHARAPARTUPDATER_H
#include "mm/mtl/FixedVector.h"

namespace gf { class GF_OBJ_HANDLE; }

namespace event {
// table 0x7100B3CAB8
class CharaPartUpdater {
public:
    // one queued part change: type 0 setExtDisp, 1 setExtDispWeapon, 2 setExtParam (the setters store these values;
    // the names are not the original's)
    struct Request {
        Request(int type, const char* name, float value) : m_type(type), m_name(name), m_value(value) {}
        int m_type;          // 0x0
#ifdef XC2_SW2
        // SW2 puts the value before the name (updateRequest reads it at 0x4 and the name at 0x8, count at 0x98)
        float m_value;       // 0x4 setExtDisp(Weapon) store 1 or 0
        const char* m_name;  // 0x8
#else
        const char* m_name;  // 0x8
        float m_value;       // 0x10 setExtDisp(Weapon) store 1 or 0
#endif
    };

    CharaPartUpdater() : m_handle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), pad_10(0) {}
    virtual ~CharaPartUpdater() {}  // slot 0
    void setExtDisp(const char* name, bool disp);
    void setExtDispWeapon(const char* name, bool disp);
    void setExtParam(const char* name, float value);
    void updateRequest();

    // the constructor and 1.0.0's destroy store -1 here, as in the other updaters' handles; the name is not the
    // original's
    gf::GF_OBJ_HANDLE* m_handle;  // 0x8
    unsigned long pad_10;
    // the queued changes, oldest first; a new one drops the oldest when full and the older one of its kind and
    // name (the name is not the original's)
    mm::mtl::FixedVector<Request, 8> m_requests;  // 0x18
};
}  // namespace event

#endif
