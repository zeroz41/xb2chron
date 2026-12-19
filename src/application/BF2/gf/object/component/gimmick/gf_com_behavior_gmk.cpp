#include "gf/FileStaticVec3.h"
#include "classes/fw/IColiEventListener.h"
#include "classes/fw/ColiUserData.h"
#include "classes/fw/ColiObject.h"
#include "classes/gf/GfComCollider.h"
#include "classes/gf/GfComBehaviorGmk.h"
#include "classes/gf/GfMenuObjTargetInfo.h"
#include "classes/fw/ColiMoveObject.h"
#include "classes/fw/UpdatableObject.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gmk/AGmkBase.h"
#include "gf/MsgPcFieldGetAccessType.h"
#include "classes/gf/GfObj.h"
#include "gf/MsgPcGetLookPoint.h"
#include "gf/MsgPcFieldNotifyAction.h"
#include "gf/MsgPcFieldNotifySkillEvent.h"
#include "gf/MsgPcGetElvLift.h"
#include "gf/GfObjAcc.h"
#include "gf/GfPlayFactory.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfGameObj.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfFieldLod.h"
#include "classes/gf/GfObjSetupMapLodAnim.h"
#include "classes/gmk/GmkElevator.h"
#include "classes/gmk/GmkJump.h"
#include "classes/gmk/GmkWarp.h"
#include "classes/gmk/GmkRouteNavi.h"
#include "classes/gmk/GmkCollection.h"
#include "classes/gmk/GmkCamp.h"
#include "classes/gmk/GmkSalvage.h"
#include "classes/gf/GfObjSetupGimmick.h"
#include "classes/gf/GfDataBdat.h"
#include "gf/GfGameUtil.h"
#include "gf/GfMenuBdat.h"
#include "plugin/Bdat.h"
#include "classes/gf/GfComTransform.h"
#include "fw/UpdateInfo.h"
#include "math.h"

