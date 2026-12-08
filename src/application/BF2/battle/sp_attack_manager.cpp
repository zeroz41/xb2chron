#include "classes/btl/BattleCharacter.h"
#include "classes/btl/SpAttackManager.h"
#include "btl/Utility.h"
#include "classes/btl/BattleCharacter.h"
#include "classes/btl/CharacterManager.h"
#include "classes/btl/SpAttackManager.h"
#include "classes/fw/Camera.h"
#include "classes/fw/CameraManager.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfArtsMovie.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfTrinityAttack.h"
#include "classes/gf/GimmickCamera.h"
#include "classes/gf/SCOM_FADE.h"
#include "mm/Col4.h"
#include "mm/mtl/RTTI.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace btl {

inline void SpAttackManager::PROC_DATA::Reset() {
    if (m_artsMovie) {
        gf::GfArtsMovie::destroy();
        m_artsMovie = nullptr;
    }
    if (m_trinityAttack) {
        gf::GfTrinityAttack::destroy();
        m_trinityAttack = nullptr;
    }
    m_attacker = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    m_partner = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    m_target = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    pad_28 = 0;
    pad_30 = 0;
    pad_38 = 0;
    m_state = 0;
    pad_44 = 0;
    pad_48 = 0;
    pad_4A = 0;
    m_slowId = 0;
    m_slowStep = 0;
    pad_5C_0 = 0;
    pad_5C_1 = 0;
    m_isUpdateAttackData = 0;
    m_progressPair = 0;
    m_progressThird = 0;
    m_isDispThirdChr = 0;
    m_info54 = Info54();
    m_pair51 = Pair51();
    m_phase = 0;
}
SpAttackManager::~SpAttackManager() {}

inline void SpAttackManager::fn_71000ADF00() {
    for (int i = 0; i < 5; i++) {
        m_procs[i].Reset();
    }
    m_procCount = 0;
}

