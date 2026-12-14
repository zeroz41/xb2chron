#ifndef CLASSES_EVENT_DOFMANAGER_H
#define CLASSES_EVENT_DOFMANAGER_H
#include "classes/event/IManager.h"
#include "classes/mm/mtl/Singleton.h"

namespace event { enum MSG_TYPE : int; class CharaObj; }

namespace event {
// table 0x7100B3CDC0; base at 0x0 event::IManager, base at 0x8 mm::mtl::Singleton<event::DofManager>
class DofManager : public IManager, public mm::mtl::Singleton<DofManager> {
public:
    // Switch 1: out of line: Singleton<DofManager>::getPtr hands __cxa_atexit its D1 (an alias of a strong D2), which an
    // inline empty destructor would let the optimizer drop (evt_post's entries keep the call)
    // inline on Switch 2: its D0 and thunks follow the unit's last function (emitted with the vtable), D0 inlines
    // the empty body and getPtr's __cxa_atexit registration is gone (the D1 has no code references)
    virtual ~DofManager() {}  // slot 0
    // out of line (0x71000EF0AC; Singleton<DofManager>::getPtr calls it): 0x18 = 1, 0x24/0x34 = 5, 0x30 = 0.1,
    // 0x38 = 0.6, 0x3c = 4, 0x40 = 1, 0x50 = "", the rest 0
    DofManager();
    // evt_post.playDof's entries (the plain and the detailed form)
    void play(int type, int frame);
    void play(int type, float p0, float p1, float p2, float p3, float p4, float p5, int frame, bool flag,
              const char* name);
    void playSimple(int type, int frame);
    // update's focus distance for play's type (static: the type comes in w0, the distance in s0)
    static float calcDist(int type, float dist);
    // render's label for an axis (static: the axis comes in w0)
    static const char* getAxisName(int axis);
    virtual void OnEventProc(event::MSG_TYPE);  // slot 2
    // 1.0.0's clear() (0x71000D88D4) only calls stop()
    void clear();
    void stop();
    void update();
    void render();
    // static (the character comes in x0; calcDist is its caller): the camera eye's distance to the point above
    // the character, scaled by the cosine between that direction and the first camera interface's m_target taken
    // as a direction; the float is not read
    static float calcDistSub(CharaObj* chara, float);

    // named from the ScnRenderDrSysParmAcc setters update() hands them to and EVT_dof's columns stop() reads them
    // from ("dist", "range", "pixel", "lens", "strength", "blend", "pixelLv", "hlv"); not the original's names
    unsigned int pad_10;
    unsigned int m_flags;  // bits 0 and 1 set by play (the name is not the original's)
    int m_type;  // play's type (calcDist's)
    float m_dist;  // play's first float, "dist"
    float m_curDist;  // setDoFDistance's: m_dist, or calcDist of it while flag 2 is set (role)
    float m_range;  // setDoFRange
    bool m_autoFocus;  // setDOFAutoFocus: playSimple sets it, play clears it
    unsigned char pad_29[0x3];
    int m_focusNum;  // the constructor's 0; playSimple's first argument (setDOFFocusNum)
    float m_focusMin;  // the constructor's 0.1; playSimple's "foMin" (setDOFFocusMin)
    float m_pixelRatio;  // setDoFPixlRatio
    float m_lens;  // setDoFLens
    float m_strength;  // setDoFStrength
    float m_blend;  // setDoFBlend
    int m_pixelLv;  // setDofPixlLv (play's frame argument)
    bool m_hlvMode;  // setDofHLvMode
    unsigned char pad_49[0x7];
    const char* m_name;  // play's name
};
}  // namespace event

#endif
