#include "classes/gf/GfStateBase.h"
#include "classes/gf/enemy/StateBattleBase.h"
#include "classes/gf/enemy/StateBattleActionBase.h"
#include "classes/gf/enemy/StateBattle.h"
#include "classes/gf/enemy/StateFieldHome.h"
#include "classes/gf/enemy/StateFieldSquadMember.h"
#include "classes/btl/BattleCharacter.h"
#include "classes/gmk/AGmkBase.h"
#include "classes/gf/GfComBehaviorEnemy.h"
#include "classes/gf/enemy/StateFieldWalk.h"
#include "classes/gf/enemy/StateFieldAreaWalk.h"
#include "classes/gf/enemy/StateFieldBlade.h"
#include "classes/gf/enemy/StateFieldSpawn.h"
#include "classes/gf/GfObj.h"
#include "classes/btl/CharacterManager.h"
#include "classes/fw/UpdatableObject.h"
#include "classes/gf/GfComPropertyEnemy.h"
#include "gf/MsgObjectNotifyAsmCallback.h"
#include "fw/Message.h"
#include "fw/UpdateInfo.h"
#include "classes/gf/enemy/StateFieldIdle.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfObjSetupEnemy.h"
#include "gf/GfObjAcc.h"
#include "classes/fw/Camera.h"
#include "btl/siren_battle_manager.h"
#include "ml/MTRand.h"
#include "math.h"
#include "classes/gf/GfDataBdat.h"
#include "plugin/Bdat.h"
#include "gf/GfObjInfo.h"
#include <string.h>
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {
namespace enemy {

// the command enter starts by the state's ID, unless the previous state was 4 or 5 (lbl_7100B65C88; the name is not
// the original's)
static StateFieldIdle::StateName s_idleCmdNames[5] = {
    {1, "C_idle"}, {2, "C_uniqueA"}, {3, "C_uniqueB"}, {4, "C_specialA_00"}, {5, "C_specialB_00"}};

// the actMove column (BDAT 0x6e) enter reads the idle time from by the state's ID (lbl_7100B65CD8; the name is not
// the original's)
static StateFieldIdle::StateName s_idleTimeColumns[5] = {
    {1, "IDL_Time"}, {2, nullptr}, {3, nullptr}, {4, "ExIDL1_Time"}, {5, "ExIDL2_Time"}};

void StateFieldSpawn::enter(GfComBehaviorEnemy* owner, ai::State*) { owner->disposeMenuObj(); }

void StateFieldSpawn::leave(GfComBehaviorEnemy* owner, ai::State*) { owner->createMenuObj(); }

void StateFieldSpawn::update(GfComBehaviorEnemy* owner, const fw::UpdateInfo&) {
    bool isIdle = true;
    if (GfComAsm* asmCom = owner->m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM)) {
        if (const char* name = asmCom->getStateName(AnimLayer(0))) {
            isIdle = strcmp(name, "S_idle") == 0;
        }
    }
    if (btl::SirenBattleManager::sys()->m_isSirenBattleRunning &&
        mm::mtl::rttiCast<GfObjSetupEnemy>(GfObjManager::getObjInfo(owner->getObj()->m_handle)->m_setup)
            ->m_isBattleOnPop) {
        const char* name;
        float time;
        if (!isIdle) {
            GfComAsm* asmCom = owner->m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
            if (asmCom == nullptr) {
                return;
            }
            name = asmCom->getStateName(AnimLayer(0));
            time = asmCom->getLocalTime(AnimLayer(0));
            if (!(time >= 0.0f)) {
                return;
            }
        } else {
            if (m_isForcedOnce) {
                return;
            }
            m_isForcedOnce = true;
            time = 3.40282347e+38f;
            name = nullptr;
        }
        GfObjAcc acc(owner->getObj()->m_handle);
        unsigned int bdatId = acc.getBdatId();
        btl::SirenBattleManager::sys()->NotifySpawnAnimation(bdatId, time, name);
        return;
    }
    if (!isIdle) {
        return;
    }
    if (owner->m_popToField) {
        requestState(owner->getNextFieldStateId());
    } else {
        requestState(1);
    }
}

}}
