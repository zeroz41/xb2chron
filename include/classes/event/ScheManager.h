#ifndef CLASSES_EVENT_SCHEMANAGER_H
#define CLASSES_EVENT_SCHEMANAGER_H
#include "classes/event/IManager.h"
#include "classes/mm/mtl/Singleton.h"
#include "mm/mtl/FixedVector.h"
#include "classes/event/Scheduler.h"

namespace event { enum MSG_TYPE : int; class Scheduler; }

namespace event {
// table 0x7100B3D580; base at 0x0 event::IManager, base at 0x8 mm::mtl::Singleton<event::ScheManager>
class ScheManager : public IManager, public mm::mtl::Singleton<ScheManager> {
public:
    // inline on Switch 2: its copy (0x7100145CA0) sits among the unit's inline functions and the deleting
    // destructor (0x7100145CC0) folds it away
    virtual ~ScheManager() {}  // slot 0
    virtual void OnEventProc(event::MSG_TYPE);  // slot 2
    // out of line on Switch 2 (0x7100107EF0, before push; every inlined Singleton<ScheManager>::getPtr calls it):
    // zeroes the word at 0x10 and the scheduler list
    ScheManager();
    // deletes every scheduler and empties the list (Manager's destructor inlines it; the name is not the original's)
    void clear() {
        for (unsigned long i = 0; i < m_schedulers.size(); i++) {
            if (m_schedulers[i]) {
                delete m_schedulers[i];
                m_schedulers[i] = nullptr;
            }
        }
        m_schedulers.clear();
    }
    // starts a scheduler for handle's object (replacing its running one); type becomes Scheduler::m_type
    void push(gf::GF_OBJ_HANDLE* handle, unsigned int type);
    // runs every scheduler while the frame steps, then deletes those whose last chain (m_actFunc) has ended
    void update();
    // clears the step flag of handle's scheduler (the first scheduler with that handle); the name is not the original's
    void cancelStep(gf::GF_OBJ_HANDLE* handle, unsigned int flag) {
        for (Scheduler** it = m_schedulers.begin(); it != m_schedulers.end(); ++it) {
            if ((*it)->m_handle == handle) {
                if ((*it)->m_flags & flag) {
                    (*it)->m_flags &= ~flag;
                }
                return;
            }
        }
    }
    // clears the look step (flag 0x10) of handle's scheduler (inlined by ScriptCharaTgt::doit, which aims the
    // character itself); the name is not the original's
    void cancelLook(gf::GF_OBJ_HANDLE* handle) { cancelStep(handle, 0x10); }
    // clears the turn step (flag 0x4) of handle's scheduler (inlined by ScriptCharaTurnRot::doit, which turns the
    // character itself); the name is not the original's
    void cancelTurn(gf::GF_OBJ_HANDLE* handle) { cancelStep(handle, 0x4); }
    // whether a scheduler still runs its motion-end/turn chain: any scheduler for handle -1, else handle's
    // (inlined by CharaPlayTalkAuto/CharaPlayActionAuto::update, which wait for it); the name is not the original's
    bool isTurnBusy(gf::GF_OBJ_HANDLE* handle) {
        if (handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            for (Scheduler** it = m_schedulers.begin(); it != m_schedulers.end(); ++it) {
                if ((*it)->m_turnFunc) {
                    return true;
                }
            }
        } else {
            for (Scheduler** it = m_schedulers.begin(); it != m_schedulers.end(); ++it) {
                if ((*it)->m_handle == handle && (*it)->m_turnFunc) {
                    return true;
                }
            }
        }
        return false;
    }

private:
    // OnEventProc's message steps already run: bit 0 message 1 (to the event), bit 1 message 7 (idle), bit 2 message
    // 12 (back to the field); message 1 resets it (the name is not the original's)
    unsigned int m_eventSteps;  // 0x10
    unsigned int pad_14;
    // the schedulers push creates; update runs Scheduler::exec on each; the name is not the original's
    mm::mtl::FixedVector<Scheduler*, 16> m_schedulers;  // 0x18 (count at 0x98)
};
}  // namespace event

#endif
