#include "mm/mtl/FixedList.h"
#include "classes/gf/GfGameObj.h"
#include "classes/gf/GfGameObjEnemy.h"
#include "classes/gf/GfGameEvent.h"
#include "classes/gf/GfEvent.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfObjSetup.h"
#include "classes/gf/GfGameMount.h"
#include "classes/gf/GfMountManager.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "gf/GfObjInfo.h"
#include "gf/GfGameUtil.h"
#include "gf/GfDataBlade.h"
#include "classes/gf/GfGameParty.h"
#include "classes/gf/GfGameSearchObj.h"
#include "classes/gf/GfObjSetupBlade.h"
#include "classes/gf/GfObjSetupWeapon.h"
#include "mm/mtl/RTTI.h"
#include "classes/gf/GfPause.h"
#include "classes/gf/GfInfo.h"
#include "fw/UpdateInfo.h"
#include "gf/GfDataEnemy.h"
#include "classes/gf/GfComEffectCaster.h"
#include "classes/gf/GfObjSetupEnemy.h"
#include "classes/gf/SCOM_OBJ_WARP_POS.h"
#include "gf/GfObjAlpha.h"
#include "gf/GfUtil.h"
#include "mm/Math.h"
#include "gf/SDataEnemy.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/gf/GfAssetManager.h"
#include "classes/gf/GfComBehaviorEnemy.h"
#include "classes/gf/GfBdatRsc.h"
#include "fw/ColiCheck.h"
#include "fw/Transform.h"
#include <math.h>
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

GfGameObj::GfGameObj(const GfSetupParam& param) : m_enemy(nullptr), pad_55c70(false) {
    initialize(param);
    GfObjManager::addListener(this, static_cast<IGfObjListener::OBJEVT>(0));
}

void GfGameObj::initialize(const GfSetupParam& param) {
#line 234
    m_enemy = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfGameObjEnemy();
    GfGameSearchObj::build(param);
    pad_55c70 = true;
}

GfGameObj::~GfGameObj() {
    GfObjManager::removeListener(this);
}

void GfGameObj::build(const GfSetupParam& param) {
#line 213
    new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfGameObj(param);
}

void GfGameObj::destroy() {
    GfGameObj* gameObj = get();
    gameObj->m_msgs.clear();
    GfGameSearchObj::destroy();
    if (gameObj->m_enemy != nullptr) {
        delete gameObj->m_enemy;
        gameObj->m_enemy = nullptr;
    }
    gameObj->pad_55c70 = false;
    delete gameObj;
}
}  // namespace gf

// instantiated for gf::GfGameObj::removeGameObj, gf::GfGameObj::update (not written yet)
template mm::mtl::FixedList<gf::ObjMsg, 256>::iterator mm::mtl::FixedList<gf::ObjMsg, 256>::erase(mm::mtl::FixedList<gf::ObjMsg, 256>::iterator);

