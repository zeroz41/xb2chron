#ifndef GF_GFGAMEDEPOPMETER_H
#define GF_GFGAMEDEPOPMETER_H

#include "mm/Vec3.h"
#include "mm/mtl/IntrusiveList.h"

namespace gf { class GF_OBJ_HANDLE; }

namespace gf {
// no table: one object's depop meter, a node of GfGameDepopMeterManager's list (create unlinks it from the
// manager's list first); the field names are not the original's. Its size is not proven (0x41 bytes are used)
class GfGameDepopMeter : public ::mm::mtl::IntrusiveListNodeBase {
public:
    // what create takes (GfComBehaviorNpc::setup builds one on the stack); the field names are not the original's
    struct CreateInfo {
        GF_OBJ_HANDLE* m_handle;  // create keeps it as m_handle
        bool pad_8;               // create keeps it as m_destroyOnHit
    };
    explicit GfGameDepopMeter(const CreateInfo* info);
    ~GfGameDepopMeter() { dispose(); }
    void create(const CreateInfo& info);
    void dispose();
    void update(float deltaTime);

    GF_OBJ_HANDLE* m_handle;  // -1 without one
    bool m_destroyOnHit;  // CreateInfo's flag (true at first): update destroys the object when its test hits
    unsigned char pad_19[0x7];
    bool m_enabled;  // update tests only while it is set; GfComBehaviorNpc clears it while the player talks
    unsigned char pad_21[0xF];
    mm::Vec3 m_lastPos;  // zero at first: update tests the line from it to the object's position, then stores it
    bool m_hit;          // whether update's last test hit a character
    unsigned char pad_41[0xF];
};
}  // namespace gf

#endif
