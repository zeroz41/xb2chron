#include "classes/gf/unit_710054E1A0.h"
#include "classes/gmk/AGmkBase.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfDataBdat.h"
#include "fw/UpdateInfo.h"
#include "gf/GfBdatId.h"
#include "plugin/Bdat.h"
#include "gf/FileStaticVec3.h"  // Switch 2: these units construct its two constants

namespace gf {

GfFieldGmkDropitem::GfFieldGmkDropitem(const GfSetupParam& param)
    : m_isCreate(false), m_waitDone(false), m_rscId(-1), m_etherDropTime(0.0f), m_time(0.0f), m_step(nullptr),
      m_handle(reinterpret_cast<GF_OBJ_HANDLE*>(-1)), m_effect(0) {
    create(param);
}

GfFieldGmkDropitem::~GfFieldGmkDropitem() {}

bool GfFieldGmkDropitem::fn_710054E1F0() {
    if (m_waitDone && m_step == nullptr) {
        return true;
    }
    return false;
}

void GfFieldGmkDropitem::fn_710054E230(GEV gev, const MapjumpCallbackInfo&) {
    if (gev == 1) {
        end();
    }
}

void GfFieldGmkDropitem::fn_710054E2A0(GF_OBJ_HANDLE* handle) {
    end();
    m_waitDone = false;
    m_handle = handle;
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(handle);
    if (gmk == nullptr) {
        return;
    }
    // a Switch 2 gimmick kind no class of the tree names yet
    if (gmk->getGmkType() == gmk::GmkType(0x40)) {
        m_rscId = Bdat::getValCheckU16(gmk->getBindedBdatFp(), "RSC_ID", gmk->m_createInfo.m_bdatId);
    }
    Bdat::uVal time;
    time.ulong = Bdat::getValCheck(GfDataBdat::getFP(BDAT_RSC_MPlusGmkList), "etherDropTime", m_rscId, 8);
    m_etherDropTime = time.real;
    m_step = &GfFieldGmkDropitem::fn_710054E380;
}

void GfFieldGmkDropitem::fn_710054E510(const GfSetupParam& param) {
    new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfFieldGmkDropitem(param);
}

void GfFieldGmkDropitem::fn_710054E560() {
    GfFieldGmkDropitem* drop = get();
    drop->dispose();
    delete drop;
}

void GfFieldGmkDropitem::fn_710054E5E0(const fw::UpdateInfo& info) {
    GfFieldGmkDropitem* drop = get();
    if (drop != nullptr && drop->m_isCreate) {
        drop->update(info.m_deltaTime);
    }
}

void GfFieldGmkDropitem::fn_710054E630(float dt) {
    if (gmk::getBindedGmkInst(m_handle) == nullptr) {
        end();
        return;
    }
    m_time += dt;
    if (m_time < m_etherDropTime) {
        return;
    }
    m_waitDone = true;
    m_step = &GfFieldGmkDropitem::fn_710054E6E0;
}

}  // namespace gf
