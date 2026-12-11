#ifndef CLASSES_GF_UNIT_71005460A0_H
#define CLASSES_GF_UNIT_71005460A0_H

#include "fw/PadRelay.h"
#include "mm/Vec3.h"
#include "mm/mtl/IntrusivePtr.h"

namespace fw { class Camera; class UpdateInfo; }
namespace mm { namespace mtl { class IAllocator; } }
namespace gf { class GfObj; class GfComAsm; class LipSyncPlugin; class GfWaveBattleObjWatcher; }
namespace gf { class GfWaveBattleMenuContexts; class GfWaveBattleObjListener; }
namespace fw { class Camera; }

namespace gf {

// Switch 2 only (Mercenaries Plus): what a GfWaveBattlePad forwards its pad actions and axes to, one virtual each
// (unit_71005BA290's object hands it to unit_71005455F0's pad list, which keeps it beside the pad). No symbol, RTTI or
// donor names it or its slots: the names below are the actions' and axes' bound names (they are not the original's).
class IGfWaveBattlePadListener {
public:
    // slots 0-1: inline and empty (unit_71005BA290's listener TUnk_E3FDE8 has a bare-return destructor)
    virtual ~IGfWaveBattlePadListener() {}
    virtual void onAttack() = 0;             // slot 2: "attack"
    virtual void onGuard() = 0;              // slot 3: "guard"
    virtual void onRoleArts() = 0;           // slot 4: "role_arts"
    virtual void onSpecialArts() = 0;        // slot 5: "special_arts"
    virtual void onFieldGimmick() = 0;       // slot 6: "field_gimmick"
    virtual void onFeverTime() = 0;          // slot 7: "fever_time"
    virtual void onPause() = 0;              // slot 8: "pause"
    virtual void onChangeCharacterL() = 0;   // slot 9: "change_character_l"
    virtual void onChangeCharacterR() = 0;   // slot 10: "change_character_r"
    virtual void onChangeTargetL() = 0;      // slot 11: "change_target_l"
    virtual void onChangeTargetR() = 0;      // slot 12: "change_target_r"
    virtual void onResetCamera() = 0;        // slot 13: "reset_camera"
    virtual void onResetTarget() = 0;        // slot 14: "reset_target"
    virtual void onHelp() = 0;               // slot 15: "help"
    virtual void onMoveFront(float value) = 0;    // slot 16: axis "move_front"
    virtual void onMoveRight(float value) = 0;    // slot 17: axis "move_right"
    virtual void onCameraFront(float value) = 0;  // slot 18: axis "camera_front"
    virtual void onCameraRight(float value) = 0;  // slot 19: axis "camera_right"
    virtual void onPadEnable() = 0;   // slot 20: unit_7100545F70's switch calls it after binding the pad
    virtual void onPadDisable() = 0;  // slot 21: and this one after unbinding it
};

// Switch 2 only (Mercenaries Plus): a pad relay (0x50 bytes, no table) bound to pad event 5, whose actions and axes
// call its listener. unit_7100545F70's object holds one at 0x8 (allocator from its owner). No symbol, RTTI or donor
// names it (the name is not the original's).
class GfWaveBattlePad : public ::fw::PadRelay {
public:
    explicit GfWaveBattlePad(mm::mtl::IAllocator* allocator);
    ~GfWaveBattlePad();
    // binds pad padNo to event 5 and the actions/axes below, keeping listener
    void fn_71005460E0(int padNo, IGfWaveBattlePadListener* listener);
    // unbinds and drops the listener
    void fn_7100546670();
    // runs the relay (fw::PadRelay::update)
    void fn_71005466A0();

