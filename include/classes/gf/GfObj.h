#ifndef CLASSES_GF_GFOBJ_H
#define CLASSES_GF_GFOBJ_H

#include "mm/mtl/RTTI.h"
#include "classes/fw/MessageObject.h"
#include "classes/fw/UpdatableObject.h"

namespace fw { class Message; }
namespace fw { class MessageObject; }
namespace fw { class ObjectEvent; }
namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class GFOBJ_INFO; }
namespace gf { class MsgDebugActivateObjectWindow; }
namespace gf { class MsgDebugDeactivateObjectWindow; }

namespace gf {
// the slots of an object's components (fw::UpdatableObject::m_components) by the component class each holds (the
// names are not the original's). SW2 has one more kind at 5: the slots from 5 on are one higher there
// (CharaWalkPos::term reads GfComEvtAnim's at 0x48 and GfComPropertyEvent's at 0x68, AttachUtil::setMount
// GfComEffectCaster's at 0x78, the gimmicks' GfComBehavior* at 0x70; WriteBackChrCollisionFlag GfComCollider's at 0x58)
enum GfComSlot : unsigned int {
    GFCOM_SLOT_TRANSFORM = 0,
    GFCOM_SLOT_MODEL = 1,
    GFCOM_SLOT_ANIM = 2,
    GFCOM_SLOT_IK = 3,
    GFCOM_SLOT_COLLIDER = 4,
#ifdef XC2_SW2
    GFCOM_SLOT_PROPERTY = 6,
    GFCOM_SLOT_BEHAVIOR = 7,
    GFCOM_SLOT_EFFECT_CASTER = 8,
#else
    GFCOM_SLOT_PROPERTY = 5,
    GFCOM_SLOT_BEHAVIOR = 6,
    GFCOM_SLOT_EFFECT_CASTER = 7,
#endif
};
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
    static mm::mtl::RTTI m_rtti;
    // (the names below are not the original's)
    GF_OBJ_HANDLE* m_handle;  // its handle: GfObjAcc(GfObj*) looks the object's info up by it
    // its info at GfObjManager (GfObjUtil::applyExecUpdate tests its flags); none at first
    GFOBJ_INFO* m_info;
    unsigned char pad_108[0x8];  // zeroed by the constructor
    // zeroed by the constructor; GfGameTarget targets only objects with bit 2 set
    unsigned int pad_110;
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
}  // namespace gf

#endif
