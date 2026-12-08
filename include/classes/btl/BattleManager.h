#ifndef CLASSES_BTL_BATTLEMANAGER_H
#define CLASSES_BTL_BATTLEMANAGER_H

#include "classes/gf/IGfEvent.h"
#include "classes/mm/mtl/PtrSingleton.h"

namespace gf { class GfSetupParam; }
namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; }

namespace btl {
// table 0x7100B3A5A0; the base at 0x8 is gf::IGfEvent (its table at +0x48 holds IGfEvent's 63 slots, with
// gevMapjump, gevBattleStart and gevBattleEnd overridden by thunks; Initialize registers this with
// GfEvent::addEventCallback)
class BattleManager : public ::mm::mtl::PtrSingleton< ::btl::BattleManager>, public gf::IGfEvent {
public:
    // Switch 2: out of line (build tail-calls it); it calls Initialize
    BattleManager(const gf::GfSetupParam& param);
    static void build(const gf::GfSetupParam& param);
    static void destroy();
    static void update(const fw::UpdateInfo& info);
    void Initialize(const gf::GfSetupParam& param);
    void Finalize();
    void Update(const fw::UpdateInfo& info);
    void postUpdate(const fw::UpdateInfo& info);
    // the original's symbols name these; Update calls them in this order
    bool CheckGameOver(const fw::UpdateInfo& info);
    static void CheckBattle();
    void CheckInBattle();
    // the original's symbol names it (a member that never reads this; its callers pass x0 unset). Sends a
    // MsgPcBattleStart(0) to the object of a character not yet in battle when it may join (force skips the target-state checks)
    void CheckInBattleCharacter(gf::GF_OBJ_HANDLE* handle, bool force);
    virtual ~BattleManager();  // slot 0
    virtual void gevBattleStart();  // slot 2
    virtual void gevBattleEnd();  // slot 3
    virtual void gevMapjump(gf::GEV, gf::MapjumpCallbackInfo const&);  // slot 4
    static bool isInitialized();
    static void NotifyQuestTask(unsigned int id);
    void QuestTaskProc(unsigned int id);
    // (the field names below are not the original's)
    // CheckGameOver: how long the downed leader has waited for a rescue (game over at 15); Update hands
    // m_rescueWaitTime / 15 to BattleGlobal
    float m_rescueWaitTime;
    bool m_initialized;
    bool m_active;  // Update does nothing while clear; Initialize sets it, gevMapjump sets it for GEV 7 only
    bool m_gameOver;  // Update sets it on game over (unless the dead sequence starts); CheckGameOver answers it
    bool m_winVoicePlayed;  // Update plays CharacterManager::PlayEnemyWinVoice once per game over
};
}  // namespace btl

#endif