    // the action handlers, one per listener slot (in bind order)
    void fn_7100546450();
    void fn_7100546460();
    void fn_7100546470();
    void fn_7100546480();
    void fn_7100546490();
    void fn_71005464A0();
    void fn_71005464B0();
    void fn_71005464C0();
    void fn_71005464D0();
    void fn_71005464E0();
    void fn_71005464F0();
    void fn_7100546500();
    void fn_7100546510();
    void fn_7100546520();
    // the axis handlers
    void fn_7100546630(float value);
    void fn_7100546640(float value);
    void fn_7100546650(float value);
    void fn_7100546660(float value);

    IGfWaveBattlePadListener* m_listener;  // fn_71005460E0's (the name is not the original's)
};

class GfWaveBattleGameSpeed;
class GfWaveBattleEffectCtrl;

// Switch 2 only (Mercenaries Plus): 0x58 bytes, no table. GfWaveBattleParty's constructor (fn_7100556420) news it at
// its 0x30 with the party's 0x20 and 0x28 objects and three of its arguments; its destructor deletes it. Plays a
// member's arts scene: the "S_brow_arts"/"S_eye_arts" additive states, lip-sync speed and a GimmickCamera pushed on
// the camera manager's first layer. No symbol, RTTI or donor names it (the class and field names are not the
// original's).
class GfWaveBattleArtsScene {
public:
    GfWaveBattleArtsScene(GfWaveBattleGameSpeed* gameSpeed, GfWaveBattleObjWatcher* watcher,
                          GfWaveBattleEffectCtrl* effectCtrl, GfWaveBattleMenuContexts* menuContexts,
                          GfWaveBattleObjListener* listener);
    // pops the camera if one is up
    ~GfWaveBattleArtsScene();
    // starts the scene: keeps the two additive weights (0x48, 0x4C) and withMenu (0x52), finds the object's asm
    // component, ... (not written; time stays in s8 for the rest of its code; the parameter names are not the
    // original's). The wave player's PlayerStateFeverTimeDirection calls it with (false, its m_middle, 0, 0)
    void fn_71005467C0(bool withMenu, float time, float browWeight, float eyeWeight);
    // ends the scene: switches back on what fn_71005467C0 switched off, pops the camera and eases the additive
    // states out; keepMenu skips GfWaveBattleMenuContexts::fn_710055F730
    void fn_7100546B60(bool keepMenu);
    // once per scene: plays the additive states and lip sync at 1 / the update speed
    void fn_7100546D20(const fw::UpdateInfo& info);
    // takes obj as the next scene's object unless a menu is up or one is already waiting
    bool fn_7100546E80(GfObj* obj);
    // drops the waiting object; whether there was one
    bool fn_7100546EE0();
    // whether the scene's camera is up
    bool fn_7100546F00() const;

    GfWaveBattleGameSpeed* m_gameSpeed;
    GfWaveBattleObjWatcher* m_watcher;
    GfWaveBattleEffectCtrl* m_effectCtrl;
    GfWaveBattleMenuContexts* m_menuContexts;
    GfWaveBattleObjListener* m_listener;
    GfObj* m_obj;
    GfComAsm* m_comAsm;
    LipSyncPlugin* m_lipSync;
    mm::mtl::IntrusivePtr<fw::Camera> m_camera;
    float m_browWeight;  // "S_brow_arts" weight (layer 5)
    float m_eyeWeight;   // "S_eye_arts" weight (layer 3)
    bool m_speedApplied;
    bool m_active;
    bool m_withMenu;
};

// the additive state names GfWaveBattleArtsScene plays (lbl_7100E89748, lbl_7100E89750; names proposed)
extern const char* g_waveBattleBrowArts;
extern const char* g_waveBattleEyeArts;

// Switch 2 only (Mercenaries Plus): a formation slot's blade offset (MP_Formation "OffsetBladePosX"/"OffsetBladePosZ",
// y 0) of a formation id; untouched for an id outside the table
mm::Vec3 fn_7100547E10(unsigned int id);
// the MP_Formation "OffsetBladeRotY" of an id in radians, 0 outside the table
float fn_7100547E90(unsigned int id);

}  // namespace gf

#endif
