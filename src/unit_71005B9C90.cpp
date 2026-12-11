// Switch 2 only: a wave-battle property component (TUnk_E3FD08; see its header). No symbol, RTTI or donor names the
// class or this unit.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants ahead of m_rtti
#include "classes/gf/unit_71005B9C90.h"
#include "classes/gf/unit_71005BF9A0.h"
#include "classes/gf/unit_710056B020.h"
#include "classes/gf/GfComTransform.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gmk/AGmkBase.h"
#include "classes/gmk/TUnk_E47640.h"
#include "classes/fw/ReferenceFrame.h"
#include "gf/GfObjAcc.h"
#include "mm/mtl/Vector.h"
#include "plugin/Bdat.h"
#include "unit_710055FFC0.h"

namespace gf {

TUnk_E3FD08::TUnk_E3FD08()
    : m_flags(0), m_counter(nullptr), m_transform(nullptr), m_initTransform(), m_movers(), m_moverIndex(0),
      m_rateA(0.0f), m_rateB(0.0f) {}

TUnk_E3FD08::~TUnk_E3FD08() {}

void TUnk_E3FD08::fn_71005B9D60() {
    m_transform = getObj()->findComponent<GfComTransform>(GFCOM_SLOT_TRANSFORM);
    m_initTransform = m_transform->m_frame->m_worldTransform;
    if (gmk::getBindedGmkInst(getObj()->m_handle)->getGmkType() == gmk::TUnk_E47640::TYPE) {
        m_counter = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) TUnk_E3FF08;
        m_counter->fn_71005BFAB0();
    }
    unsigned char* fp = GfDataBdat::getFP(BDAT_MP_Common);
    m_rateA = static_cast<unsigned short>(Bdat::getValCheck(fp, "Value", 63, 2)) * 0.01f;
    m_rateB = static_cast<unsigned short>(Bdat::getValCheck(fp, "Value", 64, 2)) * 0.01f;
    m_flags |= 1;
}

void TUnk_E3FD08::fn_71005B9EB0() {
    if (m_counter != nullptr) {
        delete m_counter;
        m_counter = nullptr;
    }
}

void TUnk_E3FD08::fn_71005B9F00() {
    GfWaveBattleMoverCtrl* ctrl = GfGameWaveBattle::sys()->fn_710054D6A0();
    mm::mtl::Vector<unsigned int> ids(getAllocator(ALLOCATOR(0)));
    ctrl->fn_710056C7A0(ids);
    for (unsigned int id : ids) {
        if (fn_71005608B0(getObj()->m_handle, id)) {
            m_movers.push_back(id);
        }
    }
    if (!m_movers.empty()) {
        m_countdown.fn_710055F310(
            static_cast<unsigned short>(Bdat::getValCheck(GfDataBdat::getFP(BDAT_MP_Common), "Value", 65, 2)));
    }
}

void TUnk_E3FD08::fn_71005BA010(mm::Vec3& out) {
    fw::ReferenceFrame* frame = m_transform->m_frame.get();
    frame->syncWorldMatrix();
    out.x = frame->m_worldMatrix.m[2][0];
    out.y = frame->m_worldMatrix.m[2][1];
    out.z = frame->m_worldMatrix.m[2][2];
}

const mm::Mat44& TUnk_E3FD08::fn_71005BA060() {
    fw::ReferenceFrame* frame = m_transform->m_frame.get();
    frame->syncWorldMatrix();
    return frame->m_worldMatrix;
}

unsigned int TUnk_E3FD08::fn_71005BA090() const {
    if (m_moverIndex < m_movers.size()) {
        return m_movers[m_moverIndex];
    }
    return 0;
}

// fn_71005BA0C0 (steps the countdown) is in wip/: not identical yet

unsigned int TUnk_E3FD08::fn_71005BA130() const {
    return m_counter->m_restNum;
}

unsigned int TUnk_E3FD08::fn_71005BA140() const {
    return m_counter->m_totalNum;
}

bool TUnk_E3FD08::fn_71005BA150() const {
    return static_cast<int>(m_counter->m_restNum) < 1;
}

void TUnk_E3FD08::fn_71005BA170(bool on) {
    GfObjAcc acc(getObj());
    acc.setDisp(OBJDISP(0x10), on);
}

bool TUnk_E3FD08::fn_71005BA1C0() {
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(getObj()->m_handle);
    if (gmk == nullptr) {
        return false;
    }
    if (gmk->getGmkType() != gmk::TUnk_E47640::TYPE) {
        return false;
    }
    return static_cast<gmk::TUnk_E47640*>(gmk)->m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1);
}

mm::mtl::RTTI TUnk_E3FD08::m_rtti("", &GfComProperty::m_rtti, nullptr);

}  // namespace gf
