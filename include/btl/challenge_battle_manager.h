#ifndef BTL_CHALLENGE_BATTLE_MANAGER_H
#define BTL_CHALLENGE_BATTLE_MANAGER_H

#include "classes/mm/mtl/PtrSingleton.h"
#include "classes/mm/mtl/ReferenceObject.h"

// The class of application/BF2/battle/challenge_battle_manager.cpp (table 0x7100B3A9C8,
// singleton 0x7100B939B0; not in 1.0.0). 2.0.0's symbols name ChallengeBattleManager and its functions.

namespace btl { class BattleCharacter; }
namespace fw { class UpdateInfo; }
namespace gf { class GfMenuCallContext; }

namespace btl {

// table 0x7100B3A9C8 (slot 0 its destructor, which only clears the singleton); 0x30 bytes (Create allocates
// so many)
class ChallengeBattleManager : public ::mm::mtl::PtrSingleton< ::btl::ChallengeBattleManager> {
public:
    // which result telop CreateTelop opens: 0 the success one, anything else the failure one (time up when m_timeUp
    // is set); the enumerators are not known
    enum TELOP_TYPE {};
    // out of line on Switch 2 (Create calls it with its new object); no get()==0 assert
    ChallengeBattleManager();
    virtual ~ChallengeBattleManager() {}  // slot 0
    // 2.0.0's symbols name it. btl::BattleManager::Initialize calls it after DataManager's create. What it
    // does: allocates the unit's ChallengeBattleManager (the new cites "battle/challenge_battle_manager.cpp"), whose PtrSingleton
    // constructor asserts get()==0.
    static void Create();
    // 2.0.0's symbols name it. What it does: deletes that object; btl::BattleManager::Finalize
    // calls it between BladeArtsManager::Destroy and DataManager's (the reverse of the create order).
    static void Destroy();
    // Switch 2: Destroy deletes the manager with no null test, which a member call on it before the delete gives
    // (as in TalkManager's Destroy); nothing of it is left in the code. The name follows TalkManager's and is
    // not the original's
    void Finalize() {}
    // 2.0.0's symbols name it. btl::BattleManager::update calls it with its update info between
    // CharacterManager::Update and BladeArtsManager::Update (the managers' static Update(const fw::UpdateInfo&) slot).
    // What it does: the singleton's UpdateProc(info).
    static void Update(const fw::UpdateInfo& info);
    // the original's symbol names it; btl::BattleManager::update calls it between CharacterManager::PreUpdate and
    // BladeArtsManager::PreUpdate
    static void PreUpdate(const fw::UpdateInfo& info);
    // 2.0.0's symbols name it (a const member that reads no ChallengeBattleManager). What it does: BattleGlobal's pad_5c50
    // (BattleCharacter::DropItem).
    float GetDropEtherCubeRate() const;

