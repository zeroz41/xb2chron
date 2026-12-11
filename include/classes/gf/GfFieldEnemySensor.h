#ifndef CLASSES_GF_GFFIELDENEMYSENSOR_H
#define CLASSES_GF_GFFIELDENEMYSENSOR_H

#include "classes/fw/IColiEventListener.h"
#include "classes/fw/ColiObject.h"
#include "classes/gmk/GmkAcc.h"
#include "mm/Mat44.h"
#include "mm/Quat.h"

namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class IGfBehFieldOwner; }

namespace gf {
// table 0x7100B65DE8
class GfFieldEnemySensor : public ::fw::IColiEventListener {
public:
    virtual void enter(fw::IColiEventListener::EnterInfo const&);  // slot 0
    virtual void leave(fw::IColiEventListener::LeaveInfo const&);  // slot 1
    // inline (GfBehaviorEnemyField's destructor calls this unit's weak copy): clears the flags, releases both
    // collision objects, then the gimmick access goes
    ~GfFieldEnemySensor() { dispose(); }
    // releases its collision objects and clears what they found (inline in GfBehaviorEnemyField::dispose and the
    // destructor; the name is not the original's)
    void dispose() {
        m_insideGmk = false;
        m_coli2Hit = false;
        m_radiusSq = 0.0f;
        if (m_coli2 != nullptr) {
            m_coli2->release();
            m_coli2 = nullptr;
        }
        m_coliHit = false;
        m_inAngle = false;
        m_rangeSq = 0.0f;
        m_cosHalfAngle = 0.0f;
        if (m_coli != nullptr) {
            m_coli->release();
            m_coli = nullptr;
        }
    }

    // what create copies to 0x10 (GfBehaviorEnemyField::createSensor fills it; the field names are not the original's)
    struct CreateInfo {
        CreateInfo() : m_mtx(mm::Mat44::identity), m_bdatId(-1), m_enArrangeId(-1), m_lockId(-1), m_lockIndex(-1) {}
        mm::Mat44 m_mtx;            // its owner's transform
        unsigned int m_bdatId;      // GfObjSetup::m_bdatId of its object
        unsigned int m_enArrangeId; // its object's CHR_EnArrange row (pad_54)
        // what IGfBehFieldOwner::getGmkBattleLockInfo gives
        int m_lockId;
        int m_lockIndex;
    };
    // its members cleared, then created from info when given (GfBehaviorEnemyField's constructor passes none)
    explicit GfFieldEnemySensor(const CreateInfo* info);
    // disposes, keeps info and reads its rows
    void create(const CreateInfo& info);
    // GfBehaviorEnemyField::update runs it each frame with its object and owner
    void update(gf::GF_OBJ_HANDLE* handle, const gf::IGfBehFieldOwner& owner);
    // reads its CHR_EnArrange row's SearchRange / SearchAngle (pad_60 bit 0) and SearchRadius (bit 1) into
    // m_rangeSq, m_cosHalfAngle and m_radiusSq (BDAT 0x8b; the field names are not the original's)
    void createBy_CHR_EnArrange();

    unsigned char pad_8[0x8];
    // create's copy of its CreateInfo: m_enArrangeId is its CHR_EnArrange row (createBy_CHR_EnArrange); m_lockId and
    // m_lockIndex both 0 or more: the enemy is in a battle lock (updateInvincible). The name is not the original's.
    CreateInfo m_info;
    // its CHR_EnArrange row's "Detects" (create): bit 0: it searches by range and angle, bit 1: by radius
    // (createBy_CHR_EnArrange); update tests the battle lock shape only while not 0. The name is not the original's.
    unsigned char m_detects;
    // its CHR_EnArrange "Flag" row's "UseSearchBone" (create): update measures from IGfBehFieldOwner's slot 1
    // transform instead of the object's world transform (the name is not the original's)
    bool m_useSearchBone;
    unsigned char pad_62[0xe];
    // create's rotation from the row's SearchBoneRX/RY/RZ (degrees); update turns the facing by it for the angle test
    // (the name is not the original's)
    mm::Quat m_searchBoneRot;
    // update: GfGameObjEnemy::isGenusLink of its object; one of the flags GfComBehaviorEnemy::canChangeBattleWithoutDelay
    // counts as a find (the name is not the original's)
    bool m_genusLink;
    unsigned char pad_81[0x7];
    // the collision objects whose events it watches; enter sets, leave clears the flag that follows each
    // (create releases both; the names are not the original's)
    fw::ColiObject* m_coli;
    float m_rangeSq;       // SearchRange squared
    float m_cosHalfAngle;  // the cosine of half SearchAngle (degrees)
    bool m_coliHit;
    // update: the player lies within the cosine of half SearchAngle of the facing (the name is not the original's)
    bool m_inAngle;
    unsigned char pad_9a[0x6];
    fw::ColiObject* m_coli2;
    float m_radiusSq;  // SearchRadius squared
    bool m_coli2Hit;
    unsigned char pad_ad[0x3];
    // the battle lock gimmick (type 11) the enemy is counted in (create makes it from its CreateInfo's row; the
    // name is not the original's)
    gmk::GmkAcc m_gmkAcc;
    // update: the player is inside the battle lock gimmick's shape (AGmkBase::isInsideShape; the name is not the
    // original's)
    bool m_insideGmk;
    unsigned char pad_f1[0xF];
};
}  // namespace gf

#endif
