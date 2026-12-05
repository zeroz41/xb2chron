#ifndef CLASSES_ML_DRGPUCHECKOBJ_H
#define CLASSES_ML_DRGPUCHECKOBJ_H

#include "grlib/CGLibOcclusionQuery.h"
#include "mm/Vec4.h"
#include "ml/ScnObjAccGpuCheck.h"

namespace mm { class Vec3; }

namespace ml {
// table 0x7100B7D6C8
// DrMdlMan::createGpuCheckObj returns it as a DrGpuCheckBase (the same address)
class DrGpuCheckObj : public DrGpuCheckBase {
public:
    // DrMdlMan::createEffGpuCheckObj passes true for effects' objects (the parameter names are not the original's)
    DrGpuCheckObj(int type, bool eff);
    virtual ~DrGpuCheckObj();  // slot 0
    virtual void release();  // slot 2
    virtual bool isRender() const;  // slot 3
    virtual void setPause(bool);  // slot 4
    virtual void setPos(mm::Vec3 const&, float);  // slot 5
    virtual void setWorldPos(mm::Vec3 const&, float);  // slot 6
    virtual unsigned int isDeleteCall() const;  // slot 7: the release() bit of DrMan::s_nDblIdx (SW2: s_nTriIdx)
    virtual bool update();  // slot 8: DrMdlMan::apply ors the results
    virtual void render();  // slot 9

    // m_flags bits (the names are not the original's)
#ifdef XC2_SW2
    // Switch 2: the per-slot setPos/release bits live in m_slotFlags; render sets bit 3 shifted by
    // DrMan::s_nDblStockIdx (update tests the same bit)
    enum {
        FLAG_QUERIED = 1 << 3,        // render, shifted by DrMan::s_nDblStockIdx: a query was issued
        FLAG_QUERY = 1 << 5,          // update put the object in the instance ring: render queries it
        FLAG_RENDER = 1 << 6,         // isRender; the constructor's bool sets it, update sets and clears it
        FLAG_CREATE = 1 << 6,         // the constructor's bool
        FLAG_PAUSE = 1 << 7,          // setPause
        FLAG_RELEASE = 1 << 8,        // update sets it once a slot's SLOT_RELEASE is read
    };
    // m_slotFlags bits (the names are not the original's)
    enum {
        SLOT_POS = 1 << 0,      // setPos: m_pos[slot] is new
        SLOT_RELEASE = 1 << 1,  // release()
    };
#else
    enum {
        FLAG_POS = 1 << 0,            // setPos, shifted by DrMan::s_nDblStockIdx: m_pos[idx] is new
        FLAG_QUERIED = 1 << 2,        // render, shifted by DrMan::s_nDblIdx: a query was issued
        FLAG_RENDER = 1 << 4,         // isRender
        FLAG_QUERY = 1 << 5,          // update put the object in the instance ring: render queries it
        FLAG_CREATE = 1 << 6,         // the constructor's bool
        FLAG_PAUSE = 1 << 7,          // setPause
        FLAG_RELEASE = 1 << 8,        // release(), shifted by DrMan::s_nDblStockIdx
    };
#endif

    // the field names below are not the original's
    DrGpuCheckObj* m_prev;               // 0x8, DrMdlMan's list of the type
    DrGpuCheckObj* m_next;               // 0x10
    int m_type;                          // 0x18
    grlib::CGLibOcclusionQuery m_query;  // 0x20
    unsigned int m_instansOfs;           // 0x38, DrGpuCheckRender::m_instansOfs when update put it in the ring
    unsigned int m_flags;                // 0x3C
#ifdef XC2_SW2
    // Switch 2 (0x90 bytes, D0 deletes 0x90): three position slots by DrMan::s_nTriStockIdx, per-slot flag bytes,
    // and times in seconds where Switch 1 counted frames (constructor 0x7100876880)
    mm::Vec4 m_pos[3];                   // 0x40, setPos (position, radius) by DrMan::s_nTriStockIdx
    mm::Vec4 m_worldPos;                 // 0x70, setWorldPos / update's copy of m_pos
    unsigned char m_slotFlags[3];        // 0x80, SLOT_* by DrMan::s_nTriStockIdx (isDeleteCall reads s_nTriIdx's)
    float m_holdTime;                    // 0x84, the time the object stays visible (3 frames of 1/30 s)
    float m_waitTime;                    // 0x88, update sets 1/3 s after a query saw pixels
#else
    mm::Vec4 m_pos[2];                   // 0x40, setPos (position, radius) by DrMan::s_nDblStockIdx
    mm::Vec4 m_worldPos;                 // 0x60, setWorldPos / update's copy of m_pos
    short m_holdCnt;                     // 0x70, frames the object stays visible
    short m_waitCnt;                     // 0x72
#endif
};
}  // namespace ml

#endif