    // 2.0.0's symbols name them. What they do: IsProc: m_state != 0 (25 callers: BattleGlobal::PreUpdateProc,
    // BattleManager::CheckBattle, Utility::IsEnableEventStart, ...)
    bool IsProc() const;
    // NotifyStartTelop: TalkManager::PlayNarrationVoice(0x30, 0, 0), then m_narrationWait = 2.75
    // 2.0.0's symbols name them. What they do: release m_telopContext and reset m_time..m_timeUp
    // (GfMenuReference::setBattleTime(0), DataManager's SetPartyGauge(0, false), gf::GfMenuObjBtlTime::reset); Start
    // only while m_state is 0 and then loads m_waveNum/m_waveIndex from lbl_7100EB7DBC and sets m_state; End only while
    // m_state is set, clears it and sets bit 15 of a halfword in each of DataManager's 18 entries; Retry only while
    // m_state is set.
    void ResetData();
    void Start();
    void End();
    void Retry();
    void NotifyStartTelop();
    // IsResult / IsExit: m_state above 149 / above 199
    bool IsResult() const;
    bool IsExit() const;
    // 2.0.0's symbols name it. What it does: returns the byte at 0x8 of the .bss object 0x7100EB7DBC (this unused).
    bool IsWaveFinished() const;
    // SetBGMID: m_bgmId = value while m_state is set (EnemyParameter's SetupBGM passes its BGM id)
    void SetBGMID(unsigned int value);
    // AddScoreByID: while m_state is set, AddScore(BDAT 78's "Score" of id, false), then character's
    //   DropEtherCubeByScoreID(id) when one is given (BattleCharacter::DeadProc, CharacterParameter::SetElementalComboID)
    void AddScoreByID(int id, BattleCharacter* character);
    // AddScore: while m_state is set, gf::SCOM_ADD_SCORE::create(score) for a score, unless m_kind is 2 or 3 and not
    //   always (BattleCharacter::DeadProc)
    void AddScore(int score, bool always);
    // AddEtherCube: gf::SCOM_ADD_ECUBE::create(value) for a value while m_state is set
    void AddEtherCube(int value);
    // GetWinWalkRestTime: while m_state is 160, BtlSystemBalanceAccess's pad_120 less m_stateTime (0 when not above 0,
    //   -1 otherwise) and in flag whether it is at most 5, or not above 0, or below 30% of pad_120
    float GetWinWalkRestTime(bool& flag) const;
    // IsRetryProc: m_state is 201 and GfGameManager::isFadeout()
    bool IsRetryProc() const;
    // IsWaveInterval: m_state in 100..149
    bool IsWaveInterval() const;
    // IsEnableAutoHeal: false without m_state; with m_kind 3 whether CharacterManager has no battle enemy, else
    //   IsWaveInterval()
    bool IsEnableAutoHeal() const;
    // IsWin: m_state in 157..161
    bool IsWin() const;
    // IsEnableOperate / IsEnableEnemyBattle / IsEnableReturnHome: true without m_state; else m_operate != 0 / m_state
    //   in 50..149 / m_kind == 3
    bool IsEnableOperate() const;
    bool IsEnableEnemyBattle() const;
    bool IsEnableReturnHome() const;
    // 2.0.0's symbols name it. What it does: whether getBattleArenaMenuInfo()'s m_value4 (seconds) less m_time is at
    // most 300.
    bool IsChallengeTimeWarning() const;
    // 2.0.0's symbols name it. What it does: the per-frame update: m_state's state machine (1..3 start, 51 and
    // 101..104 the waves, 151..156 the loss and its retry window, 157..161 the win, 201/202 the exit), then the
    // gimmick's suspend, m_operate, the time m_time and the state's time m_stateFrameTime/m_stateTime, the start
    // telop's narration (m_narrationWait), RetireProc and the BGM id m_bgmId.
    void UpdateProc(const fw::UpdateInfo& info);
    // 2.0.0's symbols name it. What it does: true once m_failed is set; otherwise, while no pause, camera direction or
    // chain attack runs, sets m_failed on game over, or m_failed and m_timeUp once m_time reaches the challenge's
    // seconds.
    bool CheckChallengeFailure() const;
    // 2.0.0's symbols name it. What it does: drops ether cubes (gf::GfFobjDropitem::emitDropitems) around the
    // controlled character while the arena menu info's float at 0xAD4 is above 0.
    void DropLoseEtherCube();
    // the symbols name it (UpdateProc calls it). What it does: false while a pause, camera direction or chain attack runs (the tests of
    // CheckChallengeFailure)
    bool IsEnableResultProgress() const;
    // the symbols name it (UpdateProc calls it). What it does: resets m_telopContext (creates it the first time) and opens
    // GfMenuObjBtlchTelop's result telop (type 3) on it: value 0 for type 0, else 2 when m_timeUp is set, 1 otherwise
    void CreateTelop(TELOP_TYPE type);
    // 2.0.0's symbols name it. What it does: m_retireStep's retire step: 0 asks (common window 290, pause 7) when the
    // pad's button allows it, 1 waits for the window's answer (m_retireResult = 2 or 3, m_state = 153).
    void RetireProc(const fw::UpdateInfo& info);

    // the context UpdateProc opens GfMenuObjBtlchTelop's menu with (states 151 and 158); released (and cleared) by
    // Start/End/Retry and by UpdateProc once it terminates
    ::gf::GfMenuCallContext* m_telopContext;
    // the challenge's elapsed seconds: UpdateProc adds each frame's time up to the challenge's seconds;
    // UIManager::UpdateBattleTime shows it once GetWinWalkRestTime has no time left (the name is not the original's)
    float m_time;
    // the fields below have role names from their uses (none is the original's)
    float m_stateFrameTime;  // UpdateProc adds the frame time while the state stays, zero on a change (5 s/10 s waits)
    float m_stateTime;  // the same with the delta time (GetWinWalkRestTime's walk time)
    float m_narrationWait;  // NotifyStartTelop's 2.75 s, counted down by UpdateProc before the start narration
    unsigned short m_waveNum;  // GmkBattleChallenge::sm_battleStatus's m_waveNum (Start, PreUpdate)
    unsigned short m_waveIndex;  // its m_waveIndex (Start, PreUpdate)
    unsigned short m_bgmId;  // SetBGMID's value
    unsigned char m_state;  // 0 while no challenge battle runs; most functions test it
    unsigned char m_retireStep;  // RetireProc's step
    unsigned char m_retireResult;  // RetireProc's answer of the retire window (2 or 3)
    unsigned char m_kind;  // the challenge's kind (PreUpdate copies the info's m_kind; 4 at first)
    unsigned char m_challengeId;  // its BDAT_BTL_ChBtl row (the info's m_id; Utility::AI_GetChallengeID returns it)
    unsigned char m_operate;  // IsEnableOperate's answer, set by UpdateProc
    mutable bool m_failed;  // CheckChallengeFailure (const) sets it; a bool (Switch 2 tests it with tbz)
    mutable unsigned char m_timeUp;  // CheckChallengeFailure (const) sets it with m_failed when the time ran out
};

}  // namespace btl

#endif
