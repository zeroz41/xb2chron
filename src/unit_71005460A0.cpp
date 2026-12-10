#include "classes/gf/unit_71005460A0.h"
#include "classes/gf/GfBdatMP.h"
#include "mm/mtl/Delegate.h"
#include "gf/FileStaticVec3.h"   // Switch 2: this unit constructs its two constants

namespace gf {

GfWaveBattlePad::GfWaveBattlePad(mm::mtl::IAllocator* allocator) : PadRelay(allocator), m_listener(nullptr) {}

GfWaveBattlePad::~GfWaveBattlePad() {}

void GfWaveBattlePad::fn_71005460E0(int padNo, IGfWaveBattlePadListener* listener) {
    m_listener = listener;
    bind(padNo, 5);
    bindAction("attack", this, &GfWaveBattlePad::fn_7100546450);
    bindAction("guard", this, &GfWaveBattlePad::fn_7100546460);
    bindAction("role_arts", this, &GfWaveBattlePad::fn_7100546470);
    bindAction("special_arts", this, &GfWaveBattlePad::fn_7100546480);
    bindAction("field_gimmick", this, &GfWaveBattlePad::fn_7100546490);
    bindAction("fever_time", this, &GfWaveBattlePad::fn_71005464A0);
    bindAction("pause", this, &GfWaveBattlePad::fn_71005464B0);
    bindAction("change_character_l", this, &GfWaveBattlePad::fn_71005464C0);
    bindAction("change_character_r", this, &GfWaveBattlePad::fn_71005464D0);
    bindAction("change_target_l", this, &GfWaveBattlePad::fn_71005464E0);
    bindAction("change_target_r", this, &GfWaveBattlePad::fn_71005464F0);
    bindAction("reset_camera", this, &GfWaveBattlePad::fn_7100546500);
    bindAction("reset_target", this, &GfWaveBattlePad::fn_7100546510);
    bindAction("help", this, &GfWaveBattlePad::fn_7100546520);
    bindAxis("move_front", this, &GfWaveBattlePad::fn_7100546630);
    bindAxis("move_right", this, &GfWaveBattlePad::fn_7100546640);
    bindAxis("camera_front", this, &GfWaveBattlePad::fn_7100546650);
    bindAxis("camera_right", this, &GfWaveBattlePad::fn_7100546660);
}

void GfWaveBattlePad::fn_7100546450() {
    m_listener->onAttack();
}

void GfWaveBattlePad::fn_7100546460() {
    m_listener->onGuard();
}

void GfWaveBattlePad::fn_7100546470() {
    m_listener->onRoleArts();
}

void GfWaveBattlePad::fn_7100546480() {
    m_listener->onSpecialArts();
}

void GfWaveBattlePad::fn_7100546490() {
    m_listener->onFieldGimmick();
}

void GfWaveBattlePad::fn_71005464A0() {
    m_listener->onFeverTime();
}

void GfWaveBattlePad::fn_71005464B0() {
    m_listener->onPause();
}

void GfWaveBattlePad::fn_71005464C0() {
    m_listener->onChangeCharacterL();
}

void GfWaveBattlePad::fn_71005464D0() {
    m_listener->onChangeCharacterR();
}

void GfWaveBattlePad::fn_71005464E0() {
    m_listener->onChangeTargetL();
}

void GfWaveBattlePad::fn_71005464F0() {
    m_listener->onChangeTargetR();
}

void GfWaveBattlePad::fn_7100546500() {
    m_listener->onResetCamera();
}

void GfWaveBattlePad::fn_7100546510() {
    m_listener->onResetTarget();
}

void GfWaveBattlePad::fn_7100546520() {
    m_listener->onHelp();
}

void GfWaveBattlePad::fn_7100546630(float value) {
    m_listener->onMoveFront(value);
}

void GfWaveBattlePad::fn_7100546640(float value) {
    m_listener->onMoveRight(value);
}

void GfWaveBattlePad::fn_7100546650(float value) {
    m_listener->onCameraFront(value);
}

void GfWaveBattlePad::fn_7100546660(float value) {
    m_listener->onCameraRight(value);
}

void GfWaveBattlePad::fn_7100546670() {
    unbind();
    m_listener = nullptr;
}

void GfWaveBattlePad::fn_71005466A0() {
    update();
}

mm::Vec3 fn_7100547E10(unsigned int id) {
    GfBdatMP* bdat = GfBdatMP::sys();
    mm::Vec3 offset;
    if (id >= bdat->fn_71002379E0() && id < bdat->fn_71002379F0()) {
        offset.x = bdat->fn_7100237A30(id);
        offset.z = bdat->fn_7100237A50(id);
        offset.y = 0.0f;
    }
    return offset;
}

float fn_7100547E90(unsigned int id) {
    GfBdatMP* bdat = GfBdatMP::sys();
    float rot = 0.0f;
    if (id >= bdat->fn_71002379E0() && id < bdat->fn_71002379F0()) {
        rot = bdat->fn_7100237A40(id) * 0.017453292f;
    }
    return rot;
}

}  // namespace gf
