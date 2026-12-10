#ifndef CLASSES_GF_SCOM_QUEST_GIMMICK_H
#define CLASSES_GF_SCOM_QUEST_GIMMICK_H

#include "classes/gf/SCOM.h"

namespace gmk { enum GmkType : int; }
namespace fw { class UpdateInfo; }

namespace gf {
// table 0x7100B6B510
class SCOM_QUEST_GIMMICK : public ::gf::SCOM {
public:
    explicit SCOM_QUEST_GIMMICK(SCOM_TYPE type) : SCOM(type) {}
    virtual bool exec(fw::UpdateInfo const&);  // slot 2
    static GF_SCOM_HANDLE* createDoor(unsigned int id, float time);
    static GF_SCOM_HANDLE* createElevator(unsigned int id, float time);
    static GF_SCOM_HANDLE* createJump(unsigned int id, float time);
    static GF_SCOM_HANDLE* createMapGimmick(unsigned int id, float time);
    static GF_SCOM_HANDLE* createWarp(unsigned int id, float time);
    static GF_SCOM_HANDLE* createSalvage(unsigned int id, float time);
    static GF_SCOM_HANDLE* createTresure(unsigned int id, float time);
    // 2.0.0's symbols name them.
    static GF_SCOM_HANDLE* createEnemyWave(unsigned int id, float time);
    static GF_SCOM_HANDLE* createCamp(unsigned int id, float time);
    // 2.0.0's symbols name it. What it does: like createTresure, for gimmick type 0x1C (a collection point,
    // GmkCollection::TYPE): with a positive time it calls GfPlayFactory:: createGimmickTaskComplete(0x1C, id, time),
    // else it queues a SCOM_QUEST_GIMMICK request; GfFieldCollect's seqWaitUIEnd, seqDo and seqWaitDrop call it with
    // the collection point's bdat id.
    static GF_SCOM_HANDLE* createCollection(unsigned int id, float time);

    // the names are not the original's: what the create functions store (their arguments, in order)
    gmk::GmkType m_value;
    unsigned int m_value2;
    float m_value3;
};
}  // namespace gf

#endif
