#ifndef CLASSES_BTL_BATTLECHARACTER_H
#define CLASSES_BTL_BATTLECHARACTER_H

#include "btl/ActionCommand.h"
#include "mm/Quat.h"
#include "mm/Vec3.h"
#include "mm/mtl/FixStr.h"
#include "classes/btl/ElementalComboManager.h"
#include "classes/gf/pc/InputID.h"

namespace btl { class CharacterParameter; }
namespace btl { struct ARTS_SLOT_DATA; struct ARTS_DATA; }
namespace btl { class GROUP_DATA; }
namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; }
namespace navi { class NvmshAcObj; }
namespace gf { class GfObj; }
namespace gf { class GfComProperty; }
namespace gf { class GfComEffectCaster; }
namespace gf { class EnviromentSensor; }
namespace gf { class MsgObjectNotifyAsmCallback; }
namespace gf { class MsgObjectNotifyDead; }
namespace gf { class MsgObjectNotifyDamage; }

// 1.0.0's name (BattleCharacter::PlaySE's parameter, mangled at global scope); its values are not recovered
enum BTL_SE {};

namespace btl {
// table 0x7100B3AA08
class BattleCharacter {
public:
    enum ANIM_ID : unsigned char;
    BattleCharacter();
    virtual ~BattleCharacter();  // slot 0
    // 1.0.0's names, from its table (same slots); StateBattleActionBase::BeforeUpdate forwards to the first
    virtual void BeforeUpdate(fw::UpdateInfo const&);  // slot 2
    virtual void Update();  // slot 3
    virtual void AfterUpdate();  // slot 4
    virtual void SetAnimationCallback(btl::BattleCharacter::ANIM_ID, int, int, char const*);  // slot 5
    virtual void OnLandCallback(bool, bool);  // slot 6
    virtual void LandingCallback();  // slot 7
    virtual void BoundCallback();  // slot 8

    // a hit that skips the attack's own calculation (ButtonChallenge's result damages the challenge's target with
    // one; the field names are not the original's)
    struct DIRECT_DAMAGE_DATA {
        // HealHpRate and HealDirect build one on the stack: 0x10-0x14 zeroed (one word and a byte), then
        // pad_10 set to 1
        DIRECT_DAMAGE_DATA()
            : pad_10(0), pad_11(0), pad_12(0), pad_14(false) {}
        BattleCharacter* m_attacker;
        int m_type;              // ButtonChallenge gives 0x12-0x15 by the result
        unsigned int m_damage;
        unsigned char pad_10;
        unsigned char pad_11;
        unsigned short pad_12;
        bool pad_14;
    };
    CharacterParameter* GetCharacterParameter(bool);
    CharacterParameter* GetCharacterParameterConst(bool) const;
    // plays a battle sound effect (ElementalComboManager::CreateBreakEffect passes (1, 0x1F, nullptr, true)): the
    // "btl_<GetSeTag>_<no>" sound of the GfComSound at pos (relative to m_pos), with its attribute variable set to
    // m_seAttribute once when that is below 9 (then reset to 9), else to the parameter's GetAttribute; answers
    // GfComSound::playSe
    bool PlaySE(BTL_SE se, int no, const mm::Vec3* pos, bool follow);
    void PlaySystemSE(BTL_SE se, int no, bool, bool);
    void StopSE(BTL_SE se, int no);
    // the original's symbols name them. What they do: for an attribute 1-8, PlaySE(1, 9 + attr) / PlaySE(1, 0x11 +
    // attr) at pos, following
    void PlayHitAttrSE(int attr, const mm::Vec3* pos);
    void PlayHitBulletSE(int attr, const mm::Vec3* pos);
    // the original's symbol names it. What it does: a hit sound by the parameter's m_enMaterial (0: 1-4, 1: 5-8; kind 1
    // or 2, +1 when critical) at pos, following
    void PlayHitSE(int kind, bool critical, const mm::Vec3* pos);
    // the original's symbol names it. What it does: plays sound no of m_seType (not following) and, when it
    // played, keeps both in pad_1070 (the type in its low 11 bits, no above)
    void PlayArtsSE(int no);
    // the original's symbol names it. What it does: the sound type PlaySE takes for type: 60000 and 60001 answer 1
    // and 2, 60002 the weapon's (Utility::GetWeaponSeType), 60003 the attribute's (Utility::GetAttrSeType(attr)),
    // 60004 m_seType; any other is its own
    int GetSeType(int type, int attr) const;
    // 2.0.0's symbols name it (1.0.0's GetWeaponEffectCaster sat here). What it does: its parameter's
    // IsSeriousBattleEnemy for a living non-player character in battle while BattleGlobal's m_challengeAnySuccess is
    // set, else false
    bool IsSeriousBattleEnemy() const;
    // where the character stands to the target, 0-3 (Utility::AI_GetTargetDirection answers it plus 1); the bool
    // it sets makes the answer void
    unsigned char CheckAttackPosition(gf::GF_OBJ_HANDLE* target, bool, bool* out) const;
    // takes target (or the character m_aiArtsTarget names, once) as m_subTargetHandle, with its attack position and
    // weapon distance; the controlled character hands it to BattleGlobal
    void SetAttackTarget(gf::GF_OBJ_HANDLE* target);
    void CheckWeaponDistance(gf::GF_OBJ_HANDLE* target);
    // the first object of the character's weapon (its party slot's, its Ira driver's, or its mount's), the other
    // one when unset; the second first when the bool is set; (GF_OBJ_HANDLE*)-1 for none
    gf::GF_OBJ_HANDLE* GetWeaponObjectHandle(bool) const;
    // m_isBattleIgnore for a player-side non-blade (without pad_F09_3): set unless it is the controlled character
    // and dead
    void SetupRescueTarget();
    // pad_11B3_5 for a player-side non-blade (without pad_F09_3), from its class's "Pot" flag
    void SetupPickupHealPot();
    // what the enemy's battle states hand an animation annotation to (1.0.0's name)
    void AsmCallback(const gf::MsgObjectNotifyAsmCallback& msg);
    // the PC's battle states hand it the damage message 0x100003A they receive
    void NotifySufferDamage(const gf::MsgObjectNotifyDamage& msg);
    // the PC's battle action states call it (true, false) on message 0x100000B
    void SetExitBattle(bool, bool);
    void NotifyChangeAttr(gf::GF_OBJ_HANDLE* handle, unsigned int attr, unsigned int prevAttr);
    bool StartBladeSupport(int param);
    // the original's symbol names it; enhances 0xAF (with full) / 0xB0 / 0x1A2, recast, chain count and UI
    void SuccessChain(int param, bool full);
    // the sensor of the object's GfComEnvSensor (a player's through GfComPropertyPc::getEnvSensor, else slot 11 of
    // its property's owner)
    const gf::EnviromentSensor* GetEnviromentSensor() const;
    // 2.0.0's symbols name it (1.0.0's CheckPowerCharge also multiplies the damage rate). What it does: for buff 3,
    // multiplies BattleGlobal's damage rate of the id by 1 + its effect / 100; unless BattleGlobal's
    // m_challengeAnySuccess is set it needs the parameter's slot 64 (IsDriver(false)) to hold first. Answers whether
    // the buff was on.
    bool CheckPowerCharge(unsigned int id);
    // DataManager::RequestPermit grants no permit to a blade for which it holds
    bool CheckInvalidSpAttack();
    // 2.0.0's symbols name it (carried as CheckPowerCharge before). What it does: for a non-blade with buff 0x20 on,
    // adds its effect / 100 to BattleGlobal's damage rate of the id and marks it (SetTalentMinochiAttack)
    bool CheckTalentMinochi(unsigned int id);
    // 2.0.0's symbols name it. What it does: as CheckPowerCharge for buff 0x23: while the buff is on, adds its effect /
    // 100 to BattleGlobal's damage rate of the id, marks the id's attack as an angry arts attack
    // (SetAngryArtsAttack) and clears the buff; answers whether the buff was on. Callers: ActionArts,
    // ActionBladeArts, ActionSpAttack.
    bool CheckAngryArts(unsigned int id);
    // with the parameter angry and holding its angry arts, an arts of kind 1 or 2 gives the non-blade (itself or its
    // buddy) buff 0x23 at the character's head, then uses the angry arts up
    void StartAngryArts(const ARTS_DATA& arts);
    // a player-side character's trust change of BDAT 0xF row type ("Point"): every party character's for type 1, else
    // its own (AddTrust)
    void FluctuateTrust(int type, int value);
    void AddTrust(unsigned int point, int value);
    void RecoverNextBladeArtsRecast();
    bool CheckPermitArts(unsigned int);
    void SpeakArtsVoice(const ARTS_DATA& arts);
    // sends the effect caster a MsgFxRimBloom for the one-shot rim blooms 23-30
    void SetOneShotRimBloom(int id);
    // sets the collision object's and the object info's priority, keeping the first values they replace
    void SetCollisionPriority(int priority);
    void ResetCollisionPriority();
    void WriteBackChrCollisionFlag();
    // the original's symbol names it. What it does: keeps the flag in m_chrCollision and writes it back when it
    // changed (or while pad_F09_3 is set)
    void SetChrCollisionFlag(bool on);
    bool IsDead(unsigned int) const;
    // whether the two characters' heights (from m_pos.y up by their parameters' pad_30) overlap
    bool IsOverlapVert(const BattleCharacter* other) const;
    bool IsControlCharacter() const;
    // the original's symbol names it; BattleManager::QuestTaskProc passes a quest task's ReduceEnemyHP / ReducePCHP
    void SetLimitHP(int hp);
    bool IsControlCharacterGroup() const;
    void SetWeaponType(int type);
    void NotifyDirectDamage(const DIRECT_DAMAGE_DATA& data);
    // heals rate of the max HP (at least 1) as a direct damage of the given type from attacker
    void HealHpRate(float rate, int type, BattleCharacter* attacker);
    // HealHpRate on every character Utility::GetCharacterList gives for the character's handle (mode 1, flags 0x23)
    void HealFriendHpRate(float rate, int type, BattleCharacter* attacker);
    // heals the balance's revive rate plus enhances 0xA8 (own) and 0xA9 (the rescuer's), at most all of the max HP
    void ReviveHeal(BattleCharacter* rescuer);
    // sets or clears pad_F03_7 by the arts' gravity window against the stage and the animation frame
    void ArtsGravityProc(const ARTS_DATA& arts, int stage);
    // 2.0.0's symbols name it. What it does: NotifyDirectDamage of a DIRECT_DAMAGE_DATA {attacker, type, damage} with
    // pad_10 = 1, as HealHpRate builds it; only caller SwitchFormationForIra.
    void HealDirect(unsigned int damage, int type, BattleCharacter* attacker);
    // HealDirect of value * rate (rounded up past .998, at least 1) on every character Utility::GetCharacterList gives
    // for the character's handle (mode 1, flags 0x23)
    void HealFriendByRate(unsigned int value, float rate, int type, BattleCharacter* attacker);
    // whether a driver of party slots 0-2 other than handle is dead (IsDead(0)); only caller AI_OCG; out of line
    // in 3.0.1 only (inlined in 2.0.0's AI_OCG), so no donor name
    static bool fn_7100079B60(gf::GF_OBJ_HANDLE* handle);
    // whether one of the num input ids is pressed (IsInputButtonDirect), playing BattleGlobal::PlayErrorSE then;
    // only caller AIUpdate; out of line in 3.0.1 only, so no donor name
    bool fn_7100072120(const unsigned char* ids, int num) const;
    void AddBladeArtsRecast(int, float);
    void FluctuateKizuna(int, float);
    void AddPartyGauge(float);
    bool IsAngry() const;
    // 2.0.0's symbols name it (1.0.0's IsBlade() const; 2.0.0 gave some of its callers IsBlade(bool))
    bool IsBackward() const;
    bool IsBattle() const;
    void BattleEndInitialize();
    // 1.0.0's names: 1.0.0's CharacterManager::PreUpdateProc and PostUpdateProc call them first on every character
    // with their UpdateInfo, where 3.0.1's call PreManagerUpdate and PostManagerUpdate
    void PreManagerUpdate(const fw::UpdateInfo& info);
    void ManagerUpdate(const fw::UpdateInfo& info);
    void ManagerUpdate_Attack();
    void PostManagerUpdate(const fw::UpdateInfo& info);
    void UpdateHateRingData();
    // the arts slot a blade art would use (BladeArtsManager::RegisterBladeArts registers none below 0)
    int IsActBladeArts(int, bool) const;
    // CharacterManager::Register gives the character its handle and its slot index
    void Initialize(gf::GF_OBJ_HANDLE* handle, int index);
    // the original's symbol names it. What it does: clears the custom voice words and entries (pad_ECC, pad_ED0,
    // pad_ED4), then reads the blade's personality row of BDAT table 0xE (Custom01-03 / CustomParam01-03)
    void SetupCustomVoiceData();
    // 2.0.0's symbols name it. What it does: while BattleGlobal's flags allow and the character lives, looks m_bdatID
    // up in BDAT table 0x100 (GfDataBdat::getFP) and updates the character from it.
    void CheckTutorialEnemy();
    gf::GF_OBJ_HANDLE* GetRescueTarget() const;
    // the original's symbols name them: the parameter's IsBoss / IsNamed (false without one)
    bool IsBoss() const;
    bool IsNamed() const;
    // the original's symbol names it: the animation component's isEnd on layer 0 (true without one)
    bool IsAnimationEnd() const;
    // the original's symbol names it. What it does: for an enemy (not m_isPlayer) with a parameter,
    // EnemyParameter::ResetHate(-1, false)
    void ResetHate();
    // the original's symbol names it: HateRingManager's GetHateEnemyNum for the parameter's group (0 without one)
    unsigned char GetHateEnemyNum() const;
    // the original's symbol names it. What it does: shows UIManager's elemental effect UI for the id once (see
    // m_dispElementalEffect)
    void DispElementalEffectUI(int id);
    gf::GF_OBJ_HANDLE* GetNearHealPotPosition(float dist, mm::Vec3& pos) const;
    // the id the AI scripts know the character by: its index for a player character, 100 more for an enemy (the
    // Utility::AI_ getters compute it so; the name is not the original's)
    int GetAiChrID() const {
        return m_isPlayer ? m_index : m_index + 100;
    }
    // 1.0.0 has it out of line (TalkManager::PlayVoice(int, int) calls it); 3.0.1 inlines it
    bool IsPlayer() const {
        return m_isPlayer;
    }
    bool SetAngry(bool, float);
    int GetKizunaStage(float*) const;
    bool StartBackHome();
    bool MoveStop(bool);
    void AddKizuna(float);
    void AddKizunaStage(int add);
    float GetKizunaMoveSpeedRate() const;
    void SetScout(bool);
    void SetSuperArmorTime(float);
    // answers for a player character while BattleGlobal's m_kakusei is set: first true, second whether the BDAT ID
    // is 1 (while parameter slot 64 holds) or 1003; both false while m_challengeAnySuccess is set
    void IsKakuseiEffect(bool&, bool&) const;
    bool IsInAttackRange(int, float*) const;
    // with BattleGlobal's m_challengeAnySuccess and pad_83c3_1 set, holds for
    // a player-side character the player does not control that stands 5 or more from the controlled one (or when
    // there is none).
    bool IsDisableActionByTacticsCall() const;
    // false when the character (and with the argument its parameter's
    // driver) stands more than 3 above its land height, or in water reaching pad_34 above it; fliers pass.
    bool IsEnableArtsHeight(bool) const;
    // takes SirenBattleManager's situation point for the argument and keeps
    // the offset to it (m_actionVec) and its direction (m_turnDir).
    void SirenModifySetting(int);
    bool IsEnableTurnAI() const;
    void TurnTarget(bool, bool, bool);
    // 2.0.0's symbols name it; 1.0.0's ButtonChallenge::ResultProc calls IsBlade() const, with no argument.
    // A member: called on CharacterManager::GetCharacterConst's character. What it does: ButtonChallenge asks it
    // with true; when it holds, the challenge's character is a blade and its driver (the parameter's handle) acts.
    bool IsBlade(bool) const;
    // 2.0.0's symbols name it. What it does: with true, unless CheckResistReaction(2, nullptr, true) resists, blows the
    // character back (strength from BDAT table 0x3A's "PowLv%d_%s" row), sets its action 0x10 and notifies TalkManager
    // trigger 0x31; then fades out (or, with BattleGlobal's flag bit 0, removes) the effect whose id it keeps at 0x15C
    // and clears the id.
    void NotifyMindEyeEnd(bool blow);
    void SetBlow(const mm::Vec3& dir, float horizontal, float vertical, float);
    void NotifyBuffEnd(int buff, float effect, bool);
    // 2.0.0's symbols name it; 1.0.0's ResultProc calls GetWeaponAttack(bool, bool) const in its place, with one argument
    // fewer. A member: as IsBlade. What it does: gives the attack ButtonChallenge adds to the stat for its
    // damage; ButtonChallenge passes its param's flag, false, false.
    float GetWeaponAttack(bool, bool, unsigned int) const;
    // 2.0.0's symbols name it; 1.0.0's ResultProc calls GetFriendEnhanceRate(int, bool) const in its place, with one
    // argument fewer. A member: as IsBlade. What it does: ButtonChallenge passes 0xB9, 0, 0 and adds a positive
    // result to the party gauge.
    float GetFriendEnhanceRate(int, bool, bool) const;
    // 2.0.0's symbols name it; 1.0.0's ResultProc calls AchieveCondition(int, unsigned int) const in its place, with the
    // same arguments (0xC, 0): the rename's evidence. A member: as IsBlade.
    void AchieveCondition(int, unsigned int) const;

