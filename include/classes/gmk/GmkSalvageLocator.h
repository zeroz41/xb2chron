#ifndef CLASSES_GMK_GMKSALVAGELOCATOR_H
#define CLASSES_GMK_GMKSALVAGELOCATOR_H

#include "classes/gmk/AGmkBase.h"

namespace gf { class GF_OBJ_HANDLE; }
#include "classes/gf/IGfObjListener.h"
#include "gf/GfDropitemEmitter.h"

namespace gmk { class GmkSalvage; }

namespace gmk {
// table 0x7100B6CAA0
// 16-aligned: TGmkList::createGmk reserves its Vector with alignment 16 (the 16-aligned field is not typed yet)
class alignas(16) GmkSalvageLocator : public ::gmk::AGmkBase {
public:
    // its row of the list's BDAT table: nothing of it is kept (Vector<BdatInfo>::resize allocates a byte an element)
    class BdatInfo {};
    virtual ~GmkSalvageLocator() { dispose(); }  // slot 0
    void reqDisposeTboxGobInst(float wait) const;
    // sets or clears its object's targetable bits (GfObjSetupGimmick 0x6c, GfObj 0x110: |= 7 / &= ~7)
    void setTargetable(bool targetable) const;
    void seqWaitPop(float dt);
    void seqPop(float dt);
    void createTboxGobInst();
    void createEnemyGobInst();
    void syncDepopTboxes();
    // drops its object (GmkSalvage::update and disposeRaffle call it on the raffle's locators)
    void disposeGobInst(bool);
    void onEnemyDead(gf::GF_OBJ_HANDLE*);
    void onEnemyHomeToPlayerAccess(gf::GF_OBJ_HANDLE*);
    virtual gmk::GmkType getGmkType() const;  // slot 2
    virtual bool isValid() const;  // slot 3
    virtual void dispose();  // slot 5
    virtual void update(float);  // slot 6
    virtual void debugDraw() const;  // slot 7
    virtual void onGobEvent(gf::IGfObjListener::OBJEVT, gf::GF_OBJ_HANDLE*);  // slot 8
    virtual void onPlayerAccessed(gf::GF_OBJ_HANDLE*);  // slot 9
    // its kind (TGmkList::getGmkType returns it; the name is not the original's)
    static const gmk::GmkType TYPE = gmk::GmkType(0x20);
    GmkSalvageLocator();  // out of line: Switch 2's vector __append calls it per element
    // its current step (seqWaitPop stores &seqPop; the name is not the original's)
    void (GmkSalvageLocator::*m_seq)(float dt);
    // whether seqPop created m_dropitemEmitter (a drop item locator, kind 1, creates it once; dispose clears it; the
    // name is not the original's)
    unsigned char m_isDropitemCreated;
    // the destructor runs its destructor (gf::GfDropitemEmitter::dispose) after dispose; the name is not the original's
    gf::GfDropitemEmitter m_dropitemEmitter;
    gf::GF_OBJ_HANDLE* m_gob;  // dispose destroys it unless it is -1 (the name is not the original's)
    bool m_isAccessed;  // onPlayerAccessed sets it, dispose clears it (the name is not the original's)
    unsigned char pad_c9[0x7];
    GmkSalvage* m_salvage;  // dispose and syncDepopTboxes set its byte 0x129 (the name is not the original's)
    float m_popWait;   // 0xd8: seqWaitPop waits until m_popTimer reaches it (the name is not the original's)
    float m_popTimer;  // 0xdc
    // 0xe0: reqDisposeTboxGobInst (const) stores its argument here and clears 0xe4 (the names are not the original's)
    mutable float m_disposeWait;
    // seqPop adds each frame's time step and disposes the treasure box once it reaches m_disposeWait (the name is not
    // the original's)
    mutable float m_disposeTimer;
    // the row it pops: GmkSalvage stores the raffle's drop item set, treasure box or enemy id; createTboxGobInst
    // passes it to createGmkTbox, seqPop gives it to the drop emitter with FLD_SalvageItemSet; dispose sets it to
    // -1 (the name is not the original's)
    int m_popRowId;
    int pad_ec;    // dispose clears it
    unsigned char pad_f0;  // dispose clears it
    // syncDepopTboxes tests each as a bool (tbnz bit 0); the names are not the original's
    bool m_enemyDead;  // 0xf1: onEnemyDead sets it
    bool m_enemyHomeToPlayerAccess;  // 0xf2: onEnemyHomeToPlayerAccess sets it
    // 0xf3..0x100: tail padding (expand copies up to 0xf3); size from TGmkList::getInst's stride (0x100)
};
}  // namespace gmk

#endif