namespace gf {

void GfGameObj::calcCameraFade(const ObjList& list, const mm::Vec3& camPos) {
    for (ObjList::const_iterator it = list.begin(); it != list.end(); ++it) {
        GfObjAcc acc(*it);
        if (acc.getObj()->m_execUpdate) {
            mm::Vec3 pos = acc.getWorldTransformNoSync().position;
            float radius = acc.getModelRadius();
            if (radius >= 50.0f) {
                acc.setCalcCameraAlpha();
                continue;
            }
            pos.y += radius;
            mm::Vec3 diff = pos - camPos;
            if (diff.x * diff.x + diff.y * diff.y + diff.z * diff.z < 400.0f || acc.getAlphaCamera() < 1.0f ||
                acc.getAlpha() != acc.getModelAlpha()) {
                acc.setCalcCameraAlpha();
            }
        }
    }
}

void GfGameObj::postUpdate(const fw::UpdateInfo& info) {
    get()->updateObjectProperty();
}

void GfGameObj::updateObjectProperty() {
    ObjList* list = getListType(3, reinterpret_cast<GF_OBJ_HANDLE*>(-1));
    for (ObjList::iterator it = list->begin(); it != list->end(); ++it) {
        GfGameUtil::flushProperty(*it);
    }
    list = getListType(4, reinterpret_cast<GF_OBJ_HANDLE*>(-1));
    for (ObjList::iterator it = list->begin(); it != list->end(); ++it) {
        GfGameUtil::flushProperty(*it);
    }
    list = getListType(5, reinterpret_cast<GF_OBJ_HANDLE*>(-1));
    for (ObjList::iterator it = list->begin(); it != list->end(); ++it) {
        GfGameUtil::flushProperty(*it);
    }
    list = getListType(0, reinterpret_cast<GF_OBJ_HANDLE*>(-1));
    for (ObjList::iterator it = list->begin(); it != list->end(); ++it) {
        GfGameUtil::flushProperty(*it);
    }
}

void GfGameObj::listenerGfObj(IGfObjListener::OBJEVT evt, GF_OBJ_HANDLE* handle, unsigned int) {
    GfGameObj* gameObj = get();
    switch (evt) {
    case 1:
        GfGameEvent::applySetDispObject(handle);
        break;
    case 2:
        gameObj->addInObj(handle, 0.5f);
        break;
    case 3:
        gameObj->removeGameObj(handle);
        break;
    }
}

void GfGameObj::addInObj(GF_OBJ_HANDLE* handle, float fadeTime) {
    GfGameEvent::applySetDispObject(handle);
    GfObjAcc acc(handle);
    float alpha = acc.getAlphaLife();
    m_inList.push_back(INOUT(handle, fadeTime, alpha));
    acc.setFlag(15, true);
    if (acc.getType() == 5) {
        acc.getObj()->setUpdateComponent(true);
    }
}

GfGameObj::ObjList* GfGameObj::getListType(unsigned int kind, GF_OBJ_HANDLE* handle) {
    switch (kind) {
    case 3:
        return &m_listDriver;
    case 4:
        return &m_listBlade;
    case 5:
        if (GfObjUtil::isEnemyBlade(handle)) {
            return &m_listEnemyBlade;
        }
        return &m_listEnemy;
    case 6:
        return &m_listType6;
    case 7:
        return &m_listType7;
    case 8:
        return &m_listType8;
    case 9:
        return &m_listType9;
    case 10:
        return &m_listType10;
    case 0:
    case 14:
        return &m_listType0;
    case 12:
        return &m_listType12;
    case 11:
        return &m_listType11;
    case 13:
        return &m_listType13;
    default:
        return &m_listOther;
    }
}

mm::mtl::FixedList<GF_OBJ_HANDLE*, 1024>* GfGameObj::getList(unsigned int kind) {
    return get()->getListType(kind, reinterpret_cast<GF_OBJ_HANDLE*>(-1));
}
}  // namespace gf

// instantiated for gf::GfGameObj::addOutObj, gf::GfGameObj::removeGameObj, gf::GfObjManager::checkLoadingAndCreate (not written yet)
template mm::mtl::FixedList<gf::GF_OBJ_HANDLE*, 1024>::iterator mm::mtl::FixedList<gf::GF_OBJ_HANDLE*, 1024>::erase(mm::mtl::FixedList<gf::GF_OBJ_HANDLE*, 1024>::iterator);

namespace gf {

GfGameObj::ObjList* GfGameObj::getListEnemyBlade() {
    return &get()->m_listEnemyBlade;
}

void GfGameObj::getList(mm::mtl::FixedVector<GF_OBJ_HANDLE*, 1024>& out, unsigned int kind) {
    GfGameObj* gameObj = get();
    if (gameObj == nullptr) {
        return;
    }
    ObjList* list = gameObj->getListType(kind, reinterpret_cast<GF_OBJ_HANDLE*>(-1));
    for (ObjList::iterator it = list->begin(); it != list->end(); ++it) {
        out.push_back(*it);
    }
}

void GfGameObj::enableGameObj(GfObjAcc& acc, bool on) {
    acc.setFlag(14, on);
    acc.setCollisionChar(on);
    acc.getObj()->setUpdateComponent(on);
    if (!on) {
        if (acc.isPartyObj() && GfGameParty::getPartyId(acc.getHandle()) != -1 &&
            (acc.getType() == 3 || acc.getType() == 4)) {
            GfGameUtil::resetFormationParam(acc.getHandle());
        }
        m_leaveObjs.push_back(acc.getHandle());
    } else {
        m_enterObjs.push_back(acc.getHandle());
    }
}
}  // namespace gf