    // the index into m_aActionFuncList (its Action/ActionCommand/ActionCommandEnd triples); the enumerator names
    // follow 1.0.0's function names in that table, they are not the original's. 7 and 10 are 3.0.1's new actions.
    enum ACTION_ID : unsigned char {
        ACTION_IDLE = 0,
        ACTION_PUT_OUT_WEAPON = 1,
        ACTION_PUT_AWAY_WEAPON = 2,
        ACTION_RUN = 3,
        ACTION_KIZUNA_MAX = 4,
        ACTION_ATTACK = 5,
        ACTION_ARTS = 6,
        ACTION_BLADE_ARTS = 8,
        ACTION_BLADE_CHANGE = 9,
        ACTION_SP_ATTACK = 11,
    };
    enum BLADE_TIMER_MODE : int;
    enum ALPHA_PROC_ID : int;
    // an alpha fade RegisterAlphaAnimation starts (the names are not the original's): the rate it started from,
    // its target, the rate now, the time it takes and the frames run
    struct ALPHA_ANIMATION {
        float m_startRate;
        float m_targetRate;
        float m_rate;
        float m_time;
        int m_frame;
    };
    enum ANIM_SPDATA_TYPE : int;
    enum DROP_ITEM_TYPE : int;
    enum RIMBLOOM_ID : int;
    // what an AI move asks for (Utility's AI_StartMove* fill it for AI_Move); the field names are not the original's
    struct AI_MOVE_PARAM {
        AI_MOVE_PARAM() :
            m_value0(0.0f), m_value1(0.0f), m_type(0), m_pos(nullptr),
            m_target(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {}
        float m_value0;
        float m_value1;
        int m_type;  // 0 target, 2 front, 3 side, 7 backward, 10 position ...
        const mm::Vec3* m_pos;  // AI_StartMovePosition's position
        gf::GF_OBJ_HANDLE* m_target;  // -1 for none
    };

    // what an AI move targets (AI_Move, AI_Rescue and AI_PickupHealPot fill one on the stack for SetAiMoveTarget;
    // AI_Rescue passes state 0x14 and time 10); the field names are not the original's
    struct AI_MOVE_TARGET_PARAM {
        gf::GF_OBJ_HANDLE* m_target;  // -1 for none: then m_pos is the place to move to
        mm::Vec3 m_pos;
        mm::Vec3 m_dir;
        float m_distance;
        unsigned char m_state;
        int m_index;
        float m_time;
        int m_value;
        bool m_flag;
    };
    // the AI move's state SetAiMoveTarget fills from AI_MOVE_TARGET_PARAM, cleared as one block of 0x40 bytes (the
    // original's eight 8-byte zero stores cover the Vec3s' fourth lanes; the constructor clears it the same way);
    // the names are not the original's
    struct AI_MOVE {
        mm::Vec3 m_pos;
        mm::Vec3 m_dir;
        int m_state;
        int m_rescueTarget;
        int m_value;
        int m_flag;
        float m_distance;
        // SetScout adds 10 to it when scouting starts
        float m_scoutTime;
        // 1 for a moving kind of character: IsMove holds, IsScout/SetScout act
        int m_kind;
        unsigned char pad_3C[0x4];
    };
    // the AI move's requests, one word SetAiMoveTarget clears whole (the names are not the original's)
    struct AI_MOVE_FLAGS {
        unsigned int pad_0 : 1;
        // MoveStop's requests: bit 1 for MoveStop(false), bit 2 for MoveStop(true)
        unsigned int m_moveStopReq : 1;
        unsigned int m_moveStopReqArg : 1;
        unsigned int pad_3 : 1;
        // IsScout returns it
        unsigned int m_isScout : 1;
        unsigned int pad_5 : 27;
    };

