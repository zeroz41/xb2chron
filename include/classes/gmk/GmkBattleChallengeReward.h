#ifndef CLASSES_GMK_TUNK_B6D590_H
#define CLASSES_GMK_TUNK_B6D590_H

#include "classes/gmk/AGmkBase.h"
#include "plugin/Bdat.h"

namespace gmk {
// 2.0.0's symbols name it and its gimmick object type GmkBattleChallengeRewardGob (TGmkList's 5th argument, which has
// no table or symbol of its own): the gimmick of kind 0x3C (GmkSet::createGmkLists' list slot 0x3C, bdat column
// "mapObj"). Its table is 0x7100B6D590 (installed by its list's Vector<T0>::resize in each element).
class GmkBattleChallengeRewardGob;

class GmkBattleChallengeReward : public ::gmk::AGmkBase {
public:
    // user-provided (the defaults are stored, no zero fill); out of line on Switch 2: its list's
    // vector<GmkBattleChallengeReward>::__append calls it
    GmkBattleChallengeReward();
    // the overrides its table holds (slot functions still carry their placeholder symbols, given per slot)
    virtual ~GmkBattleChallengeReward() { dispose(); }  // slot 0 (~GmkBattleChallengeReward)
    virtual gmk::GmkType getGmkType() const;  // slot 2 (getGmkType)
    virtual bool isValid() const;  // slot 3 (isValid)
    virtual void dispose();  // slot 5 (dispose)
    virtual void update(float);  // slot 6 (update)
    virtual void debugDraw() const;  // slot 7 (debugDraw)
    virtual void onGobEvent(gf::IGfObjListener::OBJEVT, gf::GF_OBJ_HANDLE*);  // slot 8 (onGobEvent)
    virtual void onPlayerAccessed(gf::GF_OBJ_HANDLE*);  // slot 9 (onPlayerAccessed)
    // its bdat row: empty (its Vector<BdatInfo>::resize stores nothing; createGmk's stride is 1)
    class BdatInfo {
    public:
        // inline and empty: initGmkBdatInfo (initGmkBdatInfo) reads the table pointer (getBindedBdatFp) and stores
        // nothing, as GmkMob's
        void create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {}
    };
    // its kind (TGmkList::getGmkType returns it; the name is not the original's)
    static const gmk::GmkType TYPE = gmk::GmkType(0x3c);
    // the step update calls (the name is not the original's)
    void (GmkBattleChallengeReward::*m_seq)(float dt) = nullptr;
    gf::GF_OBJ_HANDLE* m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);  // dispose destroys it unless it is -1 (the name is not the original's)
    bool m_isAccessed = false;  // onPlayerAccessed sets it, dispose clears it (the name is not the original's)
    unsigned char pad_61[0x3];
    // fields: size from the stride 0x78: Vector<GmkBattleChallengeReward>::resize resize/expand
    float m_waitTime = 0.0f;  // 0x64: initWaitPopTime stores its argument; seqWaitPop waits until m_timer passes it (the name is not the original's)
    float m_timer = 0.0f;  // 0x68: the seq steps add dt to it (the name is not the original's)
    int m_bdatRow = 0;  // 0x6c: the row of BDAT table 0x4D getBdatId_RSC_TboxList/getBdatId_BTL_ChBtlRewardSet read (the name is not the original's)
    int m_index = 0;  // 0x70: those getters read column TresureResource<m_index + 1> / TresureSet<m_index + 1> (the name is not the original's)
    bool m_isDispOn = true;  // 0x74: validateDisp shows the game object and activates its collision when set (the name is not the original's)
    // the data ends here: Vector<T>::expand's implicit copy copies up to it; the rest is alignment

    // 2.0.0's symbols name them. What it does: the u16 column TresureResource<m_index + 1> of BDAT table 0x4D at row
    // m_bdatRow (caller gf::GfFieldTbox::start).
    unsigned int getBdatId_RSC_TboxList() const;
    // What it does: the u16 column TresureSet<m_index + 1> of BDAT table 0x4D at row m_bdatRow (caller
    // gf::GfFieldTbox::seqWaitOpenFieldTbox).
    unsigned int getBdatId_BTL_ChBtlRewardSet() const;
    // What it does: sets (true) or clears the low three bits of the game object's GfObjSetupGimmick flags (0x6c) and of
    // the GfObj's flags (0x110), as GmkSalvageLocator::setTargetable (caller gf::GfFieldTbox::seqCheckFs).
    void setTargetable(bool) const;
    // What it does: stores the wait time, clears m_timer and starts the step seqWaitPop (caller
    // gf::GfArenaReward::createTresureBox).
    void initWaitPopTime(float);
    // What it does (step): adds dt to m_timer; past m_waitTime it pops the game object (createTboxGobInst) when there is
    // none and goes to seqWait.
    void seqWaitPop(float);
    // What it does (caller gmk::fn_71005D3C54): applies m_isDispOn to the game object's display flag 8 and to its
    // GfComBehaviorGmk collision.
    void validateDisp() const;
    // What it does: creates the game object (BDAT columns, setDisp, GfObjSetupGimmick); called by seqWaitPop.
    void createTboxGobInst();
    // What it does (step): once onPlayerAccessed set m_isAccessed, clears m_timer and goes to seqDepopWait.
    void seqWait(float);
    // What it does (step): adds dt to m_timer; past the float of BDAT table 0x7B's member 0 at row 0x52 it requests the
    // game object's destruction (SCOM_DESTROY_GAME_OBJ, 1.0) and ends the steps.
    void seqDepopWait(float);
};
}  // namespace gmk

#endif
