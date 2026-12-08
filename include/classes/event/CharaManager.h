#ifndef CLASSES_EVENT_CHARAMANAGER_H
#define CLASSES_EVENT_CHARAMANAGER_H
#include "classes/event/IManager.h"
#include "classes/mm/mtl/Singleton.h"

namespace event { enum MSG_TYPE : int; enum CHARA_TYPE : int; }

namespace event {
// table 0x7100B3CD30; base at 0x0 event::IManager, base at 0x8 mm::mtl::Singleton<event::CharaManager>
class CharaManager : public IManager, public mm::mtl::Singleton<CharaManager> {
public:
    CharaManager();
    // inline on Switch 2: the D0 (0x7100144AE0) is `mov w1, #0x20; b operator delete` with the D2 inlined, and
    // the evt_setup plugin's Singleton<CharaManager>::getPtr registers no __cxa_atexit (the empty inline one is dropped)
    virtual ~CharaManager() {}  // slot 0
    // called by the evt_setup script plugin (application/BF2/ScriptPlayText); a result its callers ignore is declared void
    void loadResource(const char* name);
    void loadMdlstream(float frame, const char* name, unsigned int id);
    void loadMdlstream(float frame, event::CHARA_TYPE type, unsigned int id, unsigned int);
    virtual void OnEventProc(event::MSG_TYPE);  // slot 2
    // 1.0.0's CharaManager::getReuseFlag (inlined in 3.0.1)
    int getReuseFlag() const { return m_reuseFlag; }
    // 1.0.0's clear() (0x71000D7094): zeroes m_offscrID, m_reuseFlag, then m_modeFlags
    void clear();
    // 1.0.0 0x71000BC388; 3.0.1 inlines it
    bool isStreamMode() const { return m_modeFlags & 1; }
    // 1.0.0 0x71000C5718; 3.0.1 inlines it
    bool isAutoTalkMode() const { return m_modeFlags & 4; }
    // 1.0.0's isOffscrMode (0x71000BF494) and isUseHood (0x71000BF37C); 3.0.1 inlines them (loadMdlstream)
    bool isOffscrMode() const { return m_modeFlags & 2; }
    bool isUseHood() const { return m_modeFlags & 0x20; }
    // inlined in 3.0.1 (CharaObj::setTar tests bit 4, which 1.0.0's accessors do not name); the name is not the original's
    unsigned int getModeFlags() const { return m_modeFlags; }
    // 1.0.0's isCharaDisp, isFacialDisp, isBoneDisp (0x71000D78C4, 0x71000D78EC, 0x71000D7914; 3.0.1 inlines
    // them: ObjectManager::render)
    bool isCharaDisp() const { return m_dispFlags & 1; }
    bool isFacialDisp() const { return m_dispFlags & 2; }
    bool isBoneDisp() const { return m_dispFlags & 4; }

private:
    // 1.0.0's accessors name the bits: 0 stream mode (isStreamMode), 1 offscreen mode (isOffscrMode), 2 auto talk
    // mode, 3 seamless action, 5 use hood; the field's name is not the original's
    unsigned int m_modeFlags;  // 0x10
    // 1.0.0's accessors name the bits: 0 chara disp, 1 facial disp, 2 bone disp; the field's name is not the original's
    unsigned int m_dispFlags;  // 0x14
    int m_offscrID;            // 0x18 (1.0.0's getOffscrID)
    int m_reuseFlag;           // 0x1c (1.0.0's getReuseFlag/setReuseFlag)
};

}  // namespace event

#endif