    void SetAction(ACTION_ID id, bool, bool, int param, float value);
    // gf::enemy::StateBattle::Enter and Leave call them as the enemy enters and leaves its battle state
    void NotifyBattleStart(bool);
    void NotifyBattleEnd();
    // the AI's action requests (Utility's AI_StartAction*/AI_StartMove* call them with m_state)
    bool IsProcAI(bool) const;
    bool AI_Attack(ACTION_ID id, bool);
    bool AI_Arts(ACTION_ID id, int slot);
    bool AI_BladeChange(ACTION_ID id, int);
    bool AI_Rescue(ACTION_ID id, int index);
    bool AI_SpAttack(ACTION_ID id, bool, bool);
    void SetAiMoveTarget(const AI_MOVE_TARGET_PARAM& param);
    bool AI_Move(ACTION_ID id, bool, const AI_MOVE_PARAM* param);
    bool AI_HanaBusterReboot(ACTION_ID id);
    void DropItem(DROP_ITEM_TYPE type, bool);
    void SetRimBloom(RIMBLOOM_ID id, bool on);
    // 1.0.0's name: its DeleteKizunaLinkEffect() (0x7100022458) has the same body without the flag (the SE is
    // always played there) and the same callers (dtor, Initialize, NotifyBattleEnd, ManagerUpdate); 2.0.0's symbols
    // name it too
    void DeleteKizunaLinkEffect(bool playSE);
    const gf::GfComProperty* GetComPropertyConst() const;
    // GetComPropertyConst's body, not const (callers AttackUpdate and NotifyDamage; the name is not known)
    gf::GfComProperty* fn_710002FD70();
    gf::GfComEffectCaster* GetEffectCaster();
    bool IsOnSlide() const;
    gf::GF_OBJ_HANDLE* GetBuddyTargetObjectHandle() const;
    const char* GetNowAnimationStateName() const;
    // the animation's state name for the character's weapon: no and subNo fill the attack/arts names' numbers
    const char* GetAnimationStateName(ANIM_ID id, int no, int subNo) const;
    // the length of the current layer-0 animation state in frames at 30 per second (rounded up from .9; 0 without
    // one)
    float GetAnimationLengthFrame() const;
    float GetAnimationFrame() const;
    void FluctuatePartyGauge(int value);

    gf::GfObj* GetObject() const;
    void NotifyHateElse();
    void SetBladeSupportCondition(int condition);
    bool IsEnableBattleFace() const;
    void SetBattleFace(bool on, float time);
    // 2.0.0's symbols name it. What it does: the reaction's blow strengths (BDAT table 0x3A's "PowLv<level>_<size>"
    // percentage of the reaction row, size S/M/L/LL from the parameter's pad_5e2_8) times the fixed values of
    // reactions 1, 2, 4, 5 and 6; false (and 0) for the others.
    bool GetReactionBlowParam(int reaction, int level, float& horizontal, float& vertical) const;
    void ElementalComboDirectionFinalize();
    void DispBladeLine(bool disp, float time);
    // false while parameter slot 65 holds for true; a non-player needs slot 64 and driver type 0; then whether
    // m_bladeArtsState is neither 1 nor 2
    bool IsEnableCancelReaction() const;
    int GetWeaponType(bool asmType) const;
    void StartBladeTimer(BLADE_TIMER_MODE mode);
    void EndBladeTimer(BLADE_TIMER_MODE mode);
    const ARTS_SLOT_DATA* GetArtsSlotData(int slot, bool, int palette) const;
    // the original's symbol names it: the arts data of GetArtsSlotData's slot
    void GetSlotArtsData(ARTS_DATA& data, int slot, bool, int palette) const;
    void NotifyAngryStart();
    void CreateDeadEffect();
    void NotifyAngryEnd();
    void ActionRun();
    void ActionKizunaMax();
    void ActionBladeGuard();
    void ActionRepelled();
    void ActionKnockBack();
    void ActionBreak();
    void ActionHanaBusterReboot();
    void KizunaMaxProc();
    bool IsBladeArtsEnd() const;
    // 2.0.0's symbols name it. What it does: as NotifyAngryEnd for the effect at 0x154 (m_subEffect): removed at once
    // while BattleGlobal::m_removeEffect is set, else faded out over 5.
    void NotifyElementalAwakeStart();
    void NotifyElementalAwakeEnd();
    void FinalizeArtsEffect(bool);
    bool IsMove() const;
    bool IsScout() const;
    void GetMoveDataPerSec(mm::Vec3& move) const;
    // whether the controlled character may take the action and its pad asked for it: false outside battle, during
    // a chain attack unless it selects actions, and (but for inputs 14, 15 and 23) while the character or the
    // battle is held
    bool IsInputButton(gf::pc::InputID id) const;
    // whether the player-side character's pad asked for the action this frame (GfComPropertyPc's m_inputFlags; the
    // chain attack's leader's while one runs)
    bool IsInputButtonDirect(gf::pc::InputID id) const;
    unsigned int GetIKData(float& value0, float& value1) const;
    int GetAlphaSetID(ALPHA_PROC_ID id);
    // int: the original answers 0 with a 32-bit move and EffectObject::ReturnLinkObj converts it with scvtf w0
    int GetAnimSpecialProcData(ANIM_SPDATA_TYPE type) const;
    void ResetAlphaRate(int id);
    void RegisterAlphaAnimation(ALPHA_PROC_ID id, float rate, float time, bool all);
    void AlphaAnimation(ALPHA_PROC_ID id);
    // ChainAttackManager::ModifyPositionBackward calls it with true on character 0x451's blade
    void InitializeHanaBusterAlpha(bool);
    // 2.0.0's symbols name it. Mounts the weapon (gf::GfMountManager::execMount) by pad_EE8_6 and keeps the mount
    // state in m_weaponMounted; called from PostManagerUpdate.
    void WeaponMountProc();
    void DeleteAnimSpecialProc();
    // 1.0.0's name: its ResetAlphaAnimation (0x710001F77C) has the same three BladeChangeManager callers and the
    // same body over 17 entries (2.0.0's symbols name it too)
    void ResetAlphaAnimation();
    ActionCommand* GetFreeCommand();
    int GetGroupIndex() const;
    const GROUP_DATA* GetGroupDataConst() const;
    void ResetRequestPermit();
    bool CheckRandFriendEnhanceRate(int id) const;
    // a heal-mode class (BDAT 0x18 "HealMode") with a party member at or below BtlSystemBalanceAccess's pad_A5 HP
    // percentage
    bool CheckBladeChangeHealMode() const;
    // the lever gacha's input while the action is 16 and the fight combo's id is 2 or 3 (left stick, buttons of
    // the control pad's m_down), else its state is reset
    void LeverReduceProc(ACTION_ID id);
    // while both SetExitBattle flags are set: ends the character's blade change (unless it cannot be cancelled) and
    // its formation change; a blade of BDAT id 0x3EB starts a blade change back to its driver; answers true (and sets
    // m_isRunHold) for that blade, for actions in a fixed set and for a driver's action 9
    bool CheckForceExit(ACTION_ID id);
    // sends the character's effect caster the elemental combo effect (BDAT 0x23 "Effect"; MsgUnk_1000050) and plays
    // its "SE"; answers the effect handle (0: none)
    int CreateElementalComboEffect(int id);
    bool IsRescue() const;

