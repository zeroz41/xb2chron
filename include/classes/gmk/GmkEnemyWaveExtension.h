#ifndef CLASSES_GMK_GMKENEMYWAVEEXTENSION_H
#define CLASSES_GMK_GMKENEMYWAVEEXTENSION_H

namespace gf { class GF_OBJ_HANDLE; }

namespace gmk {
class GmkEnemy;
class GmkEnemyWave;

// 2.0.0's symbols name it and its members (getWavePopInfo, getBindedGmkEnemyWave, createSealedEnergyEffect,
// backHome; all in GmkElevator.cpp's unit, each taking the enemy). GmkEnemy holds one at 0x1d0:
// GfQuestTarget::getIconTypeBattle calls getBindedGmkEnemyWave with the enemy plus 0x1d0 as this and the enemy as its
// argument. Callers in its own unit leave this undefined (the functions do not read it).
class GmkEnemyWaveExtension {
public:
    // the enemy's wave pop settings, read by getWavePopInfo from its row (field names from the BDAT columns:
    // "party_flag", "Wpop_Priority", "Wpop_PopNumCond", "battlelockname" minus 1, "Wpop_TimerCond")
    struct WavePopInfo {
        unsigned char m_partyFlag;
        unsigned char m_popPriority;
        unsigned char m_popNumCond;
        short m_battleLockName;
        unsigned short m_popTimerCond;
    };
    // empty and out of line on Switch 2 (0x71006709C0, 0x71006709D0): GmkEnemy's vector construction and its
    // destructor call them
    GmkEnemyWaveExtension();
    ~GmkEnemyWaveExtension();
    GmkEnemyWaveExtension(const GmkEnemyWaveExtension&) {}
    // reads enemy's WavePopInfo from its row while isInstalledBattleArenaContents or isGameTypeIra holds; its caller
    // is GmkEnemyWave::create
    void getWavePopInfo(const GmkEnemy* enemy, WavePopInfo& info) const;
    // while isInstalledBattleArenaContents or isGameTypeIra holds, starts the escape action
    // (btl::Utility::AI_StartActionEscape) of each of enemy's game objects
    void backHome(const GmkEnemy* enemy);
    // GmkEnemy::onEnemyDead calls it on Ira with the dead object
    void createSealedEnergyEffect(gf::GF_OBJ_HANDLE* handle) const;
    // the enemy wave gimmick binding enemy (its list's wave list), none outside the battle arena and Ira
    // (GfQuestTarget::getIconTypeBattle asks)
    GmkEnemyWave* getBindedGmkEnemyWave(const GmkEnemy* enemy) const;
    // no fields on Switch 2: GmkEnemy holds it at 0x230 and GmkEnemyMplusExtension at 0x231
};

// Switch 2 only: the mplus wave's counterpart of GmkEnemyWaveExtension (as GmkEnemyListMplusExtension is GmkEnemyListWaveExtension's), GmkEnemy's member at 0x231 (an empty class:
// GmkEnemy's vector construction calls its constructor 0x7100672260 right after GmkEnemyWaveExtension's, the
// destructor its destructor 0x7100672270 right before GmkEnemyWaveExtension's; the class name is not the original's)
class GmkEnemyMplusExtension {
public:
    GmkEnemyMplusExtension();
    ~GmkEnemyMplusExtension();
    // getWavePopInfo's clone for the mplus wave (GmkMplusEnemyWave::WaveInfo's constructor calls it): reads enemy's
    // WavePopInfo from its row while GfGameManager::fn_7100305E50 holds
    void fn_7100672280(const GmkEnemy* enemy, GmkEnemyWaveExtension::WavePopInfo& info) const;
};
}  // namespace gmk

#endif
