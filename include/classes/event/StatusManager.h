#ifndef CLASSES_EVENT_STATUSMANAGER_H
#define CLASSES_EVENT_STATUSMANAGER_H

#include "classes/ml/IWorkEvent.h"
#include "mm/mtl/FixedVector.h"
#include "classes/event/IManager.h"
#include "classes/mm/mtl/Singleton.h"
#include "classes/gf/GfGameFlag.h"

namespace event { enum MSG_TYPE : int; }
// evt_status.judge's and evt_status.change's first argument (the script passes an int)
enum EVT_judge : int;
enum EVT_change : int;

namespace event {
// table 0x7100B3D790; base at 0x0 event::IManager, base at 0x10 mm::mtl::Singleton<event::StatusManager>
class StatusManager : public IManager, public ::ml::IWorkEvent, public mm::mtl::Singleton<StatusManager> {
public:
    // one row changeFromBdat reads from EVT_listList (0x20 bytes: five ints, then a pointer at 0x18); the name and
    // the layout's meaning are not the original's
    struct ListItem {
        unsigned char pad_0[0x18];
        void* pad_18;
    };

    StatusManager();
    virtual ~StatusManager() {}  // slot 0
    virtual void OnEventProc(event::MSG_TYPE);  // slot 2
    // the symbol _ZN5event13StatusManager14changeFromBdatEj (SeqManager::start_change::update calls it; false: wait)
    bool changeFromBdat(unsigned int id);
    // 1.0.0's init() (0x71000F69B8): clear(), then GfGameEvent::setCancelFlag(false)
    void init();
    // 1.0.0's clear() (0x71000F69D0): empties the list, then zeroes the flags
    void clear();
    // false while the judgement still waits (evt_status.judge then waits); the result goes to pResult; the script's
    // arguments after type, named as change's (names not the original's)
    bool judge(EVT_judge type, int id, int value0, int value1, int value2, bool& pResult);
    // false while the change still waits (evt_status.change then waits); changeFromBdat passes an EVT_listList row's
    // chgType, id, value0, value1, 0 and string0 (a row has no value2 column)
    bool change(EVT_change type, int id, int value0, int value1, int value2, const char* name);
    // the weapon part of the character with the bdat id (a type 3 object first, else a type 4 one); 2.0.0's symbols
    // name it (change calls it)
    void setExtDispWeapon(unsigned int id, const char* name, bool disp) const;
    unsigned int getDriverByBladeId(unsigned int bladeId) const;
    // judge and change call it; it formats into a 512-byte buffer and prints nothing in this build (the first
    // argument's meaning is not known)
    void log(const char*, const char* format, ...);
    // 2.0.0's StatusManager::getHomuriFlag (non-const, no parameters); 3.0.1 inlines it (MovieManager::makePath):
    // local game flag 0x89fb, which picks the HOMURA (0) or HIKARI movie; the return type is not known
    unsigned int getHomuriFlag() { return gf::GfGameFlag::getLocal(1, 0x89fb); }

private:
    // bit 0 makes changeFromBdat do nothing; the name is not the original's
    unsigned int m_flags;  // 0x18
    // filled by changeFromBdat (asserts size() < capacity() for 32 rows); the name is not the original's
    mm::mtl::FixedVector<ListItem, 32> m_list;  // 0x20 (size at 0x420)
};

}  // namespace event

#endif
