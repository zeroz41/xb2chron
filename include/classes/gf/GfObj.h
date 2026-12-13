#ifndef CLASSES_GF_GFOBJ_H
#define CLASSES_GF_GFOBJ_H

#include "mm/mtl/RTTI.h"
#include "classes/fw/MessageObject.h"
#include "classes/fw/UpdatableObject.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfComponent.h"

namespace fw { class Message; }
namespace fw { class MessageObject; }
namespace fw { class ObjectEvent; }
namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class GFOBJ_INFO; }
namespace gf { class GfComPropertyEnemy; }
namespace gf { class GfComTransform; }
namespace gf { class GfComBehaviorNpc; }
namespace gf { class GfComBehaviorMob; }
namespace gf { class GfComAsm; }
namespace gf { class GfComEvtAnim; }
namespace gf { class MsgDebugActivateObjectWindow; }
namespace gf { class MsgDebugDeactivateObjectWindow; }

namespace gf {
// table 0x7100B69E08; its fw::MessageObject at 0xE0 (that table: getRTTI, the destructors, recieveMessage)
class GfObj : public ::fw::UpdatableObject, public ::fw::MessageObject {
public:
    GfObj(unsigned int type, const fw::HandlePtr<fw::UpdatableObject>& handle, unsigned int arg);
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0
    virtual ~GfObj();  // slot 1
    virtual void update(fw::UpdateInfo const&);  // slot 4
    virtual void onEvent(fw::ObjectEvent const&);  // slot 5
    virtual bool recieveMessage(fw::MessageObject*, fw::Message&);  // slot 6
    // 1.0.0's (names from its symbols): empty, so recieveMessage inlines them; 3.0.1's linker dropped them
    void procMsgActivateObjectDebugWindow(fw::MessageObject* sender, MsgDebugActivateObjectWindow& msg);
    void procMsgDeactivateObjectDebugWindow(fw::MessageObject* sender, MsgDebugDeactivateObjectWindow& msg);
    // sets or clears m_updateFlags bit 1 and has GfObjUtil::applyExecUpdate decide m_execUpdate again
    void setUpdateComponent(bool on);
    // Switch 2 only: its GFCOM_SLOT_PROPERTY component as a GfComPropertyEnemy, none when the slot is empty or
    // holds another kind; out of line after gf::enemy::StateBattle::CheckReturnHome, which calls it
    GfComPropertyEnemy* fn_710058A500() const;
    // Switch 2 only, the same out of line for other slots (each next to its first caller; Switch 1 inlined them):
    // GFCOM_SLOT_TRANSFORM as a GfComTransform, after btl::EffectObject::SetObject (EffectObject::Update and
    // GfFieldLodColiAnim::PosInfo::updatePopDepopEffect call it)
    GfComTransform* fn_71000A0E50() const;
    // GFCOM_SLOT_BEHAVIOR as a GfComBehaviorMob, after GfAutoTalk::createMenuObj (GfAutoTalk::canDispText calls it)
    GfComBehaviorMob* fn_71002ECA60() const;
    // GFCOM_SLOT_BEHAVIOR as a GfComBehaviorNpc, after GfGameUtil::getUiInfoIconBdatId, which calls it
    GfComBehaviorNpc* fn_710033B440() const;
    // GFCOM_SLOT_ANIM as a GfComAsm, after GfComBehaviorEnemy::execTurnCmdToGoal (TFieldExecCmdTurn<GfComAsm>::update
    // calls it)
    GfComAsm* fn_7100594A50() const;
    // GFCOM_SLOT_ANIM as a GfComEvtAnim, after GfComBehaviorEvent's destructor (TFieldExecCmdTurn<GfComEvtAnim>::update
    // calls it)
    GfComEvtAnim* fn_710059DD10() const;
    static mm::mtl::RTTI m_rtti;
    // (the names below are not the original's)
    GF_OBJ_HANDLE* m_handle;  // its handle: GfObjAcc(GfObj*) looks the object's info up by it
    // its info at GfObjManager (GfObjUtil::applyExecUpdate tests its flags); none at first
    GFOBJ_INFO* m_info;
    unsigned char pad_108[0x8];  // zeroed by the constructor
    // zeroed by the constructor; GfObjAcc::setAttribute/getAttribute write and read it (named after them);
    // GfGameTarget targets only objects with bit 2 set
    unsigned int m_attribute;
    // bit 0: update is running the components' updates; bit 1: setUpdateComponent's switch
    unsigned int m_updateFlags;
    // whether GfObjUpdate::updateComponent runs the components' updates (GfObjUtil::applyExecUpdate sets it)
    bool m_execUpdate;
};

// the speed each model layer is asked to play at (functions and data, by its symbols)
class GfObjLayerSpeed {
public:
    // a layer's request (the struct and field names are not the original's)
    struct Info {
        Info() : m_request(false), m_speed(1.0f) {}
        bool m_request;  // reqApplyModelLayerSpeed sets it, isRequest reads it
        float m_speed;
    };
    static void initialize();
    static void finalize();
    static void reqApplyModelLayerSpeed(unsigned int layer, float speed);
    static bool isRequest(unsigned int layer);
    static float getSpeed(unsigned int layer);
    static void cleanup();
    static Info s_info[32];
};
inline GfObj* GfComponent::getObj() const {
    return static_cast<GfObj*>(m_owner);
}
}  // namespace gf

#endif
