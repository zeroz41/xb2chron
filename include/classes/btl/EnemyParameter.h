#ifndef CLASSES_BTL_ENEMYPARAMETER_H
#define CLASSES_BTL_ENEMYPARAMETER_H

#include "classes/btl/BattleGlobal.h"
#include "classes/btl/CharacterParameter.h"

namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class SDataEnemy; }

namespace btl {
// table 0x7100B3B830
class EnemyParameter : public ::btl::CharacterParameter {
public:
    virtual void Initialize(gf::GF_OBJ_HANDLE*);  // slot 1
    virtual void InitializeArtsPalette(int);  // slot 2
    virtual void BattleStart(int);  // slot 4
    virtual void BattleEnd();  // slot 5
    virtual void BattleEndInitialize();  // slot 6
    virtual void PreUpdate(fw::UpdateInfo const&);  // slot 7
    virtual void Update(fw::UpdateInfo const&, bool);  // slot 8
    virtual void PostUpdate(fw::UpdateInfo const&);  // slot 9
    virtual void UpdateBuddy();  // slot 10
    virtual int GetAttribute() const;  // slot 11
    virtual unsigned int GetWeaponID(int) const;  // slot 13
    virtual const ARTS_PALETTE_DATA* GetArtsPaletteDataConst(int) const;  // slot 16
    virtual bool InitializeEnhance() const;  // slot 21
    virtual void SetResistantAttr(int, int, bool);  // slot 22
    virtual bool IsEnemyParameter() const;  // slot 24
    virtual bool IsInvalidTarget() const;  // slot 25
    virtual void UpdateLadyTarget();  // slot 26
    virtual bool IsLadyTarget() const;  // slot 27 (placeholder name: see CharacterParameter)
    virtual bool IsInvalidWarp() const;  // slot 28
    virtual bool IsLevelDiffDamageCorrect() const;  // slot 29 (placeholder name: see CharacterParameter)
    virtual bool IsFallDeadDrop() const;  // slot 30
    virtual bool SetAngry(bool, float);  // slot 31 (returns bool like the base: BattleCharacter::SetAngry returns its result)
    virtual int GetAngryAuraID() const;  // slot 32
    // 1.0.0 had GetAngryAttr here; 3.0.1's GetAttribute calls this slot where 1.0.0's read the angry attribute
    virtual int GetAngryAttr() const;  // slot 33
    virtual bool IsAngryArts() const;  // slot 34
    virtual void UseAngryArts();  // slot 35
    // 1.0.0 had IsAngry here; 3.0.1's GetAttribute calls this slot where 1.0.0's called IsAngry
    virtual bool IsAngry() const;  // slot 36
    virtual void EndElementalAwake();  // slot 37
    virtual int GetElementalAwakeLevel() const;  // slot 38
    virtual float GetElementalAwakeAttackRate() const;  // slot 39
    virtual float GetElementalAwakeRecastRate() const;  // slot 40
    virtual float GetElementalAwakeReduceElmComboFrame() const;  // slot 41
    virtual bool IsElementalAwake() const;  // slot 42
    virtual int GetChallengeScore() const;  // slot 55 (placeholder name: see CharacterParameter)
    virtual int GetChallengeEtherCube() const;  // slot 56 (placeholder name: see CharacterParameter)
    virtual int GetBGMID() const;  // slot 57
    virtual void SetupBGM();  // slot 58
    virtual int GetDeadSEID() const;  // slot 59
    virtual void SetOverwriteAttr(int);  // slot 60
    virtual int GetEatNum() const;  // slot 61
    virtual void IncEatNum();  // slot 62
    virtual bool IsBoss() const;  // slot 66
    virtual bool IsNamed() const;  // slot 67
    virtual bool IsBossOrNamed() const;  // slot 68
    virtual bool IsEatTarget() const;  // slot 69
    virtual bool IsChild() const;  // slot 70
    virtual bool IsInvalidHikariSp() const;  // slot 71
    virtual bool IsAlwaysKakusei() const;  // slot 72
    virtual bool IsChallengeTarget() const;  // slot 73 (placeholder name: see CharacterParameter)
    virtual bool IsSeriousBattleEnemy() const;  // slot 74
    virtual bool IsInvalidTalentKasumi() const;  // slot 76 (placeholder name: see CharacterParameter)
    virtual void SetBuddy(gf::GF_OBJ_HANDLE*, bool);  // slot 77
    virtual int ApplyStatusEnhanceAndDifficulty(int, int, int) const;  // slot 78
    virtual void InitializeAttackParam();  // slot 79
    virtual ~EnemyParameter();  // slot 81

    EnemyParameter();
    const gf::SDataEnemy* GetEnemyData() const;
    int GetHateTarget() const;

    // 1.0.0's GetHateDataConst(int) returns one of three (index 0 for one out of range); the field names are not
    // the original's
    struct HATE_DATA {
        HATE_DATA() { Reset(); }
        float m_hate[2];
        float m_rate;
        bool m_isReset;  // set by Reset, cleared by Set
        bool pad_d;
        unsigned char pad_e[0x2];

        void Reset() {
            m_hate[0] = 0.0f;
            m_hate[1] = 0.0f;
            m_rate = 1.0f;
            m_isReset = true;
            pad_d = false;
        }
        void Set(int kind, float hate) {
            if (kind <= 1 && !BattleGlobal::sys()->m_kakusei) {
                m_hate[kind] = hate > 0.0f ? hate : 0.0f;
                m_isReset = false;
            }
        }
    };

