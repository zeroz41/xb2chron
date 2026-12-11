#ifndef CLASSES_GF_TUNK_B6AD28_H
#define CLASSES_GF_TUNK_B6AD28_H

#include "classes/gf/SCOM.h"

namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; class GAME_VOICE_HANDLE; }

namespace gf {
// the arena message type a SCOM_BATTLE_ARENA carries (2.0.0's constructor symbol names the type; the create
// functions pass 4, 3, 6, 5 and 0x14; the enumerators' names are unknown)
enum CHBTLMSG {};

// table 0x7100B6AD28 (no RTTI name): a type-0x55 request whose exec sends the arena game mode (GfGameArena) a
// MsgGameBtlArena carrying m_type and m_param; five create placeholders queue it with a fixed type and parameter 0
class SCOM_BATTLE_ARENA : public ::gf::SCOM {
public:
    // 2.0.0's signature; Switch 2 keeps it out of line (0x7100658D50), the create functions pass a new handle
    SCOM_BATTLE_ARENA(GF_SCOM_HANDLE* handle, CHBTLMSG type, unsigned int param);
    virtual bool exec(fw::UpdateInfo const&);  // slot 2
    // Switch 2 returns nothing (x0 is left as the constructor's this; ChallengeBattleManager::UpdateProc ignores it)
    static void createWin();
    static void createLose();
    static void createRetry();
    static void createGiveUp();
    static void createLoseStart();
    // 2.0.0's symbols name the next three. When the arena exists, sends it MsgGameBtlArena type 0x12 with a and b
    // in pad_34/pad_38 and id in pad_3C. Caller: btl::ChallengeBattleManager::UpdateProc
    static void createPlayJingle(unsigned int id, float a, float b);
    // GfGameVoice::playVoice(6, 0xDC3, table 0x7100B6AD58[row][ml::mtRand(4)], CV_PRIO 3).
    // Caller: GfArenaReward::playVoice
    static void createAfterVoice(unsigned int row);
    // for the first count handles that are valid drivers of BDAT id 1..6 or 9, plays one of two voices from tables
    // at 0x7100B6ADD8 (the voice it plays, else null). Caller: GfArenaReward::playReturnVoice
    static GAME_VOICE_HANDLE* createReturnVoice(GF_OBJ_HANDLE** handles, unsigned int count, bool flag);

    // the names are not the original's: the message's type and its first parameter word
    unsigned int m_type;
    unsigned int m_param;
};
}  // namespace gf

#endif
