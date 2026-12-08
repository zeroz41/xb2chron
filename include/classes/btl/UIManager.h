#ifndef CLASSES_BTL_UIMANAGER_H
#define CLASSES_BTL_UIMANAGER_H

#include "classes/mm/mtl/PtrSingleton.h"
#include "mm/mtl/FixedVector.h"
#include "classes/gf/GfMenuCallContext.h"

namespace btl { class BattleCharacter; class UIManager; }
namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; class GfMenuCallContext; }
namespace mm { class Vec3; }

namespace btl {
// table 0x7100B3BE28
class UIManager : public ::mm::mtl::PtrSingleton< ::btl::UIManager> {
public:
    // an input the battle UI is told about (GfGameTarget's selectRight sends 5, selectLeft 4; the names of the values
    // are not known)
    enum INPUT_TYPE {};
    // a tutorial RegisterTutorial queues (the field names are not the original's)
    struct TutorialInfo {
        unsigned int m_id : 8;     // the tutorial
        unsigned int m_time : 21;  // RegisterTutorial's time, in 1/0x40000 units
        unsigned int m_force : 1;  // RegisterTutorial's bool
        // UpdateTutorial holds the tutorial back until m_dispHud (m_waitHud) or m_leaderInBattle is set
        bool m_wait : 1;
        bool m_waitHud : 1;  // set for tutorial 0x6C
    };

    // Switch 2: out of line (0x71000B6070; Create calls it, Switch 1's 3.0.1 built it in place)
    UIManager();
    virtual ~UIManager();  // slot 0
    static void Create();
    static void Destroy();
    // Switch 2: Destroy deletes the manager with no null test, which a member call on it before the delete gives
    // (as in TalkManager's Destroy); nothing of it is left in the code. The name follows TalkManager's and is
    // not the original's
    void Finalize() {}
    void NotifyMapChange();
    // 2.0.0's symbols name it. What it does: m_recordObj = its argument; nothing in the module calls it directly.
    void NotifyRecordUpdate(gf::GF_OBJ_HANDLE* obj);
    static void PreUpdate(const fw::UpdateInfo& info);
    static void Update(const fw::UpdateInfo& info);
    void UpdateProc(const fw::UpdateInfo& info);
    void UpdateMenuData(const fw::UpdateInfo& info);
    void UpdateRescueUI();
    // 2.0.0's symbols name it. UpdateProc calls it with this after UpdateRescueUI.
    void UpdatePartyGauge();
    // 2.0.0's symbols name it. UpdateProc calls it with this; it updates the battle time display
    // (m_battleTimeObj, m_recordObj, m_battleTimeOpen, m_timeLimitNoticed).
    void UpdateBattleTime();
    // 2.0.0's symbols name it. UpdateProc tail-calls it with this and its UpdateInfo; it shows the tutorials
    // RegisterTutorial queued in m_tutorials.
    void UpdateTutorial(const fw::UpdateInfo& info);
    bool RegisterTutorial(unsigned int id, float time, bool force);
    unsigned int StartElementalComboDirectionUI(int combo);
    void ExitElementalComboDirectionUI(unsigned int id);
    void SetKakuseiData(bool kakusei, bool other, float rate);
    void RegisterRescueUI(gf::GF_OBJ_HANDLE* obj);
    void DispChainUI(gf::GF_OBJ_HANDLE* obj);
    void DispBuffUI(const mm::Vec3& pos, int type, bool flag);
    void DispSystemMessageUI(const BattleCharacter* chara, int type, bool flag);
    void DispElementalEffectUI(gf::GF_OBJ_HANDLE* obj, int type);
    void DispUniteComboUI(const mm::Vec3& pos, int param0, int param1);
    void DispUniteComboUI(int param0, int param1, unsigned short value0, unsigned short value1,
                          unsigned short value2, unsigned char sub0, unsigned char sub1, unsigned char sub2);
    void NotifyInput(INPUT_TYPE type, int arg);