namespace gf {

// 1.0.0 had these two out of line; 3.0.1 has them only inlined into recieveMessage
inline void GfComBehaviorGmk::procMsgPcFieldGetAccessType(fw::MessageObject* sender, MsgPcFieldGetAccessType& msg) {
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(getObj()->m_handle);
    if (gmk == nullptr) {
        return;
    }
    switch (gmk->getGmkType()) {
    case 9:
    case 0x1C:
    case 0x3C:
        msg.m_type = 1;
        break;
    case 0x1F:
        msg.m_type = 5;
        msg.m_salvage = true;
        break;
    case 0x20:
        if (*gmk->m_createInfo.m_data == 2) {
            msg.m_type = 1;
        } else {
            msg.m_type = 5;
        }
        break;
    case 0x25:
        msg.m_type = 3;
        break;
    case 0x26:
        msg.m_type = 4;
        break;
    default:
        msg.m_type = 5;
        break;
    }
}

inline void GfComBehaviorGmk::procMsgPcGetLookPoint(fw::MessageObject* sender, MsgPcGetLookPoint& msg) {
    msg.m_point = m_frame->getWorldTransform().position;
    msg.m_found = true;
}

bool GfComBehaviorGmk::recieveMessage(fw::MessageObject* sender, fw::Message& msg) {
    switch (msg.m_id) {
    case MsgPcFieldNotifyAction::ID:
        procMsgPcFieldNotifyAction(sender, static_cast<MsgPcFieldNotifyAction&>(msg));
        return true;
    case MsgPcGetLookPoint::ID:
        procMsgPcGetLookPoint(sender, static_cast<MsgPcGetLookPoint&>(msg));
        return true;
    case MsgPcFieldGetAccessType::ID:
        procMsgPcFieldGetAccessType(sender, static_cast<MsgPcFieldGetAccessType&>(msg));
        return true;
    case MsgPcFieldNotifySkillEvent::ID:
        procMsgPcFieldNotifySkillEvent(sender, static_cast<MsgPcFieldNotifySkillEvent&>(msg));
        return true;
    case MsgPcGetElvLift::ID:
        procMsgPcGetElvLift(sender, static_cast<MsgPcGetElvLift&>(msg));
        return true;
    }
    return false;
}

void GfComBehaviorGmk::procMsgPcFieldNotifyAction(fw::MessageObject* sender, MsgPcFieldNotifyAction& msg) {
    if (msg.m_action != 0 || !(getObj()->m_attribute & 1)) {
        return;
    }
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(getObj()->m_handle);
    if (gmk == nullptr) {
        // only the calls of a stripped debug report are left
        GfObjAcc acc(getObj()->m_handle);
        acc.isDestroy();
        acc.testFlag(0xe);
        return;
    }
    bool access;
    switch (gmk->getGmkType()) {
    case 9:
    case 0x20:
    case 0x3c:
        access = GfPlayFactory::createFieldTbox(getObj()->m_handle);
        break;
    case 0x1c:
        access = GfPlayFactory::createCollect(getObj()->m_handle);
        break;
    case 0x1f:
        access = GfPlayFactory::createSalvage(getObj()->m_handle);
        break;
    case 0x21:
        access = GfPlayFactory::createMapGimmick(getObj()->m_handle);
        break;
    case 0x23:
        access = GfPlayFactory::createGrave(getObj()->m_handle);
        break;
    case 0x25:
        access = GfPlayFactory::createJump(getObj()->m_handle);
        break;
    case 0x26:
        access = GfPlayFactory::createWarp(getObj()->m_handle);
        break;
    case 0x29:
    case 0x2a:
        access = GfGameManager::isEnableFieldAccess();
        break;
    case 10:
    case 0x24:
    case 0x3a:
    case 0x3e:
        access = true;
        break;
    default:
        return;
    }
    if (access) {
        gmk->onPlayerAccessed(getObj()->m_handle);
    }
}

void GfComBehaviorGmk::procMsgPcFieldNotifySkillEvent(fw::MessageObject* sender, MsgPcFieldNotifySkillEvent& msg) {
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(getObj()->m_handle);
    if (gmk == nullptr) {
        return;
    }
    int event = msg.m_event;
    switch (gmk->getGmkType()) {
    case gmk::GmkJump::TYPE: {
        gmk::GmkJump* jump = static_cast<gmk::GmkJump*>(gmk);
        if (event == 0) {
            jump->reqDeadIcon();
            return;
        }
        jump->reqRecreateIcon();
        break;
    }
    case gmk::GmkWarp::TYPE: {
        gmk::GmkWarp* warp = static_cast<gmk::GmkWarp*>(gmk);
        if (event == 0) {
            warp->reqDeadIcon();
            return;
        }
        warp->reqRecreateIcon();
        break;
    }
    default:
        return;
    }
    createMenuObj();
}

void GfComBehaviorGmk::procMsgPcGetElvLift(fw::MessageObject* sender, MsgPcGetElvLift& msg) {
    msg.m_lifts.clear();
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(getObj()->m_handle);
    if (gmk == nullptr || gmk->getGmkType() != gmk::GmkElevator::TYPE) {
        return;
    }
    unsigned short liftLod = static_cast<const gmk::GmkElevator::BdatInfo*>(gmk->m_createInfo.m_bdatInfo)->m_liftLod;
    if (const GfFieldLod::BdatInfo* lodInfo = mm::mtl::PtrSingleton<GfFieldLod>::get()->findBdatInfo(liftLod)) {
        unsigned short lodId = lodInfo->m_lodId;
        GfGameObj::ObjList& list = *GfGameObj::getList(2);
        for (GfGameObj::ObjList::iterator it = list.begin(); it != list.end(); ++it) {
            GfObjSetupMapLodAnim* setup =
                mm::mtl::rttiCast<GfObjSetupMapLodAnim>(GfObjManager::getObjInfo(*it)->m_setup);
            if (setup->m_lodId != lodId) {
                continue;
            }
            if (msg.m_lifts.size() == msg.m_lifts.capacity()) {
                // only the call of a stripped debug report is left
                mm::mtl::PtrSingleton<GfFieldLod>::get()->findBdatInfo(liftLod);
            } else {
                GF_OBJ_HANDLE* lift = *it;
                msg.m_lifts.push_back(lift);
            }
        }
    }
    msg.m_isLiftSwitch = static_cast<gmk::GmkElevator*>(gmk)->isLiftSwitch(getObj()->m_handle);
}

GfComBehaviorGmk::GfComBehaviorGmk()
    : m_coliObject(nullptr), m_routeNavi(nullptr), m_menuContext(nullptr), m_bigObj(nullptr) {}

GfComBehaviorGmk::~GfComBehaviorGmk() {
    if (m_routeNavi != nullptr) {
        delete m_routeNavi;
        m_routeNavi = nullptr;
    }
}

void GfComBehaviorGmk::createMenuObj() {
    disposeMenuObj();
    GfObjSetupGimmick* setup =
        mm::mtl::rttiCast<GfObjSetupGimmick>(GfObjManager::getObjInfo(getObj()->m_handle)->m_setup);
    if (!setup->m_hasMenuObj) {
        return;
    }
    GfMenuObjTargetInfo::OpenOtherParam param;
    param.m_obj = getObj()->m_handle;
    param.m_nameBdat = GfDataBdat::getFP(BDAT_fld_gmkname);
    if (!GfGameUtil::getNameMsId(param.m_nameId, getObj()->m_handle)) {
        return;
    }
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(getObj()->m_handle);
    if (gmk == nullptr || !gmk->isValid()) {
        return;
    }
    unsigned char* fp = gmk->getBindedBdatFp();
    int row = gmk->m_createInfo.m_bdatId;
    switch (gmk->getGmkType()) {
    case gmk::GmkCollection::TYPE:
        param.m_symbol = true;
        param.m_shopId = 2;
        if (GfGameManager::isGameTypeIra()) {
            param.m_pointId = (unsigned short)static_cast<gmk::GmkCollection*>(gmk)->getCategoryName_fld_gmkname();
            if (param.m_pointId != 0) {
                param.m_pointBdat = GfDataBdat::getFP(BDAT_fld_gmkname);
                param.m_collect =
                    static_cast<const gmk::GmkCollection::BdatInfo*>(gmk->m_createInfo.m_bdatInfo)->m_collectionTable;
            }
        }
        break;
    case gmk::GmkSalvage::TYPE:
        param.m_symbol = true;
        param.m_shopId = 0;
        param.m_pointBdat = GfDataBdat::getFP(BDAT_fld_salvagepoint);
        param.m_pointId = (unsigned short)Bdat::getValCheck(fp, "SalvagePointName", row, 2);
        break;
    case 0x24:
        param.m_symbol = true;
        param.m_shopId = 1;
        break;
    case 0x3a:
        param.m_nameBdat = GfDataBdat::getFP(BDAT_fld_wavename);
        break;
    case gmk::GmkCamp::TYPE:
        param.m_symbol = true;
        param.m_shopId = 0;
        param.m_pointBdat = GfDataBdat::getFP(BDAT_fld_camppoint);
        param.m_pointId = (unsigned short)Bdat::getValCheck(fp, "CampPointName", row, 2);
        break;
    }
    int offsetId = GfGameUtil::getUiOffsetId(param.m_obj);
    param.m_offset.m_bone = nullptr;
    param.m_offset.m_offset = mm::Vec3::zero;
    GfMenuBdat::getMenuOffset(offsetId, param.m_offset);
    m_menuContext = GfMenuCallContext::create();
    GfMenuObjTargetInfo::openOther(m_menuContext, param);
}

void GfComBehaviorGmk::cleanup() {
    disposeMenuObj();
    m_frame = nullptr;
}

void GfComBehaviorGmk::disposeMenuObj() {
    if (m_menuContext != nullptr) {
        GfMenuObjTargetInfo::close(m_menuContext);
        if (m_menuContext != nullptr) {
            m_menuContext->release();
            m_menuContext = nullptr;
        }
    }
}

void GfComBehaviorGmk::update(const fw::UpdateInfo& info) {
    mm::Vec3 velocity;
    if (m_routeNavi == nullptr) {
        velocity = mm::Vec3(0.0f, 0.0f, 0.0f);
    } else {
        fw::ReferenceFrame* frame = m_owner->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)->getFrame().operator->();
        const mm::Vec3& pos = frame->getWorldTransform().position;
        gmk::GmkRouteNavi::UpdateInfo naviInfo;
        naviInfo.m_pos.x = pos.x;
        naviInfo.m_pos.y = pos.y;
        naviInfo.m_pos.z = pos.z;
        m_routeNavi->update(naviInfo);
        mm::Vec3 dir = m_routeNavi->m_targetPos - pos;
        dir.normalize();
        velocity = dir * 2.0f;
    }
    if (m_coliObject != nullptr) {
        m_coliObject->setDir(velocity * info.m_deltaTime);
        if (m_routeNavi != nullptr) {
            fw::UpdatableObject* owner = m_owner;
            // only the call is left of the turn toward the route: the rotation it gives is not stored
            atan2f(velocity.x, velocity.z);
            owner->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)->getFrame()->getWorldTransformForWrite();
        }
    }
    m_bigObj.update(info.m_deltaTime);
}

void GfComBehaviorGmk::setActivateCollison(bool activate) {
    if (fw::ColiMoveObject* coli = getColiObject()) {
        coli->setActivate(activate);
    }
}

fw::ColiMoveObject* GfComBehaviorGmk::getColiObject() const {
    const GfComCollider* collider = m_owner->getComponent<GfComCollider>(gf::GFCOM_SLOT_COLLIDER);
    if (collider != nullptr && !collider->m_coliObjects.empty()) {
        fw::ColiObject* coli = collider->m_coliObjects[0];
        if (coli != nullptr) {
            return coli->getRTTI()->isKindOf(&fw::ColiMoveObject::m_rtti) ? static_cast<fw::ColiMoveObject*>(coli)
                                                                         : nullptr;
        }
    }
    return nullptr;
}

mm::mtl::RTTI GfComBehaviorGmk::m_rtti("GfComBehaviorGmk", &GfComBehavior::m_rtti, nullptr);

}  // namespace gf
