#ifndef CLASSES_GF_GFCOMPONENT_H
#define CLASSES_GF_GFCOMPONENT_H

#include "mm/mtl/RTTI.h"
#include "classes/fw/ComponentObject.h"
namespace fw { class Message; }
namespace fw { class MessageObject; }

namespace gf {
class GfObj;
class GfComEnvSensor;
class GfComTransform;
class GfComPropertyPc;
// table none (its derived classes')
class GfComponent : public ::fw::ComponentObject {
public:
    virtual const mm::mtl::RTTI* getRTTI() const = 0;  // slot 0
    virtual ~GfComponent() {}  // slot 1: inline (no symbol; a derived destructor calls none)
    virtual void changeLayer(unsigned int, unsigned int) = 0;  // slot 3
    // slot 4: inline (gf_movie_manager.cpp holds the copy the linker kept, from GfComAnimation's table)
    virtual bool recieveMessage(fw::MessageObject*, fw::Message&) { return false; }
    // the object holding it: m_owner as the GfObj it is (inline, defined in GfObj.h; the name is not the original's)
    GfObj* getObj() const;
    // Switch 2 only: the owner's environment sensor (its GFCOM_SLOT_ENV_SENSOR component as a GfComEnvSensor, none
    // when the slot is empty or holds another kind). Out of line after gf::pc::StateBattleActionBase::Update, called
    // with a behavior there and a property by TaskFieldCheckWarpBattleWaterDead::update; Switch 1 inlined it.
    GfComEnvSensor* fn_71005D13A0() const;
    // Switch 2 only: the same for the owner's GFCOM_SLOT_TRANSFORM component as a GfComTransform, out of line next to it
    GfComTransform* fn_71005D1400() const;
    // Switch 2 only: the same for the owner's GFCOM_SLOT_PROPERTY component as a GfComPropertyPc, out of line
    // after gf::pc::StateBattleBase::GetProperty; StateBattleActionBase::Update calls it with its behavior
    GfComPropertyPc* fn_71005D0AE0() const;
    static mm::mtl::RTTI m_rtti;  // the base every component's m_rtti names (defined by GfObjAlpha's unit)
};
}  // namespace gf

#endif