// instantiated for gf::GfGameObj::removeGameObj, gf::GfGameObj::updateEnterLeaveObj (not written yet)
template mm::mtl::FixedList<gf::GfGameObj::INOUT, 1024>::iterator mm::mtl::FixedList<gf::GfGameObj::INOUT, 1024>::erase(mm::mtl::FixedList<gf::GfGameObj::INOUT, 1024>::iterator);

namespace gf {

void GfGameObj::flushEvent() {
    for (GF_OBJ_HANDLE** it = m_enterObjs.begin(); it != m_enterObjs.end(); ++it) {
        if (m_enemy != nullptr) {
            m_enemy->enterEnemyObj(*it);
        }
        GfEvent::callGameObjEnter(*it);
    }
    for (GF_OBJ_HANDLE** it = m_leaveObjs.begin(); it != m_leaveObjs.end(); ++it) {
        if (m_enemy != nullptr) {
            m_enemy->leaveEnemyObj(*it);
        }
        GfEvent::callGameObjLeave(*it);
    }
    m_enterObjs.clear();
    m_leaveObjs.clear();
}

namespace _gfgob {
// an enemy's setup when its info holds one of its own kind (5), as DataParamAcc.cpp's _gfdac::getEnemySetup (inline,
// the name is not the original's)
static inline GfObjSetupEnemy* getEnemySetup(GF_OBJ_HANDLE* handle) {
    GFOBJ_INFO* info = GfObjManager::getObjInfo(handle);
    if (info != nullptr && info->m_setup != nullptr && info->m_setup->m_type == info->m_obj->m_type &&
        info->m_obj->m_type == 5) {
        return mm::mtl::rttiCast<GfObjSetupEnemy>(info->m_setup);
    }
    return nullptr;
}
}  // namespace _gfgob

// a ground point beside an enemy's initial position, at angle (radians, from its initial y rotation) and 3.0 down
// to 0.2 away, written to pos; false when no ground is found (checkEnableGameObj places an entering enemy blade)
static bool fn_71002B5A34(float angle, mm::Vec3& pos, const GfObjSetupEnemy* setup);

void GfGameObj::checkEnableGameObj(INOUT& inout, GfObjAcc& acc) {
    if (inout.m_enabled) {
        return;
    }
    inout.m_enabled = true;
    enableGameObj(acc, true);
    if (acc.isCameraFadeAllOK() && GfObjAlpha::isNearCamera(acc)) {
        acc.setAlphaCamera(0.0f);
    }
    setupForLoopEffect(acc);
    if (acc.isEnemyBlade()) {
        GfObjSetupEnemy* setup =
            _gfgob::getEnemySetup(GfMountManager::getHandle(acc.getHandle(), GFATTACH(0), OPTMNT(2)));
        mm::Vec3 pos;
        mm::Vec3 rot = setup->m_initialRot;
        if (!fn_71002B5A34(2.09439516f, pos, setup) && !fn_71002B5A34(-2.09439516f, pos, setup)) {
            pos = setup->m_initialPos + mm::Vec3(0.1f, 0.01f, 0.1f);
        }
        SCOM_OBJ_WARP_POS::create(acc.getHandle(), pos, rot, false);
    }
    if (acc.getType() == 5) {
        GfGameUtil::refreshEnemyHp(acc.getHandle());
    }
}

void GfGameObj::setupForLoopEffect(GfObjAcc& acc) {
    if (acc.getType() == 5) {
        const char* effect = GfDataEnemy::getLoopEffect(acc.getEnRscId());
        if (effect != nullptr) {
            GfComEffectCaster* caster = acc.getObj()->getComponent<GfComEffectCaster>(gf::GFCOM_SLOT_EFFECT_CASTER);
            if (caster != nullptr) {
                GfComEffectCaster::EffectSetUp setup;
                setup.m_name = effect;
                setup.m_scale = acc.getModelScale();
                setup.m_caster = caster->m_caster;
                setup.m_attachKind = 1;
                caster->effectStart(setup, nullptr);
            }
        }
    }
}

bool GfGameObj::fadeoutGameObj(INOUT& inout, GfObjAcc& acc, const fw::UpdateInfo& info) {
    inout.m_elapsed += info.m_deltaTime;
    float step;
    if (inout.pad_16) {
        step = 0.0f;
    } else {
        step = inout.m_fadeTime > 0.0f ? -1.0f / inout.m_fadeTime * info.m_deltaTime : 0.0f;
        inout.m_alpha += step;
    }
    if (inout.m_effectFadePending && inout.m_alpha < 1.0f && inout.m_alpha - step >= 1.0f) {
        inout.m_effectFadePending = false;
        setupEffectFadeout(inout, acc, info);
    }
    if (inout.m_alpha <= 0.0f || (inout.pad_16 && acc.m_obj != nullptr && inout.m_fadeTime < inout.m_elapsed)) {
        inout.m_alpha = 0.0f;
        if (inout.m_enabled) {
            inout.m_enabled = false;
            enableGameObj(acc, false);
        }
        acc.setFlag(17, false);
        if (acc.testFlag(8) && !acc.isRebuild()) {
            GfObjUtil::rebuild(inout.m_handle);
        } else if (!acc.isDestroy()) {
            GfObjUtil::destroy(inout.m_handle);
        }
        return true;
    }
    float alpha = inout.m_alpha;
    if (alpha > 1.0f) {
        alpha = 1.0f;
    }
    acc.setAlphaLife(alpha);
    return false;
}

void GfGameObj::destroyGameObj(GF_OBJ_HANDLE* handle, float fadeTime) {
    if (GfObjUtil::getObj(handle) != nullptr) {
        if (!get()->addOutObj(handle, fadeTime, true)) {
            GfObjUtil::destroy(handle);
        }
    }
}

void GfGameObj::destroyGameObjWithAttribute(GF_OBJ_HANDLE* handle, float fadeTime, unsigned int attr) {
    if (GfObjUtil::getObj(handle) != nullptr) {
        GfGameObj* gameObj = get();
        if (attr != 0) {
            ObjMsg msg = {handle, attr};
            gameObj->m_msgs.push_back(msg);
        }
        if (!gameObj->addOutObj(handle, fadeTime, true)) {
            GfObjUtil::destroy(handle);
        }
    }
}

bool GfGameObj::isDestroyGameObj(GF_OBJ_HANDLE* handle) {
    GfObjAcc acc(handle);
    if (acc.m_obj == nullptr) {
        return true;
    }
    return !acc.testFlag(14);
}

bool GfGameObj::isEnterGameObj(GF_OBJ_HANDLE* handle) {
    if (handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return false;
    }
    mm::mtl::FixedList<INOUT, 1024>& list = get()->m_inList;
    for (mm::mtl::FixedList<INOUT, 1024>::iterator it = list.begin(); it != list.end(); ++it) {
        if (it->m_handle == handle) {
            return true;
        }
    }
    return false;
}

void GfGameObj::setupEnterGameObj(GF_OBJ_HANDLE* handle, float fadeTime) {
    if (handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    GfObjAcc acc(handle);
    mm::mtl::FixedList<INOUT, 1024>& list = get()->m_inList;
    for (mm::mtl::FixedList<INOUT, 1024>::iterator it = list.begin(); it != list.end(); ++it) {
        if (it->m_handle == handle) {
            if (acc.getType() == 4 && GfDataBlade::isDummyBlade(acc.getBladeId())) {
                return;
            }
            it->m_fadeTime = fadeTime < 1e-6f ? 0.0f : fadeTime;
            acc.setAlphaLife(fadeTime == 0.0f ? 1.0f : 0.0f);
            return;
        }
    }
}

void GfGameObj::setupEnterGameObjMount(GF_OBJ_HANDLE* handle, GFATTACH attach, float fadeTime) {
    GfGameMount* mount = GfMountManager::getMount(GfObjUtil::getMountHandle(handle, attach));
    if (mount != nullptr) {
        unsigned int count = mount->getAllWeapons();
        for (unsigned int i = 0; i < count; ++i) {
            setupEnterGameObj(mount->getAllWeapons(i), fadeTime);
        }
    }
}

void GfGameObj::setupLeaveGameObj(GF_OBJ_HANDLE* handle, float fadeTime) {
    if (handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    GfGameObj* gameObj = get();
    GfObjAcc acc(handle);
    if (gameObj->addOutObj(handle, fadeTime, true)) {
        acc.setCollisionChar(false);
        if (acc.testFlag(8)) {
            if (acc.getType() == 4) {
                mm::mtl::rttiCast<GfObjSetupBlade>(GfObjManager::getObjInfo(handle)->m_setup)->pad_70 = true;
            } else if (acc.getType() == 10) {
                mm::mtl::rttiCast<GfObjSetupWeapon>(GfObjManager::getObjInfo(handle)->m_setup)->m_battle = true;
            }
        }
    }
}

void GfGameObj::setupLeaveGameObjMount(GF_OBJ_HANDLE* handle, GFATTACH attach, float fadeTime) {
    GfGameMount* mount = GfMountManager::getMount(GfObjUtil::getMountHandle(handle, attach));
    if (mount != nullptr) {
        unsigned int count = mount->getAllWeapons();
        for (unsigned int i = 0; i < count; ++i) {
            setupLeaveGameObj(mount->getAllWeapons(i), fadeTime);
        }
    }
}

void GfGameObjEnemy::enterEnemyObj(GF_OBJ_HANDLE* handle) {
    DataParamAcc param(handle);
    if (param.getObjType() == 5 && param.isLinkGenus()) {
        GfObjAcc acc(handle);
        if (!acc.isEnemyBlade()) {
            if (m_enemies.find(handle) == m_enemies.end()) {
                m_enemies.push_back(handle);
                unsigned int genus = param.getGenus();
                mm::mtl::FixedList<GINFO, 64>::iterator info =
                    m_genusInfos.find_if([genus](const GINFO& entry) { return entry.m_genus == genus; });
                if (info == m_genusInfos.end()) {
                    mm::mtl::FixedList<GF_OBJ_HANDLE*, 64>* list =
#line 1761
                        new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) mm::mtl::FixedList<GF_OBJ_HANDLE*, 64>();
                    list->push_back(handle);
                    GINFO entry = {genus, list};
                    m_genusInfos.push_back(entry);
                } else {
                    mm::mtl::FixedList<GF_OBJ_HANDLE*, 64>* list = info->m_members;
                    for (mm::mtl::FixedList<GF_OBJ_HANDLE*, 64>::iterator it = list->begin(); it != list->end(); ++it) {
                        GF_OBJ_HANDLE* other = *it;
                        if (m_pairs.full()) {
                            break;
                        }
                        m_pairs.push_back(Pair(handle, other));
                    }
                    info->m_members->push_back(handle);
                }
            }
        }
    }
}

void GfGameObj::enterStayObject(GF_OBJ_HANDLE* handle) {
    GfObjManager::enterStayObject(handle);
}

void GfGameObj::enterStayObjectMount(GF_OBJ_HANDLE* handle, GFATTACH attach) {
    GfGameMount* mount = GfMountManager::getMount(GfObjUtil::getMountHandle(handle, attach));
    if (mount != nullptr) {
        unsigned int count = mount->getAllWeapons();
        for (unsigned int i = 0; i < count; ++i) {
            GfObjManager::enterStayObject(mount->getAllWeapons(i));
        }
    }
}

void GfGameObj::enterStayObjectWithVolumeFade(GF_OBJ_HANDLE* handle) {
    GfObjSetup* setup = GfObjUtil::getObjSetup(handle);
    if (setup != nullptr) {
        setup->m_alphaNormal = 1.0f;
        setup->m_fadeIn = false;
        setup->pad_64 = 4;
    }
    GfObjManager::enterStayObject(handle);
}

void GfGameObj::enterStayObjectMountWithVolumeFade(GF_OBJ_HANDLE* handle, GFATTACH attach) {
    GfGameMount* mount = GfMountManager::getMount(GfObjUtil::getMountHandle(handle, attach));
    if (mount != nullptr) {
        unsigned int count = mount->getAllWeapons();
        for (unsigned int i = 0; i < count; ++i) {
            enterStayObjectWithVolumeFade(mount->getAllWeapons(i));
        }
    }
}

bool GfGameObj::isEmpty() {
    GfGameObj* gameObj = get();
    if (gameObj == nullptr) {
        return true;
    }
    if (!gameObj->m_listEnemy.empty()) {
        return false;
    }
    if (!gameObj->m_listEnemyBlade.empty()) {
        return false;
    }
    if (!gameObj->m_listType6.empty()) {
        return false;
    }
    if (!gameObj->m_listType7.empty()) {
        return false;
    }
    if (!gameObj->m_listType11.empty()) {
        return false;
    }
    if (!gameObj->m_listDriver.empty()) {
        return false;
    }
    if (!gameObj->m_listBlade.empty()) {
        return false;
    }
    if (!gameObj->m_listType8.empty()) {
        return false;
    }
    if (!gameObj->m_listType9.empty()) {
        return false;
    }
    if (!gameObj->m_listType10.empty()) {
        return false;
    }
    if (!gameObj->m_listType12.empty()) {
        return false;
    }
    if (!gameObj->m_listType0.empty()) {
        return false;
    }
    if (!gameObj->m_listType13.empty()) {
        return false;
    }
    if (!gameObj->m_inList.empty()) {
        return false;
    }
    return gameObj->m_outList.empty();
}

GfObj* GfGameObj::getObj(GF_OBJ_HANDLE* handle) {
    GfGameObj* gameObj = get();
    GfObjAcc acc(handle);
    mm::mtl::FixedList<INOUT, 1024>& list = gameObj->m_inList;
    for (mm::mtl::FixedList<INOUT, 1024>::iterator it = list.begin(); it != list.end(); ++it) {
        if (it->m_handle == handle) {
            return GfObjUtil::getObj(handle);
        }
    }
    if (!acc.testFlag(14)) {
        return nullptr;
    }
    return GfObjUtil::getObj(handle);
}

void GfGameObj::bdatReload() {
    GfGameObj* gameObj = get();
    if (gameObj == nullptr) {
        return;
    }
    for (mm::mtl::FixedList<INOUT, 1024>::iterator it = gameObj->m_inList.begin(); it != gameObj->m_inList.end(); ++it) {
        refreshBdatInOut(*it);
    }
    for (mm::mtl::FixedList<INOUT, 1024>::iterator it = gameObj->m_outList.begin(); it != gameObj->m_outList.end(); ++it) {
        refreshBdatInOut(*it);
    }
    for (ObjList::iterator it = gameObj->m_listEnemy.begin(); it != gameObj->m_listEnemy.end(); ++it) {
        GfObjSetupEnemy* setup = _gfgob::getEnemySetup(*it);
        if (setup != nullptr) {
            SDataEnemy* data = setup->m_sdata;
            GfDataEnemy::setupSDataEnemy(*data, data->m_id, data->m_level);
        }
    }
    for (ObjList::iterator it = gameObj->m_listEnemyBlade.begin(); it != gameObj->m_listEnemyBlade.end(); ++it) {
        GfObjSetupEnemy* setup = _gfgob::getEnemySetup(*it);
        if (setup != nullptr) {
            SDataEnemy* data = setup->m_sdata;
            GfDataEnemy::setupSDataEnemy(*data, data->m_id, data->m_level);
        }
    }
}

void GfGameObj::refreshBdatInOut(INOUT& inout) {
    GfObjAcc acc(inout.m_handle);
    if (acc.getType() == 5) {
        GfObjSetupEnemy* setup = _gfgob::getEnemySetup(inout.m_handle);
        if (setup != nullptr) {
            SDataEnemy* data = setup->m_sdata;
            GfDataEnemy::setupSDataEnemy(*data, data->m_id, data->m_level);
        }
    }
}

int GfGameObj::getObjNumberByEnArrangeId(unsigned int arrangeId) {
    if (arrangeId == 0) {
        return 0;
    }
    int count = 0;
    ObjList* list = getList(5);
    for (ObjList::iterator it = list->begin(); it != list->end(); ++it) {
        DataParamAcc acc(*it);
        if ((acc.isValid() ? acc.getBdatId() : 0) == arrangeId) {
            ++count;
        }
    }
    for (mm::mtl::FixedList<INOUT, 1024>::iterator it = m_inList.begin(); it != m_inList.end(); ++it) {
        DataParamAcc acc((*it).m_handle);
        if (acc.getObjType() == 5 && (acc.isValid() ? acc.getBdatId() : 0) == arrangeId) {
            ++count;
        }
    }
    for (mm::mtl::FixedList<INOUT, 1024>::iterator it = m_outList.begin(); it != m_outList.end(); ++it) {
        DataParamAcc acc((*it).m_handle);
        if (acc.getObjType() == 5 && (acc.isValid() ? acc.getBdatId() : 0) == arrangeId) {
            ++count;
        }
    }
    return count;
}
}  // namespace gf

namespace gf {

void GfGameObjEnemy::leaveEnemyObj(GF_OBJ_HANDLE* handle) {
    DataParamAcc param(handle);
    if (param.getObjType() == 5 && param.isLinkGenus()) {
        GfObjAcc acc(handle);
        if (!acc.isEnemyBlade()) {
            mm::mtl::FixedList<GF_OBJ_HANDLE*, 256>::iterator it = m_enemies.find(handle);
            if (it != m_enemies.end()) {
                m_enemies.erase(it);
            }
            it = m_linkedObjs.find(handle);
            if (it != m_linkedObjs.end()) {
                m_linkedObjs.erase(it);
            }
            unsigned int genus = param.getGenus();
            mm::mtl::FixedList<GINFO, 64>::iterator info =
                m_genusInfos.find_if([genus](const GINFO& entry) { return entry.m_genus == genus; });
            if (m_genusInfos.end() != info) {
                mm::mtl::FixedList<GF_OBJ_HANDLE*, 64>::iterator member = info->m_members->find(handle);
                if (info->m_members->end() != member) {
                    info->m_members->erase(member);
                    if (info->m_members->empty()) {
                        if (info->m_members != nullptr) {
                            delete info->m_members;
                            info->m_members = nullptr;
                        }
                        m_genusInfos.erase(info);
                    }
                    mm::mtl::FixedQueue<Pair, 1024>::iterator last = m_pairs.end();
                    for (mm::mtl::FixedQueue<Pair, 1024>::iterator pair = m_pairs.begin(); pair != last; ++pair) {
                        if ((*pair).m_first == handle || (*pair).m_second == handle) {
                            (*pair).m_first = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
                            (*pair).m_second = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
                        }
                    }
                }
            }
        }
    }
}

}  // namespace gf

// instantiated for gf::GfGameObjEnemy::leaveEnemyObj, gf::GfObjManager::checkTerminate (not written yet)
template mm::mtl::FixedList<gf::GF_OBJ_HANDLE*, 256>::iterator mm::mtl::FixedList<gf::GF_OBJ_HANDLE*, 256>::erase(mm::mtl::FixedList<gf::GF_OBJ_HANDLE*, 256>::iterator);

// instantiated for gf::GfGameObjEnemy::leaveEnemyObj
template mm::mtl::FixedList<gf::GF_OBJ_HANDLE*, 64>::iterator mm::mtl::FixedList<gf::GF_OBJ_HANDLE*, 64>::erase(mm::mtl::FixedList<gf::GF_OBJ_HANDLE*, 64>::iterator);

// instantiated for gf::GfGameObjEnemy::leaveEnemyObj
template mm::mtl::FixedList<gf::GfGameObjEnemy::GINFO, 64>::iterator mm::mtl::FixedList<gf::GfGameObjEnemy::GINFO, 64>::erase(mm::mtl::FixedList<gf::GfGameObjEnemy::GINFO, 64>::iterator);

namespace gf {

GfGameObjEnemy::~GfGameObjEnemy() {}

}  // namespace gf

namespace gf {

bool GfGameObjEnemy::isGenusLink(GF_OBJ_HANDLE* handle) {
    GfGameObjEnemy* enemyObj = get();
    if (enemyObj == nullptr) {
        return false;
    }
    GfObjAcc acc(handle);
    if (acc.isBattle()) {
        return false;
    }
    return enemyObj->m_linkedObjs.find(handle) != enemyObj->m_linkedObjs.end();
}

void GfGameObjEnemy::calcGenusLink(Pair& pair) {
    bool wasLinked = pair.m_linked;
    pair.m_linked = false;
    GfObjAcc first(pair.m_first);
    GfObjAcc second(pair.m_second);
    if (first.m_obj == nullptr || second.m_obj == nullptr) {
        return;
    }
    if (first.isBattle() == second.isBattle()) {
        return;
    }
    if (GfObj* obj = GfObjUtil::getObj(pair.m_first)) {
        GfComBehaviorEnemy* behavior = obj->getComponent<GfComBehaviorEnemy>(gf::GFCOM_SLOT_BEHAVIOR);
        if (behavior != nullptr && behavior->m_triggeredBattle) {
            return;
        }
    }
    if (GfObj* obj = GfObjUtil::getObj(pair.m_second)) {
        GfComBehaviorEnemy* behavior = obj->getComponent<GfComBehaviorEnemy>(gf::GFCOM_SLOT_BEHAVIOR);
        if (behavior != nullptr && behavior->m_triggeredBattle) {
            return;
        }
    }
    DataParamAcc firstParam(pair.m_first);
    DataParamAcc secondParam(pair.m_second);
    if (firstParam.getHp() == 0 || secondParam.getHp() == 0) {
        return;
    }
    float radius = firstParam.getLinkRadius();
    if (radius * radius <= 1e-6f) {
        return;
    }
    const mm::Vec3& to = second.getWorldTransform().position;
    const mm::Vec3& from = first.getWorldTransform().position;
    mm::Vec3 diff = to - from;
    if (diff.x * diff.x + diff.y * diff.y + diff.z * diff.z < radius * radius) {
        GfBdatRsc* bdat = GfBdatRsc::sys();
        if (pair.m_firstBone == -1) {
            pair.m_firstBone = first.getBoneIdx(bdat->getRscEnSearchBaseBone(first.getEnRscId()));
        }
        if (pair.m_secondBone == -1) {
            pair.m_secondBone = second.getBoneIdx(bdat->getRscEnSearchBaseBone(second.getEnRscId()));
        }
        fw::Transform firstBone;
        fw::Transform secondBone;
        if (first.getBoneTransform(firstBone, pair.m_firstBone) && second.getBoneTransform(secondBone, pair.m_secondBone)) {
            fw::TColiCheckResult<256> result;
            fw::ColiCheckConfig config;
            config.m_mask = ~0u;
            config.m_mode = 1;
            config.m_option = false;
            config.m_flags = 9;
            pair.m_linked = !fw::ColiCheck::testLine(result, firstBone.position, secondBone.position, config);
        }
    }
    if (!wasLinked && pair.m_linked) {
        GF_OBJ_HANDLE* handle = first.isBattle() ? pair.m_second : pair.m_first;
        if (m_linkedObjs.end() == m_linkedObjs.find(handle)) {
            m_linkedObjs.push_back(handle);
        }
    }
}

static bool fn_71002B5A34(float angle, mm::Vec3& pos, const GfObjSetupEnemy* setup) {
    float r = mm::normalizeRadian(setup->m_initialRot.y + angle);
    float dist = 3.0f;
    do {
        mm::Vec3 hit;
        mm::Vec3 from = setup->m_initialPos + mm::Vec3(dist * sinf(r), 2.0f, dist * cosf(r));
        if (gf::util::getUnderHitCollision(hit, from, 10.0f)) {
            pos = hit + mm::Vec3(0.0f, 0.01f, 0.0f);
            return true;
        }
        dist -= 0.1f;
    } while (dist >= 0.2f);
    return false;
}

}  // namespace gf