    // the symbols name it (Update calls it after CheckChangeAttr)
    void HateProc(fw::UpdateInfo const& info, bool);
    void ResetHate(int index, bool clearFlag);
    void MulHate(int index, int kind, float rate);
    void AddHate(int index, int kind, float add);
    void CheckChangeAttr();
    void AngryInfection(float range);
    // 2.0.0's symbols name it. What it does: see EnemyParameter.cpp.
    void SetupElementalAwakeParam();
    // the symbols name it. What it does: for a non-negative hate index other than the hate target's, raises both
    // kinds of that entry's hate toward the target's (BattleGlobal pad_5c34/pad_5c38), then adds BattleGlobal
    // pad_5c3c of recast to random arts palette slots (SetResistantAttr calls it)
    void AddEnhanceBallHateCallback(int index);

    unsigned char pad_624[0x4];
    ARTS_PALETTE_DATA m_artsPaletteData;  // GetArtsPaletteDataConst (the name is not the original's)
    HATE_DATA m_hateData[3];
    int m_hateTarget;  // GetHateTarget (the name is not the original's)
    int pad_894;  // 0 after construction; meaning unknown
    float pad_898;  // -1 after construction; meaning unknown
    float pad_89c;  // 0 after construction; Update counts seconds without a hate target in it, angry ends at 1
    unsigned short m_angryAuraID;  // GetAngryAuraID (the name is not the original's)
    unsigned char m_angryAttr;  // GetAngryAttr answers it without a driver to ask (the name is not the original's)
    // the elemental awake fields are named from what fills and answers them (CHR_EnParam's "AwakeLev", BTL_EnAwake's
    // "AttackBonus", "RecastBonus" and "ReduceElmCombo" times m_awakeCount, the challenge arrange's score and ether
    // cube; GetElementalAwake*, GetChallengeScore, GetChallengeEtherCube); the names are not the original's
    unsigned char m_awakeLevel : 4;  // slot 38 (GetElementalAwakeLevel) answers it
    unsigned char m_awakeCount : 4;  // slot 37 (EndElementalAwake) clears it with the three bonuses (role)
    unsigned short m_awakeAttackBonus;  // slot 39 (GetElementalAwakeAttackRate) answers 1 + it / 100
    unsigned short m_awakeRecastBonus;  // slot 40 (GetElementalAwakeRecastRate) answers 1 + it / 100
    unsigned short m_awakeReduceElmCombo;  // slot 41 (GetElementalAwakeReduceElmComboFrame) answers it as a float
    unsigned short m_challengeScore;  // returned by slot 55 (GetChallengeScore)
    unsigned short m_challengeEtherCube;  // returned by slot 56 (GetChallengeEtherCube)
    // BattleEndInitialize clears it; GetBGMID keeps the special BGM it picked there (mutable: GetBGMID is const;
    // meaning unknown)
    mutable unsigned short pad_8ae;
    unsigned char m_deadSEID;  // GetDeadSEID (the name is not the original's)
    unsigned char m_overwriteAttr;  // set by the slot 1.0.0 named SetOverwriteAttr; above 8 when not overwritten
    // the attribute CheckChangeAttr last told the characters about; 9 when none (the name is not the original's)
    unsigned char m_notifiedAttr;
    unsigned char m_eatNum;  // GetEatNum, IncEatNum stops at 0xFF (the name is not the original's)
    // slot 34 (IsAngryArts) answers whether it is set, slot 35 (UseAngryArts) counts it down; meaning unknown
    unsigned char pad_8b4;
    // UpdateLadyTarget's pick: the party index (0-2) of a driver IsLadyCharacter accepts (a random one of
    // several), 0xFF for none (the name is not the original's)
    unsigned char m_ladyTargetIndex;
    // IsAngry answers it for an enemy without a driver to ask (the name is not the original's)
    unsigned short m_isAngry : 1;
    bool pad_bit1 : 1;  // PreUpdate calls SetupElementalAwakeParam while it is set; slot 37 clears it, slot 42 answers it
    bool pad_bit2 : 1;  // ResetHate(-1, true) clears it
    unsigned short pad_bit3 : 1;
    bool m_isEatTarget : 1;
    bool m_isChild : 1;
    bool m_isInvalidHikariSp : 1;
    bool m_isAlwaysKakusei : 1;
    // read by the slot getters below (the names are not the original's)
    bool m_isInvalidTarget : 1;  // IsInvalidTarget
    bool m_isInvalidWarp : 1;  // IsInvalidWarp
    bool pad_bit10 : 1;  // slot 29 (IsLevelDiffDamageCorrect)
    bool m_isFallDeadDrop : 1;  // IsFallDeadDrop
    bool pad_bit12 : 1;  // slot 27 (IsLadyTarget)
    bool pad_bit13 : 1;  // slot 73 (IsChallengeTarget)
    bool pad_bit14 : 1;  // slot 74 (IsSeriousBattleEnemy)
    bool pad_bit15 : 1;  // slot 76 (IsInvalidTalentKasumi)
};

// Placeholder name: new in 3.0.1, nothing in 1.0.0's place names it. A free function in btl because it takes no
// object: only GetBGMID (slot 57, 0x7100087900) calls it, with the party indices 0, 1 and 2. What it does: when the
// party has a driver, maps each of its five blades' BDAT ids (0x452/0x453 -> 0x52, 0x457 -> 0x54) to a row of BDAT
// table 0xB0 whose "filename" is not empty, and answers one of those rows at random (ml::mtRand), else -1.
int fn_7100089290(unsigned int party);
}  // namespace btl

#endif
