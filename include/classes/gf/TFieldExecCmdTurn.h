#ifndef CLASSES_GF_TFIELDEXECCMDTURN_H
#define CLASSES_GF_TFIELDEXECCMDTURN_H

#include "classes/gf/TFieldExecCmd.h"

namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class GfComTransform; }

namespace gf {
// table none; a field turn: turns an object toward a target through a field command its animation component
// (T: GfComEvtAnim) executes (GfComBehaviorEvent holds one at 0xa0). 0x70 bytes. The field names are not the
// original's.
template <typename T>
class TFieldExecCmdTurn {
public:
    // what create takes (the destructor resets it to these values)
    struct CreateInfo {
        CreateInfo()
            : handle(reinterpret_cast<GF_OBJ_HANDLE*>(-1)), m_angle(0.0f), m_dirCurve(0.785398185f), pad_10(1.57079637f),
              pad_14(1.0f), pad_18(0.0f) {}
        // a turn of the object by angle (GfComBehaviorMob::execTurnCmdToPos)
        CreateInfo(GF_OBJ_HANDLE* handle_, float angle)
            : handle(handle_), m_angle(angle), m_dirCurve(0.785398185f), pad_10(1.57079637f), pad_14(1.0f), pad_18(0.0f) {}
        GF_OBJ_HANDLE* handle;
        // the angle to turn the object to (the constructor's angle; the behaviors' execTurnCmd add their rotY to the
        // steer's current angle; the name is not the original's)
        float m_angle;
        // GfComBehaviorEnemy::execTurnCmd passes its field's m_dirCurve (the name is not the original's)
        float m_dirCurve;
        float pad_10;
        float pad_14;
        float pad_18;  // GfComBehaviorNpc::execTurnCmd stores its float fourth argument in it
    };

    TFieldExecCmdTurn() : pad_58(0.0f), pad_5c(1.0f), pad_60(false), pad_64(0.0f), pad_68(0), m_turnEnd(false) {}
    ~TFieldExecCmdTurn() { clear(); }
    // forgets the turn (inline: the destructor inlines it)
    void clear() {
        m_turnEnd = false;
        pad_60 = false;
        pad_64 = 0.0f;
        m_cmd.m_executed = false;
        m_cmd.clear();
        m_info = CreateInfo();
    }
    void create(const CreateInfo& info);
    void update(float dt);
    void applyDeltaRotY(GfComTransform& transform, float delta);

    CreateInfo m_info;
    TFieldExecCmd<T> m_cmd;
    float pad_58;
    float pad_5c;
    bool pad_60;
    float pad_64;  // applyDeltaRotY divides pad_58 by it
    int pad_68;
    bool m_turnEnd;  // set once the turn is done (GfGameUtil::isTurnEnd returns it)
};
}  // namespace gf

#endif
