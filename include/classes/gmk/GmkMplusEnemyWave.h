#ifndef CLASSES_GMK_GMKMPLUSENEMYWAVE_H
#define CLASSES_GMK_GMKMPLUSENEMYWAVE_H

#include "classes/gmk/AGmkBase.h"
#include "plugin/Bdat.h"
#include "classes/gmk/GmkAcc.h"
#include "classes/gmk/GmkPhantom.h"
#include "classes/gmk/GmkEnemyWave.h"
#include "mm/mtl/FixedVector.h"
#include "classes/gmk/ScenarioFlagCond.h"
#include "classes/gmk/QuestFlagCond.h"
#include "classes/gmk/TimeCond.h"
#include "classes/gmk/WeatherCond.h"

namespace gmk {
// Switch 2 only: the gimmick of kind 0x42 (getGmkType), table lbl_7100E47700, element (0x460 bytes) of the list
// TGmkList<GmkMplusEnemyWave, ..., 'MPEW', 2, ...> (table lbl_7100E49370) GmkMplusEnemyWaveList derives from. Named
// after the kind name the gimmick set's BDAT column is read with ("mplusEnemyWave" + "_bdat"; the class name is
// inferred, not the original's). Laid out like GmkEnemyWave up to its entries (phantom, access, steps, flags).
class GmkMplusEnemyWaveGob;

class alignas(16) GmkMplusEnemyWave : public ::gmk::AGmkBase {
public:
    // out of line (Vector<GmkMplusEnemyWave>::resize calls it)
    GmkMplusEnemyWave();
    // weak (tail of the unit): emitted with the table, whose key function is create
    virtual ~GmkMplusEnemyWave() { dispose(); }  // slot 0
    virtual gmk::GmkType getGmkType() const { return TYPE; }  // slot 2
    virtual bool isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }  // slot 3
    virtual void create(gmk::AGmkBase::CreateInfo const&);  // slot 4
    virtual void dispose();  // slot 5
    virtual void update(float);  // slot 6
    virtual void debugDraw() const;  // slot 7
    virtual void onPlayerAccessed(gf::GF_OBJ_HANDLE*);  // slot 9
    // its row (0x40 bytes: TGmkList::createGmk's stride; the column names are the original's, the field names not)
    class BdatInfo {
    public:
        // its row reader (out of line; initGmkBdatInfo calls it)
        void create(CBdatWrapper bdat, int row, const AGmkBase& gmk);
        // no constructor of its own: Vector<BdatInfo>::resize zero-fills each element, then stores the defaults below
        ScenarioFlagCond m_scenarioFlag;  // 0x0: "ScenarioFlagMin", "ScenarioFlagMax"
        QuestFlagCond m_questFlag;        // 0x4: "QuestFlag", "QuestFlagMin", "QuestFlagMax"
        TimeCond m_popTime;               // 0x8: "POP_TIME"
        WeatherCond m_popWeather;         // 0x18: "popWeather"
        unsigned short m_condition = 0;   // 0x28: "Condition"
        unsigned short m_mapGimmickId = 0;  // 0x2A: "gimmick"
        unsigned char m_instanceMax = 0;  // 0x2C: "instanceMax"
        unsigned char m_onlyOnce = 0;     // 0x2D: "onlyOnce"
        unsigned short m_waitTime = 0;    // 0x2E: "waitTime"
        unsigned short m_nameRadius = 10;  // 0x30: "nameRadius"
        unsigned short m_reserved32 = 0;  // (the name is not the original's)
        unsigned int m_reserved34 = 0;  // (the name is not the original's)
        unsigned short m_bgmCondId = 0;   // 0x38: "bgmCndID"
    };
    // one of its enemies (0x18 bytes; GmkEnemyWave::WaveInfo without the party flag: the name is inferred from it)
    struct WaveInfo {
        WaveInfo() {}
        // out of line (create calls it): the enemy's pop settings from GmkEnemyMplusExtension::fn_7100672280, copied member by member
        WaveInfo(unsigned short index, GmkEnemy* enemy);
        GmkEnemy* m_enemy;
        float m_timer;  // 0x8: requestPopWaveEnemy's timer (the name is not the original's)
        unsigned short m_index;  // 0xC: its index in the data's range (the name is not the original's)
        unsigned short m_state;  // 0xE: requestPopWaveEnemy's step (the name is not the original's)
        // 0x10: the pop settings but the party flag (the names are not the original's)
        struct PopInfo {
            unsigned char m_popPriority;
            unsigned char m_popNumCond;
            short m_battleLockName;
            unsigned short m_popTimerCond;
        } m_popInfo;
    };
    const BdatInfo* getBdatInfo() const { return static_cast<const BdatInfo*>(m_createInfo.m_bdatInfo); }
    static const gmk::GmkType TYPE = gmk::GmkType(0x42);
    // its data (m_createInfo.m_data), laid out like GmkEnemyWave's: the range of enemies it holds
    const GmkEnemyWave::Data* getData() const { return reinterpret_cast<const GmkEnemyWave::Data*>(m_createInfo.m_data); }
    unsigned int getBindedEnemyNum() const { return getData()->m_enemyEnd - getData()->m_enemyBegin; }
    // inline (defined in GmkElevator.cpp's unit): GmkEnemyWave::getBindedEnemy's clone
    GmkEnemy* getBindedEnemy(unsigned int index);
    // GmkEnemyWave::isPopCondMatched's clone without the Ira event test (by shape; its steps call it)
    bool fn_71006AC8A0() const;
    // the step create starts with (GmkEnemyWave::seqWaitToValidLinkGmkList's clone, by shape)
    void fn_71006ACCC0(float dt);
    // GmkEnemyWave::reset's clone (by shape; fn_71006ACCC0 and fn_71006ADE80 call it)
    void fn_71006ABE60();
    // clones of GmkEnemyWave's createGfObjHandle, seqWaitAccessing and seqAbortWait (2.0.0's symbols name those; the same
    // bodies, by shape, so the names are inferred)
    void fn_71006AD4E0();
    void fn_71006AD100(float dt);
    void fn_71006ADE80(float dt);
    // GmkEnemyWave::seqFinish's clone without the Ira part (by shape): the battle BGM override cleared, the
    // access count released, its enemies' pop condition unmatched
    void fn_71006ACFE0(float dt);
    // GmkEnemyWave::seqWaitPlayerIntoPhantom's clone without the Ira parts (by shape): with the player in its
    // phantom, its enemies reset, fn_71006AD8F0 started and the row's BGM condition set as the battle BGM override
    void fn_71006AD120(float dt);
    // GmkEnemyWave::WavePopStatus's counterpart (fn_71006ADA60 fills it on fn_71006AD8F0's stack, 0x10 bytes; the
    // field names are not the original's)
    struct WavePopStatus {
        unsigned int m_gobNum;        // objects its entries not popping hold
        unsigned int m_popingNum;     // what its popping entries (state 1 or 2) pop
        unsigned int m_timerWaitNum;  // the part of m_popingNum whose entries' pop timer has not run out
        unsigned int m_waitNum;       // entries that have not popped (state 0)
    };
    // GmkEnemyWave::getWavePopStatus's counterpart (by shape; fn_71006AD8F0 calls it)
    void fn_71006ADA60(WavePopStatus& status) const;
    // GmkEnemyWave::requestPopWaveEnemy's counterpart (by shape; fn_71006AD8F0 calls it)
    void fn_71006AD700(unsigned short gobNum, unsigned short popingNum, unsigned short freeNum, float dt);
    // GmkEnemyWave::seqUpdate's clone (by shape; the step fn_71006AD120 starts): ends in fn_71006ACFE0 when nothing
    // is left to pop, in fn_71006ADDA0 when the player is out of range
    void fn_71006AD8F0(float dt);
    // GmkEnemyWave::seqAbort's clone without the Ira part (by shape): its enemies' pop condition unmatched, then
    // fn_71006ADE80 as its step
    void fn_71006ADDA0(float dt);
    // inline (GmkEnemyWave::releaseAccCount's clone): the battle lock's enemy count taken back once
    void releaseAccCount() {
        if (m_isAccCounted && m_acc.isValid()) {
            static_cast<GmkBattleLock*>(m_acc.m_gmk)->m_enemyCount--;
            m_isAccCounted = false;
        }
    }
    gf::GF_OBJ_HANDLE* m_gob;  // 0x48: -1 when none (the name is not the original's)
    float m_accessDistSq;  // 0x50 (the name is not the original's)
    // 0x54..0x5F: alignment padding before the 16-aligned phantom (vector's move constructor copies 0x48..0x53 only)
    GmkPhantom m_phantom;  // 0x60 (the name is not the original's)
    GmkAcc m_acc;  // 0xF0 (the name is not the original's)
    void (GmkMplusEnemyWave::*m_seq)(float dt);  // 0x130 (the name is not the original's)
    // 0x140..0x144: flags the constructor clears (the names are not the original's)
    bool m_isAccCounted;
    bool m_isCleared;
    bool m_isChallenge;
    bool m_isStarted;
    // 0x144: GmkMplus::suspendAll sets it with its own pause flag; update does nothing while it is set (the name is not
    // the original's)
    bool m_isPaused;
    mm::mtl::FixedVector<WaveInfo, 32> m_entries;  // 0x148, size at 0x448 (the name is not the original's)
    bool m_isEnabled;  // 0x450: the constructor sets it (the name is not the original's)
};
}  // namespace gmk

#endif