    void ActionCommandIdle(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndIdle();
    void ActionCommandPutOutWeapon(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndPutOutWeapon();
    void ActionCommandPutAwayWeapon(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndPutAwayWeapon();
    void ActionCommandRun(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndRun();
    void ActionCommandKizunaMax(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndKizunaMax();
    void ActionCommandAttack(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndAttack();
    void ActionCommandArts(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndArts();
    void ActionCommandBladeArts(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndBladeArts();
    void ActionCommandBladeChange(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndBladeChange();
    void ActionCommandSpAttack(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndSpAttack();
    void ActionCommandSupport(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndSupport();
    void ActionCommandBladeGuard(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndBladeGuard();
    void ActionCommandRepelled(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndRepelled();
    void ActionCommandDown(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndDown();
    void ActionCommandKnockBack(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndKnockBack();
    void ActionCommandBreak(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndBreak();
    void ActionCommandDead(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndDead();
    void ActionCommandRescue(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndRescue();

    // 2.0.0's symbols name them. Second and third slots of the six m_aActionFuncList triples 3.0.1 added
    // (member-pointer table of (Action<X>, ActionCommand<X>, ActionCommandEnd<X>)); what they do: nothing (bare ret).
    void ActionCommandIraSpArts(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndIraSpArts();
    void ActionCommandIraBladeChange(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndIraBladeChange();
    void ActionCommandMindEye(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndMindEye();
    void ActionCommandOCG(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndOCG();
    void ActionCommandHanaBusterReboot(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndHanaBusterReboot();
    void ActionCommandFormationChange(const ActionCommand* cmd, ActionCommand::COMMAND_TYPE type);
    void ActionCommandEndFormationChange();
    // Members: they read or write this object's fields only (this in x0), inside this unit.
    // What they do: m_state == 1.
    bool IsEnableBackHome() const;
    // !m_isBattle || m_isBattleIgnore (run bit 73: 0xF07 bit 1).
    bool IsEnableRescueTarget() const;
    // m_isPlayer && !m_isBattle.
    bool IsAutoHeal() const;
    void NotifyDead(const gf::MsgObjectNotifyDead& msg);
    // m_actionID == 4 / m_actionID == 9.
    bool IsSirenIdle() const;
    bool IsSirenSpAttackEnd() const;
    // m_actionParam = param, then m_actionID = 5 / 0xF.
    void StartSirenLoop(int param);
    void StartSirenAttack(int param);
    // m_actionParam = flag ? param : -param, then m_actionID = 7.
    void StartSirenSpAttack(bool flag, int param);
    // m_actionParam = param, m_actionValue = value, then m_actionID = 10.
    void StartSirenDown(float value, int param);
    // 2.0.0's symbols name it. What it does: the parameter's m_isNotBlade (false without a parameter).
    bool IsForward() const;
    // 2.0.0's symbols name it. What it does: the parameter's slot 42 (false without a parameter).
    bool IsElementalAwake() const;
    // 2.0.0's symbols name it. As IsForward; callers Utility::AI_AddBladeArtsRecast and ten others. What it does:
    // the parameter's slot 64 with the flag (false without a parameter).
    bool IsDriver(bool) const;
    // 2.0.0's symbols name them. Members: they call PlayCustomVoice. What they do: when IsBackward holds,
    // PlayCustomVoice(13) / PlayCustomVoice(14).
    void NotifyElementalCombo(gf::GF_OBJ_HANDLE*, int, bool);
    void NotifySufferElementalCombo(int, int);
    // 2.0.0's symbols name them. They call PlayCustomVoice. What they do: PlayCustomVoice's own checks for id 11 / id
    // 6, then the talk trigger entry (pad_ED4) whose id matches; NotifyBuddyFightCombo notifies PlayCustomVoice(11)
    // when the entry's value is 0 or equals the int (the handle is not read; caller CharacterParameter::SetFightCombo),
    // NotifyBuddyAvoid returns PlayCustomVoice(6) when the entry's value is at most the int (else false; caller
    // NotifyDamage).
    void NotifyBuddyFightCombo(gf::GF_OBJ_HANDLE*, int value);
    bool NotifyBuddyAvoid(int value);
    // combo (the sixth argument of SetReaction) points at the three words CharacterParameter::SetFightCombo(int, int,
    // unsigned int) is called with (id, character, flags); 2.0.0's symbols name its type (its fields are not written)
    struct RACTION_FCOMBO_DATA;
    // 2.0.0's symbols name it. A reaction (blow/down/etc. id, level) from an attacker: CheckResistReaction (its result
    // in *result), the combo, SetAction 0x10/0x11/0x12 and the talk trigger; when the last flag is set,
    // DispReactionUI. Answers whether it was not resisted. Body not written yet.
    bool SetReaction(int reaction, int level, BattleCharacter* attacker, bool, int* result,
                       const RACTION_FCOMBO_DATA* combo, bool disp);
    // the original's symbol names it (and its arguments' types); the result is the int CheckFightCombo stores
    int CheckResistReaction(int reaction, BattleCharacter* attacker, bool);
    // the original's symbol names it. What it does: for reactions 1 and 2 of a living character, shows BDAT 0x3A's
    // "Name" (kind 2, level 2 / 1 set the two resist texts) at pos, or above the character
    void DispReactionUI(int reaction, int level, const mm::Vec3* pos);
    // the original's symbol names it. What it does: none while a chain attack runs; unless forced or enhance 0x188
    // holds, the target's fight combo must be BDAT 0x2E's "PreCombo" of the id; then the target's resist of the id's
    // "Reaction" goes to result (0 for none) and the id is answered (0 when it does not combo)
    int CheckFightCombo(gf::GF_OBJ_HANDLE* target, int id, bool force, int& result);
    // 2.0.0's symbols name it. Caller CharacterParameter::SetBuff: CreateBuffEffect, then (when the flag is set and the
    // buff has an effect) its BDAT 0x11 "SE" flag plays SE 0x35 (with the "Buff" flag) or 0x36; buff 0x1E first applies
    // reaction 1 (SetReaction(1, 1, ...))
    void NotifyBuffStart(int buff, bool playSe);
    // the chance of an enhance's condition (the bool is passed false by CheckRandSatisfyEnhanceCondition)
    float SatisfyEnhanceCondition(int type, int, float, void*, bool);
    // the symbol's name; BladeChangeManager::AppearBuff calls it (its return value is not used there, so the
    // return type is not recovered)
    void AttackProc(const ARTS_SLOT_DATA& slot, const ARTS_DATA& arts, int, gf::GF_OBJ_HANDLE* target,
                    const mm::Vec3*, const mm::Vec3*, unsigned int, bool);
    // rolls SatisfyEnhanceCondition's chance; on success shows m_enhanceNameId's name above the character
    bool CheckRandSatisfyEnhanceCondition(int type, int, float, void*);
    // CalcDamage's guard damage rate for a guard type: -1 or 1 by enhance conditions 0x5C + type and 0x65 + type,
    // 1 while IsKakuseiEffect gives its second flag, else 0 when enhance 0x5B's roll succeeds, 0.5 when not
    float GetGuardDamageRate(int type);
    void CreateBuffEffect(int buff, bool);
    int GetBuffEffectIndex(int buff) const;
    // as NotifyBuddyFightCombo for id 12 (the first int is not read)
    void NotifyBuddySufferFightCombo(int, int value);
    // Talk trigger: when the BattleGlobal flag (+0x83CA bit 3) allows, and the id bit (1 << id) is set in the
    // word at 0xECC and clear in 0xED0, notifies TalkManager::NotifyTrigger with trigger 0x29/0x2A/0x2B by which
    // byte of 0xED4/0xED6/0xED8 equals id, and on success sets the bit in 0xED0. Returns whether it notified.
    // Callers: NotifyDirectDamage, AfterUpdate, NotifyLostHateTarget, DeadProc, AttackProc, DropHeadPot, others.
    bool PlayCustomVoice(int id);
    // the argument is not read: as PlayCustomVoice's own checks for id 5, then a blade of role 1 (GfDataBlade::getRole)
    // with a parameter whose m_isNotBlade is clear notifies PlayCustomVoice(5)
    void NotifyLostHateTarget(int);
    // 2.0.0's symbols name it. What it does: for the controlled character plays system SE (1, 0x32) when
    // BattleGlobal::CheckOnceSE(0) allows; unless the flag is set, notifies PlayCustomVoice(4). The int is not read.
    // Caller: HateRingManager::SetData.
    void NotifyGetHateTarget(int, bool flag);
    // 2.0.0's symbols name it. A member: it sits among BattleCharacter's
    // functions and reads its fields. What it does: false when dead (IsDead(0), unless the flag is set), while
    // m_reactionID is non-zero or while m_noSpeakVoice is set; else true. Callers: TalkManager, Utility.
    bool IsEnableSpeakVoice(bool flag) const;
    // The original's symbol names it. What it does: true while m_isRunHold is set, while a formation change request runs
    // (pad_EF4) unless ChainAttackManager::IsSelectAction, while a unite combo / elemental combo / special attack
    // camera runs, BattleGlobal pad_bit12, SirenBattleManager::IsCameraProc or UIManager m_forcedTutorial; else
    // BattleGlobal::IsFutureView.
    bool IsBanOperate() const;
    // The original's symbol names it. What it does: true unless the battle is enabled (or the flag is set) and the character
    // is not BattleGlobal's elemental combo immortal; for a player also during ChainAttackManager::IsProc(false) and
    // for a registered blade arts character of DataManager's pad_15D10 group while pad_15D12 is 3.
    bool IsInvalidDead(bool flag) const;
    // 2.0.0's symbols name it. What it does: for a character whose parameter's m_isNotBlade is clear, sets m_buddyWarp
    // unless, with the BattleGlobal flag (+0x83CA bit 3) set, pad_F09_3 is set or FormationChangeManager::IsRegister
    // answers true for the character's object or its parameter's m_driverHandle. Caller: SetPosition, on its
    // parameter's driver character.
    void NotifyBuddyWarp();
    void SetPosition(const mm::Vec3& pos, bool flag);
    // 2.0.0's symbols name it. A member: it sits among BattleCharacter's
    // functions and writes its fields. What it does: sets pad_F09_3 to the argument; when set, or when it was set
    // before, keeps (m_state == 8, or true when cleared) in m_chrCollision/pad_F03_7 (m_chrCollisionDirty set, then
    // WriteBackChrCollisionFlag) when it changed or pad_F09_3 is set; a false value resets pad_D0 to
    // mm::Vec3::zero and pad_E0 to 1. Callers: ChainAttackManager::UpdateProc, formation_change_manager's
    // BladeChangeProc.
    void SetIraReserve(bool on);
    // 2.0.0's symbols name it. What it does: sets pad_102C to -1 and pad_1030 to 0; then, when the parameter's
    // m_flags622_6 is set, or its m_driverHandle's character is in battle (or there is none and BattleGlobal's
    // m_challengeAnySuccess is set), sets pad_102C to 0, pad_102E to the argument and pad_1030 to the argument * 8.
    // Caller: ChainAttackManager::UpdateProc.
    void StartFullBurst(int value);
    // 2.0.0's symbols name it. A member: it sits among BattleCharacter's
    // functions and counts in pad_1073. What it does: true while pad_1076_12 is clear, while BattleGlobal's
    // m_challengeAnySuccess is clear or once pad_1073 reached 150; else counts pad_1073 up and answers pad_1076_13.
    bool IsIraEventGetupEnd() const;
    // PlayCustomVoice(7).
    bool NotifyEnemyAngry(gf::GF_OBJ_HANDLE*);
    // DropItem((DROP_ITEM_TYPE)(type + 5), false).
    void DropEtherCubeByScoreID(int type);
    // Blade arts recast: called by AddRecast (and so by Utility::AI_AddBladeArtsRecast) with a slot code
    // (~slot, ~16 for a negative slot), two flags and a float; 0x3B0 bytes, not written yet.
    void AddSlotRecast(int slot, float value, bool, bool);
    // AddSlotRecast(~(slot < 0 ? 16 : slot), value, flag0, flag1). Caller: Utility::AI_AddBladeArtsRecast.
    void AddRecast(float value, bool flag0, int slot, bool flag1);
    // 2.0.0's symbols name it. What it does: sends message 0x100004C (second word 0x80) to the effect caster, from the
    // property's owner object, then clears pad_F04_1. Callers: SetAction, BeforeUpdate, ActionDead, SirenActionProc.
    void ForceDeleteEffect();
    // the original's symbol names it. What it does: id 1 is DeleteKizunaLinkEffect(true); else ends m_effects[id]
    // (dead for fade 0, removed for -1 or while BattleGlobal's m_removeEffect is set, else faded out over fade)
    void DeleteEffect(int id, int fade);
    // the original's symbol names it. What it does: while m_launchRotate is set, turns the blow rotate IK off, clears
    // the flag and m_reserved1064 and ends m_effects[5] (removed while BattleGlobal's m_removeEffect is set)
    void FinishLaunchRotate();
    // the original's symbol names it. What it does: SetAction(9), then m_actionID 7 for a character BladeArtsManager
    // has not registered, 6 when its blade arts started, else 0xB
    void ReturnBladeArts();
    void ResetAllEffect();
    void SetWarpPostureByDir(const mm::Vec3& dir);
    // what GetBladeMovePos places a blade by (ChainAttackManager::ModifyPositionBackward fills one on the stack; the
    // field names are inferred, not the original's)
    struct CALC_BLADE_MOVE_POS_PARAM {
        BattleCharacter* m_driver;
        BattleCharacter* m_blade;
        const mm::Vec3* m_dir;  // the driver's direction to the target
        bool pad_18;
    };
    // the position for the blade by param in pos; false when there is none
    bool GetBladeMovePos(mm::Vec3& pos, const CALC_BLADE_MOVE_POS_PARAM* param) const;
    // moves the character to the position (with none, to its parameter's driver's object) and turns it the
    // driver's m_turnDir way
    void RegisterWarp(const mm::Vec3* pos);
    // with BattleGlobal's m_challengeAnySuccess set, warps a blade to its driver's pad_1040 when their warp ids
    // match (see pad_1040); else RegisterWarp(nullptr)
    void WarpMirrorCoppy();
    // SetPosition(pos, true), turns the character to face its target (BattleGlobal's m_challengeAnySuccess or
    // IsForward) or its parameter's driver, and clears the warp state (m_buddyWarp, m_warpCheckTime, ...)
    void SetWarpDirect(const mm::Vec3& pos);
    // what CheckValidPosition checks and finds; SetWarp fills it (the field names are not the original's,
    // meanings unknown but for m_result, m_pos and m_dir)
    struct CHECK_VALID_POS_DATA {
        mm::Vec3 m_result;  // the position found (SetWarp warps there)
        mm::Vec3 m_pos;     // the position asked for
        mm::Vec3 pad_20;    // SetWarp: the position asked for too
        mm::Vec3 m_dir;     // with m_useDir, the direction SetWarp turned toward the camera
        float pad_40;       // SetWarp: 1.5
        float pad_44;       // SetWarp: 0.5
        float pad_48;       // SetWarp's float argument
        float pad_4C;       // SetWarp: 0.5
        int pad_50;         // SetWarp: 8
        int pad_54;         // SetWarp: 10
        bool pad_58;
        bool m_useDir;
        bool pad_5A;
        bool pad_5B;        // SetWarp: true
    };
    bool CheckValidPosition(CHECK_VALID_POS_DATA& data) const;
    // looks for a valid position near pos (turned toward the camera with the flag) and warps there (SetWarpDirect);
    // false when there is none
    bool SetWarp(const mm::Vec3& pos, bool turn, float);
    float GetAnimationMoveLength(float, float, bool);
    // the point radius (the target's parameter m_radius, else 0.1) short of the target toward handle, in XZ;
    // the direction and the target's position on request; false when a position or the direction is missing
    bool GetObjectNearPosition(gf::GF_OBJ_HANDLE* handle, gf::GF_OBJ_HANDLE* target, mm::Vec3& out, mm::Vec3* dir,
                               mm::Vec3* targetPosOut) const;
    bool GetObjectNearPosition(const mm::Vec3& pos, const mm::Vec3& targetPos, float radius, mm::Vec3& out,
                               mm::Vec3* dir) const;
    void CalcLocomotionMoveRate(float rate);
    // starts the elemental effect BDAT table 0x24's "Effect" column names for the id (MsgFxComboBuff to the
    // effect caster); caller DataManager::SetElementalEffect
    void CreateElementalEffect(int id);
    bool CheckAttackAction(ACTION_ID id, bool flag) const;
    int GetDriverType() const;
    int GetArtsSlotIndex(int artsID) const;
    // 0 when the arts in the slot can be used on the target (Utility::AI_IsEnableArts asks it with -1 and 0)
    int IsEnableArts(int, int slot, int, gf::GF_OBJ_HANDLE* target) const;
    void SetSpAttackRecastByLevel(int level, bool);
    float GetArtsAttackDistance(const ARTS_DATA& arts) const;
    // while m_state is the action id, moves m_actionID on by one for the step asked (id 12: 2, 0xB or 8; id 10: a
    // blade's 9 or a driver's 3; id 9: a driver's 8); answers whether it could, and with test set leaves it as is
    bool ProgressActionState(ACTION_ID id, int step, bool test);
    void TurnDirection(const mm::Vec3& dir, bool, bool);
    // the original's symbols name them: ResetWarp turns the character to its posture's direction at once (with the
    // flag) and clears the warp state; ModifyDirection turns m_dir toward m_turnDir by one step (TurnProc for an
    // animated turn)
    void ResetWarp(bool resetDirection);
    void ModifyDirection();
    void TurnProc();
    // the original's symbols name them. What they do: the position of the object (m_targetHandle for -1) gives the
    // direction: GetTargetDirection answers GetTargetPosDirection's, TurnObject clears m_flagEFF_5 and turns to the
    // XZ direction from m_pos
    bool GetTargetDirection(mm::Vec3& dir, bool, bool, gf::GF_OBJ_HANDLE* handle) const;
    bool GetTargetPosDirection(const mm::Vec3& pos, mm::Vec3& dir, bool, bool) const;
    void TurnObject(gf::GF_OBJ_HANDLE* handle, bool, bool);
    // the original's symbols name them. ScoutProc: for an enemy, JoinProc(its BDAT 0x8F "ScoutJoinRad", true)
    void JoinProc(float radius, bool);
    void ScoutProc();
    // the attribute an attack of arts data takes: BattleGlobal's attack attribute for id when set and not -1,
    // else the arts' own m_attr, else the character parameter's GetAttribute (0 without one)
    int GetArtsAttr(const ARTS_DATA& data, unsigned int id) const;
    // whether reaction 'reaction' outranks 'current' (m_reactionID when below 0) by BDAT 0x3A "Priority" (equal
    // or higher wins; the same reaction wins only for 1 and 2)
    bool IsPriorityReaction(int reaction, int current) const;
    // removes every registered command of the type (the last one moves into its place); true when any went
    bool DeleteRegisterCommand(ActionCommand::COMMAND_TYPE type);
    // registers a blade guard command unless one is registered (and there is a free one), then has TalkManager
    // speak trigger 0x18 (a player) or 0x19
    void RegisterBladeGuardCommand();
    // extends m_stopTime to time (0 or less clears it); with driver, while SpAttackManager has the character in
    // state 0xC, its parameter's m_driverHandle character's too
    void StopStart(float time, bool driver);
    // shows buff name id (BDAT 0x19E) over the character, as a buff (type 0) or a debuff (type 1); nothing for 0
    void DispEnhanceNameDirect(int id, bool buff) const;
    int SetAnimation(ANIM_ID id, bool, int, int, bool, bool);
    // 1.0.0's UpdateBuffEffect(int) (0x7100036A18, right before UpdateTargetLockArrow as here): one buff id
    // updates the target lock arrow, the others their effect's position and scale (3.0.1's symbols spell
    // UpdateBuffEffect)
    void UpdateBuffEffect(int id);
    // 3.0.1's symbols name it. What it does: with BattleGlobal's pad_bit1 set (and pad_F09_3 clear), updates buff
    // effects 10-16 (UpdateBuffEffect(int)); otherwise, for a player, ends the effects 10-16 whose buff the
    // parameter no longer has
    void UpdateBuffEffect();
    // 3.0.1's symbols name them
    bool IsEnableBladeChangeAction(ACTION_ID id) const;
    void TakeOverChangeIra(BattleCharacter* other);
    bool IsNoDamage(bool, bool) const;
    bool IsSlide(bool) const;
    void UpdateInvincible(bool);
    float GetLandHeight() const;
    float GetPosLandHeight(const mm::Vec3& pos, float, float, bool) const;
    void ModifyMoveData_FlyHeight();
    void ModifyMoveData_AttackTarget();
    void ModifyMoveData_CheckFall();
    void ModifyMoveData_NotOnLandHorz();
    bool ModifyMoveData();
    bool IsImmortal(bool, bool*);
    void UpdateBladeGuardEffect(const mm::Vec3* pos);
    void UpdateTargetLockArrow();
    // 2.0.0's symbols name it. The node name falls back to the 0xC50 string when null; the two vectors are optional.
    void UpdateEffectPositionScale(int id, const char* node, float scale, const mm::Vec3*, const mm::Vec3*);

    unsigned char pad_8[0x8];
    // where the character stands: EnemyParameter::AngryInfection measures from it (the name is not the original's)
    mm::Vec3 m_pos;
    // a warp asked for: SetPosition stores its position here and sets m_hasWarpPos (ModifyMoveData does not move the
    // character while it is set; ChainAttackManager takes a driver's position from here then); ResetWarp clears it (the
    // name is not the original's)
    mm::Vec3 m_warpPos;
    unsigned char pad_30[0x20];
    // the character's direction: ResetWarp sets it and m_turnDir to its posture's direction, CheckAttackPosition
    // measures the target's angle from it (the name is not the original's)
    mm::Vec3 m_dir;
    // the direction the character turns to: TurnDirection sets it, ModifyDirection turns m_dir to it while
    // m_isTurning is set (the name is not the original's)
    mm::Vec3 m_turnDir;
    unsigned char pad_70[0x20];
    // the rotation of the animation's locomotion: ModifyDirection copies gf::GfComAsm::getLocomotion's while the
    // character does not turn (the name is not the original's)
    mm::Quat m_locomotionRot;
    // SetWarpPostureByDir sets it to the rotation of mm::Vec3::unitZ onto its direction (then sets m_hasWarpPosture; ResetWarp turns the character to it; the name is not
    // the original's)
    mm::Quat m_warpPosture;
    // the movement of this frame: GetMoveDataPerSec scales it by 30 (the name is not the original's)
    mm::Vec3 m_moveData;
    unsigned char pad_C0[0x10];
    // SetIraReserve clears them (to mm::Vec3::zero and 1, 1) when its flag pad_F03_7 ends up clear (meaning
    // unknown)
    float m_knockBackVel[3];  // 0xD0 (the name is not the original's)
    unsigned char pad_DC[0x4];
    float m_actionSpeedRate[2];  // 0xE0 (the name is not the original's)
    unsigned char pad_E8[0x4];
    // while m_isFly is set, ChainAttackManager::IsExitChainAttack allows the driver this much more below it
    // (the name is not the original's)
    float m_chainExitFlyOffset;
    float m_landCheckHeight;  // ModifyMoveData adds 5.0f to it for GetPosLandHeight (the name is not the original's)
    unsigned char m_unusedMoveHeightPad[0x4];
    float m_moveMinHeight;    // ModifyMoveData clamps m_pos.y + m_moveData.y up to it when not FLT_MAX (the name is not the original's)
    unsigned char m_unusedHandlePad[0x1C];
    // the character's object: Utility::AI_GetCharacterHandle returns it (the name is not the original's)
    gf::GF_OBJ_HANDLE* m_handle;
    // the object the character targets, (GF_OBJ_HANDLE*)-1 for none: Utility::AI_GetTargetCharacterID reads it
    // (the name is not the original's)
    gf::GF_OBJ_HANDLE* m_targetHandle;
    // the other object TurnTarget turns to when asked, (GF_OBJ_HANDLE*)-1 for none: then it turns to m_targetHandle
    // (the name is not the original's)
    gf::GF_OBJ_HANDLE* m_subTargetHandle;
    unsigned char pad_130[0x8];
    // the character's effect handles: the destructor removes every non-zero one (index 1 through
    // DeleteKizunaLinkEffect). [1] the kizuna line effect DeleteKizunaLinkEffect destroys, [6] the angry aura's
    // effect NotifyAngryEnd ends, [7] the effect NotifyElementalAwakeEnd ends the same way (the name is not the original's)
    unsigned int m_effects[17];
    unsigned char pad_17C[0x4];
    // GetCharacterParameter's cache of DataManager's parameter for m_chrID (the name is not the original's)
    mutable CharacterParameter* m_param;
    // the navigation mesh object the destructor hands to fw::NaviManager::releaseObject (the name is not the
    // original's)
    navi::NvmshAcObj* m_nvmshAcObj;
    // constructed by the constructor, destroyed by the destructor (the name is not the original's)
    ElementalComboManager m_elementalCombo;
    // a node name: EffectObject::StartNextAttack aims at the node of that name (Misc::GetNodePosition) and
    // UpdateEffectPositionScale falls back to it (meaning unknown)
    char pad_C50[0x28];
    // the character's voice code as text: Utility::AI_GetVoiceCode returns it through atoi and
    // AI_SearchVoiceCodeCharacter compares it so (the name is not the original's; its 0x24 bytes reach the next field)
    char m_voiceCode[0x24];
    // the animation state names GetAnimationStateName formats (the names are not the original's)
    mutable mm::mtl::FixStr<20> m_animStateName;
    mutable mm::mtl::FixStr<24> m_animName;
    unsigned char pad_CD0[0x4];
    // SpAttackManager::MovieProc compares it with PROC_DATA::m_pair51.pad_0 (signed; meaning unknown)
    int pad_CD4;
    // WarpMirrorCoppy sets it from its driver's warp timing (pad_1050 less the animation frame, 1 or 0; meaning
    // unknown)
    float pad_CD8;
    unsigned char pad_CDC[0x4];
    // the update's time step (BeforeUpdate and ManagerUpdate keep fw::UpdateInfo::m_deltaTime here) and a scale on it (1
    // by default; ManagerUpdate sets it): ManagerUpdate_Attack counts its timers down by their product (pad_107C by
    // pad_CE4) and ModifyDirection turns by it (the names are not the original's)
    float m_deltaTime;
    float pad_CE4;
    // Utility::AI_GetBdatID returns it (the name is not the original's)
    int m_bdatID;
    // the stop time StopStart keeps: the longer of it and the new time, 0 for a time of 0 or less (the name is not
    // the original's)
    float m_stopTime;
    // the blade timer StartBladeTimer sets for its mode and EndBladeTimer clears (the name is not the original's)
    float m_bladeTimer;
    unsigned char pad_CF4[0x8];
    // CalcLocomotionMoveRate sets pad_CFC to the clamped rate and pad_D00 to 1 (meanings unknown)
    float pad_CFC;
    float pad_D00;
    unsigned char pad_D04[0xA0];
    // the least and the most ModifyDirection turns by per step (a third of the angle left, clamped to them; then
    // scaled by the time rate): TurnDirection, ResetWarp and SirenModifySetting set them to GetDefaultTurnSpeed's
    // 3 and 18 degrees (the names are not the original's)
    float m_turnSpeedMin;
    float m_turnSpeedMax;
    unsigned char pad_DAC[0x8];
    // the signed angle ModifyDirection turns by this step (the name is not the original's)
    float m_turnStep;
    unsigned char pad_DB8[0x1C];
    // the step of an animated turn TurnDirection starts (0), -1 for none: ModifyDirection runs TurnProc while it is not
    // negative, Utility::AI_CheckState's state 9 answers that (the name is not the original's)
    signed char m_turnAnimState;
    unsigned char pad_DD5[0x3];
    // what GetIKData hands out while m_ikType is set (the names are not the original's)
    float m_ikValue0;
    float m_ikValue1;
    unsigned int m_ikType : 7;
    unsigned int pad_DE0_7 : 25;
    unsigned char pad_DE4[0x3];
    // GetAnimSpecialProcData gives m_animSpEnd - m_animSpStart while it is 2 (the names are not the original's)
    unsigned char m_animSpType : 3;
    // DeleteAnimSpecialProc ends the wire (gf::GfGameUtil::endWire) of a type 1 proc while it is 2 (the name is not
    // the original's)
    unsigned char m_animSpWire : 5;
    unsigned int m_animSpStart;
    unsigned int m_animSpEnd;
    unsigned char pad_DF0[0x8];
    // one fade per ALPHA_PROC_ID: ResetAlphaAnimation sets the rates to -1 and the rest to 0, RegisterAlphaAnimation
    // starts one (the names are not the original's)
    ALPHA_ANIMATION m_alphaAnimations[9];
    // one alpha rate per alpha set; ResetAlphaRate sets them to -1 (the name is not the original's)
    float m_alphaRate[3];
    unsigned char pad_EB8[0x10];
    float m_timeScale;  // see m_deltaTime
    // PlayCustomVoice's talk trigger ids: allowed (bit 1 << id) and already notified (meaning unknown)
    unsigned int pad_ECC;
    unsigned int pad_ED0;
    // PlayCustomVoice's three talk triggers: the id it compares with (for triggers 0x29/0x2A/0x2B) and a value
    // NotifyBuddyFightCombo / NotifyBuddyAvoid compare their argument with (the type and field names are not the original's)
    struct TalkTriggerEntry {
        unsigned char m_id;
        unsigned char m_value;
    };
    TalkTriggerEntry pad_ED4[3];
    // the id DataManager::GetCharacterParameterConst looks the parameter up by, < 0 for none (the name is not the
    // original's)
    short m_chrID;
    // the collision object's and the object info's priorities from before SetCollisionPriority, -30000 when none;
    // ResetCollisionPriority puts them back (the names are not the original's)
    short m_savedColiPriority;
    short m_savedObjPriority;
    // the kind of character; 2 picks GetAnimationStateName's attack/arts names (meaning unknown, the name is not
    // the original's). Its access unit is 32 bits (IsDead, SetAction, SetAnimation, GetAnimationStateName: ldr w and
    // 0xfff)
    unsigned int m_animKind : 12;
    unsigned int pad_EE0_12 : 20;
    // UpdateBuffEffect scales buff 14's effect by it / 100 (a percentage; meaning unknown)
    unsigned short pad_EE4;
    unsigned char pad_EE6[0x2];
    // GetDriverType answers it (a blade answers its driver's; the name is not the original's)
    unsigned int m_driverType : 3;
    unsigned int pad_EE8_3 : 3;
    // WeaponMountProc mounts the weapon at option 1 while it is 2, at option 2 while it is 1 (meaning unknown)
    unsigned int pad_EE8_6 : 3;
    // the BLADE_TIMER_MODE m_bladeTimer runs for (the name is not the original's)
    unsigned int m_bladeTimerMode : 3;
    // a one-shot attribute for PlaySE's sound (9 = none: PlaySE then uses the parameter's GetAttribute; the
    // name is not the original's)
    unsigned int m_seAttribute : 4;
    // the BTL_SE PlaySE takes for the character's own sounds: GetSeType answers it for type 60004 and PlayArtsSE
    // plays its arts sound with it (the name is not the original's)
    unsigned int m_seType : 10;
    unsigned int pad_EE8_26 : 6;
    // SetRimBloom's: bit 0 for RIMBLOOM_ID 0, one of bits 1-8 for the ids 1-8 (the name is not the original's)
    unsigned short m_rimBloomFlags;
    // the ANIM_ID SetAnimationCallback last set (it stores its id here; the name is not the original's)
    unsigned char m_animID;
    // the index TalkManager's PlayVoice and GetPlayVoiceID take for the character (Utility::AI_PlayVoice; the name
    // is not the original's)
    signed char m_voiceIndex;
    // the character's index on its side (GetAiChrID; the name is not the original's)
    signed char m_index;
    // GetWeaponType returns it (the name is not the original's)
    signed char m_weaponType;
    unsigned char pad_EF2[0x2];
    // flags formation_change_manager's requests set while they run (the names are not the original's)
    unsigned char pad_EF4_0 : 1;
    unsigned char pad_EF4_1 : 1;  // a type 2 request's character (BladeChangeProc)
    unsigned char pad_EF4_2 : 2;
    unsigned char pad_EF4_4 : 1;  // a type 1 request's characters (FormationChangeProc)
    unsigned char pad_EF4_5 : 3;
    // a separate bitfield run: the original reads and writes 0xEF5 as one byte, apart from 0xEF4
    unsigned char : 0;
    unsigned char pad_EF5_0 : 1;  // DeleteUniteComboDirection clears it for the unite combo's character (meaning unknown)
    unsigned char pad_EF5_1 : 1;
    // SpAttackManager::DeleteCamera clears it for its camera characters (the name is not the original's)
    unsigned char m_spAttackCamera : 1;
    unsigned char pad_EF5_3 : 5;
    unsigned char pad_EF6[0x2];
    // Utility::AI_CheckState's state 11 is whether it is above 0x98 (meaning unknown)
    unsigned char pad_EF8;
    unsigned char pad_EF9[0x5];
    // one bitfield run from 0xEFE: the original's access units are 64 bits at 0xEFE (StartBackHome's load and
    // store; IsEnableBattleFace reads m_isPlayer as bit 7 of 0xEFF) and 32 bits at 0xF06
    unsigned int pad_EFE : 5;
    // SetWeaponType keeps the "VoiceType" of its weapon type's row in BDAT 0x96 here (the name is not the original's)
    unsigned int m_voiceType : 3;
    // IsControlCharacter's cached answer and whether it is cached (the names are not the original's)
    mutable unsigned int m_isControlChara : 1;
    mutable unsigned int m_isControlCharaCached : 1;
    // IsControlCharacterGroup's cached answer and whether it is cached (the names are not the original's)
    mutable unsigned int m_isControlGroup : 1;
    mutable unsigned int m_isControlGroupCached : 1;
    unsigned int pad_EFF_4 : 1;
    // unknown: TurnTarget clears it once the target's position is known (the name is not the original's)
    unsigned int m_flagEFF_5 : 1;
    unsigned int pad_EFF_6 : 1;
    // a player-side character (GetAiChrID, IsEnableBattleFace; the name is not the original's)
    unsigned int m_isPlayer : 1;
    // IsBattle returns it (the name is not the original's)
    unsigned int m_isBattle : 1;
    unsigned int pad_F00_1 : 1;
    unsigned int pad_F00_2 : 1;  // BattleEndInitialize sets it (run bit 18; meaning unknown)
    // CharacterManager::IsExistBattlePlayer passes over a player in battle while it is set (run bit 19; meaning
    // unknown)
    unsigned int pad_F00_3 : 1;
    // CharacterManager::IsExistChallengeBattleEnemy counts only enemies with it set while GfGameInsideBattleLock holds a lock
    // (run bit 20; meaning unknown)
    unsigned int pad_F00_4 : 1;
    // SetPosition sets m_hasWarpPos and stores its bool argument in m_warpPosFlag (run bits 21 and 22; see m_warpPos)
    unsigned int m_hasWarpPos : 1;
    unsigned int m_warpPosFlag : 1;
    // SetWarpPostureByDir sets it with m_warpPosture (run bit 23; see m_warpPos)
    unsigned int m_hasWarpPosture : 1;
    // NotifyBuddyWarp sets it, ResetWarp and SetWarpDirect clear it (run bit 24; the name is not the original's)
    unsigned int m_buddyWarp : 1;
    unsigned int pad_F01_1 : 1;
    // ActionRun sets it when it draws the weapon of a character the player does not control and that does not fly
    // (the name is not the original's)
    unsigned int m_isAutoRun : 1;
    unsigned int pad_F01_3 : 1;
    // the name is not the original's: ActionCommandEndRun stays in the run action while it is set (run bit 28)
    unsigned int m_isRunHold : 1;
    // SetExitBattle's two arguments (run bits 29 and 30; the names are not the original's)
    unsigned int m_exitBattle : 1;
    unsigned int m_exitBattleFlag : 1;
    unsigned int pad_F01_7 : 2;
    // StartBackHome sets it (the name is not the original's)
    unsigned int m_reqBackHome : 1;
    unsigned int pad_F00_18 : 3;
    // a turn to m_turnDir runs (ModifyDirection clears it once m_dir is there) and it takes one step (run bits 37
    // and 38: TurnDirection sets them from its argument; the names are not the original's)
    unsigned int m_isTurning : 1;
    unsigned int m_turnImmediate : 1;
    // Utility::AI_IsFly returns it (the name is not the original's)
    unsigned int m_isFly : 1;
    unsigned int pad_F03_0 : 1;
    // IsEnableArtsHeight passes over a character with it or m_isFly set (run bit 41; meaning unknown)
    unsigned int pad_F03_1 : 1;
    unsigned int pad_F03_2 : 1;
    // SetWarp clears it around CheckValidPosition for a blade (IsBlade(true)) of BDAT id 0x3EB, then puts it back
    // (run bit 43; meaning unknown)
    unsigned int pad_F03_3 : 1;
    // SetIraReserve's: the value it last wrote back, set once written, and the value it keeps (meaning unknown)
    // the character collision state WriteBackChrCollisionFlag sets (set) or clears on the collision object, and
    // whether one is waiting to be written back (SetChrCollisionFlag sets both; the names are not the original's)
    unsigned int m_chrCollision : 1;
    unsigned int m_chrCollisionDirty : 1;
    unsigned int pad_F03_6 : 1;
    unsigned int pad_F03_7 : 1;
    unsigned int pad_F04_0 : 1;
    // ForceDeleteEffect clears it (run bit 49; meaning unknown)
    unsigned int pad_F04_1 : 1;
    // ActionKizunaMax / ActionBreak / ActionKnockBack check m_actionAnimEnd (bit 50; names are not the original's)
    unsigned int m_actionAnimEnd : 1;
    unsigned int m_actionHoldReserved : 1;
    // ActionCommandEndBladeArts, ActionKizunaMax, ActionBladeGuard and ActionKnockBack clear both (names
    // are not the original's)
    unsigned int m_bladeArtsMove : 1;
    unsigned int m_bladeArtsTurn : 1;
    // ModifyDirection sets it once it copied m_locomotionRot (run bit 54; the name is not the original's)
    unsigned int m_hasLocomotionRot : 1;
    unsigned int pad_F04_7 : 4;
    // ArtsGravityProc clears it on every call with arts gravity data (run bit 59; meaning unknown)
    unsigned int pad_F05_3 : 1;
    // WeaponMountProc's mount decision, kept for the next call; DeleteAnimSpecialProc fades alpha set 6 back in and
    // remounts only while it is set (run bit 60; the name is not the original's)
    unsigned int m_weaponMounted : 1;
    // WeaponMountProc clears it, then sets it when it starts mounting (run bit 61; meaning unknown)
    unsigned int pad_F05_5 : 1;
    unsigned int pad_F05_6 : 2;
    // a field starts at 0xF06 bit 0, where the original's second access unit starts (a field across 0xF06 makes
    // clang split the run at 0xF00 instead). KizunaMaxProc sets it and AI_KizunaMax checks it (name is not
    // the original's)
    unsigned int m_kizunaMaxDone : 1;
    // CharacterManager::NotifyChallengeNextWave sets it on every dead enemy that does not have it yet (run bit 65; meaning
    // unknown)
    unsigned int pad_F06_1 : 1;
    unsigned int pad_F06_2 : 3;
    unsigned int pad_F06_5 : 1;  // ChainAttackManager::IsExitChainAttack ends the chain attack of a driver with it set
    unsigned int pad_F06_6 : 2;
    // while set, ManagerUpdate_Attack counts its timers down by 0 and ModifyDirection does not turn: time stands still for the character (run
    // bit 72; the name is not the original's)
    unsigned int m_isTimeStop : 1;
    // the name is not the original's: IsEnableRescueTarget treats the character as out of battle while it is set
    unsigned int m_isBattleIgnore : 1;
    unsigned int pad_F07_2 : 1;
    // BattleEndInitialize clears run bits 75-78 (meanings unknown)
    unsigned int pad_F07_3 : 1;
    unsigned int pad_F07_4 : 1;
    // while it is set, NotifySufferDamage sets pad_F07_6 when a damage leaves 1 HP (run bit 77; meaning unknown)
    unsigned int pad_F07_5 : 1;
    unsigned int pad_F07_6 : 1;  // NotifySufferDamage sets it (run bit 78; meaning unknown)
    unsigned int pad_F07_7 : 1;
    unsigned int pad_F08_0 : 1;
    unsigned int pad_F08_1 : 1;  // NotifySufferDamage sets it for a damage while m_isBattle is set (run bit 81)
    // whether DispBladeLine eased the blade's "S_skinline" animation in (run bit 74; the name is not the original's)
    unsigned int m_dispBladeLine : 1;
    // whether SetBattleFace eased the battle eye animation in (the name is not the original's)
    unsigned int m_battleFace : 1;
    unsigned int m_oneShotRimBloom : 1;  // SetOneShotRimBloom sets it (the name is not the original's)
    // UpdateInvincible's cached gf::GfObjUtil::testInvincible answer for a non-player out of battle, and whether
    // it is cached (meaning unknown)
    unsigned int pad_F08_5 : 1;
    unsigned int pad_F08_6 : 1;
    unsigned int pad_F08_7 : 3;
    // IsEnableSpeakVoice answers false while it is set (the name is not the original's)
    unsigned int m_noSpeakVoice : 1;
    bool IsIraReserve() const { return pad_F09_3; }  // the name is not the original's
    unsigned int pad_F09_3 : 1;  // SetIraReserve's argument (meaning unknown)
    // Utility::AI_IsEnableTalentArts answers false unless it is set and pad_F09_3 is clear (meaning unknown)
    unsigned int pad_F09_4 : 1;
    unsigned int m_immortalOn : 1;  // IsImmortal tests them (names are not the original's)
    unsigned int m_immortalChecked : 1;
    unsigned int m_immortalUnused : 1;
    // fields start at 0xF0A and the run goes on past 0xF0E: the original's access unit at 0xF06 is 32 bits
    // (SetBattleFace, SetIraReserve and SetOneShotRimBloom load and store 0xF06 as a word)
    unsigned int pad_F0A : 16;
    unsigned int pad_F0C : 32;
    unsigned char pad_F10[0x10];
    // the commands GetFreeCommand hands out, m_commandNum of them in use (the names are not the original's)
    ActionCommand m_commands[10];
    int m_commandNum;
    // 1 or 4 lets the AI turn (IsEnableTurnAI); 4 is a move (IsMove) (the name is not the original's)
    unsigned char m_state;
    unsigned char pad_FED;
    // the ACTION_ID being run (ActionCommandBladeArts; the name is not the original's)
    unsigned short m_actionID;
    // the name is not the original's: ActionRun resets it, SetAction sets it, ActionCommandEndRun tests it for 0
    int m_actionStep;
    unsigned char pad_FF4[0x8];
    // what the action runs for: the party index of the character to rescue while m_state is 0x14 (GetRescueTarget;
    // the name is not the original's)
    int m_actionParam;
    // a vector the running action works with (SetAction and InitializeActionData clear it; SirenModifySetting sets
    // it to the situation point's position less m_pos; the name is not the original's)
    float m_actionVec[3];
    // the name is not the original's: SetAction's float argument
    float m_actionValue;
    unsigned char pad_1010[0x10];
    // the elemental combo direction ElementalComboDirectionFinalize ends: the UI direction id it hands to
    // UIManager::ExitElementalComboDirectionUI, the BattleGlobal slow id it deletes, and a value it clears (the
    // type's and the field names are not the original's)
    struct ComboDirection {
        // empty but user-written: the type is not trivial, so assigning a ComboDirection() clears only its 10 data
        // bytes, as the original does (a trivial type clears all 12)
        ~ComboDirection() {}
        unsigned int m_uiID;
        unsigned int m_slowID;
        unsigned short pad_8;
    };
    ComboDirection m_comboDirection;
    // StartFullBurst sets them: -1 and 0 first, then 0, its argument and the argument * 8 (meaning unknown)
    unsigned short pad_102C;
    unsigned char pad_102E;
    unsigned char pad_102F;
    float pad_1030;
    unsigned char pad_1034[0xC];
    // a blade's WarpMirrorCoppy warps to its driver's pad_1040 when its m_animID and pad_CD4 match the driver's
    // pad_105C and pad_1058, and sets the driver's pad_105D (meanings unknown)
    mm::Vec3 pad_1040;
    float pad_1050;
    unsigned char pad_1054[0x4];
    int pad_1058;
    unsigned char pad_105C;
    bool pad_105D;
    unsigned char pad_105E[0x6];
    // FinishLaunchRotate clears both words with m_launchRotate (only written here; the name is not the original's)
    unsigned int m_reserved1064[2];
    // a ButtonChallenge id: ResetAllEffect cancels it (BattleGlobal's m_buttonChallenge) when not 0 and clears it
    unsigned int pad_106C;
    unsigned int pad_1070 : 16;
    // Utility::AI_GetReactionID returns it (the name is not the original's)
    unsigned int m_reactionID : 5;
    // IsBladeArtsEnd holds while it is not 1 (the name is not the original's)
    unsigned int m_bladeArtsState : 3;
    // a 3-byte run: IsBladeArtsEnd loads the byte at 0x1072 shifted, the byte at 0x1073 is a counter of its own
    mutable unsigned char pad_1073;  // mutable: 2.0.0's symbols make IsIraEventGetupEnd, which counts it up, const
    unsigned char pad_1074;
    // the party index of the character AI_StartActionArts aimed its arts at (-1 for none; the name is not the
    // original's)
    signed char m_aiArtsTarget;
    unsigned short pad_1076_0 : 2;
    // CheckPermitArts keeps the group's m_requestPermit (low bit) here and answers true only while it is set
    // (meaning unknown)
    unsigned short pad_1076_2 : 1;
    unsigned short pad_1076_3 : 2;
    // ActionCommandIdle clears it when a command sets m_actionID to 3 or 5 (meaning unknown)
    unsigned short pad_1076_5 : 1;
    // while set, FinishLaunchRotate turns the blow rotate IK off and ends effect 5 (the name is not the original's)
    unsigned short m_launchRotate : 1;
    unsigned short pad_1076_7 : 5;
    unsigned short pad_1076_12 : 1;  // IsIraEventGetupEnd answers true while it is clear (meaning unknown)
    unsigned short pad_1076_13 : 1;  // IsIraEventGetupEnd's answer once it counts (meaning unknown)
    unsigned short pad_1076_14 : 2;
    unsigned char pad_1078[0x4];
    // timers ManagerUpdate_Attack counts down (pad_108C, m_superArmorTime, pad_1094 and pad_1098 kept at 0 or
    // more; pad_1098 clears pad_10B8 when it runs out) or up (pad_109C); meaning unknown
    float pad_107C;
    unsigned char pad_1080[0x8];
    // the Y rotation UpdateBladeGuardEffect turns the blade guard effect to (Misc::CalcRotY of the XZ direction to
    // its position, kept for calls without one; the name is not the original's)
    float m_bladeGuardRotY;
    float pad_108C;
    // SetSuperArmorTime keeps the longer time (the name is not the original's)
    float m_superArmorTime;
    float pad_1094;  // see pad_107C
    float pad_1098;
    float pad_109C;
    // the elemental effects (bit 1 << id) DispElementalEffectUI has shown, each once (the name is not the original's)
    unsigned short m_dispElementalEffect;
    // ManagerUpdate_Attack counts it down by 4096 per time unit, to 0 at least (meaning unknown)
    unsigned short pad_10A2;
    unsigned char pad_10A4[0x3];
    // Utility::AI_GetAutoAttackState answers it plus 1, kept in 0-3 (the name is not the original's)
    signed char m_autoAttackStep;
    unsigned char pad_10A8[0x6];
    // the character index of the one attacking from behind (Utility::AI_GetBackAttackerCharacterID; the name is not
    // the original's)
    short m_backAttacker;
    unsigned char pad_10B0;
    // SetAttackTarget keeps CheckAttackPosition's answer for its target here, 0 for none (the name is not the original's)
    unsigned char m_attackPosition;
    // BattleEndInitialize clears 0x10B2-0x10B5 and 0x10B6 (meanings unknown)
    unsigned char pad_10B2;
    unsigned char pad_10B3;
    unsigned char pad_10B4;
    // TakeOverChangeIra copies it from the character it takes over from (meaning unknown)
    unsigned char pad_10B5;
    unsigned char pad_10B6;
    unsigned char pad_10B7;
    // a 32-bit bitfield run (CheckWeaponDistance stores bit 22 as a word)
    // NotifySufferDamage keeps the damage's battle start type and param (m_battleStartType/m_battleStartParam) here
    // for one second (pad_1098) when it outranks the kept one; ManagerUpdate_Attack clears both when pad_1098 runs
    // out (meanings unknown)
    unsigned int pad_10B8_0 : 4;
    unsigned int pad_10B8_4 : 4;
    // Utility::AI_GetAutoAttackState answers m_autoAttackStep only while it is set (the name is not the original's)
    unsigned int m_isAutoAttack : 1;
    unsigned int pad_10B9_1 : 2;
    // NotifyDamage sets it (with m_isDamagedThisUpdate, one `orr #0x1800`) for a nonzero damage, NotifySufferDamage
    // for a damage with MsgObjectDamage's pad_2c[2] set; CharacterManager::IsExistBattleEnemy reports whether a
    // counted enemy has it (the name is not the original's)
    unsigned int m_isDamaged : 1;
    // NotifyDamage sets it for a nonzero damage, ManagerUpdate clears it; CharacterManager::IsExistBattleEnemy
    // counts an enemy that has it even when dead (the name is not the original's)
    unsigned int m_isDamagedThisUpdate : 1;
    unsigned int pad_10B9_5 : 1;  // BattleEndInitialize clears it (run bit 13; meaning unknown)
    unsigned int pad_10B9_6 : 1;  // NotifyDead sets it (run bit 14; meaning unknown)
    unsigned int pad_10B9_7 : 2;
    // ActionCommandArts turns the character only while it is set (run bit 17; meaning unknown)
    unsigned int pad_10BA_1 : 1;
    unsigned int pad_10BA_2 : 4;
    // CheckWeaponDistance's answer: the target is within the parameter's weapon ranges (the name is not the original's)
    unsigned int m_inWeaponDistance : 1;
    unsigned int pad_10BA_7 : 9;
    unsigned char pad_10BC[0x20];
    // BladeChangeManager::AppearBuff attacks with the arts of this id (ARTS_SLOT_DATA::m_artsID, data type 1; meaning
    // unknown)
    unsigned short pad_10DC;
    // CheckRandSatisfyEnhanceCondition's buff name: its id in BDAT 0x196 (0 for none) and whether it is a buff
    // (set: GfMenuObjDamageBuff type 0) or a debuff (type 1; the names are not the original's)
    // A byte and a separate one-bit run: CheckRandSatisfyEnhanceCondition loads each with ldrb (SatisfyEnhanceCondition
    // stores 0x10D8-0x10DF as one 8-byte unit)
    unsigned char m_enhanceNameId;
    bool m_enhanceNameBuff : 1;
    unsigned char pad_10DF_1 : 7;
    // FinalizeArtsEffect acts only while it is set and clears it (meaning unknown)
    bool pad_10E0;
    unsigned char pad_10E1[0xF];
    // the AI move's target handle, SetAiMoveTarget's AI_MOVE_TARGET_PARAM::m_target (-1 for none; the name is not
    // the original's)
    gf::GF_OBJ_HANDLE* m_aiMoveTarget;
    unsigned char pad_10F8[0x8];
    // the moving kind's own state, 0x14 while it rescues m_aiMove.m_rescueTarget (IsRescue, GetRescueTarget,
    // MoveStop; the names are not the original's). An int: SetAiMoveTarget stores it as a word from its parameter's
    // byte and AI_HanaBusterReboot compares the word with 1; IsRescue, MoveStop and GetRescueTarget compare its low
    // byte (a word load, and, compare: the cost keeps their loads from being hoisted, where a plain byte read is), so
    // they read it through GetMoveState (the accessor's name is not the original's). GetRescueTarget's one 8-byte
    // load is GVN widening its two loads.
    int GetMoveState() const { return m_aiMove.m_state & 0xFF; }
    // IsSlide reads m_state and m_animID after its IsBlade calls through accessors: a direct read is a plain load
    // that SimplifyCFG speculates before inlining and merges with IsBlade into one test, where the original tests
    // them in branches of their own (the names are not the original's)
    unsigned char GetState() const { return m_state; }
    unsigned char GetAnimID() const { return m_animID; }
    AI_MOVE m_aiMove;
    AI_MOVE_FLAGS m_aiMoveFlags;
    unsigned char pad_1144[0xC];
    // SetWarpDirect clears pad_1150, pad_1158, pad_1160 and m_warpCheckTime (meanings unknown)
    unsigned int pad_1150;
    unsigned char pad_1154[0x4];
    unsigned long pad_1158;
    unsigned int pad_1160;
    unsigned char pad_1164[0x3C];
    // a time AIUpdate adds the frame time to (unless buffs 13/14 hold) and CheckWarp reads; ResetWarp and SetWarpDirect
    // clear it with m_warpCheckCount and m_warpCheckFlag (the names are not the original's)
    float m_warpCheckTime;
    unsigned char pad_11A4[0x4];
    // Utility::AI_GetStamp returns it while the character lives (the name is not the original's)
    int m_stamp;
    // CharacterManager's slots are 0x11D0 apart with their in-use flag at 0x11C0, after the character
    // a 4.12 fixed-point time AIUpdate counts up to BtlSystemBalanceAccess's limit, CheckWarp reads it (the name is not
    // the original's)
    unsigned short m_warpCheckCount;
    unsigned char pad_11AE[0x4];
    // one bitfield run of 3 bytes (IsEnableCancel reads it with a halfword load at 0x11B2, as a 3-byte unit loads)
    unsigned char pad_11B2 : 8;
    unsigned char pad_11B3_0 : 1;
    unsigned char pad_11B3_1 : 1;  // formation_change_manager's IsEnableCancel returns it
    unsigned char m_useNavi : 1;  // Utility::AI_SetUseNavi sets it (the name is not the original's)
    // Utility::AI_IsBattleOpening answers it and clears it (the name is not the original's)
    unsigned char m_battleOpening : 1;
    unsigned char pad_11B3_4 : 1;
    // SetupPickupHealPot sets it for a player-side non-blade whose class row has the "Pot" flag (an Ira driver
    // 17 or 18 in Ira battles; the name is not the original's)
    unsigned char m_canPickupHealPot : 1;
    unsigned char m_warpCheckFlag : 1;  // ResetWarp and SetWarpDirect clear it (the name is not the original's)
    unsigned char pad_11B3_7 : 1;
    unsigned char pad_11B4 : 8;
    unsigned char pad_11B5[0xB];
};

// Placeholder name (no symbol on either target); a free function: it takes no object (BattleCharacter::AI_Arts calls
// it). What it does, when the second flag is set: UIManager::NotifyInput(0, value) below 3 or without the first flag;
// at 7 with the first flag, NotifyInput(9, 0) with the last flag, else BattleGlobal::PlayErrorSE.
void fn_710007A520(bool, bool, int value, bool);
}  // namespace btl

#endif
