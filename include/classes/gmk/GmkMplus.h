#ifndef CLASSES_GMK_GMKMPLUS_H
#define CLASSES_GMK_GMKMPLUS_H

#include "classes/gmk/AGmkBase.h"
#include "classes/gmk/GmkPhantom.h"
#include "classes/gmk/QuestFlagCond.h"
#include "classes/gmk/ScenarioFlagCond.h"
#include "plugin/Bdat.h"

namespace gmk {
// Switch 2 only: the gimmick of kind 0x43 (getGmkType), table lbl_7100E47698, element (0x100 bytes) of the list
// TGmkList<GmkMplus, ..., 'MPLS', 2, ...> (table lbl_7100E492C8) at 0x220 of GmkMplusEnemyWaveList. Named after the
// kind name its list's BDAT column is read with ("mplus" + "_bdat"; the class name is inferred, not the original's).
// It is laid out and read like GmkBattleChallenge (the same row reader, phantom and step fields).
class GmkMplusGob;
class GmkMplusEnemyWave;
class GmkBattleLock;

class alignas(16) GmkMplus : public ::gmk::AGmkBase {
public:
    // out of line (Vector<GmkMplus>::resize calls it)
    GmkMplus();
    // weak (tail of the unit): emitted with the table, whose key function is create
    virtual ~GmkMplus() { dispose(); }  // slot 0
    virtual gmk::GmkType getGmkType() const { return TYPE; }  // slot 2
    virtual bool isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }  // slot 3
    virtual void create(gmk::AGmkBase::CreateInfo const&);  // slot 4
    virtual void dispose();  // slot 5
    virtual void update(float);  // slot 6
    virtual void debugDraw() const;  // slot 7
    // its bdat row (0xA bytes; read by initGmkBdatInfo, which inlines create; the column names are the original's,
    // the field names not)
    class BdatInfo {
    public:
        void create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
            m_scenarioFlag = ScenarioFlagCond(bdat, row, gmk);
            m_questFlag = QuestFlagCond(bdat, row, gmk);
            m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
        }
        ScenarioFlagCond m_scenarioFlag;  // 0x0
        QuestFlagCond m_questFlag;  // 0x4
        unsigned short m_condition;  // 0x8: "Condition"
    };
    static const gmk::GmkType TYPE = gmk::GmkType(0x43);
    // its data (m_createInfo.m_data): the range of waves (GmkMplusEnemyWave, GmkEnemyList's mplus list) it runs, by
    // index (read like GmkBattleChallenge::Data; the names are not the original's)
    struct Data {
        unsigned char pad_0[0x4];
        unsigned int m_waveBegin;  // 0x4
        unsigned int m_waveEnd;    // 0x8
    };
    // its progress (lbl_71011BEF24, 0x18 bytes; laid out like GmkBattleChallenge::State plus the two timers; the
    // names are not the original's)
    struct State {
        State() { clear(); }
        void clear() {
            m_result = 0;
            m_waveNum = 0;
            m_waveIndex = 0;
            m_timer = 0.0f;
            m_waitTime = 0.0f;
            m_isEnd = false;
            m_isStarted = false;
        }
        unsigned int m_waveNum;    // 0x0
        unsigned int m_waveIndex;  // 0x4: from 1
        float m_timer;             // 0x8
        float m_waitTime;          // 0xC
        bool m_isEnd;              // 0x10
        bool m_isStarted;          // 0x11: seqWaveStart clears it, seqFinish sets it
        int m_result;              // 0x14
    };
    const Data* getData() const { return reinterpret_cast<const Data*>(m_createInfo.m_data); }
    unsigned int getWaveNum() const { return isValid() ? getData()->m_waveEnd - getData()->m_waveBegin : 0; }
    // defined in GmkElevator.cpp, which sees GmkEnemyList
    GmkMplusEnemyWave* getWave(unsigned int index) const;
    GmkBattleLock* getBattleLock();
    // create's first step (clone of GmkBattleChallenge's): makes the phantom unless the gimmick set says otherwise
    void fn_71006ABA20();
    // the steps (clones of GmkBattleChallenge's seqCheckCondition, seqWaveStart, seqWaveUpdate, seqFinish,
    // seqWaitNextWave; the names are inferred, so they stay placeholders)
    void fn_71006ABB10(float dt);
    void fn_71006AC0C0(float dt);
    void fn_71006AC180(float dt);
    void fn_71006AC490(float dt);
    void fn_71006AC540(float dt);
    // publishes the progress in sm_battleStatus (GmkBattleChallenge::updateBattleStatus's clone plus the timers;
    // fn_71006AC180 and fn_71006AC490 store the same; the name is not the original's)
    void updateBattleStatus(bool isEnd) {
        sm_battleStatus.m_waveNum = getWaveNum();
        unsigned int waveIndex = m_waveCount + 1;
        unsigned int waveNum = getWaveNum();
        sm_battleStatus.m_waveIndex = waveIndex < waveNum ? waveIndex : waveNum;
        sm_battleStatus.m_timer = m_timer;
        sm_battleStatus.m_waitTime = m_waitTime;
        sm_battleStatus.m_result = m_result;
        sm_battleStatus.m_isEnd = isEnd;
    }
    // clone of GmkBattleChallenge::suspendAll (inlined into its only caller)
    void suspendAll(bool pause);
    // clones of GmkBattleChallenge::terminate and suspend (no caller in the unit: static, like theirs)
    static void fn_71006ABDA0();
    static void fn_71006AC580(bool pause);
    // the running gimmick (lbl_71011BEF18), the target row id (lbl_71011BEF20), the progress (lbl_71011BEF24)
    static GmkMplus* sm_activeInstance;
    static unsigned int sm_targetGmkBdatId;
    static State sm_battleStatus;
    // (0x48..0x4f: a hole)
    GmkPhantom m_phantom;  // 0x50 (the name is not the original's)
    void (GmkMplus::*m_seq)(float dt);  // 0xE0 (the name is not the original's)
    float m_waitTime;  // 0xF0: the wave's row wait time, seqWaveStart stores it; the constructor leaves it (the name is not the original's)
    float m_timer;  // 0xF4 (the name is not the original's)
    unsigned short m_waveCount;  // 0xF8: the waves done (the name is not the original's)
    bool m_isAccCounted;  // 0xFA (the name is not the original's)
    bool m_isPaused;  // 0xFB (the name is not the original's)
    int m_result;  // 0xFC (the name is not the original's)
};
}  // namespace gmk

#endif