    // the elemental combo direction (the names are not the original's): StartElementalComboDirectionUI opens it,
    // ExitElementalComboDirectionUI cancels it, UpdateProc releases the context once it ends
    struct ElementComboDirection {
        ElementComboDirection() : m_context(nullptr), m_id(0), m_type(0), m_exit(false) {}
        // drops the context's reference and forgets the direction
        void clear() {
            if (m_context != nullptr) {
                m_context->release();
                m_context = nullptr;
            }
            m_context = nullptr;
            m_id = 0;
            m_type = 0;
            m_exit = false;
        }
        gf::GfMenuCallContext* m_context;
        unsigned int m_id;
        unsigned char m_type;
        bool m_exit;
    };
    ElementComboDirection m_elementCombo;
    // SetKakuseiData's values (the names are not the original's)
    float m_kakuseiRate;
    bool m_kakusei;
    bool m_kakuseiOther;
    // RegisterRescueUI's object, -1 when none; UpdateRescueUI opens the action window over it
    // (the names are not the original's)
    gf::GF_OBJ_HANDLE* m_rescueObj;
    bool m_rescueOpen;
    // UpdateBattleTime's battle time display (the names are not the original's): the object whose time it shows,
    // -1 when none; NotifyRecordUpdate's object, -1 when none (a new record notice when the two meet); whether
    // GfMenuObjBtlTime is open; whether its time limit notice was given. ChallengeBattleManager resets all four
    gf::GF_OBJ_HANDLE* m_battleTimeObj;
    gf::GF_OBJ_HANDLE* m_recordObj;
    bool m_battleTimeOpen;
    bool m_timeLimitNoticed;
    mm::mtl::FixedVector<TutorialInfo, 36> m_tutorials;  // RegisterTutorial queues (the name is not the original's)
    // UpdateTutorial: 1 s after a tutorial starts, counted down by the frame time; ChallengeBattleManager waits
    // while it is positive (the name is not the original's)
    float m_tutorialWait;
    unsigned int m_elementComboSerial;  // StartElementalComboDirectionUI's ids, from 1 (the name is not the original's)
    // UpdateMenuData: per party, the bit set of its blades' elements (1 << attribute), worked out once a battle
    // (the name is not the original's)
    unsigned short m_partyElements[3];
    unsigned short m_reservedEE;  // only the constructor writes it (zero; the name is not the original's)
    // UpdatePartyGauge: the last value given GfMenuObjPartyGauge::setLimit (the name is not the original's)
    unsigned char m_shownGaugeLimit;
    // flags from 0xF1, one 16-bit storage unit (the names are not the original's)
    bool m_partyElementsSet : 1;  // UpdateMenuData: m_partyElements is worked out; cleared out of battle
    // UpdateMenuData passes these to GfMenuReference::setReversePaletteBtnState(slot, state) and clears them:
    // slot 0 and 3 state 1; slots 0-3 state 2 (NotifyInput 3-6 set those)
    bool m_reverseSlot0State1 : 1;
    bool m_reverseSlot3State1 : 1;
    bool m_reverseSlot0State2 : 1;
    bool m_reverseSlot1State2 : 1;
    bool m_reverseSlot2State2 : 1;
    bool m_reverseSlot3State2 : 1;
    // UpdateMenuData sets it while the leader is in battle (not game over); GfGameTarget's changeMode,
    // selectRight/selectLeft and startNearTarget test it
    bool m_leaderInBattle : 1;
    bool m_dispHud : 1;  // UpdateMenuData: GfMenuManager::isDispHud(0) while m_leaderInBattle
    bool m_forcedTutorial : 1;  // RegisterTutorial sets it for a forced tutorial
    bool m_waitTutorial : 1;  // RegisterTutorial sets it for a tutorial that waits on m_leaderInBattle/m_dispHud
    // UpdatePartyGauge calls GfMenuObjPartyGauge::damage while set; NotifyMapChange clears it
    bool m_partyGaugeDamage : 1;
    bool m_shownGaugeLock : 1;  // UpdatePartyGauge: the last value given GfMenuObjPartyGauge::setLock
};
}  // namespace btl

#endif