void SpAttackManager::Create() {
#line 152
    SpAttackManager* manager = new (gf::getAllocator(gf::ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) SpAttackManager;
    manager->fn_71000ADF00();
}

void SpAttackManager::Destroy() {
    delete get();
}

void SpAttackManager::NotifyMapChange() { fn_71000ADF00(); }

void SpAttackManager::DeleteCamera(bool interpolate) {
    if (m_camera) {
        float time = interpolate ? m_cameraFrames * (1.0f / 30.0f) : 0.0f;
        fw::CameraManager::get()->m_layers[0].pop(m_camera, time);
        m_camera = nullptr;
        m_cameraWait = 0;
    }
    for (int i = 0; i < 3; i++) {
        gf::GF_OBJ_HANDLE* handle = m_cameraCharas[i];
        BattleCharacter* chara = CharacterManager::get()->GetCharacterConst(handle);
        if (chara) {
            chara->m_spAttackCamera = 0;
        }
        m_cameraCharas[i] = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

void SpAttackManager::PreUpdate(const fw::UpdateInfo& info) {}

void SpAttackManager::Update(const fw::UpdateInfo& info) {
    get()->UpdateProc(info);
}

bool SpAttackManager::MovieProc(PROC_DATA& data) {
    bool result = true;
    int phase = data.m_phase;
    switch (phase) {
    case 1: {
        BattleCharacter* chara = CharacterManager::get()->GetCharacterConst(data.m_partner);
        if (!chara || chara->pad_CD4 < data.m_pair51.pad_0) {
            break;
        }
        if (chara->pad_CD4 == data.m_pair51.pad_0) {
            float limit = data.m_pair51.pad_1 - 6;
            if (chara->GetAnimationFrame() < limit) {
                break;
            }
        }
        gf::SCOM_FADE::create(2, 6, mm::Col4::black);
        phase = 2;
        result = false;
        break;
    }
    case 2: {
        if (gf::GfGameManager::isFading(-1)) {
            result = false;
            break;
        }
        gf::GfArtsMovie* movie = gf::GfArtsMovie::createSiren();
        if (movie) {
            data.m_artsMovie = movie;
            {
                ::mm::mtl::IntrusivePtr<fw::Camera> camera = m_camera;
                if (camera) {
                    ::mm::mtl::rttiCast<gf::GimmickCamera>(camera.get())->setPause(true);
                }
                gf::GfMenuManager::setDispAll(false);
            }
            phase = 3;
            result = false;
            break;
        }
        phase = 5;
        gf::SCOM_FADE::create(2, 5, mm::Col4(mm::Col3::black.r, mm::Col3::black.g, mm::Col3::black.b, 0.0f));
        break;
    }
    case 3:
        if (data.m_artsMovie->getState() < 2) {
            result = false;
            break;
        }
        gf::SCOM_FADE::create(2, 5, mm::Col4(mm::Col3::black.r, mm::Col3::black.g, mm::Col3::black.b, 0.0f));
        phase = 4;
    case 4:
        if (data.m_artsMovie->getState() != 3) {
            result = false;
            break;
        }
        gf::GfArtsMovie::destroy();
        data.m_artsMovie = nullptr;
        {
            ::mm::mtl::IntrusivePtr<fw::Camera> camera = m_camera;
            if (camera) {
                ::mm::mtl::rttiCast<gf::GimmickCamera>(camera.get())->setPause(false);
            }
            gf::GfMenuManager::setDispAll(true);
        }
        phase = 5;
        break;
    }
    data.m_phase = phase;
    return result;
}

inline bool SpAttackManager::PROC_DATA::IsMember(gf::GF_OBJ_HANDLE* handle) const {
    return m_attacker == handle || m_partner == handle || (m_trinityAttack && Utility::IsThirdCharacter(handle));
}

bool SpAttackManager::IsRegister(gf::GF_OBJ_HANDLE* handle) const {
    int count = m_procCount;
    for (int i = 0; i < count; i++) {
        if (m_procs[i].IsMember(handle)) {
            return true;
        }
    }
    return false;
}

void SpAttackManager::NotifyProgress(gf::GF_OBJ_HANDLE* handle, PROGRESS_ID id) {
    int count = m_procCount;
    for (int i = 0; i < count; i++) {
        PROC_DATA& data = m_procs[i];
        if (data.IsMember(handle)) {
            switch (id) {
            case 0:
                if (!data.m_trinityAttack) {
                    data.m_progressPair = 1;
                } else {
                    if (Utility::IsThirdCharacter(handle)) {
                        data.m_progressThird = 1;
                    } else {
                        data.m_progressPair = 1;
                    }
                    if (!data.m_progressPair || !data.m_progressThird) {
                        return;
                    }
                }
                data.m_state = 4;
                break;
            case 2:
                data.m_state = 5;
                break;
            case 3:
                data.m_state = 7;
                break;
            }
            return;
        }
    }
}

void SpAttackManager::FinishUpdateAttackData(gf::GF_OBJ_HANDLE* handle) {
    int count = m_procCount;
    for (int i = 0; i < count; i++) {
        if (m_procs[i].IsMember(handle)) {
            m_procs[i].m_isUpdateAttackData = 0;
            return;
        }
    }
}

unsigned char SpAttackManager::GetSpAttackSlot(gf::GF_OBJ_HANDLE* handle) const {
    int count = m_procCount;
    for (int i = 0; i < count; i++) {
        if (m_procs[i].IsMember(handle)) {
            return m_procs[i].m_info54.m_slot;
        }
    }
    return 0xf;
}

gf::GF_OBJ_HANDLE* SpAttackManager::GetTargetHandle(gf::GF_OBJ_HANDLE* handle) const {
    int count = m_procCount;
    for (int i = 0; i < count; i++) {
        if (m_procs[i].IsMember(handle)) {
            return m_procs[i].m_target;
        }
    }
    return reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
}

bool SpAttackManager::IsLastAttackDriver(gf::GF_OBJ_HANDLE* handle) const {
    bool found = false;
    bool flag;
    int count = m_procCount;
    for (int i = 0; i < count; i++) {
        if (m_procs[i].IsMember(handle)) {
            flag = m_procs[i].m_isLastAttackDriver;
            found = true;
            break;
        }
    }
    return found & flag;
}

bool SpAttackManager::IsDispThirdChr() const {
    bool found = false;
    bool flag;
    for (int i = 0; i < m_procCount; i++) {
        if (m_procs[i].m_trinityAttack) {
            flag = m_procs[i].m_isDispThirdChr;
            found = true;
            break;
        }
    }
    return found && flag;
}

bool SpAttackManager::IsMovie() const {
    for (int i = 0; i < m_procCount; i++) {
        if (m_procs[i].m_phase == 3 || m_procs[i].m_phase == 4) {
            return true;
        }
    }
    return false;
}

}  // namespace btl
