#include "classes/event/ModelObj.h"
#include "classes/event/ScheManager.h"
#include "classes/event/CharaUtil.h"
#include "classes/event/CharaTarUtil.h"
#include "classes/event/AlphaManager.h"
#include "classes/event/CharaDysUpdater.h"
#include "classes/event/CharaIKUpdater.h"
#include "classes/event/PosAxis.h"
#include "classes/event/RotAxis.h"
#include "classes/event/TarAxis.h"
#include "classes/event/AttachActorCS.h"
#include "classes/event/ScriptUtil.h"
#include "classes/event/CharaPlayTalk.h"
#include "gf/GfDataBlade.h"
#include "gf/GfDataDriver.h"
#include "mm/Mat44.h"
#include "classes/event/FrameManager.h"
#include "classes/fw/CameraManager.h"
#include "classes/event/CamManager.h"
#include "classes/event/DebugManager.h"
#include "classes/gf/GfAssetSetup.h"
#include "classes/gf/GfInitParam.h"
#include "classes/gf/GfInitParamEventObj.h"
#include "classes/gf/GfInitParamDriver.h"
#include "classes/gf/GfInitParamBlade.h"
#include "classes/gf/GfInitParamEnemy.h"
#include "classes/gf/GfInitParamWeapon.h"
#include "classes/event/IBouCallback.h"
#include "classes/event/IManiCallback.h"
#include "classes/event/EffectObj.h"
#include "classes/event/CamObj.h"
#include "classes/event/ObjectChara.h"
#include "classes/event/DataManager.h"
#include "classes/event/ObjectEffect.h"
#include "classes/event/ObjectCamera.h"
#include "classes/event/ObjectUtil.h"
#include "classes/ml/DevGraph.h"
#include <math.h>
#include "classes/event/CamFree.h"
#include "classes/event/VolumeManager.h"
#include "classes/event/VolumePlayer.h"
#include "classes/event/VoicePlayer.h"
#include "classes/event/VoiceMaker.h"
#include "classes/event/VoiceOneShoter.h"
#include "classes/event/VoiceManager.h"
#include "fw/LangUtil.h"
#include "classes/event/CsSndManager.h"
#include "classes/fw/SoundManager.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "classes/event/AgelogManager.h"
#include "classes/event/DebugManager.h"
#include "classes/event/Manager.h"
#include "classes/event/UIManager.h"
#include "classes/event/CharaSetRot.h"
#include "classes/event/CmdVariable.h"
#include "classes/event/CharaSetPos.h"
#include "classes/event/CharaStopAction.h"
#include "classes/gf/GfComEvtAnim.h"
#include "classes/gf/GfComPropertyEvent.h"
#include "classes/gf/GfComTransform.h"
#include "classes/gf/GfObj.h"
#include "gf/MsgGameLipAction.h"
#include "gf/MsgGameTalkAction.h"
#include "gf/MsgFxFootPrintEv.h"
#include "gf/MsgUnk_1000057.h"
#include "plugin/Bdat.h"
#include "classes/event/CmdItem.h"
#include "classes/event/CmdQueue.h"
#include "classes/event/CharaEffectPlayer.h"
#include "classes/event/CharaTarPlayer.h"
#include "classes/event/CharaTarPlayerMot.h"
#include "classes/event/CharaWeightItem.h"
#include "classes/event/CharaFacialUtil.h"
#include "classes/event/CharaObj.h"
#include "string.h"
#include "classes/RchaEff.h"
#include "classes/RchaChrEff.h"
#include "classes/RchaCamEff.h"
#include "classes/RchaCam.h"
#include "classes/event/EffectEvaPlayer.h"
#include "classes/event/EffectPlayEva.h"
#include "classes/event/EffectManager.h"
#include "classes/event/ResManager.h"
#include "classes/event/MotstmManager.h"
#include "classes/event/Extend.h"
#include "classes/event/CharaEvaPlayerEff.h"
#include "classes/event/Curve.h"
#include "classes/event/CharaWpnAsm.h"
#include "classes/event/CharaEvaPlayer.h"
#include "classes/gf/GfEvtModel.h"
#include "classes/ml/DrStmReadCheck.h"
#include "classes/event/CamEvaPlayer.h"
#include "classes/event/CamEvaPlayerEff.h"
#include "classes/event/EffectCtrl.h"
#include "classes/event/IBouCallback.h"
#include "classes/event/IManiCallback.h"
#include "classes/event/CmdItem.h"
#include "classes/event/CmdQueue.h"
#include "classes/event/CharaObj.h"
#include "classes/event/Object.h"
#include "classes/event/ObjectChara.h"
#include "classes/event/ObjectCamera.h"
#include "classes/event/ObjectEffect.h"
#include "classes/event/ObjectList.h"
#include "classes/event/ObjectManager.h"
#include "classes/event/MemoryManager.h"
#include "classes/gf/GfGameEvent.h"
#include "classes/event/LightManager.h"
#include "classes/event/CmdVariable.h"
#include "classes/event/ICmd/Param.h"
#include "classes/gf/GfEvent.h"
#include "classes/gf/GfGameParty.h"
#include "classes/gf/GfReqManager.h"
#include "gf/GfReqCommand.h"
#include "gf/GfReqParam.h"
#include "gf/GfObjUtil.h"
#include "classes/gf/GfComModel.h"
#include "classes/fw/ModelObject.h"
#include "ml/ScnObjAccResMdlInfo.h"
#include "ml/ScnObjAccStmReadObj.h"
#include "ml/DrStmReadObj.h"
#include "classes/gf/GfComProperty.h"
#include "classes/gf/GfComEffectCaster.h"
#include "ml/ScnObjAccVolumeFade.h"
#include "classes/fw/EffectManager.h"
#include "effect/SendParam.h"
#include "mm/Math.h"
#include "classes/event/RandPlayer/Warp.h"
#include "classes/event/RandPlayer/Wait.h"
#include "classes/event/RandUtil.h"
#include "classes/event/RandCalc.h"
#include "classes/event/CharaStopHead.h"
#include "classes/event/StmPackMemory.h"
#include "classes/event/StmPackData.h"
#include "classes/event/StmPackHeader.h"
#include "classes/fw/RenderResource.h"
#include "ml/EventFileTh.h"
#include "classes/event/SeqManager/start.h"
#include "classes/event/SeqManager/end.h"
#include "classes/event/SeqManager/end_fadein.h"
#include "classes/event/SeqManager/start_streaming1.h"
#include "classes/event/SeqManager/start_capture_wait.h"
#include "classes/event/SeqManager/start_notice.h"
#include "classes/event/SeqManager/end_notice.h"
#include "classes/event/SeqManager/play_start.h"
#include "classes/gf/SCOM_SCRIPT.h"
#include "classes/gf/GfScriptManager.h"
#include "gf/FileStaticVec3.h"
#include "mm/mtl/FixStr.h"
#include "mm/Vec2.h"
#include "mm/Col4.h"
#include "classes/event/ParamVariable.h"
#include "classes/event/Param.h"
#include "classes/event/CharaSetTar.h"
#include "classes/event/CharaWinkPlayer.h"
#include "classes/event/CharaWeightPlayer.h"
#include "classes/event/EffectPlayEff.h"
#include "classes/gf/GfMovieManager.h"
#include "ml/MTRand.h"
#include "classes/event/ShakeManager.h"
#include "classes/event/TodoManager.h"
#include "classes/event/ObjectPartyList.h"
#include "classes/event/BouManager.h"
#include "gf/GfObjAcc.h"
#include "classes/event/FrameInfo.h"
#include "classes/event/LipsyncRes.h"
#include "classes/event/MstxtRes.h"
#include "classes/event/EffectRes.h"
#include "classes/fw/EffectPack.h"
#include "classes/fw/BdatManager.h"
#include "classes/gf/GfMenuObjEventSubtitle.h"
#include "event/AgelogUtil.h"
#include "classes/event/AgelogManager.h"
#include "ml/DateName.h"
#include "classes/event/AttachActorGf.h"
#include "classes/gf/GfGameManager.h"
#include "classes/event/SeqManager.h"
#include "classes/event/BlurManager.h"
#include "classes/event/BouRect.h"
#include "classes/event/CamField.h"
#include "classes/event/CamFree.h"
#include "fw/FwDebug.h"
#include "classes/ml/EventView.h"
#include "classes/ml/DevKeyboard.h"
#include "classes/gf/GfPause.h"
#include "classes/ml/Scn.h"
#include "ml/ScnCamUtil.h"
#include "classes/ml/WinView.h"
#include "classes/event/CharaMount.h"
#include "classes/event/CharaPlayAction.h"
#include "classes/event/CharaPlayActionAuto.h"
#include "classes/event/CharaPlayTalkAuto.h"
#include "classes/event/CharaTurnRot.h"
#include "classes/event/CmdVariable.h"
#include "classes/event/CopydataManager.h"
#include "classes/event/FormManager.h"
#include "fw/ColiCheck.h"
#include "gf/GfGameUtil.h"
#include "classes/event/MercenariesManager.h"
#include "classes/event/ObjectCamera.h"
#include "classes/event/ObjectEffect.h"
#include "classes/event/ObjectTree.h"
#include "classes/event/ParamVariable.h"
#include "classes/event/ScriptCharaMotion.h"
#include "classes/event/ScriptCharaMotionABC.h"
#include "classes/event/SkipManager.h"
#include "classes/event/CharaManager.h"

#include "classes/event/EvtxtManager.h"
#include "classes/event/LipsyncManager.h"
#include "csvb/CsvbData.h"
#include "classes/event/MdlstmManager.h"
#include "classes/event/MstxtManager.h"
#include "classes/event/OffscrManager.h"
#include "ml/ScnRenderDrSysParmAcc.h"
#include "ml/ScnRenderDrViewCtrl.h"
#include "ml/MlMem.h"
#include "classes/event/ModelUtil.h"
#include "classes/gf/EffectCaster.h"
#include "classes/gf/EffectMountSetupEv.h"
#include "classes/event/AttachUtil.h"

namespace event {

CmdVariable::~CmdVariable() {}

CmdVariable::CmdVariable() : m_type(0) {
    m_value.intValue = 0;
}

CmdParam::CmdParam() {}

ParamVariable::ParamVariable() : m_type(0) {
    m_value.intValue = 0;
}

ParamVariable::~ParamVariable() {}

Param::Param() {}

void AttachUtil::setMount(bool on, gf::GF_OBJ_HANDLE* handle, unsigned int id, const char* name, const mm::Vec3& pos,
                          bool flag, EVT_attachtype type) {
    if (handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    gf::GfComEffectCaster* caster = gf::GfObjUtil::getObj(handle)->getComponent<gf::GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER);
    if (on) {
        gf::EffectMountSetupEv setup;
        setup.m_id = id;
        setup.m_boneName = name;
        setup.m_onBoneFrame = flag;
        setup.m_pos = pos;
        setup.m_worldOffset = false;
        setup.m_posOnly2 = type == 1;
        caster->addMountEffectEv(setup);
    } else {
        caster->removeMountEffectEv(id);
    }
}

AttachActorCS::AttachActorCS(const char* name)
    : AttachActorBase(name), m_handle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), m_casters(), m_mounts() {}

AttachActorCS::~AttachActorCS() {
    while (m_casters.size() != 0) {
        setEffectCaster(false, **m_casters.begin());
    }
    while (m_mounts.size() != 0) {
        setEffectMount(false, (*m_mounts.begin())->m_handle, "", mm::Vec3::zero, false, static_cast<EVT_attachtype>(0));
    }
}

void AttachActorCS::setActor(gf::GF_OBJ_HANDLE* handle) {
    for (unsigned long i = 0; i < m_casters.size(); ++i) {
        unsigned int effect = *m_casters[i];
        if (m_handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setParam(effect, nullptr, 1.0f);
        }
    }
    for (unsigned long i = 0; i < m_mounts.size(); ++i) {
        AttachUtil::setMount(false, m_handle, m_mounts[i]->m_handle, m_mounts[i]->m_name.m_str, m_mounts[i]->m_pos,
                             m_mounts[i]->m_flag, m_mounts[i]->m_type);
    }
    m_actor = handle;
    m_handle = handle;
    for (unsigned long i = 0; i < m_casters.size(); ++i) {
        unsigned int effect = *m_casters[i];
        if (m_handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            gf::EffectCaster* caster =
                gf::GfObjUtil::getObj(m_handle)->findComponent<gf::GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER)->m_caster;
            mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setParam(effect, caster, 1.0f);
        }
    }
    for (unsigned long i = 0; i < m_mounts.size(); ++i) {
        AttachUtil::setMount(true, m_handle, m_mounts[i]->m_handle, m_mounts[i]->m_name.m_str, m_mounts[i]->m_pos,
                             m_mounts[i]->m_flag, m_mounts[i]->m_type);
    }
}

void AttachActorCS::setEffectCaster(bool on, unsigned int effect) {
    if (on) {
        if (m_casters.size() < m_casters.capacity()) {
            unsigned int* entry =
                new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) unsigned int(effect);
            if (m_handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
                gf::EffectCaster* caster =
                    gf::GfObjUtil::getObj(m_handle)->findComponent<gf::GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER)->m_caster;
                mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setParam(effect, caster, 1.0f);
            }
            m_casters.push_back(entry);
        }
    } else {
        for (mm::mtl::FixedVector<unsigned int*, 128>::iterator it = m_casters.begin(); it != m_casters.end(); ++it) {
            unsigned int* entry = *it;
            if (*entry == effect) {
                m_casters.erase(it);
                if (m_handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
                    mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setParam(effect, nullptr, 1.0f);
                }
                delete entry;
                return;
            }
        }
    }
}

void AttachActorCS::setEffectMount(bool on, unsigned int id, const char* name, const mm::Vec3& pos, bool flag,
                                   EVT_attachtype type) {
    if (on) {
        if (m_mounts.size() < m_mounts.capacity()) {
            Mount* mount = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
                Mount(id, name, pos, flag, type);
            AttachUtil::setMount(true, m_handle, id, name, pos, flag, type);
            m_mounts.push_back(mount);
        }
    } else {
        for (mm::mtl::FixedVector<Mount*, 128>::iterator it = m_mounts.begin(); it != m_mounts.end(); ++it) {
            Mount* mount = *it;
            if (mount->m_handle == id) {
                m_mounts.erase(it);
                AttachUtil::setMount(false, m_handle, id, name, pos, flag, type);
                delete mount;
                return;
            }
        }
    }
}

bool AttachActorCS::getMtpMat(mm::Mat44& mat, const char*) const {
    mat = mm::Mat44::identity;
    return false;
}

AttachActorGf::AttachActorGf(const char* name, gf::GF_OBJ_HANDLE* handle) : AttachActorBase(name, handle), m_handle(handle) {}

AttachActorGf::~AttachActorGf() {}

void AttachActorGf::setEffectCaster(bool on, unsigned int effect) {
    if (on) {
        if (m_handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            return;
        }
        gf::EffectCaster* caster =
            gf::GfObjUtil::getObj(m_handle)->findComponent<gf::GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER)->m_caster;
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setParam(effect, caster, 1.0f);
    } else {
        if (m_handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            return;
        }
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setParam(effect, nullptr, 1.0f);
    }
}

void AttachActorGf::setEffectMount(bool on, unsigned int id, const char* name, const mm::Vec3& pos, bool flag,
                                   EVT_attachtype type) {
    if (on) {
        AttachUtil::setMount(true, m_handle, id, name, pos, flag, type);
    } else {
        if (m_handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            return;
        }
        gf::GfObjUtil::getObj(m_handle)->getComponent<gf::GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER)->removeMountEffectEv(id);
    }
}

bool AttachActorGf::getMtpMat(mm::Mat44& mat, const char*) const {
    mat = mm::Mat44::identity;
    return false;
}

}  // namespace event

#include "classes/anm/Pose.h"
#include "classes/anm/Skeleton.h"
#include "fw/FwDebug.h"
#include "fw/TransformUtil.h"

namespace event {

void AttachActorBase::render() {
    const ml::ScnObjCam* cam = Manager::get()->m_scn->getCam(-1);
    gf::GfObj* obj = gf::GfObjUtil::getObj(m_actor);
    if (obj == nullptr) {
        return;
    }
    gf::GfComTransform* transform = obj->getComponent<gf::GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    gf::GfComModel* model = obj->getComponent<gf::GfComModel>(gf::GFCOM_SLOT_MODEL);
    if (transform == nullptr && model == nullptr) {
        return;
    }
    const anm::Skeleton* skeleton = model->m_skeleton;
    anm::Pose* pose = model->m_pose;
    if (skeleton == nullptr && pose == nullptr) {
        return;
    }
    unsigned int count = skeleton->m_bones.size();
    for (unsigned int i = 0; i < count; i++) {
        mm::Mat44 mat;
        const char* name = skeleton->getBone(i).m_name;
        fw::Transform world;
        fw::TransformUtil::mul(transform->m_frame->getSyncedWorldTransform(), pose->getBoneModelSpace(i), 1.0f,
                               &world);
        const mm::Quat& q = world.rotation;
        const float x2 = q.x + q.x;
        const float y2 = q.y + q.y;
        const float z2 = q.z + q.z;
        const float xx = q.x * x2;
        const float xy = q.x * y2;
        const float xz = q.x * z2;
        const float yy = q.y * y2;
        const float yz = q.y * z2;
        const float zz = q.z * z2;
        const float wx = q.w * x2;
        const float wy = q.w * y2;
        const float wz = q.w * z2;
        mat.m[0][0] = 1.0f - (yy + zz);
        mat.m[0][1] = xy + wz;
        mat.m[0][2] = xz - wy;
        mat.m[1][0] = xy - wz;
        mat.m[1][1] = 1.0f - (xx + zz);
        mat.m[1][2] = yz + wx;
        mat.m[2][0] = xz + wy;
        mat.m[2][1] = yz - wx;
        mat.m[2][2] = 1.0f - (xx + yy);
        mat.m[0][3] = 0.0f;
        mat.m[1][3] = 0.0f;
        mat.m[2][3] = 0.0f;
        mat.m[3][0] = 0.0f;
        mat.m[3][1] = 0.0f;
        mat.m[3][2] = 0.0f;
        mat.m[3][3] = 1.0f;
        const mm::Vec3 pos = world.position;
        mat.m[3][0] = pos.x;
        mat.m[3][1] = pos.y;
        mat.m[3][2] = pos.z;
        mm::Vec3 screen;
        if (ml::ScnCamUtil::getScreenPos(screen, cam, mat.getTrans())) {
            fw::debug::drawAxis(mat, 0.1f);
            fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
            fw::debug::drawFont(screen.x, screen.y, name);
        }
    }
}

const char* AttachActorBase::getName() const {
    return m_name.m_str;
}

bool AttachActorBase::getMat(mm::Mat44& mat) const {
    mat = m_mat;
    return true;
}

bool AttachActorBase::getMtpMatGlobal(mm::Mat44& mat, const char* name) const {
    mm::Mat44 m;
    if (!getMtpMat(m, name)) {
        mat = m_mat;
        return false;
    }
    mat.mulCopy(m, m_mat);
    return true;
}

bool AttachActorBase::hasMtp(const char* name) const {
    mm::Mat44 mat;
    return getMtpMat(mat, name);
}

bool AttachActorBase::getEfpMatGlobal(mm::Mat44& mat, const char* name) const {
    mm::Mat44 m;
    if (!getEfpMat(m, name)) {
        mat = m_mat;
        return false;
    }
    mat.mulCopy(m, m_mat);
    return true;
}

bool AttachActorBase::hasEfp(const char* name) const {
    mm::Mat44 mat;
    return getEfpMat(mat, name);
}

bool AttachActorBase::getBoneMatGlobal(mm::Mat44& mat, const char* name) const {
    mm::Mat44 m;
    if (!getBoneMat(m, name)) {
        mat = m_mat;
        return false;
    }
    mat.mulCopy(m, m_mat);
    return true;
}

bool AttachActorBase::hasBone(const char* name) const {
    mm::Mat44 mat;
    return getBoneMat(mat, name);
}

CamFree::CamFree(bool focal)
    : CamBase(focal), m_flags(0), m_reserved0(0), m_reserved1(0), m_input(0), m_dragMode(0), m_speed(5.0f) {}

CamFree::~CamFree() {
    if (m_flags & 1) {
        mm::mtl::PtrSingleton<Manager>::sys()->m_scn->getView(-1)->detachWorkEvent(this);
    }
}

void CamFree::update(const event::FrameInfo&) {}

bool CamFree::OnMouseButtonDown(ml::EventView* view) {
    if (view->pad_28 & 1) {
        m_input |= 8;
    } else {
        m_input &= ~8u;
    }
    if (view->m_buttons & 4) {
        m_input |= 1;
    }
    if (view->m_buttons & 2) {
        m_input |= 2;
    }
    if (view->m_buttons & 1) {
        m_input |= 4;
    }
    m_dragMode = 0;
    if (!(m_input & 8)) {
        return false;
    }
    if (m_input & 1) {
        m_dragMode = 1;
    } else if (m_input & 2) {
        m_dragMode = 2;
    } else if (m_input & 4) {
        m_dragMode = 3;
    } else {
        return false;
    }
    return true;
}

bool CamFree::OnMouseButtonUp(ml::EventView* view) {
    if (view->m_buttons & 4) {
        m_input &= ~1u;
    }
    if (view->m_buttons & 2) {
        m_input &= ~2u;
    }
    if (view->m_buttons & 1) {
        m_input &= ~4u;
    }
    m_dragMode = 0;
    if (!(m_input & 8)) {
        return false;
    }
    if (m_input & 1) {
        m_dragMode = 1;
    } else if (m_input & 2) {
        m_dragMode = 2;
    } else if (m_input & 4) {
        m_dragMode = 3;
    } else {
        return false;
    }
    return true;
}

bool CamFree::OnKeyUp(ml::EventView* view) {
    if (!(view->pad_28 & 1)) {
        return false;
    }
    m_input &= ~8u;
    m_dragMode = 0.0f;
    return true;
}

void CamFree::ctrlTrack(const mm::Pnt<int>& pnt) {
    float speed = m_speed * 0.2f;
    if (speed > 1.0f) {
        speed *= 20.0f;
    }
    mm::Vec3 move;
    getScreenMove2TargetMove(move, pnt);
    mm::Vec3 d = move * speed;
    m_pos = m_pos + d;
    m_tar = m_tar + d;
}

bool CamFree::OnKeyDown(ml::EventView* view) {
    if (view->pad_28 & 1) {
        m_input |= 8;
    }
    if (view->pad_2c & 1) {
        switch (view->pad_33) {
        case 0x25: {
            float fov = m_focalLength - 0.5f;
            if (fov < 5.0f) {
                fov = 5.0f;
            } else if (fov > 120.0f) {
                fov = 120.0f;
            }
            m_focalLength = fov;
            break;
        }
        case 0x26:
            ctrlDolly(mm::Pnt<int>(0, 8));
            break;
        case 0x27: {
            float fov = m_focalLength + 0.5f;
            if (fov < 5.0f) {
                fov = 5.0f;
            } else if (fov > 120.0f) {
                fov = 120.0f;
            }
            m_focalLength = fov;
            break;
        }
        case 0x28:
            ctrlDolly(mm::Pnt<int>(0, -8));
            break;
        case 0x81:
            m_roll += -0.017453292f;
            break;
        case 0x82:
            ctrlTrack(mm::Pnt<int>(0, -8));
            break;
        case 0x83:
            m_roll += 0.017453292f;
            break;
        case 0x84:
            ctrlTrack(mm::Pnt<int>(8, 0));
            break;
        case 0x86:
            ctrlTrack(mm::Pnt<int>(-8, 0));
            break;
        case 0x88:
            ctrlTrack(mm::Pnt<int>(0, 8));
            break;
        }
    }
    return false;
}

void CamBase::update(const event::FrameInfo&) {}

CamField::CamField(bool focal) : CamBase(focal) {}

void CamField::update(const event::FrameInfo&) {}

void CharaWalkPos::term() {
    if (m_state == 4 || m_state == 2) {
        if (gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle)) {
            gf::GfComPropertyEvent* prop = obj->getComponent<gf::GfComPropertyEvent>(gf::GFCOM_SLOT_PROPERTY);
            if (gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM)) {
                anim->setState("S_idle");
            }
            if (m_state == 2) {
                gf::GfGameUtil::disposeTurnEnd(m_handle);
            }
            m_dys->resetMovement(0);
            if (m_gravity == 0) {
                CharaUtil::setGravity(m_handle, true);
            }
            if (gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM)) {
                anim->setVariable("V_speed", 0.0f);
            }
            if (prop != nullptr) {
                prop->setMoveSpeed(0.0f);
            }
            m_ik->setFootIK(true, CharaIKUpdater::FOOT_TYPE(1));
        }
    }
    m_state = 0;
}

void CharaTurnRot::init() {}

void CharaTurnRot::term() {
    if (m_flags & 1) {
        if (gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle)) {
            if (gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM)) {
                anim->execCmd("C_idle");
            }
            gf::GfGameUtil::disposeTurnEnd(m_handle);
            m_dys->resetMovement(0);
        }
        m_flags &= ~1;
    }
    if (!(m_flags & 2)) {
        gf::GfGameUtil::fn_71003436E0(m_handle, false, false);
    }
    m_flags &= ~2;
}

int CharaLinerPos::update(const ICmd::Param& param) {
    if (m_ik == nullptr || m_dys == nullptr) {
        return 2;
    }
    CharaObj* chara = static_cast<CharaObj*>(param.m_param.val(0).getUserdata());
    float step = chara->m_frameInfo.m_step;
    if (param.m_frame == 0) {
        mm::Vec3 pos(param.m_param.val(1).getF32(), param.m_param.val(2).getF32(), param.m_param.val(3).getF32());
        m_anm.clear();
        m_anm.append(0.0f, chara->m_pos, static_cast<CV_TYPE>(0));
        m_anm.append(param.m_param.val(4).getF32(), pos, static_cast<CV_TYPE>(param.m_param.val(5).getS32()));
        if (m_gravity == 0) {
            CharaUtil::setGravity(chara->m_gfHandle, false);
        }
        m_ik->setFootIK(false, static_cast<CharaIKUpdater::FOOT_TYPE>(0));
        m_dys->resetMovement(0);
    }
    m_anm.update(step);
    chara->setPos(m_anm.m_value);
    if (m_anm.isPlaying()) {
        return 2;
    }
    m_anm.clear();
    return 1;
}

int CharaLinerRot::update(const ICmd::Param& param) {
    if (m_dys == nullptr) {
        return 2;
    }
    CharaObj* chara = static_cast<CharaObj*>(param.m_param.val(0).getUserdata());
    float step = chara->m_frameInfo.m_step;
    if (param.m_frame == 0) {
        mm::Vec3 from = chara->m_rot;
        mm::Vec3 rot(param.m_param.val(1).getF32(), param.m_param.val(2).getF32(), param.m_param.val(3).getF32());
        m_anm.clear();
        m_anm.append(0.0f, from, static_cast<CV_TYPE>(0));
        m_anm.append(param.m_param.val(4).getF32(), rot, static_cast<CV_TYPE>(param.m_param.val(5).getS32()));
        m_dys->resetMovement(0);
    }
    m_anm.update(step);
    chara->setRot(m_anm.m_value);
    if (m_anm.isPlaying()) {
        return 2;
    }
    m_anm.clear();
    return 1;
}

CharaPlayActionAuto::~CharaPlayActionAuto() {
    gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle);
    if (obj != nullptr && (m_flags & 4)) {
        if (!(m_flags & 1)) {
            const char* cmd = reinterpret_cast<const char*>(Bdat::getValCheck(Bdat::getFP("EVT_acttype"), "cmd2", 1, 7));
            const char* stat = reinterpret_cast<const char*>(Bdat::getValCheck(Bdat::getFP("EVT_acttype"), "stat2", 1, 7));
            gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM);
            if (anim != nullptr) {
                anim->execCmd(cmd);
                if (strcmp(anim->getStateName() ? anim->getStateName() : "", stat) != 0) {
                    anim->setState(stat);
                }
            }
        } else {
            gf::MsgGameTalkAction msg;
            msg.m_action = 2;
            msg.m_setState = false;
            msg.m_result = false;
            static_cast<fw::MessageObject*>(obj)->recieveMessage(obj, msg);
        }
    }
}

void CharaPlayActionAuto::init() {}

int CharaPlayActionAuto::update(const ICmd::Param& param) {
    gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle);
    if (obj != nullptr) {
        float step = static_cast<CharaObj*>(param.m_param.val(0).getUserdata())->m_frameInfo.m_cmdStep;
        if (param.m_frame <= 0) {
            m_time = param.m_param.val(1).getF32();
            m_flags |= 2;
        }
        if (!(m_flags & 4) && !CharaUtil::isActionBusy(obj) &&
            !mm::mtl::Singleton<ScheManager>::getPtr()->isTurnBusy(m_handle)) {
            play(obj);
            m_flags |= 4;
        }
        m_time -= step;
        if (!(m_time < 0.0f)) {
            return 0;
        }
        idle();
    }
    return 1;
}

void CharaPlayActionAuto::term() {}

void CharaPlayAction::stanby(int id, float time, bool blendIn, bool wait) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkip()) {
        blendIn = false;
    }
    Bdat::getValCheck(Bdat::getFP("EVT_acttype"), "cmd0", id, 7);
    Bdat::getValCheck(Bdat::getFP("EVT_acttype"), "stat0", id, 7);
    Bdat::getValCheck(Bdat::getFP("EVT_acttype"), "stat1", id, 7);
    const char* name = reinterpret_cast<const char*>(Bdat::getValCheck(Bdat::getFP("EVT_acttype"), "name", id, 7));
    m_name = name;
    m_id = id;
    m_time = time;
    if (time <= 0.0f) {
        m_flags |= 0x20;
    } else {
        m_flags &= ~0x20;
    }
    if (blendIn) {
        m_flags |= 8;
    } else {
        m_flags &= ~8;
    }
    if (wait) {
        m_flags |= 0x10;
    } else {
        m_flags &= ~0x10;
    }
    m_flags |= 4;
}

void CharaPlayAction::init() {}

int CharaPlayAction::update(const ICmd::Param& param) {
    gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle);
    if (obj == nullptr) {
        return 1;
    }
    float step = static_cast<CharaObj*>(param.m_param.val(0).getUserdata())->m_frameInfo.m_frameStep;
    if (param.m_frame <= 0) {
        stanby(param.m_param.val(1).getS32(), param.m_param.val(2).getF32(), param.m_param.val(3).getBool(),
               param.m_param.val(4).getBool());
    }
    if (!(m_flags & 0xc0) && !CharaUtil::isActionBusy(obj)) {
        play(obj);
    }
    if (!(m_flags & 0x20)) {
        m_time -= step;
        if (m_time < 0.0f) {
            idle();
            return 1;
        }
    }
    if (!(m_flags & 0x40)) {
        return 0;
    }
    auto getAct = [](int id, const char* name) {
        return reinterpret_cast<const char*>(Bdat::getValCheck(Bdat::getFP("EVT_acttype"), name, id, 7));
    };
    if (!CharaUtil::checkStat(obj, getAct(m_id, "stat2"), getAct(m_id, "statI"))) {
        return 0;
    }
    if (gf::GfObjUtil::getObj(m_handle) != nullptr && (m_flags & 0x40)) {
        m_id = 0;
        m_time = -1.0f;
        m_name = "";
    }
    m_flags &= ~0xc4;
    return 1;
}

void CharaPlayAction::term() {
    if (m_flags & 2) {
        m_flags &= ~2;
    } else {
        idle();
    }
}

CharaPlayMotion::CharaPlayMotion()
    : m_flags(0), m_time(0.0f), pad_3c(0), pad_40(0), m_handle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)),
      m_ik(nullptr), m_dys(nullptr), m_data(nullptr), pad_30(), m_name(nullptr) {}

void CharaPlayMotion::play(gf::GfObj* obj, void* data, unsigned long size, float frame) {
    if (m_flags & 1) {
        if (gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM)) {
            anim->play(data, size, frame / 30.0f);
        }
        m_dys->resetDynamics(0);
        m_flags |= 4;
    }
}

void CharaPlayMotion::stop(gf::GfObj* obj) {
    if (m_flags & 4) {
        if (gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM)) {
            anim->stop();
            anim->setSpeed(1.0f, static_cast<gf::AnimLayer>(0));
            if (gf::GfComModel* model = obj->getComponent<gf::GfComModel>(gf::GFCOM_SLOT_MODEL)) {
                model->fn_71005C75E0(true, true);
                model->fn_71005C7660(true, true);
            }
        }
        m_dys->resetDynamics(0);
        m_flags &= ~4;
    }
}

void CharaPlayMotion::term() {
    if (m_flags & 2) {
        if (gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle)) {
            stop(obj);
        }
        m_ik->setFootIK(true, static_cast<CharaIKUpdater::FOOT_TYPE>(2));
        if (mm::mtl::Singleton<CharaManager>::getPtr()->isStreamMode() && m_data != nullptr) {
            mm::mtl::Singleton<MotstmManager>::getPtr()->free(m_data);
        }
        m_data = nullptr;
        m_flags &= ~2;
    }
}

CharaPlayMotionABC::CharaPlayMotionABC()
    : m_flags(0), m_handle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), m_ik(nullptr), m_dys(nullptr), m_phase(0),
      m_time(0.0f), m_lastTime(0.0f), m_weightSlots(), m_names(), m_speedScale(0.0f), m_speed(0.0f), m_blendIndex(0),
      m_blendRate(0.0f), m_weights(), m_fromWeights() {}

// inline on Switch 2: term (0x71000EF5D0) carries its body and no copy of its own is left
inline void CharaPlayMotionABC::stopMotion(gf::GfObj* obj) {
    if (gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM)) {
        anim->stopMulti();
        anim->setSpeed(1.0f, static_cast<gf::AnimLayer>(0));
    }
    m_dys->resetDynamics(0);
}

void CharaPlayMotionABC::updateBlend(gf::GfObj* obj, float weight0, float weight1, float weight2) {
    gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM);
    if (m_blendIndex == 1) {
        m_blendRate += (weight1 >= 0.0f ? 1.0f / fmaxf(weight1, 1.0f) : 1.0f);
        if (m_blendRate > 1.0f) {
            m_blendRate = 1.0f;
        }
    } else if (m_blendIndex == 2) {
        m_blendRate += (weight2 >= 0.0f ? 1.0f / fmaxf(weight2, 1.0f) : 0.1f);
        if (m_blendRate > 1.0f) {
            m_blendRate = 1.0f;
        }
    } else if (m_blendIndex == 0) {
        m_blendRate = 1.0f;
    }
    m_weights[0] = 0.0f;
    m_weights[1] = 0.0f;
    m_weights[2] = 0.0f;
    m_weights[m_blendIndex] = m_blendRate;
    float invRate = 1.0f - m_blendRate;
    if (invRate > 0.0f) {
        for (int i = 0; i < 3; ++i) {
            m_weights[i] += invRate * m_fromWeights[i];
        }
    }
    float weights[3];
    if (m_weightSlots[0] >= 0) {
        weights[m_weightSlots[0]] = m_weights[0];
    }
    if (m_weightSlots[1] >= 0) {
        weights[m_weightSlots[1]] = m_weights[1];
    }
    if (m_weightSlots[2] >= 0) {
        weights[m_weightSlots[2]] = m_weights[2];
    }
    anim->setWeightMulti(weights, 3);
}

void CharaPlayMotionABC::term() {
    if (m_flags & 1) {
        if (gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle)) {
            stopMotion(obj);
        }
        m_ik->setFootIK(true, static_cast<CharaIKUpdater::FOOT_TYPE>(2));
        m_flags &= ~1;
    }
}

CharaPlayTalkAuto::~CharaPlayTalkAuto() {
    gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle);
    if (obj != nullptr && (m_flags & 5) == 5) {
        gf::MsgGameLipAction msg;
        msg.m_action = 1;
        static_cast<fw::MessageObject*>(obj)->recieveMessage(obj, msg);
    }
}

void CharaPlayTalkAuto::init() {}

void CharaPlayTalkAuto::term() {}

void CharaPlayTalk::init() {
    m_flags = 0;
    pad_68 = 1.0f;
    pad_6c = 1.0f;
    pad_70 = 0.0f;
    pad_74 = 0.0f;
}

void CharaPlayTalk::term() {
    idle();
}

void CharaPlayEva::term() {
    if (!(m_flags & 4)) {
        return;
    }
    if (mm::mtl::Singleton<CharaManager>::getPtr()->isStreamMode() && m_data0 != nullptr) {
        mm::mtl::Singleton<MotstmManager>::getPtr()->free(m_data0);
    }
    m_data0 = nullptr;
    if (mm::mtl::Singleton<CharaManager>::getPtr()->isStreamMode() && m_data1 != nullptr) {
        mm::mtl::Singleton<MotstmManager>::getPtr()->free(m_data1);
    }
    m_data1 = nullptr;
    m_flags &= ~4u;
}

int CharaPlayEvaEff::update(const ICmd::Param& param) {
    if (m_model != nullptr && gf::GfObjUtil::getObj(m_model->m_handle) != nullptr) {
        float step = static_cast<CharaObj*>(param.m_param.val(0).getUserdata())->m_frameInfo.m_step;
        if (param.m_frame <= 0) {
            const char* name =
                mm::mtl::Singleton<Extend>::getPtr()->replaceString(param.m_param.val(1).getStr(), "event", "effect");
            void* data;
            unsigned long size;
            if (!mm::mtl::Singleton<CharaManager>::getPtr()->isStreamMode()) {
                ResManager::Item* item = mm::mtl::Singleton<ResManager>::getPtr()->search(
                    mm::mtl::Singleton<Extend>::getPtr()->effeva(name));
                if (item == nullptr || item->m_data == nullptr || item->m_size == 0) {
                    return 1;
                }
                data = item->m_data;
                size = item->m_size;
            } else {
                data = mm::mtl::Singleton<MotstmManager>::getPtr()->adr(
                    mm::mtl::Singleton<Extend>::getPtr()->effeva(name), &size);
                if (data == nullptr) {
                    return 1;
                }
            }
            m_player.play(m_model, m_effectPlayer, data);
            m_time = param.m_param.val(2).getF32();
            m_data = data;
            m_flags |= 1;
            if (m_time <= 0.0f) {
                m_flags |= 2;
            } else {
                m_flags &= ~2;
            }
        }
        m_player.update(step * param.m_param.val(3).getF32());
        if (m_flags & 2) {
            return 2;
        }
        m_time -= step;
        if (!(m_time < 0.0f)) {
            return 2;
        }
        m_player.stop();
    }
    if (mm::mtl::Singleton<CharaManager>::getPtr()->isStreamMode() && m_data != nullptr) {
        mm::mtl::Singleton<MotstmManager>::getPtr()->free(m_data);
    }
    m_data = nullptr;
    m_flags &= ~1;
    return 1;
}

void CharaPlayEvaEff::term() {
    if (m_flags & 1) {
        if (mm::mtl::Singleton<CharaManager>::getPtr()->isStreamMode() && m_data != nullptr) {
            mm::mtl::Singleton<MotstmManager>::getPtr()->free(m_data);
        }
        m_data = nullptr;
        m_flags &= ~1;
    }
}

void CharaHideWpn::setWeaponHidden(bool hide) {
    ObjectList* scene = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
    if (scene != nullptr && scene->m_categories[0] != nullptr) {
        unsigned int id = m_id;
        for (Object* obj = scene->m_categories[0]->m_child; obj != nullptr; obj = obj->m_next) {
            if (obj->m_type == 2) {
                ObjectChara* chara = static_cast<ObjectChara*>(obj);
                gf::GfObjAcc acc(chara->m_chara->m_gfHandle);
                if (acc.getType() == 3 && acc.getBdatId() == id) {
                    chara->m_chara->setHideWeapon(static_cast<WPNHIDEID>(2), hide, m_flags & 2);
                    break;
                }
            }
        }
    }
}

int CharaHideWpn::update(const ICmd::Param& param) {
    if (!(m_flags & 1)) {
        return 1;
    }
    float step = static_cast<CharaObj*>(param.m_param.val(0).getUserdata())->m_frameInfo.m_step;
    if (param.m_frame <= 0) {
        setWeaponHidden(true);
        m_time = param.m_param.val(1).getF32();
        m_flags |= 4;
        if (m_time <= 0.0f) {
            m_flags |= 8;
        } else {
            m_flags &= ~8u;
        }
    }
    if (m_flags & 8) {
        return 2;
    }
    m_time -= step;
    if (!(m_time < 0.0f)) {
        return 2;
    }
    setWeaponHidden(false);
    m_flags &= ~4u;
    return 1;
}

void CharaHideWpn::term() {
    if (m_flags & 4) {
        ObjectList* scene = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
        if (scene != nullptr && scene->m_categories[0] != nullptr) {
            unsigned int id = m_id;
            for (Object* obj = scene->m_categories[0]->m_child; obj != nullptr; obj = obj->m_next) {
                if (obj->m_type == 2) {
                    ObjectChara* objChara = static_cast<ObjectChara*>(obj);
                    gf::GfObjAcc acc(objChara->m_chara->m_gfHandle);
                    if (acc.getType() == 3 && acc.getBdatId() == id) {
                        objChara->m_chara->setHideWeapon(static_cast<WPNHIDEID>(2), false, m_flags & 2);
                        break;
                    }
                }
            }
        }
        m_flags &= ~4u;
    }
}

const char* CharaFacialUtil::getFacialBdat(gf::GfObj* obj) {
    gf::GfObjAcc acc(obj->m_handle);
    int id = acc.getBdatId();
    int group = transferGroup(id, obj->m_type);
    if (group == 3) {
        int row = Bdat::getValCheckU16(Bdat::getFP("CHR_Dr"), "EventAsset", id);
        return reinterpret_cast<const char*>(Bdat::getValCheck(Bdat::getFP("EVT_assetList"), "facialSeat", row, 7));
    } else if (group == 4) {
        unsigned char* fp = Bdat::getFP("CHR_Bl");
        if (Bdat::getIdTop(fp) + Bdat::getIdCount(fp) > id) {
            int row = Bdat::getValCheckU16(fp, "EventAsset", id);
            return reinterpret_cast<const char*>(Bdat::getValCheck(Bdat::getFP("EVT_assetList"), "facialSeat", row, 7));
        }
    } else if (group == 6) {
        int row = Bdat::getValCheckU16(Bdat::getFP("RSC_NpcList"), "EventAsset", id);
        return reinterpret_cast<const char*>(Bdat::getValCheck(Bdat::getFP("EVT_assetList"), "facialSeat", row, 7));
    }
    unsigned char* asset = Bdat::getFP("EVT_assetList");
    return reinterpret_cast<const char*>(Bdat::getValCheck(asset, "facialSeat", Bdat::getIdTop(asset), 7));
}

int CharaFacialUtil::transferGroup(int id, unsigned int group) {
    if (group == 3) {
        unsigned char* fp = Bdat::getFP("CHR_Dr");
        if (id >= Bdat::getIdTop(fp) && id < Bdat::getIdTop(fp) + Bdat::getIdCount(fp)) {
            return 3;
        }
        return transferGroupSub(id, 3);
    } else if (group == 4) {
        unsigned char* fp = Bdat::getFP("CHR_Bl");
        if (id >= Bdat::getIdTop(fp) && id < Bdat::getIdTop(fp) + Bdat::getIdCount(fp)) {
            return 4;
        }
        return transferGroupSub(id, 4);
    } else if (group == 6) {
        unsigned char* fp = Bdat::getFP("RSC_NpcList");
        if (id >= Bdat::getIdTop(fp) && id < Bdat::getIdTop(fp) + Bdat::getIdCount(fp)) {
            return 6;
        }
        return transferGroupSub(id, 6);
    }
    return group;
}

int CharaFacialUtil::transferGroupSub(int id, unsigned int group) {
    unsigned char* fp = Bdat::getFP("CHR_Dr");
    if (id >= Bdat::getIdTop(fp) && id < Bdat::getIdTop(fp) + Bdat::getIdCount(fp)) {
        return 3;
    }
    fp = Bdat::getFP("CHR_Bl");
    if (id >= Bdat::getIdTop(fp) && id < Bdat::getIdTop(fp) + Bdat::getIdCount(fp)) {
        return 4;
    }
    fp = Bdat::getFP("RSC_NpcList");
    if (id >= Bdat::getIdTop(fp) && id < Bdat::getIdTop(fp) + Bdat::getIdCount(fp)) {
        return 6;
    }
    return group;
}

float CharaTarUtil::getCharaEyeRotY(gf::GF_OBJ_HANDLE* handle) {
    const mm::Quat& q =
        gf::GfObjUtil::getObj(handle)->getComponent<gf::GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)->getRotation();
    float x2 = q.x + q.x;
    float y2 = q.y + q.y;
    float z2 = q.z + q.z;
    float xx = q.x * x2;
    float xy = q.x * y2;
    float xz = q.x * z2;
    float yy = q.y * y2;
    float yz = q.y * z2;
    float zz = q.z * z2;
    float wx = q.w * x2;
    float wy = q.w * y2;
    float wz = q.w * z2;
    float m00 = 1.0f - (yy + zz);
    float m01 = xy + wz;
    float m02 = xz - wy;
    float m11 = 1.0f - (xx + zz);
    float m20 = xz + wy;
    float m21 = yz - wx;
    float m22 = 1.0f - (xx + yy);
    mm::Vec3 r;
    r.x = mm::asin(-m21);
    if (r.x < 1.57079637f) {
        if (r.x > -1.57079637f) {
            r.z = ::atan2f(m01, m11);
            r.y = ::atan2f(m20, m22);
        } else {
            r.z = -::atan2f(m02, m00);
            r.y = 0.0f;
        }
    } else {
        r.z = ::atan2f(m02, m00);
        r.y = 0.0f;
    }
    return r.y;
}

void CharaTarPlayerMot::create(gf::GF_OBJ_HANDLE* handle, CharaWeightPlayer* player) {
    m_handle = handle;
    m_weightPlayer = player;
    m_vec0 = mm::Vec3::zero;
    m_vec1 = mm::Vec3::zero;
    m_vec2 = mm::Vec3::zero;
    m_anm0.clear();
    m_anm0.append(0.0f, 1.0f, static_cast<CV_TYPE>(2));
    m_anm1.clear();
    m_anm1.append(0.0f, 1.0f, static_cast<CV_TYPE>(2));
    pad_280[2] = 0;
    pad_280[1] = 0;
    pad_280[0] = 0;
}

void CharaWeightPlayer::easeOut(gf::AnimLayer, const char* name, float time, CV_TYPE type, WeightLayer layer) {
    CharaWeightItem* item = nullptr;
    for (CharaWeightItem** it = m_items.begin(); it != m_items.end(); ++it) {
        if (strcmp((*it)->m_name, name) == 0) {
            item = *it;
            break;
        }
    }
    if (!item) {
        return;
    }
    AnmF32& anm = item->m_anm[layer];
    anm.clear();
    if (time > 0.0f) {
        anm.append(0.0f, item->m_weight, type);
    }
    anm.append(time, 0.0f, type);
}

void CharaPartUpdater::setExtDisp(const char* name, bool disp) {
    if (m_requests.size() >= m_requests.capacity()) {
        m_requests.erase(m_requests.begin());
    }
    for (Request* it = m_requests.begin(); it != m_requests.end(); ++it) {
        if (it->m_type == 0 && strcmp(it->m_name, name) == 0) {
            m_requests.erase(it);
            break;
        }
    }
    Request request(0, name, disp ? 1.0f : 0.0f);
    m_requests.push_back(request);
    updateRequest();
}

void CharaPartUpdater::setExtDispWeapon(const char* name, bool disp) {
    if (m_requests.size() >= m_requests.capacity()) {
        m_requests.erase(m_requests.begin());
    }
    for (Request* it = m_requests.begin(); it != m_requests.end(); ++it) {
        // the original looks for an older setExtDisp request (type 0), not a weapon one
        if (it->m_type == 0 && strcmp(it->m_name, name) == 0) {
            m_requests.erase(it);
            break;
        }
    }
    Request request(1, name, disp ? 1.0f : 0.0f);
    m_requests.push_back(request);
    updateRequest();
}

void CharaPartUpdater::setExtParam(const char* name, float value) {
    if (m_requests.size() >= m_requests.capacity()) {
        m_requests.erase(m_requests.begin());
    }
    for (Request* it = m_requests.begin(); it != m_requests.end(); ++it) {
        if (it->m_type == 2 && strcmp(it->m_name, name) == 0) {
            m_requests.erase(it);
            break;
        }
    }
    Request request(2, name, value);
    m_requests.push_back(request);
    updateRequest();
}

CharaDysUpdater::CharaDysUpdater()
    : m_handle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), m_flags(0), m_dynamics(0), m_movement(0), m_blendWeight(0.0f) {}

CharaLensPlayer::CharaLensPlayer()
    : m_flags(0), m_lens(mm::Vec2::zero), pad_20(mm::Vec2::zero), pad_30(mm::Vec2::zero), m_ik(nullptr) {}

void CharaDysUpdater::update(float) {
    if (m_flags & 1) {
        if (gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle)) {
            if (gf::GfComDynamics* dynamics = obj->getComponent<gf::GfComDynamics>(gf::GFCOM_SLOT_DYNAMICS)) {
                dynamics->m_updater.m_resetRequest = true;
                dynamics->resetMovement();
            }
        }
        if (--m_dynamics < 0) {
            m_flags &= ~1;
        }
    }
    if (m_flags & 2) {
        if (gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle)) {
            if (gf::GfComDynamics* dynamics = obj->getComponent<gf::GfComDynamics>(gf::GFCOM_SLOT_DYNAMICS)) {
                dynamics->resetMovement();
            }
        }
        if (--m_movement < 0) {
            m_flags &= ~2;
        }
    }
    gf::GF_OBJ_HANDLE* handle = m_handle;
    float weight = m_blendWeight;
    if (gf::GfObj* obj = gf::GfObjUtil::getObj(handle)) {
        if (gf::GfComDynamics* dynamics = obj->getComponent<gf::GfComDynamics>(gf::GFCOM_SLOT_DYNAMICS)) {
            for (unsigned int i = 0; i < dynamics->getSolverCount(); ++i) {
                dynamics->setSolverBlendWeight(i, weight);
            }
        }
    }
}

CharaObj::CharaObj(const char* name)
    : m_moveGoal(0.0f, 0.0f, 0.0f), m_flags(0), m_modelState(1), m_state(0), m_name(name), pad_cec(0), pad_cf0(0),
      pad_d14(0), pad_d18(0),
      m_gfHandle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), m_model(nullptr), m_ghost(nullptr), m_attach(nullptr),
      m_eyeHeight(0.0f), m_pos(0.0f, 0.0f, 0.0f), m_posGoal(0.0f, 0.0f, 0.0f), m_rot(0.0f, 0.0f, 0.0f),
      m_rotGoal(0.0f, 0.0f, 0.0f), m_frameInfo(), m_weaponScale(1.0f), m_hideWpnMask(),
      m_modelId(mm::mtl::Singleton<CharaManager>::getPtr()->getReuseFlag()), m_fadeEndPending(0), m_fadeEndWait(-1) {
    m_modelState.m_cpu->m_value.m_bits = 0;
    m_modelState.setCopy();
}

// Switch 2 zeroes m_count and leaves no name (Switch 1 inlined it with "")
CharaWinkPlayer::CharaWinkPlayer()
    : m_flags(0), m_count(0), m_weightPlayer(nullptr), m_state(nullptr), m_stateName(nullptr) {}

void CharaWinkPlayer::idle_start() {
    m_count = ml::mtRand(60) + 90;
    m_state = &CharaWinkPlayer::idle_waiting;
}

void CharaWinkPlayer::idle_waiting() {
    if (m_flags & 1) {
        return;
    }
    if (m_count-- > 0) {
        return;
    }
    m_weightPlayer->easeIn(static_cast<gf::AnimLayer>(3), "S_eye_close", 4.0f, 1.0f, 1.0f, static_cast<CV_TYPE>(1),
                           static_cast<WeightLayer>(1));
    m_stateName = "close";
    m_state = &CharaWinkPlayer::idle_wink;
    m_count = 7;
}

void CharaWinkPlayer::idle_wink() {
    if (m_count-- > 0) {
        return;
    }
    m_weightPlayer->easeOut(static_cast<gf::AnimLayer>(3), "S_eye_close", 4.0f, static_cast<CV_TYPE>(1),
                            static_cast<WeightLayer>(1));
    m_stateName = "open";
    m_state = &CharaWinkPlayer::idle_start;
}

void CharaMount::init() {}

int CharaMount::update(const ICmd::Param& param) {
    if (param.m_frame > 0) {
        return 2;
    }
    if (m_model == nullptr) {
        return 2;
    }
    gf::GfEvtModel* parent = static_cast<gf::GfEvtModel*>(param.m_param.val(0).getUserdata());
    const char* name = param.m_param.val(1).getStr();
    gf::GfComTransform* trans =
        gf::GfObjUtil::getObj(m_model->m_handle)->getComponent<gf::GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    if (m_parent != nullptr) {
        m_model->resetMount(m_parent);
        trans->setPosition(m_pos);
        trans->setRotation(m_rot);
        m_parent = nullptr;
    }
    if (parent != nullptr) {
        m_pos = trans->getPosition();
        m_rot = trans->getRotation();
        mm::Vec3 pos(param.m_param.val(2).getF32(), param.m_param.val(3).getF32(), param.m_param.val(4).getF32());
        mm::Vec3 rot(param.m_param.val(5).getF32(), param.m_param.val(6).getF32(), param.m_param.val(7).getF32());
        if (!pos.isZero() || !rot.isZero()) {
            m_model->setMount(parent, name, pos, rot);
        } else {
            m_model->setMount(parent, name);
        }
        m_dys->resetDynamics(0);
        m_parent = parent;
    }
    return 2;
}

// undoes the mount: the model leaves its parent and gets its saved transform back
void CharaMount::term() {
    if (m_model && m_parent) {
        gf::GfComTransform* transform = gf::GfObjUtil::getObj(m_model->m_handle)->getComponent<gf::GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
        m_model->resetMount(m_parent);
        transform->setPosition(m_pos);
        transform->setRotation(m_rot);
        m_parent = nullptr;
    }
}

int CharaFade::update(const ICmd::Param& param) {
    float step = static_cast<CharaObj*>(param.m_param.val(0).getUserdata())->m_frameInfo.m_step;
    if (param.m_frame == 0) {
        float from = 1.0f;
        if (m_handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            gf::GfObjAcc acc(m_handle);
            from = acc.getAlphaEvent();
        }
        float to = param.m_param.val(1).getBool() ? 0.0f : 1.0f;
        float time = param.m_param.val(2).getF32();
        m_anm.clear();
        m_anm.append(0.0f, from, static_cast<CV_TYPE>(0));
        m_anm.append(time, to, static_cast<CV_TYPE>(1));
    }
    m_anm.update(step);
    if (m_handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(m_handle, static_cast<ALPHA_ATTR>(1), m_anm.m_value, 1.0f);
    }
    if (m_anm.isPlaying()) {
        return 2;
    }
    m_anm.clear();
    if (m_handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(m_handle, static_cast<ALPHA_ATTR>(1),
                                                             param.m_param.val(1).getBool() ? 0.0f : 1.0f, 1.0f);
    }
    return 1;
}

BlurManager::BlurManager() : pad_10(0) {}

void BlurManager::OnEventProc(event::MSG_TYPE) {}

EffectEvaPlayer::EffectEvaPlayer() : m_ctrl(nullptr), m_rcha(nullptr), m_frame(0.0f), m_generated(false) {}

EffectEvaPlayer::~EffectEvaPlayer() {
    stop();
}

void EffectEvaPlayer::play(EffectCtrl* ctrl, void* data) {
    stop();
    m_ctrl = ctrl;
    m_rcha = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) RchaEff();
    m_rcha->setup(mtl::ALLOC_HANDLE(), data);
    m_frame = 0.0f;
}

int EffectPlayEff::update(const ICmd::Param& param) {
    if (m_ctrl == nullptr) {
        return 1;
    }
    float step = static_cast<EffectObj*>(param.m_param.val(0).getUserdata())->m_frameInfo.m_frameStep;
    if (param.m_frame <= 0) {
        float time = param.m_param.val(1).getF32();
        float a = param.m_param.val(2).getF32();
        float b = param.m_param.val(3).getF32();
        int c = param.m_param.val(4).getS32();
        if (!(mm::mtl::Singleton<EffectManager>::getPtr()->m_flags & 1)) {
            m_ctrl->genelate();
            m_ctrl->m_rangeA = a;
            m_ctrl->m_valueA = b;
            m_ctrl->m_flagA = c;
        } else {
            m_ctrl->m_flagA = c;
        }
        m_time = time;
        if (gf::GfGameManager::isGameTypeIra() && SeqManager::getPtr()->m_info.pad_54 == 2) {
            if (time <= 0.0f) {
                m_flags |= 1;
            } else {
                m_flags &= ~1;
            }
        } else {
            m_flags &= ~1;
        }
    }
    if (!(m_flags & 1)) {
        m_time -= step;
        if (m_time < 0.0f) {
            if (!(mm::mtl::Singleton<EffectManager>::getPtr()->m_flags & 1)) {
                m_ctrl->dead();
            } else {
                m_ctrl->kill();
            }
            return 1;
        }
    }
    return 2;
}

void EffectPlayEff::term() {
    m_time = -1.0f;
}

// a cubic bezier between p0 and p3 with control values p1, p2 (the helper's name is not the original's)
static inline float bezier(float t, float p0, float p1, float p2, float p3) {
    float t2 = t * t;
    float t3 = t2 * t;
    float b0 = -t3 + 3.0f * t2 - 3.0f * t + 1.0f;
    float b1 = 3.0f * t3 - 6.0f * t2 + 3.0f * t;
    float b2 = -3.0f * t3 + 3.0f * t2;
    return p0 * b0 + p1 * b1 + p2 * b2 + p3 * t3;
}

float Curve::getValue(CV_TYPE type, float time) {
    switch (type) {
    case 0:
        return time < 1.0f ? 0.0f : 1.0f;
    case 1:
        return time;
    case 2:
        return bezier(time, 0.0f, 0.0f, 1.0f, 1.0f);
    case 3:
        return bezier(time, 0.0f, 0.0f, 0.1f, 1.0f);
    case 4:
        return bezier(time, 0.0f, 0.9f, 1.0f, 1.0f);
    case 5:
        return bezier(time, 0.0f, 0.0f, 0.66f, 1.0f);
    case 6:
        return bezier(time, 0.0f, 0.33f, 1.0f, 1.0f);
    }
    return time;
}

void AnmBase::update(float step) {
    if (step < 0.0f) {
        return;
    }
    unsigned long index = pad_68;
    m_flags &= ~4;
    if (m_flags & 1) {
        if (step != 0.0f) {
            m_flags &= ~1;
        }
        m_flags |= 4;
    }
    if (step != 0.0f && m_keys.size() != 0) {
        pad_5c += step;
        mm::clampSelf(pad_5c, 0.0f, pad_60);
        if (pad_58 == 1 || pad_60 <= 0.0f) {
            getIndex_Alpha(pad_68, pad_70, pad_5c, pad_68, pad_70);
        } else {
            float time = pad_60 * Curve::getValue(static_cast<CV_TYPE>(pad_58), pad_5c / pad_60);
            mm::clampSelf(time, 0.0f, pad_60);
            getIndex_Alpha(pad_68, pad_70, time, pad_68, pad_70);
        }
    }
    if (index < pad_68) {
        m_flags |= 4;
    }
}

void AnmBase::getIndex_Alpha(unsigned long& index, float& blend, float time, unsigned long start,
                             float startBlend) const {
    index = start;
    blend = startBlend;
    if (m_keys.size() == 0) {
        return;
    }
    if (time < m_keys[0]) {
        index = 0;
        blend = 0.0f;
        return;
    } else if (time < m_keys[m_keys.size() - 1]) {
        float prev = m_keys[index];
        for (;;) {
            float next = m_keys[index + 1];
            if (prev <= time && time < next) {
                float length = next - prev;
                blend = length != 0.0f ? (time - prev) / length : 0.0f;
                return;
            }
            ++index;
            prev = next;
        }
    } else {
        index = m_keys.size() - 1;
    }
    blend = 0.0f;
}

void AnmVec::update(float step) {
    AnmBase::update(step);
    if (m_flags & 2) {
        m_value = calcEvalute(pad_68, pad_70);
    }
}

AnmF32::AnmF32() { clear(); }

AnmVec::AnmVec() { clear(); }

void AnmF32::update(float step) {
    AnmBase::update(step);
    if (m_flags & 2) {
        m_value = calcEvalute(pad_68, pad_70);
    }
}

void AnmCol::update(float step) {
    AnmBase::update(step);
    if (m_flags & 2) {
        m_value = calcEvalute(pad_68, pad_70);
    }
}

void AnmF32::append(float time, float value, CV_TYPE type) {
    time = fmaxf(time, 0.0f);
    if (!m_keys.empty() && time < m_keys.back()) {
        time = m_keys.back();
    }
    m_flags |= 2;
    m_keys.push_back(time);
    pad_60 = time;
    m_values.push_back(value);
    m_types.push_back(type);
}

void AnmVec::append(float time, const mm::Vec3& value, CV_TYPE type) {
    time = fmaxf(time, 0.0f);
    if (!m_keys.empty() && time < m_keys.back()) {
        time = m_keys.back();
    }
    m_flags |= 2;
    m_keys.push_back(time);
    pad_60 = time;
    m_values.push_back(value);
    m_types.push_back(type);
}

void AnmCol::append(float time, const mm::Col4& value, CV_TYPE type) {
    time = fmaxf(time, 0.0f);
    if (!m_keys.empty() && time < m_keys.back()) {
        time = m_keys.back();
    }
    m_flags |= 2;
    m_keys.push_back(time);
    pad_60 = time;
    m_values.push_back(value);
    m_types.push_back(type);
}

// inline: Switch 2 has no axis2rot of its own, RotAxis::calcRot carries its body
inline mm::Vec3 DataManager::axis2rot(unsigned int type, float x, float y, float z, const mm::Vec3& pos) {
    if (type < 4) {
        return mm::Vec3(x, getRotOfsY(type, pos) + y, z);
    }
    ObjectList* list;
    if (type < ((list = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current) ? list->m_counts[0] + 4ul : 4)) {
        return mm::Vec3(x, getRotOfsY(type, pos) + y, z);
    }
    return mm::Vec3(x, y, z);
}

mm::Vec3 RotAxis::calcRot(const mm::Vec3& pos) const {
    return mm::mtl::Singleton<DataManager>::getPtr()->axis2rot(m_type, m_value.x, m_value.y, m_value.z, pos);
}

bool DataManager::checkRadianTar(unsigned int id) {
    if (id < 6) {
        return id == 4 || id == 5;
    }
    mm::mtl::Singleton<ObjectManager>::getPtr();
    return false;
}

const char* DataManager::getTarName(unsigned int id) {
    // a switch: clang turns it into the lookup table lbl_7100B3FD90, indexed by the sign-extended id
    switch (id) {
    case 0:
        return "";
    case 1:
        return "POS";
    case 2:
        return "POS_G";
    case 3:
        return "SAY";
    case 4:
        return "ANG";
    case 5:
        return "ANG_G";
    }
    ObjectList* list;
    if (id < ((list = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current) ? list->m_counts[0] + 6ul : 6)) {
        return mm::mtl::Singleton<ObjectManager>::getPtr()->getChara(id - 6)->m_name.m_str;
    }
    return "";
}

int EffectLinearCol::update(const ICmd::Param& param) {
    if (m_ctrl == nullptr) {
        return 1;
    }
    EffectObj* obj = static_cast<EffectObj*>(param.m_param.val(0).getUserdata());
    float step = obj->m_frameInfo.m_step;
    if (param.m_frame == 0) {
        mm::Col4 color(param.m_param.val(1).getF32(), param.m_param.val(2).getF32(), param.m_param.val(3).getF32(),
                       param.m_param.val(4).getF32());
        m_anm.clear();
        m_anm.append(0.0f, obj->m_ctrl.m_color, static_cast<CV_TYPE>(0));
        m_anm.append(param.m_param.val(5).getF32(), color, static_cast<CV_TYPE>(param.m_param.val(6).getS32()));
    }
    m_anm.update(step);
    m_ctrl->m_color = m_anm.m_value;
    if (m_anm.isPlaying()) {
        return 2;
    }
    m_anm.clear();
    return 1;
}

int EffectPlayEva::update(const ICmd::Param& param) {
    if (m_ctrl != nullptr) {
        float step = static_cast<EffectObj*>(param.m_param.val(0).getUserdata())->m_frameInfo.m_step;
        if (param.m_frame <= 0) {
            const char* name = param.m_param.val(1).getStr();
            void* data;
            unsigned long size;
            if (!(mm::mtl::Singleton<EffectManager>::getPtr()->m_flags & 1)) {
                ResManager::Item* item = mm::mtl::Singleton<ResManager>::getPtr()->search(
                    mm::mtl::Singleton<Extend>::getPtr()->eva(name));
                if (item == nullptr || item->m_data == nullptr || item->m_size == 0) {
                    return 1;
                }
                data = item->m_data;
                size = item->m_size;
            } else {
                data = mm::mtl::Singleton<MotstmManager>::getPtr()->adr(
                    mm::mtl::Singleton<Extend>::getPtr()->eva(name), &size);
                if (data == nullptr) {
                    return 1;
                }
            }
            m_player.play(m_ctrl, data);
            m_time = param.m_param.val(2).getF32();
            m_data = data;
        }
        m_player.update(step);
        m_time -= step;
        if (!(m_time < 0.0f)) {
            return 2;
        }
    }
    m_player.stop();
    if ((mm::mtl::Singleton<EffectManager>::getPtr()->m_flags & 1) && m_data != nullptr) {
        mm::mtl::Singleton<MotstmManager>::getPtr()->free(m_data);
    }
    m_data = nullptr;
    return 1;
}

void EffectPlayEva::render(const mm::Vec3& pos) {
    if (m_ctrl == nullptr || m_data == nullptr) {
        return;
    }
    mm::Vec3 screen;
    const ml::ScnObjCam* cam = Manager::get()->m_scn->getCam(-1);
    if (!ml::ScnCamUtil::getScreenPos(screen, cam, pos)) {
        return;
    }
    int x = screen.x;
    int y = screen.y;
    fw::debug::drawSquare2D(mm::Rect<int>(x + 115, y - 25, 110, 40), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<int>(x + 115, y - 25, 110, 40), mm::Col4(0.8f, 1.0f, 0.8f, 1.0f));
    int textX = x + 120;
    int textY = y - 20;
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(textX, textY, "EVA");
    textX = x + 125;
    textY = y - 5;
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(textX, textY, "life(%.1f)", m_time);
}

void EffectPlayEva::term() {
    if ((mm::mtl::Singleton<EffectManager>::getPtr()->m_flags & 1) && m_data != nullptr) {
        mm::mtl::Singleton<MotstmManager>::getPtr()->free(m_data);
    }
    m_data = nullptr;
}

int EffectLinearRot::update(const ICmd::Param& param) {
    if (m_ctrl == nullptr) {
        return 1;
    }
    EffectObj* obj = static_cast<EffectObj*>(param.m_param.val(0).getUserdata());
    float step = obj->m_frameInfo.m_step;
    if (param.m_frame == 0) {
        mm::Vec3 rot(param.m_param.val(1).getF32(), param.m_param.val(2).getF32(), param.m_param.val(3).getF32());
        m_anm.clear();
        m_anm.append(0.0f, obj->m_ctrl.m_rot, static_cast<CV_TYPE>(0));
        m_anm.append(param.m_param.val(4).getF32(), rot, static_cast<CV_TYPE>(param.m_param.val(5).getS32()));
    }
    m_anm.update(step);
    m_ctrl->m_rot = m_anm.m_value;
    if (m_anm.isPlaying()) {
        return 2;
    }
    m_anm.clear();
    return 1;
}

int EffectLinearPos::update(const ICmd::Param& param) {
    if (m_ctrl == nullptr) {
        return 1;
    }
    EffectObj* obj = static_cast<EffectObj*>(param.m_param.val(0).getUserdata());
    float step = obj->m_frameInfo.m_step;
    if (param.m_frame == 0) {
        mm::Vec3 pos(param.m_param.val(1).getF32(), param.m_param.val(2).getF32(), param.m_param.val(3).getF32());
        m_anm.clear();
        m_anm.append(0.0f, obj->m_ctrl.m_pos, static_cast<CV_TYPE>(0));
        m_anm.append(param.m_param.val(4).getF32(), pos, static_cast<CV_TYPE>(param.m_param.val(5).getS32()));
    }
    m_anm.update(step);
    m_ctrl->m_pos = m_anm.m_value;
    if (m_anm.isPlaying()) {
        return 2;
    }
    m_anm.clear();
    return 1;
}

FormManager::FormManager() {}

void FormManager::OnEventProc(event::MSG_TYPE) {}

MercenariesManager::MercenariesManager() {}

void MercenariesManager::OnEventProc(event::MSG_TYPE) {}

BouRect::~BouRect() {}

void ObjectCamera::start() {}

void ObjectEffect::start() {}

CopydataManager::CopydataManager()
    : pad_10(0), m_name("evtEditor"), pad_58(0), pad_60(0), pad_68(0), pad_70(0), pad_78(0) {}

void CopydataManager::OnEventProc(event::MSG_TYPE) {}

void ScriptCharaMotion::undo(const event::Param&) {}

void ScriptCharaMotionABC::doit(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        obj->m_chara->playMotionABC(param.val(0).getStr(), param.val(1).getStr(), param.val(2).getStr(),
                                    param.val(3).getF32(), param.val(4).getF32(), param.val(5).getF32(),
                                    param.val(6).getF32(), param.val(7).getF32(), param.val(8).getF32());
    }
}

void ScriptCharaMotionABC::undo(const event::Param&) {}

void FrameManager::setSkipAbleFrame(float frame) {
    m_skipAbleFrame = frame;
    m_skipEndFrame = m_skipBaseFrame + frame;
}

SkipManager::~SkipManager() {}

const char* AgelogManager::LOG_DIR = "C:/MonolithSoft/BF2/agelog";

void AgelogManager::render() {
    if (!m_flags.test(0) || m_flags.test(1)) {
        return;
    }
    int h = ml::DevGraph::getRootHeight();
    int y = h - 100;
    int x = (ml::DevGraph::getRootWidth() >> 1) - 80;
    fw::debug::drawFontColor(mm::Col4::black);
    fw::debug::drawFont(x + 1, y + 1, "AGELOG RESERVING..");
    fw::debug::drawFontColor(mm::Col4::yellow);
    fw::debug::drawFont(x, y, "AGELOG RESERVING..");
    x = (ml::DevGraph::getRootWidth() >> 1) - 150;
    y = h - 80;
    fw::debug::drawFontColor(mm::Col4::black);
    fw::debug::drawFont(x + 1, y + 1, "agelog path[%s]", LOG_DIR);
    fw::debug::drawFontColor(mm::Col4::yellow);
    fw::debug::drawFont(x, y, "agelog path[%s]", LOG_DIR);
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void AgelogManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 7:
        if (m_flags.test(0) && !m_flags.test(1)) {
            m_flags.set(1, true);
            if (m_path.m_str[0] == '\0') {
                char date[0x40];
                mlGetDateName(date, sizeof(date));
                m_path.format("%s/%s/agelog_%s.txt", LOG_DIR, "nx", date);
            }
        }
        break;
    case 10:
        if (m_flags.test(1)) {
            m_flags.set(1, false);
        }
        break;
    case 12:
        m_flags.set(1, false);
        break;
    case 17:
        render();
        break;
    }
}

mm::mtl::FixStr<256> AgelogUtil::s_path;

const mm::Vec2 CharaSetTar::LENS_LIMIT(10.0f * (3.14f / 180.0f), 30.0f * (3.14f / 180.0f));
const mm::Vec2 CharaSetTar::JOY_LIMIT(10.0f * (3.14f / 180.0f), 15.0f * (3.14f / 180.0f));

// the colour FadeManager::playEventSkip and FadeCtrl::fadeoutEventSkip/fadeinEventSkip fade through
static const mm::Col4 s_skipFadeColor(0.0f, 0.0f, 0.0f, 1.0f);

const mm::mtl::FixStr<32> ShakeManager::s_names[4] = {mm::mtl::FixStr<32>("TYPE_SS"), mm::mtl::FixStr<32>("TYPE_S"), mm::mtl::FixStr<32>("TYPE_M"),
                                                 mm::mtl::FixStr<32>("TYPE_L")};

Param TodoManager::s_zero;

mm::mtl::FixedVector<gf::GF_OBJ_HANDLE*, 3> ObjectPartyList::s_drlist;
mm::mtl::FixedVector<gf::GF_OBJ_HANDLE*, 3> ObjectPartyList::s_bllist;


OffscrManager::OffscrManager() : m_views() {}

void OffscrManager::clear() {
    for (int i = 1; i < 4; i++) {
        if (m_views[i] != nullptr) {
            ml::ScnRenderDrSysParmAcc acc(mm::mtl::PtrSingleton<Manager>::sys()->m_scn->m_renderDrSys, 0);
            acc.deleteAddRenderView(m_views[i]);
            if (m_views[i] != nullptr) {
                delete m_views[i];
                m_views[i] = nullptr;
            }
        }
    }
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void OffscrManager::OnEventProc(event::MSG_TYPE msg) {
    if (msg == 12) {
        clear();
    }
}

void ModelUtil::setupRenderState(gf::GF_OBJ_HANDLE* handle) {
    gf::GfComModel* model = gf::GfObjUtil::getObj(handle)->getComponent<gf::GfComModel>(gf::GFCOM_SLOT_MODEL);
    if (model->m_model != nullptr) {
        gf::GfObjAcc acc(handle);
        ml::ScnObjAccResMdlInfo info(model->m_model->getInterface());
        acc.setCameraFadeDisableForEvent(true);
        acc.setGpuClip(false);
        info.setDblBuffAlpha(false);
        info.setAlwaysMiddleTexStm(true);
        info.setAlwaysTexStm(false);
        gf::GfObjUtil::setVolumeFadeUserFlag(handle, true);
    }
}

}  // namespace event

#include "classes/event/StmManager.h"
#include "classes/event/MdlstmObj.h"
#include "classes/event/IStmMemory.h"
#include "classes/event/MdlstmManager.h"
#include "classes/event/AlphaManager.h"
#include "classes/event/Extend.h"
#include "classes/event/ModelManager.h"

namespace event {

StmManager::StmManager(const char* name) : pad_8(0), pad_c(name), m_stm(nullptr) {}

StmManager::~StmManager() {
    if (m_stm != nullptr) {
        delete m_stm;
        m_stm = nullptr;
    }
}

// the table store stays: the body is not empty
MdlstmObj::MdlstmObj()
    : m_flags(), m_state(0), m_frame(0), m_name(), m_type(), pad_9c(0), m_option(), m_id(0), pad_b0(0), pad_b8(0),
      pad_c0(0), pad_c8(0), m_reader(nullptr), m_model(nullptr), m_buildModel(nullptr) {}

MdlstmObj::~MdlstmObj() {
    ;
}

// fades the built model out, destroys both models, releases the reader and clears the object
void MdlstmObj::finishFree() {
    if (m_buildModel != nullptr) {
        mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(m_buildModel->m_handle, ALPHA_ATTR(2), 0.0f, 1.0f);
        if (m_buildModel != nullptr) {
            mm::mtl::Singleton<ModelManager>::getPtr()->destroyModel(m_buildModel, m_user);
            m_buildModel = nullptr;
        }
    }
    if (m_model != nullptr) {
        mm::mtl::Singleton<ModelManager>::getPtr()->destroyModel(m_model, m_user);
        m_model = nullptr;
    }
    pad_b0 = 0;
    pad_b8 = 0;
    pad_c0 = 0;
    pad_c8 = 0;
    if (m_reader != nullptr) {
        m_reader->release();
        m_reader = nullptr;
    }
    pad_e8 = 0;
    m_id = 0;
    m_flags.reset();
    m_state = 0;
    m_frame = 0.0f;
    m_name.clear();
    m_type = MODEL_TYPE();
    pad_9c = 0;
    m_option.bladeId = 0;
    m_option.left = false;
    m_option.bladeFlag = false;
}

// 1.0.0's ModelObj::isBusy: pad_8's bits 2-3, a running wait, or the game model still loading
inline bool ModelObj::isBusy() const {
    if (m_flags & 0xc) {
        return true;
    }
    if (m_busyWait >= 0) {
        return true;
    }
    if (m_model != nullptr && m_model->isBusy(nullptr)) {
        return true;
    }
    return false;
}

// steps the object through its states: load at its frame, model once both files are in, delay, busy, free
void MdlstmObj::exec(float frame, float loadFrame) {
    if (m_state == 2) {
        if (m_type != 0) {
            if (m_frame <= loadFrame) {
                finishLoad();
            }
        } else if (m_name.m_str[0] != '\0') {
            finishLoad();
        }
    }
    if (m_state == 3) {
        if ((m_model != nullptr && !m_model->isBusy()) || (m_flags.test(3) && m_flags.test(4))) {
            finishLoaded();
        }
    }
    if (m_state == 4) {
        if (m_frame <= frame) {
            finishModel();
        }
    }
    if (m_state == 5) {
        if (pad_e8-- <= 0) {
            finishDelay();
        }
    }
    if (m_state == 6) {
        if (!m_buildModel->isBusy()) {
            finishBusy();
        }
    }
    if (m_state == 9) {
        if (pad_e8-- <= 0) {
            finishFree();
        }
    }
    if (m_buildModel != nullptr && m_state < 7 && !m_buildModel->isBusy()) {
        mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(m_buildModel->m_handle, ALPHA_ATTR(2), 0.0f, 1.0f);
    }
}

void MdlstmObj::init(float frame, const char* name, unsigned int id, bool flag, int user) {
    m_flags.set(0);
    m_frame = frame;
    m_name = name;
    m_option.bladeFlag = flag;
    m_type = MODEL_TYPE();
    pad_9c = 0;
    m_option.bladeId = 0;
    m_option.left = false;
    m_id = id;
    pad_b0 = 0;
    pad_c0 = 0;
    m_buildModel = nullptr;
    pad_e8 = 0;
    m_user = user;
    m_state = 1;
    MdlstmData::Info info;
    if (mm::mtl::Singleton<MdlstmData>::getPtr()->getReplaceInfo(info, m_name.m_str)) {
        m_type = info.m_type;
        pad_9c = info.m_id;
        m_option.bladeId = info.m_bladeId;
        m_option.left = info.m_left;
    }
}

ModelObj* MdlstmObj::build() {
    if (m_state == 2) {
        finishLoad();
    }
    if (m_state == 3) {
        finishLoaded();
    }
    if (m_state == 4) {
        finishModel();
    }
    if (m_state == 5) {
        finishDelay();
    }
    if (m_state == 6) {
        finishBusy();
    }
    mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(m_buildModel->m_handle, ALPHA_ATTR(2), 1.0f, 1.0f);
    if (mm::mtl::Singleton<MdlstmManager>::getPtr()->pad_14 & 1) {
        mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(m_buildModel->m_handle, ALPHA_ATTR(1), 1.0f, 1.0f);
    }
    m_state = 8;
    return m_buildModel;
}

// mdo and arc: a loaded file named as the model's mdo sets bit 3, as its arc bit 4
void MdlstmObj::OnResEvent(const IResEvent::PARAM& param) {
    if (strcmp(param.m_name, mm::mtl::Singleton<Extend>::getPtr()->mdo(m_name.m_str)) == 0) {
        m_flags.set(3);
        m_flags.reset(1);
    } else if (strcmp(param.m_name, mm::mtl::Singleton<Extend>::getPtr()->arc(m_name.m_str)) == 0) {
        m_flags.set(4);
        m_flags.reset(2);
    }
}

MdlstmManager::MdlstmManager() : m_flags(0), pad_14(0), pad_3c018(0) {}

void MdlstmManager::clear() {
    mm::mtl::Singleton<MdlstmData>::getPtr()->clear();
    for (unsigned int i = 0; i < m_active.size(); i++) {
        m_active[i]->dispose();
    }
    for (unsigned int i = 0; i < m_active.size(); i++) {
        m_active[i]->finishFree();
    }
    m_active.clear();
    pad_3c018 = 0;
    pad_3e028 = 0;
    pad_3e02c = 0;
    pad_3e030 = 0;
    m_flags = 0;
    pad_14 = 0;
}

// bit 2 of m_flags enables it (2.0.0's setSkipFastEnable); the debug flags 5 and 6 can turn it off
bool SkipManager::isSkipFast() const {
    if ((m_flags & 4) &&
        (!mm::mtl::Singleton<DebugManager>::getPtr()->testFlag(5) ||
         mm::mtl::Singleton<DebugManager>::getPtr()->testFlag(6)) &&
        isSkip()) {
        return true;
    }
    return false;
}

// the next object's frame after `frame` (the last loaded one's when none is earlier)
float MdlstmManager::getNextCutFrame(float frame) {
    if (pad_3c018 == 0) {
        return frame;
    }
    float next = m_objs[pad_3c018 - 1].m_frame;
    for (unsigned int i = 0; i < pad_3c018; i++) {
        if (m_active[i]->m_frame > frame && m_active[i]->m_frame < next) {
            next = m_active[i]->m_frame;
        }
    }
    return next;
}

// m_active stays sorted by frame: the new object goes in front of the first later one
void MdlstmManager::load(float frame, const char* name, unsigned int id, bool flag) {
    if (!(m_flags & 1)) {
        return;
    }
    MdlstmObj* obj = &m_objs[pad_3c018++];
    obj->init(frame, name, id, flag, pad_3e030);
    for (unsigned int i = 0; i < m_active.size(); i++) {
        if (m_active[i]->m_frame <= obj->m_frame) {
            continue;
        }
        for (; i < m_active.size(); i++) {
            MdlstmObj* next = m_active[i];
            m_active[i] = obj;
            obj = next;
        }
    }
    m_active.push_back(obj);
}

ModelObj* MdlstmManager::build(const char* name, unsigned int id) {
    for (unsigned int i = 0; i < pad_3e028; i++) {
        if (m_active[i]->isBuildable(name, id)) {
            return m_active[i]->build();
        }
    }
    return nullptr;
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void MdlstmManager::OnEventProc(event::MSG_TYPE msg) {
    if (msg == 14) {
        update();
    } else if (msg == 12) {
        clear();
    }
}

}  // namespace event

#include "classes/event/MotstmManager.h"
#include "classes/event/FrameManager.h"

namespace event {

// 1.0.0's StmManager::destroy
inline void StmManager::destroy() {
    if (m_stm != nullptr) {
        delete m_stm;
        m_stm = nullptr;
    }
    pad_8 = 0;
}

MotstmManager::MotstmManager() : m_flags(), m_dispFlags(0), m_stmManager("streaming 1(eva lgt hkt)") {}

// 1.0.0's MotstmManager::clear
inline void MotstmManager::clear() {
    m_stmManager.destroy();
    m_flags.reset();
}

// 1.0.0's MotstmManager::render: only the FrameManager lookup is left of it (what used it is compiled out)
inline void MotstmManager::render() {
    if (m_flags.test(0) && (m_dispFlags & 1)) {
        mm::mtl::Singleton<FrameManager>::getPtr();
    }
}

inline void StmManager::create(mtl::ALLOC_HANDLE mem, mtl::ALLOC_HANDLE handle) {
    m_stm = new (mem, nullptr, 0) StmPackMemory(handle);
    pad_8 |= 1;
}

void MotstmManager::create(mtl::ALLOC_HANDLE handle) {
    m_stmManager.create(mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, handle);
    m_flags.set(0);
    m_flags.set(2);
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void MotstmManager::OnEventProc(event::MSG_TYPE msg) {
    if (msg == 14) {
        update();
    } else if (msg == 12) {
        clear();
    } else if (msg == 16) {
        render();
    }
}

MstxtRes::MstxtRes(const char* name) : m_flags(0), m_name(name) {
    m_fileName = mm::mtl::Singleton<Extend>::getPtr()->filename(name);
    m_fileName += "_ms";
    mm::mtl::FixStr<64> path;
    path.format("bdat/%s/%s.bdat", fw::LangUtil::getLangFolder().m_str, m_fileName.m_str);
    mm::mtl::Singleton<ResManager>::getPtr()->load(path.m_str, this, false);
    m_flags |= 1;
}

MstxtRes::~MstxtRes() {
    if (m_flags & 4) {
        gf::GfMenuObjEventSubtitle::endText();
        fw::BdatManager::unregistBdat(2);
        m_flags &= ~4;
    }
}

void MstxtRes::registerBdat() {
    if ((m_flags & 7) != 2) {
        return;
    }
    ResManager::Item* item = mm::mtl::Singleton<ResManager>::getPtr()->search(m_fileName.m_str);
    void* data = nullptr;
    if (item != nullptr && item->m_data != nullptr && item->m_size != 0) {
        data = item->m_data;
    }
    fw::BdatManager::loadBdatFromMemory(2, data);
    m_flags |= 4;
}

const char* MstxtRes::getText(const char* label) {
    if (label == nullptr || label[0] == '\0') {
        return "";
    }
    unsigned char* fp = fw::BdatManager::getFp(m_fileName.m_str);
    int id = 0;
    int top = Bdat::getIdTop(fp);
    int end = Bdat::getIdEnd(fp);
    for (int i = top; i <= end; i++) {
        if (strcmp(label, Bdat::getMSLabel(fp, i)) == 0) {
            id = i;
            break;
        }
    }
    if (id < 1) {
        return "";
    }
    return Bdat::getMSText(fw::BdatManager::getFp(m_fileName.m_str), id);
}

void MstxtRes::OnResEvent(const IResEvent::PARAM& param) {
    if (param.m_type == 3) {
        m_flags |= 2;
    } else if (param.m_type == 4) {
        mm::mtl::PtrSingleton<Manager>::sys()->failureSkip();
    }
    m_flags &= ~1;
}

void Manager::failureSkip() {
    mm::mtl::Singleton<DebugManager>::getPtr()->setFlag(8);
    mm::mtl::Singleton<DebugManager>::getPtr()->setFlag(0);
    mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("failure skip!! [%s.sb]", m_eventName.m_str);
}

MstxtManager::MstxtManager() : m_bdatRes(nullptr) {}

void MstxtManager::clear() {
    if (m_bdatRes != nullptr) {
        MstxtRes* res = m_bdatRes;
        if (res->m_flags & 4) {
            gf::GfMenuObjEventSubtitle::endText();
            fw::BdatManager::unregistBdat(2);
            res->m_flags &= ~4;
        }
        m_bdatRes = nullptr;
    }
    for (unsigned long i = 0; i < m_res.size(); i++) {
        if (m_res[i] != nullptr) {
            delete m_res[i];
            m_res[i] = nullptr;
        }
    }
    m_res.clear();
}

void MstxtManager::load(const char* name) {
    MstxtRes* found = nullptr;
    for (unsigned long i = 0; i < m_res.size(); i++) {
        if (strcmp(name, m_res[i]->m_name.m_str) == 0) {
            found = m_res[i];
            break;
        }
    }
    if (found != nullptr) {
        return;
    }
    m_res.push_back(new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) MstxtRes(name));
}

void MstxtManager::registerBdat(const char* name) {
    if (m_bdatRes != nullptr) {
        MstxtRes* res = m_bdatRes;
        if (res->m_flags & 4) {
            gf::GfMenuObjEventSubtitle::endText();
            fw::BdatManager::unregistBdat(2);
            res->m_flags &= ~4;
        }
        m_bdatRes = nullptr;
    }
    MstxtRes* found = nullptr;
    for (unsigned long i = 0; i < m_res.size(); i++) {
        if (strcmp(name, m_res[i]->m_name.m_str) == 0) {
            found = m_res[i];
            break;
        }
    }
    m_bdatRes = found;
    m_bdatRes->registerBdat();
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void MstxtManager::OnEventProc(event::MSG_TYPE msg) {
    if (msg == 12) {
        clear();
    }
}

void LipsyncRes::OnResEvent(const IResEvent::PARAM& param) {
    if (param.m_type == 3) {
        m_arc.setData(param.m_data);
        m_flags |= 2;
    } else {
        m_flags &= ~2;
    }
    m_flags &= ~1;
}

const void* LipsyncRes::searchCsv(const char* name, int& size) {
    if (!(m_flags & 2)) {
        return nullptr;
    }
    mm::mtl::FixStr<64> file(mm::mtl::Singleton<Extend>::getPtr()->filename(name));
    mm::mtl::FixStr<64> path(mm::mtl::Singleton<Extend>::getPtr()->wilip(file.m_str));
    unsigned int files = m_arc.getFiles();
    unsigned int start = m_lastIndex;
    do {
        if (strcmp(m_arc.getFileName(m_lastIndex), path.m_str) == 0) {
            size = m_arc.getFileSize(m_lastIndex);
            return m_arc.getFileAdr(m_lastIndex);
        }
        m_lastIndex = m_lastIndex + 1 < files ? m_lastIndex + 1 : 0;
    } while (m_lastIndex != start);
    return nullptr;
}

LipsyncManager::LipsyncManager() : m_flags(0), m_curRes(nullptr), m_csv(nullptr) {}

void LipsyncManager::load(const char* name) {
    LipsyncRes* found = nullptr;
    for (unsigned long i = 0; i < m_res.size(); i++) {
        if (strcmp(name, m_res[i]->m_name.m_str) == 0) {
            found = m_res[i];
            break;
        }
    }
    if (found != nullptr) {
        return;
    }
    m_res.push_back(new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) LipsyncRes(name));
}

void LipsyncManager::clear() {
    for (unsigned long i = 0; i < m_res.size(); i++) {
        if (m_res[i]) {
            delete m_res[i];
            m_res[i] = nullptr;
        }
    }
    m_res.clear();
    m_curRes = nullptr;
    if (m_csv) {
        delete m_csv;
        m_csv = nullptr;
    }
    pad_68 = "";
    m_flags = 0;
}

bool LipsyncManager::setTarget(const char* path) {
    if (!(m_flags & 1)) {
        return false;
    }
    int size;
    const void* data = m_curRes->searchCsv(path, size);
    if (data == nullptr) {
        pad_68 = "";
        m_flags &= ~2;
        return false;
    }
    if (m_csv == nullptr) {
        m_csv = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) csvb::CCsvbData();
    }
    m_csv->Load(mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, data, size);
    pad_68 = path;
    m_flags |= 2;
    return true;
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void LipsyncManager::OnEventProc(event::MSG_TYPE msg) {
    if (msg == 4) {
        clear();
    } else if (msg == 12) {
        clear();
    }
}

const char* EvtxtManager::EVTXT_PATH = "C:/MonolithSoft/BF2/evtxt";

EvtxtManager::EvtxtManager() : m_flags() {}

void EvtxtManager::write() {}

void EvtxtManager::render() {
    if (!m_flags.test(0)) {
        return;
    }
    int h = ml::DevGraph::getRootHeight();
    int y = h - 100;
    int x = (ml::DevGraph::getRootWidth() >> 1) + 240;
    fw::debug::drawFontColor(mm::Col4::black);
    fw::debug::drawFont(x + 1, y + 1, "POS RESERVING..");
    fw::debug::drawFontColor(mm::Col4::yellow);
    fw::debug::drawFont(x, y, "POS RESERVING..");
    x = (ml::DevGraph::getRootWidth() >> 1) + 170;
    y = h - 75;
    fw::debug::drawFontColor(mm::Col4::black);
    fw::debug::drawFont(x + 1, y + 1, "pos path[%s]", EVTXT_PATH);
    fw::debug::drawFontColor(mm::Col4::yellow);
    fw::debug::drawFont(x, y, "pos path[%s]", EVTXT_PATH);
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void EvtxtManager::OnEventProc(event::MSG_TYPE msg) {
    if (msg == 17) {
        render();
    }
}

}  // namespace event

// the MstxtRes constructor's (not written yet) and the other 27 callers' text formatting
template mm::mtl::FixStr<64>& mm::mtl::FixStr<64>::format(const char* format, ...);

#include "classes/event/Extend.h"

namespace event {

const char* Extend::mdo(const char* pszName) {
    m_path = pszName;
    m_path += ".wimdo";
    return m_path.m_str;
}

const char* Extend::arc(const char* pszName) {
    m_path = pszName;
    m_path += ".arc";
    return m_path.m_str;
}

const char* Extend::anm(const char* pszName) {
    m_path = pszName;
    m_path += ".anm";
    return m_path.m_str;
}

const char* Extend::eva(const char* pszName) {
    m_path = pszName;
    m_path += ".eva";
    return m_path.m_str;
}

const char* Extend::effeva(const char* pszName) {
    m_path = pszName;
    m_path += "_eff.eva";
    return m_path.m_str;
}

const char* Extend::pack_efb(const char* pszName) {
    m_path = pszName;
    m_path += "_pack.wiefb";
    return m_path.m_str;
}

const char* Extend::lgt(const char* pszName) {
    m_path = pszName;
    m_path += ".wilgt";
    return m_path.m_str;
}

const char* Extend::wav(const char* pszName) {
    m_path = pszName;
    m_path += ".nop";
    return m_path.m_str;
}

const char* Extend::evpa(const char* pszName) {
    m_path = pszName;
    m_path += ".evpa";
    return m_path.m_str;
}

const char* Extend::webm(const char* pszName) {
    m_path = pszName;
    m_path += ".webm";
    return m_path.m_str;
}

const char* Extend::dirname(const char* pszPath) {
    // the buffer's name is not the original's
    static mm::mtl::FixStr<256> s_dir;
    const char* p = strrchr(pszPath, '\\');
    if (p == nullptr) {
        p = strrchr(pszPath, '/');
        if (p == nullptr) {
            return pszPath;
        }
    }
    s_dir.set(pszPath, p - pszPath);
    return s_dir.m_str;
}

const char* Extend::filename(const char* pszPath) {
    const char* p = strrchr(pszPath, '\\');
    if (p != nullptr) {
        return p + 1;
    }
    p = strrchr(pszPath, '/');
    if (p != nullptr) {
        return p + 1;
    }
    return pszPath;
}

const char* Extend::replaceString(const char* str, const char* from, const char* to) {
    // the buffer's name is not the original's
    static char s_buf[256];
    memset(s_buf, 0, sizeof(s_buf));
    char* dst = s_buf;
    while (*str != '\0') {
        if (memcmp(str, from, strlen(from)) == 0) {
            memcpy(dst, to, strlen(to));
            str += strlen(from);
            dst += strlen(to);
        } else {
            *dst = *str;
            str++;
            dst++;
        }
    }
    return s_buf;
}

}  // namespace event

#include "grlib/CGLibCtl.h"
#include "mtl/MemManager.h"
#include "mtl/MemoryInfo.h"
#include "classes/ml/ProcDesktop.h"
#include "fw/FwDebug.h"
#include "mm/Rect.h"

namespace event {

void MemoryManager::destroy() {
    // the original reads each memory's figures through an inlined function (its name is not known)
    auto info = [](mtl::ALLOC_HANDLE handle) {
        mtl::MemoryInfo memInfo;
        mtl::MemManager::getMemoryInfo(handle, &memInfo);
    };
    if (m_res.m_handle != 0) {
        grlib::CGLibGPUCache::releaseMemPoolMemHandle(m_res);
    }
    if (m_motstm.m_handle != 0) {
        info(m_motstm);
    }
    if (m_res.m_handle != 0) {
        info(m_res);
    }
    if (m_handle.m_handle != 0) {
        info(m_handle);
    }
    if (m_static.m_handle != 0) {
        info(m_static);
    }
    if (m_motstm.m_handle != 0) {
        mtl::MemManager::erase(m_motstm);
        m_motstm = mtl::ALLOC_HANDLE();
    }
    if (m_res.m_handle != 0) {
        mtl::MemManager::erase(m_res);
        m_res = mtl::ALLOC_HANDLE();
    }
    if (m_handle.m_handle != 0) {
        mtl::MemManager::erase(m_handle);
        m_handle = mtl::ALLOC_HANDLE();
    }
    if (m_static.m_handle != 0) {
        mtl::MemManager::erase(m_static);
        m_static = mtl::ALLOC_HANDLE();
    }
}

void MemoryManager::render() {
    if (!(m_flags & 1) && !ml::ProcDesktop::isDispInfo()) {
        return;
    }
    if ((m_flags & 1) && m_handle.m_handle != 0) {
        fw::debug::drawSquare2D(mm::Rect<int>(0x41F, 0xE6, 0xC8, 0x28), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
        fw::debug::drawLineSquare2D(mm::Rect<int>(0x41F, 0xE6, 0xC8, 0x28), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFont(0x424, 0xEB, "SYS");
        mtl::MemoryInfo info;
        if (mtl::MemManager::getMemoryInfo(m_handle, &info)) {
            float rate = static_cast<float>(info.m_usedSize) / static_cast<float>(info.m_totalSize);
            // red while the memory is over 90% full, blinking
            if (rate > 0.9f && (m_frame & 0x10)) {
                fw::debug::drawSquare2D(mm::Rect<int>(0x420, 0xE7, static_cast<int>(rate * 200.0f) - 1, 0x27),
                                        mm::Col4(1.0f, 0.0f, 0.0f, 0.25f));
            } else {
                fw::debug::drawSquare2D(mm::Rect<int>(0x420, 0xE7, static_cast<int>(rate * 200.0f) - 1, 0x27),
                                        mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
            }
            fw::debug::drawFont(0x429, 0xFA, "%.1f / %.1fKB (%d)", info.m_usedSize / 1024.0f,
                                info.m_totalSize / 1024.0f, info.m_footerCount);
        }
    }
    if (((m_flags & 1) || ml::ProcDesktop::isDispInfo()) && m_res.m_handle != 0) {
        fw::debug::drawSquare2D(mm::Rect<int>(0x41F, 0x118, 0xC8, 0x28), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
        fw::debug::drawLineSquare2D(mm::Rect<int>(0x41F, 0x118, 0xC8, 0x28), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFont(0x424, 0x11D, "RES");
        mtl::MemoryInfo info;
        if (mtl::MemManager::getMemoryInfo(m_res, &info)) {
            float rate = static_cast<float>(info.m_usedSize) / static_cast<float>(info.m_totalSize);
            // red while the memory is over 90% full, blinking
            if (rate > 0.9f && (m_frame & 0x10)) {
                fw::debug::drawSquare2D(mm::Rect<int>(0x420, 0x119, static_cast<int>(rate * 200.0f) - 1, 0x27),
                                        mm::Col4(1.0f, 0.0f, 0.0f, 0.25f));
            } else {
                fw::debug::drawSquare2D(mm::Rect<int>(0x420, 0x119, static_cast<int>(rate * 200.0f) - 1, 0x27),
                                        mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
            }
            fw::debug::drawFont(0x429, 0x12C, "%.1f / %.1fKB (%d)", info.m_usedSize / 1024.0f,
                                info.m_totalSize / 1024.0f, info.m_footerCount);
        }
    }
    if (++m_frame > 31) {
        m_frame = 0;
    }
}

const char* MemoryManager::createTxtbuf(const char* str) {
    if (str == nullptr) {
        return nullptr;
    }
    if (*str == '\0') {
        return "";
    }
    char* buf = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
        char[strlen(str) + 0x10];
    strcpy(buf, str);
    m_txtbufs.push_back(buf);
    return buf;
}

void MemoryManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 1:
        login();
        break;
    case 2:
        releaseTxtbufs();
        break;
    case 4:
        m_reserved1048 = 0;
        m_reserved1050 = 0;
        break;
    case 16:
        render();
        break;
    default:
        break;
    }
}

PosAxis::PosAxis() : m_type(1), m_value(mm::Vec3::zero) {}

RotAxis::RotAxis() : m_type(1), m_value(mm::Vec3::zero) {}

TarAxis::TarAxis() : m_type(1), m_value(mm::Vec3::zero) {}

TarAxis::TarAxis(unsigned int type, float x, float y, float z) : m_type(type), m_value(x, y, z) {}

void ParamVariable::setS32(int value) {
    m_type = 1;
    m_value.intValue = value;
}

void ParamVariable::setF32(float value) {
    m_type = 2;
    m_value.floatValue = value;
}

void ParamVariable::setBool(bool value) {
    m_type = 3;
    m_value.boolValue = value;
}

void ParamVariable::setStr(const char* value) {
    m_type = 4;
    m_value.strValue = value;
}

void ParamVariable::setUserdata(void* value) {
    m_type = 5;
    m_value.userdata = value;
}

void ParamVariable::createString(mm::mtl::FixStr<256>& str) {
    str = "";
    switch (m_type) {
    case 1:
        str.format("%d", m_value.intValue);
        break;
    case 2:
        // the original passes the stored bits as an int (no float conversion)
        str.format("%f", m_value.intValue);
        break;
    case 3:
        str = m_value.boolValue ? "true" : "false";
        break;
    case 4:
        str = m_value.strValue;
        break;
    case 5:
        str.format("%lld", m_value.userdata);
        break;
    }
}

ParamVariable& Param::val(unsigned int i) {
    return m_vals[i];
}

void Param::createString(mm::mtl::FixStr<256>& str) {
    str = "";
    for (int i = 0; i < 10; i++) {
        mm::mtl::FixStr<256> s;
        m_vals[i].createString(s);
        str += s.m_str;
        str += " ";
    }
}

}  // namespace event

#include "classes/event/HideManager.h"
#include "classes/gf/GfFieldWeather.h"
#include "classes/event/SelectManager.h"
#include "classes/event/FrameManager.h"
#include "classes/event/SkipManager.h"
#include "classes/event/DebugManager.h"
#include "classes/event/CharaSetIdle.h"
#include "classes/event/CharaPlayHead.h"
#include "classes/event/CharaPlayFacial.h"
#include "classes/event/CharaPlayWink.h"
#include "classes/event/Object.h"
#include "classes/event/LightObj.h"
#include "classes/event/LightEvt.h"
#include "classes/event/ObjectLight.h"
#include "classes/event/ObjectCamera.h"
#include "classes/ml/DrMan.h"
#include "classes/gf/GfComAsm.h"
#include "fw/RenderParam.h"

namespace event {

void HideManager::defineGroup(GRP_TYPE group) {
    m_group = group;
}

HideManager::GRP_TYPE HideManager::getGroup() const {
    return m_group;
}

// 1.0.0's LightEvt::clear
inline void LightEvt::clear() {
    if (m_lgt) {
        mm::mtl::PtrSingleton<Manager>::sys()->m_scn->releaseItem(m_lgt);
        m_lgt = nullptr;
    }
    m_name = "";
    m_lgtParam = 0;
}

// Switch 2 clears the name as clear() does (the length before the text)
LightEvt::~LightEvt() {
    clear();
}

LightEvt::LightEvt() : m_lgt(nullptr), m_name(), m_lgtParam(0) {}

void LightEvt::render(int x, int y) {
    fw::debug::drawSquare2D(mm::Rect<int>(x, y, 230, 45), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<int>(x, y, 230, 45), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(x + 5, y + 5, "[EVT_LIGHT]");
    fw::debug::drawFont(x + 150, y + 5, "scrID:%d", m_lgtParam);
    fw::debug::drawFont(x + 10, y + 22, "file:    %s", mm::mtl::Singleton<Extend>::getPtr()->filename(m_name.m_str));
}

void LightEvt::play(void* res, const char* name, unsigned int param) {
    clear();
    m_name = name;
    m_lgt = static_cast<ml::ScnObjLight*>(mm::mtl::PtrSingleton<Manager>::sys()->m_scn->createLgt(res, param));
    m_lgtParam = param;
}

LightObj::LightObj(int id)
    : m_state(0), m_lgt(nullptr), m_id(id), m_name(), m_stmData(nullptr), m_life(0.0f), m_pos(mm::Vec3::zero),
      m_rot(mm::Vec3::zero) {}

void LightObj::clear() {
    if (m_lgt) {
        mm::mtl::PtrSingleton<Manager>::sys()->m_scn->releaseItem(m_lgt);
        m_lgt = nullptr;
    }
    if (m_stmData) {
        if (mm::mtl::Singleton<LightManager>::getPtr()->isStreamMode()) {
            mm::mtl::Singleton<MotstmManager>::getPtr()->free(m_stmData);
        }
        m_stmData = nullptr;
    }
    m_name = "";
    m_state = 0;
}

LightObj::~LightObj() {
    clear();
}

void LightObj::render(int x, int y) {
    if (m_lgt) {
        fw::debug::drawSquare2D(mm::Rect<int>(x, y, 230, 75), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
        fw::debug::drawLineSquare2D(mm::Rect<int>(x, y, 230, 75), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFont(x + 5, y + 5, "[LIGHT]");
        fw::debug::drawFont(x + 100, y + 5, "life(%.2f)", m_life);
        fw::debug::drawFont(x + 10, y + 22, "file:    %s",
                            mm::mtl::Singleton<Extend>::getPtr()->filename(m_name.m_str));
        fw::debug::drawFont(x + 10, y + 37, "pos:     %.1f %.1f %.1f", m_pos.x, m_pos.y, m_pos.z);
        fw::debug::drawFont(x + 10, y + 52, "rot:     %.1f %.1f %.1f", m_rot.x * 57.295776f, m_rot.y * 57.295776f,
                            m_rot.z * 57.295776f);
    }
}

int SelectManager::getResult() const {
    return m_result;
}

float FrameManager::getFrame() const {
    return m_frame;
}

float FrameManager::getMaxFrame() const {
    return m_maxFrame;
}

bool SkipManager::isSkip() const {
    return m_flags & 1;
}

// the debug display: the message (bit 1) and the warning (bit 2) in boxes at the bottom right, then pad_224's guide
// lines (1: halves, 2: thirds), each a white line with a black one a pixel below and right of it
void DebugManager::render() {
    if (!(m_flags & 1)) {
        return;
    }
    if (m_flags & 2) {
        int x = ml::DevGraph::getRootWidth() - 320;
        int y = ml::DevGraph::getRootHeight() - 150;
        fw::debug::drawSquare2D(mm::Rect<int>(x, y, 300, 25), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
        fw::debug::drawLineSquare2D(mm::Rect<int>(x, y, 300, 25), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFont(x + 5, y + 5, m_message.m_str);
    }
    if (m_flags & 4) {
        int x = ml::DevGraph::getRootWidth() - 520;
        int y = ml::DevGraph::getRootHeight() - 90;
        fw::debug::drawSquare2D(mm::Rect<int>(x, y, 500, 25), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
        fw::debug::drawLineSquare2D(mm::Rect<int>(x, y, 500, 25), mm::Col4(0.8f, 1.0f, 0.8f, 1.0f));
        fw::debug::drawFontColor(mm::Col4(0.8f, 1.0f, 0.8f, 1.0f));
        fw::debug::drawFont(x + 5, y + 5, pad_11c.m_str);
    }
    if (pad_224 > 0) {
        if (pad_224 == 1) {
            int y0 = ml::DevGraph::getRootHeight() >> 1;
            int x1 = ml::DevGraph::getRootWidth() - 30;
            int y1 = ml::DevGraph::getRootHeight() >> 1;
            fw::debug::drawLine2D(mm::Pnt<int>(30, y0), mm::Pnt<int>(x1, y1), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
            fw::debug::drawLine2D(mm::Pnt<int>(31, y0 + 1), mm::Pnt<int>(x1 + 1, y1 + 1),
                                  mm::Col4(0.0f, 0.0f, 0.0f, 1.0f));
            int x2 = ml::DevGraph::getRootWidth() >> 1;
            int x3 = ml::DevGraph::getRootWidth() >> 1;
            int y3 = ml::DevGraph::getRootHeight() - 30;
            fw::debug::drawLine2D(mm::Pnt<int>(x2, 30), mm::Pnt<int>(x3, y3), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
            fw::debug::drawLine2D(mm::Pnt<int>(x2 + 1, 31), mm::Pnt<int>(x3 + 1, y3 + 1),
                                  mm::Col4(0.0f, 0.0f, 0.0f, 1.0f));
        } else if (pad_224 == 2) {
            int y0 = ml::DevGraph::getRootHeight() / 3;
            int x1 = ml::DevGraph::getRootWidth() - 30;
            int y1 = ml::DevGraph::getRootHeight() / 3;
            fw::debug::drawLine2D(mm::Pnt<int>(30, y0), mm::Pnt<int>(x1, y1), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
            fw::debug::drawLine2D(mm::Pnt<int>(31, y0 + 1), mm::Pnt<int>(x1 + 1, y1 + 1),
                                  mm::Col4(0.0f, 0.0f, 0.0f, 1.0f));
            y0 = ml::DevGraph::getRootHeight() * 2 / 3;
            x1 = ml::DevGraph::getRootWidth() - 30;
            y1 = ml::DevGraph::getRootHeight() * 2 / 3;
            fw::debug::drawLine2D(mm::Pnt<int>(30, y0), mm::Pnt<int>(x1, y1), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
            fw::debug::drawLine2D(mm::Pnt<int>(31, y0 + 1), mm::Pnt<int>(x1 + 1, y1 + 1),
                                  mm::Col4(0.0f, 0.0f, 0.0f, 1.0f));
            int x2 = ml::DevGraph::getRootWidth() / 3;
            int x3 = ml::DevGraph::getRootWidth() / 3;
            int y3 = ml::DevGraph::getRootHeight() - 30;
            fw::debug::drawLine2D(mm::Pnt<int>(x2, 30), mm::Pnt<int>(x3, y3), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
            fw::debug::drawLine2D(mm::Pnt<int>(x2 + 1, 31), mm::Pnt<int>(x3 + 1, y3 + 1),
                                  mm::Col4(0.0f, 0.0f, 0.0f, 1.0f));
            x2 = ml::DevGraph::getRootWidth() * 2 / 3;
            x3 = ml::DevGraph::getRootWidth() * 2 / 3;
            y3 = ml::DevGraph::getRootHeight() - 30;
            fw::debug::drawLine2D(mm::Pnt<int>(x2, 30), mm::Pnt<int>(x3, y3), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
            fw::debug::drawLine2D(mm::Pnt<int>(x2 + 1, 31), mm::Pnt<int>(x3 + 1, y3 + 1),
                                  mm::Col4(0.0f, 0.0f, 0.0f, 1.0f));
        }
    }
}

void DebugManager::playMessage(const char* format, ...) {
    char buffer[512];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    m_message = buffer;
    m_messageTime = 90;
    m_flags |= 2;
}

bool DebugManager::isMovieDebug() const {
    return (m_flags >> 16) & 1;
}

mm::Vec2 CharaSetTar::calcLensUV(const mm::Vec3& from, const mm::Vec3& to) {
    // brings an angle within pi of center
    auto wrap = [](float r, float center) {
        while (r < center - 3.14159274f) {
            r += 6.28318548f;
        }
        while (r > center + 3.14159274f) {
            r -= 6.28318548f;
        }
        return r;
    };
    float fromYaw = -::atan2f(from.x, -from.z);
    float fromPitch = ::atan2f(from.y, ::sqrtf(from.x * from.x + from.z * from.z));
    float toYaw = -::atan2f(to.x, -to.z);
    float toPitch = ::atan2f(to.y, ::sqrtf(to.x * to.x + to.z * to.z));
    while (toPitch < fromPitch - 3.14159274f) { toPitch += 6.28318548f; }
    while (fromPitch + 3.14159274f < toPitch) { toPitch -= 6.28318548f; }
    while (toYaw < fromYaw - 3.14159274f) { toYaw += 6.28318548f; }
    while (fromYaw + 3.14159274f < toYaw) { toYaw -= 6.28318548f; }
    float pitch = toPitch - fromPitch;
    float yaw = toYaw - fromYaw;
    pitch = wrap(pitch, 0.0f);
    yaw = wrap(yaw, 0.0f);
    mm::Vec2 uv(yaw / LENS_LIMIT.y, pitch / LENS_LIMIT.x);
    mm::clampSelf(uv.x, -1.0f, 1.0f);
    mm::clampSelf(uv.y, -1.0f, 1.0f);
    return uv;
}

void CharaSetTar::term() {
    if (m_flags & 1) {
        idle();
        m_flags &= ~1;
    }
}

void CharaSetIdle::init() {
    m_step = 0;
}

int CharaSetIdle::update(const ICmd::Param& param) {
    gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle);
    if (obj != nullptr && param.m_frame <= 0) {
        int id = param.m_param.val(1).getS32();
        const char* stat = reinterpret_cast<const char*>(Bdat::getValCheck(Bdat::getFP("EVT_idletype"), "stat", id, 7));
        if (gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM)) {
            anim->setState(stat);
        }
        m_dys->resetDynamics(0);
        m_id = id;
    }
    return true;
}

void CharaPlayHead::init() {
    m_flags = 0;
}

int CharaPlayHead::update(const ICmd::Param& param) {
    if (gf::GfObjUtil::getObj(m_handle) == nullptr) {
        return 1;
    }
    float step = static_cast<CharaObj*>(param.m_param.val(0).getUserdata())->m_frameInfo.m_frameStep;
    if (param.m_frame <= 0) {
        play(param.m_param.val(1).getS32(), param.m_param.val(2).getF32(), param.m_param.val(3).getBool(),
             param.m_param.val(4).getBool(), param.m_param.val(5).getF32(), param.m_param.val(6).getF32());
    }
    if (!(m_flags & 2)) {
        m_time -= step;
        if (m_time < 0.0f) {
            idle();
            return 1;
        }
    }
    return 2;
}

void CharaPlayHead::term() {
    idle();
}

int CharaPlayFacial::update(const ICmd::Param& param) {
    if (gf::GfObjUtil::getObj(m_handle) == nullptr) {
        return 1;
    }
    float step = static_cast<CharaObj*>(param.m_param.val(0).getUserdata())->m_frameInfo.m_frameStep;
    if (param.m_frame <= 0) {
        play(param.m_param.val(1).getS32(), param.m_param.val(2).getF32(), param.m_param.val(3).getS32(),
             param.m_param.val(4).getF32(), param.m_param.val(5).getS32(), param.m_param.val(6).getF32(),
             param.m_param.val(7).getS32(), param.m_param.val(8).getF32(), param.m_param.val(9).getF32(),
             param.m_param.val(10).getF32());
    }
    if (!(m_flags & 2)) {
        m_time -= step;
        if (m_time < 0.0f) {
            idle();
            return 1;
        }
    }
    return 2;
}

void CharaPlayFacial::init() {
    m_flags = 0;
}

void CharaPlayFacial::term() {
    idle();
}

void CharaPlayWink::init() {
    m_flags = 0;
}

ObjectChara* ObjectManager::getChara(unsigned int id) {
    updateCurrent();
    Object* category = m_current->m_categories[0];
    if (category) {
        Object* obj = category->m_child;
        if (id != 0 && obj != nullptr) {
            unsigned int n = id - 1;
            do {
                obj = obj->m_next;
            } while (obj != nullptr && n-- != 0);
        }
        return static_cast<ObjectChara*>(obj);
    }
    return nullptr;
}

Object* ObjectManager::searchByID(unsigned int type, unsigned int id) {
    if (m_current) {
        Object* category = m_current->m_categories[0];
        if (category) {
            for (Object* obj = category->m_child; obj; obj = obj->m_next) {
                if (obj->m_type == 2) {
                    gf::GfObjAcc acc(static_cast<ObjectChara*>(obj)->m_chara->m_gfHandle);
                    if (acc.getType() == type && acc.getBdatId() == id) {
                        return obj;
                    }
                }
            }
        }
    }
    return nullptr;
}

void CharaPlayWink::term() {
    idle();
}

ObjectLight::ObjectLight(const char* name, unsigned int id) : Object(static_cast<OBJTYPE>(5), name) {
    m_light = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) LightObj(id);
}

ObjectLight::~ObjectLight() {
    if (m_light) {
        delete m_light;
        m_light = nullptr;
    }
}

void ObjectLight::update() {
    const FrameInfo& info = mm::mtl::Singleton<FrameManager>::getPtr()->frameInfo();
    LightObj* light = m_light;
    if (light->m_lgt) {
        light->m_lgt->setPos(light->m_pos);
        light->m_lgt->setRot(light->m_rot);
        light->m_life -= info.m_frameStep;
        if (light->m_life < 0.0f) {
            light->clear();
        }
    }
}

void ObjectLight::render(const mm::Col4&) {
    if (mm::mtl::Singleton<LightManager>::getPtr()->isLightDisp()) {
        int x = ml::DevGraph::getRootWidth() - 250;
        m_light->render(x, m_light->m_id * 80 + 300);
    }
}

void ObjectLight::play(const char* name, float frame) {
    m_light->play(name, frame);
}

void ObjectLight::setPosAxis(const PosAxis& pos) {
    m_pos = pos;
    LightObj* light = m_light;
    light->m_pos = mm::mtl::Singleton<DataManager>::getPtr()->axis2pos(pos.m_type, pos.m_value.x, pos.m_value.y,
                                                                        pos.m_value.z);
}

void ObjectLight::setRotAxis(const RotAxis& rot) {
    m_rot = rot;
    LightObj* light = m_light;
    const mm::Vec3& pos = light->m_pos;
    light->m_rot = rot.calcRot(pos);
}

ObjectCamera::ObjectCamera(const char* name, unsigned int id)
    : Object(static_cast<OBJTYPE>(3), name), m_cam(nullptr), pad_70(id), pad_4e0(0), pad_4e4(0) {
    CamObj* cam = mm::mtl::Singleton<CamManager>::getPtr()->createCam(id);
    m_cam = cam;
    m_pos = PosAxis(1, m_cam->m_pos);
    m_tar = TarAxis(1, m_cam->m_tar);
}

// the camera is removed from CamManager's list (the current one cleared while its pad_64 is 0) and deleted
ObjectCamera::~ObjectCamera() {
    CamManager* mgr = mm::mtl::Singleton<CamManager>::getPtr();
    CamObj* cam = m_cam;
    for (CamObj** it = mgr->m_list.m_cams.begin(); it != mgr->m_list.m_cams.end(); ++it) {
        if (*it == cam) {
            if (cam->pad_64 == 0) {
                mgr->m_cur = nullptr;
            }
            delete cam;
            mgr->m_list.m_cams.erase(it);
            break;
        }
    }
    m_cam = nullptr;
}

void CamObj::end() {
    m_cmdQueue.eraseAll();
    m_motion.stop();
    ml::DrMan::get()->m_reserved = -1;
}

void ObjectCamera::end() {
    if (m_cam) {
        m_cam->end();
    }
}

void ObjectCamera::update() {
    const FrameInfo& info = mm::mtl::Singleton<FrameManager>::getPtr()->frameInfo();
    m_cam->update(info);
    if (pad_70 == 0 && mm::mtl::Singleton<DebugManager>::getPtr()->testFlag(13) &&
        (mm::mtl::Singleton<CamManager>::getPtr()->m_list.m_reserved14 & 2)) {
        updateSyncFreeCam();
    }
}

void ObjectCamera::render(const mm::Col4&) {
    SeqManager::getPtr();
}

void ObjectCamera::tail() {
    m_cam->tail();
}

void ObjectCamera::fn_71001213B0(float fov, CV_TYPE type) {
    CamObj* cam = m_cam;
    cam->changeActive(&cam->m_hands);
    cam->m_hands.setFov(fov, type);
}

void ObjectCamera::fn_71001214A0(float rotZ, CV_TYPE type) {
    CamObj* cam = m_cam;
    cam->changeActive(&cam->m_hands);
    cam->m_hands.setRotZ(rotZ, type);
}

bool ObjectCamera::OnBouRectSelect(const IBouCallback::SelectParam&) {
    return false;
}

void ObjectCamera::OnBouRender(const IBouCallback::RenderParam&) {
    if (SeqManager::getPtr()->m_info.pad_54 < 3 && pad_70 == 0) {
        int x = ml::DevGraph::getRootWidth() - 415;
        CamObj* cam = m_cam;
        const mm::Vec3& pos = cam->m_pos;
        const mm::Vec3& tar = cam->m_tar;
        float dx = tar.x - pos.x;
        float dy = tar.y - pos.y;
        float dz = tar.z - pos.z;
        mm::Vec3 rot;
        rot.y = -atan2f(dx, -dz);
        rot.x = atan2f(dy, sqrtf(dx * dx + dz * dz));
        rot.z = cam->m_rotZ;
        ObjectUtil::drawCameraInfo(x, 120, pos, tar, rot, m_cam->m_fov, m_cam->pad_8);
    }
}

void ObjectCamera::OnManiRender(IManiCallback::RenderParam&) {
    SeqManager::getPtr();
}

void ObjectPartyList::init() {
    gf::GF_OBJ_HANDLE* leader = gf::GfGameManager::getPartyLeaderDriver();
    gf::GF_OBJ_HANDLE* dr[3];
    gf::GF_OBJ_HANDLE* bl[3];
    for (int i = 0; i < 3; i++) {
        dr[i] = gf::GfGameParty::getHandleDriver(i, static_cast<gf::PTPOS>(0));
        gf::GF_OBJ_HANDLE* blade = gf::GfGameParty::getHandleBlade(i, -1, true);
        bl[i] = gf::GfGameUtil::isDummyBlade(blade) ? reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) : blade;
    }
    s_drlist.clear();
    s_bllist.clear();
    for (int i = 0; i < 3; i++) {
        if (dr[i] == leader && dr[i] != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) &&
            !gf::GfGameEvent::isLeaderCharaNG(gf::GfObjAcc(dr[i]).getBdatId())) {
            s_drlist.push_back(dr[i]);
            s_bllist.push_back(bl[i]);
        }
    }
    for (int i = 0; i < 3; i++) {
        if (dr[i] != leader && dr[i] != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) &&
            !gf::GfGameEvent::isLeaderCharaNG(gf::GfObjAcc(dr[i]).getBdatId())) {
            s_drlist.push_back(dr[i]);
            s_bllist.push_back(bl[i]);
        }
    }
    for (int i = 0; i < 3; i++) {
        if (dr[i] != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) &&
            gf::GfGameEvent::isLeaderCharaNG(gf::GfObjAcc(dr[i]).getBdatId())) {
            s_drlist.push_back(dr[i]);
            s_bllist.push_back(bl[i]);
        }
    }
    for (int i = 0; i < 3; i++) {
        if (dr[i] == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            s_drlist.push_back(dr[i]);
            s_bllist.push_back(bl[i]);
        }
    }
}

// the party leader's driver row: 1 while the event has no party (or the leader slot is empty)
unsigned int ObjectPartyList::getLeaderDriverId() const {
    if (s_drlist.empty()) {
        return 1;
    }
    gf::GF_OBJ_HANDLE* leader = s_drlist[0];
    if (leader == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return 1;
    }
    return gf::GfObjAcc(leader).getBdatId();
}

Object::~Object() {
    Object* child = m_child;
    while (child) {
        Object* next = child->m_next;
        delete child;
        child = next;
    }
}

ObjectTree::ObjectTree(const char* name) : Object(static_cast<OBJTYPE>(1), name) {}

ObjectTree::~ObjectTree() {}

Object* Object::searchByPath(const char* path) {
    unsigned long len = strlen(m_name.m_str);
    if (len <= strlen(path) && memcmp(path, m_name.m_str, len) == 0) {
        if (strcmp(path, m_name.m_str) == 0) {
            return this;
        }
        char buf[512];
        char* rest = nullptr;
        strcpy(buf, path);
        strtok_r(buf, "/", &rest);
        for (Object* child = m_child; child; child = child->m_next) {
            Object* found = child->searchByPath(rest);
            if (found) {
                return found;
            }
        }
    }
    return nullptr;
}

CamHands::CamHands(bool focal) : CamBase(focal), m_flags(0) {}

void CamHands::update(const FrameInfo& info) {
    float step = info.m_step;
    if (m_flags & 1) {
        calcFollowPos();
    }
    if (m_anmPos.m_flags & 2) {
        m_anmPos.update(step);
        m_pos = m_anmPos.m_value;
    }
    if (m_flags & 6) {
        calcFollowTar();
    }
    if (m_anmTar.m_flags & 2) {
        m_anmTar.update(step);
        m_tar = m_anmTar.m_value;
    }
    if (m_anmFov.m_flags & 2) {
        m_anmFov.update(step);
        m_focalLength = m_anmFov.m_value;
    }
    if (m_anmRotZ.m_flags & 2) {
        m_anmRotZ.update(step);
        m_roll = m_anmRotZ.m_value;
    }
}

void CamHands::calcFollowPos() {
    for (unsigned long i = 0; i < m_posKeys.size(); i++) {
        const PosAxis& pos = m_posKeys[i];
        mm::Vec3 value = mm::mtl::Singleton<DataManager>::getPtr()->axis2pos(pos.m_type, pos.m_value.x, pos.m_value.y,
                                                                               pos.m_value.z);
        if (m_anmPos.m_values.size() > i) {
            m_anmPos.m_values[i] = value;
        }
    }
}

void CamHands::calcFollowTar() {
    for (unsigned long i = 0; i < m_tarKeys.size(); i++) {
        const TarAxis& tar = m_tarKeys[i];
        mm::Vec3 value = mm::mtl::Singleton<DataManager>::getPtr()->axis2tar(tar.m_type, tar.m_value.x, tar.m_value.y,
                                                                               tar.m_value.z, m_pos);
        if (m_anmTar.m_values.size() > i) {
            m_anmTar.m_values[i] = value;
        }
    }
}

void CamHands::setPos(PosAxis const& pos, CV_TYPE type) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    mm::Vec3 value = mm::mtl::Singleton<DataManager>::getPtr()->axis2pos(pos.m_type, pos.m_value.x, pos.m_value.y,
                                                                           pos.m_value.z);
    m_pos = value;
    m_anmPos.clear();
    m_anmPos.append(0.0f, value, static_cast<CV_TYPE>(0));
    m_anmPos.pad_58 = type;
    m_posKeys.clear();
    m_posKeys.push_back(pos);
}

void CamHands::addAnmPos(float time, PosAxis const& pos, CV_TYPE type) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    mm::Vec3 value = mm::mtl::Singleton<DataManager>::getPtr()->axis2pos(pos.m_type, pos.m_value.x, pos.m_value.y,
                                                                           pos.m_value.z);
    m_anmPos.append(time, value, type);
    m_posKeys.push_back(pos);
}

void CamHands::insertAnmPos(unsigned long index, PosAxis const& pos) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    mm::Vec3 value = mm::mtl::Singleton<DataManager>::getPtr()->axis2pos(pos.m_type, pos.m_value.x, pos.m_value.y,
                                                                           pos.m_value.z);
    if (index < m_anmPos.m_values.size()) {
        m_anmPos.m_values.begin()[index] = value;
    }
    if (index < m_posKeys.size()) {
        m_posKeys.begin()[index] = pos;
    }
}

void CamHands::setTar(TarAxis const& tar, CV_TYPE type) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    const mm::Vec3& pos = m_pos;
    mm::Vec3 value = mm::mtl::Singleton<DataManager>::getPtr()->axis2tar(tar.m_type, tar.m_value.x, tar.m_value.y,
                                                                           tar.m_value.z, pos);
    m_tar = value;
    m_anmTar.clear();
    m_anmTar.append(0.0f, value, static_cast<CV_TYPE>(0));
    m_anmTar.pad_58 = type;
    m_tarKeys.clear();
    m_tarKeys.push_back(tar);
    bool follow = tar.m_type == 4 || tar.m_type == 5;
    if (follow) {
        m_flags |= 4;
    } else {
        m_flags &= ~4;
    }
}

void CamHands::addAnmTar(float time, TarAxis const& tar, CV_TYPE type) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    const mm::Vec3& pos = m_pos;
    mm::Vec3 value = mm::mtl::Singleton<DataManager>::getPtr()->axis2tar(tar.m_type, tar.m_value.x, tar.m_value.y,
                                                                           tar.m_value.z, pos);
    m_anmTar.append(time, value, type);
    m_tarKeys.push_back(tar);
    bool follow = tar.m_type == 4 || tar.m_type == 5;
    if (follow) {
        m_flags |= 4;
    } else {
        m_flags &= ~4;
    }
}

void CamHands::insertAnmTar(unsigned long index, TarAxis const& tar) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    const mm::Vec3& pos = m_pos;
    mm::Vec3 value = mm::mtl::Singleton<DataManager>::getPtr()->axis2tar(tar.m_type, tar.m_value.x, tar.m_value.y,
                                                                           tar.m_value.z, pos);
    if (index < m_anmTar.m_values.size()) {
        m_anmTar.m_values.begin()[index] = value;
    }
    if (index < m_tarKeys.size()) {
        m_tarKeys.begin()[index] = tar;
    }
    bool follow = tar.m_type == 4 || tar.m_type == 5;
    if (follow) {
        m_flags |= 4;
    } else {
        m_flags &= ~4;
    }
}

void CamHands::setFov(float fov, CV_TYPE type) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    m_focalLength = fov;
    m_anmFov.clear();
    m_anmFov.append(0.0f, fov, static_cast<CV_TYPE>(0));
    m_anmFov.pad_58 = type;
    pad_a70.clear();
    pad_a70.push_back(fov);
}

void CamHands::addAnmFov(float time, float fov, CV_TYPE type) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    m_anmFov.append(time, fov, type);
    pad_a70.push_back(fov);
}

void CamHands::setRotZ(float rotZ, CV_TYPE type) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    m_roll = rotZ;
    m_anmRotZ.clear();
    m_anmRotZ.append(0.0f, rotZ, static_cast<CV_TYPE>(0));
    m_anmRotZ.pad_58 = type;
    pad_ab8.clear();
    pad_ab8.push_back(rotZ);
}

void CamHands::addAnmRotZ(float time, float rotZ, CV_TYPE type) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    m_anmRotZ.append(time, rotZ, type);
    pad_ab8.push_back(rotZ);
}

CamMotion::CamMotion(bool focal, bool flag) : CamBase(focal), m_flags(0), pad_48(nullptr), pad_50(nullptr) {
    m_flags = (m_flags & ~1u) | flag;
}

CamMotion::~CamMotion() {
    stop();
}

void CamMotion::stop() {
    m_player.stop();
    m_playerEff.stop();
    if (m_flags & 1) {
        if (pad_48 != nullptr) {
            mm::mtl::Singleton<MotstmManager>::getPtr()->free(pad_48);
        }
        if (pad_50 != nullptr) {
            mm::mtl::Singleton<MotstmManager>::getPtr()->free(pad_50);
        }
    }
    pad_48 = nullptr;
    pad_50 = nullptr;
    m_flags &= ~6;
    fw::RenderParam::fn_710018FFB0(false);
    fw::RenderParam::fn_7100190010(0.0f);
}

void CamMotion::update(const FrameInfo& info) {
    if (m_flags & 2) {
        m_player.update(info.m_step);
    }
    if (m_flags & 4) {
        m_playerEff.update(info.m_step);
    }
}

// the interface is pushed onto its camera layer when enabled, popped when disabled (only on a change)
int CamObj::SetEnable::update(const ICmd::Param& param) {
    unsigned int index = param.m_param.val(0).getS32();
    bool enable = param.m_param.val(1).getBool();
    CamInterface* cam = mm::mtl::Singleton<CamManager>::getPtr()->m_interfaces[index];
    if (enable) {
        if (!cam->pad_ac) {
            (fw::CameraManager::get()->m_layers + static_cast<unsigned int>(cam->m_type))->push(cam->m_self, 0.0f);
        }
        cam->pad_ac = true;
    } else {
        if (cam->pad_ac) {
            (fw::CameraManager::get()->m_layers + static_cast<unsigned int>(cam->m_type))->pop(cam->m_self, 0.0f);
        }
        cam->pad_ac = false;
    }
    return 1;
}

int CamObj::SetTargetPos::update(const ICmd::Param& param) {
    unsigned int index = param.m_param.val(0).getS32();
    mm::Vec3 pos(param.m_param.val(1).getF32(), param.m_param.val(2).getF32(), param.m_param.val(3).getF32());
    mm::Vec3 tar(param.m_param.val(4).getF32(), param.m_param.val(5).getF32(), param.m_param.val(6).getF32());
    float roll = param.m_param.val(7).getF32();
    CamInterface* cam = mm::mtl::Singleton<CamManager>::getPtr()->m_interfaces[index];
    cam->pad_b0 = roll;
    cam->setLookAt(pos, tar, roll);
    return 1;
}

// the angle is converted from a focal length (mm, 25.39 mm film) when the third value is set; at least 5 degrees
int CamObj::SetFov::update(const ICmd::Param& param) {
    unsigned int index = param.m_param.val(0).getS32();
    float fov = param.m_param.val(1).getF32();
    if (param.m_param.val(2).getBool()) {
        fov = atanf(25.39f / (fov + fov));
        fov = (fov + fov) * 180.0f / 3.1415f;
    }
    CamInterface* cam = mm::mtl::Singleton<CamManager>::getPtr()->m_interfaces[index];
    cam->m_fov = fmaxf(fov, 5.0f);
    return 1;
}

int CamObj::SetNearfar::update(const ICmd::Param& param) {
    unsigned int index = param.m_param.val(0).getS32();
    float nearClip = param.m_param.val(1).getF32();
    float farClip = param.m_param.val(2).getF32();
    CamInterface* cam = mm::mtl::Singleton<CamManager>::getPtr()->m_interfaces[index];
    cam->m_nearClip = nearClip;
    cam->m_farClip = farClip;
    return 1;
}

CamObj::~CamObj() {
    CamInterface* cam = mm::mtl::Singleton<CamManager>::getPtr()->m_interfaces[pad_64];
    if (cam != nullptr) {
        cam->m_reserveda8 = false;
    }
    changeActive(nullptr);
    m_cmdQueue.update();
    m_cmdQueue.update();
}

// the camera that leaves gets a SetEnable(false), the one that comes a SetEnable(true); m_field's needs none
void CamObj::changeActive(CamBase* cam) {
    if (m_activeCam != cam) {
        if (m_activeCam != nullptr && m_activeCam != &m_field) {
            CmdParam param;
            param.val(0).setS32(pad_64);
            param.val(1).setBool(false);
            m_cmdQueue.push_back(&m_setEnable, param);
        }
        m_activeCam = cam;
        if (cam != nullptr && cam != &m_field) {
            CmdParam param;
            param.val(0).setS32(pad_64);
            param.val(1).setBool(true);
            m_cmdQueue.push_back(&m_setEnable, param);
        }
        ml::DrMan* drMan = ml::DrMan::get();
        drMan->m_reserved = pad_64;
    }
}

// the active camera's view is copied in and, unless it is m_field or CamManager's free camera runs, queued to the
// interface as SetTargetPos, SetFov and SetNearfar commands
void CamObj::update(const FrameInfo& info) {
    if (m_activeCam && info.m_step > 0.0f) {
        m_activeCam->update(info);
        CamBase* cam = m_activeCam;
        float px = cam->m_pos.x;
        float py = cam->m_pos.y;
        float pz = cam->m_pos.z;
        float tx = cam->m_tar.x;
        float ty = cam->m_tar.y;
        float tz = cam->m_tar.z;
        float fov = cam->m_focalLength;
        float roll = cam->m_roll;
        float nearClip = cam->m_near;
        float farClip = cam->m_far;
        m_pos.x = px;
        m_pos.y = py;
        m_pos.z = pz;
        m_tar.x = tx;
        m_tar.y = ty;
        m_tar.z = tz;
        m_fov = fov;
        m_rotZ = roll;
        m_near = nearClip;
        m_far = farClip;
        if (cam != &m_field && !(mm::mtl::Singleton<CamManager>::getPtr()->m_list.m_reserved14 & 2)) {
            CmdParam param;
            param.val(0).setS32(pad_64);
            param.val(1).setF32(px);
            param.val(2).setF32(py);
            param.val(3).setF32(pz);
            param.val(4).setF32(tx);
            param.val(5).setF32(ty);
            param.val(6).setF32(tz);
            param.val(7).setF32(roll);
            m_cmdQueue.push_back(&m_setTargetPos, param);
            param.val(0).setS32(pad_64);
            param.val(1).setF32(fov);
            param.val(2).setBool(pad_8);
            m_cmdQueue.push_back(&m_setFov, param);
            param.val(0).setS32(pad_64);
            param.val(1).setF32(nearClip);
            param.val(2).setF32(farClip);
            m_cmdQueue.push_back(&m_setNearfar, param);
        }
    }
}

void CamObj::render(const mm::Col4& col) {
    if (m_activeCam) {
        m_activeCam->render(col);
    }
}

void CamObj::tail() {
    if (m_activeCam) {
        m_cmdQueue.update();
    }
}

void CamManager::loadResource(const char* name) {
    if (m_list.m_reserved10 & 1) {
        return;
    }
    mm::mtl::Singleton<ResManager>::getPtr()->load(mm::mtl::Singleton<Extend>::getPtr()->eva(name), nullptr, false);
}

// the camera of id 0 becomes the current one
CamObj* CamManager::createCam(unsigned int id) {
    CamObj* cam = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
        CamObj(id, (m_list.m_reserved10 >> 2) & 1, m_list.m_reserved10 & 1);
    m_list.m_cams.push_back(cam);
    if (id == 0) {
        m_cur = cam;
    }
    return cam;
}

void CamManager::setFocal(bool focal) {
    if (focal) {
        m_list.m_reserved10 |= 4;
    } else {
        m_list.m_reserved10 &= ~4;
    }
}

bool CharaUtil::checkStat(gf::GfObj* obj, const char* stat) {
    const char* name;
    if (gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM)) {
        name = anim->getStateName() ? anim->getStateName() : "";
    } else if (gf::GfComAsm* com = obj->getComponent<gf::GfComAsm>(gf::GFCOM_SLOT_ANIM)) {
        name = com->getStateName(static_cast<gf::AnimLayer>(0)) ? com->getStateName(static_cast<gf::AnimLayer>(0)) : "";
    } else {
        return false;
    }
    return strcmp(name, stat) == 0;
}

bool CharaUtil::checkStat(gf::GfObj* obj, const char* stat, const char* stat2) {
    if (gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM)) {
        const char* name = anim->getStateName() ? anim->getStateName() : "";
        return strcmp(name, stat) == 0 || strcmp(name, stat2) == 0;
    }
    if (gf::GfComAsm* com = obj->getComponent<gf::GfComAsm>(gf::GFCOM_SLOT_ANIM)) {
        const char* name = com->getStateName(static_cast<gf::AnimLayer>(0)) ? com->getStateName(static_cast<gf::AnimLayer>(0)) : "";
        return strcmp(name, stat) == 0 || strcmp(name, stat2) == 0;
    }
    return false;
}

bool CharaUtil::checkStatSeries(gf::GfObj* obj, const char* stat) {
    const char* name;
    if (gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM)) {
        name = anim->getStateName() ? anim->getStateName() : "";
    } else if (gf::GfComAsm* com = obj->getComponent<gf::GfComAsm>(gf::GFCOM_SLOT_ANIM)) {
        name = com->getStateName(static_cast<gf::AnimLayer>(0)) ? com->getStateName(static_cast<gf::AnimLayer>(0)) : "";
    } else {
        return false;
    }
    return strstr(name, stat) != nullptr;
}

bool CharaUtil::isActionBusy(gf::GfObj* obj) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkip()) {
        return false;
    }
    // bit 3 of the mode flags: 1.0.0 names it seamless action
    if (!(mm::mtl::Singleton<CharaManager>::getPtr()->getModeFlags() & 8)) {
        return false;
    }
    return !checkStatSeries(obj, "S_idle");
}

void CharaUtil::setStat(gf::GfObj* obj, const char* stat) {
    if (gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM)) {
        anim->setState(stat);
    }
}

void CharaUtil::execCmd(gf::GfObj* obj, const char* cmd, const char* stat, const char* unless) {
    if (gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM)) {
        anim->execCmd(cmd);
        const char* name = anim->getStateName() ? anim->getStateName() : "";
        if (strcmp(name, unless) != 0) {
            anim->setState(stat);
        }
    }
}

void CharaUtil::setGravity(gf::GF_OBJ_HANDLE* handle, bool on) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    gf::GfObjAcc acc(handle);
    acc.setGravity(on);
    acc.setCollisionGround(on);
}

}  // namespace event

#include "classes/event/ModelManager.h"

namespace event {

const char* LightManager::OFF_PATH = "event/offlgt/offlgt01";

void LightManager::loadOffScrLight(unsigned int) {
    mm::mtl::Singleton<ResManager>::getPtr()->load(mm::mtl::Singleton<Extend>::getPtr()->lgt(OFF_PATH), nullptr, false);
}

void CharaObj::createGhost() {
    if (!mm::mtl::Singleton<CharaManager>::getPtr()->isStreamMode()) {
        m_ghost = mm::mtl::Singleton<ModelManager>::getPtr()->createModel(m_modelId);
    }
    m_state = 6;
}

void CharaObj::playWink(int a, float b, bool c, float d, float e, int f, bool g, bool h) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    m_cmdQueue1.erase(&m_playWink);
    CmdParam param;
    param.val(0).setUserdata(this);
    param.val(1).setS32(a);
    param.val(2).setF32(b);
    param.val(3).setBool(c);
    param.val(4).setF32(d);
    param.val(5).setF32(e);
    param.val(6).setS32(f);
    param.val(7).setBool(g);
    param.val(8).setBool(h);
    m_cmdQueue1.push_back(&m_playWink, param);
}

// run by CharaObj::tail (not written yet). The destructor is not instantiated explicitly: the CharaObj constructor
// builds the table, and an explicit instantiation would make D1 an alias of D2 that D0 cannot inline
template void CmdQueue<5, 0>::update();

}  // namespace event

#include "ml/ScnCamUtil.h"

namespace event {

void CharaPlayAction::render(const mm::Vec3& pos, float height) {
    if (!(m_flags & 4) || gf::GfObjUtil::getObj(m_handle) == nullptr) {
        return;
    }
    mm::Vec3 head;
    head.x = pos.x;
    head.y = pos.y + height + 0.2f;
    head.z = pos.z;
    mm::Vec3 screen;
    if (!ml::ScnCamUtil::getScreenPos(screen, Manager::get()->m_scn->getCam(-1), head)) {
        return;
    }
    int x = screen.x;
    int y = screen.y;
    fw::debug::drawSquare2D(mm::Rect<int>(x - 80, y - 60, 160, 40), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<int>(x - 80, y - 60, 160, 40), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    int textX = x - 75;
    int textY = y - 55;
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(textX, textY, "[ACTION]");
    if (m_flags & 0x20) {
        fw::debug::drawFont(x - 5, textY, "life(\u221e)");
    } else {
        fw::debug::drawFont(x - 5, textY, "life(%.1f)", m_time);
    }
    fw::debug::drawFont(x - 70, y - 40, m_name);
}

void CharaPlayActionAuto::render(const mm::Vec3& pos, float height) {
    if (!(m_flags & 2) || gf::GfObjUtil::getObj(m_handle) == nullptr) {
        return;
    }
    mm::Vec3 head;
    head.x = pos.x;
    head.y = pos.y + height + 0.2f;
    head.z = pos.z;
    mm::Vec3 screen;
    if (!ml::ScnCamUtil::getScreenPos(screen, Manager::get()->m_scn->getCam(-1), head)) {
        return;
    }
    int x = screen.x;
    int y = screen.y;
    fw::debug::drawSquare2D(mm::Rect<int>(x - 80, y - 60, 160, 40), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<int>(x - 80, y - 60, 160, 40), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    int textX = x - 75;
    int textY = y - 55;
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(textX, textY, "[ACTION_AUTO]");
    fw::debug::drawFont(x, textY, "life(%.1f)", m_time);
    fw::debug::drawFont(x - 70, y - 40, "TALK");
}

void CharaPlayMotion::render(const mm::Vec3& pos, float height) {
    if (m_data == nullptr || gf::GfObjUtil::getObj(m_handle) == nullptr) {
        return;
    }
    mm::Vec3 head;
    head.x = pos.x;
    head.y = pos.y + height + 0.2f;
    head.z = pos.z;
    mm::Vec3 screen;
    if (!ml::ScnCamUtil::getScreenPos(screen, Manager::get()->m_scn->getCam(-1), head)) {
        return;
    }
    int x = screen.x;
    int y = screen.y;
    fw::debug::drawSquare2D(mm::Rect<int>(x - 80, y - 60, 220, 40), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<int>(x - 80, y - 60, 220, 40), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    int textX = x - 75;
    int textY = y - 55;
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(textX, textY, "[MOTION]");
    if (m_flags & 8) {
        fw::debug::drawFont(x + 35, textY, "life(\u221e)");
    } else {
        fw::debug::drawFont(x + 35, textY, "life(%.1f)", m_time);
    }
    fw::debug::drawFont(x - 70, y - 40, mm::mtl::Singleton<Extend>::getPtr()->filename(m_name));
}

void CharaPlayMotionABC::render(const mm::Vec3& pos, float height) {
    if (!(m_flags & 1) || gf::GfObjUtil::getObj(m_handle) == nullptr) {
        return;
    }
    mm::Vec3 head;
    head.x = pos.x;
    head.y = pos.y + height + 0.2f;
    head.z = pos.z;
    mm::Vec3 screen;
    if (!ml::ScnCamUtil::getScreenPos(screen, Manager::get()->m_scn->getCam(-1), head)) {
        return;
    }
    int x = screen.x;
    int y = screen.y;
    fw::debug::drawSquare2D(mm::Rect<int>(x - 80, y - 60, 220, 40), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<int>(x - 80, y - 60, 220, 40), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    int textX = x - 75;
    int textY = y - 55;
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(textX, textY, "[MOTION_ABC]");
    fw::debug::drawFont(x + 35, textY, "life(%.1f)", m_time);
    if (m_phase >= 1 && m_phase <= 3 && m_names[m_phase - 1][0] != '\0') {
        fw::debug::drawFont(x - 70, y - 40, mm::mtl::Singleton<Extend>::getPtr()->filename(m_names[m_phase - 1]));
    }
}

void CharaPlayHead::render(const mm::Vec3& pos, float height) {
    if (!(m_flags & 1)) {
        return;
    }
    mm::Vec3 screen;
    const ml::ScnObjCam* cam = Manager::get()->m_scn->getCam(-1);
    mm::Vec3 head;
    head.x = pos.x;
    head.y = pos.y + height + 0.2f;
    head.z = pos.z;
    if (!ml::ScnCamUtil::getScreenPos(screen, cam, head)) {
        return;
    }
    int x = screen.x;
    int y = screen.y;
    fw::debug::drawSquare2D(mm::Rect<int>(x + 100, y - 90, 225, 80), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<int>(x + 100, y - 90, 225, 80), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    int textX = x + 105;
    int textY = y - 85;
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(textX, textY, "HEAD");
    fw::debug::drawFont(x + 110, y - 65, "head:");
    if (m_flags & 2) {
        fw::debug::drawFont(x + 170, y - 65, "life(\u221e)");
    } else {
        fw::debug::drawFont(x + 170, y - 65, "life(%.1f)", m_time);
    }
    fw::debug::drawFont(x + 110, y - 50, "head:");
    fw::debug::drawFont(x + 170, y - 50, m_name);
    fw::debug::drawFont(x + 110, y - 35, "blend:");
    fw::debug::drawFont(x + 170, y - 35, "%d>LOOP>%d", static_cast<int>(m_blendIn), static_cast<int>(m_blendOut));
}

void CharaPlayFacial::render(const mm::Vec3& pos, float height) {
    if (!(m_flags & 1)) {
        return;
    }
    mm::Vec3 screen;
    const ml::ScnObjCam* cam = Manager::get()->m_scn->getCam(-1);
    mm::Vec3 head;
    head.x = pos.x;
    head.y = pos.y + height + 0.2f;
    head.z = pos.z;
    if (!ml::ScnCamUtil::getScreenPos(screen, cam, head)) {
        return;
    }
    int x = screen.x;
    int y = screen.y;
    fw::debug::drawSquare2D(mm::Rect<int>(x + 100, y, 225, 140), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<int>(x + 100, y, 225, 140), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    int textX = x + 105;
    int textY = y + 5;
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(textX, textY, "FACIAL");
    if (m_flags & 2) {
        fw::debug::drawFont(x + 245, textY, "life(\u221e)");
    } else {
        fw::debug::drawFont(x + 245, textY, "life(%.1f)", m_time);
    }
    fw::debug::drawFont(x + 110, y + 25, "seat:");
    fw::debug::drawFont(x + 170, y + 25, m_seat);
    fw::debug::drawFont(x + 110, y + 40, "priset:");
    fw::debug::drawFont(x + 170, y + 40, m_preset);
    fw::debug::drawFont(x + 110, y + 60, "brow:");
    fw::debug::drawFont(x + 170, y + 60, m_brow);
    fw::debug::drawFont(x + 290, y + 60, "%.1f", m_browValue);
    fw::debug::drawFont(x + 110, y + 75, "eye:");
    fw::debug::drawFont(x + 170, y + 75, m_eye);
    fw::debug::drawFont(x + 290, y + 75, "%.1f", m_eyeValue);
    fw::debug::drawFont(x + 110, y + 90, "lip:");
    fw::debug::drawFont(x + 170, y + 90, m_lip);
    fw::debug::drawFont(x + 290, y + 90, "%.1f", m_lipValue);
    fw::debug::drawFont(x + 110, y + 110, "blend:");
    fw::debug::drawFont(x + 170, y + 110, "%d>LOOP>%d", static_cast<int>(m_blendIn), static_cast<int>(m_blendOut));
}

void CharaObj::setPos(const mm::Vec3& pos) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    m_pos = pos;
    m_cmdQueue2.erase(&m_setPos);
    CmdParam param;
    param.val(0).setF32(pos.x);
    param.val(1).setF32(pos.y);
    param.val(2).setF32(pos.z);
    m_cmdQueue2.push_back(&m_setPos, param);
}

void CharaObj::setRot(const mm::Vec3& rot) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    m_rot = rot;
    m_cmdQueue2.erase(&m_setRot);
    CmdParam param;
    param.val(0).setF32(rot.x);
    param.val(1).setF32(rot.y);
    param.val(2).setF32(rot.z);
    m_cmdQueue2.push_back(&m_setRot, param);
}

void CharaObj::turnRot(const mm::Vec3& rot, EVT_rotcvtype type, float time) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    m_rot = rot;
    m_rotGoal = rot;
    CmdParam param;
    param.val(0).setUserdata(this);
    param.val(1).setF32(rot.x);
    param.val(2).setF32(rot.y);
    param.val(3).setF32(rot.z);
    param.val(4).setS32(type);
    param.val(5).setF32(time);
    if (type == 0) {
        if (m_cmdQueue0.contains(&m_turnRot)) {
            m_cmdQueue0.erase(&m_turnRot);
        }
        m_cmdQueue1.push_back(&m_turnRot, param);
        m_modelState.m_cpu->m_value.m_bits |= 0x100;
    } else {
        m_cmdQueue0.push_back(&m_turnRot, param);
    }
}

void CharaObj::linerRot(const mm::Vec3& rot, float time, CV_TYPE cvType) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    if (time == 0.0f) {
        m_rot = rot;
        m_rotGoal = rot;
        m_cmdQueue1.erase(&m_linerRot);
    } else {
        m_rotGoal = rot;
    }
    CmdParam param;
    param.val(0).setUserdata(this);
    param.val(1).setF32(rot.x);
    param.val(2).setF32(rot.y);
    param.val(3).setF32(rot.z);
    param.val(4).setF32(time);
    param.val(5).setS32(cvType);
    m_cmdQueue1.push_back(&m_linerRot, param);
}

}  // namespace event


namespace event {

void CharaObj::setTar(const TarAxis& tar, float time, EVT_tarcvtype cvType, EVT_aimtype aimType, float a, float b) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    if (mm::mtl::Singleton<CharaManager>::getPtr()->getModeFlags() & 0x10) {
        gf::GF_OBJ_HANDLE* handle = m_gfHandle;
        if (gf::GfObj* obj = gf::GfObjUtil::getObj(handle)) {
            gf::GfObjAcc acc(handle);
            unsigned int type = obj->m_type;
            if (CharaFacialUtil::transferGroup(acc.getBdatId(), type) == 3 && acc.getBdatId() == 2) {
                // a queued action 6 or 11 keeps its own target
                for (unsigned int i = 0; i < m_cmdQueue0.m_items.size(); i++) {
                    if (m_cmdQueue0.m_items[i].m_cmd == &m_playAction) {
                        if (m_playAction.m_id == 6) {
                            return;
                        }
                        if (m_playAction.m_id == 11) {
                            return;
                        }
                        break;
                    }
                }
            }
        }
    }
    m_cmdQueue2.erase(&m_setTar);
    CmdParam param;
    param.val(0).setUserdata(this);
    param.val(1).setS32(tar.m_type);
    param.val(2).setF32(tar.m_value.x);
    param.val(3).setF32(tar.m_value.y);
    param.val(4).setF32(tar.m_value.z);
    param.val(5).setF32(time);
    param.val(6).setS32(cvType);
    param.val(7).setS32(aimType);
    param.val(8).setF32(a);
    param.val(9).setF32(b);
    m_cmdQueue2.push_back(&m_setTar, param);
}

void CharaObj::setIdle(int id) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    m_cmdQueue0.erase(&m_setIdle);
    m_cmdQueue0.erase(&m_playActionAuto);
    m_cmdQueue0.erase(&m_playAction);
    CmdParam param;
    param.val(0).setUserdata(this);
    param.val(1).setS32(id);
    m_cmdQueue0.push_back(&m_setIdle, param);
}

void CharaObj::playAutoAction(float time) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    if (!(mm::mtl::Singleton<CharaManager>::getPtr()->isAutoTalkMode())) {
        return;
    }
    m_cmdQueue0.erase(&m_setIdle);
    m_cmdQueue0.erase(&m_playActionAuto);
    m_cmdQueue0.erase(&m_playAction);
    CmdParam param;
    param.val(0).setUserdata(this);
    param.val(1).setF32(time);
    m_cmdQueue0.push_back(&m_playActionAuto, param);
}

void CharaObj::playMotionABC(const char* a, const char* b, const char* c, float d, float e, float f, float g, float h, float i) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    m_cmdQueue1.erase(&m_playMotion);
    m_cmdQueue1.erase(&m_playMotionABC);
    CmdParam param;
    param.val(0).setUserdata(this);
    param.val(1).setStr(a);
    param.val(2).setStr(b);
    param.val(3).setStr(c);
    param.val(4).setF32(d);
    param.val(5).setF32(e);
    param.val(6).setF32(f);
    param.val(7).setF32(g);
    param.val(8).setF32(h);
    param.val(9).setF32(i);
    m_cmdQueue1.push_back(&m_playMotionABC, param);
}

void CharaObj::playAction(int id, float time, bool a, bool b) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    // bit 3 of the mode flags: 1.0.0 names it seamless action
    if (mm::mtl::Singleton<CharaManager>::getPtr()->getModeFlags() & 8) {
        for (unsigned int i = 0; i < m_cmdQueue0.m_items.size(); i++) {
            if (m_cmdQueue0.m_items[i].m_cmd == &m_playAction) {
                if (m_playAction.m_id == id) {
                    m_playAction.m_flags |= 2;
                    mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("action seamless");
                }
                break;
            }
        }
    }
    if (mm::mtl::Singleton<CharaManager>::getPtr()->getModeFlags() & 0x10) {
        gf::GF_OBJ_HANDLE* handle = m_gfHandle;
        if (gf::GfObj* obj = gf::GfObjUtil::getObj(handle)) {
            gf::GfObjAcc acc(handle);
            unsigned int type = obj->m_type;
            if (CharaFacialUtil::transferGroup(acc.getBdatId(), type) == 3 && acc.getBdatId() == 2 &&
                (id == 11 || id == 6)) {
                m_cmdQueue2.erase(&m_setTar);
            }
        }
    }
    m_cmdQueue0.erase(&m_setIdle);
    m_cmdQueue0.erase(&m_playActionAuto);
    m_cmdQueue0.erase(&m_playAction);
    CmdParam param;
    param.val(0).setUserdata(this);
    param.val(1).setS32(id);
    param.val(2).setF32(time);
    param.val(3).setBool(a);
    param.val(4).setBool(b);
    m_cmdQueue0.push_back(&m_playAction, param);
}

void CharaObj::stopAction() {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    if (m_cmdQueue0.contains(&m_playAction)) {
        m_cmdQueue0.erase(&m_playAction);
        CmdParam param;
        m_cmdQueue0.push_back(&m_stopAction, param);
    }
}

void CharaObj::playMotion(const char* name, float a, float b, float c) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    if (mm::mtl::Singleton<DebugManager>::getPtr()->testFlag(8)) {
        return;
    }
    if (m_state == 4 || m_state == 5) {
        initModelStream();
        m_flags |= 0x40;
        m_motionParam = a;
    }
    m_cmdQueue1.erase(&m_playMotion);
    m_cmdQueue1.erase(&m_playMotionABC);
    CmdParam param;
    param.val(0).setUserdata(this);
    param.val(1).setStr(name);
    param.val(2).setF32(a);
    param.val(3).setF32(b);
    param.val(4).setF32(c);
    m_cmdQueue1.push_back(&m_playMotion, param);
    if (mm::mtl::Singleton<CharaManager>::getPtr()->isStreamMode()) {
        m_cmdQueue1.erase(&m_playEva);
        m_cmdQueue1.erase(&m_playEvaEff);
        m_cmdQueue1.erase(&m_hideWpn);
        param.val(0).setUserdata(this);
        param.val(1).setStr(name);
        param.val(2).setF32(a);
        param.val(3).setF32(b);
        m_cmdQueue1.push_back(&m_playEva, param);
        param.val(0).setUserdata(this);
        param.val(1).setStr(name);
        param.val(2).setF32(a);
        param.val(3).setF32(b);
        m_cmdQueue1.push_back(&m_playEvaEff, param);
        param.val(0).setUserdata(this);
        param.val(1).setF32(a);
        m_cmdQueue1.push_back(&m_hideWpn, param);
    }
}

void CharaObj::playHead(int id, float time, bool a, bool b, float c, float d) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    m_cmdQueue1.erase(&m_playHead);
    CmdParam param;
    param.val(0).setUserdata(this);
    param.val(1).setS32(id);
    param.val(2).setF32(time);
    param.val(3).setBool(a);
    param.val(4).setBool(b);
    param.val(5).setF32(c);
    param.val(6).setF32(d);
    m_cmdQueue1.push_back(&m_playHead, param);
}

void CharaObj::stopHead() {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    if (m_cmdQueue1.contains(&m_playHead)) {
        m_cmdQueue1.erase(&m_playHead);
        CmdParam param;
        m_cmdQueue1.push_back(&m_stopHead, param);
    }
}

void CharaObj::playFacial(int a, float b, int c, float d, int e, float f, int g, float h, float i, float j) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    m_cmdQueue1.erase(&m_playFacial);
    CmdParam param;
    param.val(0).setUserdata(this);
    param.val(1).setS32(a);
    param.val(2).setF32(b);
    param.val(3).setS32(c);
    param.val(4).setF32(d);
    param.val(5).setS32(e);
    param.val(6).setF32(f);
    param.val(7).setS32(g);
    param.val(8).setF32(h);
    param.val(9).setF32(i);
    param.val(10).setF32(j);
    m_cmdQueue1.push_back(&m_playFacial, param);
}

void CharaObj::playAutoTalk(float time) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    if (!(mm::mtl::Singleton<CharaManager>::getPtr()->isAutoTalkMode())) {
        return;
    }
    m_cmdQueue1.erase(&m_playTalkAuto);
    CmdParam param;
    param.val(0).setUserdata(this);
    param.val(1).setF32(time);
    m_cmdQueue1.push_back(&m_playTalkAuto, param);
}

void CharaObj::playTalk(bool a, float b, bool c, bool d, float e, float f, float g, float h) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    ICmd* cmd = &m_playTalk;
    if (!a) {
        // a talk still queued with flag 8 keeps running
        for (unsigned int i = 0; i < m_cmdQueue1.m_items.size(); i++) {
            if (m_cmdQueue1.m_items[i].m_cmd == cmd) {
                if (m_playTalk.m_flags & 8) {
                    return;
                }
                break;
            }
        }
    }
    m_cmdQueue1.erase(cmd);
    CmdParam param;
    param.val(0).setUserdata(this);
    param.val(1).setBool(a);
    param.val(2).setF32(b);
    param.val(3).setBool(c);
    param.val(4).setBool(d);
    param.val(5).setF32(e);
    param.val(6).setF32(f);
    param.val(7).setF32(g);
    param.val(8).setF32(h);
    m_cmdQueue1.push_back(cmd, param);
}

void CharaObj::mount(CharaObj* parent, const char* name, const mm::Vec3& pos, const mm::Vec3& rot) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    m_cmdQueue1.erase(&m_mount);
    if (parent != nullptr) {
        CmdParam param;
        param.val(0).setUserdata(parent->m_model);
        param.val(1).setStr(name);
        param.val(2).setF32(pos.x);
        param.val(3).setF32(pos.y);
        param.val(4).setF32(pos.z);
        param.val(5).setF32(rot.x);
        param.val(6).setF32(rot.y);
        param.val(7).setF32(rot.z);
        m_cmdQueue1.push_back(&m_mount, param);
        m_flags |= 0x10;
    } else {
        CmdParam param;
        param.val(0).setUserdata(nullptr);
        param.val(1).setStr("");
        param.val(2).setF32(0.0f);
        param.val(3).setF32(0.0f);
        param.val(4).setF32(0.0f);
        param.val(5).setF32(0.0f);
        param.val(6).setF32(0.0f);
        param.val(7).setF32(0.0f);
        m_cmdQueue1.push_back(&m_mount, param);
        m_flags &= ~0x10;
    }
}

void CharaObj::resetDynamics(int type) {
    m_dysUpdater.resetDynamics(type);
}

void CharaObj::playFade(bool fade, float time) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    m_fadeEndPending = 1;
    m_fadeEndWait = -1;
    m_cmdQueue1.erase(&m_fade);
    CmdParam param;
    param.val(0).setUserdata(this);
    param.val(1).setBool(fade);
    param.val(2).setF32(time);
    m_cmdQueue1.push_back(&m_fade, param);
    if (fade) {
        m_flags |= 0x20;
    } else {
        m_flags &= ~0x20;
    }
}

void CharaEffectPlayer::stopAfterImage() {
    if (m_handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) && (m_flags & 8)) {
        gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle);
        if (obj != nullptr) {
            if (gf::GfComModel* model = obj->getComponent<gf::GfComModel>(gf::GFCOM_SLOT_MODEL)) {
                ml::ScnObjAccResMdlInfo info(model->m_model->getInterface());
                info.releaseAfterImage();
            }
        }
        m_flags &= ~8;
    }
}

void CharaEffectPlayer::stopRimBloom() {
    if (m_handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) || !(m_flags & 4)) {
        return;
    }
    gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle);
    gf::GfComProperty* property = obj != nullptr ? obj->getComponent<gf::GfComProperty>(gf::GFCOM_SLOT_PROPERTY) : nullptr;
    gf::GfComEffectCaster* caster = obj != nullptr ? obj->getComponent<gf::GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER) : nullptr;
    gf::MsgUnk_1000057 msg;
    if (property != nullptr && caster != nullptr) {
        gf::GfObj* owner = static_cast<gf::GfObj*>(property->m_owner);
        caster->recieveMessage(owner, msg);
    }
    m_rimBloom = 0;
    m_flags &= ~4;
}

void CharaEffectPlayer::stopVolumeFade(VF_TYPE type) {
    if (m_handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    unsigned int bit = type == 1 ? 2 : 1;
    if (m_flags & bit) {
        gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle);
        if (obj != nullptr) {
            if (gf::GfComModel* model = obj->getComponent<gf::GfComModel>(gf::GFCOM_SLOT_MODEL)) {
                ml::ScnObjAccVolumeFade fade(model->m_model->getInterface());
                fade.setRatio(0.0f, m_fadeIndices[type]);
            }
        }
        m_flags &= ~bit;
    }
    m_anm[type].clear();
    m_flags &= ~(type == 1 ? 0x20 : 0x10);
}

void CharaEffectPlayer::updateVolumeFadeAnim(VF_TYPE type, float step) {
    AnmF32& anm = m_anm[type];
    anm.update(step);
    m_fadeRatios[type] = anm.m_value;
    if (!anm.isPlaying()) {
        m_flags &= ~(type == 1 ? 0x20 : 0x10);
    }
    gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle);
    gf::GfComModel* model = obj->getComponent<gf::GfComModel>(gf::GFCOM_SLOT_MODEL);
    ml::VolumeFadeParams params;
    if (fw::EffectManager::sys()->getVolumeFadeParam(m_fadeIds[type], params)) {
        params.m_color0 = m_fadeColors0[type];
        params.m_color1 = m_fadeColors1[type];
        params.m_value0 = m_fadeValues0[type];
        params.m_value1 = m_fadeValues1[type];
        if (model != nullptr) {
            ml::ScnObjAccVolumeFade fade(model->m_model->getInterface());
            fade.setParams(params, m_fadeIndices[type]);
            fade.setRatio(m_fadeRatios[type], m_fadeIndices[type]);
        }
    }
}

void CharaEffectPlayer::playVolumeFade(VF_TYPE type, int id, const mm::Vec3& color0, const mm::Vec3& color1,
                                       float value0, float value1, int index, float ratio) {
    unsigned int bit = type == 1 ? 2 : 1;
    if ((m_flags & bit) && m_fadeIds[type] == id && m_fadeColors0[type].isEqual(color0) &&
        m_fadeColors1[type].isEqual(color1) && m_fadeValues0[type] == value0 && m_fadeValues1[type] == value1 &&
        m_fadeIndices[type] == index && m_fadeRatios[type] == ratio) {
        return;
    }
    if (m_handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    if (!(mm::mtl::Singleton<CharaManager>::getPtr()->getModeFlags() & 1)) {
        gf::GfObjAcc acc(m_handle);
        mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("volumeFade %s %d", acc.getDebugName(), id);
    }
    gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle);
    gf::GfComModel* model = obj->getComponent<gf::GfComModel>(gf::GFCOM_SLOT_MODEL);
    ml::VolumeFadeParams params;
    if (fw::EffectManager::sys()->getVolumeFadeParam(id, params)) {
        mm::clampSelf(value1, 0.0f, 1.0f);
        params.m_color0 = color0;
        params.m_color1 = color1;
        params.m_value0 = value0;
        params.m_value1 = value1;
        if (model != nullptr) {
            ml::ScnObjAccVolumeFade fade(model->m_model->getInterface());
            int max = fade.getMax();
            mm::clampSelf(index, -1, fade.getMax() - 1);
            mm::clampSelf(ratio, 0.0f, 1.0f);
            fade.setParams(params, index);
            fade.setRatio(ratio, index);
        }
        m_fadeIds[type] = id;
        m_fadeColors0[type] = color0;
        m_fadeColors1[type] = color1;
        m_fadeValues0[type] = value0;
        m_fadeValues1[type] = value1;
        m_fadeIndices[type] = index;
        m_fadeRatios[type] = ratio;
        m_flags |= bit;
    }
}

void CharaEffectPlayer::playVolumeFadeAnim(VF_TYPE type, float ratio, float frame) {
    unsigned int bit = type == 1 ? 2 : 1;
    if ((m_flags & bit) && m_handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        AnmF32& anm = m_anm[type];
        anm.clear();
        anm.append(0.0f, m_fadeRatios[type], CV_TYPE(1));
        anm.append(frame, ratio, CV_TYPE(1));
        m_flags |= type == 1 ? 0x20 : 0x10;
    }
}

void CharaEffectPlayer::playRimBloom(int type) {
    if ((m_flags & 4) && m_rimBloom == type) {
        return;
    }
    if (m_handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    gf::GfObjAcc acc(m_handle);
    mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("rimBloom %s %d", acc.getDebugName(), type);
    stopRimBloom();
    gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle);
    gf::GfComProperty* property = obj != nullptr ? obj->getComponent<gf::GfComProperty>(gf::GFCOM_SLOT_PROPERTY) : nullptr;
    gf::GfComEffectCaster* caster = obj != nullptr ? obj->getComponent<gf::GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER) : nullptr;
    RimBloomMessage msg;
    msg.m_type = type;
    if (property != nullptr && caster != nullptr) {
        gf::GfObj* owner = static_cast<gf::GfObj*>(property->m_owner);
        caster->recieveMessage(owner, msg);
    }
    m_rimBloom = type;
    m_flags |= 4;
}

void CharaEffectPlayer::playAfterImage(int src, int dst, float captureFrame, float existFrame, float fadeOutFrame) {
    if ((m_flags & 8) && m_afterImageSrc == src && m_afterImageDst == dst && m_afterImageParams[0] == captureFrame &&
        m_afterImageParams[1] == existFrame && m_afterImageParams[2] == fadeOutFrame) {
        return;
    }
    if (m_handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    gf::GfObjAcc acc(m_handle);
    mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("afterImage %s %d %d", acc.getDebugName(), src, dst);
    stopAfterImage();
    // the defaults getAfterImageParams starts from (orange trails)
    ml::DrMdlAfterImageParams params;
    params.m_params0[0] = 4.0f;
    params.m_params0[1] = 12.0f;
    params.m_params0[2] = 0.95f;
    params.m_color0 = mm::Col3::orange;
    params.m_params1[2] = 0.0f;
    params.m_params1[0] = 0.3f;
    params.m_params1[1] = 0.0f;
    params.m_color1 = mm::Col3::orange;
    params.m_params2[2] = 0.0f;
    params.m_params2[0] = 0.3f;
    params.m_params2[1] = 0.0f;
    fw::EffectManager::sys()->getAfterImageParams(src, dst, params);
    params.m_params0[0] = captureFrame;
    params.m_params0[1] = existFrame;
    params.m_params0[2] = fadeOutFrame;
    gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle);
    if (obj != nullptr) {
        if (gf::GfComModel* model = obj->getComponent<gf::GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            ml::ScnObjAccResMdlInfo info(model->m_model->getInterface());
            info.createAfterImage(params);
        }
    }
    m_afterImageSrc = src;
    m_afterImageDst = dst;
    m_afterImageParams[0] = captureFrame;
    m_afterImageParams[1] = existFrame;
    m_afterImageParams[2] = fadeOutFrame;
    m_flags |= 8;
}

void CharaWeightItem::create(gf::GfObj* obj, gf::AnimLayer layer, const char*, const char* name) {
    gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM);
    bool started = false;
    if (anim != nullptr && anim->m_res != nullptr) {
        gf::GfComEvtAnim* evt = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM);
        started = evt != nullptr && evt->easeIn(name, layer);
    }
    if (started) {
        if (gf::GfComEvtAnim* ease = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM)) {
            ease->setEaseWeight(name, layer, 0.0f);
        }
        m_flags |= 1;
    } else {
        m_flags &= ~1;
    }
    m_layer = layer;
    m_name = name;
    m_weightRate0 = 1.0f;
    m_weightRate1 = 1.0f;
    m_speedRate0 = 1.0f;
    m_speedRate1 = 1.0f;
}

// Switch 2 zeroes the list's slots too (value-initialised)
CharaWeightPlayer::CharaWeightPlayer() : m_handle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), pad_10(0), m_items() {}

CharaPartUpdater::CharaPartUpdater() : m_handle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), pad_10(0), m_requests() {}

CharaTarPlayer::CharaTarPlayer()
    : m_handle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), m_ik(nullptr), m_flags(0), m_items(), m_target(mm::Vec3::zero),
      m_from(mm::Vec3::zero), m_to(mm::Vec3::zero) {}

CharaWeightItem::~CharaWeightItem() {}

void CharaObj::playVolumeFade(CharaEffectPlayer::VF_TYPE type, int a, const mm::Vec3& b, const mm::Vec3& c, float d,
                              float e, int f, float g) {
    m_effectPlayer.playVolumeFade(type, a, b, c, d, e, f, g);
}

void CharaObj::playVolumeFadeAnim(CharaEffectPlayer::VF_TYPE type, float time, float delay) {
    m_effectPlayer.playVolumeFadeAnim(type, time, delay);
}

void CharaObj::stopVolumeFade(CharaEffectPlayer::VF_TYPE type) {
    m_effectPlayer.stopVolumeFade(type);
}

void CharaObj::playRimBloom(int type) {
    m_effectPlayer.playRimBloom(type);
}

void CharaObj::stopRimBloom() {
    m_effectPlayer.stopRimBloom();
}

void CharaObj::setExtDisp(const char* name, bool disp) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    m_partUpdater.setExtDisp(name, disp);
}

void CharaObj::setExtDispWeapon(const char* name, bool disp) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    m_partUpdater.setExtDispWeapon(name, disp);
}

void CharaObj::setExtParam(const char* name, float value) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    m_partUpdater.setExtParam(name, value);
}
}  // namespace event

#include "classes/gf/GfEvtModelDriver.h"
#include "classes/gf/GfEvtModelWeapon.h"
#include "classes/gf/GfEvtModelBlade.h"
#include "classes/gf/GfEvtModelEnemy.h"

namespace event {

void CharaObj::setScaleWeapon(float scale) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    m_weaponScale = scale;
    if (m_model != nullptr && m_model->m_modelType == 2) {
        static_cast<gf::GfEvtModelWeapon*>(m_model)->setScale(scale);
    }
}

void CharaObj::setDispJiji(bool disp) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    if (disp) {
        m_flags |= 0x80;
    } else {
        m_flags &= ~0x80;
    }
    if (m_model != nullptr && m_model->m_modelType == 0) {
        gf::GfObjAcc acc(m_model->m_handle);
        if (acc.getBdatId() == 1 && m_model != nullptr) {
            static_cast<gf::GfEvtModelDriver*>(m_model)->setDispJiji(disp);
        }
    }
}

CharaWpnAsm::~CharaWpnAsm() {}

CharaWpnAsm::CharaWpnAsm() : pad_8(0), m_model(nullptr), m_param(nullptr), m_speed(0.0f), pad_50(1) {}

inline void CharaWpnAsm::clear() {
    m_mots.clear();
    m_model = nullptr;
    m_param = nullptr;
    pad_50 = 1;
}

inline bool CharaWpnAsm::isPlayEnd(gf::GfEvtModel* model, bool left) {
    switch (model->m_modelType) {
    case 2:
        return static_cast<gf::GfEvtModelWeapon*>(model)->isPlayEndAnimCS();
    case 1: {
        gf::GfEvtModelBlade* blade = static_cast<gf::GfEvtModelBlade*>(model);
        return left ? blade->isPlayEndAnimWeaponLeftCS() : blade->isPlayEndAnimWeaponRightCS();
    }
    case 0: {
        gf::GfEvtModelDriver* driver = static_cast<gf::GfEvtModelDriver*>(model);
        return left ? driver->isPlayEndAnimWeaponLeftCS() : driver->isPlayEndAnimWeaponRightCS();
    }
    default:
        return true;
    }
}

inline void CharaWpnAsm::setSpeed(gf::GfEvtModel* model, float speed, bool left) {
    switch (model->m_modelType) {
    case 2:
        static_cast<gf::GfEvtModelWeapon*>(model)->setAnimSpeedCS(speed);
        break;
    case 1: {
        gf::GfEvtModelBlade* blade = static_cast<gf::GfEvtModelBlade*>(model);
        if (left) {
            blade->setAnimSpeedWeaponLeftCS(speed);
        } else {
            blade->setAnimSpeedWeaponRightCS(speed);
        }
        break;
    }
    case 0: {
        gf::GfEvtModelDriver* driver = static_cast<gf::GfEvtModelDriver*>(model);
        if (left) {
            driver->setAnimSpeedWeaponLeftCS(speed);
        } else {
            driver->setAnimSpeedWeaponRightCS(speed);
        }
        break;
    }
    }
}

void CharaWpnAsm::update(float speed) {
    if (m_model == nullptr || gf::GfObjUtil::getObj(m_model->m_handle) == nullptr) {
        clear();
        return;
    }
    if ((pad_8 & 1) && isPlayEnd(m_model, pad_8 & 4)) {
        pad_8 &= ~1;
    }
    if (!(pad_8 & 1) && m_mots.size() != 0) {
        play(m_model, MOT(m_mots[0]), (pad_8 >> 2) & 1, m_param);
        m_mots.erase(m_mots.begin());
        if (m_mots.size() != 0) {
            pad_8 |= 1;
        }
    }
    setSpeed(m_model, m_speed, pad_8 & 4);
    m_speed = speed;
}

CharaEvaPlayer::~CharaEvaPlayer() {
    stop();
}

void CharaEvaPlayer::playAction(int action) {
    if (m_model == nullptr) {
        return;
    }
    gf::GfObj* obj = gf::GfObjUtil::getObj(m_model->m_handle);
    if (obj == nullptr) {
        return;
    }
    if (!(m_flags & 1)) {
        return;
    }
    stopAction();
    if (action <= 0) {
        gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM);
        if (anim != nullptr) {
            anim->setState("S_idle");
        }
    } else if (action == 1) {
        const char* stat = reinterpret_cast<const char*>(Bdat::getValCheck(Bdat::getFP("EVT_acttype"), "stat1", 1, 7));
        gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM);
        if (anim != nullptr) {
            anim->setState(stat);
        }
    } else if (action <= 16) {
        const char* stat = reinterpret_cast<const char*>(Bdat::getValCheck(Bdat::getFP("EVT_acttype"), "stat1", action, 7));
        gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM);
        if (anim != nullptr) {
            anim->setState(stat);
        }
    } else if (action <= 22) {
        const char* stat = reinterpret_cast<const char*>(Bdat::getValCheck(Bdat::getFP("EVT_acttype"), "stat1", action, 7));
        gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM);
        if (anim != nullptr) {
            anim->setState(stat);
        }
        gf::GfEvtModel* model = m_model;
        switch (model->m_modelType) {
        case 0:
            static_cast<gf::GfEvtModelDriver*>(model)->setWeaponBattleState();
            break;
        case 1:
            static_cast<gf::GfEvtModelBlade*>(model)->setWeaponBattleState();
            break;
        case 5:
            static_cast<gf::GfEvtModelEnemy*>(model)->setWeaponBattleState();
            break;
        case 2:
            static_cast<gf::GfEvtModelWeapon*>(model)->setWeaponBattleState();
            break;
        }
    }
    m_action = action;
}

void CharaEvaPlayer::setBattleWeapon(int weapon) {
    CharaWpnAsm::CMD cmd = static_cast<CharaWpnAsm::CMD>(weapon - 1);
    switch (m_model->m_modelType) {
    // the cases in this order (the two-weapon ones apart): the original tests 0, 1, then 2
    case 2:
        m_wpnRight.execCmd(m_model, cmd, false, nullptr);
        break;
    case 1:
        m_wpnRight.execCmd(m_model, cmd, false, nullptr);
        m_wpnLeft.execCmd(m_model, cmd, true, nullptr);
        break;
    case 0:
        m_wpnRight.execCmd(m_model, cmd, false, nullptr);
        m_wpnLeft.execCmd(m_model, cmd, true, nullptr);
        break;
    }
    m_battleWeapon = weapon;
}

void CharaEvaPlayer::playFoot(bool foot) {
    if (m_model == nullptr) {
        return;
    }
    gf::GfObj* obj = gf::GfObjUtil::getObj(m_model->m_handle);
    if (obj == nullptr) {
        return;
    }
    gf::GfComProperty* property = obj->getComponent<gf::GfComProperty>(gf::GFCOM_SLOT_PROPERTY);
    gf::GfComEffectCaster* caster = obj->getComponent<gf::GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER);
    if (property != nullptr && caster != nullptr) {
        if (foot) {
            gf::MsgFxFootPrintEv msg(0);
            gf::GfObj* owner = static_cast<gf::GfObj*>(property->m_owner);
            caster->recieveMessage(owner, msg);
        } else {
            gf::MsgFxFootPrintEv msg(1);
            gf::GfObj* owner = static_cast<gf::GfObj*>(property->m_owner);
            caster->recieveMessage(owner, msg);
        }
    }
}
}  // namespace event

#include "classes/gf/GfGameManager.h"
#include "classes/event/ManiManager.h"

namespace event {

void CharaEvaPlayer::play(CharaObj* chara, gf::GfEvtModel* model, CharaDysUpdater* dys, void* eva, void* anm,
                          bool action, bool weapon, const char* name, const mm::Vec3& pos) {
    stop();
    m_flags = weapon ? (action | 2u) : action;
    if (m_flags & 2) {
        if (strstr(name, "wp050101_l") != nullptr || strstr(name, "wp050101_r") != nullptr) {
            m_flags |= 8;
        }
        if (gf::GfGameManager::isGameTypeIra() && strstr(name, "wp730011") != nullptr) {
            m_flags |= 8;
        }
    }
    m_chara = chara;
    m_model = model;
    m_dys = dys;
    m_anm = anm;
    m_pos = pos;
    m_rcha = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) CRchaEx();
    m_rcha->setup(mtl::ALLOC_HANDLE(), eva);
    m_time = 0.0f;
}

void CharaEvaPlayer::stopAction() {
    if (m_model == nullptr) {
        return;
    }
    gf::GfObj* obj = gf::GfObjUtil::getObj(m_model->m_handle);
    if (obj == nullptr) {
        return;
    }
    if (m_action <= 0) {
        return;
    }
    if (m_action == 1) {
        gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM);
        if (anim != nullptr) {
            anim->setState("S_idle");
        }
    } else if (m_action <= 16) {
        gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM);
        if (anim != nullptr) {
            anim->setState("S_idle");
        }
    } else if (m_action <= 22) {
        gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM);
        if (anim != nullptr) {
            anim->setState("S_idle");
        }
        gf::GfEvtModel* model = m_model;
        switch (model->m_modelType) {
        case 0:
            static_cast<gf::GfEvtModelDriver*>(model)->setWeaponFieldState();
            break;
        case 1:
            static_cast<gf::GfEvtModelBlade*>(model)->setWeaponFieldState();
            break;
        case 5:
            static_cast<gf::GfEvtModelEnemy*>(model)->setWeaponFieldState();
            break;
        case 2:
            static_cast<gf::GfEvtModelWeapon*>(model)->setWeaponFieldState();
            break;
        }
    }
    m_action = 0;
}

CharaEvaPlayerEff::~CharaEvaPlayerEff() {
    if (m_rcha) {
        delete m_rcha;
        m_rcha = nullptr;
    }
    m_model = nullptr;
    m_player = nullptr;
}

CharaEvaPlayerEff::CharaEvaPlayerEff() : m_model(nullptr), m_player(nullptr), m_rcha(nullptr), pad_20(0) {}

void CharaEvaPlayerEff::stop() {
    if (m_rcha) {
        delete m_rcha;
        m_rcha = nullptr;
    }
    m_model = nullptr;
    m_player = nullptr;
}

void CharaEvaPlayerEff::play(gf::GfEvtModel* model, CharaEffectPlayer* player, void* data) {
    stop();
    m_model = model;
    m_player = player;
    m_rcha = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) RchaChrEff();
    m_rcha->setup(mtl::ALLOC_HANDLE(), data);
    pad_20 = 0;
}

int CharaSetPos::update(const ICmd::Param& param) {
    if (m_handle == (gf::GF_OBJ_HANDLE*)-1) {
        return true;
    }
    gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle);
    if (obj == nullptr) {
        return false;
    }
    gf::GfComTransform* transform = obj->getComponent<gf::GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    transform->setPosition(mm::Vec3(param.m_param.val(0).getF32(), param.m_param.val(1).getF32(), param.m_param.val(2).getF32()));
    return true;
}

int CharaSetRot::update(const ICmd::Param& param) {
    if (m_handle == (gf::GF_OBJ_HANDLE*)-1) {
        return true;
    }
    gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle);
    if (obj == nullptr) {
        return false;
    }
    gf::GfComTransform* transform = obj->getComponent<gf::GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    float x = param.m_param.val(0).getF32();
    float y = param.m_param.val(1).getF32();
    float z = param.m_param.val(2).getF32();
    float sx = ::sinf(x * 0.5f);
    float cx = ::cosf(x * 0.5f);
    float sy = ::sinf(y * 0.5f);
    float cy = ::cosf(y * 0.5f);
    float sz = ::sinf(z * 0.5f);
    float cz = ::cosf(z * 0.5f);
    mm::Quat rot;
    rot.x = sx * cy * cz + cx * sy * sz;
    rot.y = cx * sy * cz - sx * cy * sz;
    rot.z = cx * cy * sz - sx * sy * cz;
    rot.w = cx * cy * cz + sx * sy * sz;
    transform->setRotation(rot);
    return true;
}

int CharaStopAction::update(const ICmd::Param&) {
    gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle);
    if (obj != nullptr) {
        gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM);
        if (anim != nullptr) {
            anim->execCmd("C_idle");
            if (strcmp(anim->getStateName() ? anim->getStateName() : "", "S_idle") != 0) {
                anim->setState("S_idle");
            }
        }
    }
    return true;
}

void ObjectUtil::drawState(const mm::Vec3& pos, float height, gf::GF_OBJ_HANDLE* handle) {
    gf::GfObj* obj = gf::GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return;
    }
    const char* name = nullptr;
    if (gf::GfComEvtAnim* anim = obj->getComponent<gf::GfComEvtAnim>(gf::GFCOM_SLOT_ANIM)) {
        name = anim->getStateName();
    }
    if (gf::GfComAsm* asmc = obj->getComponent<gf::GfComAsm>(gf::GFCOM_SLOT_ANIM)) {
        name = asmc->getStateName(static_cast<gf::AnimLayer>(0));
    }
    if (name == nullptr) {
        return;
    }
    mm::Vec3 head;
    head.x = pos.x;
    head.y = pos.y + height + 0.2f;
    head.z = pos.z;
    mm::Vec3 screen;
    if (!ml::ScnCamUtil::getScreenPos(screen, Manager::get()->m_scn->getCam(-1), head)) {
        return;
    }
    int x = screen.x;
    int y = screen.y;
    fw::debug::drawSquare2D(mm::Rect<int>(x - 80, y + 15, 160, 23), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<int>(x - 80, y + 15, 160, 23), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(x - 75, y + 19, name);
}

ObjectChara::ObjectChara(const char* name)
    : Object(static_cast<OBJTYPE>(2), name), m_flags(0), m_chara(nullptr) {}

ObjectChara::~ObjectChara() {
    if (m_chara) {
        delete m_chara;
        m_chara = nullptr;
    }
}

void ObjectChara::createGfObj(gf::GF_OBJ_HANDLE* handle) {
    m_chara = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) CharaObj(m_name.m_str);
    m_chara->createGfObj(handle);
    m_flags |= 1;
}

void ObjectChara::createGfObj(CHARA_TYPE type, unsigned int id, unsigned int a, unsigned int b) {
    m_chara = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) CharaObj(m_name.m_str);
    m_chara->createGfObj(type, id, a, b);
    m_flags |= 1;
}

void ObjectChara::createModel(const char* name, unsigned int a, unsigned int b) {
    m_chara = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) CharaObj(m_name.m_str);
    m_chara->createModel(name, a, b);
    m_flags &= ~1u;
}

void ObjectChara::createGhost() {
    m_chara = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) CharaObj(m_name.m_str);
    m_chara->createGhost();
    m_flags |= 1;
}

void ObjectChara::clear() {
    if (m_chara) {
        m_chara->clear();
    }
}

void Object::clear() {}

void ObjectChara::start() {
    if (m_chara) {
        m_chara->start();
    }
}

void Object::start() {}

void ObjectChara::end() {
    if (m_chara) {
        m_chara->end();
    }
}

void Object::end() {}

void ObjectChara::update() {
    const FrameInfo& info = mm::mtl::Singleton<FrameManager>::getPtr()->frameInfo();
    if (m_chara) {
        m_chara->update(info);
    }
}

void Object::update() {}

void Object::render(const mm::Col4&) {}

void ObjectChara::tail() {
    const FrameInfo& info = mm::mtl::Singleton<FrameManager>::getPtr()->frameInfo();
    if (m_chara) {
        m_chara->tail(info);
    }
}

void Object::tail() {}

bool ObjectChara::isLoading() const {
    return !(m_chara->m_modelState.m_render->m_value.m_bits & 8);
}

void ObjectChara::turnRotAxis(const RotAxis& rot, EVT_rotcvtype type, float time) {
    m_rot = rot;
    CharaObj* chara = m_chara;
    const mm::Vec3& pos = (chara->m_cmdQueue0.contains(&chara->m_walkPos) ||
                           chara->m_cmdQueue1.contains(&chara->m_walkPos) ||
                           chara->m_cmdQueue1.contains(&chara->m_linerPos))
                              ? chara->m_posGoal
                              : chara->m_pos;
    chara->turnRot(rot.calcRot(pos),
                   type, time);
    m_chara->mount(nullptr, "", mm::Vec3::zero, mm::Vec3::zero);
}

void ObjectChara::linerRotAxis(const RotAxis& rot, float time, CV_TYPE type) {
    m_rot = rot;
    CharaObj* chara = m_chara;
    const mm::Vec3& pos = (chara->m_cmdQueue0.contains(&chara->m_walkPos) ||
                           chara->m_cmdQueue1.contains(&chara->m_walkPos) ||
                           chara->m_cmdQueue1.contains(&chara->m_linerPos))
                              ? chara->m_posGoal
                              : chara->m_pos;
    chara->linerRot(rot.calcRot(pos),
                    time, type);
    m_chara->mount(nullptr, "", mm::Vec3::zero, mm::Vec3::zero);
}

// a drag rectangle holding the object makes it a manipulator target, one not holding it drops it
bool ObjectChara::OnBouRectSelect(const IBouCallback::SelectParam& param) {
    if (param.m_rect->isInside(mm::Vec3(m_chara->m_pos))) {
        mm::mtl::Singleton<ManiManager>::getPtr()->addManipulate(this, static_cast<MANI_TYPE>(0));
        return true;
    }
    mm::mtl::Singleton<ManiManager>::getPtr()->removeManipulate(this);
    return false;
}

void ObjectChara::OnManiSetPos(IManiCallback::SetParam& param) {
    mm::Vec3 trans = param.m_mtx.getTrans();
    PosAxis pos = m_pos;
    mm::Mat44 inv = pos.calcOrigMatInv();
    pos.m_value = mm::Vec3(trans.x * inv.m[0][0] + trans.y * inv.m[1][0] + trans.z * inv.m[2][0] + inv.m[3][0],
                           trans.x * inv.m[0][1] + trans.y * inv.m[1][1] + trans.z * inv.m[2][1] + inv.m[3][1],
                           trans.x * inv.m[0][2] + trans.y * inv.m[1][2] + trans.z * inv.m[2][2] + inv.m[3][2]);
    setPosAxis(pos);
}

// the frame is the rotation about y by the axis' offset at the character's position, the matrix the rotation about
// y relative to it (the goal rotation while a turn or liner rotation is queued)
bool ObjectChara::OnManiStartRot(IManiCallback::StartParam& param) {
    mm::Vec3 pos = m_chara->m_pos;
    float ofsY = mm::mtl::Singleton<DataManager>::getPtr()->getRotOfsY(m_rot.m_type, pos);
    mm::Mat44 frame;
    frame.setRotY(ofsY);
    frame.setTransRow(m_chara->m_pos);
    CharaObj* chara = m_chara;
    const mm::Vec3& rot = chara->m_cmdQueue0.contains(&chara->m_turnRot) ||
                                  chara->m_cmdQueue1.contains(&chara->m_turnRot) ||
                                  chara->m_cmdQueue1.contains(&chara->m_linerRot)
                              ? chara->m_rotGoal
                              : chara->m_rot;
    mm::Mat44 mtx;
    mtx.setRotY(rot.y - ofsY);
    param.m_frame = frame;
    param.m_mtx = mtx;
    return true;
}

void ObjectChara::OnManiSetRot(IManiCallback::SetParam& param) {
    const mm::Mat44& mtx = param.m_mtx;
    mm::Vec3 r;
    r.x = mm::asin(-mtx.m[2][1]);
    if (r.x < 1.57079637f) {
        if (r.x > -1.57079637f) {
            r.z = ::atan2f(mtx.m[0][1], mtx.m[1][1]);
            r.y = ::atan2f(mtx.m[2][0], mtx.m[2][2]);
        } else {
            r.z = ::atan2f(mtx.m[0][2], mtx.m[0][0]);
            r.y = 0.0f;
        }
    } else {
        r.z = ::atan2f(mtx.m[0][2], mtx.m[0][0]);
        r.y = 0.0f;
    }
    RotAxis rot = m_rot;
    mm::Vec3 pos = m_chara->m_pos;
    rot.m_value = mm::Vec3(0.0f, r.y - mm::mtl::Singleton<DataManager>::getPtr()->getRotOfsY(rot.m_type, pos), 0.0f);
    setRotAxis(rot);
}

ObjectEffect::ObjectEffect(const char* name)
    : Object(static_cast<OBJTYPE>(4), name), pad_150(false), pad_190(0) {
    m_effect = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) EffectObj(name);
    m_caster = 0;
    m_mountActor = 0;
    m_mountName = "";
    m_mountPos = mm::Vec3::zero;
    m_mountFlag = false;
    m_mountType = (EVT_attachtype)0;
    m_mountMtx = mm::Mat44(mm::Mat44::identity);
    pad_150 = false;
    pad_190 = 0;
}

ObjectEffect::~ObjectEffect() {
    if (m_effect) {
        delete m_effect;
        m_effect = nullptr;
    }
}

void ObjectEffect::end() {
    if (m_effect) {
        m_effect->end();
    }
}

// run by ObjectEffect::update and queued by EffectObj::play, moveTo, turnTo, colorTo, playAnim (not written yet);
// the table is built by the EffectObj constructor, which instantiates the destructor (an explicit instantiation
// would make D1 an alias of D2 that ~EffectObj and D0 cannot inline)
template void CmdQueue<6, 0>::update();
template void CmdQueue<6, 0>::erase(const ICmd* cmd);
template void CmdQueue<6, 0>::push_back(ICmd* cmd, const CmdParam& param);

void ObjectEffect::tail() {
    m_effect->m_ctrl.update();
}

// a drag rectangle holding the object makes it a manipulator target, one not holding it drops it
bool ObjectEffect::OnBouRectSelect(const IBouCallback::SelectParam& param) {
    if (param.m_rect->isInside(mm::Vec3(m_effect->m_ctrl.m_pos))) {
        mm::mtl::Singleton<ManiManager>::getPtr()->addManipulate(this, static_cast<MANI_TYPE>(0));
        return true;
    }
    mm::mtl::Singleton<ManiManager>::getPtr()->removeManipulate(this);
    return false;
}

void ObjectEffect::OnManiSetPos(IManiCallback::SetParam& param) {
    mm::Vec3 trans = param.m_mtx.getTrans();
    PosAxis pos = m_pos;
    mm::Mat44 inv = pos.calcOrigMatInv();
    pos.m_value = mm::Vec3(trans.x * inv.m[0][0] + trans.y * inv.m[1][0] + trans.z * inv.m[2][0] + inv.m[3][0],
                           trans.x * inv.m[0][1] + trans.y * inv.m[1][1] + trans.z * inv.m[2][1] + inv.m[3][1],
                           trans.x * inv.m[0][2] + trans.y * inv.m[1][2] + trans.z * inv.m[2][2] + inv.m[3][2]);
    setPosAxis(pos);
}

void ObjectEffect::setPosAxis(const PosAxis& pos) {
    m_pos = pos;
    EffectObj* effect = m_effect;
    mm::Vec3 value = mm::mtl::Singleton<DataManager>::getPtr()->axis2pos(pos.m_type, pos.m_value.x, pos.m_value.y,
                                                                          pos.m_value.z);
    if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        effect->m_ctrl.m_pos = value;
    }
}

void ObjectEffect::OnManiSetRot(IManiCallback::SetParam& param) {
    const mm::Mat44& mtx = param.m_mtx;
    mm::Vec3 r;
    r.x = mm::asin(-mtx.m[2][1]);
    if (r.x < 1.57079637f) {
        if (r.x > -1.57079637f) {
            r.z = ::atan2f(mtx.m[0][1], mtx.m[1][1]);
            r.y = ::atan2f(mtx.m[2][0], mtx.m[2][2]);
        } else {
            r.z = -::atan2f(mtx.m[0][2], mtx.m[0][0]);
            r.y = 0.0f;
        }
    } else {
        r.z = ::atan2f(mtx.m[0][2], mtx.m[0][0]);
        r.y = 0.0f;
    }
    RotAxis rot = m_rot;
    mm::Vec3 pos = m_effect->m_ctrl.m_pos;
    rot.m_value = mm::Vec3(r.x, r.y - mm::mtl::Singleton<DataManager>::getPtr()->getRotOfsY(rot.m_type, pos), r.z);
    setRotAxis(rot);
}

void ObjectEffect::setRotAxis(const RotAxis& rot) {
    m_rot = rot;
    EffectObj* effect = m_effect;
    const mm::Vec3& pos = effect->m_ctrl.m_pos;
    mm::Vec3 value = rot.calcRot(pos);
    if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        effect->m_ctrl.m_rot = value;
    }
}

void ObjectEffect::linerPosAxis(const PosAxis& pos, float time, CV_TYPE type) {
    m_pos = pos;
    m_effect->moveTo(mm::mtl::Singleton<DataManager>::getPtr()->axis2pos(pos.m_type, pos.m_value.x, pos.m_value.y,
                                                                          pos.m_value.z),
                     time, type);
}

void ObjectEffect::linerRotAxis(const RotAxis& rot, float time, CV_TYPE type) {
    m_rot = rot;
    EffectObj* effect = m_effect;
    const mm::Vec3& pos = effect->m_ctrl.m_pos;
    effect->turnTo(rot.calcRot(pos),
                   time, type);
}

void ObjectEffect::setMount(IAttachActor* actor, const char* name, const mm::Vec3& pos, bool flag,
                            EVT_attachtype type) {
    EffectObj* effect = m_effect;
    if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        effect->m_ctrl.setMount(actor, name, pos, flag, type);
    }
    m_caster = 0;
    m_mountActor = actor;
    m_mountName = name;
    m_mountPos = pos;
    m_mountFlag = flag;
    m_mountType = type;
}

// "ルート", "キャラツリー", "カメラツリー", "エフェクトツリー", "ライトツリー" in Shift-JIS
const char ObjectList::ROOT_TREE[64] = "\x83\x8b\x81\x5b\x83\x67";
const char ObjectList::CHR_TREE[64] = "\x83\x4c\x83\x83\x83\x89\x83\x63\x83\x8a\x81\x5b";
const char ObjectList::CAM_TREE[64] = "\x83\x4a\x83\x81\x83\x89\x83\x63\x83\x8a\x81\x5b";
const char ObjectList::EFF_TREE[64] = "\x83\x47\x83\x74\x83\x46\x83\x4e\x83\x67\x83\x63\x83\x8a\x81\x5b";
const char ObjectList::LGT_TREE[64] = "\x83\x89\x83\x43\x83\x67\x83\x63\x83\x8a\x81\x5b";

// a root object with the four category objects below it
ObjectList::ObjectList(const char* name, bool flag)
    : m_flags(0), m_name(name), m_root(), m_categories(), m_active(), pad_80(), m_counts() {
    if (flag) {
        m_flags |= 1;
    } else {
        m_flags &= ~1;
    }
    m_root = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
        ObjectTree(ROOT_TREE);
    m_categories[0] = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
        ObjectTree(CHR_TREE);
    {
        Object* parent = m_root;
        if (parent->m_child == nullptr) {
            parent->m_child = m_categories[0];
        } else {
            Object* last = parent->m_child;
            while (last->m_next) {
                last = last->m_next;
            }
            last->m_next = m_categories[0];
        }
    }
    m_counts[0] = 0;
    m_categories[1] = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
        ObjectTree(CAM_TREE);
    {
        Object* parent = m_root;
        if (parent->m_child == nullptr) {
            parent->m_child = m_categories[1];
        } else {
            Object* last = parent->m_child;
            while (last->m_next) {
                last = last->m_next;
            }
            last->m_next = m_categories[1];
        }
    }
    m_counts[1] = 0;
    m_categories[2] = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
        ObjectTree(EFF_TREE);
    {
        Object* parent = m_root;
        if (parent->m_child == nullptr) {
            parent->m_child = m_categories[2];
        } else {
            Object* last = parent->m_child;
            while (last->m_next) {
                last = last->m_next;
            }
            last->m_next = m_categories[2];
        }
    }
    m_counts[2] = 0;
    m_categories[3] = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
        ObjectTree(LGT_TREE);
    {
        Object* parent = m_root;
        if (parent->m_child == nullptr) {
            parent->m_child = m_categories[3];
        } else {
            Object* last = parent->m_child;
            while (last->m_next) {
                last = last->m_next;
            }
            last->m_next = m_categories[3];
        }
    }
    m_counts[3] = 0;
    m_active = nullptr;
    pad_80 = nullptr;
}

// the walks to the end of the first three categories come first and use nothing (as in startPage)
ObjectList::~ObjectList() {
    for (Object* last = m_categories[0]->m_child; last; last = last->m_next) {
    }
    for (Object* last = m_categories[1]->m_child; last; last = last->m_next) {
    }
    for (Object* last = m_categories[2]->m_child; last; last = last->m_next) {
    }
    if (m_root) {
        clearSub(m_root);
    }
    if (Object* parent = m_categories[2]) {
        Object* child = parent->m_child;
        while (child) {
            Object* next = child->m_next;
            delete child;
            child = next;
        }
        parent->m_child = nullptr;
    }
    m_counts[2] = 0;
    if (Object* parent = m_categories[0]) {
        Object* child = parent->m_child;
        while (child) {
            Object* next = child->m_next;
            delete child;
            child = next;
        }
        parent->m_child = nullptr;
    }
    m_counts[0] = 0;
    if (Object* parent = m_categories[1]) {
        Object* child = parent->m_child;
        while (child) {
            Object* next = child->m_next;
            delete child;
            child = next;
        }
        parent->m_child = nullptr;
    }
    m_counts[1] = 0;
    if (Object* parent = m_categories[3]) {
        Object* child = parent->m_child;
        while (child) {
            Object* next = child->m_next;
            delete child;
            child = next;
        }
        parent->m_child = nullptr;
    }
    m_counts[3] = 0;
    if (m_root) {
        m_root->m_child = nullptr;
    }
    for (int i = 3; i >= 0; --i) {
        if (m_categories[i]) {
            delete m_categories[i];
            m_categories[i] = nullptr;
        }
    }
    if (m_root) {
        delete m_root;
        m_root = nullptr;
    }
    m_flags = 0;
    m_active = nullptr;
    pad_80 = nullptr;
}

void ObjectList::clearSub(Object* obj) {
    obj->clear();
    for (Object* child = obj->m_child; child; child = child->m_next) {
        clearSub(child);
    }
}

void ObjectList::startSceneSub(Object* obj) {
    obj->start();
    for (Object* child = obj->m_child; child; child = child->m_next) {
        startSceneSub(child);
    }
}

// empties the effect category: each effect leaves BouManager's list, then the objects are deleted
void ObjectList::startPage() {
    for (Object* obj = m_categories[2]->m_child; obj; obj = obj->m_next) {
        BouManager* bou = mm::mtl::Singleton<BouManager>::getPtr();
        for (IBouCallback** it = bou->m_callbacks.begin(); it != bou->m_callbacks.end(); ++it) {
            if (*it == obj) {
                bou->m_callbacks.erase(it);
                break;
            }
        }
    }
    Object* parent = m_categories[2];
    Object* last = parent->m_child;
    while (last) {
        last = last->m_next;
    }
    if (parent) {
        Object* child = parent->m_child;
        while (child) {
            Object* next = child->m_next;
            delete child;
            child = next;
        }
        parent->m_child = nullptr;
    }
    m_counts[2] = 0;
    m_active = nullptr;
}

void ObjectList::endSceneSub(Object* obj) {
    obj->end();
    for (Object* child = obj->m_child; child; child = child->m_next) {
        endSceneSub(child);
    }
}

void ObjectList::updateSub(Object* obj) {
    obj->update();
    for (Object* child = obj->m_child; child; child = child->m_next) {
        updateSub(child);
    }
}

void ObjectList::renderSub(Object* obj) {
    if (obj->isLoading()) {
        obj->render(mm::Col4(0.5f, 0.5f, 0.5f, 0.5f));
    } else {
        obj->render(mm::Col4(1.0f, 1.0f, 1.0f, 0.5f));
    }
    for (Object* child = obj->m_child; child; child = child->m_next) {
        renderSub(child);
    }
}

void ObjectList::tailSub(Object* obj) {
    obj->tail();
    for (Object* child = obj->m_child; child; child = child->m_next) {
        tailSub(child);
    }
}

bool ObjectList::isLoadingSub(Object* obj) const {
    if (obj->isLoading()) {
        return true;
    }
    for (Object* child = obj->m_child; child; child = child->m_next) {
        if (isLoadingSub(child)) {
            return true;
        }
    }
    return false;
}

Object* ObjectList::createGfObj(const char* name, gf::GF_OBJ_HANDLE* handle) {
    ObjectChara* obj = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
        ObjectChara(name);
    obj->createGfObj(handle);
    Object* parent = m_categories[0];
    if (parent->m_child == nullptr) {
        parent->m_child = obj;
    } else {
        Object* last = parent->m_child;
        while (last->m_next) {
            last = last->m_next;
        }
        last->m_next = obj;
    }
    m_counts[0]++;
    mm::mtl::Singleton<BouManager>::getPtr()->m_callbacks.push_back(obj);
    m_active = obj;
    if (pad_80 == nullptr) {
        pad_80 = obj;
    }
    return obj;
}

gf::GF_OBJ_HANDLE* ObjectList::getDriverByBlade(unsigned int bladeId) {
    for (unsigned int id = 1; id <= 3; id++) {
        gf::GF_OBJ_HANDLE* driver = mm::mtl::Singleton<ObjectPartyList>::getPtr()->getDriver(id);
        gf::GF_OBJ_HANDLE* blade = mm::mtl::Singleton<ObjectPartyList>::getPtr()->getBlade(id);
        if (gf::GfObjAcc(blade).getBdatId() == bladeId) {
            return driver;
        }
    }
    return gf::GfGameManager::getPartyLeaderDriver();
}

Object* ObjectList::createGfObjBladeByPcID(const char* name, unsigned int pcId, unsigned int a) {
    if (!(m_flags & 1)) {
        return createGfObj(name, getBladeByDriver(pcId));
    }
    unsigned int blade = gf::GfDataDriver::getBlade(pcId, -1);
    unsigned int id = blade == 0 ? 1001 : blade;
    if (blade != 0) {
        bool exists = false;
        if (id == 1011 && m_categories[0]) {
            for (Object* obj = m_categories[0]->m_child; obj; obj = obj->m_next) {
                if (obj->m_type == 2) {
                    CharaObj* chara = static_cast<ObjectChara*>(obj)->m_chara;
                    if (chara && chara->pad_cec == 1 && chara->pad_cf0 == 2) {
                        exists = true;
                        break;
                    }
                }
            }
        }
        if (!exists) {
            return createGfObj(name, static_cast<CHARA_TYPE>(2), id, a, 0);
        }
    }
    mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("create ghost charactor[%s]", name);
    return createGhost(name);
}

gf::GF_OBJ_HANDLE* ObjectList::getBladeByDriver(unsigned int driverId) {
    for (unsigned int id = 1; id <= 3; id++) {
        gf::GF_OBJ_HANDLE* driver = mm::mtl::Singleton<ObjectPartyList>::getPtr()->getDriver(id);
        gf::GF_OBJ_HANDLE* blade = mm::mtl::Singleton<ObjectPartyList>::getPtr()->getBlade(id);
        if (gf::GfObjAcc(driver).getBdatId() == driverId) {
            return blade;
        }
    }
    return reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
}

Object* ObjectList::createCamera(const char* name, unsigned int id) {
    if (id < m_counts[1]) {
        Object* obj = m_categories[1]->m_child;
        if (id == 0) {
            return obj;
        }
        if (obj == nullptr) {
            return nullptr;
        }
        do {
            obj = obj->m_next;
        } while (obj != nullptr && --id != 0);
        return obj;
    }
    ObjectCamera* obj = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
        ObjectCamera(name, id);
    Object* parent = m_categories[1];
    if (parent->m_child == nullptr) {
        parent->m_child = obj;
    } else {
        Object* last = parent->m_child;
        while (last->m_next) {
            last = last->m_next;
        }
        last->m_next = obj;
    }
    m_counts[1]++;
    mm::mtl::Singleton<BouManager>::getPtr()->m_callbacks.push_back(obj);
    m_active = obj;
    return obj;
}

Object* ObjectList::createEffect(const char* name) {
    ObjectEffect* obj = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
        ObjectEffect(name);
    Object* parent = m_categories[2];
    if (parent->m_child == nullptr) {
        parent->m_child = obj;
    } else {
        Object* last = parent->m_child;
        while (last->m_next) {
            last = last->m_next;
        }
        last->m_next = obj;
    }
    m_counts[2]++;
    mm::mtl::Singleton<BouManager>::getPtr()->m_callbacks.push_back(obj);
    m_active = obj;
    return obj;
}

Object* ObjectList::createLight(const char* name, unsigned int id) {
    if (id < m_counts[3]) {
        Object* obj = m_categories[3]->m_child;
        if (id == 0) {
            return obj;
        }
        if (obj == nullptr) {
            return nullptr;
        }
        do {
            obj = obj->m_next;
        } while (obj != nullptr && --id != 0);
        return obj;
    }
    ObjectLight* obj = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
        ObjectLight(name, id);
    Object* parent = m_categories[3];
    if (parent->m_child == nullptr) {
        parent->m_child = obj;
    } else {
        Object* last = parent->m_child;
        while (last->m_next) {
            last = last->m_next;
        }
        last->m_next = obj;
    }
    m_counts[3]++;
    m_active = obj;
    return obj;
}

void ObjectList::setActivePath(const char* path) {
    Object* root = m_root;
    if (root == nullptr) {
        return;
    }
    if (*path == '\0') {
        m_active = nullptr;
        return;
    }
    Object* found = nullptr;
    {
        char buf[512];
        char* rest = nullptr;
        strcpy(buf, path);
        strtok_r(buf, "/", &rest);
        for (Object* child = root->m_child; child; child = child->m_next) {
            if (strcmp(buf, child->m_name.m_str) == 0) {
                found = child->searchByPath(path);
                break;
            }
        }
    }
    m_active = found;
    if (found == nullptr || found == m_root || found == m_categories[0] || found == m_categories[1] ||
        found == m_categories[2] || found == m_categories[3]) {
        m_active = nullptr;
    }
}

Object* ObjectList::searchByNameSub(Object* obj, const char* name) {
    if (strcmp(name, obj->m_name.m_str) == 0) {
        return obj;
    }
    for (Object* child = obj->m_child; child; child = child->m_next) {
        Object* found = searchByNameSub(child, name);
        if (found) {
            return found;
        }
    }
    return nullptr;
}

void ObjectList::listupObject(mm::mtl::FixedVector<unsigned int, 256>& list, unsigned int type, bool append) {
    if (!append) {
        list.clear();
    }
    if (m_categories[0] == nullptr) {
        return;
    }
    for (Object* obj = m_categories[0]->m_child; obj && list.size() < 256; obj = obj->m_next) {
        ObjectChara* chara = static_cast<ObjectChara*>(obj);
        if (obj->m_type == 2 && chara->m_chara->m_gfHandle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            gf::GfObjAcc acc(chara->m_chara->m_gfHandle);
            if (acc.getType() == type) {
                list.push_back(acc.getBdatId());
            }
        }
    }
}

void ObjectManager::updateCurrent() {
    if (strcmp(m_sceneName.m_str, m_currentName.m_str) == 0) {
        return;
    }
    m_current = searchScene(m_sceneName.m_str);
    if (m_current) {
        m_currentName = m_sceneName;
        return;
    }
    m_current = createScene(m_sceneName.m_str);
    if (m_current) {
        m_currentName = m_sceneName;
    }
}

void ObjectManager::render() {
    if (isDisp() || mm::mtl::Singleton<CharaManager>::getPtr()->isCharaDisp() ||
        mm::mtl::Singleton<CharaManager>::getPtr()->isFacialDisp() ||
        mm::mtl::Singleton<CharaManager>::getPtr()->isBoneDisp() ||
        mm::mtl::Singleton<EffectManager>::getPtr()->isEffectDisp() ||
        mm::mtl::Singleton<LightManager>::getPtr()->isLightDisp()) {
        if (m_current) {
            m_current->render();
        }
    }
}

Object* ObjectList::createGfObjPcByWalkID(const char* name, unsigned int walkId, unsigned int a) {
    if (!(m_flags & 1)) {
        return createGfObj(name, mm::mtl::Singleton<ObjectPartyList>::getPtr()->getDriver(walkId));
    }
    gf::GF_OBJ_HANDLE* handle = mm::mtl::Singleton<ObjectPartyList>::getPtr()->getDriver(walkId);
    if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(handle);
        return createGfObj(name, static_cast<CHARA_TYPE>(1), acc.getBdatId(), a, 0);
    }
    mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("create ghost charactor[%s]", name);
    return createGhost(name);
}

Object* ObjectList::createGfObjPartyIn(const char* name, CHARA_TYPE type, unsigned int id, unsigned int a,
                                       unsigned int b) {
    switch (type) {
    case 1:
        if (gf::GfDataDriver::isActivateUnuse(id)) {
            mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("create ghost charactor[%s]", name);
            return createGhost(name);
        }
        break;
    case 2:
        if (gf::GfDataBlade::isActivateUnuse(id)) {
            mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("create ghost charactor[%s]", name);
            return createGhost(name);
        }
        break;
    case 3:
        if (gf::GfGameManager::isGameTypeIra()) {
            if (id == 0xe4b) {
                if (!gf::GfGameUtil::isEnableIraSatahiko()) {
                    mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("create ghost charactor[%s]", name);
                    return createGhost(name);
                }
            } else if (id == 0xe4c) {
                if (!gf::GfGameUtil::isEnableIraMilto()) {
                    mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("create ghost charactor[%s]", name);
                    return createGhost(name);
                }
            }
        }
        break;
    default:
        break;
    }
    return createGfObj(name, type, id, a, b);
}

Object* ObjectManager::createGfObjPcByWalkID(const char* name, unsigned int walkId, unsigned int a) {
    bool skip = mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast();
    updateCurrent();
    if (skip) {
        return m_current->createGhost(name);
    }
    return m_current->createGfObjPcByWalkID(name, walkId, a);
}

// 1.0.0's ObjectList::createGfObjPcByBladeID: the driver of that blade, or (bit 0 of m_flags) a new driver of
// the blade's creator (3 when it has none)
inline Object* ObjectList::createGfObjPcByBladeID(const char* name, unsigned int bladeId, unsigned int a) {
    if (!(m_flags & 1)) {
        return createGfObj(name, getDriverByBlade(bladeId));
    }
    int creator = gf::GfDataBlade::getCreator(bladeId);
    return createGfObj(name, static_cast<CHARA_TYPE>(1), creator == 0 ? 3 : creator, a, 0);
}

Object* ObjectManager::createGfObjPcByBladeID(const char* name, unsigned int bladeId, unsigned int a) {
    bool skip = mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast();
    updateCurrent();
    if (skip) {
        return m_current->createGhost(name);
    }
    return m_current->createGfObjPcByBladeID(name, bladeId, a);
}

Object* ObjectManager::createGfObjBlByWalkID(const char* name, unsigned int walkId, unsigned int a) {
    bool skip = mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast();
    updateCurrent();
    if (skip) {
        return m_current->createGhost(name);
    }
    return m_current->createGfObjBlByWalkID(name, walkId, a);
}

Object* ObjectManager::createGfObjBladeByPcID(const char* name, unsigned int pcId, unsigned int a) {
    bool skip = mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast();
    updateCurrent();
    if (skip) {
        return m_current->createGhost(name);
    }
    return m_current->createGfObjBladeByPcID(name, pcId, a);
}

Object* ObjectManager::createGfObjPartyIn(const char* name, CHARA_TYPE type, unsigned int id, unsigned int a, unsigned int b) {
    bool skip = mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast();
    updateCurrent();
    if (skip) {
        return m_current->createGhost(name);
    }
    return m_current->createGfObjPartyIn(name, type, id, a, b);
}

Object* ObjectManager::createGfObj(const char* name, CHARA_TYPE type, unsigned int id, unsigned int a, unsigned int b) {
    bool skip = mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast();
    updateCurrent();
    if (skip) {
        return m_current->createGhost(name);
    }
    return m_current->createGfObj(name, type, id, a, b);
}

Object* ObjectManager::createModel(const char* name, const char* model, unsigned int a, unsigned int b) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        updateCurrent();
        return m_current->createGhost(name);
    }
    mm::mtl::FixStr<128> path(model);
    gf::GfGameEvent::replaceEquipModel(path);
    updateCurrent();
    return m_current->createModel(name, path.m_str, a, b);
}

Object* ObjectManager::createCamera(const char* name, unsigned int id) {
    updateCurrent();
    return m_current->createCamera(name, id);
}

Object* ObjectManager::createEffect(const char* name) {
    updateCurrent();
    return m_current->createEffect(name);
}

Object* ObjectManager::createLight(const char* name, unsigned int id) {
    updateCurrent();
    return m_current->createLight(name, id);
}

// 1.0.0's createScene (same signature): a new scene list, added to m_scenes
ObjectList* ObjectManager::createScene(const char* name) {
    ObjectList* list = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
        ObjectList(name, m_flags & 1);
    m_scenes.push_back(list);
    return list;
}

inline void ObjectManager::init() {
    m_flags = 0;
    m_sceneName = "default";
    m_currentName = "";
    m_current = nullptr;
    mm::mtl::Singleton<ObjectPartyList>::getPtr()->init();
}

inline void ObjectManager::clear() {
    for (unsigned long i = 0; i < m_scenes.size(); i++) {
        if (m_scenes[i]) {
            delete m_scenes[i];
            m_scenes[i] = nullptr;
        }
    }
    m_scenes.clear();
    m_flags = 0;
    m_sceneName = "default";
    m_currentName = "";
    m_current = nullptr;
}

inline void ObjectManager::setupScene() {
    m_sceneName = mm::mtl::PtrSingleton<Manager>::sys()->m_sceneName.m_str;
    updateCurrent();
}

inline void ObjectManager::startScene() {
    m_sceneName = mm::mtl::PtrSingleton<Manager>::sys()->m_sceneName.m_str;
    updateCurrent();
    if (m_current) {
        m_current->startScene();
    }
}

inline void ObjectManager::startPage() {
    if (m_current) {
        m_current->startPage();
    }
}

inline void ObjectManager::endScene() {
    if (m_current) {
        m_current->endScene();
    }
}

inline void ObjectManager::update() {
    if (m_current) {
        m_current->update();
    }
}

inline void ObjectManager::tail() {
    if (m_current) {
        m_current->tail();
    }
}

void ObjectManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
        init();
        break;
    case 5:
        setupScene();
        break;
    case 7:
        startScene();
        break;
    case 8:
        startPage();
        break;
    case 10:
        endScene();
        break;
    case 12:
        clear();
        break;
    case 14:
        update();
        break;
    case 16:
        render();
        break;
    case 18:
        tail();
        break;
    default:
        break;
    }
}

Object* ObjectManager::searchByName(const char* name) {
    ObjectList* list = m_current;
    if (list) {
        Object* root = list->m_root;
        if (root) {
            Object* obj = ObjectList::searchByNameSub(root, name);
            if (!obj || obj == root) {
                return nullptr;
            }
            for (int i = 0; i < 4; ++i) {
                if (obj == list->m_categories[i]) {
                    return nullptr;
                }
            }
            return obj;
        }
    }
    return nullptr;
}

}  // namespace event

#include "classes/event/CharaManager.h"
#include "classes/event/QuestManager.h"
#include "classes/event/StatusManager.h"
#include "classes/gf/GfGameEvent.h"

namespace event {

CharaManager::CharaManager() : m_modeFlags(0), m_dispFlags(0), m_offscrID(0), m_reuseFlag(0) {}

void CharaManager::loadResource(const char* name) {
    if (isStreamMode()) {
        return;
    }
    mm::mtl::Singleton<ResManager>::getPtr()->load(mm::mtl::Singleton<Extend>::getPtr()->anm(name), nullptr, false);
}

void CharaManager::loadMdlstream(float frame, const char* name, unsigned int id) {
    bool useHood = isUseHood();
    if (isOffscrMode()) {
        id = m_offscrID;
    }
    if (isStreamMode()) {
        mm::mtl::FixStr<128> path(name);
        gf::GfGameEvent::replaceEquipModel(path);
        mm::mtl::Singleton<MdlstmManager>::getPtr()->load(frame, path.m_str, id, useHood);
    }
}

void CharaManager::clear() {
    m_offscrID = 0;
    m_reuseFlag = 0;
    m_modeFlags = 0;
}

void CharaManager::OnEventProc(event::MSG_TYPE msg) {
    if (msg == 4) {
        clear();
    }
}

}  // namespace event

#include "classes/gf/GfQuestEvent.h"

namespace event {

QuestManager::QuestManager() : m_flags(0) {}

void QuestManager::clear() {
    m_flags = 0;
}

bool QuestManager::entry(unsigned int id, bool* result) {
    if (!(m_flags & 1)) {
        gf::GfQuestEvent::setQuestEntry(id);
        m_flags |= 1;
    }
    if (gf::GfQuestEvent::isActive()) {
        mm::mtl::Singleton<SkipManager>::getPtr()->skip(false, 0.0f);
        mm::mtl::Singleton<SkipManager>::getPtr()->setSkipVolume(false);
        mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(3), true);
        return false;
    }
    mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(3), false);
    m_flags = 0;
    if (result != nullptr) {
        *result = gf::GfQuestEvent::getQuestState(id) != 0;
    }
    return true;
}

bool QuestManager::setComp(unsigned int id, unsigned int task, bool) {
    if (!(m_flags & 1)) {
        gf::GfQuestEvent::setQuestComp(id, task);
        m_flags |= 1;
    }
    if (gf::GfQuestEvent::isActive()) {
        mm::mtl::Singleton<SkipManager>::getPtr()->skip(false, 0.0f);
        mm::mtl::Singleton<SkipManager>::getPtr()->setSkipVolume(false);
        mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(3), true);
        return false;
    }
    mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(3), false);
    m_flags = 0;
    return true;
}

bool QuestManager::disp(unsigned int id, bool result) {
    if (!(m_flags & 1)) {
        if (result) {
            gf::GfQuestEvent::openResult(id);
        } else {
            gf::GfQuestEvent::openEntry(id);
        }
        m_flags |= 1;
    }
    if (gf::GfQuestEvent::isActive()) {
        mm::mtl::Singleton<SkipManager>::getPtr()->skip(false, 0.0f);
        mm::mtl::Singleton<SkipManager>::getPtr()->setSkipVolume(false);
        mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(3), true);
        return false;
    }
    mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(3), false);
    m_flags = 0;
    return true;
}

void QuestManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
        clear();
        break;
    case 12:
        clear();
        break;
    default:
        break;
    }
}

StatusManager::StatusManager() : m_flags(0) {}


void StatusManager::init() {
    clear();
    gf::GfGameEvent::setCancelFlag(false);
}

void StatusManager::clear() {
    m_list.clear();
    m_flags = 0;
}

void StatusManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
        init();
        break;
    case 12:
        clear();
        break;
    default:
        break;
    }
}

void StatusManager::log(const char*, const char* format, ...) {
    char buffer[512];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
}

}  // namespace event


#include "classes/event/DofManager.h"
#include "classes/event/FadeManager.h"
#include "classes/event/TextManager.h"
#include "fw/FwDebug.h"
#include "ml/ScnRenderDrSysParmAcc.h"
#include "classes/event/SkipManager.h"
#include "classes/gf/GfGameManager.h"

namespace event {

DofManager::DofManager()
    : pad_10(0), m_flags(0), m_type(1), m_dist(0.0f), m_curDist(0.0f), m_range(5.0f), m_autoFocus(false), m_focusNum(0),
      m_focusMin(0.1f), m_pixelRatio(5.0f), m_lens(0.6f), m_strength(4.0f), m_blend(1.0f), m_pixelLv(0), m_hlvMode(false), m_name("") {}

void DofManager::update() {
    if (!(m_flags & 1)) return;
    if (m_autoFocus) {
        ml::ScnRenderDrSysParmAcc acc(Manager::get()->m_scn->m_renderDrSys, 0);
        acc.setDOF(true);
        acc.setDOFOverride(true);
        acc.setDoFDistance(0.0f);
        acc.setDoFRange(0.0f);
        acc.setDOFAutoFocus(true);
        acc.setDOFFocusNum(m_focusNum);
        acc.setDOFFocusMin(m_focusMin);
        acc.setDoFPixlRatio(m_pixelRatio);
        acc.setDoFLens(m_lens);
        acc.setDoFStrength(m_strength);
        acc.setDoFBlend(m_blend);
        acc.setDofPixlLv(m_pixelLv);
        acc.setDofHLvMode(m_hlvMode);
        m_flags &= ~2;
    } else {
        if (m_type == 0) return;
        if (m_flags & 2) m_curDist = calcDist(m_type, m_dist);
        ml::ScnRenderDrSysParmAcc acc(Manager::get()->m_scn->m_renderDrSys, 0);
        acc.setDOF(true);
        acc.setDOFOverride(true);
        acc.setDoFDistance(m_curDist);
        acc.setDoFRange(m_range);
        acc.setDOFAutoFocus(false);
        acc.setDOFFocusNum(0);
        acc.setDOFFocusMin(0.0f);
        acc.setDoFPixlRatio(m_pixelRatio);
        acc.setDoFLens(m_lens);
        acc.setDoFStrength(m_strength);
        acc.setDoFBlend(m_blend);
        acc.setDofPixlLv(m_pixelLv);
        acc.setDofHLvMode(m_hlvMode);
        m_flags &= ~2;
    }
}

float DofManager::calcDist(int type, float dist) {
    if (type < 3) {
        if (type == 2) {
            CharaObj* chara = mm::mtl::Singleton<TextManager>::getPtr()->pad_5d0;
            if (chara != nullptr) return calcDistSub(chara, dist);
        }
        return dist;
    }
    ObjectList* cur = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
    unsigned int num = cur != nullptr ? cur->m_counts[0] + 3 : 3;
    if (num < (unsigned int)type) return dist;
    ObjectManager* mgr = mm::mtl::Singleton<ObjectManager>::getPtr();
    mgr->updateCurrent();
    Object* cat = mgr->m_current->m_categories[0];
    if (cat == nullptr || cat->m_child == nullptr) return dist;
    int index = type - 3;
    for (Object* obj = cat->m_child; obj != nullptr; obj = obj->m_next) {
        if (index == 0) return calcDistSub(static_cast<ObjectChara*>(obj)->m_chara, dist);
        index--;
    }
    return dist;
}

void DofManager::render() {
    if (!(pad_10 & 1)) return;
    ml::ScnRenderDrSysParmAcc acc(Manager::get()->m_scn->m_renderDrSys, 0);
    int x = ml::DevGraph::getRootWidth() - 200;
    int y = ml::DevGraph::getRootHeight() - 275;
    fw::debug::drawSquare2D(mm::Rect<int>(x, y, 180, 210), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<int>(x, y, 180, 210), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(x + 5, y + 5, "DOF");
    if (acc.isDOFAutoFocus()) {
        fw::debug::drawFont(x + 5, y + 5, "         [simple]");
    } else {
        fw::debug::drawFont(x + 5, y + 5, "         [distance]");
    }
    if (acc.isDOF()) {
        int px = x + 10;
        int py = y + 22;
        if (acc.isDOFAutoFocus()) {
            if (!(acc.getDOFFocusNum() > 0)) {
                fw::debug::drawFont(px, py, "foNo:     AUTO");
            } else {
                fw::debug::drawFont(px, py, "foNo:     %d", acc.getDOFFocusNum());
            }
            fw::debug::drawFont(px, py + 17, "foMin:    %.2f", acc.getDOFFocusMin());
        } else {
            fw::debug::drawFont(px, py, "axis:     %s", getAxisName(m_type));
            fw::debug::drawFont(px, py + 17, "dist:     %.2f", acc.getDoFDistance());
            fw::debug::drawFont(px, py + 34, "range:    %.2f", acc.getDoFRange());
        }
        fw::debug::drawFont(x + 5, y + 85, "DETAIL");
        if (m_name[0] != '\0') fw::debug::drawFont(x + 5, y + 85, "         [%s]", m_name);
        fw::debug::drawFont(x + 10, y + 102, "pixel:    %.2f", acc.getDoFPixlRatio());
        fw::debug::drawFont(x + 10, y + 119, "lens:     %.2f", acc.getDoFLens());
        fw::debug::drawFont(x + 10, y + 136, "strength: %.2f", acc.getDoFStrength());
        fw::debug::drawFont(x + 10, y + 153, "blend:    %.2f", acc.getDoFBlend());
        fw::debug::drawFont(x + 10, y + 170, "pixelLv:  %d", acc.getDofPixlLv());
        fw::debug::drawFont(x + 10, y + 187, "hlv:  %s", acc.isDofHLvMode() ? "ON" : "OFF");
    }
}

const char* DofManager::getAxisName(int axis) {
    if (axis < 3) {
        if (axis == 1) return "CAM";
        if (axis == 2) return "SAY";
        return "NONE";
    }
    ObjectList* cur = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
    unsigned int num = cur != nullptr ? cur->m_counts[0] + 3 : 3;
    if (num < (unsigned int)axis) return "NONE";
    ObjectManager* mgr = mm::mtl::Singleton<ObjectManager>::getPtr();
    mgr->updateCurrent();
    Object* cat = mgr->m_current->m_categories[0];
    if (cat == nullptr || cat->m_child == nullptr) return "ERR";
    int index = axis - 3;
    for (Object* obj = cat->m_child; obj != nullptr; obj = obj->m_next) {
        if (index == 0) return obj->m_name.m_str;
        index--;
    }
    return "ERR";
}

float DofManager::calcDistSub(CharaObj* chara, float) {
    mm::Vec3 eye = mm::mtl::Singleton<CamManager>::getPtr()->m_interfaces[0]->m_eye;
    mm::Vec3 tar = mm::mtl::Singleton<CamManager>::getPtr()->m_interfaces[0]->m_target;
    mm::Vec3 vec = chara->m_pos + mm::Vec3(0.0f, chara->m_eyeHeight, 0.0f) - eye;
    float dist = vec.length();
    vec.normalize();
    mm::Vec3 dir = mm::Vec3(tar) - mm::Vec3(eye);  // the copies give the original's operand order (zkit sweep)
    dir.normalize();
    return dist * vec.dot(dir);
}

void DofManager::play(int type, int id) {
    unsigned char* fp = Bdat::getFP("EVT_dof");
    Bdat::uVal dist, range, pixel, lens, strength, blend;
    dist.ulong = Bdat::getValCheck(fp, "dist", id, 8);
    range.ulong = Bdat::getValCheck(fp, "range", id, 8);
    pixel.ulong = Bdat::getValCheck(fp, "pixel", id, 8);
    lens.ulong = Bdat::getValCheck(fp, "lens", id, 8);
    strength.ulong = Bdat::getValCheck(fp, "strength", id, 8);
    blend.ulong = Bdat::getValCheck(fp, "blend", id, 8);
    int pixelLv = (short)Bdat::getValCheck(fp, "pixelLv", id, 5);
    bool hlv = (short)Bdat::getValCheck(fp, "hlv", id, 5) > 0;
    const char* name = reinterpret_cast<const char*>(Bdat::getValCheck(fp, "name", id, 7));
    play(type, dist.real, range.real, pixel.real, lens.real, strength.real, blend.real, pixelLv, hlv, name);
}

void DofManager::playSimple(int type, int id) {
    unsigned char* fp = Bdat::getFP("EVT_dof");
    Bdat::uVal foMin, pixel, lens, strength, blend;
    foMin.ulong = Bdat::getValCheck(fp, "foMin", id, 8);
    pixel.ulong = Bdat::getValCheck(fp, "pixel", id, 8);
    lens.ulong = Bdat::getValCheck(fp, "lens", id, 8);
    strength.ulong = Bdat::getValCheck(fp, "strength", id, 8);
    blend.ulong = Bdat::getValCheck(fp, "blend", id, 8);
    int pixelLv = (short)Bdat::getValCheck(fp, "pixelLv", id, 5);
    bool hlv = (short)Bdat::getValCheck(fp, "hlv", id, 5) > 0;
    const char* name = reinterpret_cast<const char*>(Bdat::getValCheck(fp, "name", id, 7));
    m_flags |= 3;
    m_autoFocus = true;
    m_focusNum = type;
    m_focusMin = foMin.real;
    m_pixelRatio = pixel.real;
    m_lens = lens.real;
    m_strength = strength.real;
    m_blend = blend.real;
    m_pixelLv = pixelLv;
    m_hlvMode = hlv;
    m_name = name;
}

FadeUpdater::FadeUpdater() : m_layer(0), m_requested(false), m_hasColor(false) {}

FadeCtrl::FadeCtrl() : pad_68(0) {
    m_updaters[0].m_layer = 0;
    m_updaters[1].m_layer = 1;
    m_updaters[2].m_layer = 2;
}

void FadeCtrl::clear() {
    for (int i = 0; i < 3; i++) {
        m_updaters[i].update();
        m_updaters[i].m_requested = false;
        m_updaters[i].m_hasColor = false;
    }
    pad_68 = 0;
}

void FadeCtrl::update() {
    for (int i = 0; i < 3; i++) m_updaters[i].update();
}

void DofManager::clear() {
    stop();
}

void DofManager::OnEventProc(event::MSG_TYPE msg) {
    // the cases' order keeps the two stop() tails apart (as the original's jump table has them)
    switch (msg) {
    case 4:
        clear();
        break;
    case 14:
        update();
        break;
    case 12:
        stop();
        break;
    case 17:
        render();
        break;
    default:
        break;
    }
}

void EffectCtrl::update() {
    while (!m_handles.empty()) {
        if (mm::mtl::PtrSingleton<fw::EffectManager>::sys()->isExist(*m_handles.begin())) {
            break;
        }
        if (m_caster != nullptr) {
            m_caster->setEffectCaster(false, *m_handles.begin());
        }
        if (m_mount != nullptr) {
            m_mount->setEffectMount(false, *m_handles.begin(), "", mm::Vec3::zero, false, static_cast<EVT_attachtype>(0));
        }
        m_handles.erase(m_handles.begin());
    }
    if (m_effect != 0) {
        if (m_caster != nullptr) {
            m_caster->setEffectCaster(true, m_effect);
        }
        if (m_mount != nullptr) {
            m_mount->setEffectMount(true, m_effect, m_mountName.m_str, m_mountPos, m_mountFlag, m_mountType);
        }
        effect::SendParam param;
        param.m_mtx.setRotXYZ(m_rot);
        param.m_mtx.setTransRow(m_pos);
        param.m_scale = m_scale;
        memcpy(param.m_color, &m_color, sizeof(param.m_color));
        param.m_rangeA = 1.0f;
        param.m_valueA = m_valueA;
        param.m_flagA = m_flagA;
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setViewnum(m_effect, m_param);
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setParam(m_effect, &param);
    }
    if (!m_handles.empty()) {
        effect::SendParam param;
        param.m_mtx.setRotXYZ(m_rot);
        param.m_mtx.setTransRow(m_pos);
        param.m_scale = m_scale;
        memcpy(param.m_color, &m_color, sizeof(param.m_color));
        param.m_rangeA = m_rangeA;
        param.m_valueA = 0.0f;
        param.m_flagA = m_flagA;
        for (unsigned long i = 0; i < m_handles.size(); i++) {
            mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setParam(m_handles[i], &param);
        }
    }
    if (m_effect != 0) {
        m_handles.push_back(m_effect);
        m_effect = 0;
    }
}

void EffectCtrl::genelate() {
    m_effect = fw::EffectManager::sys()->create(m_name.m_str, EffectManager::getPtr()->getResPack(), true);
    fw::EffectManager::sys()->setCategory(m_effect, static_cast<fw::EF_CATEGORY>(3));
}

inline void EffectCtrl::dead() {
    if (m_effect) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->dead(m_effect);
    }
    for (unsigned long i = 0; i < m_handles.size(); i++) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->dead(m_handles[i]);
    }
}

void EffectCtrl::kill() {
    if (m_caster != nullptr) {
        for (unsigned long i = 0; i < m_handles.size(); i++) {
            m_caster->setEffectCaster(false, m_handles[i]);
        }
    }
    if (m_mount != nullptr) {
        for (unsigned long i = 0; i < m_handles.size(); i++) {
            m_mount->setEffectMount(false, m_handles[i], "", mm::Vec3::zero, false, static_cast<EVT_attachtype>(0));
        }
    }
    if (m_effect != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(m_effect);
    }
    for (unsigned long i = 0; i < m_handles.size(); i++) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(m_handles[i]);
    }
}

void EffectCtrl::setCaster(IAttachActor* caster) {
    if (m_caster != nullptr) {
        for (unsigned long i = 0; i < m_handles.size(); i++) {
            m_caster->setEffectCaster(false, m_handles[i]);
        }
    }
    if (m_mount != nullptr) {
        for (unsigned long i = 0; i < m_handles.size(); i++) {
            m_mount->setEffectMount(false, m_handles[i], "", mm::Vec3::zero, false, static_cast<EVT_attachtype>(0));
        }
    }
    m_caster = caster;
    m_mount = nullptr;
    if (m_caster != nullptr) {
        for (unsigned long i = 0; i < m_handles.size(); i++) {
            m_caster->setEffectCaster(true, m_handles[i]);
        }
    }
}

void EffectCtrl::setMount(IAttachActor* actor, const char* name, const mm::Vec3& pos, bool flag,
                          EVT_attachtype type) {
    if (m_caster != nullptr) {
        for (unsigned long i = 0; i < m_handles.size(); i++) {
            m_caster->setEffectCaster(false, m_handles[i]);
        }
    }
    if (m_mount != nullptr) {
        for (unsigned long i = 0; i < m_handles.size(); i++) {
            m_mount->setEffectMount(false, m_handles[i], "", mm::Vec3::zero, false, static_cast<EVT_attachtype>(0));
        }
    }
    m_caster = nullptr;
    m_mount = actor;
    m_mountName = name;
    m_mountPos = pos;
    m_mountFlag = flag;
    m_mountType = type;
    if (m_mount != nullptr) {
        for (unsigned long i = 0; i < m_handles.size(); i++) {
            m_mount->setEffectMount(true, m_handles[i], m_mountName.m_str, m_mountPos, m_mountFlag, m_mountType);
        }
    }
}

FadePlanner::FadePlanner() : pad_8(0), pad_c() {}

void FadePlanner::update(float step) {
    for (int i = 0; i < 4; i++) {
        Entry& entry = pad_c[i];
        if (entry.pad_0 & 4) {
            entry.pad_20 -= step;
            if (entry.pad_20 < 0.0f) {
                play(static_cast<TYPE>(i));
                entry.pad_0 &= ~4;
            }
        }
    }
}

void FadePlanner::play(TYPE type) {
    Entry& entry = pad_c[type];
    unsigned int frame = entry.pad_4;
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkip()) frame = 0;
    // odd types fade every layer in, even ones fade entry's layer out (inferred from the stores); each branch
    // gets the FadeCtrl on its own
    if (!(type & 1)) {
        mm::mtl::Singleton<FadeCtrl>::getPtr()->fadeout(frame, static_cast<FadeCtrl::PRIO>(entry.pad_c), &entry.pad_10);
    } else {
        mm::mtl::Singleton<FadeCtrl>::getPtr()->fadein(frame);
    }
}

FadeManager::FadeManager() : pad_10(0), pad_14(0) {}

void FadeManager::update() {
    const FrameInfo& info = mm::mtl::Singleton<FrameManager>::getPtr()->frameInfo();
    pad_18.update(info.m_frameStep);
    mm::mtl::Singleton<FadeCtrl>::getPtr()->update();
}

bool FadeManager::isFading() const {
    FadeCtrl* ctrl = mm::mtl::Singleton<FadeCtrl>::getPtr();
    for (int i = 0; i < 3; i++) {
        if (ctrl->m_updaters[i].m_requested || gf::GfGameManager::isFading(ctrl->m_updaters[i].m_layer)) return true;
    }
    return false;
}

void FadeManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 1:
        // 1.0.0's FadeManager::clear (out of line there at 0x71000E00B8)
        pad_18.clear();
        mm::mtl::Singleton<FadeCtrl>::getPtr()->clear();
        pad_14 = 0;
        break;
    case 15:
        update();
        break;
    default:
        break;
    }
}

// puts the current scene's characters at the EVT_formation rows from id on (ofsX/ofsZ in mtx's frame, snapped to
// the ground; rot in degrees added to mtx's yaw); a named row after the first starts the next formation
bool FormManager::replace(unsigned int id, const mm::Mat44& mtx) {
    unsigned char* fp = Bdat::getFP("EVT_formation");
    unsigned int end = Bdat::getIdTop(fp) + Bdat::getIdCount(fp);
    ObjectManager* objects = mm::mtl::Singleton<ObjectManager>::getPtr();
    if (objects->m_current) {
        unsigned int num = objects->m_current->m_counts[0];
        unsigned int row = id;
        for (unsigned int i = 0; i < num; i++, row++) {
            if (row >= end) {
                break;
            }
            Bdat::uVal ofsX, ofsZ, rot;
            ofsX.ulong = Bdat::getVal(fp, "ofsX", row);
            ofsZ.ulong = Bdat::getVal(fp, "ofsZ", row);
            rot.ulong = Bdat::getVal(fp, "rot", row);
            const char* name = reinterpret_cast<const char*>(Bdat::getVal(fp, "name", row));
            float rotY = rot.real * 0.017453292f;
            if (row > id && name[0] != '\0') {
                break;
            }
            mm::Vec3 ofs(ofsX.real, 0.0f, ofsZ.real);
            mm::Vec3 pos(ofs.x * mtx.m[0][0] + ofs.y * mtx.m[1][0] + ofs.z * mtx.m[2][0] + mtx.m[3][0],
                         ofs.x * mtx.m[0][1] + ofs.y * mtx.m[1][1] + ofs.z * mtx.m[2][1] + mtx.m[3][1],
                         ofs.x * mtx.m[0][2] + ofs.y * mtx.m[1][2] + ofs.z * mtx.m[2][2] + mtx.m[3][2]);
            {
                mm::Vec3 snap = pos;
                if (fw::ColiCheck::getSnapPos(snap, mm::Vec3(pos.x, pos.y + 1.0f, pos.z), 6.0f, 0xFFFFFFFF)) {
                    pos = snap;
                }
            }
            mm::Vec3 front(0.0f, 0.0f, 1.0f);
            rotY += atan2f(front.x * mtx.m[0][0] + front.y * mtx.m[1][0] + front.z * mtx.m[2][0],
                           front.x * mtx.m[0][2] + front.y * mtx.m[1][2] + front.z * mtx.m[2][2]);
            ObjectChara* chara = mm::mtl::Singleton<ObjectManager>::getPtr()->getChara(i);
            chara->setPosAxis(PosAxis(1, pos.x, pos.y, pos.z));
            chara->setRotAxis(RotAxis(1, 0.0f, rotY, 0.0f));
        }
    }
    return true;
}

void ObjectChara::setRotAxis(const RotAxis& rot) {
    m_rot = rot;
    CharaObj* chara = m_chara;
    const mm::Vec3& pos = (chara->m_cmdQueue0.contains(&chara->m_walkPos) ||
                           chara->m_cmdQueue1.contains(&chara->m_walkPos) ||
                           chara->m_cmdQueue1.contains(&chara->m_linerPos))
                              ? chara->m_posGoal
                              : chara->m_pos;
    chara->setRot(rot.calcRot(pos));
    m_chara->mount(nullptr, "", mm::Vec3::zero, mm::Vec3::zero);
}

inline bool FormManager::replace(unsigned int id, int npc) {
    mm::Mat44 mtx = mm::Mat44::identity;
    if (!gf::GfGameUtil::findNpcMat44(mtx, npc)) {
        return false;
    }
    return replace(id, mtx);
}

inline bool FormManager::replace(unsigned int id, const mm::Vec3& pos, float rotY) {
    mm::Mat44 mtx;
    mtx.setRotY(rotY);
    mtx.addTrans(pos);
    return replace(id, mtx);
}

}  // namespace event

#include "classes/event/MovieManager.h"

namespace event {

void MovieManager::OnEventProc(event::MSG_TYPE msg) {
    // the cases' order keeps the two clear() tails apart (as the original's jump table has them)
    switch (msg) {
    case 4:
        clear();
        break;
    case 15:
        update();
        break;
    case 12:
        clear();
        break;
    case 17:
        render();
        break;
    default:
        break;
    }
}

}  // namespace event

#include "classes/event/CamManager.h"

namespace event {

CamInterface::CamInterface(fw::CAMERA_TYPE type)
    : fw::Camera(static_cast<fw::CAMERA_PRIO>(0xf)), m_type(type), pad_ac(0), pad_b0(0), m_self(this) {
    setLookAt(mm::Vec3(4.0f, 5.0f, 5.0f), mm::Vec3(0.0f, 1.0f, 0.0f), 0.0f);
}

CamManager::CamManager() : m_cur(nullptr), m_free(false), m_reserved(0) {}

void CamManager::init() {
    m_list.m_reserved10 = 0;
    for (unsigned long i = 0; i < 4; i++) {
        CamInterface* cam = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
            CamInterface(static_cast<fw::CAMERA_TYPE>(i));
        cam->addRef();
        m_interfaces.push_back(cam);
    }
}

// while the free camera runs (pad_14 bit 1) its view drives the first interface
void CamManager::update() {
    if (m_list.m_reserved14 & 2) {
        m_free.update(mm::mtl::Singleton<FrameManager>::getPtr()->frameInfo());
        mm::Vec3 pos;
        pos.x = m_free.m_pos.x;
        pos.y = m_free.m_pos.y;
        pos.z = m_free.m_pos.z;
        mm::Vec3 tar;
        tar.x = m_free.m_tar.x;
        tar.y = m_free.m_tar.y;
        tar.z = m_free.m_tar.z;
        float fov = m_free.m_focalLength;
        float roll = m_free.m_roll;
        if (m_free.m_focal == 1) {
            fov = atanf(25.39f / (fov + fov));
            fov = (fov + fov) * 180.0f / 3.1415f;
        }
        CamInterface* cam = mm::mtl::Singleton<CamManager>::getPtr()->m_interfaces[0];
        cam->pad_b0 = roll;
        cam->setLookAt(pos, tar, roll);
        cam->m_fov = fmaxf(fov, 5.0f);
    }
}

void CamManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
        init();
        break;
    case 12:
        clear();
        break;
    case 14:
        update();
        break;
    case 16:
        render();
        break;
    default:
        break;
    }
}

}  // namespace event

#include "classes/event/ResManager.h"
#include "classes/event/ResPack.h"
#include "classes/gf/GfAssetManager.h"
#include "classes/fw/PadManager.h"

namespace event {

ResPack::ResPack() : m_event(nullptr), m_func(nullptr), m_res(nullptr) {}

ResPack::~ResPack() {
    clear();
}

void ResPack::draw() {
    fw::debug::drawSquare2D(mm::Rect<int>(0x14A, 0xB4, 0xBE, 0x2D), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<int>(0x14A, 0xB4, 0xBE, 0x2D), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(0x14F, 0xB9, "PACK");
    if (m_res != nullptr) {
        if (PackData* data = static_cast<PackData*>(m_res->getAssetData())) {
            fw::debug::drawFont(0x186, 0xB9, "       %d", data->m_count);
        }
        const char* state;
        if (m_func) {
            fw::debug::drawFontColor(mm::Col4(0.5f, 0.5f, 0.5f, 1.0f));
            state = "LOADING.. ->";
        } else {
            fw::debug::drawFontColor(mm::Col4(0.7f, 0.7f, 1.0f, 1.0f));
            state = "COMPLEATE ->";
        }
        fw::debug::drawFont(0x154, 0xCD, state);
    }
}

void ResPack::load(mtl::ALLOC_HANDLE handle, const char* name, IResPackEvent* event) {
    m_handle = handle;
    m_name = name;
    m_event = event;
    m_res = fw::RenderResource::request(mm::mtl::Singleton<MemoryManager>::getPtr()->m_res,
                                        mm::mtl::Singleton<Extend>::getPtr()->evpa(m_name.m_str), 0);
    m_func = &ResPack::func_loading;
}

void ResPackManager::load(mtl::ALLOC_HANDLE handle, const char* name, IResPackEvent* event) {
    ResPack* pack = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) ResPack();
    pack->load(handle, name, event);
    m_packs.push_back(pack);
}

// inline here: the original's out-of-line copy (0x71000B8D70, called from another unit) stores in an order no source
// form gives yet, while the copies Singleton<ResManager>::getPtr inlines (EffectPlayEva::update) match this one
ResPackManager::ResPackManager() {}

ResManager::ResManager() : m_reserved18(0), m_loadingCount(0), m_debugScroll(0) {}

void ResManager::clear() {
    for (Item** it = m_entries.begin(); it != m_entries.end(); ++it) {
        Item* item = *it;
        if (item->m_res != nullptr && item->m_res->m_RefCount == 1) {
            mm::mtl::PtrSingleton<gf::GfAssetManager>::sys()->releaseRefResource(item->m_data);
        }
        delete item;
    }
    m_entries.clear();
    m_packManager.clear();
    m_loadingCount = 0;
    m_debugScroll = 0;
}

void ResManager::update() {
    if (m_packManager.isLoading()) {
        m_packManager.update();
    } else {
        updateNormal();
    }
}

void ResManager::loadPack(const char* name) {
    m_packManager.load(mm::mtl::Singleton<MemoryManager>::getPtr()->m_res, name, this);
}

void ResManager::load(const char* name, IResEvent* event, bool packOnly) {
    if (Item* item = search(name)) {
        item->addRef(event);
        if (item->m_type < 3) {
            return;
        }
        item->m_type = static_cast<RES_RESULT_TYPE>(2);
    } else {
        item = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
            Item(name, event, packOnly, static_cast<RES_RESULT_TYPE>(0), nullptr, 0, false);
        m_entries.push_back(item);
    }
    m_loadingCount++;
}

void ResManager::OnPackEvent(const IResPackEvent::PARAM& param) {
    const char* name = param.m_name;
    void* data = param.m_data;
    unsigned long size = param.m_size;
    Item* item = search(name);
    if (item == nullptr) {
        item = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
            Item(name, nullptr, false, static_cast<RES_RESULT_TYPE>(3), data, size, true);
    } else {
        if (item->m_data == nullptr) {
            item->m_type = static_cast<RES_RESULT_TYPE>(2);
            item->m_data = data;
            item->m_size = size;
            item->m_packed = true;
            return;
        }
        item = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
            Item(name, nullptr, false, static_cast<RES_RESULT_TYPE>(3), data, size, true);
    }
    m_entries.push_back(item);
}

void ResManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
        clear();
        break;
    case 14:
        update();
        break;
    case 12:
        clear();
        break;
    case 16:
        render();
        break;
    default:
        break;
    }
}

}  // namespace event

#include "classes/event/AlphaObj.h"

namespace event {

AlphaObj::AlphaObj(gf::GF_OBJ_HANDLE* handle) : m_flags(1), m_time(0.0f), m_handle(handle), m_alpha(1.0f), m_alpha2(1.0f) {
    for (int i = 0; i < 4; i++) {
        m_alphas[i] = 1.0f;
        m_alphas2[i] = 1.0f;
    }
}

void AlphaObj::setAlpha(ALPHA_ATTR attr, float alpha, float time) {
    if (gf::GfObjUtil::getObj(m_handle) == nullptr) {
        return;
    }
    float prevAlpha = m_alpha;
    if (m_alphas[attr] != alpha) {
        m_alphas[attr] = alpha;
        m_alpha = 1.0f;
        for (int i = 0; i < 4; i++) {
            m_alpha *= m_alphas[i];
        }
    }
    float prevAlpha2 = m_alpha2;
    if (m_alphas2[attr] != time) {
        m_alphas2[attr] = time;
        m_alpha2 = 1.0f;
        for (int i = 0; i < 4; i++) {
            m_alpha2 *= m_alphas2[i];
        }
    }
    float curAlpha = m_alpha;
    float curAlpha2 = m_alpha2;
    if (prevAlpha != curAlpha || prevAlpha2 != curAlpha2) {
        gf::GF_OBJ_HANDLE* handle = m_handle;
        float total = curAlpha * curAlpha2;
        gf::GfObjAcc(handle).setAlphaEvent(curAlpha);
        if (gf::GfGameUtil::hasBelonging(handle, 2)) {
            gf::GfGameUtil::changeAlphaBelonging(handle, 2, total, 0.0f);
        }
        if (gf::GfGameUtil::hasBelonging(handle, 1)) {
            gf::GfGameUtil::changeAlphaBelonging(handle, 1, total, 0.0f);
        }
    }
    m_time = 0.0f;
}

AlphaManager::AlphaManager() : m_flags(0), m_debugFlags(0) {}

void AlphaManager::render() {
    if ((m_debugFlags & 1) && (m_flags & 1)) {
        int h = m_objs.size() * 20 + 50;
        fw::debug::drawSquare2D(mm::Rect<int>(0xD2, 0x8C, 700, h), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
        fw::debug::drawLineSquare2D(mm::Rect<int>(0xD2, 0x8C, 700, h), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFont(0xD7, 0x91, "ALPHA");
        fw::debug::drawFont(0x230, 0x91, "TOTAL %d", m_objs.size());
        int y = 0xAA;
        for (unsigned long i = 0; i < m_objs.size(); i++) {
            m_objs.begin()[i]->draw(0xE6, y);
            if (i > 40) {
                fw::debug::drawFont(0x244, y + 0x19, "and more..");
                return;
            }
            y += 20;
        }
    }
}

void AlphaManager::setAlpha(gf::GF_OBJ_HANDLE* handle, ALPHA_ATTR attr, float alpha, float time) {
    for (unsigned long i = 0; i < m_objs.size(); i++) {
        if (m_objs[i]->m_handle == handle) {
            m_objs[i]->setAlpha(attr, alpha, time);
            m_flags |= 1;
            return;
        }
    }
    AlphaObj* obj = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) AlphaObj(handle);
    obj->setAlpha(attr, alpha, time);
    m_objs.push_back(obj);
    m_flags |= 1;
}

// 1.0.0 has it out of line (event::AlphaManager::clear); 3.0.1 keeps only OnEventProc's inlined copy
inline void AlphaManager::clear() {
    for (unsigned long i = 0; i < m_objs.size(); i++) {
        delete *m_objs.at(i);
    }
    m_objs.clear();
    m_flags = 0;
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void AlphaManager::OnEventProc(event::MSG_TYPE msg) {
    if (msg == 14) {
        update(Manager::get()->m_frameSec);
    } else if (msg == 12) {
        clear();
    } else if (msg == 16) {
        render();
    }
}

}  // namespace event

#include "classes/event/ShakeManager.h"

namespace event {

ShakerRes::~ShakerRes() {
    destroy();
}

ShakerUpdater::ShakerUpdater() {}

ShakerRes::ShakerRes() : m_res(nullptr), m_rcha(nullptr) {}

void ShakerRes::create(const char* name) {
    destroy();
    m_name = name;
    m_res = fw::CommonResource::request(mm::mtl::Singleton<MemoryManager>::getPtr()->m_static, name, 0, false);
}

void ShakerRes::update() {
    if (m_res != nullptr && m_res->valid() && m_rcha == nullptr) {
        void* data = m_res->getAssetData();
        m_rcha = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_static, nullptr, 0) RchaCam();
        m_rcha->setup(mm::mtl::Singleton<MemoryManager>::getPtr()->m_static, data);
    }
}

Shaker::Shaker()
    : m_flags(0), m_resNum(1), m_res(), m_cur(nullptr), m_frame(0.0f), m_fadeInFrame(0.0f), m_time(0.0f), m_fadeIn(0.0f),
      m_fadeOut(0.0f) {}

void Shaker::destroy() {
    while (m_resNum > 1) {
        m_resNum--;
        m_res[m_resNum].destroy();
    }
    m_updater.m_queue.clear();
    m_flags = 0;
    m_cur = nullptr;
}

void Shaker::stop() {
    m_flags = 0;
}

void Shaker::tail() {
    m_updater.m_queue.update();
}

void ShakeManager::clear() {
    m_shaker.stop();
    m_flags = 0;
}

ShakeManager::ShakeManager() : m_flags(0), m_idleResId(0), m_resIds() {}

void ShakeManager::update() {
    if ((m_flags & 2) && !(m_shaker.m_flags & 1)) {
        idle();
    }
    const FrameInfo& info = mm::mtl::Singleton<FrameManager>::getPtr()->frameInfo();
    if (info.m_step > 0.0f) {
        m_shaker.exec(info.m_frameStep, info.m_step);
    }
}

void ShakeManager::play(const char* name, float time, float fadeIn, float fadeOut) {
    int type;
    for (type = 0; type < 4; type++) {
        if (strcmp(s_names[type].m_str, name) == 0) {
            break;
        }
    }
    if (type == 4) {
        return;
    }
    m_shaker.play(m_resIds[type], time, fadeIn, fadeOut);
    m_flags |= 2;
}

void ShakeManager::setIdleShake(bool enable) {
    if (((m_flags & 1) != 0) == enable) {
        return;
    }
    if (enable) {
        m_flags |= 1;
    } else {
        m_flags &= ~1u;
    }
    if (!(m_flags & 2)) {
        idle();
    }
}

void ShakeManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
        clear();
        break;
    case 14:
        update();
        break;
    case 12:
        clear();
        break;
    case 18:
        m_shaker.tail();
        break;
    default:
        break;
    }
}

}  // namespace event

#include "classes/event/CaptureManager.h"
#include "classes/event/EnvManager.h"
#include "classes/event/FadeManager.h"

namespace event {

void CaptureManager::stop() {
    m_flags.reset(1);
    switch (m_type) {
    case 0:
        mm::mtl::Singleton<FadeManager>::getPtr()->pad_10 &= ~1;
        break;
    case 1:
        mm::mtl::Singleton<FadeManager>::getPtr()->pad_10 &= ~1;
        break;
    case 2:
        mm::mtl::Singleton<FadeManager>::getPtr()->pad_10 &= ~1;
        break;
    case 3:
        mm::mtl::Singleton<FadeManager>::getPtr()->pad_10 &= ~1;
        break;
    }
    if (m_colorFilter != 0) {
        mm::mtl::Singleton<EnvManager>::getPtr()->setColorFilter(static_cast<EnvManager::COLORFILTER_TYPE>(0), 0, 0, 0.0f);
    }
}

const char* CaptureManager::MOV_PATH = "/MonolithSoft/BF2/movie";
const char* CaptureManager::JPG_PATH = "/MonolithSoft/BF2/jpeg";

void CaptureManager::start() {
    m_flags.set(1);
    pad_1c = 0;
    m_names.clear();
    switch (m_type) {
    case 0:
    case 1:
    case 2:
        m_dir = m_device + ":" + MOV_PATH;
        break;
    case 3:
    case 4:
    case 5:
        m_dir = m_device + ":" + JPG_PATH;
        break;
    default:
        return;
    }
    m_base = m_dir;
    m_base += "/";
    m_base += mm::mtl::PtrSingleton<Manager>::sys()->m_sceneName.m_str;
    m_rawAvi.format("%s/raw_%s.avi", m_dir.m_str, mm::mtl::PtrSingleton<Manager>::sys()->m_sceneName.m_str);
    m_mpg.format("%s/%s.mpg", m_dir.m_str, mm::mtl::PtrSingleton<Manager>::sys()->m_sceneName.m_str);
    m_halfMpg.format("%s/half_%s.mpg", m_dir.m_str, mm::mtl::PtrSingleton<Manager>::sys()->m_sceneName.m_str);
}

void CaptureManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
        if (m_flags.test(0)) {
            ready();
        }
        break;
    case 8:
        if (m_flags.test(0) && !m_flags.test(1)) {
            start();
        }
        break;
    case 10:
        if (m_flags.test(1)) {
            stop();
        }
        break;
    case 12:
        if (m_flags.test(1)) {
            stop();
        }
        break;
    case 14:
        update();
        break;
    case 17:
        render();
        break;
    default:
        break;
    }
}

}  // namespace event

#include "classes/event/ScheManager.h"

namespace event {

CaptureManager::~CaptureManager() {}

}  // namespace event

// ---- script commands ----
#include "classes/event/ObjectManager.h"

event::ObjectManager::ObjectManager() : m_flags(0), m_dispFlags(0), m_sceneName("default") {}

#include "classes/event/ObjectChara.h"
#include "classes/event/ObjectEffect.h"
#include "classes/event/PosAxis.h"
#include "classes/event/RotAxis.h"
#include "classes/event/ScriptCharaWalkPos.h"
#include "classes/event/ScriptCharaTurnRot.h"
#include "classes/event/ScriptCharaTgt.h"
#include "classes/event/ScriptCharaAction.h"
#include "classes/event/ScriptCharaHead.h"
#include "classes/event/ScriptCharaFacial.h"
#include "classes/event/ScriptCharaMount.h"
#include "classes/event/ScriptEffectPlay.h"
#include "classes/event/ScriptEffectMount.h"
#include "classes/event/ScriptCharaSetIdle.h"
#include "classes/event/ScriptCharaLinerPos.h"
#include "classes/event/ScriptCharaLinerRot.h"
#include "classes/event/ScriptEffectMove.h"
#include "classes/event/ScriptEffectTurn.h"
#include "classes/event/ScriptEffectScale.h"
#include "classes/event/ScriptEffectCast.h"
#include "classes/event/ScriptEffectColor.h"

namespace event {

void ScriptCharaWalkPos::doit(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        PosAxis axis(param.val(0).getS32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
        m_prevPos = obj->m_pos;
        obj->walkPosAxis(axis, static_cast<EVT_poscvtype>(param.val(4).getS32()), param.val(5).getBool());
    }
}

void ScriptCharaWalkPos::undo(const event::Param&) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        PosAxis pos(m_prevPos);
        obj->setPosAxis(pos);
    }
}

void ScriptCharaWalkPos::redo(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        obj->setPosAxis(PosAxis(param.val(0).getS32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32()));
    }
}

void ScriptCharaTurnRot::doit(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        RotAxis axis(param.val(0).getS32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
        m_prevRot = obj->m_rot;
        mm::mtl::Singleton<ScheManager>::getPtr()->cancelTurn(obj->m_chara->m_gfHandle);
        EVT_rotcvtype cvType = static_cast<EVT_rotcvtype>(param.val(4).getS32());
        float time = param.val(5).getF32();
        obj->turnRotAxis(axis, cvType, time);
    }
}

void ScriptCharaTurnRot::undo(const event::Param&) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        RotAxis rot(m_prevRot);
        obj->setRotAxis(rot);
    }
}

void ScriptCharaTurnRot::redo(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        obj->setRotAxis(RotAxis(param.val(0).getS32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32()));
    }
}

void ScriptCharaTgt::doit(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        TarAxis axis(param.val(0).getS32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
        float time = param.val(4).getF32();
        m_wasQueued = obj->m_chara->m_cmdQueue2.contains(&obj->m_chara->m_setTar);
        m_prevTar = obj->m_tar;
        mm::mtl::Singleton<ScheManager>::getPtr()->cancelLook(obj->m_chara->m_gfHandle);
        EVT_tarcvtype cvType = static_cast<EVT_tarcvtype>(param.val(5).getS32());
        EVT_aimtype aimType = static_cast<EVT_aimtype>(param.val(6).getS32());
        float a = param.val(7).getF32();
        float b = param.val(8).getF32();
        obj->m_tar = axis;
        obj->m_chara->setTar(axis, time, cvType, aimType, a, b);
    }
}

void ScriptCharaTgt::undo(const event::Param&) {
    // nothing to restore: the active object is looked up and left as is
    mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2);
}

void ScriptCharaTgt::redo(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        TarAxis axis(param.val(0).getS32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
        float time = param.val(4).getF32();
        obj->m_tar = axis;
        obj->m_chara->setTar(axis, time, static_cast<EVT_tarcvtype>(0), static_cast<EVT_aimtype>(0), -1.0f, -1.0f);
    }
}

void ScriptCharaLinerPos::doit(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        PosAxis axis(param.val(0).getS32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
        m_prevPos = obj->m_pos;
        obj->linerPosAxis(axis, param.val(4).getBool(), param.val(5).getF32(), static_cast<CV_TYPE>(param.val(6).getS32()));
    }
}

void ScriptCharaLinerPos::undo(const event::Param&) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        obj->setPosAxis(m_prevPos);
    }
}

void ScriptCharaLinerPos::redo(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        obj->setPosAxis(PosAxis(param.val(0).getS32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32()));
    }
}

void ScriptCharaLinerRot::undo(const event::Param&) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        obj->setRotAxis(m_prevRot);
    }
}

void ScriptCharaLinerRot::redo(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        obj->setRotAxis(RotAxis(param.val(0).getS32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32()));
    }
}

void ScriptCharaSetIdle::doit(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        pad_8 = obj->m_chara->getIdle();
        obj->m_chara->setIdle(param.val(0).getS32());
    }
}

void ScriptCharaSetIdle::undo(const event::Param&) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        obj->m_chara->setIdle(pad_8);
    }
}

void ScriptCharaAction::doit(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        int id = param.val(0).getS32();
        float time = param.val(1).getF32();
        bool a = param.val(2).getBool();
        bool b = param.val(3).getBool();
        CharaObj* chara = obj->m_chara;
        pad_8 = chara->m_cmdQueue0.contains(&chara->m_playAction) ? chara->m_playAction.m_id : 0;
        mm::mtl::Singleton<ScheManager>::getPtr()->cancelTurn(obj->m_chara->m_gfHandle);
        obj->m_chara->playAction(id, time, a, b);
    }
}

void ScriptCharaAction::undo(const event::Param&) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        if (pad_8 > 0) {
            obj->m_chara->playAction(pad_8, 30.0f, true, true);
        } else {
            obj->m_chara->stopAction();
        }
    }
}

void ScriptCharaAction::redo(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        int id = param.val(0).getS32();
        float time = param.val(1).getF32();
        obj->m_chara->playAction(id, time, true, true);
    }
}

void ScriptCharaHead::doit(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        int id = param.val(0).getS32();
        float time = param.val(1).getF32();
        bool a = param.val(2).getBool();
        bool b = param.val(3).getBool();
        float c = param.val(4).getF32();
        float d = param.val(5).getF32();
        CharaObj* chara = obj->m_chara;
        pad_8 = chara->m_cmdQueue1.contains(&chara->m_playHead) ? chara->m_playHead.m_id : 0;
        obj->m_chara->playHead(id, time, a, b, c, d);
    }
}

void ScriptCharaHead::undo(const event::Param&) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        if (pad_8 > 0) {
            obj->m_chara->playHead(pad_8, 30.0f, true, true, -1.0f, -1.0f);
        } else {
            obj->m_chara->stopHead();
        }
    }
}

void ScriptCharaHead::redo(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        int id = param.val(0).getS32();
        float time = param.val(1).getF32();
        obj->m_chara->playHead(id, time, true, true, -1.0f, -1.0f);
    }
}

void ScriptCharaFacial::doit(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        int a = param.val(0).getS32();
        float b = param.val(1).getF32();
        int c = param.val(2).getS32();
        float d = param.val(3).getF32();
        int e = param.val(4).getS32();
        float f = param.val(5).getF32();
        int g = param.val(6).getS32();
        float h = param.val(7).getF32();
        float i = param.val(8).getF32();
        float j = param.val(9).getF32();
        CharaObj* chara = obj->m_chara;
        pad_8 = chara->m_cmdQueue1.contains(&chara->m_playFacial) ? chara->m_playFacial.m_id : 0;
        obj->m_chara->playFacial(a, b, c, d, e, f, g, h, i, j);
    }
}

void ScriptCharaFacial::undo(const event::Param&) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        obj->m_chara->playFacial(pad_8, 30.0f, -1, -1.0f, -1, -1.0f, -1, -1.0f, -1.0f, -1.0f);
    }
}

// mounts the active character on the scene's character val 0 (when the scene has that many) at the val 1 joint,
// val 2..4 its position and val 5..7 its rotation
void ScriptCharaMount::doit(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        unsigned int id = param.val(0).getS32();
        const char* name = param.val(1).getStr();
        mm::Vec3 pos(param.val(2).getF32(), param.val(3).getF32(), param.val(4).getF32());
        mm::Vec3 rot(param.val(5).getF32(), param.val(6).getF32(), param.val(7).getF32());
        ObjectList* scene = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
        if (scene != 0 && scene->m_counts[0] > id) {
            ObjectChara* parent = mm::mtl::Singleton<ObjectManager>::getPtr()->getChara(id);
            if (obj != parent) {
                obj->m_chara->mount(parent->m_chara, name, pos, rot);
            }
        }
    }
}

void ScriptCharaMount::undo(const event::Param&) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        obj->m_chara->mount(nullptr, "", mm::Vec3::zero, mm::Vec3::zero);
    }
}

void ScriptEffectPlay::doit(const event::Param& param) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        const char* name = param.val(0).getStr();
        float a = param.val(1).getF32();
        float b = param.val(2).getF32();
        float c = param.val(3).getF32();
        int d = param.val(4).getS32();
        int e = param.val(5).getS32();
        obj->play(name, a, b, c, d, e);
    }
}

void ScriptEffectPlay::undo(const event::Param&) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        obj->m_effect->stop();
    }
}

void ScriptEffectPlay::redo(const event::Param& param) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        const char* name = param.val(0).getStr();
        float a = param.val(1).getF32();
        float b = param.val(2).getF32();
        float c = param.val(3).getF32();
        int d = param.val(4).getS32();
        obj->play(name, a, b, c, d, 0);
    }
}

void ScriptEffectCast::doit(const event::Param& param) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        ObjectChara* chara = static_cast<ObjectChara*>(param.val(0).getUserdata());
        AttachActorBase* caster = chara->m_chara->m_attach;
        EffectObj* effect = obj->m_effect;
        if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
            effect->m_ctrl.setCaster(caster);
        }
        obj->m_caster = caster;
        obj->m_mountActor = 0;
    }
}

void ScriptEffectCast::undo(const event::Param&) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        EffectObj* effect = obj->m_effect;
        if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
            effect->m_ctrl.setCaster(nullptr);
        }
        obj->m_caster = 0;
        obj->m_mountActor = 0;
    }
}

void ScriptEffectMount::doit(const event::Param& param) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        ObjectChara* chara = static_cast<ObjectChara*>(param.val(0).getUserdata());
        EVT_attachtype type = static_cast<EVT_attachtype>(param.val(1).getS32());
        const char* name = param.val(2).getStr();
        mm::Vec3 pos(param.val(3).getF32(), param.val(4).getF32(), param.val(5).getF32());
        obj->setMount(chara->m_chara->m_attach, name, pos, param.val(6).getBool(), type);
    }
}

void ScriptEffectMount::undo(const event::Param&) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        obj->setMount(nullptr, "", mm::Vec3::zero, false, static_cast<EVT_attachtype>(0));
    }
}

void ScriptEffectMove::undo(const event::Param&) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        obj->setPosAxis(m_prevPos);
    }
}

void ScriptEffectMove::redo(const event::Param& param) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        obj->setPosAxis(PosAxis(param.val(0).getS32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32()));
    }
}

void ScriptEffectTurn::undo(const event::Param&) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        obj->setRotAxis(m_prevRot);
    }
}

void ScriptEffectTurn::redo(const event::Param& param) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        obj->setRotAxis(RotAxis(param.val(0).getS32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32()));
    }
}

void ScriptEffectScale::doit(const event::Param& param) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        mm::Vec3 scalePrev = obj->m_effect->m_ctrl.m_scale;
        m_prevScale = scalePrev;
        float scale = param.val(0).getF32();
        EffectObj* effect = obj->m_effect;
        if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
            effect->m_ctrl.m_scale.x = scale;
            effect->m_ctrl.m_scale.y = scale;
            effect->m_ctrl.m_scale.z = scale;
        }
    }
}

void ScriptEffectScale::undo(const event::Param&) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        EffectObj* effect = obj->m_effect;
        if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
            effect->m_ctrl.m_scale.x = m_prevScale.x;
            effect->m_ctrl.m_scale.y = m_prevScale.y;
            effect->m_ctrl.m_scale.z = m_prevScale.z;
        }
    }
}

void ScriptEffectScale::redo(const event::Param& param) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        float scale = param.val(0).getF32();
        EffectObj* effect = obj->m_effect;
        if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
            effect->m_ctrl.m_scale.x = scale;
            effect->m_ctrl.m_scale.y = scale;
            effect->m_ctrl.m_scale.z = scale;
        }
    }
}

void ScriptEffectColor::doit(const event::Param& param) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        mm::Col4 color(param.val(0).getF32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
        const mm::Col4& cur = obj->m_effect->m_ctrl.m_color;
        m_prevColor = mm::Col4(cur.r, cur.g, cur.b, cur.a);
        float time = param.val(4).getF32();
        CV_TYPE type = static_cast<CV_TYPE>(param.val(5).getS32());
        obj->m_effect->colorTo(color, time, type);
    }
}

void ScriptEffectColor::undo(const event::Param&) {
    const mm::Col4& prev = m_prevColor;
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        EffectObj* effect = obj->m_effect;
        if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
            effect->m_ctrl.m_color = prev;
        }
    }
}

void ScriptEffectColor::redo(const event::Param& param) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        mm::Col4 color(param.val(0).getF32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
        float time = param.val(4).getF32();
        CV_TYPE type = static_cast<CV_TYPE>(param.val(5).getS32());
        obj->m_effect->colorTo(color, time, type);
    }
}

PosAxis::PosAxis(unsigned int type, float x, float y, float z) : m_type(type), m_value(x, y, z) {}

RotAxis::RotAxis(unsigned int type, float x, float y, float z) : m_type(type), m_value(x, y, z) {}

PosAxis::PosAxis(unsigned int type, const mm::Vec3& value) : m_type(type), m_value(value) {}

RotAxis::RotAxis(unsigned int type, const mm::Vec3& value) : m_type(type), m_value(value) {}

TarAxis::TarAxis(unsigned int type, const mm::Vec3& value) : m_type(type), m_value(value) {}

}  // namespace event

#include "classes/event/ObjectCamera.h"
#include "classes/event/CamObj.h"
#include "classes/event/ScriptEffectKill.h"
#include "classes/event/ScriptEffectAnim.h"
#include "classes/event/ScriptCharaMotion.h"
#include "classes/event/ScriptCharaFade.h"
#include "classes/event/TextManager.h"
#include "classes/event/ScriptPlayText.h"
#include "classes/event/ScriptCamPos.h"
#include "classes/event/ScriptCamTar.h"
#include "classes/event/ScriptCamMovePos.h"
#include "classes/event/ScriptCamMoveTar.h"
#include "classes/event/ScriptCamFov.h"
#include "classes/event/ScriptCamRotZ.h"
#include "classes/event/ScriptCamMoveFov.h"
#include "classes/event/ScriptCamMoveRotZ.h"
#include "classes/event/ScriptCamFollowPos.h"
#include "classes/event/ScriptCamFollowTar.h"
#include "classes/event/ScriptCharaWink.h"
#include "classes/event/ScriptCharaTalk.h"

namespace event {

void ScriptCharaLinerRot::doit(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        RotAxis axis(param.val(0).getS32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
        m_prevRot = obj->m_rot;
        obj->linerRotAxis(axis, param.val(4).getF32(), static_cast<CV_TYPE>(param.val(5).getS32()));
    }
}

void ScriptEffectMove::doit(const event::Param& param) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        PosAxis axis(param.val(0).getS32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
        m_prevPos = obj->m_pos;
        obj->linerPosAxis(axis, param.val(4).getF32(), static_cast<CV_TYPE>(param.val(5).getS32()));
    }
}

void ScriptEffectTurn::doit(const event::Param& param) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        RotAxis axis(param.val(0).getS32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
        m_prevRot = obj->m_rot;
        obj->linerRotAxis(axis, param.val(4).getF32(), static_cast<CV_TYPE>(param.val(5).getS32()));
    }
}

void ScriptEffectKill::doit(const event::Param&) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        obj->m_effect->m_ctrl.kill();
    }
}

void ScriptEffectKill::redo(const event::Param&) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        obj->m_effect->m_ctrl.kill();
    }
}

void ScriptEffectAnim::doit(const event::Param& param) {
    ObjectEffect* obj = static_cast<ObjectEffect*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(4));
    if (obj != 0) {
        obj->m_effect->playAnim(param.val(0).getStr(), param.val(1).getF32());
    }
}

// takes the text down: the subtitle while bit 0 is set, else the window (its strings emptied)
void ScriptPlayText::doit(const event::Param& param) {
    const char* name = param.val(0).getStr();
    int index = param.val(1).getS32();
    float a = param.val(2).getF32();
    float b = param.val(3).getF32();
    float c = param.val(4).getF32();
    int d = param.val(5).getS32();
    CharaObj* chara;
    if (index < 0) {
        ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
        chara = obj != 0 ? obj->m_chara : 0;
    } else {
        ObjectManager* mgr = mm::mtl::Singleton<ObjectManager>::getPtr();
        mgr->updateCurrent();
        Object* obj = mgr->m_current->m_categories[0]->m_child;
        for (int i = 0; i != index; i++) {
            obj = obj->m_next;
        }
        chara = static_cast<ObjectChara*>(obj)->m_chara;
    }
    mm::mtl::Singleton<TextManager>::getPtr()->play(name, chara, a, b, c, d);
}

void ScriptPlayText::undo(const event::Param&) {
    TextManager* text = mm::mtl::Singleton<TextManager>::getPtr();
    if (!(text->m_flags & 1)) {
        text->m_window.erase();
        text->m_window.pad_218 = -1;
        text->m_window.m_text = "";
        text->m_window.m_name = "";
        text->m_window.m_flags &= ~3;
    } else {
        gf::GfMenuObjEventSubtitle::hideText();
        text->m_caption.m_text = "";
        text->m_caption.m_flags &= ~1;
    }
    text->m_flags &= ~0x3c0;
}

void ScriptCharaMotion::doit(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        obj->m_chara->playMotion(param.val(0).getStr(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
    }
}

void ScriptCharaFade::doit(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        float time = param.val(1).getF32();
        bool fade = param.val(0).getBool();
        m_prevFade = (obj->m_chara->m_flags & 0x20) != 0;
        obj->m_chara->playFade(fade, time);
    }
}

void ScriptCharaFade::undo(const event::Param&) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        obj->m_chara->playFade(m_prevFade, 0.0f);
    }
}

void ScriptCharaFade::redo(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        obj->m_chara->playFade(param.val(0).getBool(), 0.0f);
    }
}

void ScriptCamPos::doit(const event::Param& param) {
    // the active camera read in place (not through ObjectManager::getActive): the original's typed pointer
    // addresses the inlined FixedVector::clear's elements from the object (ldr [obj + i * 32 + 0xa0]!)
    ObjectList* cur = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
    ObjectCamera* obj = cur != 0 ? static_cast<ObjectCamera*>(cur->m_active) : 0;
    if (obj != 0 && obj->m_type == 3) {
        unsigned int axisType = param.val(0).getS32();
        mm::Vec3 value(param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
        PosAxis axis(axisType, value.x, value.y, value.z);
        CV_TYPE type = static_cast<CV_TYPE>(param.val(4).getS32());
        m_prevPos = obj->m_pos;
        obj->m_pos = axis;
        obj->m_posQueue.clear();
        obj->m_posQueue.push_back(axis);
        CamObj* cam = obj->m_cam;
        cam->changeActive(&cam->m_hands);
        cam->m_hands.setPos(axis, type);
        if (m_prevPos.m_type != axisType || !(value - m_prevPos.m_value).isZero()) {
            mm::mtl::Singleton<TextManager>::getPtr()->m_flags |= 0x20;
        }
    }
}

void ScriptCamPos::undo(const event::Param&) {
    ObjectList* cur = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
    ObjectCamera* obj = cur != 0 ? static_cast<ObjectCamera*>(cur->m_active) : 0;
    if (obj != 0 && obj->m_type == 3) {
        PosAxis axis(m_prevPos);
        obj->m_pos = axis;
        obj->m_posQueue.clear();
        obj->m_posQueue.push_back(axis);
        CamObj* cam = obj->m_cam;
        cam->changeActive(&cam->m_hands);
        cam->m_hands.setPos(axis, static_cast<CV_TYPE>(1));
    }
}

void ScriptCamMovePos::doit(const event::Param& param) {
    ObjectList* cur = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
    ObjectCamera* obj = cur != 0 ? static_cast<ObjectCamera*>(cur->m_active) : 0;
    if (obj != 0 && obj->m_type == 3) {
        PosAxis axis(param.val(0).getS32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
        float time = param.val(4).getF32();
        CV_TYPE type = static_cast<CV_TYPE>(param.val(5).getS32());
        obj->m_posQueue.push_back(axis);
        CamObj* cam = obj->m_cam;
        cam->changeActive(&cam->m_hands);
        cam->m_hands.addAnmPos(time, axis, type);
    }
}

void ScriptCamMovePos::redo(const event::Param& param) {
    ObjectList* cur = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
    ObjectCamera* obj = cur != 0 ? static_cast<ObjectCamera*>(cur->m_active) : 0;
    if (obj != 0 && obj->m_type == 3) {
        PosAxis axis(param.val(0).getS32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
        CV_TYPE type = static_cast<CV_TYPE>(param.val(5).getS32());
        obj->m_posQueue.push_back(axis);
        CamObj* cam = obj->m_cam;
        cam->changeActive(&cam->m_hands);
        cam->m_hands.addAnmPos(0.0f, axis, type);
    }
}

void ScriptCamTar::doit(const event::Param& param) {
    // the active camera read in place, as ScriptCamPos::doit
    ObjectList* cur = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
    ObjectCamera* obj = cur != 0 ? static_cast<ObjectCamera*>(cur->m_active) : 0;
    if (obj != 0 && obj->m_type == 3) {
        unsigned int axisType = param.val(0).getS32();
        mm::Vec3 value(param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
        TarAxis axis(axisType, value.x, value.y, value.z);
        CV_TYPE type = static_cast<CV_TYPE>(param.val(4).getS32());
        m_prevTar = obj->m_tar;
        obj->m_tar = axis;
        obj->m_tarQueue.clear();
        obj->m_tarQueue.push_back(axis);
        CamObj* cam = obj->m_cam;
        cam->changeActive(&cam->m_hands);
        cam->m_hands.setTar(axis, type);
        if (m_prevTar.m_type != axisType || !(value - m_prevTar.m_value).isZero()) {
            mm::mtl::Singleton<TextManager>::getPtr()->m_flags |= 0x20;
        }
    }
}

void ScriptCamTar::undo(const event::Param&) {
    ObjectList* cur = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
    ObjectCamera* obj = cur != 0 ? static_cast<ObjectCamera*>(cur->m_active) : 0;
    if (obj != 0 && obj->m_type == 3) {
        TarAxis axis(m_prevTar);
        obj->m_tar = axis;
        obj->m_tarQueue.clear();
        obj->m_tarQueue.push_back(axis);
        CamObj* cam = obj->m_cam;
        cam->changeActive(&cam->m_hands);
        cam->m_hands.setTar(axis, static_cast<CV_TYPE>(1));
    }
}

void ScriptCamMoveTar::doit(const event::Param& param) {
    ObjectList* cur = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
    ObjectCamera* obj = cur != 0 ? static_cast<ObjectCamera*>(cur->m_active) : 0;
    if (obj != 0 && obj->m_type == 3) {
        TarAxis axis(param.val(0).getS32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
        float time = param.val(4).getF32();
        CV_TYPE type = static_cast<CV_TYPE>(param.val(5).getS32());
        obj->m_tarQueue.push_back(axis);
        CamObj* cam = obj->m_cam;
        cam->changeActive(&cam->m_hands);
        cam->m_hands.addAnmTar(time, axis, type);
    }
}

void ScriptCamMoveTar::redo(const event::Param& param) {
    ObjectList* cur = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
    ObjectCamera* obj = cur != 0 ? static_cast<ObjectCamera*>(cur->m_active) : 0;
    if (obj != 0 && obj->m_type == 3) {
        TarAxis axis(param.val(0).getS32(), param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
        CV_TYPE type = static_cast<CV_TYPE>(param.val(5).getS32());
        obj->m_tarQueue.push_back(axis);
        CamObj* cam = obj->m_cam;
        cam->changeActive(&cam->m_hands);
        cam->m_hands.addAnmTar(0.0f, axis, type);
    }
}

void ScriptCamFov::doit(const event::Param& param) {
    ObjectCamera* obj = static_cast<ObjectCamera*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(3));
    if (obj != 0) {
        float value = param.val(0).getF32();
        CV_TYPE type = static_cast<CV_TYPE>(param.val(1).getS32());
        m_prevFov = obj->m_cam->m_fov;
        obj->fn_71001213B0(value, type);
    }
}

void ScriptCamFov::undo(const event::Param&) {
    ObjectCamera* obj = static_cast<ObjectCamera*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(3));
    if (obj != 0) {
        obj->fn_71001213B0(m_prevFov, static_cast<CV_TYPE>(1));
    }
}

void ScriptCamRotZ::doit(const event::Param& param) {
    ObjectCamera* obj = static_cast<ObjectCamera*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(3));
    if (obj != 0) {
        float value = param.val(0).getF32() * 0.0174532924f;
        CV_TYPE type = static_cast<CV_TYPE>(param.val(1).getS32());
        m_prevRotZ = obj->m_cam->m_rotZ;
        obj->fn_71001214A0(value, type);
    }
}

void ScriptCamRotZ::undo(const event::Param&) {
    ObjectCamera* obj = static_cast<ObjectCamera*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(3));
    if (obj != 0) {
        obj->fn_71001214A0(m_prevRotZ, static_cast<CV_TYPE>(1));
    }
}

void ScriptCamMoveFov::doit(const event::Param& param) {
    ObjectCamera* obj = static_cast<ObjectCamera*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(3));
    if (obj != 0) {
        float value = param.val(0).getF32();
        float time = param.val(1).getF32();
        CamObj* cam = obj->m_cam;
        cam->changeActive(&cam->m_hands);
        cam->m_hands.addAnmFov(time, value, static_cast<CV_TYPE>(1));
    }
}

void ScriptCamMoveFov::redo(const event::Param& param) {
    ObjectCamera* obj = static_cast<ObjectCamera*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(3));
    if (obj != 0) {
        float value = param.val(0).getF32();
        CamObj* cam = obj->m_cam;
        cam->changeActive(&cam->m_hands);
        cam->m_hands.addAnmFov(0.0f, value, static_cast<CV_TYPE>(1));
    }
}

void ScriptCamMoveRotZ::doit(const event::Param& param) {
    ObjectCamera* obj = static_cast<ObjectCamera*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(3));
    if (obj != 0) {
        float value = param.val(0).getF32() * 0.0174532924f;
        float time = param.val(1).getF32();
        CamObj* cam = obj->m_cam;
        cam->changeActive(&cam->m_hands);
        cam->m_hands.addAnmRotZ(time, value, static_cast<CV_TYPE>(1));
    }
}

void ScriptCamMoveRotZ::redo(const event::Param& param) {
    ObjectCamera* obj = static_cast<ObjectCamera*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(3));
    if (obj != 0) {
        float value = param.val(0).getF32() * 0.0174532924f;
        CamObj* cam = obj->m_cam;
        cam->changeActive(&cam->m_hands);
        cam->m_hands.addAnmRotZ(0.0f, value, static_cast<CV_TYPE>(1));
    }
}

void ScriptCamFollowPos::doit(const event::Param& param) {
    ObjectCamera* obj = static_cast<ObjectCamera*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(3));
    if (obj != 0) {
        CamObj* cam = obj->m_cam;
        cam->changeActive(&cam->m_hands);
        m_prevFollow = (cam->m_hands.m_flags & 1) != 0;
        bool follow = param.val(0).getBool();
        cam = obj->m_cam;
        cam->changeActive(&cam->m_hands);
        if (follow) {
            cam->m_hands.m_flags |= 1;
        } else {
            cam->m_hands.m_flags &= ~1;
        }
    }
}

void ScriptCamFollowPos::undo(const event::Param&) {
    ObjectCamera* obj = static_cast<ObjectCamera*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(3));
    if (obj != 0) {
        CamObj* cam = obj->m_cam;
        bool follow = m_prevFollow;
        cam->changeActive(&cam->m_hands);
        if (follow) {
            cam->m_hands.m_flags |= 1;
        } else {
            cam->m_hands.m_flags &= ~1;
        }
    }
}

void ScriptCamFollowTar::doit(const event::Param& param) {
    ObjectCamera* obj = static_cast<ObjectCamera*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(3));
    if (obj != 0) {
        CamObj* cam = obj->m_cam;
        cam->changeActive(&cam->m_hands);
        m_prevFollow = (cam->m_hands.m_flags & 1) != 0; // bit 0 (the position flag) here too, as the original reads it
        bool follow = param.val(0).getBool();
        cam = obj->m_cam;
        cam->changeActive(&cam->m_hands);
        if (follow) {
            cam->m_hands.m_flags |= 2;
        } else {
            cam->m_hands.m_flags &= ~2;
        }
    }
}

void ScriptCamFollowTar::undo(const event::Param&) {
    ObjectCamera* obj = static_cast<ObjectCamera*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(3));
    if (obj != 0) {
        CamObj* cam = obj->m_cam;
        bool follow = m_prevFollow;
        cam->changeActive(&cam->m_hands);
        if (follow) {
            cam->m_hands.m_flags |= 2;
        } else {
            cam->m_hands.m_flags &= ~2;
        }
    }
}

}  // namespace event

#include "plugin/Bdat.h"
#include "classes/event/ScriptSetActive.h"
#include "classes/event/ScriptCamCut.h"
#include "classes/event/ScriptCamMotion.h"
#include "classes/event/ScriptCamNearfar.h"
#include "classes/event/ScriptCharaWink.h"
#include "classes/event/ScriptCharaTalk.h"
#include "classes/event/ScriptCamFollowPos.h"
#include "classes/event/ScriptCamFollowTar.h"
#include "classes/event/ObjectList.h"
#include "classes/event/GroupManager.h"
#include "classes/event/TextManager.h"
#include "mm/Vec3.h"

namespace event {

void ScriptSetActive::doit(const event::Param& param) {
    const char* path = param.val(0).getStr();
    ObjectList* scene = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
    m_prevActive = scene != 0 ? scene->m_active : 0;
    ObjectManager* mgr = mm::mtl::Singleton<ObjectManager>::getPtr();
    mgr->updateCurrent();
    mgr->m_current->setActivePath(path);
}

int ScriptUtil::getObjType(Object* obj) {
    if (obj == nullptr) {
        return 0;
    }
    return obj->m_type;
}

void ScriptSetActive::undo(const event::Param&) {
    Object* prev = m_prevActive;
    ObjectManager* mgr = mm::mtl::Singleton<ObjectManager>::getPtr();
    mgr->updateCurrent();
    mgr->m_current->m_active = prev;
}

void ScriptCamMotion::doit(const event::Param& param) {
    ObjectCamera* obj = static_cast<ObjectCamera*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(3));
    if (obj != 0) {
        const char* name = param.val(0).getStr();
        mm::Vec3 pos(param.val(1).getF32(), param.val(2).getF32(), param.val(3).getF32());
        CamObj* cam = obj->m_cam;
        cam->changeActive(&cam->m_motion);
        cam->m_motion.play(name, pos);
    }
}

void ScriptCamMotion::undo(const event::Param&) {
    ObjectCamera* obj = static_cast<ObjectCamera*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(3));
    if (obj != 0) {
        CamObj* cam = obj->m_cam;
        cam->changeActive(&cam->m_motion);
        cam->m_motion.stop();
    }
}

void ScriptCamNearfar::doit(const event::Param& param) {
    ObjectCamera* obj = static_cast<ObjectCamera*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(3));
    if (obj != 0) {
        int id = param.val(0).getS32();
        m_prevNear = obj->m_cam->m_hands.m_near;
        m_prevFar = obj->m_cam->m_hands.m_far;
        CamObj* cam = obj->m_cam;
        // a float column's value is its 32 bits
        union {
            unsigned int bits;
            float value;
        } nearVal, farVal;
        nearVal.bits = (unsigned int)Bdat::getValCheck(Bdat::getFP("EVT_nearfar"), "near", id, 8);
        farVal.bits = (unsigned int)Bdat::getValCheck(Bdat::getFP("EVT_nearfar"), "far", id, 8);
        cam->m_hands.m_near = nearVal.value;
        cam->m_hands.m_far = farVal.value;
    }
}

void ScriptCamNearfar::undo(const event::Param&) {
    ObjectCamera* obj = static_cast<ObjectCamera*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(3));
    if (obj != 0) {
        float nearClip = m_prevNear;
        float farClip = m_prevFar;
        CamObj* cam = obj->m_cam;
        cam->m_hands.m_near = nearClip;
        cam->m_hands.m_far = farClip;
    }
}

void ScriptCamCut::doit(const event::Param& param) {
    // the active camera read in place, as ScriptCamPos::doit
    ObjectList* cur = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
    ObjectCamera* obj = cur != 0 ? static_cast<ObjectCamera*>(cur->m_active) : 0;
    if (obj != 0 && obj->m_type == 3) {
        const char* name = param.val(0).getStr();
        m_prevCut = obj->m_cutName;
        obj->m_cutName = name;
    }
}

void ScriptCamCut::undo(const event::Param&) {
    ObjectList* cur = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
    ObjectCamera* obj = cur != 0 ? static_cast<ObjectCamera*>(cur->m_active) : 0;
    if (obj != 0 && obj->m_type == 3) {
        obj->m_cutName = m_prevCut;
    }
}

void ScriptCharaWink::doit(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        int a = param.val(0).getS32();
        float b = param.val(1).getF32();
        bool c = param.val(2).getBool();
        float d = param.val(3).getF32();
        float e = param.val(4).getF32();
        int f = param.val(5).getS32();
        bool g = param.val(6).getBool();
        bool h = param.val(7).getBool();
        obj->m_chara->playWink(a, b, c, d, e, f, g, h);
    }
}

void ScriptCharaTalk::doit(const event::Param& param) {
    ObjectChara* obj = static_cast<ObjectChara*>(mm::mtl::Singleton<ObjectManager>::getPtr()->getActive(2));
    if (obj != 0) {
        float b = param.val(0).getF32();
        bool c = param.val(1).getBool();
        bool d = param.val(2).getBool();
        float e = param.val(3).getF32();
        float f = param.val(4).getF32();
        float g = param.val(5).getF32();
        float h = param.val(6).getF32();
        obj->m_chara->playTalk(true, b, c, d, e, f, g, h);
    }
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void GroupManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
    case 12:
        clear();
        break;
    case 14:
        update();
        break;
    case 16:
        render();
        break;
    }
}


// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
bool VoiceManager::playAuto(const char* name, float frame, IVoiceEvent* event) {
    if (!(m_flags & 1)) {
        return false;
    }
    const char* path = m_maker.makePath(name);
    if (path == nullptr) {
        return false;
    }
    bool found = mm::mtl::Singleton<LipsyncManager>::getPtr()->setTarget(path);
    if (found) {
        m_flags |= 2;
    } else {
        m_flags &= ~2;
    }
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkip()) {
        return found;
    }
    return m_player.play(mm::mtl::Singleton<Extend>::getPtr()->wav(path), frame, event);
}

}  // namespace event

#include "classes/gf/GfMenuObjBalloon.h"

namespace event {

TextWindow::TextWindow() : m_flags(0), pad_218(-1), m_context(0) {}

void TextWindow::update() {
    if (!(m_flags & 1)) {
        return;
    }
    if (!(m_flags & 2)) {
        gf::GfMenuCallContext::GfMenuResult result = {0, 0};
        if (m_context->popResult(result) && result.m_id == 1) {
            m_flags |= 2;
            m_closeWait = 4;
        }
    }
    if (m_flags & 2) {
        if (m_closeWait-- > 0 && !(mm::mtl::Singleton<TextManager>::getPtr()->m_flags & 0x20)) {
            return;
        }
        erase();
        m_flags &= ~1;
    }
}

void TextWindow::erase() {
    if (m_context != nullptr) {
        bool flag = !(mm::mtl::Singleton<TextManager>::getPtr()->m_flags & 0x20);
        gf::GfMenuObjBalloon::close(m_context, flag);
        if (m_context != nullptr) {
            m_context->release();
            m_context = nullptr;
        }
    }
}

void TextWindow::render() {
    if (m_flags & 1) {
        int height = ml::DevGraph::getRootHeight();
        int y = height - 200;
        int width = ml::DevGraph::getRootWidth() - 500;
        fw::debug::drawSquare2D(mm::Rect<int>(250, y, width, 60), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
        fw::debug::drawLineSquare2D(mm::Rect<int>(250, y, width, 60), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFont(260, height - 190, "TEXTWIN");
        fw::debug::drawFont(335, height - 190, "[%s]", m_name.m_str);
        fw::debug::drawFont(265, height - 175, m_text.m_str);
    }
}

TextCaption::TextCaption() : m_flags(0) {}

void TextCaption::render() {
    if (m_flags & 1) {
        int height = ml::DevGraph::getRootHeight();
        int y = height - 200;
        int width = ml::DevGraph::getRootWidth() - 500;
        fw::debug::drawSquare2D(mm::Rect<int>(250, y, width, 60), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
        fw::debug::drawLineSquare2D(mm::Rect<int>(250, y, width, 60), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFont(260, height - 190, "CAPTION");
        fw::debug::drawFont(265, height - 175, m_text.m_str);
    }
}

// 2.0.0's initializers; Switch 2 also zeroes the window timers and the bytes after the character (the order of the
// two address computations differs from the original's: scheduling)
TextManager::TextManager()
    : m_flags(0), m_dispFlags(0), pad_3c4(0), pad_3c8(0), pad_5c8(0), pad_5e0(0), pad_600(0), pad_5d0(0) {
    memset(&m_lifeMax, 0, offsetof(TextManager, pad_25d) - offsetof(TextManager, m_lifeMax));
    memset(pad_5d8, 0, sizeof(pad_5d8));
}

void TextManager::clear() {
    if (m_caption.m_flags & 1) {
        gf::GfMenuObjEventSubtitle::hideText();
    }
    m_caption.m_text = "";
    m_caption.m_flags = 0;
    if (m_window.m_context != nullptr) {
        gf::GfMenuObjBalloon::close(m_window.m_context, true);
        if (m_window.m_context != nullptr) {
            m_window.m_context->release();
            m_window.m_context = nullptr;
        }
    }
    m_window.pad_218 = -1;
    m_window.m_text = "";
    m_window.m_name = "";
    m_window.m_flags = 0;
    init();
}

void TextManager::render() {
    if (!(m_dispFlags & 1)) {
        return;
    }
    m_caption.render();
    m_window.render();
    if (m_flags & 0x80) {
        int y = ml::DevGraph::getRootHeight() - 0xe6;
        fw::debug::drawSquare2D(mm::Rect<int>(0xfa, y, 0x212, 0x19), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
        fw::debug::drawLineSquare2D(mm::Rect<int>(0xfa, y, 0x212, 0x19), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        y += 5;
        if (m_delay >= 0.0f) {
            fw::debug::drawFontColor(mm::Col4(0.5f, 0.5f, 1.0f, 1.0f));
        } else {
            fw::debug::drawFontColor(mm::Col4(0.5f, 0.5f, 0.5f, 1.0f));
        }
        fw::debug::drawFont(0x104, y, "delay(%.1f / %.1f)", fmaxf(m_delay, 0.0f), fmaxf(m_delayMax, 0.0f));
        if (m_delay >= 0.0f || m_life < -m_delayBack) {
            fw::debug::drawFontColor(mm::Col4(0.5f, 0.5f, 0.5f, 1.0f));
        } else {
            fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        }
        fw::debug::drawFont(0x19a, y, "life(%.1f / %.1f)", fmaxf(m_life, 0.0f), fmaxf(m_lifeMax, 0.0f));
        if (m_delayBack < 0.0f && m_life < -m_delayBack) {
            fw::debug::drawFontColor(mm::Col4(0.5f, 0.5f, 1.0f, 1.0f));
        } else if (m_delayBack > 0.0f && m_life < 0.0f) {
            fw::debug::drawFontColor(mm::Col4(1.0f, 0.5f, 0.5f, 1.0f));
        } else {
            fw::debug::drawFontColor(mm::Col4(0.5f, 0.5f, 0.5f, 1.0f));
        }
        fw::debug::drawFont(0x230, y, "delayBack(%.1f)", m_delayBack);
    }
}

void TextManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
        init();
        break;
    case 12:
        clear();
        break;
    case 14:
        update();
        break;
    case 16:
        render();
        break;
    case 18:
        m_flags &= ~0x20;
        break;
    }
}

}  // namespace event
#include "classes/event/UIManager.h"
#include "classes/gf/GfMenuObjBladeCreate.h"
#include "classes/gf/GfMenuObjChapterTelop.h"
#include "classes/gf/GfMenuObjZoneTelop.h"
#include "classes/event/SeManager.h"
#include "classes/gf/GfSound.h"
#include "classes/gf/GfMenuObjStaffroll.h"
#include "classes/gf/GfMenuObjOpeningTelop.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfMenuFieldSkill.h"
#include "classes/gf/GfMenuObjEventSkip.h"
#include "classes/gf/GfMenuObjBalloon.h"
#include "classes/gf/GfMenuObjShop.h"
#include "classes/minigame/tora/MinigameUpdatableObject.h"
#include "classes/event/ModelManager.h"
#include "classes/gf/GfInitParamEventObj.h"
#include "classes/gf/GfInitParamDriver.h"
#include "classes/gf/GfInitParamBlade.h"
#include "classes/gf/GfInitParamNpc.h"
#include "classes/gf/GfInitParamEnemy.h"
#include "classes/gf/GfInitParamWeapon.h"
#include "classes/gf/GfAssetSetupEventObj.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfEvtModelDriver.h"
#include "classes/gf/GfEvtModelBlade.h"
#include "classes/gf/GfEvtModelNpc.h"
#include "classes/gf/GfEvtModelEnemy.h"
#include "classes/gf/GfEvtModelWeapon.h"
#include "classes/gf/GfEvtModelEvent.h"
#include "classes/event/DebugManager.h"
#include "classes/event/FrameManager.h"
#include "classes/event/CpuManager.h"

namespace event {

FrameManager::FrameManager()
    : m_pauseBits(0), m_state(), m_flags(0), pad_d0(), m_pageNo(0), m_frame(0.0f), m_skipEndFrame(0.0f),
      m_skipBaseFrame(0.0f), m_nextFrame(0.0f), m_keptFrame(0.0f), m_highFrame(0), m_maxFrame(1000.0f),
      m_reserved170(0), m_lastFrame(0.0f), m_reserved178(0), m_skipAbleFrame(0.0f), pad_184(1), m_advance(0.0f),
      m_keyFrames(), m_frameInfo(), m_sec(0.0f), m_secStep(0.0f), m_tailCount(0), m_reserved11b4(-1),
      m_reserved11b8(0) {
    m_flags = 2;
    for (int i = 0; i < 22; i++) {
        m_pauseHandles[i] = reinterpret_cast<gf::GF_PAUSE_HANDLE*>(-1);
    }
}

void FrameManager::initPage() {
    resetPage();
    m_skipBaseFrame = m_skipEndFrame;
    m_state.set(8);
    CpuManager* cpu = mm::mtl::Singleton<CpuManager>::getPtr();
    cpu->m_frame = 0.0f;
    cpu->m_cpuFrame = 0.0f;
    cpu->m_startFrame = cpu->calcCpuFrame();
    cpu->m_flags |= 1;
}

void FrameManager::tail() {
    if (m_flags & 0x20) {
        frameInfo();
    }
    if ((m_flags & 2) && (m_state.test(8) || m_frame != m_nextFrame) && pad_d0.m_str[0] != '\0') {
        // what it was sent is compiled out
        mm::mtl::Singleton<CopydataManager>::getPtr();
    }
    if (m_flags & 4) {
        if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkip() && m_tailCount++ >= 10) {
            m_flags &= ~4;
        }
    }
    m_state.reset(6);
    m_state.reset(8);
}

void FrameManager::fn_710012F010() {
    for (int i = 0; i < 22; i++) {
        if (m_pauseHandles[i] != reinterpret_cast<gf::GF_PAUSE_HANDLE*>(-1)) {
            gf::GfPause::destroyHandle(m_pauseHandles[i]);
        }
        m_pauseHandles[i] = reinterpret_cast<gf::GF_PAUSE_HANDLE*>(-1);
    }
    resetState();
}

void FrameManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 1:
        m_skipEndFrame = 0.0f;
        m_skipBaseFrame = 0.0f;
        break;
    case 4:
        resetState();
        pause(static_cast<PAUSE_TYPE>(0), true);
        m_state.set(9);
        break;
    case 7:
        initPage();
        break;
    case 8:
        initPage();
        pause(static_cast<PAUSE_TYPE>(0), false);
        m_state.reset(9);
        break;
    case 12:
        fn_710012F010();
        break;
    case 14:
        update(Manager::get()->m_frameSec);
        break;
    case 16:
        render();
        break;
    case 18:
        tail();
        break;
    case 19:
        if (m_state.test(10)) {
            m_state.reset(10);
            m_keptFrame = m_nextFrame;
        } else {
            if (m_state.test(11)) {
                m_state.reset(10);
                m_state.reset(11);
                m_nextFrame = m_keptFrame;
            }
            m_frame = m_nextFrame;
            if (m_highFrame < m_frame) {
                m_highFrame = m_frame;
            }
        }
        break;
    default:
        break;
    }
}

void FrameManager::pauseClearAll() {
    for (unsigned int i = 0; i < 22; i++) {
        pause(static_cast<PAUSE_TYPE>(i), false);
    }
}

void FrameManager::addKeyFrame(float frame, bool flag) {
    KeyFrame key = {frame, flag};
    if (!m_keyFrames.empty() && !(key.frame > m_keyFrames.back().frame)) {
        for (unsigned long i = 0; i < m_keyFrames.size(); i++) {
            KeyFrame& entry = m_keyFrames[i];
            if (key.frame == entry.frame) {
                if (flag) {
                    entry.flag = true;
                }
                return;
            }
            if (key.frame < entry.frame) {
                float entryFrame = entry.frame;
                bool entryFlag = entry.flag;
                entry.frame = key.frame;
                entry.flag = key.flag;
                key.frame = entryFrame;
                key.flag = entryFlag;
            }
        }
    }
    m_keyFrames.push_back(key);
}

// out of line on Switch 2 (0x7100103A80)
void SeObj::stop() {
    if (m_handle.isValid()) {
        gf::GfSound::sys()->stopSe(m_handle, 0.0f);
        m_handle.clear();
    }
}

inline void SeObj::clear() {
    stop();
    m_pan = 0.0f;
    m_name = "";
    m_flags = 0;
}

inline void SeManager::clear() {
    for (int i = 0; i < 32; i++) {
        m_objs[i].clear();
    }
    m_playObjs.clear();
    gf::GfGameEvent::destroySe();
    m_loadCount = 0;
}

inline void SeManager::render() {
    if ((pad_10 & 1) && !m_playObjs.empty()) {
        int x = ml::DevGraph::getRootWidth() - 340;
        for (int i = 0; i < 32; i++) {
            if (m_objs[i].m_flags & 1) {
                m_objs[i].draw(i, x, 230 + i * 70);
            }
        }
    }
}

void SeManager::update() {
    const FrameInfo& info = mm::mtl::Singleton<FrameManager>::getPtr()->frameInfo();
    for (SeObj** it = m_playObjs.begin(); it != m_playObjs.end(); ++it) {
        (*it)->exec(info);
    }
    bool erased;
    do {
        erased = false;
        for (SeObj** it = m_playObjs.begin(); it != m_playObjs.end(); ++it) {
            if ((*it)->m_flags & 2) {
                (*it)->clear();
                m_playObjs.erase(it);
                erased = true;
                break;
            }
        }
    } while (erased);
}

void SeManager::load(const char* name) {
    gf::GfGameEvent::createSe(name);
    m_loadCount++;
}

void SeManager::play(int id, const char* name, float wait, float fadeIn, float fadeOut, float volume) {
    if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkip() && name[0] != '\0') {
        SeObj* obj = &m_objs[id];
        obj->play(name, wait, fadeIn, fadeOut, volume);
        int found = -1;
        for (unsigned long i = 0; i < m_playObjs.size(); i++) {
            if (m_playObjs[i] == obj) {
                found = i;
                break;
            }
        }
        if (found < 0) {
            m_playObjs.push_back(obj);
        }
    }
}

void SeManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
        clear();
        break;
    case 12:
        clear();
        break;
    case 14:
        update();
        break;
    case 16:
        render();
        break;
    default:
        break;
    }
}

void SeManager::changeVolume(int id, float volume, float frame) {
    if (m_objs[id].m_flags & 1) {
        m_objs[id].changeVolume(volume, frame);
    }
}

void SeManager::pan(int id, float pan, float frame, CV_TYPE type) {
    if (m_objs[id].m_flags & 1) {
        m_objs[id].pan(pan, frame, type);
    }
}

SeManager::SeManager() : pad_10(0), m_loadCount(0) {}

bool UIManager::openSkip(bool& result) {
    if (!(m_openFlags & 1)) {
        m_openFlags |= 1;
        pad_2b4 = 14;
    } else {
        if (pad_2b4 == 11) {
            m_skipContext = gf::GfMenuCallContext::create();
            gf::GfMenuObjEventSkip::open(m_skipContext);
        }
        if (!(pad_2b4 >= 0 && pad_2b4-- != 0) && m_skipContext->isTerm()) {
            gf::GfMenuCallContext::GfMenuResult res = {};
            m_skipContext->popResult(res);
            mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(1), false);
            m_openFlags &= ~1;
            if (m_skipContext != nullptr) {
                m_skipContext->release();
                m_skipContext = nullptr;
            }
            pad_2b4 = -1;
            result = res.m_id == 0;
            return true;
        }
    }
    mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(1), true);
    return false;
}

// the windows 73..153 open after a fade out and a wait
bool UIManager::openCommonUI(unsigned int id) {
    bool fade = id >= 73 && id <= 153;
    if (!(m_openFlags & 4)) {
        bool skip = mm::mtl::Singleton<SkipManager>::getPtr()->isSkip();
        if (fade) {
            mm::mtl::Singleton<FadeManager>::getPtr()->play(true, 40, static_cast<FadeCtrl::PRIO>(0), nullptr);
        }
        pad_2b0 = skip ? 0 : 30;
        m_openFlags |= 4;
    }
    bool wait = fade && (mm::mtl::Singleton<FadeManager>::getPtr()->isFading() || pad_2b0-- > 0);
    if (!wait) {
        if (!(m_openFlags & 2)) {
            gf::GfMenuManager::openCommonWindow(id);
            m_openFlags |= 2;
        }
        wait = gf::GfMenuManager::isOpenCommonWindow();
    }
    if (wait) {
        mm::mtl::Singleton<SkipManager>::getPtr()->skip(false, 0.0f);
        mm::mtl::Singleton<SkipManager>::getPtr()->setSkipVolume(false);
        mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(4), true);
        return false;
    }
    mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(4), false);
    m_openFlags &= ~6;
    return true;
}

void SkipManager::skip(bool skip, float frame) {
    if (skip) {
        if ((m_flags & 1) && m_endFrame == frame) {
            return;
        }
        mm::mtl::Singleton<MovieManager>::getPtr()->stop();
        m_endFrame = frame;
        m_flags |= 1;
    } else if (m_flags & 1) {
        m_flags &= ~1;
    }
}

void SkipManager::setSkipVolume(bool skip) {
    if (skip) {
        if (!(m_flags & 2)) {
            mm::mtl::Singleton<VolumeManager>::get().m_skip.start();
            m_flags |= 2;
        }
    } else {
        if (m_flags & 2) {
            mm::mtl::Singleton<VolumeManager>::get().m_skip.end();
            CsSndManager* snd = mm::mtl::Singleton<CsSndManager>::getPtr();
            FrameManager* frame = mm::mtl::Singleton<FrameManager>::getPtr();
            if (snd->m_flags & 2) {
                float time = (frame->getFrame() + snd->m_bgmFrame1) / 30.0f;
                mm::mtl::PtrSingleton<fw::SoundManager>::sys()->setPlayTime(snd->m_bgmHandle1, time);
            }
            m_flags &= ~2;
        }
    }
}

inline void SkipManager::clear() {
    m_flags = 0;
    m_endFrame = -1.0f;
}

inline void SkipManager::update() {
    if ((m_flags & 1) && m_endFrame >= 0.0f &&
        m_endFrame <= mm::mtl::Singleton<FrameManager>::getPtr()->getFrame()) {
        if (m_flags & 1) {
            m_flags &= ~1;
        }
    }
}

inline void SkipManager::tail() {
    if ((m_flags & 1) && m_endFrame >= 0.0f &&
        m_endFrame <= mm::mtl::Singleton<FrameManager>::getPtr()->getFrame()) {
        m_flags &= ~1;
    }
}

void SkipManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 1:
        clear();
        break;
    case 2:
        if (m_flags & 1) {
            m_flags &= ~1;
        }
        if (m_flags & 2) {
            setSkipVolume(false);
        }
        clear();
        break;
    case 12:
        if (m_flags & 4) {
            m_flags &= ~4;
        }
        break;
    case 14:
        update();
        break;
    case 18:
        tail();
        break;
    default:
        break;
    }
}

bool UIManager::execFieldSkill(unsigned int id, bool& result) {
    if (!(m_openFlags & 0x8)) {
        m_fieldSkillResult = gf::GfGameUtil::evalSumFs(id, 0);
        m_openFlags |= 0x8;
    }
    if (gf::GfMenuFieldSkill::isRunning()) {
        mm::mtl::Singleton<SkipManager>::getPtr()->skip(false, 0.0f);
        mm::mtl::Singleton<SkipManager>::getPtr()->setSkipVolume(false);
        mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(5), true);
        return false;
    }
    mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(5), false);
    m_openFlags &= ~0x8;
    result = m_fieldSkillResult;
    return true;
}

bool UIManager::openShopUI(unsigned int id, bool& result) {
    if (!(m_openFlags & 0x10)) {
        m_shopContext = gf::GfMenuCallContext::create();
        gf::GfMenuObjShop::OpenParam param;
        param.m_option = false;
        param.m_shopId = id;
        gf::GfMenuObjShop::open(m_shopContext, param);
        m_openFlags |= 0x10;
    }
    if (!m_shopContext->isTerm()) {
        mm::mtl::Singleton<SkipManager>::getPtr()->skip(false, 0.0f);
        mm::mtl::Singleton<SkipManager>::getPtr()->setSkipVolume(false);
        mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(6), true);
        return false;
    }
    gf::GfMenuCallContext::GfMenuResult res = {};
    m_shopContext->popResult(res);
    mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(6), false);
    m_openFlags &= ~0x10;
    if (m_shopContext != nullptr) {
        m_shopContext->release();
        m_shopContext = nullptr;
    }
    result = res.m_id == 1;
    return true;
}

UIManager::UIManager()
    : m_openFlags(0), m_flags(0), pad_18(0), m_fieldSkillResult(true), m_skipContext(nullptr),
      m_shopContext(nullptr), pad_30(0), m_payoffResult(0), pad_40(0), m_rewardContext(nullptr),
      m_bladeNameContext(nullptr), m_chapTelopContext(nullptr), pad_68(0), m_avanTitleContext(nullptr),
      m_zoneTelopContext(nullptr), m_minigame(nullptr), pad_2a8(0) {}

int UIManager::getPayoffUI() const {
    return m_payoffResult;
}

int UIManager::getExperienceUI() const {
    return m_exResult;
}

bool UIManager::openRewardUI(unsigned int id) {
    bool opened = true;
    if (!(m_openFlags & 0x80)) {
        m_rewardContext = gf::GfMenuCallContext::create();
        gf::GfMenuObjBalloon::OpenGetItemParam param;
        param.m_id = id;
        opened = gf::GfMenuObjBalloon::openGetItem(m_rewardContext, param);
        m_openFlags |= 0x80;
    }
    if (opened && !m_rewardContext->isTerm()) {
        mm::mtl::Singleton<SkipManager>::getPtr()->skip(false, 0.0f);
        mm::mtl::Singleton<SkipManager>::getPtr()->setSkipVolume(false);
        mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(9), true);
        return false;
    }
    mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(9), false);
    m_openFlags &= ~0x80;
    if (m_rewardContext != nullptr) {
        m_rewardContext->release();
        m_rewardContext = nullptr;
    }
    return true;
}

void UIManager::openBladeNameUI() {
    if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkip()) {
        if (m_bladeNameContext != nullptr) {
            m_bladeNameContext->release();
            m_bladeNameContext = nullptr;
        }
        m_bladeNameContext = gf::GfMenuCallContext::create();
        gf::GfMenuObjBladeCreate::openCreatedBladeName(m_bladeNameContext);
        m_openFlags |= 0x100;
    }
}

bool UIManager::openChapTelopUI(unsigned int id) {
    if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkip() && !(m_openFlags & 0x200)) {
        m_chapTelopContext = gf::GfMenuCallContext::create();
        gf::GfMenuObjChapterTelop::openEndTelop(m_chapTelopContext, id);
        pad_68 = 1;
        mm::mtl::Singleton<FadeManager>::getPtr()->play(true, 0, static_cast<FadeCtrl::PRIO>(0), nullptr);
        m_openFlags |= 0x200;
    }
    return true;
}

void UIManager::openAvanTitleUI(unsigned int id) {
    if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkip() && !(m_openFlags & 0x800)) {
        m_avanTitleContext = gf::GfMenuCallContext::create();
        gf::GfMenuObjChapterTelop::openAvanTitle(m_avanTitleContext, id);
        m_openFlags |= 0x800;
    }
}

void UIManager::closeAvanTitleUI(int frame) {
    if (m_openFlags & 0x800) {
        gf::GfMenuObjChapterTelop::close(frame);
        if (m_avanTitleContext != nullptr) {
            m_avanTitleContext->release();
            m_avanTitleContext = nullptr;
        }
        m_openFlags &= ~0x800;
    }
}

void UIManager::openZoneTelopUI(unsigned int id) {
    if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkip() && !(m_openFlags & 0x1000)) {
        m_zoneTelopContext = gf::GfMenuCallContext::create();
        gf::GfMenuObjZoneTelop::open(m_zoneTelopContext, id);
        m_openFlags |= 0x1000;
    }
}

void UIManager::openOpeningTelopUI(OPTELOP_TYPE type, unsigned int id) {
    if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkip()) {
        if (!(m_openFlags & 0x2000)) {
            gf::GfMenuManager::openOpeningTelop();
            m_openFlags |= 0x2000;
        }
        switch (type) {
        case OPTELOP_C:
            gf::GfMenuObjOpeningTelop::openCenter(id);
            break;
        case OPTELOP_LB:
            gf::GfMenuObjOpeningTelop::openLeft(id);
            break;
        case OPTELOP_RT:
            gf::GfMenuObjOpeningTelop::openRight(id);
            break;
        case OPTELOP_LH:
            gf::GfMenuObjOpeningTelop::openLeftHalf(id);
            break;
        case OPTELOP_RH:
            gf::GfMenuObjOpeningTelop::openRightHalf(id);
            break;
        }
    }
}

void UIManager::closeOpeningTelopUI(OPTELOP_TYPE type) {
    switch (type) {
    case OPTELOP_C:
        gf::GfMenuObjOpeningTelop::closeCenter();
        break;
    case OPTELOP_LB:
        gf::GfMenuObjOpeningTelop::closeLeft();
        break;
    case OPTELOP_RT:
        gf::GfMenuObjOpeningTelop::closeRight();
        break;
    case OPTELOP_LH:
        gf::GfMenuObjOpeningTelop::closeLeftHalf();
        break;
    case OPTELOP_RH:
        gf::GfMenuObjOpeningTelop::closeRightHalf();
        break;
    }
}

void UIManager::startStaffrollUI(float speed, int type) {
    if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkip()) {
        if (!(m_openFlags & 0x4000)) {
            gf::GfMenuManager::openStaffroll();
            m_openFlags |= 0x4000;
        }
        gf::GfMenuObjStaffroll::start(speed / 30.0f, type);
    }
}

void UIManager::endStaffroll() {
    gf::GfMenuObjStaffroll::fadeout();
}

bool UIManager::startNewGameWait() {
    if (!mm::mtl::Singleton<DebugManager>::getPtr()->testFlag(12)) {
        if (!(m_openFlags & 0x40000)) {
            m_openFlags |= 0x40000;
        }
        if (!(m_openFlags & 0x80000)) {
            mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(18), true);
            return false;
        }
        mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(18), false);
        m_openFlags &= ~0x40000;
    }
    return true;
}

bool UIManager::openMinigame() {
    if (!(m_openFlags & 0x100000)) {
        m_minigame = minigame::tora::factory::create(nullptr);
        m_openFlags |= 0x100000;
    }
    if (!m_minigame->isTerminate()) {
        mm::mtl::Singleton<SkipManager>::getPtr()->skip(false, 0.0f);
        mm::mtl::Singleton<SkipManager>::getPtr()->setSkipVolume(false);
        mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(13), true);
        return false;
    }
    mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(13), false);
    m_minigame->setTerminate();
    m_minigame = nullptr;
    m_openFlags &= ~0x100000;
    return true;
}

bool UIManager::openCampUI(bool& talk) {
    if (!(m_openFlags & 0x400000)) {
        gf::GfMenuManager::openCampMenu();
        m_openFlags |= 0x400000;
    }
    bool open = gf::GfMenuManager::isOpenCampMenu();
    bool select = gf::GfMenuManager::isCampSelectTalk();
    if (!select && open) {
        mm::mtl::Singleton<SkipManager>::getPtr()->skip(false, 0.0f);
        mm::mtl::Singleton<SkipManager>::getPtr()->setSkipVolume(false);
        mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(15), true);
        return false;
    }
    mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(15), false);
    m_openFlags &= ~0x400000;
    talk = select;
    return true;
}

bool UIManager::openBtlchOrderUI() {
    if (!(m_openFlags & 0x800000)) {
        gf::GfMenuManager::openBtlchOrder();
        m_openFlags |= 0x800000;
    }
    if (gf::GfMenuManager::isOpenBtlchOrder()) {
        mm::mtl::Singleton<SkipManager>::getPtr()->skip(false, 0.0f);
        mm::mtl::Singleton<SkipManager>::getPtr()->setSkipVolume(false);
        mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(16), true);
        return false;
    }
    mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(16), false);
    m_openFlags &= ~0x800000;
    return true;
}

bool UIManager::openNamedUI() {
    if (!(m_openFlags & 0x1000000)) {
        gf::GfMenuManager::openNamedList();
        m_openFlags |= 0x1000000;
    }
    if (gf::GfMenuManager::isOpenNamedList()) {
        mm::mtl::Singleton<SkipManager>::getPtr()->skip(false, 0.0f);
        mm::mtl::Singleton<SkipManager>::getPtr()->setSkipVolume(false);
        mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(17), true);
        return false;
    }
    mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(17), false);
    m_openFlags &= ~0x1000000;
    return true;
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void UIManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 2:
        logout();
        break;
    case 4:
    case 12:
        clear();
        break;
    case 14:
        update();
        break;
    }
}

// a model made from a name: loads its mdo (m_flags bit 2) and arc (bit 3) files, which OnResEvent receives, and
// opens its stream
ModelObj::ModelObj()
    : m_kind(3), m_type(), m_id(0), m_viewCam(0), m_stmReader(nullptr), m_handle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)),
      m_model(nullptr), m_busyWait(-1), m_reserve(0) {
    m_flags = 2;
}

ModelObj::ModelObj(const char* name, bool flag, unsigned int arg)
    : m_flags(0), m_kind(0), m_type(static_cast<MODEL_TYPE>(0)), m_id(0), m_name(name), m_viewCam(arg),
      m_stmReader(nullptr), m_handle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), m_model(nullptr), m_busyWait(-1),
      m_reserve(0) {
    if (flag) {
        m_flags |= 1;
    } else {
        m_flags &= ~1;
    }
    mm::mtl::Singleton<ResManager>::getPtr()->load(mm::mtl::Singleton<Extend>::getPtr()->mdo(name), this, false);
    m_flags |= 4;
    mm::mtl::Singleton<ResManager>::getPtr()->load(mm::mtl::Singleton<Extend>::getPtr()->arc(name), this, false);
    m_flags |= 8;
    m_stmReader = ml::ScnObjAccStmReadObj::create(name);
    // the same object: DrStmReadObj::m_readType (0x18) is DrStmReadCheck::m_mode, and the original's constructor
    // takes a DrStmReadObj*. The tree does not model DrStmReadCheck's DrStmReadObj base yet.
    ml::ScnObjAccStmReadObj reader(reinterpret_cast<ml::DrStmReadObj*>(m_stmReader));
    reader.readType(ml::ScnObjAccStmReadObj::READ_TYPE_0);
    reader.readType(ml::ScnObjAccStmReadObj::READ_TYPE_1);
}

// a model made from two files already in memory
ModelObj::ModelObj(const char* name, const DESC& desc, bool flag, unsigned int arg)
    : m_flags(0), m_kind(1), m_type(static_cast<MODEL_TYPE>(0)), m_id(0), m_name(name), m_viewCam(arg),
      m_stmReader(nullptr), m_handle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), m_model(nullptr), m_busyWait(-1),
      m_reserve(0) {
    m_desc = desc;
    if (flag) {
        m_flags |= 1;
    } else {
        m_flags &= ~1;
    }
    setupModel(m_desc);
}

void ModelObj::setupModel(const DESC& desc) {
    gf::GfAssetSetupEventObj setup;
    setup.setRefResource(0, desc.mdo.name.m_str, desc.mdo.data, desc.mdo.size);
    if (desc.arc.data != nullptr) {
        setup.setRefResource(1, desc.arc.name.m_str, desc.arc.data, desc.arc.size);
    }
    gf::GfInitParamEventObj param;
    param.m_createType = gf::GF_CREATE_TYPE_EVENT_MODEL;
    param.m_fadeIn = false;
    param.m_assetSetup = &setup;
    param.m_viewCam = m_viewCam;
    m_model = gf::GfGameEvent::createEventObj(param);
    m_busyWait = 2;
    m_handle = m_model->m_handle;
}

// Switch 2 only: in the events qst650504 and bf01080100 the model gets bit 5 of m_flags (what it does is not known
// yet)
ModelObj::ModelObj(MODEL_TYPE type, unsigned int id, const OPTION& option, bool flag, unsigned int arg)
    : m_flags(0), m_kind(2), m_type(type), m_id(id), m_viewCam(arg), m_stmReader(nullptr),
      m_handle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), m_model(nullptr), m_busyWait(-1), m_reserve(0) {
    Manager* manager = mm::mtl::PtrSingleton<Manager>::sys();
    if (strcmp(manager->m_eventName.m_str, "qst650504") == 0 || strcmp(manager->m_eventName.m_str, "bf01080100") == 0) {
        m_flags |= 0x20;
    }
    if (flag) {
        m_flags |= 1;
    } else {
        m_flags &= ~1;
    }
    m_option = option;
    setupModel(type, id, m_option);
}

void ModelObj::setupModel(MODEL_TYPE type, unsigned int id, const OPTION& option) {
    gf::GfEvtModel* model;
    switch (type) {
    case 1:
        // Torna's mode builds the driver without a blade and without the debug manager's settings
        if (gf::GfGameManager::isGameTypeIra()) {
            gf::GfInitParamDriver param;
            if (m_flags & 1) {
                param.setupForEventCS(id, 0);
            } else {
                param.m_createType = gf::GF_CREATE_TYPE_EVENT;
                param.m_fadeIn = false;
                param.m_cameraFade = 0;
                param.m_layer = 7;
                param.m_objId = id;
                param.m_bladeId = 0;
            }
            param.m_viewCam = m_viewCam;
            model = gf::GfGameEvent::createDriver(param);
        } else {
            unsigned int bladeId = option.bladeId;
            if (bladeId == 0) {
                DebugManager* debug = mm::mtl::Singleton<DebugManager>::getPtr();
                bladeId = id - 1 < 15 ? debug->m_driverBlades[id] : 0;
            }
            gf::GfInitParamDriver param;
            if (mm::mtl::Singleton<DebugManager>::getPtr()->testFlag(10)) {
                param.m_dbModel = true;
            }
            if (m_flags & 1) {
                param.setupForEventCS(id, bladeId);
            } else {
                param.m_createType = gf::GF_CREATE_TYPE_EVENT;
                param.m_fadeIn = false;
                param.m_cameraFade = 0;
                param.m_layer = 7;
                param.m_objId = id;
                param.m_bladeId = bladeId;
            }
            param.m_viewCam = m_viewCam;
            model = gf::GfGameEvent::createDriver(param);
        }
        break;
    case 2: {
        gf::GfInitParamBlade param;
        bool cs = m_flags & 1;
        param.setupForEvent(id, option.bladeFlag);
        if (cs) {
            param.m_createType = gf::GF_CREATE_TYPE_EVENT_CS;
        }
        param.m_viewCam = m_viewCam;
        model = gf::GfGameEvent::createBlade(param);
        break;
    }
    case 3: {
        gf::GfInitParamNpc param;
        param.m_createType = (m_flags & 1) ? gf::GF_CREATE_TYPE_EVENT_CS : gf::GF_CREATE_TYPE_EVENT;
        param.m_layer = 7;
        param.m_objId = id;
        param.m_viewCam = m_viewCam;
        model = gf::GfGameEvent::createNpc(param);
        break;
    }
    case 4: {
        gf::GfInitParamEnemy param;
        bool cs = m_flags & 1;
        param.setupForEvent(id);
        if (cs) {
            param.m_createType = gf::GF_CREATE_TYPE_EVENT_CS;
        }
        param.m_viewCam = m_viewCam;
        model = gf::GfGameEvent::createEnemy(param);
        break;
    }
    case 5:
        if (gf::GfGameManager::isGameTypeIra()) {
            gf::GfInitParamWeapon param;
            if (id <= 1000) {
                bool left = option.left;
                param.setupForEvent(id, 0);
                param.m_createType = gf::GF_CREATE_TYPE_EVENT_CS;
                if (left) {
                    param.m_leftOnly = true;
                } else {
                    param.m_rightOnly = true;
                }
            }
            param.m_viewCam = m_viewCam;
            model = gf::GfGameEvent::createWeapon(param);
        } else {
            gf::GfInitParamWeapon param;
            if (mm::mtl::Singleton<DebugManager>::getPtr()->testFlag(10)) {
                param.m_dbModel = true;
            }
            bool left = option.left;
            if (id <= 1000) {
                param.setupForEvent(id, option.bladeId);
                param.m_createType = gf::GF_CREATE_TYPE_EVENT_CS;
                if (left) {
                    param.m_leftOnly = true;
                } else {
                    param.m_rightOnly = true;
                }
            } else if (left) {
                param.setupBladeForEventLeftCS(id);
            } else {
                param.setupBladeForEventRightCS(id);
            }
            param.m_viewCam = m_viewCam;
            model = gf::GfGameEvent::createWeapon(param);
        }
        break;
    default:
        return;
    }
    m_model = model;
    m_busyWait = 2;
    m_handle = model->m_handle;
}

ModelObj::~ModelObj() {
    if (m_model) {
        m_model->release();
        m_model = nullptr;
    }
    if (m_stmReader) {
        m_stmReader->release();
        m_stmReader = nullptr;
    }
}

// the constructor loads the model's mdo (pad_8 bit 2) and arc (bit 3) files; each report keeps the loaded file as
// m_desc's first or second file, and once neither load is pending the model is set up from them
void ModelObj::OnResEvent(const IResEvent::PARAM& param) {
    if (strcmp(param.m_name, mm::mtl::Singleton<Extend>::getPtr()->mdo(m_name.m_str)) == 0) {
        if (param.m_type == 3) {
            m_desc.mdo.name = mm::mtl::Singleton<Extend>::getPtr()->mdo(m_name.m_str);
            m_desc.mdo.data = param.m_data;
            m_desc.mdo.size = param.m_size;
        }
        m_flags &= ~4;
    } else if (strcmp(param.m_name, mm::mtl::Singleton<Extend>::getPtr()->arc(m_name.m_str)) == 0) {
        m_desc.arc.name = mm::mtl::Singleton<Extend>::getPtr()->arc(m_name.m_str);
        m_desc.arc.data = param.m_data;
        m_desc.arc.size = param.m_size;
        m_flags &= ~8;
    }
    if (!(m_flags & 0xc) && m_desc.mdo.data != nullptr) {
        setupModel(m_desc);
        if (ml::DevGraph::fn_7100B871A0() >= 60) {
            m_flags |= 0x10;
        }
    }
}

ModelManager::ModelManager() {}

ModelObj* ModelManager::createModel(const char* name, bool flag, unsigned int arg, int user) {
    ModelObj* obj;
    if ((mm::mtl::Singleton<MdlstmManager>::getPtr()->pad_14 & 1) &&
        (obj = searchModel(user, name, flag, arg)) != nullptr) {
        obj->setReserve(user, true);
        return obj;
    }
    obj = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) ModelObj(name, flag, arg);
    obj->setReserve(user, true);
    m_objs.push_back(obj);
    return obj;
}

ModelObj* ModelManager::searchModel(unsigned int user, const char* name, bool flag, unsigned int arg) {
    for (unsigned long i = 0; i < m_objs.size(); i++) {
        if (!m_objs[i]->isReserve(user)) {
            ModelObj* obj = m_objs[i];
            if (obj->isSame(name, flag, arg)) {
                return m_objs[i];
            }
        }
    }
    return nullptr;
}

ModelObj* ModelManager::createModel(const char* name, const ModelObj::DESC& desc, bool flag, unsigned int arg,
                                    int user) {
    ModelObj* obj;
    if ((mm::mtl::Singleton<MdlstmManager>::getPtr()->pad_14 & 1) &&
        (obj = searchModel(user, name, desc, flag, arg)) != nullptr) {
        obj->setReserve(user, true);
        return obj;
    }
    obj = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
        ModelObj(name, desc, flag, arg);
    obj->setReserve(user, true);
    m_objs.push_back(obj);
    return obj;
}

ModelObj* ModelManager::searchModel(unsigned int user, const char* name, const ModelObj::DESC& desc, bool flag,
                                    unsigned int arg) {
    for (unsigned long i = 0; i < m_objs.size(); i++) {
        if (!m_objs[i]->isReserve(user)) {
            ModelObj* obj = m_objs[i];
            if (obj->isSame(name, desc, flag, arg)) {
                return m_objs[i];
            }
        }
    }
    return nullptr;
}

ModelObj* ModelManager::searchModel(unsigned int user, MODEL_TYPE type, unsigned int id,
                                    const ModelObj::OPTION& option, bool flag, unsigned int arg) {
    for (unsigned long i = 0; i < m_objs.size(); i++) {
        if (!m_objs[i]->isReserve(user)) {
            ModelObj* obj = m_objs[i];
            if (obj->isSame(type, id, option, flag, arg)) {
                return m_objs[i];
            }
        }
    }
    return nullptr;
}

// 1.0.0's ModelManager::searchModel(unsigned int) (0x710009DE00); 3.0.1 inlines it into createModel(int)
inline ModelObj* ModelManager::searchModel(unsigned int user) {
    for (unsigned long i = 0; i < m_objs.size(); i++) {
        if (!m_objs[i]->isReserve(user)) {
            ModelObj* obj = m_objs[i];
            if (obj->isSame()) {
                return m_objs[i];
            }
        }
    }
    return nullptr;
}

ModelObj* ModelManager::createModel(int user) {
    ModelObj* obj;
    if ((mm::mtl::Singleton<MdlstmManager>::getPtr()->pad_14 & 1) && (obj = searchModel(user)) != nullptr) {
        obj->setReserve(user, true);
        return obj;
    }
    obj = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) ModelObj();
    obj->setReserve(user, true);
    m_objs.push_back(obj);
    return obj;
}


void ModelManager::destroyModel(ModelObj* obj, int user) {
    if (obj == nullptr) {
        return;
    }
    if (mm::mtl::Singleton<MdlstmManager>::getPtr()->pad_14 & 1) {
        obj->setReserve(user, false);
        if (obj->isReserve(-1)) {
            return;
        }
    }
    // the original's lookup tests the entries against null after the delete: it erases the first non-null entry,
    // not necessarily the model's
    delete obj;
    for (mm::mtl::FixedVector<ModelObj*, 1024>::iterator it = m_objs.begin(); it != m_objs.end(); ++it) {
        if (*it != nullptr) {
            m_objs.erase(it);
            break;
        }
    }
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void ModelManager::OnEventProc(event::MSG_TYPE msg) {
    if (msg == 14) {
        update();
    }
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void DebugManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
        m_flags &= ~0x150;
        break;
    case 15:
        update();
        break;
    case 17:
        render();
        break;
    case 19:
        if (m_flags & 0x4000) {
            m_flags &= ~0x6000;
        }
        break;
    }
}

}  // namespace event
#include "classes/event/EffectManager.h"
#include "classes/event/LightManager.h"
#include "classes/event/SeamlessManager.h"
#include "classes/event/SkipManager.h"
#include "classes/event/BgmManager.h"
#include "classes/gf/GfEvtBgm.h"
#include "classes/event/HideManager.h"
#include "classes/event/DebugManager.h"
#include "classes/event/MovieManager.h"
#include "classes/event/TodoManager.h"
#include "classes/event/DataManager.h"
#include "classes/event/SeqManager.h"
#include "classes/ml/DevSetting.h"
#include "ml/ScnRenderDrSysParmAcc.h"
#include "classes/event/MemoryManager.h"
#include "classes/event/ResManager.h"

namespace event {

void EffectManager::replaceFile(mm::mtl::FixStr<128>& file) const {
    if ((m_flags & 4) && m_attrType != 0) {
        char buf[256] = {};
        strcpy(buf, file.m_str);
        char* dark = strstr(buf, "dark");
        if (dark != nullptr) {
            unsigned int attr = m_attrType;
            strcpy(dark, reinterpret_cast<const char*>(Bdat::getValCheck(Bdat::getFP("EVT_attrtype"), "name", attr, 7)));
            file = buf;
        }
    }
}

EffectObj::EffectObj(const char* name) : m_name(name), m_frameInfo() {}

EffectObj::~EffectObj() {
    m_ctrl.kill();
    m_ctrl.destroy();
}

void EffectObj::stop() {
    m_cmdQueue.erase(&m_playEff);
    if (mm::mtl::Singleton<EffectManager>::getPtr()->m_flags & 1) {
        m_ctrl.kill();
    } else {
        m_ctrl.dead();
    }
    m_ctrl.destroy();
}

void EffectObj::moveTo(const mm::Vec3& pos, float time, CV_TYPE type) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    CmdParam param;
    param.val(0).setUserdata(this);
    param.val(1).setF32(pos.x);
    param.val(2).setF32(pos.y);
    param.val(3).setF32(pos.z);
    param.val(4).setF32(time);
    param.val(5).setS32(type);
    m_cmdQueue.push_back(&m_linearPos, param);
}

void EffectObj::turnTo(const mm::Vec3& rot, float time, CV_TYPE type) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    CmdParam param;
    param.val(0).setUserdata(this);
    param.val(1).setF32(rot.x);
    param.val(2).setF32(rot.y);
    param.val(3).setF32(rot.z);
    param.val(4).setF32(time);
    param.val(5).setS32(type);
    m_cmdQueue.push_back(&m_linearRot, param);
}

void EffectObj::colorTo(const mm::Col4& color, float time, CV_TYPE type) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipFast()) {
        return;
    }
    CmdParam param;
    param.val(0).setUserdata(this);
    param.val(1).setF32(color.r);
    param.val(2).setF32(color.g);
    param.val(3).setF32(color.b);
    param.val(4).setF32(color.a);
    param.val(5).setF32(time);
    param.val(6).setS32(type);
    m_cmdQueue.push_back(&m_linearCol, param);
}

EffectRes::EffectRes(const char* name) : m_flags(0), m_name(name), m_pack(nullptr) {
    mm::mtl::FixStr<256> path;
    path.format("event/evpa/%s", name);
    mm::mtl::Singleton<ResManager>::getPtr()->load(mm::mtl::Singleton<Extend>::getPtr()->pack_efb(path.m_str), this,
                                                   true);
    m_flags |= 1;
}

EffectRes::~EffectRes() {
    if (m_pack != nullptr) {
        m_pack->release();
        m_pack = nullptr;
    }
}

void EffectRes::OnResEvent(const IResEvent::PARAM& param) {
    if (param.m_type == 3) {
        const char* name = param.m_name;
        void* data = param.m_data;
        unsigned int size = param.m_size;
        m_pack = fw::EffectPack::createFromMemory(data, size, name, false);
    } else {
        m_pack = nullptr;
    }
    m_flags &= ~1;
}

EffectManager::EffectManager() : m_flags(0), m_dispFlags(0), pad_a0(0), m_offscrID(0), m_attrType(0) {}

void EffectManager::load(const char* name) {
    EffectRes* found = nullptr;
    for (unsigned long i = 0; i < m_entries.size(); i++) {
        if (strcmp(name, m_entries[i]->m_name.m_str) == 0) {
            found = m_entries[i];
            break;
        }
    }
    if (found != nullptr) {
        return;
    }
    m_entries.push_back(new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) EffectRes(name));
}

void EffectManager::loadResource(const char* name) {
    if (m_flags & 1) {
        return;
    }
    mm::mtl::Singleton<ResManager>::getPtr()->load(mm::mtl::Singleton<Extend>::getPtr()->eva(name), nullptr, false);
}

void EffectManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 12:
        for (unsigned long i = 0; i < m_entries.size(); i++) {
            if (m_entries[i] != nullptr) {
                delete m_entries[i];
                m_entries[i] = nullptr;
            }
        }
        m_entries.clear();
        m_flags = 0;
        pad_a0 = nullptr;
        m_offscrID = 0;
        m_attrType = 0;
        break;
    case 4:
        for (unsigned long i = 0; i < m_entries.size(); i++) {
            if (m_entries[i] != nullptr) {
                delete m_entries[i];
                m_entries[i] = nullptr;
            }
        }
        m_entries.clear();
        m_flags = 0;
        pad_a0 = nullptr;
        m_offscrID = 0;
        m_attrType = 0;
        break;
    }
}

LightManager::LightManager() : m_flags(0), m_modeFlags(0), m_offScrLights(), m_evtLight(nullptr) {}

void LightManager::render() {
    if (!(m_flags & 1)) {
        return;
    }
    int x = ml::DevGraph::getRootWidth() - 250;
    if (m_evtLight && m_evtLight->isPlaying()) {
        m_evtLight->render(x, 280);
    }
    for (int i = 1; i < 4; i++) {
        LightEvt* light = m_offScrLights[i];
        if (light && light->isPlaying()) {
            light->render(x, 280 + i * 50);
        }
    }
}

void LightManager::loadResource(const char* name) {
    if (m_modeFlags & 1) {
        return;
    }
    mm::mtl::Singleton<ResManager>::getPtr()->load(mm::mtl::Singleton<Extend>::getPtr()->lgt(name), nullptr, true);
}

void LightManager::playOffScrLight(unsigned int index) {
    if (index == 0 || m_offScrLights[index] != nullptr) {
        return;
    }
    ResManager::Item* item =
        mm::mtl::Singleton<ResManager>::getPtr()->search(mm::mtl::Singleton<Extend>::getPtr()->lgt(OFF_PATH));
    if (item == nullptr) {
        return;
    }
    void* data = item->m_data;
    if (data == nullptr || item->m_size == 0) {
        return;
    }
    LightEvt* light = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) LightEvt();
    m_offScrLights[index] = light;
    light->play(data, OFF_PATH, index);
}

void LightManager::loadEvtLight(const char* name) {
    mm::mtl::FixStr<256> path;
    path.format("event/evtlgt/%s", name);
    mm::mtl::Singleton<ResManager>::getPtr()->load(mm::mtl::Singleton<Extend>::getPtr()->lgt(path.m_str), nullptr, false);
}

SeamlessManager::SeamlessManager() : m_flags(0), m_dispFlags(0), m_firstKeys(), m_keys() {}

void SeamlessManager::update() {
    if (m_keys.empty()) {
        return;
    }
    const FrameInfo& info = mm::mtl::Singleton<FrameManager>::getPtr()->frameInfo();
    if (m_keys.empty()) {
        return;
    }
    while (m_keys.begin()->m_frame + 5.0f <= info.m_frame) {
        m_keys.erase(m_keys.begin());
        m_flags &= ~2;
        if (m_keys.empty()) {
            return;
        }
    }
    m_pos = m_keys.begin()->m_pos;
    m_flags = (m_flags & ~3) | 2;
    ml::ScnRenderDrSysParmAcc acc(Manager::get()->m_scn->m_renderDrSys, 0);
    acc.setSeamMapAddPosMode(true);
    acc.setSeamMapReadPos(m_pos);
    m_flags |= 4;
}

void SeamlessManager::render() {
    if (!(m_dispFlags & 1) || !(m_flags & 3)) {
        return;
    }
    int x = ml::DevGraph::getRootWidth() - 415;
    fw::debug::drawSquare2D(mm::Rect<int>(x, 120, 225, 40), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<int>(x, 120, 225, 40), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    if (m_flags & 1) {
        fw::debug::drawFont(x + 5, 125, "SEAMLESS(FIRST)");
    } else {
        fw::debug::drawFont(x + 5, 125, "SEAMLESS");
    }
    fw::debug::drawFont(x + 10, 140, "pos:");
    if (m_flags & 1) {
        fw::debug::drawFont(x + 50, 140, "%.2f %.2f %.2f", m_firstPos.x, m_firstPos.y, m_firstPos.z);
    } else {
        fw::debug::drawFont(x + 50, 140, "%.2f %.2f %.2f", m_pos.x, m_pos.y, m_pos.z);
    }
}

void SeamlessManager::addFirstSeamPoint(const char* name, const PosAxis& pos) {
    for (FirstKey* it = m_firstKeys.begin(); it != m_firstKeys.end(); ++it) {
        if (strcmp(it->m_name.m_str, name) == 0) {
            it->m_pos = pos;
            it->m_value =
                mm::mtl::Singleton<DataManager>::getPtr()->axis2pos(pos.m_type, pos.m_value.x, pos.m_value.y, pos.m_value.z);
            return;
        }
    }
    m_firstKeys.push_back(FirstKey(
        name, pos,
        mm::mtl::Singleton<DataManager>::getPtr()->axis2pos(pos.m_type, pos.m_value.x, pos.m_value.y, pos.m_value.z)));
}

void SeamlessManager::addSeamPoint(float frame, const PosAxis& pos) {
    if (!m_keys.empty()) {
        if (frame <= m_keys.begin()->m_frame) {
            m_keys.clear();
        } else if (m_keys.size() >= m_keys.capacity()) {
            m_keys.erase(m_keys.begin());
        }
    }
    Key key;
    key.m_frame = frame;
    key.m_pos =
        mm::mtl::Singleton<DataManager>::getPtr()->axis2pos(pos.m_type, pos.m_value.x, pos.m_value.y, pos.m_value.z);
    m_keys.push_back(key);
}

// 1.0.0 has it out of line (event::SeamlessManager::clear); 3.0.1 keeps only OnEventProc's inlined copy
inline void SeamlessManager::clear() {
    if (m_flags & 4) {
        ml::ScnRenderDrSysParmAcc acc(Manager::get()->m_scn->m_renderDrSys, 0);
        acc.setSeamMapAddPosMode(false);
        m_flags &= ~4;
    }
    m_keys.clear();
    m_firstKeys.clear();
    m_flags = 0;
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void SeamlessManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
    case 12:
        clear();
        break;
    case 14:
        update();
        break;
    case 16:
        render();
        break;
    }
}


SkipManager::SkipManager() : m_flags(0), pad_14(0), m_endFrame(-1.0f) {}

BgmManager::BgmManager() : m_flags(0), pad_14(0), m_volume(0), pad_60(), pad_7c(0), pad_80() {}

void BgmManager::changeVolume(float volume, float time) {
    if (m_flags & 2) {
        mm::clampSelf(volume, 0.0f, 1.0f);
        m_volume = volume;
        gf::EventBgmSetup setup;
        setup.m_volumeTime = time * (1.0f / 30.0f);
        setup.m_volume = volume;
        gf::GfGameEvent::changeVolume(setup);
    }
}

// out of line on Switch 2 (0x71000CA610); 1.0.0 names it event::BgmManager::clear
void BgmManager::clear() {
    if (m_flags & 0x22) {
        gf::EventBgmSetup setup;
        float fade = mm::mtl::Singleton<FrameManager>::getPtr()->m_pauseBits != 0 ? 0.0f : (1.0f / 3.0f);
        bool flag = m_flags & 1;
        setup.m_fadeTime = fade;
        setup.m_useFadeTime = true;
        setup.m_useVolumeTime = false;
        setup.m_handOver = flag;
        gf::GfGameEvent::stopBgm(setup);
        m_flags &= ~0x22;
    }
    pad_18 = "";
    pad_7c = 0;
    m_flags = 0;
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void BgmManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 1:
        clear();
        break;
    case 2:
        clear();
        break;
    case 14:
        update();
        break;
    case 16:
        render();
        break;
    }
}

HideManager::DispEntry HideManager::s_tbl[18] = {
    {"EVTDISP_PC", gf::EVTDISP_PC},
    {"EVTDISP_PC_WEAPON", gf::EVTDISP_PC_WEAPON},
    {"EVTDISP_BLADE", gf::EVTDISP_BLADE},
    {"EVTDISP_ENEMY", gf::EVTDISP_ENEMY},
    {"EVTDISP_EN_WEAPON", gf::EVTDISP_EN_WEAPON},
    {"EVTDISP_NPC", gf::EVTDISP_NPC},
    {"EVTDISP_MOB", gf::EVTDISP_MOB},
    {"EVTDISP_FIELD_OBJ", gf::EVTDISP_FIELD_OBJ},
    {"EVTDISP_MAP", gf::EVTDISP_MAP},
    {"EVTDISP_COLLECTION", gf::EVTDISP_COLLECTION},
    {"EVTDISP_SALVAGE", gf::EVTDISP_SALVAGE},
    {"EVTDISP_PRECIOUS", gf::EVTDISP_PRECIOUS},
    {"EVTDISP_TBOX", gf::EVTDISP_TBOX},
    {"EVTDISP_JUMP", gf::EVTDISP_JUMP},
    {"EVTDISP_WARP", gf::EVTDISP_WARP},
    {"EVTDISP_DMG_EFFECT", gf::EVTDISP_DMG_EFFECT},
    {"EVTDISP_DMG_SE", gf::EVTDISP_DMG_SE},
    {"EVTDISP_GRAVE", gf::EVTDISP_GRAVE},
};

void HideManager::Obj::clear() {
    switch (m_type) {
    case 1:
        gf::GfGameEvent::setGmkBdatDisp(gmk::GmkType(3), m_id, !m_baseHide);
        break;
    case 2:
        gf::GfGameEvent::setGmkBdatDisp(gmk::GmkType(4), m_id, !m_baseHide);
        break;
    case 3:
        gf::GfGameEvent::setGmkBdatDisp(gmk::GmkType(6), m_id, !m_baseHide);
        break;
    case 4:
        gf::GfGameEvent::setGmkIdDisp(gmk::GmkType(13), m_id - 1, !m_baseHide);
        break;
    case 5:
        gf::GfGameEvent::setGmkBdatDisp(gmk::GmkType(15), m_id, !m_baseHide);
        break;
    case 6:
        gf::GfGameEvent::setMapLodDisp(m_id, !m_baseHide);
        break;
    case 7:
        gf::GfGameEvent::setGmkBdatDisp(gmk::GmkType(63), m_id, !m_baseHide);
        break;
    }
    m_hide = m_baseHide;
}

void HideManager::Obj::exec(bool hide) {
    switch (m_type) {
    case 1:
        gf::GfGameEvent::setGmkBdatDisp(gmk::GmkType(3), m_id, !hide);
        break;
    case 2:
        gf::GfGameEvent::setGmkBdatDisp(gmk::GmkType(4), m_id, !hide);
        break;
    case 3:
        gf::GfGameEvent::setGmkBdatDisp(gmk::GmkType(6), m_id, !hide);
        break;
    case 4:
        gf::GfGameEvent::setGmkIdDisp(gmk::GmkType(13), m_id - 1, !hide);
        break;
    case 5:
        gf::GfGameEvent::setGmkBdatDisp(gmk::GmkType(15), m_id, !hide);
        break;
    case 6:
        gf::GfGameEvent::setMapLodDisp(m_id, !hide);
        break;
    case 7:
        gf::GfGameEvent::setGmkBdatDisp(gmk::GmkType(63), m_id, !hide);
        break;
    }
    m_hide = hide;
}

HideManager::HideManager() : m_flags(), m_group(), m_firstList(), m_secondList(), m_objs() {}

void HideManager::clear() {
    hideGroup(false);
    if (m_flags.test(1)) {
        gf::GfGameEvent::setDisp(6, m_firstList, true);
        gf::GfGameEvent::setDisp(5, m_secondList, true);
        m_flags.reset(1);
    }
    for (Obj** it = m_objs.begin(); it != m_objs.end(); ++it) {
        Obj* obj = *it;
        obj->clear();
        delete obj;
    }
    m_objs.clear();
    m_flags.reset();
    m_group = GRP_TYPE();
}

void HideManager::hideGroup(bool hide) {
    if (hide) {
        if (m_flags.test(0)) {
            return;
        }
        for (int i = 0; i < 18; i++) {
            if ((1 << i) & m_group) {
                gf::GfGameEvent::setDisp(s_tbl[i].m_disp, false);
                if (i == 8) {
                    gf::GfFieldWeather::setDispWeather(false);
                    ml::ScnRenderDrSysParmAcc acc(mm::mtl::PtrSingleton<Manager>::sys()->m_scn->m_renderDrSys, 0);
                    acc.setRainDrop(false);
                    gf::GfGameEvent::setDisp(gf::EVTDISP(20), false);
                    gf::GfGameEvent::setDisp(gf::EVTDISP(21), false);
                }
            }
        }
        m_flags.set(0);
    } else {
        if (!m_flags.test(0)) {
            return;
        }
        for (int i = 0; i < 18; i++) {
            gf::GfGameEvent::setDisp(s_tbl[i].m_disp, true);
            if (i == 8) {
                gf::GfFieldWeather::setDispWeather(true);
                ml::ScnRenderDrSysParmAcc acc(mm::mtl::PtrSingleton<Manager>::sys()->m_scn->m_renderDrSys, 0);
                acc.setRainDrop(true);
                gf::GfGameEvent::setDisp(gf::EVTDISP(20), true);
                gf::GfGameEvent::setDisp(gf::EVTDISP(21), true);
                for (unsigned long j = 0; j < m_objs.size(); j++) {
                    if (m_objs[j]->m_type == 4 || m_objs[j]->m_type == 5) {
                        m_objs[j]->exec(m_objs[j]->m_hide);
                    }
                }
            }
        }
        m_flags.reset(0);
    }
}

void HideManager::defineList(mm::mtl::FixedVector<unsigned int, 256> first,
                             mm::mtl::FixedVector<unsigned int, 256> second) {
    m_firstList.clear();
    for (unsigned long i = 0; i < first.size(); i++) {
        m_firstList.push_back(first[i]);
    }
    m_secondList.clear();
    for (unsigned long i = 0; i < second.size(); i++) {
        m_secondList.push_back(second[i]);
    }
}

// 1.0.0's HideManager::searchObj
inline HideManager::Obj* HideManager::searchObj(OBJ_TYPE type, unsigned int id) {
    for (unsigned long i = 0; i < m_objs.size(); i++) {
        if (m_objs[i]->m_type == type && m_objs[i]->m_id == id) {
            return m_objs[i];
        }
    }
    return nullptr;
}

void HideManager::hideObj(OBJ_TYPE type, unsigned int id, bool hide) {
    Obj* obj = searchObj(type, id);
    if (obj == nullptr) {
        obj = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) Obj(type, id);
        m_objs.push_back(obj);
    }
    obj->exec(hide);
}

// 1.0.0's HideManager::hideList
inline void HideManager::hideList(bool hide) {
    if (hide) {
        if (m_flags.test(1)) {
            return;
        }
        gf::GfGameEvent::setDisp(6, m_firstList, false);
        gf::GfGameEvent::setDisp(5, m_secondList, false);
        m_flags.set(1);
    } else {
        if (!m_flags.test(1)) {
            return;
        }
        gf::GfGameEvent::setDisp(6, m_firstList, true);
        gf::GfGameEvent::setDisp(5, m_secondList, true);
        m_flags.reset(1);
    }
}

// 1.0.0's HideManager::resetHideObj
inline void HideManager::resetHideObj() {
    for (Obj** it = m_objs.begin(); it != m_objs.end(); ++it) {
        Obj* obj = *it;
        obj->clear();
        delete obj;
    }
    m_objs.clear();
}

void HideManager::OnEventProc(MSG_TYPE msg) {
    switch (msg) {
    case 4:
    case 12:
        clear();
        break;
    case 10:
        hideGroup(false);
        hideList(false);
        resetHideObj();
        break;
    }
}


}  // namespace event

#include "classes/event/LodManager.h"

namespace event {

LodManager::LodManager() {}

// 1.0.0's LodManager::searchObj
inline LodManager::Obj* LodManager::searchObj(unsigned int id) {
    for (unsigned long i = 0; i < m_objs.size(); i++) {
        if (m_objs[i]->m_id == id) {
            return m_objs[i];
        }
    }
    return nullptr;
}

void LodManager::playAnm(unsigned int id, bool reverse, bool skip) {
    Obj* obj = searchObj(id);
    if (obj == nullptr) {
        obj = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) Obj(id);
        m_objs.push_back(obj);
    }
    obj->exec(reverse, skip);
}

void LodManager::setSwitch(unsigned int id, unsigned int value) {
    Obj* obj = searchObj(id);
    if (obj == nullptr) {
        obj = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) Obj(id);
        m_objs.push_back(obj);
    }
    gf::GfGameEvent::setMapLodSwitch(obj->m_id, value);
    obj->m_flags |= 2;
}

// 1.0.0's LodManager::clear
inline void LodManager::clear() {
    for (Obj** it = m_objs.begin(); it != m_objs.end(); ++it) {
        Obj* obj = *it;
        obj->clear();
        delete obj;
    }
    m_objs.clear();
}

// 1.0.0's LodManager::resetPlayAnm
inline void LodManager::resetPlayAnm() {
    for (Obj** it = m_objs.begin(); it != m_objs.end(); ++it) {
        Obj* obj = *it;
        obj->clear();
        delete obj;
    }
    m_objs.clear();
}

void LodManager::OnEventProc(MSG_TYPE msg) {
    switch (msg) {
    case 4:
        clear();
        break;
    case 10:
        resetPlayAnm();
        break;
    case 12:
        clear();
        break;
    }
}

DebugManager::DebugManager() : m_flags(0), pad_224(0), m_reserved268(false) {}

// out of line: Singleton<DebugManager>::getPtr registers it with __cxa_atexit (D2 0x7100149758, a bare ret)

MovieManager::MovieManager() : m_flags(0), pad_118(false), pad_220(-1) {}

// out of line: Singleton<MovieManager>::getPtr registers it with __cxa_atexit (D2 0x710014B038, a bare ret)

TodoManager::TodoManager() : m_state(0), m_dispFlags(0), m_runCount(0) {}

TodoManager::~TodoManager() {
    clear();
}

// "<frame> <command name> <parameters>"
void TodoItem::createString(mm::mtl::FixStr<256>& str) {
    mm::mtl::FixStr<256> text;
    text.format("%d", static_cast<int>(pad_8));
    str += text.m_str;
    str += " ";
    str += m_todo->cmdName();
    str += " ";
    m_param.createString(text);
    str += text.m_str;
}

// makes the command, queues it with a copy of the parameters and runs the next queued one (m_runCount counts them)
// the last 16 items' texts in a panel at the screen's right edge (the ones not run yet greyed), then the texts
// are dropped
void TodoManager::render() {
    if (!(m_dispFlags & 1)) {
        return;
    }
    int width = ml::DevGraph::getRootWidth();
    fw::debug::drawSquare2D(mm::Rect<int>(width - 350, 200, 330, 265), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<int>(width - 350, 200, 330, 265), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(width - 345, 205, "TODO");
    unsigned long i = m_texts.size() > 16 ? m_texts.size() - 16 : 0;
    int y = 220;
    for (; i < m_texts.size(); i++) {
        if (static_cast<unsigned long>(m_runCount) <= i) {
            fw::debug::drawFontColor(mm::Col4(0.5f, 0.5f, 0.5f, 1.0f));
        }
        fw::debug::drawFont(width - 330, y, m_texts[i].m_str);
        y += 15;
    }
    m_texts.clear();
}

void TodoManager::add(ITodo* (*exec)(), const Param& param) {
    float frame = FrameManager::getPtr()->getFrame();
    updateAdd();
    m_items.push_back(TodoItem(frame, exec, exec(), param));
    long next = m_runCount;
    m_items[next].m_todo->doit(m_items[next].m_param);
    m_runCount++;
}

// 1.0.0's SeqManager::login
inline void SeqManager::login() {
    pad_2860 = 1;
    ml::DevSetting::setAutoSleepExtended(static_cast<ml::SleepExtendType>(1));
    m_flags &= ~8;
}

// 1.0.0's SeqManager::logout
inline void SeqManager::logout() {
    ml::DevSetting::setAutoSleepExtended(static_cast<ml::SleepExtendType>(0));
    ml::ScnRenderDrSysParmAcc acc(Manager::get()->m_scn->m_renderDrSys, 0);
    if (acc.isGlassBr()) {
        acc.setGlassBr(false, 0);
    }
    acc.fn_71007B2E20(0.0f);
}

// 1.0.0's SeqManager::clear
inline void SeqManager::clear() {
    m_flags = 0;
    m_seqName = "";
    m_cmdQueue.clear();
}

// the key function: emits SeqManager's table (its destructor is inline)
SeqManager::SeqManager()
    : m_flags(0), m_dispFlags(0) {}

// queued by SeqManager::init, setupScene, startScene, end and play (not written yet)
template void CmdQueue<32, 0>::push_back(ICmd* cmd, const CmdParam& param);

bool SeqManager::checkSkipClear(const SeqInfo& info) {
    bool theater = gf::GfManager::isExecModeThater();
    int skip = info.pad_e8;
    if (theater) {
        return info.pad_ec == 0 && skip == 0;
    }
    unsigned char* fp = Bdat::getFP("EVT_listBf");
    if (Bdat::getIdTop(fp) <= info.pad_48 && info.pad_48 < Bdat::getIdTop(fp) + Bdat::getIdCount(fp)) {
        return info.pad_e4 == 0 && skip == 0;
    }
    bool noSkip = skip == 0;
    bool other = strcmp(info.pad_4.m_str, "qst202609") != 0;
    return noSkip && other;
}

void SeqManager::render() {
    // the event kinds m_info.pad_54 indexes ("NONE", "TEV", "FEV", "SEV", "CS ", "MOV"); the name is not the original's
    // (lbl_7100B3E280)
    static const char* s_evtTypeNames[] = {"NONE", "TEV", "FEV", "SEV", "CS ", "MOV"};
    if ((m_dispFlags & 1) && !m_cmdQueue.empty()) {
        int x = ml::DevGraph::getRootWidth();
        fw::debug::drawSquare2D(mm::Rect<int>(x - 180, 30, 170, 55), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
        fw::debug::drawLineSquare2D(mm::Rect<int>(x - 180, 30, 170, 55), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFont(x - 175, 35, "EVENT");
        fw::debug::drawFont(x - 170, 50, "phase:");
        fw::debug::drawFont(x - 120, 50, m_seqName.m_str);
        float frame = FrameManager::getPtr()->getFrame();
        fw::debug::drawFont(x - 170, 65, "frame:");
        fw::debug::drawFont(x - 120, 65, "%.2f", frame);
        int y = ml::DevGraph::getRootHeight();
        fw::debug::drawSquare2D(mm::Rect<int>(25, y - 90, 200, 25), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
        fw::debug::drawLineSquare2D(mm::Rect<int>(25, y - 90, 200, 25), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFont(30, y - 85, s_evtTypeNames[m_info.pad_54]);
        fw::debug::drawFont(75, y - 85, FrameManager::getPtr()->pad_d0.m_str);
    }
}

void SeqManager::play(const char* name) {
    m_seqName = "";
    m_cmdQueue.clear();
    CmdParam param;
    param.val(0).setUserdata(this);
    param.val(1).setStr(mm::mtl::Singleton<MemoryManager>::getPtr()->createTxtbuf(name));
    m_cmdQueue.push_back(&m_playStart, param);
}

void SeqManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 1:
        login();
        break;
    case 2:
        logout();
        clear();
        break;
    case 4:
        init();
        break;
    case 5:
        setupScene();
        break;
    case 6:
        m_startLoading.pad_8 = 1;
        break;
    case 7:
        startScene();
        break;
    case 9:
        m_exec.pad_8 = 1;
        break;
    case 11:
        end();
        break;
    case 12:
        m_endWait.m_ready = true;
        break;
    case 15:
        m_cmdQueue.update();
        break;
    case 17:
        render();
        break;
    default:
        break;
    }
}

// the fixed target axes 4 and 5 are the radian ones; any other id names an object (looked up, never radian)
DataManager::DataManager() : m_flags(0), m_sceneName("default"), m_current(0) {}

inline void DataManager::clear() {
    for (unsigned long i = 0; i < m_scenes.size(); i++) {
        if (m_scenes[i]) {
            delete m_scenes[i];
            m_scenes[i] = nullptr;
        }
    }
    m_scenes.clear();
    m_sceneName = "default";
    m_currentName = "";
    m_current = nullptr;
}

DataManager::~DataManager() {
    clear();
}

inline void DataManager::resetOffset() {
    m_flags = 0;
    m_ofsMat = mm::Mat44::identity;
    m_ofsRot = mm::Vec3::zero;
}

void DataManager::login() {
    resetOffset();
    if (gf::GfGameManager::isGameTypeIra()) {
        Manager* manager = mm::mtl::PtrSingleton<Manager>::sys();
        mm::Vec3 pos = manager->m_playPos;
        float rotY = manager->pad_2b0;
        if (!pos.isEqual(mm::Vec3::zero) || rotY != 0.0f) {
            m_ofsMat.setRotY(rotY);
            m_ofsMat.setTransRow(pos);
            m_ofsRot = mm::Vec3(0.0f, rotY, 0.0f);
            m_flags |= 1;
        }
    }
}

DataManager::OfsInfo::OfsInfo(const char* name)
    : m_name(name), pad_50(mm::Mat44::identity), pad_90(mm::Mat44::identity), m_srcMat(mm::Mat44::identity),
      m_srcRot(mm::Vec3::zero), m_desMat(mm::Mat44::identity), m_desRot(mm::Vec3::zero) {}

inline DataManager::OfsInfo* DataManager::createScene(const char* name) {
    OfsInfo* info = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) OfsInfo(name);
    m_scenes.push_back(info);
    return info;
}

void DataManager::updateCurrent() {
    if (strcmp(m_sceneName.m_str, m_currentName.m_str) == 0) {
        return;
    }
    m_current = searchScene(m_sceneName.m_str);
    // Switch 2 copies the name on each path (the found path's copy is a tail call)
    if (m_current) {
        m_currentName = m_sceneName;
        return;
    }
    m_current = createScene(m_sceneName.m_str);
    if (!m_current) {
        return;
    }
    if (m_flags & 1) {
        m_current->m_srcMat = m_ofsMat;
        m_current->m_srcRot.y = m_ofsRot.y;
        m_current->m_desMat = m_ofsMat;
        m_current->m_desRot.y = m_ofsRot.y;
    }
    m_currentName = m_sceneName;
}

inline void DataManager::setupScene() {
    m_sceneName = mm::mtl::PtrSingleton<Manager>::sys()->m_sceneName.m_str;
    updateCurrent();
}

inline void DataManager::startScene() {
    m_sceneName = mm::mtl::PtrSingleton<Manager>::sys()->m_sceneName.m_str;
    updateCurrent();
}

void DataManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 1:
        login();
        break;
    case 2:
        resetOffset();
        break;
    case 4:
        clear();
        break;
    case 5:
        setupScene();
        break;
    case 7:
        startScene();
        break;
    case 12:
        clear();
        break;
    default:
        break;
    }
}


MemoryManager::MemoryManager()
    : m_flags(0), m_reserved14(0), m_sizeType(0), m_static(), m_handle(), m_res(), m_motstm(), m_sizes(), m_txtbufs(),
      m_reserved1048(0), m_reserved1050(0), m_frame(0) {}

}  // namespace event

#include "classes/event/AlphaManager.h"

namespace event {



}  // namespace event
#include "classes/event/BouManager.h"
#include "classes/event/CpuManager.h"
#include "classes/event/Manager.h"
#include "classes/event/EnvManager.h"
#include "classes/gf/GfFieldGimmick.h"
#include "effect/SendParam.h"
#include "classes/event/SelectManager.h"
#include "classes/event/RandManager.h"
#include "classes/ml/Scn.h"
#include "classes/ml/WinView.h"

namespace event {

// 1.0.0's BouManager::clear: detaches from the view first when attached
BouRect::BouRect() : mm::Rect<int>(mm::Rect<int>::zero()) {}

BouManager::BouManager() : m_flags(), m_debugFlags() {}

inline void BouManager::clear() {
    endActive();
    if (m_flags.test(1)) {
        mm::mtl::PtrSingleton<Manager>::sys()->m_scn->getView(-1)->detachWorkEvent(this);
        m_flags.set(1, false);
    }
    m_actives.clear();
    m_callbacks.clear();
    m_flags.reset();
}

void BouManager::render() {
    if (!m_flags.test(0) || !m_debugFlags.test(0)) {
        return;
    }
    if (m_flags.test(2)) {
        fw::debug::drawSquare2D(mm::Rect<int>(m_rect), mm::Col4(0.25f, 0.25f, 1.0f, 0.25f));
        fw::debug::drawLineSquare2D(mm::Rect<int>(m_rect), mm::Col4(0.25f, 0.25f, 1.0f, 1.0f));
    }
    for (IBouCallback** it = m_actives.begin(); it != m_actives.end(); ++it) {
        (*it)->OnBouRender(IBouCallback::RenderParam{mm::Col4(1.0f, 1.0f, 0.8f, 0.5f)});
    }
}

// asks every callback whether it lies in the drag rectangle: those that newly do join the active list, those
// that no longer do leave it
void BouManager::updateActive(const mm::Pnt<int>& pos) {
    m_rect.w = pos.x - m_rect.x;
    m_rect.h = pos.y - m_rect.y;
    for (unsigned int i = 0; i != m_callbacks.size(); i++) {
        IBouCallback* callback = m_callbacks[i];
        int index = -1;
        for (unsigned long j = 0; j < m_actives.size(); j++) {
            if (*m_actives.at(j) == callback) {
                index = j;
                break;
            }
        }
        if (index >= 0) {
            if (!callback->OnBouRectSelect(IBouCallback::SelectParam{&m_rect})) {
                for (IBouCallback** it = m_actives.begin(); it != m_actives.end(); ++it) {
                    if (*it == callback) {
                        m_actives.erase(it);
                        break;
                    }
                }
            }
        } else if (callback->OnBouRectSelect(IBouCallback::SelectParam{&m_rect})) {
            m_actives.push_back(callback);
        }
    }
}

bool BouManager::OnMouseMove(ml::EventView* view) {
    if (!m_flags.test(0)) {
        return false;
    }
    if (m_debugFlags.test(0) && m_flags.test(2) && !m_flags.test(3)) {
        m_rect.w = view->m_pos.x - m_rect.x;
        m_rect.h = view->m_pos.y - m_rect.y;
        updateActive(view->m_pos);
    }
    return false;
}

bool BouManager::OnMouseButtonUp(ml::EventView*) {
    if (!m_flags.test(0)) {
        return false;
    }
    if (m_debugFlags.test(0) && m_flags.test(2) && !m_flags.test(3)) {
        m_flags.set(2, false);
    }
    return false;
}

bool BouManager::OnKeyDown(ml::EventView*) {
    if (m_flags.test(0) && m_debugFlags.test(0)) {
        m_flags.set(3, true);
    }
    return false;
}

bool BouManager::OnKeyUp(ml::EventView*) {
    if (m_flags.test(0) && m_debugFlags.test(0)) {
        m_flags.set(3, false);
    }
    return false;
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void BouManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 16:
        render();
        break;
    case 12:
        clear();
        break;
    }
}

}  // namespace event

#include "classes/event/ManiManager.h"
#include "classes/ml/ScnDebug.h"
#include "classes/event/IManiCallback.h"

namespace event {

// 1.0.0's ManiManager::clearManipulate: drops the targets and the manipulator
inline void ManiManager::clearManipulate() {
    m_items.clear();
    m_type = static_cast<MANI_TYPE>(1);
    mm::mtl::PtrSingleton<Manager>::sys()->m_scn->m_debug->clrManipulator();
    m_flags.set(2, false);
}

// each target draws itself, then the key help: the current manipulator kind's key in red
ManiManager::ManiManager()
    : m_flags(), m_debugFlags(), m_type(static_cast<MANI_TYPE>(1)),
      m_mats{mm::Mat44::identity, mm::Mat44::identity, mm::Mat44::identity, mm::Mat44::identity, mm::Mat44::identity} {}

void ManiManager::render() {
    if (!m_flags.test(0) || !m_debugFlags.test(0)) {
        return;
    }
    for (Item* it = m_items.begin(); it != m_items.end(); ++it) {
        IManiCallback::RenderParam param;
        param.m_color = mm::Col4(0.8f, 1.0f, 0.8f, 0.5f);
        it->m_callback->OnManiRender(param);
    }
    if (m_items.empty()) {
        return;
    }
    int width = ml::DevGraph::getRootWidth();
    fw::debug::drawSquare2D(mm::Rect<int>(width - 160, 145, 150, 25), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<int>(width - 160, 145, 150, 25), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    int x1 = width - 155;
    if (m_type == 1) {
        fw::debug::drawFontColor(mm::Col4(1.0f, 0.5f, 0.5f, 1.0f));
    } else {
        fw::debug::drawFontColor(mm::Col4(0.8f, 0.8f, 0.8f, 1.0f));
    }
    fw::debug::drawFont(x1, 150, "W:Pos");
    int x2 = width - 110;
    if (m_type == 2) {
        fw::debug::drawFontColor(mm::Col4(1.0f, 0.5f, 0.5f, 1.0f));
    } else {
        fw::debug::drawFontColor(mm::Col4(0.8f, 0.8f, 0.8f, 1.0f));
    }
    fw::debug::drawFont(x2, 150, "E:Rot");
    int x3 = width - 65;
    if (m_type == 3) {
        fw::debug::drawFontColor(mm::Col4(1.0f, 0.5f, 0.5f, 1.0f));
    } else {
        fw::debug::drawFontColor(mm::Col4(0.8f, 0.8f, 0.8f, 1.0f));
    }
    fw::debug::drawFont(x3, 150, "R:Tar");
}

void ManiManager::removeManipulate(IManiCallback* callback) {
    if (!m_flags.test(0) || !m_debugFlags.test(0)) {
        return;
    }
    bool found = false;
    for (unsigned int i = 0; i < m_items.size(); i++) {
        if (m_items.at(i)->m_callback == callback) {
            found = true;
            break;
        }
    }
    if (!found) {
        return;
    }
    for (Item* it = m_items.begin(); it != m_items.end(); ++it) {
        if (it->m_callback == callback) {
            m_items.erase(it);
            break;
        }
    }
    if (m_items.empty()) {
        clearManipulate();
    }
}

// type 0 drops the targets; 1..3 re-add every target with the new manipulator kind
void ManiManager::changeManipulate(MANI_TYPE type) {
    switch (type) {
    case 0:
        clearManipulate();
        break;
    case 1: {
        mm::mtl::FixedVector<Item, 512> items(m_items);
        clearManipulate();
        for (unsigned int i = 0; i < items.size(); i++) {
            addManipulate(items[i].m_callback, static_cast<MANI_TYPE>(1));
        }
        break;
    }
    case 2: {
        mm::mtl::FixedVector<Item, 512> items(m_items);
        clearManipulate();
        for (unsigned int i = 0; i < items.size(); i++) {
            addManipulate(items[i].m_callback, static_cast<MANI_TYPE>(2));
        }
        break;
    }
    case 3: {
        mm::mtl::FixedVector<Item, 512> items(m_items);
        clearManipulate();
        for (unsigned int i = 0; i < items.size(); i++) {
            addManipulate(items[i].m_callback, static_cast<MANI_TYPE>(3));
        }
        break;
    }
    }
}

bool ManiManager::OnMouseButtonDown(ml::EventView*) { return false; }


// the transfer's cloud sea 1 turns EnvManager's on (type true), 0 turns it on with type false
void EnvTransfer::load() {
    if (gf::GfFieldTime* time = mm::mtl::PtrSingleton<gf::GfFieldTime>::sys()) {
        time->setTime(m_hour, m_min);
        gf::GfGameEvent::setMapWeather(m_weatherID);
        switch (m_cloudSea) {
        case 0: {
            EnvManager* env = mm::mtl::Singleton<EnvManager>::getPtr();
            if (env->m_cloudSea != 2) {
                gf::GfGameEvent::setCloudSea(true, false);
            }
            env->m_cloudSea = 2;
            break;
        }
        case 1: {
            EnvManager* env = mm::mtl::Singleton<EnvManager>::getPtr();
            if (env->m_cloudSea != 1) {
                gf::GfGameEvent::setCloudSea(true, true);
            }
            env->m_cloudSea = 1;
            break;
        }
        }
    }
}

EnvTransferEvent::EnvTransferEvent() : pad_18(0), pad_1c(0) {}

EnvTransferField::EnvTransferField() {}

EnvManager::EnvManager()
    : m_flags(0), m_debugFlags(0), m_hour(-1), m_min(-1), m_cloudSea(0), m_colorFilter(0), m_filterNum(-1),
      m_filterFarNum(-1), m_filterTime(0.0f), m_filterCount(0), m_effect(0) {}

void EnvManager::clear() {
    if (m_flags & 4) {
        gf::GfGameEvent::resetWeaType();
        m_flags &= ~4;
    }
    if (m_flags & 2) {
        ml::ScnRenderDrSysParmAcc acc(Manager::get()->m_scn->m_renderDrSys, 0);
        acc.setAutoResetScene(false);
        m_flags &= ~2;
    }
    if (m_flags & 8) {
        mm::mtl::PtrSingleton<gf::GfFieldGimmick>::sys()->m_eventFade.m_active = false;
        m_flags &= ~8;
    }
    if (m_flags & 1) {
        if (gf::GfFieldTime* time = mm::mtl::PtrSingleton<gf::GfFieldTime>::sys()) {
            time->setTimeStop(false);
        }
        m_flags &= ~1;
    }
    if (m_cloudSea) {
        gf::GfGameEvent::setCloudSea(false, false);
    }
    if (m_colorFilter) {
        gf::GfGameEvent::setColorFilter(false, -1, -1, 0.0f);
    }
    if (m_effect) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(m_effect);
    }
    if (m_flags & 0x10) {
        ml::ScnRenderDrSysParmAcc acc(Manager::get()->m_scn->m_renderDrSys, 0);
        acc.setMotBlurOverride(true);
        acc.setMotBlur(true);
        m_flags &= ~0x10;
    }
    if (m_flags & 0x20) {
        m_flags &= ~0x20;
        m_toneMap = 0.0f;
    }
    m_hour = -1;
    m_min = -1;
    m_cloudSea = 0;
    m_colorFilter = 0;
    m_filterNum = -1;
    m_filterFarNum = -1;
    m_filterTime = 0.0f;
    m_filterCount = 0;
    m_effect = 0;
}

void EnvManager::update() {
    if (m_colorFilter == 2) {
        if ((int)m_filterTime <= m_filterCount++) {
            gf::GfGameEvent::setColorFilter(false, -1, -1, 0.0f);
            m_colorFilter = 0;
            m_filterTime = 0.0f;
            if (m_effect) {
                mm::mtl::PtrSingleton<fw::EffectManager>::sys()->dead(m_effect);
            }
            m_effect = 0;
        }
    }
    if (m_flags & 0x10) {
        ml::ScnRenderDrSysParmAcc acc(Manager::get()->m_scn->m_renderDrSys, 0);
        acc.setMotBlurOverride(true);
        acc.setMotBlur(false);
    }
    if (m_flags & 0x20) {
        ml::ScnRenderDrSysParmAcc acc(Manager::get()->m_scn->m_renderDrSys, 0);
        acc.setOverrideToneMap(m_toneMap);
    }
}

void EnvManager::render() {
    if (!(m_debugFlags & 1)) {
        return;
    }
    gf::GfFieldTime* time = mm::mtl::PtrSingleton<gf::GfFieldTime>::sys();
    if (time == nullptr) {
        return;
    }
    int x = ml::DevGraph::getRootWidth() - 150;
    fw::debug::drawSquare2D(mm::Rect<int>(x, 160, 140, 70), mm::Col4(0.0f, 0.0f, 0.0f, 0.25f));
    fw::debug::drawLineSquare2D(mm::Rect<int>(x, 160, 140, 70), mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
    fw::debug::drawFont(x + 5, 165, "ENV");
    int lx = x + 10;
    unsigned int hour, min;
    time->getTime(hour, min);
    fw::debug::drawFont(lx, 180, "clock:");
    fw::debug::drawFont(lx + 80, 180, "%02d:%02d", hour, min);
    int weather = gf::GfFieldWeather::getCurrentMapWeatherID(false);
    fw::debug::drawFont(lx, 195, "weather:");
    fw::debug::drawFont(lx + 80, 195, "%d", weather);
    int sea = gf::GfFieldWeather::getCurrentCloudSea();
    fw::debug::drawFont(lx, 210, "sea:");
    fw::debug::drawFont(lx + 80, 210, "%d", sea);
}

// the clock is "HHMM": the digits a shorter string lacks count as 0, the hour wraps at 24 and the minute at 60
void EnvManager::setClock(const char* clock) {
    size_t len = strlen(clock);
    int min1 = 0;
    int min10 = 0;
    int hour10 = 0;
    int hour1 = 0;
    if (len > 0) {
        hour10 = (clock[0] - '0') * 10;
        if (len > 1) {
            hour1 = clock[1] - '0';
            if (len > 2) {
                min10 = (clock[2] - '0') * 10;
                if (len > 3) {
                    min1 = clock[3] - '0';
                }
            }
        }
    }
    int hour = hour10 + hour1;
    int min = min10 + min1;
    while (hour >= 24) {
        hour -= 24;
    }
    while (min >= 60) {
        min -= 60;
    }
    if (m_hour != hour || m_min != min) {
        if (gf::GfFieldTime* time = mm::mtl::PtrSingleton<gf::GfFieldTime>::sys()) {
            time->setTime(hour, min);
        }
        m_hour = hour;
        m_min = min;
    }
}

void EnvManager::setColorFilter(COLORFILTER_TYPE type, int no, int frame, float rate) {
    switch (type) {
    case 0:
        if (m_colorFilter != 0) {
            gf::GfGameEvent::setColorFilter(false, -1, -1, rate / 30.0f);
            m_colorFilter = 0;
            m_filterTime = rate;
            if (m_effect) {
                mm::mtl::PtrSingleton<fw::EffectManager>::sys()->dead(m_effect);
            }
            m_effect = 0;
        }
        break;
    case 1:
        if (m_colorFilter == 1 && m_filterNum == no && m_filterFarNum == frame && m_filterTime == rate) {
            break;
        }
        gf::GfGameEvent::setColorFilter(true, no, frame, rate / 30.0f);
        m_colorFilter = 1;
        m_filterNum = no;
        m_filterFarNum = frame;
        m_filterTime = rate;
        playVignette(no, frame);
        break;
    case 2:
        if (m_colorFilter == 1) {
            gf::GfGameEvent::setColorFilter(true, -1, -1, rate / 30.0f);
            m_colorFilter = 2;
            m_filterTime = rate;
            m_filterCount = 0;
            if (m_effect) {
                mm::mtl::PtrSingleton<fw::EffectManager>::sys()->dead(m_effect);
            }
            m_effect = 0;
        }
        m_filterTime = rate;
        break;
    }
}

void EnvManager::playVignette(int num, int farNum) {
    if (m_effect) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->dead(m_effect);
    }
    m_effect = 0;
    if (num == 5000 || farNum == 5000) {
        m_effect = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->create("cmn_205_000", nullptr, true);
    } else if (num == 5001 || farNum == 5001) {
        m_effect = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->create("cmn_205_001", nullptr, true);
    } else {
        return;
    }
    if (m_effect) {
        // the matrix, scale, colour, first range and first flag set again, as GfGameScene's vignette does: the
        // original stores them after the matrix copy
        effect::SendParam param;
        param.m_mtx = mm::Mat44::identity;
        param.m_scale.x = 1.0f;
        param.m_scale.y = 1.0f;
        param.m_scale.z = 1.0f;
        param.m_color[0] = 1.0f;
        param.m_color[1] = 1.0f;
        param.m_color[2] = 1.0f;
        param.m_color[3] = 1.0f;
        param.m_rangeA = 1.0f;
        param.m_valueA = 0.0f;
        param.m_flagA = false;
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setViewnum(m_effect, 0);
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setParam(m_effect, &param);
    }
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void EnvManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 1:
        login();
        break;
    case 4:
    case 12:
        clear();
        break;
    case 14:
        update();
        break;
    case 17:
        render();
        break;
    }
}

CamEvaPlayer::CamEvaPlayer() : m_cam(nullptr), m_rcha(nullptr), m_frame(0.0f), m_nearFarId(0), m_pos(mm::Vec3::zero) {}

CamEvaPlayer::~CamEvaPlayer() {
    if (m_rcha) {
        m_rcha->clear();
        if (m_rcha) {
            delete m_rcha;
            m_rcha = nullptr;
        }
    }
    m_cam = nullptr;
}

void CamEvaPlayer::play(CamBase* cam, void* data, const mm::Vec3& pos) {
    stop();
    RchaCam* rcha = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) RchaCam();
    m_cam = cam;
    m_rcha = rcha;
    m_rcha->setup(mtl::ALLOC_HANDLE(), data);
    m_frame = 0.0f;
    m_pos = pos;
    m_nearFarId = 0;
}

CamEvaPlayerEff::~CamEvaPlayerEff() {
    if (m_rcha) {
        m_rcha->clear();
        if (m_rcha) {
            delete m_rcha;
            m_rcha = nullptr;
        }
    }
}

CamEvaPlayerEff::CamEvaPlayerEff() : m_rcha(nullptr), m_frame(0.0f) {}

void CamEvaPlayerEff::play(void* data) {
    stop();
    m_rcha = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) RchaCamEff();
    m_rcha->setup(mtl::ALLOC_HANDLE(), data);
    m_frame = 0.0f;
}

void DofManager::play(int type, float p0, float p1, float p2, float p3, float p4, float p5, int frame, bool flag,
                      const char* name) {
    m_flags |= 3;
    m_type = type;
    m_dist = p0;
    m_curDist = p0;
    m_range = p1;
    m_autoFocus = false;
    m_pixelRatio = p2;
    m_lens = p3;
    m_strength = p4;
    m_blend = p5;
    m_pixelLv = frame;
    m_hlvMode = flag;
    m_name = name;
}

void DofManager::stop() {
    unsigned char* fp = Bdat::getFP("EVT_dof");
    m_flags = 0;
    m_type = 1;
    Bdat::uVal val;
    val.ulong = Bdat::getValCheck(fp, "dist", Bdat::getIdTop(fp), 8);
    m_dist = val.real;
    val.ulong = Bdat::getValCheck(fp, "dist", Bdat::getIdTop(fp), 8);
    m_curDist = val.real;
    val.ulong = Bdat::getValCheck(fp, "range", Bdat::getIdTop(fp), 8);
    m_range = val.real;
    m_autoFocus = false;
    m_focusNum = 0;
    m_focusMin = 0.1f;
    val.ulong = Bdat::getValCheck(fp, "pixel", Bdat::getIdTop(fp), 8);
    m_pixelRatio = val.real;
    val.ulong = Bdat::getValCheck(fp, "lens", Bdat::getIdTop(fp), 8);
    m_lens = val.real;
    val.ulong = Bdat::getValCheck(fp, "strength", Bdat::getIdTop(fp), 8);
    m_strength = val.real;
    val.ulong = Bdat::getValCheck(fp, "blend", Bdat::getIdTop(fp), 8);
    m_blend = val.real;
    m_pixelLv = (short)Bdat::getValCheck(fp, "pixelLv", Bdat::getIdTop(fp), 5);
    m_hlvMode = (short)Bdat::getValCheck(fp, "hlv", Bdat::getIdTop(fp), 5) > 0;
    m_name = "";
    if (Manager::get()->m_scn != nullptr) {
        ml::ScnRenderDrSysParmAcc acc(Manager::get()->m_scn->m_renderDrSys, 0);
        acc.setDOF(false);
        acc.setDOFOverride(true);
        acc.setDoFDistance(m_curDist);
        acc.setDoFRange(m_range);
        acc.setDOFAutoFocus(m_autoFocus);
        acc.setDOFFocusNum(m_focusNum);
        acc.setDOFFocusMin(m_focusMin);
        acc.setDoFPixlRatio(m_pixelRatio);
        acc.setDoFLens(m_lens);
        acc.setDoFStrength(m_strength);
        acc.setDoFBlend(m_blend);
        acc.setDofPixlLv(m_pixelLv);
        acc.setDofHLvMode(m_hlvMode);
    }
}

SelectWindow::SelectWindow() : pad_8(0), pad_c(0), m_context(nullptr) {}

void SelectWindow::update() {
    gf::GfMenuCallContext::GfMenuResult result;
    if ((pad_8 & 1) && m_context->popResult(result) && result.m_id == 2) {
        if (m_context != nullptr) {
            gf::GfMenuObjBalloon::close(m_context, true);
            if (m_context != nullptr) {
                m_context->release();
                m_context = nullptr;
            }
        }
        pad_c = result.m_value + 1;
        pad_8 = 0;
    }
}

SelectManager::SelectManager() : pad_10(0), pad_14(0), pad_38(0), m_result(0) {}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void SelectManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
        clear();
        break;
    case 12:
        clear();
        break;
    case 14:
        update();
        break;
    }
}

RandPlayer::RandPlayer() : m_flags(0) {}

RandManager::RandManager() : m_flags(0) {}

bool RandManager::play(int no) {
    if (mm::mtl::Singleton<DebugManager>::getPtr()->testFlag(8)) {
        return true;
    }
    if (!(m_flags & 1)) {
        int id = RandCalc::calc(no);
        if (id <= 0) {
            return true;
        }
        m_player.play(id, m_flags & 2);
        m_flags |= 1;
    }
    if (m_player.isPlaying()) {
        mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(10), true);
        return false;
    }
    mm::mtl::Singleton<FrameManager>::getPtr()->pause(static_cast<FrameManager::PAUSE_TYPE>(10), false);
    clear();
    return true;
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void RandManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
        clear();
        break;
    case 12:
        clear();
        break;
    case 14:
        update();
        break;
    }
}

void FrameManager::pause(PAUSE_TYPE type, bool enable) {
    unsigned int bit = 1 << type;
    if (((m_pauseBits & bit) != 0) == enable) {
        return;
    }
    gf::GF_PAUSE_HANDLE*& handle = m_pauseHandles[type];
    if (handle != reinterpret_cast<gf::GF_PAUSE_HANDLE*>(-1)) {
        gf::GfPause::destroyHandle(handle);
        handle = reinterpret_cast<gf::GF_PAUSE_HANDLE*>(-1);
    }
    if (enable) {
        switch (type) {
        case 1:
            handle = gf::GfPause::reqPause(0x28d);
            break;
        case 3:
            handle = gf::GfPause::reqPause(0x81);
            break;
        case 12:
        case 21:
            handle = gf::GfPause::reqPause(0x8d);
            break;
        case 19:
        case 20:
            if (m_flags & 0x10) {
                handle = gf::GfPause::reqPause(0x8d);
            }
            break;
        default:
            break;
        }
        m_pauseBits |= bit;
    } else {
        m_pauseBits &= ~bit;
    }
    mm::mtl::Singleton<CsSndManager>::getPtr()->pause((m_pauseBits & 0x3c1002) != 0);
    VoiceManager* voice = mm::mtl::Singleton<VoiceManager>::getPtr();
    bool voicePause = (m_pauseBits & 0x3c100a) != 0;
    if (voicePause) {
        voice->m_flags |= 4;
    } else {
        voice->m_flags &= ~4u;
    }
    voice->m_player.pause(voicePause);
    if (voicePause != (voice->m_oneShoter.m_flags & 1)) {
        for (unsigned int i = 0; i < voice->m_oneShoter.m_handles.size(); i++) {
            mm::mtl::PtrSingleton<fw::SoundManager>::sys()->pause(*voice->m_oneShoter.m_handles.at(i), voicePause, 0.0f);
        }
        if (voicePause) {
            voice->m_oneShoter.m_flags |= 1;
        } else {
            voice->m_oneShoter.m_flags &= ~1u;
        }
    }
    if (mm::mtl::Singleton<MovieManager>::getPtr()->m_flags & 4) {
        bool moviePause = (m_pauseBits & 0x38300a) != 0;
        gf::GfMovieManager* movie = mm::mtl::PtrSingleton<gf::GfMovieManager>::sys();
        bool paused = movie->ispause();
        if (moviePause) {
            if (!paused) {
                mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->pause();
            }
        } else if (paused) {
            mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->play();
        }
    }
    // CpuManager's pause bit 1 follows whether any type is set; leaving it moves the start on by the paused time
    CpuManager* cpu = mm::mtl::Singleton<CpuManager>::getPtr();
    bool on = m_pauseBits != 0;
    if (cpu->m_flags & 1) {
        bool paused = (cpu->m_flags & 6) != 0;
        cpu->m_flags = !on ? cpu->m_flags & ~2u : cpu->m_flags | 2;
        bool now = (cpu->m_flags & 6) != 0;
        if (paused != now) {
            float frame = cpu->calcCpuFrame();
            if (now) {
                cpu->m_pauseFrame = frame;
            } else {
                cpu->m_startFrame = fmaxf(cpu->m_startFrame + (frame - cpu->m_pauseFrame), 0.0f);
            }
        }
    }
    if (type == 1) {
        if (enable) {
            m_state.set(10);
        } else {
            m_state.set(11);
        }
    }
}

SeObj::SeObj() : m_flags(0), m_time(0.0f), m_wait(0.0f), m_fadeOutWait(0.0f), m_fadeIn(0.0f), m_fadeOut(0.0f), m_volume(0.0f), m_pan(0.0f) {}

SeObj::~SeObj() {
    if (m_handle.isValid()) {
        gf::GfSound::sys()->stopSe(m_handle, 0.0f);
        m_handle.clear();
    }
    m_pan = 0.0f;
    m_name = "";
    m_flags = 0;
}


void SeObj::play(const char* name, float wait, float fadeIn, float fadeOut, float volume) {
    mm::clampSelf(volume, 0.0f, 1.0f);
    if (!(m_flags & 1) || strcmp(m_name.m_str, name) != 0) {
        if (m_handle.isValid()) {
            gf::GfSound::sys()->stopSe(m_handle, 0.0f);
            m_handle.clear();
        }
        m_pan = 0.0f;
        m_name = "";
        m_flags = 0;
        m_handle = gf::GfSound::sys()->playSe(name, static_cast<fw::SoundCategory>(12));
        m_handle.isValid();
    }
    m_flags |= 1;
    if (wait > 0.0f) {
        m_flags |= 8;
    } else {
        m_flags &= ~8;
    }
    if (fadeIn > 0.0f) {
        m_flags |= 0x10;
    } else {
        m_flags &= ~0x10;
    }
    if (fadeOut > 0.0f && wait > 0.0f) {
        m_flags |= 0x20;
    } else {
        m_flags &= ~0x20;
    }
    m_name = name;
    m_time = 0.0f;
    m_wait = wait;
    m_fadeOutWait = wait;
    m_fadeIn = fadeIn;
    m_fadeOut = fadeOut;
    m_volume = volume;
    m_pan = 0.0f;
    gf::GfSound::sys()->setVolume(m_handle, volume, 0.0f);
}

void SeObj::changeVolume(float volume, float frame) {
    if (!m_handle.isValid()) {
        return;
    }
    float time = mm::mtl::Singleton<SkipManager>::getPtr()->isSkip() ? 0.0f : frame;
    mm::clampSelf(volume, 0.0f, 1.0f);
    if (time <= 0.0f) {
        m_volume = volume;
        m_volumeAnm.clear();
        m_flags &= ~0x40;
        gf::GfSound::sys()->setVolume(m_handle, volume, 0.0f);
    } else {
        m_volumeAnm.clear();
        m_volumeAnm.append(0.0f, m_volume, static_cast<CV_TYPE>(0));
        m_volumeAnm.append(time, volume, static_cast<CV_TYPE>(1));
        m_flags |= 0x40;
    }
}

void SeObj::pan(float pan, float frame, CV_TYPE type) {
    if (!m_handle.isValid()) {
        return;
    }
    float time = mm::mtl::Singleton<SkipManager>::getPtr()->isSkip() ? 0.0f : frame;
    if (time <= 0.0f) {
        m_pan = pan;
        m_panAnm.clear();
        m_flags = (m_flags & ~0x180) | 0x100;
        gf::GfSound::sys()->setPan(m_handle, pan, 0.0f);
    } else {
        m_panAnm.clear();
        m_panAnm.append(0.0f, m_pan, static_cast<CV_TYPE>(0));
        m_panAnm.append(time, pan, type);
        m_flags |= 0x180;
    }
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
CpuManager::CpuManager() : m_flags(0), m_frame(0.0f), m_startFrame(0.0f), m_pauseFrame(0.0f), m_cpuFrame(0.0f) {}

void CpuManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
        init();
        break;
    case 12:
        end();
        break;
    case 14:
        update();
        break;
    case 19:
        tailAlways();
        break;
    }
}

}  // namespace event
#include "classes/event/LightManager.h"
#include "classes/event/LightEvt.h"
#include "classes/event/OutsiderManager.h"
#include "classes/event/CsSndManager.h"
#include "classes/fw/SoundManager.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "classes/event/VolumeManager.h"
#include "classes/event/VolumePlayer.h"
#include "classes/event/SkipManager.h"
#include "classes/event/FrameManager.h"
#include "classes/event/RandManager.h"
#include "classes/event/RandPlayer.h"
#include "classes/ml/Scn.h"
#include "classes/ml/WinView.h"

namespace event {

// RandManager's table is emitted by OnEventProc; its D2 inlines the RandPlayer's (0x710014B070)

// 1.0.0's LightManager::clearEvtLight
inline void LightManager::clearEvtLight() {
    if (m_evtLight) {
        delete m_evtLight;
        m_evtLight = nullptr;
    }
}

// 1.0.0's LightManager::clearOffScrLight
inline void LightManager::clearOffScrLight() {
    for (int i = 0; i < 4; i++) {
        if (m_offScrLights[i]) {
            delete m_offScrLights[i];
            m_offScrLights[i] = nullptr;
        }
    }
}

// 1.0.0's LightManager::clear
inline void LightManager::clear() {
    clearEvtLight();
    clearOffScrLight();
    m_modeFlags = 0;
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void LightManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
    case 12:
        clear();
        break;
    case 16:
        render();
        break;
    case 18:
        update();
        break;
    }
}

void LightManager::update() {
    if (m_offScrLights[1] != nullptr && m_offScrLights[1]->isPlaying()) {
        mm::mtl::Singleton<CamManager>::getPtr();
    }
    if (m_offScrLights[2] != nullptr && m_offScrLights[2]->isPlaying()) {
        mm::mtl::Singleton<CamManager>::getPtr();
    }
    if (m_offScrLights[3] != nullptr && m_offScrLights[3]->isPlaying()) {
        mm::mtl::Singleton<CamManager>::getPtr();
    }
}

// 1.0.0's OutsiderField::clear
inline void OutsiderField::clear() {
    m_type = static_cast<TYPE>(1);
    m_pos = mm::Vec3::zero;
    m_size = 0.0f;
    m_hitPos = mm::Vec3::zero;
    m_hitRate = 0.0f;
}

// 1.0.0's OutsiderManager::clear
inline void OutsiderManager::clear() {
    if (m_flags & 1) {
        update(false);
    }
    m_field.clear();
    m_flags = 0;
    m_tgtType = static_cast<OBJ_TYPE>(0);
}

void OutsiderManager::updateSub(bool enable, gf::GF_OBJ_HANDLE* handle) {
    gf::GfComTransform* trans =
        gf::GfObjUtil::getObj(handle)->getComponent<gf::GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    if (!enable) {
        mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(handle, static_cast<ALPHA_ATTR>(0), 1.0f, 1.0f);
        return;
    }
    gf::GfObjAcc acc(handle);
    float alpha = acc.getAlphaEvent();
    const mm::Vec3& pos = trans->getPosition();
    if (m_field.m_type >= 1 && !(m_field.m_hitRate <= 0.0f) &&
        (m_field.m_hitPos - pos).lengthSqXZ() < m_field.m_hitRate * m_field.m_hitRate) {
        alpha = fmaxf(alpha - 0.1f, 0.0f);
    } else {
        alpha = fminf(alpha + 0.1f, 1.0f);
    }
    mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(handle, static_cast<ALPHA_ATTR>(0), alpha, 1.0f);
}

void OutsiderManager::update(bool enable) {
    if (m_field.m_type > 0) {
        if (m_tgtType & 1) {
            updateSub(enable, static_cast<gmk::GmkType>(3));
        }
        if (m_tgtType & 2) {
            updateSub(enable, static_cast<gmk::GmkType>(4));
        }
        if (m_tgtType & 4) {
            updateSub(enable, static_cast<gmk::GmkType>(0));
        }
        if (m_tgtType & 8) {
            updateSub(enable, static_cast<gmk::GmkType>(1));
        }
        if (m_tgtType & 0x10) {
            updateSub(enable, static_cast<gmk::GmkType>(7));
        }
        if (m_tgtType & 0x20) {
            updateSub(enable, static_cast<gmk::GmkType>(18));
        }
        if (m_tgtType & 0x40) {
            updateSub(enable, static_cast<gmk::GmkType>(19));
        }
    }
}

// 1.0.0's OutsiderManager::update()
inline void OutsiderManager::update() {
    if (m_flags & 1) {
        m_field.update();
        if (m_field.m_hitRate > 0.0f) {
            update(true);
        }
    }
}

void MovieManager::clear() {
    close();
    captureScreen(false);
    m_flags = 0;
}

// bit 7: the scene render is in capture mode
void MovieManager::captureScreen(bool enable) {
    if (enable) {
        if (!(m_flags & 0x80)) {
            ml::ScnRenderDrSysParmAcc acc(Manager::get()->m_scn->m_renderDrSys, 0);
            acc.setCaptureMode(true);
            m_flags |= 0x80;
        }
    } else {
        if (m_flags & 0x80) {
            ml::ScnRenderDrSysParmAcc acc(Manager::get()->m_scn->m_renderDrSys, 0);
            acc.setCaptureMode(false);
            m_flags &= ~0x80;
        }
    }
}

void MovieManager::update() {
    if ((m_flags & 0x14) == 0x14) {
        if (!mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->isplaying()) {
            stop();
        }
    }
    if (m_flags & 0x20) {
        if (pad_228-- <= 0) {
            m_flags &= ~0x20;
        }
    }
    if (m_flags & 0x40) {
        if (pad_22c-- <= 0) {
            close();
        }
    }
}

// the debug overlay: the preloading movie's file (pad_14) or the playing one's (pad_11c) and its length in frames
void MovieManager::render() {
    int x = (ml::DevGraph::getRootWidth() - 210) >> 1;
    if (m_flags & 2) {
        fw::debug::drawFontColor(mm::Col4(0.8f, 0.8f, 1.0f, 1.0f));
        fw::debug::drawFont(x + 25, 105, "MOVIE PRELOADING");
        fw::debug::drawFont(x + 150, 105, pad_118 ? "(OBJ)" : "");
        fw::debug::drawFont(x + 25, 120, mm::mtl::Singleton<Extend>::getPtr()->filename(pad_14.m_str));
    } else if (m_flags & 4) {
        fw::debug::drawFontColor(mm::Col4(1.0f, 1.0f, 1.0f, 1.0f));
        fw::debug::drawFont(x + 25, 105, "MOVIE PLAYING");
        fw::debug::drawFont(x + 150, 105, pad_118 ? "(OBJ)" : "");
        fw::debug::drawFont(x + 25, 120, mm::mtl::Singleton<Extend>::getPtr()->filename(pad_11c.m_str));
        float frame = mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->get_length() * 30.0f;
        fw::debug::drawFont(x + 190, 120, "FR:%.2f", frame);
    }
}

// "/stream/movie/mv" + the name without its "bf", "qst", "fev" and "deb" parts; bf10480100 gets "_h" or "_s" by
// StatusManager's homuri flag, and "_us" in region 1
bool MovieManager::makePath(mm::mtl::FixStr<256>& path, const char* name) {
    mm::mtl::FixStr<256> work(name);
    auto cut = [&work](const char* part, int len) {
        const char* found = strstr(work.m_str, part);
        if (found != nullptr) {
            int index = found - work.m_str;
            if (work.m_nLen > index) {
                int end = index + len;
                if (!(end < work.m_nLen)) {
                    end = work.m_nLen;
                }
                strcpy(work.m_str + index, work.m_str + end);
                work.m_nLen = strlen(work.m_str);
            }
        }
    };
    cut("bf", 2);
    cut("qst", 3);
    cut("fev", 3);
    cut("deb", 3);
    path.format("/stream/movie/mv%s", work.m_str);
    if (strcmp(name, "bf10480100") == 0) {
        if (mm::mtl::Singleton<StatusManager>::getPtr()->getHomuriFlag() == 0) {
            path += "_h";
            mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("call HOMURA movie");
        } else {
            path += "_s";
            mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("call HIKARI movie");
        }
        // SW2 picks the _us movie by the voice language; Switch 1 asked GfMenuManager::getRegion()
        if (fw::LangUtil::getVoiceType() == 1) {
            path += "_us";
        }
    }
    return true;
}

// opens the movie (1280x720 for an object movie) and sets its file, unless it is the one already preloading;
// closes everything while the scene is skipped
void MovieManager::preload(const char* name, bool obj) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkip()) {
        close();
        return;
    }
    if ((m_flags & 2) && isSame(pad_14.m_str, name) && pad_118 == obj) {
        return;
    }
    mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->stop();
    mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->close();
    if (obj) {
        mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->open(gf::getAllocator(gf::ALLOCATOR(10)), 1280, 720);
    } else {
        mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->open(gf::getAllocator(gf::ALLOCATOR(10)));
    }
    if (!mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->set_file(mm::mtl::Singleton<Extend>::getPtr()->webm(name))) {
        mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->close();
        return;
    }
    m_flags = (m_flags & ~0x43) | 3;
    pad_14 = name;
    pad_118 = obj;
}

bool MovieManager::isSame(const char* a, const char* b) {
    mm::mtl::FixStr<256> pathA;
    if (a[0] != '\0' && a[0] != '/') {
        pathA = "/";
        pathA += a;
        a = pathA.m_str;
    }
    mm::mtl::FixStr<256> pathB;
    if (b[0] != '\0' && b[0] != '/') {
        pathB = "/";
        pathB += b;
        b = pathB.m_str;
    }
    return strcmp(a, b) == 0;
}

bool MovieManager::isLoading() const {
    if (m_flags & 2) {
        if (mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->isstandby() == false) {
            return true;
        }
    }
    return false;
}

// plays the preloaded movie when it is this one, else opens and plays it; everything is cleared while the scene is
// skipped
void MovieManager::play(const char* name, bool obj, bool arg) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkip()) {
        clear();
        return;
    }
    if ((m_flags & 2) && isSame(pad_14.m_str, name) && pad_118 == obj) {
        mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->play();
        pad_11c = name;
        m_flags &= ~2;
        pad_14 = "";
        pad_118 = false;
    } else {
        mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->stop();
        mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->close();
        if (obj) {
            mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->open(gf::getAllocator(gf::ALLOCATOR(10)), 1280, 720);
        } else {
            mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->open(gf::getAllocator(gf::ALLOCATOR(10)));
        }
        if (!mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->set_file(mm::mtl::Singleton<Extend>::getPtr()->webm(name))) {
            mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->close();
            return;
        }
        mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->play();
        pad_11c = name;
    }
    m_flags |= 5;
    if (arg) {
        m_flags |= 0x10;
    } else {
        m_flags &= ~0x10;
    }
    m_flags &= ~0x60;
    // an object movie has no countdown (the original stores the flags again on this path)
    if (obj) {
        m_flags &= ~0x20;
    } else {
        pad_228 = 1;
        m_flags |= 0x28;
    }
}

void MovieManager::setScriptFlag(bool enable) {
    if (enable) {
        m_flags |= 0x100;
    } else {
        m_flags &= ~0x100;
    }
}

bool MovieManager::isLoadedAuto(const char* name, bool obj) const {
    mm::mtl::FixStr<256> path;
    makePath(path, name);
    if (m_flags & 2) {
        if (strcmp(pad_14.m_str, path.m_str) == 0 && pad_118 == obj) {
            return mm::mtl::PtrSingleton<gf::GfMovieManager>::sys()->isstandby();
        }
        return false;
    }
    return false;
}

// 1.0.0's OutsiderManager::render
inline void OutsiderManager::render() {
    if (m_dispFlags.test(0) && (m_flags & 1)) {
        m_field.draw();
    }
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void OutsiderManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
    case 10:
    case 12:
        clear();
        break;
    case 14:
        update();
        break;
    case 16:
        render();
        break;
    default:
        break;
    }
}

mm::Vec3 RandUtil::getEyePos(gf::GF_OBJ_HANDLE* handle) {
    ObjectList* scene = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
    if (scene != nullptr && scene->m_categories[0] != nullptr) {
        for (Object* obj = scene->m_categories[0]->m_child; obj != nullptr; obj = obj->m_next) {
            if (obj->m_type == 2) {
                CharaObj* chara = static_cast<ObjectChara*>(obj)->m_chara;
                if (chara->m_gfHandle == handle) {
                    return mm::Vec3(chara->m_pos.x, chara->m_pos.y + chara->m_eyeHeight, chara->m_pos.z);
                }
            }
        }
    }
    return mm::Vec3::zero;
}

Object* RandUtil::searchByID(int id) {
    {
        ObjectList* scene = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
        if (scene != nullptr && scene->m_categories[0] != nullptr) {
            for (Object* obj = scene->m_categories[0]->m_child; obj != nullptr; obj = obj->m_next) {
                if (obj->m_type == 2) {
                    gf::GfObjAcc acc(static_cast<ObjectChara*>(obj)->m_chara->m_gfHandle);
                    if (acc.getType() == 3 && acc.getBdatId() == id) {
                        return obj;
                    }
                }
            }
        }
    }
    {
        ObjectList* scene = mm::mtl::Singleton<ObjectManager>::getPtr()->m_current;
        if (scene != nullptr && scene->m_categories[0] != nullptr) {
            for (Object* obj = scene->m_categories[0]->m_child; obj != nullptr; obj = obj->m_next) {
                if (obj->m_type == 2) {
                    gf::GfObjAcc acc(static_cast<ObjectChara*>(obj)->m_chara->m_gfHandle);
                    if (acc.getType() == 4 && acc.getBdatId() == id) {
                        return obj;
                    }
                }
            }
        }
    }
    return nullptr;
}

// 1.0.0's RandCalc::listup
inline void RandCalc::listup(mm::mtl::FixedVector<int, 1024>& list) {
    unsigned char* fp = Bdat::getFP("FLD_randomTalk");
    int top = Bdat::getIdTop(fp);
    int count = Bdat::getIdCount(fp);
    list.clear();
    for (int i = 0; i != count; i++) {
        list.push_back(top + i);
    }
}

// 1.0.0's RandCalc::listupType
inline void RandCalc::listupType(mm::mtl::FixedVector<int, 1024>& out, mm::mtl::FixedVector<int, 1024>& in, int type) {
    unsigned char* fp = Bdat::getFP("FLD_randomTalk");
    out.clear();
    for (unsigned long i = 0; i < in.size(); i++) {
        int id = in[i];
        if (static_cast<signed char>(Bdat::getVal(fp, "type", id)) == type) {
            out.push_back(id);
        }
    }
}

// 1.0.0's RandCalc::listupRand
inline void RandCalc::listupRand(mm::mtl::FixedVector<int, 1024>& out, mm::mtl::FixedVector<int, 1024>& in) {
    int id = in[ml::mtRand(in.size())];
    out.clear();
    out.push_back(id);
}

int RandCalc::calc(int type) {
    mm::mtl::FixedVector<int, 1024> list;
    mm::mtl::FixedVector<int, 1024> typed;
    listup(list);
    if (list.empty()) {
        return -1;
    }
    listupType(typed, list, type);
    if (typed.empty()) {
        return -1;
    }
    listupParty(list, typed);
    if (list.empty()) {
        return -1;
    }
    listupRand(typed, list);
    return typed[0];
}

void RandCalc::listupParty(mm::mtl::FixedVector<int, 1024>& out, mm::mtl::FixedVector<int, 1024>& in) {
    unsigned char* fp = Bdat::getFP("FLD_randomTalk");
    out.clear();
    for (unsigned long i = 0; i < in.size(); i++) {
        int id = in[i];
        short talk0 = Bdat::getVal(fp, "talk0", id);
        if (talk0 > 0 && RandUtil::searchByID(talk0) == nullptr) {
            continue;
        }
        short talk1 = Bdat::getVal(fp, "talk1", id);
        if (talk1 > 0 && RandUtil::searchByID(talk1) == nullptr) {
            continue;
        }
        out.push_back(id);
    }
}

void StatusManager::setExtDispWeapon(unsigned int id, const char* name, bool disp) const {
    Object* found = RandUtil::searchByID(id);
    if (found != nullptr && found->m_type == 2) {
        static_cast<ObjectChara*>(found)->m_chara->setExtDispWeapon(name, disp);
    }
}

unsigned int StatusManager::getDriverByBladeId(unsigned int bladeId) const {
    return gf::GfDataBlade::getCreator(bladeId);
}

void VoicePlayer::preload(float time, const char* name) {
    while (static_cast<int>(m_keys.size()) >= 8) {
        m_keys.erase(m_keys.begin());
    }
    m_keys.push_back(Key(time, name));
}

void VoiceMaker::create(bool use, const char* dir, const char* name) {
    m_flags = 0;
    m_path.clear();
    if (use) {
        unsigned long len = strlen(name);
        if (len > 2 && (memcmp(name, "bf", 2) == 0 ||
                        (len > 3 && (memcmp(name, "qst", 3) == 0 || memcmp(name, "fev", 3) == 0 ||
                                     memcmp(name, "deb", 3) == 0 || (len > 6 && memcmp(name, "kizuna", 6) == 0))))) {
            m_path.format("/stream/%s/%s/%s/", dir, fw::LangUtil::getVoiceFolder(), name);
            m_flags |= 1;
        }
    }
}

const char* VoiceMaker::makePath(const char* name) {
    if (!(m_flags & 1)) {
        return nullptr;
    }
    m_voicePath = m_path.m_str;
    m_voicePath += name;
    return m_voicePath.m_str;
}

VoiceMaker::VoiceMaker() : m_flags(0) {}

VoicePlayer::VoicePlayer()
    : m_flags(0), m_nextHandle(fw::SoundManager::kNoHandle), m_nextTime(0.0f),
      m_nowHandle(fw::SoundManager::kNoHandle), m_event(nullptr) {}

VoiceOneShoter::VoiceOneShoter() : m_flags(0) {}

bool VoiceOneShoter::play(const char* name, float volume) {
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkip()) {
        return true;
    }
    bool paused = (m_flags & 1) != 0;
    fw::SoundManager::Handle handle = mm::mtl::PtrSingleton<fw::SoundManager>::sys()->playVoice(
        name, volume, false, static_cast<fw::SoundCategory>(11));
    mm::mtl::PtrSingleton<fw::SoundManager>::sys()->pause(handle, false, 0.0f);
    if (handle == fw::SoundManager::kNoHandle) {
        return false;
    }
    while (m_handles.size() >= m_handles.capacity()) {
        mm::mtl::PtrSingleton<fw::SoundManager>::sys()->stopVoice(m_handles[0], 1.0f / 3.0f);
        m_handles.erase(m_handles.begin());
    }
    if (paused) {
        mm::mtl::PtrSingleton<fw::SoundManager>::sys()->pause(handle, true, 0.0f);
    }
    m_handles.push_back(handle);
    return true;
}

void VoiceOneShoter::update() {
    if (m_handles.empty()) {
        return;
    }
    while (!m_handles.empty()) {
        if (mm::mtl::PtrSingleton<fw::SoundManager>::sys()->isPlaying(*m_handles.begin())) {
            break;
        }
        m_handles.erase(m_handles.begin());
    }
    if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkip()) {
        for (unsigned int i = 0; i < m_handles.size(); i++) {
            mm::mtl::PtrSingleton<fw::SoundManager>::sys()->pause(m_handles[i], false, 0.0f);
            mm::mtl::PtrSingleton<fw::SoundManager>::sys()->stopVoice(m_handles[i], 1.0f / 3.0f);
        }
        m_handles.clear();
        m_flags = 0;
    }
}

VoiceManager::VoiceManager() : m_flags(0), pad_14(0) {}

void VoiceManager::preloadAuto(float frame, const char* name) {
    if (m_flags & 1) {
        const char* path = m_maker.makePath(name);
        if (path != nullptr) {
            m_player.preload(frame, mm::mtl::Singleton<Extend>::getPtr()->wav(path));
        }
    }
}

void VoiceManager::preload(float frame, const char* name) {
    const char* wav = mm::mtl::Singleton<Extend>::getPtr()->wav(name);
    m_player.preload(frame, wav);
}

bool VoiceManager::playOneshot(const char* name, float volume) {
    mm::mtl::FixStr<64> path("/stream/");
    path += name;
    if (fw::LangUtil::getVoiceType() != 0) {
        path = mm::mtl::Singleton<Extend>::getPtr()->replaceString(name, "jp", fw::LangUtil::getVoiceFolder());
    }
    return m_oneShoter.play(mm::mtl::Singleton<Extend>::getPtr()->wav(path.m_str), volume);
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void VoiceManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
        m_player.clear();
        for (unsigned int i = 0; i < m_oneShoter.m_handles.size(); i++) {
            mm::mtl::PtrSingleton<fw::SoundManager>::sys()->pause(*m_oneShoter.m_handles.at(i), false, 0.0f);
            mm::mtl::PtrSingleton<fw::SoundManager>::sys()->stopVoice(m_oneShoter.m_handles[i], 1.0f / 3.0f);
        }
        m_oneShoter.m_handles.clear();
        m_oneShoter.m_flags = 0;
        m_flags = 0;
        break;
    case 7:
    case 8:
        if (m_player.m_nextHandle != fw::SoundManager::kNoHandle) {
            mm::mtl::PtrSingleton<fw::SoundManager>::sys()->stopVoice(m_player.m_nextHandle, 0.0f);
            m_player.m_nextHandle = fw::SoundManager::kNoHandle;
        }
        m_player.m_nextName = "";
        m_player.m_keys.clear();
        break;
    case 12:
        m_player.clear();
        for (unsigned int i = 0; i < m_oneShoter.m_handles.size(); i++) {
            mm::mtl::PtrSingleton<fw::SoundManager>::sys()->pause(*m_oneShoter.m_handles.at(i), false, 0.0f);
            mm::mtl::PtrSingleton<fw::SoundManager>::sys()->stopVoice(m_oneShoter.m_handles[i], 1.0f / 3.0f);
        }
        m_oneShoter.m_handles.clear();
        m_oneShoter.m_flags = 0;
        m_flags = 0;
        break;
    case 14:
        m_player.update();
        m_oneShoter.update();
        break;
    case 16:
        if (pad_14 & 1) {
            m_player.draw();
        }
        break;
    default:
        break;
    }
}

void VolumePlayer::update() {
    for (unsigned int i = 0; i < m_entries.size(); i++) {
        if (m_entries[i].m_reset) {
            gf::GfGameEvent::setCategoryVolume(static_cast<fw::SoundCategory>(m_entries[i].m_cate), m_entries[i].m_volume,
                                               m_entries[i].m_frame * (1.0f / 30.0f));
            if (m_entries[i].m_cate == 1) {
                gf::GfGameEvent::setCategoryVolume(static_cast<fw::SoundCategory>(10), m_entries[i].m_volume,
                                                   m_entries[i].m_frame * (1.0f / 30.0f));
            }
        } else {
            gf::GfGameEvent::setCategoryVolume(static_cast<fw::SoundCategory>(m_entries[i].m_cate), 1.0f,
                                               m_entries[i].m_frame * (1.0f / 30.0f));
            if (m_entries[i].m_cate == 1) {
                gf::GfGameEvent::setCategoryVolume(static_cast<fw::SoundCategory>(10), 1.0f,
                                                   m_entries[i].m_frame * (1.0f / 30.0f));
            }
        }
    }
    m_entries.clear();
}

// Switch 2 stores both words before the volumes (clear() stores the volumes between them)
VolumePlayer::VolumePlayer() {}

VolumeSkip::VolumeSkip() : pad_8(0), pad_44(0) {
    m_volumes.assign(1.0f);
}

VolumeSeamless::VolumeSeamless() : m_flags(0), m_reserved0(0), m_reserved1(0), m_reserved2(0) {
    m_volumes.assign(1.0f);
}

VolumeManager::VolumeManager() : pad_10(0), pad_14(0) {}

void VolumeManager::init() {
    m_volumes.assign(1.0f);
    m_seamless.m_flags = 0;
    m_seamless.m_reserved2 = 0;
    m_seamless.m_timer = 0.0f;
    m_seamless.m_reserved1 = 0;
    m_seamless.m_volumes.assign(1.0f);
    m_skip.clear();
    VolumePlayer* player = mm::mtl::Singleton<VolumePlayer>::getPtr();
    player->update();
    player->m_entries.clear();
}

void VolumeManager::clear() {
    m_volumes.assign(1.0f);
    for (int cate = 0; cate < 14; cate++) {
        resetCategoryVolume(static_cast<CATE>(cate), 30.0f);
    }
    m_seamless.m_flags = 0;
    m_seamless.m_reserved2 = 0;
    m_seamless.m_timer = 0.0f;
    m_seamless.m_reserved1 = 0;
    m_seamless.m_volumes.assign(1.0f);
    m_skip.clear();
    VolumePlayer* player = mm::mtl::Singleton<VolumePlayer>::getPtr();
    player->update();
    player->m_entries.clear();
}

inline void VolumeSeamless::update() {
    if (m_flags & 6) {
        if (m_timer >= 0.0f) {
            m_timer -= 1.0f;
        }
        if ((m_flags & 4) && m_timer < 0.0f) {
            m_flags &= ~4;
        }
    }
}

inline void VolumeManager::update() {
    m_seamless.update();
    mm::mtl::Singleton<VolumePlayer>::getPtr()->update();
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void VolumeManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 1:
        init();
        break;
    case 2:
        clear();
        break;
    case 14:
        update();
        break;
    case 17:
        render();
        break;
    default:
        break;
    }
}

CsSndManager::CsSndManager()
    : m_flags(0), m_reserved14(0), m_bgmHandle0(fw::SoundManager::kNoHandle),
      m_bgmHandle1(fw::SoundManager::kNoHandle), m_reserved240(0), m_bgmFrame1(0.0f) {}

inline void CsSndManager::stop0() {
    mm::mtl::PtrSingleton<fw::SoundManager>::sys()->stopBgm(m_bgmHandle0, 1.0f);
    m_bgmHandle0 = fw::SoundManager::kNoHandle;
    m_bgmName0 = "";
    m_flags &= ~1;
}

inline void CsSndManager::stop1() {
    mm::mtl::PtrSingleton<fw::SoundManager>::sys()->stopBgm(m_bgmHandle1, 1.0f);
    m_bgmHandle1 = fw::SoundManager::kNoHandle;
    m_bgmName1 = "";
    m_flags &= ~0xe;
}

inline void CsSndManager::clear() {
    if (m_flags & 1) {
        stop0();
    }
    if (m_flags & 2) {
        stop1();
    }
    m_flags = 0;
}

void CsSndManager::makePath(mm::mtl::FixStr<256>& out, const char* name) {
    out.format("/stream/cs/%s/%s", fw::LangUtil::getVoiceFolder(), name);
    if (strcmp(name, "bf09170100") != 0 && strcmp(name, "bf09370100") != 0 &&
        strcmp(name, "bf10430100") != 0 && strcmp(name, "bf10440100") != 0 &&
        strcmp(name, "bf10460100") != 0) {
        return;
    }
    mm::mtl::Singleton<StatusManager>::getPtr();
    if (gf::GfGameFlag::getLocal(1, 0x89fb) != 0) {
        out += "_s";
        mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("call HIKARI cssnd");
    } else {
        out += "_h";
        mm::mtl::Singleton<DebugManager>::getPtr()->playMessage("call HOMURA cssnd");
    }
}

void CsSndManager::update() {
    if (m_flags & 2) {
        if (!mm::mtl::PtrSingleton<fw::SoundManager>::sys()->isPlaying(m_bgmHandle1)) {
            m_bgmHandle1 = fw::SoundManager::kNoHandle;
            m_flags &= ~0xa;
        }
        if (!(m_flags & 4) && mm::mtl::PtrSingleton<fw::SoundManager>::sys()->isPlaying(m_bgmHandle1)) {
            float time = 0.0f;
            if (mm::mtl::PtrSingleton<fw::SoundManager>::sys()->getPlayTime(m_bgmHandle1, time)) {
                if (m_lastPlayTime != time) {
                    m_stallCount = 0;
                    m_lastPlayTime = time;
                } else {
                    switch (m_stallCount++) {
                    case 18:
                        mm::mtl::PtrSingleton<fw::SoundManager>::sys()->pause(m_bgmHandle1, true, 0.0f);
                        break;
                    case 19:
                        m_stallCount = 0;
                        m_stallPauses++;
                        mm::mtl::PtrSingleton<fw::SoundManager>::sys()->pause(m_bgmHandle1, false, 0.0f);
                        break;
                    }
                }
            }
        }
    }
}

void CsSndManager::play(const char* name) {
    if (!(m_flags & 1) && strcmp(m_bgmName0.m_str, name) != 0) {
        if (m_flags & 2) {
            stop1();
        }
        const char* wav = mm::mtl::Singleton<Extend>::getPtr()->wav(name);
        fw::SoundManager::Handle handle = mm::mtl::PtrSingleton<fw::SoundManager>::sys()->playBgm(
            wav, 1.0f, false, -1, static_cast<fw::SoundCategory>(9));
        mm::mtl::PtrSingleton<fw::SoundManager>::sys()->pause(handle, false, 0.0f);
        m_bgmHandle1 = handle;
        m_bgmFrame1 = 0.0f;
        m_startFrame = mm::mtl::Singleton<FrameManager>::getPtr()->getSkipEndFrame();
        if (m_bgmHandle1 == fw::SoundManager::kNoHandle) {
            return;
        }
    } else {
        m_bgmHandle1 = m_bgmHandle0;
        mm::mtl::PtrSingleton<fw::SoundManager>::sys()->startBgm(m_bgmHandle0);
        m_bgmHandle0 = fw::SoundManager::kNoHandle;
        m_bgmName0 = "";
        m_flags &= ~1;
    }
    m_bgmName1 = name;
    m_lastPlayTime = -1.0f;
    m_stallCount = 0;
    m_stallPauses = 0;
    m_flags |= 2;
}

void CsSndManager::pause(bool enable) {
    if ((m_flags & 2) && enable != ((m_flags & 4) != 0)) {
        if (enable) {
            m_flags |= 4;
        } else {
            m_flags &= ~4;
        }
        float time = 0.0f;
        float total = 0.0f;
        bool hasTime = mm::mtl::PtrSingleton<fw::SoundManager>::sys()->getPlayTime(m_bgmHandle1, time);
        bool hasTotal = mm::mtl::PtrSingleton<fw::SoundManager>::sys()->getTotalTime(m_bgmHandle1, total);
        if (hasTime && hasTotal && total > 0.0f && time > 0.0f && total - 0.5f <= time) {
            mm::mtl::PtrSingleton<fw::SoundManager>::sys()->pause(m_bgmHandle1, false, 0.0f);
            mm::mtl::PtrSingleton<fw::SoundManager>::sys()->stopVoice(m_bgmHandle1, 0.0f);
        } else {
            mm::mtl::PtrSingleton<fw::SoundManager>::sys()->pause(m_bgmHandle1, enable, 0.0f);
        }
    }
}

// the message numbers are compared as numbers: no evidence names MSG_TYPE's enumerators yet
void CsSndManager::OnEventProc(event::MSG_TYPE msg) {
    switch (msg) {
    case 4:
        clear();
        break;
    case 14:
        update();
        break;
    case 12:
        clear();
        break;
    case 16:
        render();
        break;
    default:
        break;
    }
}

}  // namespace event

#include "classes/event/Manager.h"
#include "classes/ml/ProcDesktop.h"
#include "classes/gf/GfGameEvent.h"
#include "fw/LangUtil.h"
#include "mtl/MemManager.h"
#include "classes/event/EnvManager.h"
#include "classes/ml/Scn.h"
#include "ml/ScnRenderDrSysParmAcc.h"
#include "classes/gf/GfFieldTime.h"
#include "classes/gf/GfGameManager.h"
#include "gf/GfDataEvent.h"
#include "classes/gf/GfEvent.h"
#include "classes/event/SeqManager.h"
#include "classes/event/FrameManager.h"
#include "classes/event/DebugManager.h"
#include "classes/event/ResManager.h"
#include "classes/event/CpuManager.h"
#include "classes/event/ScheManager.h"
#include "classes/event/ShakeManager.h"
#include "classes/event/MemoryManager.h"
#include "classes/ml/WorkCpu.h"
#include "classes/ml/WinView.h"

namespace event {

void Manager::render() {
    ml::ProcDesktop::isDispInfo();
}

bool Manager::OnKeyDown(ml::EventView*) {
    return false;
}

void Manager::update() {
    if (m_flags & 1) {
        sendMessage(static_cast<MSG_TYPE>(14));
    }
    sendMessage(static_cast<MSG_TYPE>(15));
    if (m_flags & 1) {
        SeqManager* seq = mm::mtl::Singleton<SeqManager>::getPtr();
        if (!seq->m_cmdQueue.empty() && seq->m_cmdQueue.m_items[0].m_cmd == &seq->m_endWait &&
            mm::mtl::Singleton<ResManager>::getPtr()->m_loadingCount <= 0) {
            sendMessage(static_cast<MSG_TYPE>(12));
            sendMessage(static_cast<MSG_TYPE>(13));
            clearPlay();
        }
    }
    if (isPlaying()) {
        if (mm::mtl::Singleton<SeqManager>::getPtr()->m_flags & 1) {
            sendMessage(static_cast<MSG_TYPE>(2));
            clearPlay();
            if (m_state.test(10)) {
                m_state.reset(10);
            }
            m_state.reset(0);
            m_state.set(1);
        }
        if (mm::mtl::Singleton<SeqManager>::getPtr()->m_flags & 2) {
            sendMessage(static_cast<MSG_TYPE>(2));
            if (m_state.test(10)) {
                m_state.reset(10);
            }
            m_state.reset(0);
        }
    }
}

void Manager::tail() {
    if (m_flags & 1) {
        sendMessage(static_cast<MSG_TYPE>(18));
    }
    sendMessage(static_cast<MSG_TYPE>(19));
}

void Manager::post() {}

bool Manager::end() {
    if (isPlaying()) {
        if (!(m_flags & 0x20)) {
            sendMessage(static_cast<MSG_TYPE>(11));
            m_flags |= 0x20;
        }
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->fn_7100174490();
        if (m_flags & 1) {
            return false;
        }
        m_flags &= ~0x20;
    }
    return true;
}

void Manager::finishNewGameWait() {
    mm::mtl::Singleton<UIManager>::getPtr()->m_openFlags |= 0x80000;
}

void Manager::play(const char* name, gf::GF_OBJ_HANDLE* handle, unsigned int word0, unsigned int word1,
                   unsigned int word2, unsigned int word3, const mm::Vec3& pos, float value) {
    m_playHandle = handle;
    pad_288 = word0;
    m_playScheType = word1;
    pad_290 = word2;
    m_playUiLayer = word3;
    m_languageMode = LANGUAGE_MODE_NONE;
    m_playPos = mm::Vec3::zero;
    pad_2b0 = 0.0f;
    if (gf::GfGameManager::isGameTypeIra()) {
        m_playPos = pos;
        pad_2b0 = value;
    }
    if (!isPlaying()) {
        mm::mtl::Singleton<SeqManager>::getPtr()->play(name);
    }
    m_state.set(0);
    m_state.reset(1);
}

void Manager::stop() {
    if (isPlaying()) {
        mm::mtl::Singleton<DebugManager>::getPtr()->setFlag(4);
        end();
    }
}

bool Manager::init(const char* name) {
    if (!(m_flags & 1)) {
        m_flags = 0;
        m_eventName = name;
        m_sceneName = name;
        gf::GfEvent::callEventPlay(static_cast<gf::GEV>(9), gf::GfDataEvent::getEventID(name));
        SeqManager* seq = mm::mtl::Singleton<SeqManager>::getPtr();
        if (seq->m_cmdQueue.empty() || seq->m_cmdQueue.m_items[0].m_cmd != &seq->m_playNext) {
            if (!ml::ProcDesktop::isDispInfo()) {
                m_state.set(10);
            }
            sendMessage(static_cast<MSG_TYPE>(1));
        }
        sendMessage(static_cast<MSG_TYPE>(3));
        sendMessage(static_cast<MSG_TYPE>(4));
        m_state.set(0);
        m_flags |= 1;
    }
    SeqManager* seq = mm::mtl::Singleton<SeqManager>::getPtr();
    return !seq->m_cmdQueue.contains(&seq->m_startAreajump);
}

bool Manager::setupScene(const char* name) {
    m_sceneName = name;
    sendMessage(static_cast<MSG_TYPE>(5));
    return true;
}

bool Manager::setupSceneEnd() {
    if (!(m_flags & 2)) {
        sendMessage(static_cast<MSG_TYPE>(6));
        m_flags |= 2;
    }
    if (mm::mtl::Singleton<SeqManager>::getPtr()->isSetupSceneEnd()) {
        m_flags &= ~2;
        return true;
    }
    return false;
}

bool SeqManager::isSetupSceneEnd() {
    if (m_cmdQueue.contains(&m_startLoading) || m_cmdQueue.contains(&m_startOther)) {
        return false;
    }
    MstxtManager* mstxt = mm::mtl::Singleton<MstxtManager>::getPtr();
    for (unsigned long i = 0; i < mstxt->m_res.size(); i++) {
        if (mstxt->m_res[i]->m_flags & 1) {
            return false;
        }
    }
    return true;
}

bool Manager::startScene(const char* name, int no) {
    if (!(m_flags & 4)) {
        m_sceneName = name;
        m_sceneNo = no;
        sendMessage(static_cast<MSG_TYPE>(7));
        m_flags |= 4;
    }
    SeqManager* seq = mm::mtl::Singleton<SeqManager>::getPtr();
    if (seq->m_cmdQueue.contains(&seq->m_startForm) || seq->m_cmdQueue.contains(&seq->m_startChange) ||
        seq->m_cmdQueue.contains(&seq->m_startEnvSeam) || seq->m_cmdQueue.contains(&seq->m_startWeather) ||
        seq->m_cmdQueue.contains(&seq->m_startStreaming0) || seq->m_cmdQueue.contains(&seq->m_startCaptureWait)) {
        return false;
    }
    m_flags &= ~4;
    return true;
}

void FrameManager::startPage(const char* name, int no, float frame) {
    bool b = m_state.test(4);
    pad_d0 = name;
    m_pageNo = no;
    m_maxFrame = fmaxf(frame, 0.0f);
    if (b && Manager::get()->m_sceneNo <= no) {
        m_state.set(5);
        m_lastFrame = m_maxFrame - 1.0f;
    }
}

bool Manager::startPage(const char* name, int no, float frame) {
    if (!(m_flags & 8)) {
        sendMessage(static_cast<MSG_TYPE>(8));
        mm::mtl::Singleton<FrameManager>::getPtr()->startPage(name, no, frame);
        m_flags |= 8;
    }
    SeqManager* seq = mm::mtl::Singleton<SeqManager>::getPtr();
    if (seq->m_cmdQueue.contains(&seq->m_startStreaming1)) {
        return false;
    }
    m_flags &= ~8;
    return true;
}

bool Manager::endScene() {
    if (!(m_flags & 0x10)) {
        sendMessage(static_cast<MSG_TYPE>(9));
        m_flags |= 0x10;
    }
    SeqManager* seq = mm::mtl::Singleton<SeqManager>::getPtr();
    if (seq->m_cmdQueue.contains(&seq->m_exec) || seq->m_cmdQueue.contains(&seq->m_execFadeout) ||
        seq->m_cmdQueue.contains(&seq->m_execGrass) || seq->m_cmdQueue.contains(&seq->m_endChange)) {
        return false;
    }
    sendMessage(static_cast<MSG_TYPE>(10));
    m_flags &= ~0x10;
    return true;
}

void Manager::setLanguageMode(bool enable, LANGUAGE_MODE mode) {
    m_languageMode = enable ? mode : LANGUAGE_MODE_NONE;
}

bool Manager::checkLanguageMode() const {
    switch (m_languageMode) {
    case LANGUAGE_MODE_JP:
        return fw::LangUtil::getVoiceType() == 0;
    case LANGUAGE_MODE_US:
        return fw::LangUtil::getVoiceType() == 1;
    default:
        return true;
    }
}

bool Manager::isDebugPlayOnetime() const {
    return mm::mtl::Singleton<DebugManager>::getPtr()->testFlag(3);
}

void Manager::bkgHomeMenu(bool enable) {
    mm::mtl::Singleton<CpuManager>::getPtr()->setPause(4, true);
    if (!enable) {
        mm::mtl::Singleton<CpuManager>::getPtr()->setPause(4, false);
    }
}

// the key function: emits Manager's table and thunks
Manager::~Manager() {
    mm::mtl::Singleton<ScheManager>::getPtr()->clear();
    mm::mtl::Singleton<ShakeManager>::get().term();
    mm::mtl::Singleton<MemoryManager>::getPtr()->destroy();
    ml::WorkCpu::removeBackgroundListener(this);
    m_scn->getView(-1)->detachWorkEvent(this);
}

Manager* Manager::create(ml::Scn* scn) {
    if (get()) {
        delete get();
    }
    mtl::ALLOC_HANDLE mem = gf::GfGameEvent::getEventMem();
    return new (mem, nullptr, 0) Manager(scn);
}

void Manager::destroy() {
    if (get()) {
        delete get();
    }
}

void EnvManager::setMotBlur(bool enable) {
    // the original tests both bits as bools (eor/tbnz); the shift-and-compare form builds cset/cmp
    if (!enable == !(m_flags & 0x10)) {
        ml::ScnRenderDrSysParmAcc acc(Manager::get()->m_scn->m_renderDrSys, 0);
        acc.setMotBlurOverride(true);
        acc.setMotBlur(enable);
        m_flags = enable ? (m_flags & ~0x10) : (m_flags | 0x10);
    }
}

void EnvManager::setToneMap(bool enable, float value) {
    if (((m_flags >> 5) & 1) != enable) {
        if (enable) {
            ml::ScnRenderDrSysParmAcc acc(Manager::get()->m_scn->m_renderDrSys, 0);
            acc.setOverrideToneMap(value);
            m_flags |= 0x20;
        } else {
            m_flags &= ~0x20;
        }
        m_toneMap = value;
    }
}

void EnvManager::setClockStop(bool stop) {
    if (((m_flags & 1) != 0) != stop) {
        if (gf::GfFieldTime* time = mm::mtl::PtrSingleton<gf::GfFieldTime>::sys()) {
            time->setTimeStop(stop);
        }
        m_flags = (m_flags & ~1u) | (stop ? 1 : 0);
    }
}

void EnvManager::setMapWeatherID(gf::WEATHERID id, float frame) {
    gf::GfFieldWeather::getCurrentMapWeatherID(false);
    gf::GfGameEvent::setMapWeather(id);
    ml::ScnRenderDrSysParmAcc acc(Manager::get()->m_scn->m_renderDrSys, 0);
    acc.setWeatherFrame(frame);
}

void EnvManager::setWeatherType(gf::WEATYPE type) {
    gf::GfGameEvent::setWeaType(type);
    m_flags |= 4;
}

void EnvManager::resetScene() {
    ml::ScnRenderDrSysParmAcc acc(Manager::get()->m_scn->m_renderDrSys, 0);
    acc.resetScene();
}

}  // namespace event

namespace event {

int SeqManager::start::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        manager->m_seqName = "start";
    }
    return true;
}

int SeqManager::end::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        manager->m_flags |= 2;
        manager->m_seqName = "end";
    }
    return true;
}

int SeqManager::end_wait::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        mm::mtl::Singleton<ObjectManager>::getPtr()->clear();
        mm::mtl::Singleton<MdlstmManager>::getPtr()->clear();
        gf::GfScriptManager::destroyScript(2);
        gf::GfEvent::callEventPlay(static_cast<gf::GEV>(8), param.m_param.val(1).getS32());
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        manager->m_seqName = "end wait";
        m_waitFrame = 0;
    }
    if (!m_ready) {
        m_waitFrame = param.m_frame + 1;
        return 0;
    }
    if (!gf::GfScriptManager::isScriptFinish(2) && gf::GfScriptManager::isScriptActive(2)) {
        m_waitFrame = param.m_frame + 1;
        return 0;
    }
    MemoryManager* mem = mm::mtl::Singleton<MemoryManager>::getPtr();
    if (mem->m_motstm.m_handle != 0) {
        mtl::MemoryInfo info;
        mtl::MemManager::getMemoryInfo(mem->m_motstm, &info);
        if (info.m_footerCount != 0) {
            m_waitFrame = param.m_frame + 1;
            return 0;
        }
    }
    if (mem->m_res.m_handle != 0) {
        mtl::MemoryInfo info;
        mtl::MemManager::getMemoryInfo(mem->m_res, &info);
        if (info.m_footerCount != 0) {
            m_waitFrame = param.m_frame + 1;
            return 0;
        }
    }
    return param.m_frame >= m_waitFrame + 2;
}

int SeqManager::end_areajump::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        gf::GfMapjumpInfo info(param.m_param.val(1).getS32());
        m_req = gf::GfReqCommand::reqMapjump(info);
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        manager->m_seqName = "end areajump";
    }
    return !gf::GfReqManager::isValid(m_req);
}

int SeqManager::end_env_seam::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        EnvManager* env = mm::mtl::Singleton<EnvManager>::getPtr();
        if (env->m_event.pad_1c == 1) {
            env->m_event.load();
            env->m_event.pad_18 = 0;
            env->m_event.pad_1c = 0;
        }
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        manager->m_seqName = "end envseam";
    }
    return true;
}

int SeqManager::end_fadewait::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        manager->m_seqName = "exec fadewait";
    }
    if (mm::mtl::Singleton<FadeManager>::getPtr()->isFading()) {
        return 0;
    }
    return 1;
}

int SeqManager::end_fadein::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        manager->m_seqName = "end fadein";
    }
    return true;
}

int SeqManager::start_streaming1::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        manager->m_seqName = "start stream1";
    }
    return true;
}

// val 1 the form's id, val 2 an NPC's id whose matrix places it (0: val 3..5 its position, val 6 its y rotation)
int SeqManager::start_form::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        manager->m_seqName = "start form";
    }
    unsigned int id = param.m_param.val(1).getS32();
    int npc = param.m_param.val(2).getS32();
    float x = param.m_param.val(3).getF32();
    float y = param.m_param.val(4).getF32();
    float z = param.m_param.val(5).getF32();
    float rotY = param.m_param.val(6).getF32();
    FormManager* form = mm::mtl::Singleton<FormManager>::getPtr();
    if (npc == 0) {
        return form->replace(id, mm::Vec3(x, y, z), rotY);
    }
    return form->replace(id, npc);
}

int SeqManager::start_change::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        manager->m_seqName = "start change";
    }
    if (param.m_param.val(1).getS32() != 0) {
        if (!mm::mtl::Singleton<StatusManager>::getPtr()->changeFromBdat(param.m_param.val(1).getS32())) {
            return false;
        }
    }
    return true;
}

// breaks the screen glass for val(1) frames; fades out at frame val(2) and ends one frame later (two at 60 fps)
int SeqManager::exec_grass::update(const ICmd::Param& param) {
    ml::ScnRenderDrSysParmAcc acc(mm::mtl::PtrSingleton<Manager>::sys()->m_scn->m_renderDrSys, 0);
    if (param.m_frame <= 0) {
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        int time = param.m_param.val(1).getS32();
        if (mm::mtl::Singleton<SkipManager>::getPtr()->isSkipVolume() ||
            mm::mtl::Singleton<DebugManager>::getPtr()->testFlag(4)) {
            mm::mtl::Singleton<FadeManager>::getPtr()->play(true, 0, static_cast<FadeCtrl::PRIO>(0), nullptr);
            return 1;
        }
        acc.setGlassBr(true, time);
        manager->m_seqName = "exec grass";
    }
    int frame = param.m_param.val(2).getS32();
    if (param.m_frame == frame) {
        mm::mtl::Singleton<FadeManager>::getPtr()->play(true, 0, static_cast<FadeCtrl::PRIO>(0), nullptr);
    }
    int end = frame + (ml::DevGraph::fn_7100B871A0() >= 60 ? 2 : 1);
    if (param.m_frame > end) {
        acc.setGlassBr(false, 0);
        return 1;
    }
    return 0;
}

int SeqManager::end_change::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        m_done = false;
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        manager->m_seqName = "end change";
    }
    if (!mm::mtl::Singleton<SkipManager>::getPtr()->isSkip() && !m_done) {
        mm::mtl::Singleton<FadeManager>::getPtr()->playEventSkip(false, 30);
        m_done = true;
    }
    int id = param.m_param.val(1).getS32();
    if (id != 0 && !mm::mtl::Singleton<DebugManager>::getPtr()->testFlag(4)) {
        if (!mm::mtl::Singleton<StatusManager>::getPtr()->changeFromBdat(id)) {
            return 0;
        }
    }
    return 1;
}

int SeqManager::start_env_seam::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        unsigned int id = param.m_param.val(1).getS32();
        EnvManager* env = mm::mtl::Singleton<EnvManager>::getPtr();
        if (env->m_event.pad_1c == id) {
            env->m_event.load();
            env->m_event.pad_18 = 0;
            env->m_event.pad_1c = 0;
        }
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        manager->m_seqName = "start envseam";
    }
    return true;
}

int SeqManager::start_capture_wait::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        manager->m_seqName = "start capture wait";
    }
    return param.m_frame >= 30;
}

int SeqManager::start_notice::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        manager->m_seqName = "start notice";
    }
    unsigned int id = param.m_param.val(1).getS32();
    if (id != 0) gf::GfEvent::callEventPlay(static_cast<gf::GEV>(10), id);
    return true;
}

int SeqManager::start_areajump::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        gf::GfMapjumpInfo info(param.m_param.val(1).getS32());
        m_req = gf::GfReqCommand::reqMapjump(info);
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        manager->m_seqName = "start areajump";
    }
    return !gf::GfReqManager::isValid(m_req);
}

int SeqManager::end_notice::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        manager->m_seqName = "end notice";
    }
    unsigned int id = param.m_param.val(1).getS32();
    if (id != 0) gf::GfEvent::callEventPlay(static_cast<gf::GEV>(11), id);
    return true;
}

int SeqManager::play_start::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        gf::SCOM_SCRIPT::create(2, param.m_param.val(1).getStr(), false);
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        manager->m_flags &= ~4;
        manager->m_seqName = "play start";
    }
    if (gf::GfScriptManager::isScriptLoadError(2)) {
        gf::GfScriptManager::destroyScript(2);
        static_cast<SeqManager*>(param.m_param.val(0).getUserdata())->m_flags |= 1;
    }
    return false;
}

int SeqManager::play_next::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        gf::SCOM_SCRIPT::create(2, param.m_param.val(1).getStr(), false);
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        // a 64-bit mask as mm::mtl::Bitflag::set builds it (m_flags may be a Bitflag<32>): the select tests eq
        unsigned long mask = 1UL << 2;
        if (param.m_param.val(2).getBool()) {
            manager->m_flags |= mask;
        } else {
            manager->m_flags &= ~mask;
        }
        UIManager* ui = mm::mtl::Singleton<UIManager>::getPtr();
        if (!(ui->m_flags & 1)) {
            gf::GfMenuObjFade::dispLoading(true, 0);
            ui->m_flags |= 1;
        }
        manager->m_seqName = "play next";
    }
    if (gf::GfScriptManager::isScriptLoadError(2)) {
        gf::GfScriptManager::destroyScript(2);
        static_cast<SeqManager*>(param.m_param.val(0).getUserdata())->m_flags |= 1;
    }
    return false;
}

inline bool ObjectList::isUsingEffect() {
    for (unsigned int i = 0; i < m_counts[2]; i++) {
        Object* obj = m_categories[2]->m_child;
        for (unsigned int j = 0; j < i; j++) {
            obj = obj->m_next;
        }
        if (static_cast<ObjectEffect*>(obj)->m_effect->m_ctrl.m_handles.size() != 0) {
            return true;
        }
    }
    return false;
}

inline void ObjectList::stopEffect() {
    for (unsigned int i = 0; i < m_counts[2]; i++) {
        Object* obj = m_categories[2]->m_child;
        for (unsigned int j = 0; j < i; j++) {
            obj = obj->m_next;
        }
        static_cast<ObjectEffect*>(obj)->m_effect->stop();
    }
}

inline bool ObjectManager::isUsingEffect() {
    if (m_current == nullptr) {
        return false;
    }
    return m_current->isUsingEffect();
}

inline void ObjectManager::stopEffect() {
    for (unsigned long i = 0; i < m_scenes.size(); i++) {
        m_scenes[i]->stopEffect();
    }
}

int SeqManager::end_eff::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        SeqManager* manager = static_cast<SeqManager*>(param.m_param.val(0).getUserdata());
        manager->m_seqName = "end eff";
    }
    bool busy = mm::mtl::Singleton<ObjectManager>::getPtr()->isUsingEffect();
    mm::mtl::Singleton<ObjectManager>::getPtr()->stopEffect();
    return !busy;
}

SeqInfo::SeqInfo()
    : pad_0(0), pad_48(0), pad_4c(0), pad_50(0), pad_54(0), pad_58(""), pad_60(0), pad_64(0), pad_68(""), pad_70(0),
      pad_74(0), pad_78(0), pad_7c(0), pad_80(0), pad_84(0), pad_88(0), pad_90(0), pad_98(0), pad_9c(0), pad_a0(0),
      pad_a4(0), pad_a8(0), pad_b0(0), pad_b8(0), pad_c0(1), pad_c1(0), pad_c2(0), pad_c3(0), pad_c4(0), pad_c5(0),
      pad_cc(0), pad_d0(0), pad_d8(0), pad_e0(0), pad_e4(0), pad_e8(0), pad_ec(0), pad_f0(0), pad_f4(0), pad_f8(0),
      pad_fc(0), pad_100(0), pad_108(""), pad_118(0), pad_120(0), pad_128(0), pad_130(0) {}

SeqInfo::SeqInfo(int id) {
    setup(id);
}

void SeqInfo::setup(const char* name) {
    unsigned char* list = Bdat::getFP("EVT_listList");
    int top = Bdat::getIdTop(list);
    unsigned int count = Bdat::getIdCount(list);
    for (unsigned int i = 0; i < count; i++) {
        CBdatWrapper seat(Bdat::getFP(reinterpret_cast<const char*>(Bdat::getVal(list, "listSeat", top + i))));
        int seatTop = seat.getIdTop();
        int seatCount = seat.getIdCount();
        for (int j = 0; j < seatCount; j++) {
            const char* evtName = reinterpret_cast<const char*>(Bdat::getVal(seat.m_fp, "evtName", seatTop + j));
            if (strcmp(evtName, name) == 0) {
                setup(seat, evtName, seatTop + j);
                return;
            }
        }
    }
    clear();
}

void SeqInfo::setup(int id) {
    unsigned char* list = Bdat::getFP("EVT_listList");
    int top = Bdat::getIdTop(list);
    unsigned int count = Bdat::getIdCount(list);
    for (unsigned int i = 0; i < count; i++) {
        CBdatWrapper seat(Bdat::getFP(reinterpret_cast<const char*>(Bdat::getVal(list, "listSeat", top + i))));
        int seatTop = seat.getIdTop();
        int seatCount = seat.getIdCount();
        if (seatTop <= id && id < seatTop + seatCount) {
            setup(seat, reinterpret_cast<const char*>(Bdat::getVal(seat.m_fp, "evtName", id)), id);
            return;
        }
    }
    clear();
}

int SeqManager::end_stream::update(const ICmd::Param& param) {
    if (param.m_frame <= 0) {
        mm::mtl::Singleton<MotstmManager>::getPtr()->stop();
    }
    return !mm::mtl::Singleton<MotstmManager>::getPtr()->isBusy();
}

int RandPlayer::Warp::update(const ICmd::Param& param) {
    if (param.m_frame == 0) {
        gf::GfGameParty::judgeRandomTalkWarp();
    }
    return true;
}

// waits while the character with the id is not yet standing by to talk, at most 60 frames
int RandPlayer::Wait::update(const ICmd::Param& param) {
    Object* obj = RandUtil::searchByID(param.m_param.val(0).getS32());
    if (param.m_frame < 60 && obj->m_type == 2 &&
        !gf::GfObjUtil::isStanbyTalkingPlayer(static_cast<ObjectChara*>(obj)->m_chara->m_gfHandle)) {
        return false;
    }
    return true;
}

// on its first frame: when val 1 is set and the id names a character, aims it at the val 2..4 target (val 5 set) or
// drops its queued target command
int RandPlayer::Reset::update(const ICmd::Param& param) {
    if (param.m_frame == 0) {
        int id = param.m_param.val(0).getS32();
        bool enable = param.m_param.val(1).getBool();
        float x = param.m_param.val(2).getF32();
        float y = param.m_param.val(3).getF32();
        float z = param.m_param.val(4).getF32();
        bool setTar = param.m_param.val(5).getBool();
        Object* obj = RandUtil::searchByID(id);
        if (enable && obj->m_type == 2) {
            CharaObj* chara = static_cast<ObjectChara*>(obj)->m_chara;
            if (setTar) {
                chara->setTar(TarAxis(1, x, y, z), -1.0f, static_cast<EVT_tarcvtype>(1), static_cast<EVT_aimtype>(0),
                              -1.0f, -1.0f);
            } else {
                chara->m_cmdQueue2.erase(&chara->m_setTar);
            }
        }
    }
    return true;
}

// the looked-up character is unused (1.0.0 0x71000D4630 is the same)
int CharaStopHead::update(const ICmd::Param& param) {
    gf::GfObjUtil::getObj(m_handle);
    return true;
}

StmPackHeader::StmPackHeader() : m_res(nullptr) {}

StmPackHeader::~StmPackHeader() {
    if (m_res) {
        m_res->release();
        m_res = nullptr;
    }
}

void StmPackHeader::create(mtl::ALLOC_HANDLE, const char* name) {
    if (m_res) {
        m_res->release();
        m_res = nullptr;
    }
    m_res = fw::RenderResource::request(mm::mtl::Singleton<MemoryManager>::getPtr()->m_res, name, 0);
}

StmPackData::StmPackData() : pad_8(0), pad_90(nullptr) {}

StmPackData::~StmPackData() {
    clear();
}

void StmPackData::create(const char* name) {
    clear();
    pad_c = name;
}

bool StmPackData::OnFileEvent(ml::EventFileTh* event) {
    if (event->m_kind == 2) {
        pad_8 &= ~1u;
        return true;
    }
    return false;
}

// Switch 2 value-initialises both lists (the cuts' slots are cleared with one memset, the packs' one by one)
StmPackMemory::StmPackMemory(mtl::ALLOC_HANDLE handle)
    : m_flags(0), m_handle(handle), m_buffer(nullptr), m_pageNum(0), m_usedPage(0), m_freePage(0), m_cuts(), m_entry(0),
      m_prio(0), m_entrySize(0), m_room(0), m_readCount(0), m_packs(), m_readPack(0), m_curPack(0) {}

void StmPackMemory::loadStream(const char* name, const char* header, const char* data) {
    Pack* pack = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) Pack(name);
    pack->m_header.create(mtl::ALLOC_HANDLE(), header);
    pack->m_data.create(data);
    m_packs.push_back(pack);
}

// not identical yet (4 instructions): ours hoists this+0x5860 into a register, the original indexes [this+i*8, #0x5860]
StmPackMemory::~StmPackMemory() {
    m_entry = 0;
    m_usedPage = 0;
    m_freePage = 0;
    m_cuts.clear();
    mtl::MemManager::deallocate(m_buffer, 0, false);
    for (unsigned long i = 0; i < m_packs.size(); i++) {
        Pack* pack = *m_packs.at(i);
        pack->m_data.clear();
        pack->m_header.clear();
        delete pack;
    }
    m_packs.clear();
}

void StmPackMemory::update() {
    if (!(m_flags & 1)) {
        for (unsigned long i = 0; i < m_packs.size(); i++) {
            if (m_packs[i]->m_header.isLoading()) {
                return;
            }
        }
        if (!m_packs[m_curPack]->m_data.open()) {
            return;
        }
        m_pageNum = (mtl::MemManager::maxAllocSize(m_handle) >> 12) - 2;
        m_buffer = mtl::MemManager::allocate(m_handle, m_pageNum * 0x1000, 0x1000, "no name", 0);
        m_flags |= 1;
    }
    if (m_flags & 1) {
        freeCut();
        if (m_flags & 2) {
            if (waitCut()) {
                m_flags &= ~2u;
            }
        } else {
            if (m_flags & 4) {
                return;
            }
            if (loadCut()) {
                m_flags |= 2;
            }
        }
    }
}

bool StmPackMemory::loadCut(void* adr, unsigned long size, unsigned long page, unsigned long& next) {
    if (!m_packs[m_readPack]->m_data.isSuccess()) {
        return false;
    }
    unsigned long first = m_entry;
    int prio = m_packs[m_readPack]->m_header.getPrio(m_entry);
    unsigned long dataOfs = m_packs[m_readPack]->m_header.getDataOfs(m_entry);
    unsigned long dataSize = m_packs[m_readPack]->m_header.getDataSize(m_entry);
    m_entrySize = dataSize;
    m_room = size;
    if (dataSize >= size) {
        return false;
    }
    unsigned long count = m_packs[m_readPack]->m_header.getCount();
    for (unsigned long i = m_entry + 1; i < count; i++) {
        if (prio != m_packs[m_readPack]->m_header.getPrio(i)) {
            break;
        }
        unsigned long end = m_packs[m_readPack]->m_header.getDataOfs(i) +
                            m_packs[m_readPack]->m_header.getDataSize(i) - dataOfs;
        if (end >= size) {
            break;
        }
        m_entry = i;
        dataSize = end;
    }
    unsigned long pageEnd = page + (dataSize >> 12) + 1;
    loadCut(adr, dataSize, first, m_entry, page, pageEnd, prio);
    next = pageEnd;
    m_entry++;
    return true;
}

void StmPackMemory::loadCut(void* adr, unsigned long size, unsigned long first, unsigned long last,
                            unsigned long pageStart, unsigned long pageEnd, int prio) {
    unsigned long dataOfs = m_packs[m_readPack]->m_header.getDataOfs(first);
    m_packs[m_readPack]->m_data.read(adr, size, dataOfs);
    StmPackRes res(adr, size, dataOfs, first, last, pageStart, pageEnd, prio, m_readCount, m_readPack);
    m_readCount++;
    m_cuts.push_back(res);
}

void* StmPackMemory::adr(const char* name, unsigned long* size) {
    for (StmPackRes* it = m_cuts.begin(); it != m_cuts.end(); ++it) {
        if (!it->isLoading() && it->m_pack == m_curPack) {
            for (unsigned long i = it->m_first; i <= it->m_last; i++) {
                if (strcmp(name, m_packs[m_curPack]->m_header.getPath(i)) == 0) {
                    it->m_refCount++;
                    if (size != nullptr) {
                        *size = m_packs[m_curPack]->m_header.getDataSize(i);
                    }
                    return it->getFileAdr(m_packs[m_curPack]->m_header.getDataOfs(i));
                }
            }
        }
    }
    return nullptr;
}

void StmPackMemory::render(const mm::Rect<int>& rect, float alpha) {}

void StmPackMemory::free(void* p, int) {
    for (StmPackRes* it = m_cuts.begin(); it != m_cuts.end(); ++it) {
        if (!(it->m_flags & 1) && it->m_adr <= reinterpret_cast<unsigned long>(p) &&
            reinterpret_cast<unsigned long>(p) < it->m_adr + it->m_size) {
            it->m_flags |= 2;
            it->m_refCount--;
            return;
        }
    }
}

bool StmPackMemory::isLoadingPrio(float prio) const {
    if (m_readPack <= m_curPack && m_prio <= prio) {
        return true;
    }
    return false;
}

// the original checks the index twice: a first lookup's value is unused
bool StmPackMemory::isFailure() const {
    m_packs[m_readPack];
    return m_packs[m_readPack]->m_data.pad_90 == nullptr;
}

}  // namespace event

#include <math.h>
#include <string.h>
#include "classes/event/Scheduler.h"
#include "gf/GfGameUtil.h"
#include "classes/gf/GfComTransform.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfObjSetup.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfPause.h"
#include "classes/gf/GfGameParty.h"

namespace event {

ScheduleItem::ScheduleItem(gf::GF_OBJ_HANDLE* handle) : m_handle(handle), m_func(), m_alpha(1.0f) {}

Scheduler::Scheduler(gf::GF_OBJ_HANDLE* handle, unsigned int type)
    : m_state(0), m_flags(0), m_handle(handle), m_bdatId(gf::GfObjAcc(handle).getBdatId()), m_type(type),
      m_aimType(static_cast<EVT_aimtype>(0)), m_item(handle), m_turnFunc(&Scheduler::func_stanby),
      m_lookFunc(&Scheduler::func_stanby), m_actFunc(&Scheduler::func_stanby) {
    setup();
}

Scheduler::Scheduler(const Scheduler* other, unsigned int type)
    : m_state(0), m_flags(other->m_flags), m_handle(other->m_handle), m_bdatId(other->m_bdatId), m_type(type),
      m_aimType(static_cast<EVT_aimtype>(0)), m_item(other->m_handle), m_turnFunc(&Scheduler::func_stanby),
      m_lookFunc(&Scheduler::func_stanby), m_actFunc(&Scheduler::func_stanby) {
    setup();
}

void ScheduleItem::clear() {
    if (m_func) {
        if (gf::GfObjUtil::getObj(m_handle) != nullptr) {
            mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(m_handle, ALPHA_ATTR(3), 1.0f, 1.0f);
        }
    }
}

void ScheduleItem::func_fadeout(gf::GF_OBJ_HANDLE* handle) {
    m_alpha -= 0.1f;
    if (m_alpha > 0.0f) {
        mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(handle, ALPHA_ATTR(3), 1.0f, m_alpha);
    } else {
        mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(handle, ALPHA_ATTR(3), 1.0f, 0.0f);
        m_alpha = 0.0f;
        m_func = &ScheduleItem::func_fadewait;
    }
}

void ScheduleItem::func_fadein(gf::GF_OBJ_HANDLE* handle) {
    m_alpha += 0.1f;
    if (m_alpha < 1.0f) {
        mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(handle, ALPHA_ATTR(3), 1.0f, m_alpha);
    } else {
        mm::mtl::Singleton<AlphaManager>::getPtr()->setAlpha(handle, ALPHA_ATTR(3), 1.0f, 1.0f);
        m_alpha = 0.0f;
        m_func = nullptr;
    }
}

void Scheduler::func_stanby(gf::GfObj* obj) {}

void ScheduleItem::func_fadewait(gf::GF_OBJ_HANDLE*) {}

void Scheduler::setup() {
    gf::GfObj* obj = gf::GfObjUtil::getObj(m_handle);
    if (obj == nullptr) {
        return;
    }
    if (obj->m_type == 3) {
        m_flags |= 0x30;
    } else if (obj->m_type == 6) {
        if (m_type == 0) {
            m_flags |= 0x3C;
            if (gf::GfObjUtil::getObj(m_item.m_handle) != nullptr &&
                (gf::GfGameUtil::hasBelonging(m_item.m_handle, 2) || gf::GfGameUtil::hasBelonging(m_item.m_handle, 1))) {
                m_flags |= 0xC0;
            }
        } else if (m_type == 1) {
            m_flags |= 0x30;
            m_aimType = static_cast<EVT_aimtype>(1);
        } else if (m_type == 2) {
            m_flags |= 0x3C;
        }
    }
}

Scheduler::~Scheduler() {
    m_item.clear();
}

void Scheduler::func_fld2evt(gf::GfObj* obj) {
    if (m_flags & 0x40) {
        if (gf::GfObjUtil::getObj(m_item.m_handle) != nullptr &&
            (gf::GfGameUtil::hasBelonging(m_item.m_handle, 2) || gf::GfGameUtil::hasBelonging(m_item.m_handle, 1))) {
            m_item.m_alpha = 1.0f;
            m_item.m_func = &ScheduleItem::func_fadeout;
        } else {
            m_item.m_alpha = 0.0f;
            m_item.m_func = nullptr;
        }
    }
    m_turnFunc = obj->m_type == 3 ? nullptr : &Scheduler::func_motionEnd;
}

void Scheduler::func_evt2idle(gf::GfObj* obj) {
    m_state |= 1;
    m_lookFunc = &Scheduler::func_look;
}

void Scheduler::func_evt2fld(gf::GfObj* obj) {
    if (m_flags & 0x20) {
        lookTo(false, obj, nullptr, static_cast<EVT_aimtype>(0), true);
    }
    m_actFunc = &Scheduler::func_return;
}

void Scheduler::func_motionEnd(gf::GfObj* obj) {
    m_turnFunc = &Scheduler::func_motionEnd_loop;
}

void Scheduler::func_motionEnd_loop(gf::GfObj* obj) {
    m_turnFunc = &Scheduler::func_turn;
}

void Scheduler::func_turn(gf::GfObj* obj) {
    if (gf::GfPause::isPause(1)) {
        return;
    }
    if (m_flags & 0x4) {
        float rotY = getRotY(obj, gf::GfGameParty::getLeaderTransformObj());
        gf::GfGameUtil::ExecTurnCmdInfo info;
        info.m_handle = m_handle;
        info.m_rotY = rotY;
        info.m_arg1 = 1.0f;
        info.m_arg2 = 0.7853982f;
        info.m_arg3 = 0.0f;
        gf::GfGameUtil::execTurnCmd(info);
    }
    m_turnFunc = &Scheduler::func_turn_loop;
}

float Scheduler::getRotY(gf::GfObj* obj, gf::GfObj* target) {
    gf::GfComTransform* targetTransform = target->getComponent<gf::GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    gf::GfComTransform* transform = obj->getComponent<gf::GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    const mm::Vec3& pos = transform->getPosition();
    const mm::Vec3& targetPos = targetTransform->getPosition();
    return -atan2f(pos.x - targetPos.x, -(pos.z - targetPos.z));
}

void Scheduler::func_turn_loop(gf::GfObj* obj) {
    if (!(m_flags & 0x4) || gf::GfGameUtil::isTurnEnd(m_handle)) {
        m_turnFunc = nullptr;
    }
}

void Scheduler::func_look(gf::GfObj* obj) {
    if (!(m_flags & 0x10)) {
        m_lookFunc = nullptr;
        return;
    }
    gf::GfObj* target;
    switch (obj->m_type) {
    case 3:
        target = gf::GfObjUtil::getObj(mm::mtl::PtrSingleton<Manager>::sys()->m_playHandle);
        break;
    case 6:
        target = gf::GfGameParty::getLeaderTransformObj();
        break;
    default:
        return;
    }
    if (target == nullptr) {
        return;
    }
    if (!(m_state & 1)) {
        lookTo(true, obj, target, m_aimType, false);
        return;
    }
    if (CharaUtil::isCanTarget(obj->m_handle, target->m_handle)) {
        lookTo(true, obj, target, m_aimType, true);
        m_state &= ~1;
    }
}

void Scheduler::func_return(gf::GfObj* obj) {
    if (m_flags & 0x8) {
        m_frame = 360;
    }
    m_actFunc = &Scheduler::func_return_loop;
}

void Scheduler::func_return_loop(gf::GfObj* obj) {
    m_actFunc = &Scheduler::func_motion;
}

void Scheduler::func_motion(gf::GfObj* obj) {
    m_actFunc = &Scheduler::func_motion_loop;
}

void Scheduler::func_motion_loop(gf::GfObj* obj) {
    if (m_flags & 0x80) {
        gf::GfComAsm* com = obj->getComponent<gf::GfComAsm>(gf::GFCOM_SLOT_ANIM);
        int frame = m_frame--;
        if (com != nullptr && frame > 0) {
            bool loop = com->isLoop(static_cast<gf::AnimLayer>(0));
            const char* state = com->getStateName(static_cast<gf::AnimLayer>(0));
            if (!loop || strcmp(state, "S_idle") == 0) {
                return;
            }
        }
    }
    m_actFunc = &Scheduler::func_item;
}

void Scheduler::func_item(gf::GfObj* obj) {
    if (m_flags & 0x80) {
        if (gf::GfObjUtil::getObj(m_item.m_handle) != nullptr &&
            (gf::GfGameUtil::hasBelonging(m_item.m_handle, 2) || gf::GfGameUtil::hasBelonging(m_item.m_handle, 1))) {
            m_item.m_alpha = 0.0f;
            m_item.m_func = &ScheduleItem::func_fadein;
        } else {
            m_item.m_alpha = 1.0f;
            m_item.m_func = nullptr;
        }
    }
    m_actFunc = &Scheduler::func_item_loop;
}

void Scheduler::func_item_loop(gf::GfObj* obj) {
    if (m_flags & 0x80) {
        if (m_item.m_func == &ScheduleItem::func_fadeout || m_item.m_func == &ScheduleItem::func_fadein) {
            return;
        }
    }
    m_actFunc = nullptr;
}

ScheManager::ScheManager() : m_eventSteps(0) {}

// a scheduler for handle's object: a running one is replaced by a new one that keeps its flags and ids
void ScheManager::push(gf::GF_OBJ_HANDLE* handle, unsigned int type) {
    for (Scheduler** it = m_schedulers.begin(); it != m_schedulers.end(); ++it) {
        if ((*it)->m_handle == handle) {
            Scheduler* scheduler = new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0)
                Scheduler(*it, type);
            m_schedulers.push_back(scheduler);
            if (*it) {
                delete *it;
                *it = nullptr;
            }
            m_schedulers.erase(it);
            return;
        }
    }
    Scheduler* scheduler =
        new (mm::mtl::Singleton<MemoryManager>::getPtr()->m_handle, nullptr, 0) Scheduler(handle, type);
    m_schedulers.push_back(scheduler);
}

void ScheManager::update() {
    if (mm::mtl::Singleton<FrameManager>::getPtr()->frameInfo().m_step > 0.0f) {
        for (Scheduler** it = m_schedulers.begin(); it != m_schedulers.end(); ++it) {
            (*it)->exec();
        }
    }
    // the schedulers whose action chain has ended go, one at a time
    while (m_schedulers.size() != 0) {
        Scheduler** it = m_schedulers.begin();
        for (; it != m_schedulers.end(); ++it) {
            if (!(*it)->m_actFunc) {
                break;
            }
        }
        if (it == m_schedulers.end()) {
            return;
        }
        delete *it;
        *it = nullptr;
        m_schedulers.erase(it);
    }
}

void ScheManager::OnEventProc(MSG_TYPE msg) {
    switch (msg) {
    case 1: {
        Manager* manager = mm::mtl::PtrSingleton<Manager>::sys();
        if (manager->m_playHandle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            push(manager->m_playHandle, manager->m_playScheType);
        }
        gf::GF_OBJ_HANDLE* leader = gf::GfGameParty::getLeader();
        if (leader != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            push(leader, 0);
        }
        m_eventSteps = 0;
        for (Scheduler** it = m_schedulers.begin(); it != m_schedulers.end(); ++it) {
            Scheduler* scheduler = *it;
            if (gf::GfObjUtil::getObj(scheduler->m_handle) != nullptr && scheduler->m_actFunc == &Scheduler::func_stanby) {
                scheduler->m_turnFunc = &Scheduler::func_fld2evt;
            }
        }
        m_eventSteps |= 1;
        break;
    }
    case 7:
        if (m_eventSteps & 2) {
            return;
        }
        for (Scheduler** it = m_schedulers.begin(); it != m_schedulers.end(); ++it) {
            Scheduler* scheduler = *it;
            if (gf::GfObjUtil::getObj(scheduler->m_handle) != nullptr && scheduler->m_actFunc == &Scheduler::func_stanby) {
                scheduler->m_lookFunc = &Scheduler::func_evt2idle;
            }
        }
        m_eventSteps |= 2;
        break;
    case 12:
        if (m_eventSteps & 4) {
            return;
        }
        for (Scheduler** it = m_schedulers.begin(); it != m_schedulers.end(); ++it) {
            Scheduler* scheduler = *it;
            if (gf::GfObjUtil::getObj(scheduler->m_handle) != nullptr) {
                scheduler->m_lookFunc = nullptr;
                scheduler->m_turnFunc = nullptr;
                scheduler->m_actFunc = &Scheduler::func_evt2fld;
            }
        }
        m_eventSteps |= 4;
        break;
    case 15:
        update();
        break;
    }
}

}  // namespace event
template event::VoiceManager* mm::mtl::Singleton<event::VoiceManager>::getPtr();
