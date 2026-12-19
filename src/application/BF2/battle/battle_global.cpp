#include "classes/btl/BattleGlobal.h"
#include "classes/btl/BattleGlobal.h"
#include "classes/btl/BattleGlobal.h"
#include "classes/btl/CharacterParameter.h"
#include "classes/btl/CharacterParameter.h"
#include "classes/btl/CharacterManager.h"
#include "classes/btl/CharacterManager.h"
#include "classes/btl/DataManager.h"
#include "classes/btl/ShakeCameraManager.h"
#include "gf/GfMenuObjUtil.h"
#include "classes/gf/GfAllocator.h"
#include "classes/btl/UIManager.h"
#include "classes/btl/ChainAttackManager.h"
#include "classes/gf/GfGameParty.h"
#include "classes/gf/GfDataBdat.h"
#include "gf/GfGameUtil.h"
#include "mm/mtl/FixStr.h"
#include "plugin/Bdat.h"
#include "classes/ai/AiScriptManager.h"
#include "classes/gf/GfScriptManager.h"
#include "classes/gf/GfGameManager.h"
#include "classes/btl/TalkManager.h"
#include "classes/btl/BattleCharacter.h"
#include "btl/Misc.h"
#include "classes/fw/EffectManager.h"
#include "classes/gf/GfComEffectCaster.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfComDynamics.h"
#include "classes/btl/ShakeCameraElementRandom.h"
#include "classes/btl/ShakeCameraElementCameraAxis.h"
#include "classes/gf/GfMenuObjVision.h"
#include "classes/fw/CameraManager.h"
#include "btl/Utility.h"
#include "classes/gf/GfSound.h"
#include "ml/MTRand.h"
#include "classes/fw/ParamManager.h"
#include "classes/gf/FusionComboCamera.h"
#include <math.h>
#include "mm/Math.h"
#include "classes/btl/BtlSystemBalanceAccess.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace btl {

void BattleGlobal::Initialize() {
    m_challengeAnySuccess = gf::GfGameManager::isGameTypeIra();
    m_mapChangeFlags = 0;
    m_slowProc.clear();
    m_timeScale = 1.0f;
    m_initScale = 1.0f;
    m_shakeCamera = new (gf::getAllocator(gf::ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ShakeCameraManager();
    unsigned char* buffFp = gf::GfDataBdat::getFP(gf::BDAT_BTL_Buff);
    int buffTop = Bdat::getIdTop(buffFp);
    int buffCount = Bdat::getIdCount(buffFp);
    unsigned long mask = 0;
    for (int id = buffTop; id < buffTop + buffCount; id++) {
        if (!Bdat::getFlagVal(buffFp, "Flag", id, "Buff")) {
            int bit = id - buffTop;
            if (bit >= 64) {
                break;
            }
            mask |= 1ULL << bit;
        }
    }
    m_debuffMask = mask;
    InitializeNormalAttackArtsID();
    InitializeIraTalentArtsID();
    InitializeElementalComboFlowData();
    unsigned char* condFp = gf::GfDataBdat::getFP(gf::BDAT_BTL_Condition);
    int condTop = Bdat::getIdTop(condFp);
    int condCount = Bdat::getIdCount(condFp);
    if (condCount >= 1) {
        int end = condTop + condCount;
        unsigned short* params = &pad_8374[9];
        for (int id = condTop; id < end; id++) {
            params[id] = Bdat::getValCheck(condFp, "Param01", id, 2);
        }
    }
    SetupDifficultyData(static_cast<BTL_DIFFICULTY>(1));
}

void BattleGlobal::SetupDifficultyData(BTL_DIFFICULTY difficulty) {
    if (pad_bit1) {
        return;
    }
    if (pad_5c54 == difficulty) {
        if (difficulty != 4) {
            return;
        }
        if (++pad_5c55 < 37) {
            return;
        }
    }
    pad_5c54 = difficulty;
    pad_5c04 = gf::GfGameManager::getBtlDifParam(1) * 0.01f;
    pad_5c08 = gf::GfGameManager::getBtlDifParam(2) * 0.01f;
    pad_5c0c = gf::GfGameManager::getBtlDifParam(3) * 0.01f;
    pad_5c10 = gf::GfGameManager::getBtlDifParam(4) * 0.01f;
    pad_5c14 = gf::GfGameManager::getBtlDifParam(5) * 0.01f;
    pad_5c18 = gf::GfGameManager::getBtlDifParam(11) * 0.01f;
    pad_5c56 = gf::GfGameManager::getBtlDifParam(12) > 1;
    m_partyGaugeRate = gf::GfGameManager::getBtlDifParam(6) * 0.01f;
    pad_5c20 = gf::GfGameManager::getBtlDifParam(7) * 0.01f;
    pad_5c24 = gf::GfGameManager::getBtlDifParam(8) * 0.01f;
    m_chainDamageRateScale = gf::GfGameManager::getBtlDifParam(9) * 0.01f;
    pad_5c2c = gf::GfGameManager::getBtlDifParam(10);
    switch (difficulty) {
    case 0:
        pad_5c50 = BtlSystemBalanceAccess::sys()->pad_118 * 0.01f;
        break;
    case 2:
        pad_5c50 = BtlSystemBalanceAccess::sys()->pad_11a * 0.01f;
        break;
    case 3:
        pad_5c50 = BtlSystemBalanceAccess::sys()->pad_11c * 0.01f;
        break;
    default:
        pad_5c50 = 1.0f;
        break;
    }
    pad_5c14 = pad_5c14 <= 1e-06f ? 0.0f : 1.0f / pad_5c14;
    pad_5c18 = pad_5c18 <= 1e-06f ? 0.0f : 1.0f / pad_5c18;
    pad_5c57 = pad_5c04 < 1.0f;
    pad_5c58 = pad_5c04 <= 1.0f;
    if (pad_5c04 < 1.0f) {
        pad_5c30 = 1.0f;
        pad_5c34 = 0.0f;
        pad_5c38 = 0.0f;
        pad_5c3c = 0.0f;
        pad_5c40 = 1.0f;
        pad_5c44 = 1.0f;
        pad_5c48 = 1.0f;
        m_statusEnhanceRate = 1.0f;
    } else {
        float rate = pad_5c04;
        pad_5c30 = rate > 2.0f ? 2.0f : rate;
        pad_5c34 = ::mm::clamp(200.0f * rate * rate * rate, 200.0f, 1500.0f);
        pad_5c38 = ::mm::clamp(0.3f * rate * rate, 0.3f, 0.72f);
        float over = rate - 1.0f;
        pad_5c3c = 0.3f * over * over + 0.35f;
        pad_5c40 = 0.962f / powf(rate, 0.03f);
        pad_5c44 = ::mm::clamp(-0.2f * pad_5c04 + 1.0f, 0.5f, 0.8f);
        pad_5c48 = -0.175f * over + 1.0f;
        m_statusEnhanceRate = 1.0f;
        if (!pad_5c58) {
            m_statusEnhanceRate = 0.1f * pad_5c04 + 1.0f;
        }
    }
    pad_5c55 = 0;
}

void BattleGlobal::PreUpdate(const fw::UpdateInfo& info) {
    sys()->PreUpdateProc(info);
}

bool BattleGlobal::IsEnableBattle() const {
    return !gf::GfGameManager::isBattleStop();
}

void BattleGlobal::SetPause(int kind, bool pause) {
    int byte = kind >> 3;
    int bit = kind & 7;
    unsigned char flags = m_pause[byte];
    m_pause[byte] = pause ? flags | (1 << bit) : flags & ~(1 << bit);
}

bool BattleGlobal::IsPlayerAutoOperate() const {
    return m_validAutoMode && m_playerAutoOperate;
}

void BattleGlobal::SetElementalComboImmortal(gf::GF_OBJ_HANDLE* handle) {
    m_elementalCombo.m_immortal = handle;
}

void BattleGlobal::Update(const fw::UpdateInfo& info) {
    sys()->UpdateProc(info);
}

void BattleGlobal::UpdateUniteComboDirection(const fw::UpdateInfo& info) {
    if (pad_5d08 == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    if (!m_uniteComboStarted) {
        if (pad_bit12) {
            return;
        }
        if (m_elementalCombo.m_camera) {
            return;
        }
        m_uniteComboStartWait += info.m_deltaTime;
        if (m_uniteComboStartWait >= 6.0f) {
            StartUniteComboDirection();
        }
        return;
    }
    float addFrame = info.m_frameTime * 30.0f;
    m_uniteComboFrame += addFrame;
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_BTL_UCDirect);
    unsigned char row = pad_5d3d;
    float frames[3] = {static_cast<float>(Bdat::getValCheckU8(fp, "UIStartf", row)),
                       static_cast<float>(Bdat::getValCheckU8(fp, "UIEndf", row)),
                       static_cast<float>(Bdat::getValCheckU8(fp, "Voicef", row))};
    frames[1] += frames[0];
    for (int i = 0; i < 3; i++) {
        unsigned char bit = 1 << i;
        if (bit & m_uniteComboSteps) {
            continue;
        }
        if (m_uniteComboFrame < frames[i]) {
            continue;
        }
        if (i == 0) {
            if (Bdat::getValCheckU8(fp, "Camera", row) == 0) {
                if (BattleCharacter* chr = CharacterManager::sys()->GetCharacterConst(pad_5d08)) {
                    if (const CharacterParameter* param = chr->GetCharacterParameterConst(true)) {
                        mm::Vec3 pos;
                        Misc::GetObjectTransform(pad_5d08, pos, Misc::TRANS_TYPE_POS);
                        pos.y += param->m_dispHeight;
                        UIManager::sys()->DispUniteComboUI(pos, pad_5d3a, pad_5d3b);
                    }
                }
            } else {
                UIManager::sys()->DispUniteComboUI(pad_5d3a, pad_5d3b, pad_5d32, pad_5d34, pad_5d36, pad_5d38_0,
                                                   pad_5d38_5, pad_5d38_10);
            }
        } else if (i == 2) {
            TalkManager::sys()->PlayNarrationVoice(static_cast<TalkManager::NARRATION_TYPE>(1), pad_5d3b, pad_5d3a);
        }
        m_uniteComboSteps |= bit;
    }
    if (m_uniteComboCamera) {
        gf::FusionComboCamera* camera = ::mm::mtl::rttiCast<gf::FusionComboCamera>(m_uniteComboCamera.get());
        if (!camera->isPlayEnd()) {
            return;
        }
        m_uniteComboWait -= info.m_frameTime;
        if (!(m_uniteComboWait <= 0.0f)) {
            return;
        }
    } else if (GetSlowProcData(pad_5d20) != nullptr) {
        return;
    }
    if (pad_5d3c >= 3) {
        Utility::SomebodyPraise(pad_5d30, false, false);
    }
    DeleteUniteComboDirection();
}

void BattleGlobal::StartUniteComboDirection() {
    if (m_uniteComboStarted) {
        return;
    }
    BattleCharacter* chara = CharacterManager::sys()->GetCharacterConst(pad_5d30);
    if (chara == nullptr) {
        DeleteUniteComboDirection();
        return;
    }
    DeleteElementalComboCamera();
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_BTL_UCDirect);
    unsigned char row = pad_5d3d;
    gf::GF_OBJ_HANDLE* from;
    gf::GF_OBJ_HANDLE* target;
    gf::FusionComboCamera::Mode mode;
    bool camera = true;
    unsigned char type = Bdat::getValCheckU8(fp, "Camera", row);
    if (type == 1) {
        from = chara->m_handle;
        target = pad_5d08;
        mode = static_cast<gf::FusionComboCamera::Mode>(0);
    } else if (type == 2) {
        from = pad_5d08;
        target = pad_5d08;
        mode = static_cast<gf::FusionComboCamera::Mode>(1);
    } else {
        camera = false;
    }
    if (camera) {
        ::mm::mtl::IntrusivePtr<fw::Camera> cam = gf::FusionComboCamera::create(from, target, mode);
        if (cam) {
            fw::CameraManager::get()->m_layers[0].push(cam, 0.0f);
            m_uniteComboCamera = cam;
            m_uniteComboWait = Bdat::getValCheckU8(fp, "Waitf", row) * (1.0f / 30.0f);
            if (BattleCharacter* chr = CharacterManager::sys()->GetCharacterConst(target)) {
                chr->pad_EF5_0 = true;
                pad_5d10 = target;
            }
        }
    }
    float rate = fmaxf(Bdat::getValCheckU8(fp, "Slow", row) * 0.01f, 0.01f);
    int frames = Bdat::getValCheckU8(fp, "Slowf", row);
    if (frames == 0 && !m_uniteComboCamera) {
        frames = Bdat::getValCheckU8(fp, "Waitf", row);
    }
    float time = -1.0f;
    if (frames != 0) {
        time = frames * (1.0f / 30.0f);
    }
    pad_5d20 = RegisterSlow(rate, time, 0.0f);
    m_uniteComboStarted = 1;
}

void BattleGlobal::DeleteUniteComboDirection() {
    if (m_uniteComboCamera) {
        fw::CameraManager::get()->m_layers[0].pop(m_uniteComboCamera, 0.0f);
        m_uniteComboCamera = nullptr;
    }
    if (BattleCharacter* chr = CharacterManager::sys()->GetCharacterConst(pad_5d10)) {
        chr->pad_EF5_0 = false;
    }
    if (pad_5d20 != 0) {
        DeleteSlow(pad_5d20);
    }
    pad_5d08 = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    pad_5d10 = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    m_uniteComboCamera = nullptr;
    pad_5d20 = 0;
    m_uniteComboFrame = 0;
    m_uniteComboWait = 0;
    m_uniteComboStartWait = 0;
    pad_5d30 = -1;
    pad_5d32 = 0;
    pad_5d34 = 0;
    pad_5d36 = 0;
    pad_5d38_0 = 0;
    pad_5d38_5 = 0;
    pad_5d38_10 = 0;
    pad_5d3a = 0;
    pad_5d3b = 0;
    pad_5d3c = 0;
    pad_5d3d = 0;
    m_uniteComboSteps = 0;
    m_uniteComboStarted = 0;
}

void BattleGlobal::PlayJingle(JINGLE_TYPE type) {
    StopJingle(true);
    if (gf::GfSound* sound = gf::GfSound::get()) {
        if (m_jingleHandle == reinterpret_cast<gf::GF_SE_CATEGORY_HANDLE*>(-1)) {
            m_jingleHandle = sound->createCategoryHandle();
            if (m_jingleHandle == reinterpret_cast<gf::GF_SE_CATEGORY_HANDLE*>(-1)) {
                return;
            }
        }
        sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(1), 0.0f, 0.7f);
        sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(4), 0.0f, 0.7f);
        sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(5), 0.0f, 0.7f);
        sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(6), 0.0f, 0.7f);
        sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(7), 0.0f, 0.7f);
        sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(8), 0.0f, 0.7f);
        sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(13), 0.0f, 0.7f);
        sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(14), 0.0f, 0.7f);
        m_jingleType = type;
        m_jingleState = 1;
    }
}

void BattleGlobal::StopJingle(bool clear) {
    if (gf::GfSound* sound = gf::GfSound::get()) {
        if (m_jingleSound.isValid()) {
            if (sound->isPlaying(m_jingleSound)) {
                sound->stopBgm(m_jingleSound, 0.13333334f);
            }
            m_jingleSound.clear();
            CharacterManager::sys()->SetupBGM(true, false);
        }
        if (m_jingleHandle != reinterpret_cast<gf::GF_SE_CATEGORY_HANDLE*>(-1)) {
            sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(1), 1.0f, 0.7f);
            sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(4), 1.0f, 0.7f);
            sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(5), 1.0f, 0.7f);
            sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(6), 1.0f, 0.7f);
            sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(7), 1.0f, 0.7f);
            sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(8), 1.0f, 0.7f);
            sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(13), 1.0f, 0.7f);
            sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(14), 1.0f, 0.7f);
        }
    }
    if (clear) {
        m_jingleSound.clear();
        m_jingleType = JINGLE_TYPE(0);
        m_jingleState = 0;
        pad_5c90 = 0;
    }
}

void BattleGlobal::FinalizeJingle() {
    if (m_jingleHandle != reinterpret_cast<gf::GF_SE_CATEGORY_HANDLE*>(-1)) {
        if (gf::GfSound* sound = gf::GfSound::get()) {
            sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(1), 1.0f, 0.7f);
            sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(4), 1.0f, 0.7f);
            sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(5), 1.0f, 0.7f);
            sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(6), 1.0f, 0.7f);
            sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(7), 1.0f, 0.7f);
            sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(8), 1.0f, 0.7f);
            sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(13), 1.0f, 0.7f);
            sound->setCategoryVolume(m_jingleHandle, fw::SoundCategory(14), 1.0f, 0.7f);
            sound->releaseCategoryHandle(m_jingleHandle);
            m_jingleHandle = reinterpret_cast<gf::GF_SE_CATEGORY_HANDLE*>(-1);
        }
    }
    m_jingleSound.clear();
    m_jingleType = JINGLE_TYPE(0);
    m_jingleState = 0;
    pad_5c90 = 0;
    m_jingleRequest = 0;
}

void BattleGlobal::SpeakFutureViewVoice(int trigger, int kind) {
    BattleCharacter* control = CharacterManager::sys()->GetControlCharacter();
    if (control == nullptr) {
        return;
    }
    int voices[2];
    int num = 0;
    {
        mm::mtl::FixedVector<unsigned char, CharacterManager::CHARACTER_NUM> list;
        Utility::GetCharacterList(list, control->m_handle, static_cast<Utility::CHECK_CHR_NUM_MODE>(1), 0x13);
        if (list.empty()) {
            return;
        }
        CharacterManager* manager = CharacterManager::sys();
        if (kind != 1 && kind != 2) {
            for (unsigned char index : list) {
                BattleCharacter* chr = manager->GetCharacterConst(index);
                if (chr->m_bdatID == 0x452) {
                    voices[num++] = chr->m_voiceIndex;
                }
            }
        } else {
            for (unsigned char index : list) {
                BattleCharacter* chr = manager->GetCharacterConst(index);
                if (chr->m_bdatID == 0x452 || chr->m_bdatID == 0x453) {
                    voices[num++] = chr->m_voiceIndex;
                }
            }
        }
    }
    if (num > 0) {
        int voice = voices[0];
        if (num != 1) {
            voice = voices[ml::mtRand(num)];
        }
        TalkManager::sys()->NotifyTrigger(voice, static_cast<TalkManager::TRIGGER>(trigger), kind, 0);
    }
}

void BattleGlobal::PostUpdate(const fw::UpdateInfo& info) {
    sys()->PostUpdateProc(info);
}

void BattleGlobal::DeleteElementalComboCamera() {
    DeleteElementalComboSlow();
    if (m_elementalCombo.m_camera) {
        fw::CameraManager::get()->m_layers[0].pop(m_elementalCombo.m_camera, 0.0f);
        m_elementalCombo.m_camera = nullptr;
    }
    m_elementalCombo.pad_0 = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    pad_bit12 = false;
}

bool BattleGlobal::IsValidAutoMode() const {
    return m_validAutoMode;
}

unsigned int BattleGlobal::CreateAttackData(gf::GF_OBJ_HANDLE* handle) {
    unsigned int id = m_nextAttackId;
    m_nextAttackId++;
    for (;;) {
        if (m_nextAttackId == 0) {
            m_nextAttackId++;
        } else if (m_nextAttackId == 0xFFFFFFFF) {
            m_nextAttackId++;
        } else {
            break;
        }
    }
    AddAttackDamage(handle, id, 0, true);
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        int index = CharacterManager::sys()->SearchCharacter(handle);
        if (index >= 0) {
            data->charaIndex = index;
        }
        bool chain = ChainAttackManager::sys()->IsProc(true);
        data->resistantBreakDamageEnd = !chain;
        data->chainAttack = chain;
    }
    return id;
}

int BattleGlobal::AddAttackDamage(gf::GF_OBJ_HANDLE* handle, unsigned int id, unsigned int damage, bool create) {
    if (id != 0 && !create) {
        for (AttackDamageData* it = m_attackData.begin(); it != m_attackData.end(); ++it) {
            if (it->id == id) {
                it->updated = true;
                if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
                    if (CharacterManager::sys()->GetCharacterHandle(it->charaIndex) != handle) {
                        return it->damage;
                    }
                }
                it->damage += damage;
                it->hitCount++;
                it->updated = true;
                return it->damage;
            }
        }
    }
    if (m_attackData.size() >= m_attackData.capacity()) {
        m_attackData.erase(m_attackData.begin());
    }
    int chara = CharacterManager::sys()->SearchCharacter(handle);
    bool chain = ChainAttackManager::sys()->IsProc(true);
    AttackDamageData data;
    data.id = id;
    data.damage = damage;
    data.charaIndex = chara >= 0 ? chara : 93;
    data.resistantBreakDamageEnd = !chain;
    data.chainAttack = chain;
    data.justDistanceAttack = false;
    data.permitArts = false;
    data.noShootBullet = false;
    data.damageRateChanged = false;
    data.endDropHealPot2 = false;
    data.endCriticalRecastEnhance = false;
    data.m_futureViewSuccess = false;
    data.m_futureViewCalc = false;
    data.m_achieveBackAttack = false;
    data.m_talentMinochiAttack = false;
    data.angryArtsAttack = false;
    data.updated = false;
    data.enableAddElementalBall = true;
    data.validAttackRange = true;
    data.m_attackSE0 = true;
    data.m_attackSE1 = true;
    data.m_attackSEPad = 0xF;
    data.damageRate = 0x10000;
    data.attr = 9;
    data.hitCount = 1;
    data.m_initFlag = 1;
    m_attackData.push_back(data);
    return damage;
}

void BattleGlobal::UpdateAttackData(unsigned int id) {
    findAttackData(id);
}

int BattleGlobal::GetAttackDamage(unsigned int id) const {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        return data->damage;
    }
    return -1;
}

void BattleGlobal::SetAttackAttr(unsigned int id, int attr) {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        data->attr = attr;
    }
}

int BattleGlobal::GetAttackAttr(unsigned int id) const {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr && data->attr != 9) {
        return data->attr;
    }
    return -1;
}

void BattleGlobal::SetEndDropHealPot2(unsigned int id) {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        data->endDropHealPot2 = true;
    }
}

bool BattleGlobal::IsEndDropHealPot2(unsigned int id) const {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        return data->endDropHealPot2;
    }
    return false;
}

void BattleGlobal::SetCriticalRecastEnhanceEnd(unsigned int id) {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        data->endCriticalRecastEnhance = true;
    }
}

bool BattleGlobal::IsEndCriticalRecastEnhance(unsigned int id) const {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        return data->endCriticalRecastEnhance;
    }
    return false;
}

void BattleGlobal::SetJustDistanceAttack(unsigned int id) {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        data->justDistanceAttack = true;
    }
}

bool BattleGlobal::IsJustDistanceAttack(unsigned int id) const {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        return data->justDistanceAttack;
    }
    return false;
}

void BattleGlobal::SetTalentMinochiAttack(unsigned int id) {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        data->m_talentMinochiAttack = true;
    }
}

bool BattleGlobal::IsTalentMinochiAttack(unsigned int id) const {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        return data->m_talentMinochiAttack;
    }
    return false;
}

void BattleGlobal::SetAngryArtsAttack(unsigned int id) {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        data->angryArtsAttack = true;
    }
}

bool BattleGlobal::IsAngryArtsAttack(unsigned int id) const {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        return data->angryArtsAttack;
    }
    return false;
}

void BattleGlobal::SetAchieveBackAttack(unsigned int id, bool on) {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        data->m_achieveBackAttack = on;
    }
}

bool BattleGlobal::IsAchieveBackAttack(unsigned int id) const {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        return data->m_achieveBackAttack;
    }
    return false;
}

void BattleGlobal::SetEnableAddElementalBall(unsigned int id, bool enable) {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        data->enableAddElementalBall = enable;
    }
}

bool BattleGlobal::IsEnableAddElementalBall(unsigned int id) const {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        return data->enableAddElementalBall;
    }
    return true;
}

void BattleGlobal::SetResistantBreakDamageEnd(unsigned int id) {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        data->resistantBreakDamageEnd = true;
    }
}

bool BattleGlobal::IsEnableResistantBreakDamage(unsigned int id) const {
    AttackDamageData* data = findAttackData(id);
    return data != nullptr && !data->resistantBreakDamageEnd;
}

bool BattleGlobal::IsChainAttackDamage(unsigned int id) const {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        return data->chainAttack;
    }
    return false;
}

void BattleGlobal::SetPermitArts(unsigned int id) {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        data->permitArts = true;
    }
}

bool BattleGlobal::IsPermitArts(unsigned int id) const {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        return data->permitArts;
    }
    return false;
}

void BattleGlobal::SetFutureViewCalc(unsigned int id, bool on) {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        data->m_futureViewSuccess = false;
        if (on) {
            data->m_futureViewCalc = true;
        } else {
            data->m_futureViewCalc = false;
        }
    }
}

int BattleGlobal::GetFutureViewResult(unsigned int id) const {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        if (data->m_futureViewSuccess) {
            return 1;
        }
        if (data->m_futureViewCalc) {
            return 2;
        }
    }
    return 0;
}

void BattleGlobal::FutureViewButtonChllengeResultProc(unsigned int id, FUTURE_VIEW_BTN_RESULT_TYPE result) {
    if (m_futureView != 0 && m_futureViewChallengeID == id) {
        AttackDamageData* data = findAttackData(m_futureViewAttackID);
        switch (result) {
        case 0:
            data->m_futureViewSuccess = true;
            break;
        case 1:
            data->m_futureViewCalc = true;
            break;
        }
        if (pad_5d6e == 1) {  // the original compares against 1 (cmp #1), as in the other reader
            gf::GfMenuObjVision::close(data->m_futureViewSuccess ? 1 : 2, nullptr);
            pad_5d6e = 0;
        }
    }
}

void BattleGlobal::SetShootBullet(unsigned int id, bool shoot) {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        data->noShootBullet = !shoot;
    }
}

bool BattleGlobal::IsShootBullet(unsigned int id) const {
    AttackDamageData* data = findAttackData(id);
    return data == nullptr || !data->noShootBullet;
}

void BattleGlobal::SetValidAttackRange(unsigned int id, bool valid) {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        data->validAttackRange = valid;
    }
}

bool BattleGlobal::IsValidAttackRange(unsigned int id) const {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        return data->validAttackRange;
    }
    return true;
}

void BattleGlobal::EndAttackSE(unsigned int id, ATTACK_ONCE_SE_TYPE index) {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        switch (index) {
        case 0:
            data->m_attackSE0 = false;
            break;
        case 1:
            data->m_attackSE1 = false;
            break;
        }
    }
}

bool BattleGlobal::IsPlayAttackSE(unsigned int id, ATTACK_ONCE_SE_TYPE index) const {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        switch (index) {
        case 0:
            return data->m_attackSE0;
        case 1:
            return data->m_attackSE1;
        }
    }
    return true;
}

void BattleGlobal::AddDamageRate(unsigned int id, float rate, bool markChanged) {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        data->damageRate = (static_cast<float>(data->damageRate) / 65536.0f + rate) * 65536.0f;
        if (markChanged) {
            data->damageRateChanged = true;
        }
    }
}

void BattleGlobal::MulDamageRate(unsigned int id, float rate, bool markChanged) {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        data->damageRate = static_cast<float>(data->damageRate) / 65536.0f * rate * 65536.0f;
        if (markChanged) {
            data->damageRateChanged = true;
        }
    }
}

float BattleGlobal::GetDamageRate(unsigned int id, bool* changed) const {
    AttackDamageData* data = findAttackData(id);
    if (data != nullptr) {
        if (changed != nullptr) {
            *changed = data->damageRateChanged;
        }
        return static_cast<float>(data->damageRate) / 65536.0f;
    }
    if (changed != nullptr) {
        *changed = false;
    }
    return 1.0f;
}

const BattleGlobal::ELEMENTAL_COMBO_FLOW_DATA& BattleGlobal::GetElementalComboFlowData(int id) const {
    return GetElementalComboFlowDataFast(static_cast<unsigned int>(id) < 66 ? id : 0);
}

int BattleGlobal::GetElementalComboStage(int id) const {
    return GetElementalComboFlowData(id).stage;
}

int BattleGlobal::GetFirstStageElementalComboData(int id) const {
    while (id != 0) {
        const ELEMENTAL_COMBO_FLOW_DATA& data = GetElementalComboFlowData(id);
        if (data.stage == 1) {
            return id;
        }
        id = data.prevId;
    }
    return id;
}

int BattleGlobal::GetNormalAttackArtsID(int chara, int weapon, int step) const {
    unsigned short id = m_normalAttackArtsID[chara][weapon][step];
    if (id == 0) {
        id = m_normalAttackArtsID[0][weapon][step];
    }
    return id;
}

void BattleGlobal::InitializeIraTalentArtsID() {
    for (int i = 0; i < 9; i++) {
        pad_8374[i] = 0;
    }
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_BTL_Arts_Dr);
    int top = Bdat::getIdTop(fp);
    int count = Bdat::getIdCount(fp);
    unsigned int found = 0;
    for (int id = top + count - 1; id >= top; id--) {
        if (Bdat::getValCheckU8(fp, "IrType", id) != 3) {
            continue;
        }
        int driver = Bdat::getValCheckU8(fp, "Driver", id);
        if (driver - 17 >= 0 && driver - 17 < 9) {
            pad_8374[driver - 17] = id;
            found |= 1 << (driver - 17);
            if (found == 0x1FF) {
                break;
            }
        }
    }
}

unsigned short BattleGlobal::GetIraTalentArtsID(unsigned int id) const {
    return pad_8374[static_cast<int>(id - 17u)];
}

const BattleGlobal::ELEMENTAL_COMBO_FLOW_DATA& BattleGlobal::GetElementalComboFlowDataFast(int id) const {
    return m_elementalComboFlow[id];
}

void BattleGlobal::UpdateMapRev() {
    // the party characters' column names in Bdat 0x35's "Flag" bits; the rest have none (proposed name, not the
    // original's: the symbols leave it unnamed, lbl_7100B3A400)
    static const char* const s_mapRevNames[12] = {
        "Rex", "Nia", "Sieg", "Tora", "Vandamme", "Melef", "Sin", "Metsu", "Sin2",
    };
    int id = gf::GfGameUtil::getAntiBladeAreaBdatId();
    if (id == m_mapRevAreaId) {
        return;
    }
    if (id == 0) {
        for (int i = 0; i < 12; i++) {
            MapRev& rev = m_mapRev[i];
            rev.kizunaCap = 1000;
            rev.artSp = 4;
            rev.nbaClear = 1;
            rev.atk = 100;
            rev.def = 100;
        }
        m_mapRevAreaId = 0;
        return;
    }
    m_mapRevAreaId = id;
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_BTL_MapRev);
    ::mm::mtl::FixStr<32> column;
    for (int i = 0; i < 12; i++) {
        MapRev& rev = m_mapRev[i];
        if (s_mapRevNames[i] != nullptr && Bdat::getFlagVal(fp, "Flag", id, s_mapRevNames[i])) {
            rev.kizunaCap = Bdat::getValCheck(fp, "KizunaCap", id, 2);
            rev.artSp = Bdat::getValCheck(fp, "ArtSp", id, 1);
            rev.nbaClear = Bdat::getFlagVal(fp, "Flag", id, "nba") == 0;
            rev.atk = Bdat::getValCheck(fp, column.format("PC%02dAtk", i + 1).m_str, id, 1);
            rev.def = Bdat::getValCheck(fp, column.format("PC%02dDef", i + 1).m_str, id, 1);
        } else {
            rev.kizunaCap = 1000;
            rev.artSp = 4;
            rev.nbaClear = 1;
            rev.atk = 100;
            rev.def = 100;
        }
    }
}

bool BattleGlobal::IsFutureView() const {
    return m_futureView != 0;
}

bool BattleGlobal::IsGameOver() const {
    if (m_gameOver) {
        return true;
    }
    return gf::GfGameManager::isPlayerDeadSequence();
}

void BattleGlobal::ResetBGM() {
    m_bgmID = 0;
    m_bgmPriority = 0xFF;
}

bool BattleGlobal::IsEndTutorialCondition(BTL_TUTORIAL_COND index) const {
    int byte = index >> 3;
    int bit = index & 7;
    return (m_endTutorialConditionFlags[byte] & (1 << bit)) != 0;
}

void BattleGlobal::ClearEndTutorialConditionFlag(BTL_TUTORIAL_COND index) {
    int byte = index >> 3;
    int bit = index & 7;
    m_endTutorialConditionFlags[byte] &= ~(1 << bit);
}

void BattleGlobal::SetTutorialBattleFlag(int index) {
    int byte = index >> 3;
    int bit = index & 7;
    m_tutorialBattleFlags[byte] |= 1 << bit;
}

const char* BattleGlobal::GetSeTag(int id) const {
    if (id - 1U < sizeof(m_seTags) / sizeof(m_seTags[0]) - 1) {
        const char*& tag = m_seTags[id];
        if (tag != nullptr) {
            return tag;
        }
        unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_BTL_SE);
        if (Bdat::getValCheckU8(fp, "delivered", id) != 0) {
            tag = reinterpret_cast<const char*>(Bdat::getValCheck(fp, "tag", id, 7));
            return tag;
        }
    }
    return nullptr;
}

void BattleGlobal::RequestJingle(JINGLE_TYPE type) {
    m_jingleRequest = type;
}

bool BattleGlobal::IsJinglePlaying() const {
    return m_jingleHandle != reinterpret_cast<gf::GF_SE_CATEGORY_HANDLE*>(-1);
}

void BattleGlobal::PlayErrorSE() {
    if (!m_errorSePlayed) {
        gf::GfMenuObjUtil::playSECommon(2);
        m_errorSePlayed = true;
    }
}

bool BattleGlobal::CheckOnceSE(SE_ONCE_ID index) const {
    int byte = index >> 3;
    int mask = 1 << (index & 7);
    unsigned char& flags = pad_83bf[byte];
    if (flags & mask) {
        return false;
    }
    flags |= mask;
    return true;
}

bool BattleGlobal::IsEndFutureViewCoolTime() const {
    return pad_5d60 <= 0.0f;
}

bool BattleGlobal::IsFutureViewEnemy(gf::GF_OBJ_HANDLE* handle) const {
    if (m_futureView == 0) {
        return false;
    }
    return pad_5d48 == handle;
}

bool BattleGlobal::IsFutureViewFilter() const {
    return static_cast<unsigned int>(m_futureView - 3) < 5;
}

void BattleGlobal::GetFutureViewArtsData(ARTS_DATA& data) const {
    DataManager::sys()->GetArtsData(static_cast<ARTS_DATA::DATA_TYPE>(pad_5d68 & 7), pad_5d68 >> 3, data);
}

const BattleGlobal::MapRev* BattleGlobal::GetMapDriverRevData(const BattleCharacter* chara, const BattleCharacter* driver) const {
    if (m_challengeAnySuccess || chara == nullptr) {
        return nullptr;
    }
    if (!chara->m_isPlayer) {
        return nullptr;
    }
    bool apply = true;
    if (driver != nullptr) {
        const CharacterParameter* param = driver->GetCharacterParameterConst(true);
        if (param != nullptr) {
            apply = param->IsApplyMapRev();
        }
    }
    if (!chara->IsDriver(true)) {
        return nullptr;
    }
    return GetMapDriverRevDataByBdatID(chara->m_bdatID, apply);
}

const BattleGlobal::MapRev* BattleGlobal::GetMapDriverRevDataByBdatID(int chara, bool apply) const {
    static const MapRev s_default;  // the name is not the original's
    const MapRev* rev = chara >= 1 && chara <= 12 ? &m_mapRev[chara - 1] : nullptr;
    return apply ? rev : &s_default;
}

bool BattleGlobal::IsKakuseiFinished() const {
    return pad_bit18;
}

bool BattleGlobal::IsMindEyeFinished() const {
    return pad_bit21;
}

void BattleGlobal::RegisterElementalComboInvalidSlowEffect(int side, unsigned int effect, gf::GfComEffectCaster* caster) {
    if (static_cast<unsigned int>(side) < 2) {
        if (m_elementalCombo.m_slowId != 0) {
            if (caster != nullptr) {
                caster->setSpeed(effect, 100.0f);
            } else if (fw::EffectManager::sys() != nullptr) {
                fw::EffectManager::sys()->setSpeed(effect, 100.0f);
            }
        }
        m_elementalCombo.m_slowCaster[side] = caster;
        m_elementalCombo.m_slowEffect[side] = effect;
    }
}

void BattleGlobal::RegisterElementalComboCamera(::mm::mtl::IntrusivePtr<fw::Camera> camera, gf::GF_OBJ_HANDLE* handle) {
    DeleteElementalComboCamera();
    m_elementalCombo.pad_0 = handle;
    m_elementalCombo.m_camera = camera;
}

void BattleGlobal::AddPartyPerfectAvoidNum(bool side, int add) {
    unsigned char& count = pad_83c0[!side];
    int value = count + add;
    count = value < 0 ? 0 : (value > 0xFF ? 0xFF : value);
}

bool BattleGlobal::UsePartyPerfectAvoid(bool side) const {
    int index = !side;
    unsigned char& count = pad_83c0[index];
    if (count == 0) {
        return false;
    }
    count += 0xFF;
    return true;
}

void BattleGlobal::ApplyBattleCameraAdjustment(mm::Vec3& pos, mm::Vec3& target) {
    if (m_shakeCamera != nullptr) {
        m_shakeCamera->ApplyShake(pos, target);
    }
}

void BattleGlobal::Create() {
#line 330
    BattleGlobal* global = new (gf::getAllocator(gf::ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) BattleGlobal;
    global->Initialize();
}

bool BattleGlobal::IsSlowProc(unsigned int id) const {
    return GetSlowProcDataConst(id) != nullptr;
}

void BattleGlobal::SwitchPlayerAutoOperate() {
    if (m_validAutoMode) {
        m_playerAutoOperate = !m_playerAutoOperate;
    }
}

bool BattleGlobal::IsButtonChallengeAutoSuccess() const {
    bool success = m_buttonChallengeAutoSuccess;
    return (m_validAutoMode && m_playerAutoOperate) || success;
}

void BattleGlobal::NotifyShiftNone() {
    pad_bit40 = false;
    pad_bit41 = false;
}

void BattleGlobal::NotifyShiftTimeOver() {
    if (UIManager::sys()->m_leaderInBattle) {
        pad_bit41 = true;
    }
}

void BattleGlobal::StartOCG(float time, int index) {
    pad_bit22 = false;
    pad_5dc0 = -1.0f;
    m_ocgContext = nullptr;
    pad_5d78[0] = 0;
    pad_5d78[1] = 0;
    pad_5d78[2] = 0;
    m_ocgTime = 0.0f;
    m_ocgAddTime = 0.0f;
    pad_5d8c = 0.0f;
    pad_5d90 = 0.0f;
    pad_5d94 = 0.0f;
    pad_5d98 = 0;
    m_ocgState = 0;
    pad_5da0 = 0;
    pad_5da2 = 0;
    pad_5da4 = 0;
    pad_5da6 = 0;
    pad_5da8 = CharacterManager::CHARACTER_NUM;
    pad_5da9 = 0;
    pad_5daa = 1;
    if (index >= 0 && index < CharacterManager::CHARACTER_NUM) {
        m_ocgTime = time;
        m_ocgState = 1;
        pad_5da8 = index;
        SetupOCGBonus();
    }
}

void BattleGlobal::ContinueOCG() {
    pad_bit22 = false;
    pad_5dc0 = -1.0f;
    DataManager::sys()->AddPartyGauge(-300.0f, -1, false);
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_BTL_SpSkill);
    Bdat::uVal time;
    time.ulong = Bdat::getValCheck(fp, "AddTimeRe", 0, 8);
    if (pad_5d98 != 0) {
        Bdat::uVal decrease;
        decrease.ulong = Bdat::getValCheck(fp, "AddTimeDecrease", 0, 8);
        float decreaseTime = decrease.real * pad_5d98;
        time.real -= decreaseTime;
        float min = Bdat::getValCheckU16(fp, "AddTimeMin", 0);
        time.real = time.real > min ? time.real : min;
    }
    m_ocgTime = fminf(time.real + m_ocgTime, 99.0f);
    pad_5d98++;
    BattleCharacter* character = CharacterManager::sys()->GetCharacterConst(pad_5da8);
    if (character != nullptr) {
        character->PlaySystemSE(static_cast<BTL_SE>(0xE1), 1, true, false);
    }
    TalkManager::sys()->NotifyTrigger(pad_5da8, static_cast<TalkManager::TRIGGER>(0x3C), pad_5d98, 0);
}

bool BattleGlobal::IsOCG() const {
    if (m_challengeAnySuccess) {
        return false;
    }
    return m_ocgState != 0;
}

void BattleGlobal::ResultOCG() {
    if (m_challengeAnySuccess) {
        return;
    }
    if (m_ocgState != 0 && m_ocgState < 3) {
        m_ocgState = 3;
    }
}

bool BattleGlobal::IsOCGResult() const {
    if (m_challengeAnySuccess) {
        return false;
    }
    return m_ocgState > 2;
}

void BattleGlobal::AddOCGTime(OCG_TIME_TYPE type) {
    // Bdat 0x36's time column by type (proposed name, not the original's: the symbols leave it unnamed,
    // lbl_7100B3A460)
    static const char* const s_addTimeNames[13] = {
        "AddTimeBC1", "AddTimeBC2", "AddTimeBC3", "AddTimeDC1", "AddTimeDC2", "AddTimeDC3", "AddTimeDC4",
        "AddTimeFC2", "AddTimeFC3", "AddTimeFC4", "AddTimeFC5", "AddTimeFC6", "AddTimeFC7",
    };
    if (m_challengeAnySuccess) {
        return;
    }
    if (m_ocgState == 0) {
        return;
    }
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_BTL_SpSkill);
    float max = Bdat::getValCheckU16(fp, "AddTimeMax", 0);
    if (m_ocgAddTime >= max) {
        return;
    }
    Bdat::uVal add;
    add.ulong = Bdat::getValCheck(fp, s_addTimeNames[type], 0, 8);
    if (add.real <= 0.0f) {
        return;
    }
    float time = add.real;
    float total = time + m_ocgAddTime;
    if (total > max) {
        time -= total - max;
        total = max;
    }
    m_ocgAddTime = total;
    m_ocgTime = fminf(m_ocgTime + time, 99.0f);
}

void BattleGlobal::AddOCGDamage(int index, unsigned int add) {
    if (IsOCG() && index >= 0 && index < 3) {
        unsigned int value = pad_5d78[index] + add;
        pad_5d78[index] = value < 99999999 ? value : 99999999;
    }
}

bool BattleGlobal::IsOCGOrder(bool check) const {
    if (pad_bit22) {
        return true;
    }
    if (check && pad_5dc0 >= 0.0f) {
        return true;
    }
    return false;
}

void BattleGlobal::SetupLeaderAndControlCharacterHandle() {
    m_leaderHandle = m_controlHandle = gf::GfGameManager::getPartyLeaderDriver();
    if (ChainAttackManager::sys()->IsProc(false)) {
        int group = ChainAttackManager::sys()->GetGroupIndex();
        if (group >= 0) {
            m_controlHandle = gf::GfGameParty::getHandleDriver(group, static_cast<gf::PTPOS>(0));
        }
    }
}

bool BattleGlobal::IsKakuseiOrder(bool check) const {
    if (pad_bit16) {
        return true;
    }
    if (check && pad_5db8 >= 0.0f) {
        return true;
    }
    return false;
}

bool BattleGlobal::IsMindEyeOrder(bool check) const {
    if (pad_bit20) {
        return true;
    }
    if (check && pad_5dbc >= 0.0f) {
        return true;
    }
    return false;
}

void BattleGlobal::Destroy() {
    BattleGlobal* global = sys();
    if (global->m_shakeCamera != nullptr) {
        delete global->m_shakeCamera;
        global->m_shakeCamera = nullptr;
    }
    if (global != nullptr) {
        delete global;
    }
}

bool BattleGlobal::SetBGM(unsigned int id) {
    bool taken = false;
    if (id != 0) {
        unsigned char priority = static_cast<unsigned char>(
            Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_RSC_BgmCondition), "Priority", id, 1));
        if (priority > m_bgmPriority || m_bgmPriority == 0xFF) {
            m_bgmID = id;
            m_bgmPriority = priority;
            taken = true;
        }
    }
    return taken;
}

gf::GF_OBJ_HANDLE* BattleGlobal::GetAttackMainTargetHandle(unsigned int id) const {
    AttackDamageData* data = findAttackData(id);
    if (data == nullptr) {
        return reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    return CharacterManager::sys()->GetCharacterHandle(data->charaIndex);
}


void BattleGlobal::AddChainCount(bool narrate) {
    // Proposed name, not the original's: the symbols leave it unnamed (lbl_71009B5A0F)
    static const unsigned char s_chainNarrationCount[] = {25, 50, 100};
    unsigned int count = m_chainCount.count;
    if (count != 0xFFFFFFF) {
        count = ++m_chainCount.count;
    }
    if (narrate) {
        unsigned int level = m_chainCount.level;
        if (level <= 2 && count >= s_chainNarrationCount[level]) {
            TalkManager::sys()->PlayNarrationVoice(static_cast<TalkManager::NARRATION_TYPE>(4), level + 5, 0);
            m_chainCount.level = level + 1;
        }
    }
}

void BattleGlobal::NotifyLinkJoinBattle(gf::GF_OBJ_HANDLE* handle) {
    const BattleCharacter* chr = CharacterManager::sys()->GetCharacterConst(handle);
    if (chr == nullptr) {
        return;
    }
    const CharacterParameter* param = chr->GetCharacterParameterConst(true);
    if (param == nullptr || param->IsBlade(true)) {
        return;
    }
    int level = param->GetLevel();
    if (param->IsNamed()) {
        level += 15;
    }
    if (level > m_linkJoinLevel) {
        m_linkJoinLevel = level;
    }
    if (m_linkJoinEnemy.size() < 8) {
        LinkJoinEnemy enemy;
        enemy.handle = handle;
        enemy.time = 30.0f;
        m_linkJoinEnemy.push_back(enemy);
    }
}

gf::GF_OBJ_HANDLE* BattleGlobal::GetLinkJoinEnemyHandle(const mm::Vec3& pos) {
    gf::GF_OBJ_HANDLE* result = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    float nearest = 3.40282347e+38f;
    for (LinkJoinEnemy& enemy : m_linkJoinEnemy) {
        mm::Vec3 enemyPos;
        if (Misc::GetObjectTransform(enemy.handle, enemyPos, Misc::TRANS_TYPE_POS)) {
            float length = Misc::CalcSquareLength(enemyPos, pos);
            if (length < nearest) {
                result = enemy.handle;
                nearest = length;
            }
        }
    }
    return result;
}


BattleGlobal::~BattleGlobal() {}

void BattleGlobal::ShakeCameraRandom(const SHAKE_CAMERA_RANDOM_PARAM& param) {
    if (m_shakeCamera == nullptr) {
        return;
    }
#line 6430
    ShakeCameraElementRandom* element = new (gf::getAllocator(gf::ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ShakeCameraElementRandom;
    if (element == nullptr) {
        return;
    }
    int type = param.type;
    float amplitude = param.amplitude;
    float interval = param.interval;
    bool useFrameTime = param.useFrameTime;
    element->m_type = type;
    element->m_amplitude = amplitude;
    element->m_interval = fmaxf(interval, 1.0f / 30.0f);
    element->m_useFrameTime = useFrameTime;
    float fadeInTime = param.fadeInTime;
    float duration = param.duration;
    float fadeOutTime = param.fadeOutTime;
    bool vertical = param.vertical;
    element->m_fadeInTime = fadeInTime;
    element->m_duration = duration;
    element->m_fadeOutTime = fadeOutTime;
    element->m_vertical = vertical;
    m_shakeCamera->RegisterData(element);
}

void BattleGlobal::ShakeCameraAxis(const SHAKE_CAMERA_AXIS_PARAM& param) {
    if (m_shakeCamera == nullptr) {
        return;
    }
    ShakeCameraElement* element;
    if (param.axisType == 0) {
#line 6456
        ShakeCameraElementAxis* axis = new (gf::getAllocator(gf::ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ShakeCameraElementAxis;
        if (axis == nullptr) {
            return;
        }
        int stepCount = param.stepCount;
        int repeat = param.repeat;
        bool flag = param.flag;
        axis->m_axis = param.axis;
        axis->m_stepCount = stepCount;
        axis->m_repeat = repeat;
        axis->m_flag = flag;
        element = axis;
    } else {
        ShakeCameraElementCameraAxis::SHAKE_AXIS cameraAxis;
        switch (param.axisType) {
        case 1:
            cameraAxis = ShakeCameraElementCameraAxis::SHAKE_AXIS_X;
            break;
        case 2:
            cameraAxis = ShakeCameraElementCameraAxis::SHAKE_AXIS_NEG_X;
            break;
        case 3:
            cameraAxis = ShakeCameraElementCameraAxis::SHAKE_AXIS_Y;
            break;
        case 4:
            cameraAxis = ShakeCameraElementCameraAxis::SHAKE_AXIS_NEG_Y;
            break;
        case 5:
            cameraAxis = ShakeCameraElementCameraAxis::SHAKE_AXIS_NEG_Z;
            break;
        case 6:
            cameraAxis = ShakeCameraElementCameraAxis::SHAKE_AXIS_Z;
            break;
        default:
            return;
        }
#line 6476
        ShakeCameraElementCameraAxis* axis = new (gf::getAllocator(gf::ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ShakeCameraElementCameraAxis();
        if (axis == nullptr) {
            return;
        }
        axis->SetData(cameraAxis, param.stepCount, param.repeat, param.flag);
        element = axis;
    }
    int type = param.type;
    float amplitude = param.amplitude;
    float interval = param.interval;
    bool useFrameTime = param.useFrameTime;
    element->m_type = type;
    element->m_amplitude = amplitude;
    element->m_interval = fmaxf(interval, 1.0f / 30.0f);
    element->m_useFrameTime = useFrameTime;
    m_shakeCamera->RegisterData(element);
}

inline void BattleGlobal::SLOW_PROC_DATA::Finalize() {
    if (dynamicsChara < CharacterManager::CHARACTER_NUM) {
        const BattleCharacter* chr = CharacterManager::sys()->GetCharacterConst(dynamicsChara);
        if (chr != nullptr) {
            gf::GfComDynamics* dynamics = chr->GetObject()->getComponent<gf::GfComDynamics>(gf::GFCOM_SLOT_DYNAMICS);
            if (dynamics != nullptr) {
                dynamics->m_updater.m_timeScale = 1.0f;
            }
        }
    }
    deleteDelay = 0.0f;
    pad_8 = 0.0f;
    dynamicsChara = CharacterManager::CHARACTER_NUM;
}

unsigned int BattleGlobal::RegisterSlow(float rate, float time, float delay) {
    if (m_slowProc.size() >= m_slowProc.capacity()) {
        SLOW_PROC_DATA* it = m_slowProc.begin();
        it->Finalize();
        m_slowProc.erase(it);
    }
    SLOW_PROC_DATA data;
    data.pad_0 = rate;
    data.deleteDelay = time;
    data.pad_8 = delay > 0.0f ? -delay : 0.0f;
    unsigned int id = m_nextSlowId;
    do {
        ++m_nextSlowId;
    } while (m_nextSlowId == 0);
    data.id = id;
    data.dynamicsChara = CharacterManager::CHARACTER_NUM;
    m_slowProc.push_back(data);
    return id;
}

void BattleGlobal::SetSlowDynamicsSpeed(unsigned int id, int chara, unsigned int speed) {
    SLOW_PROC_DATA* data = GetSlowProcData(id);
    if (data == nullptr) {
        return;
    }
    const BattleCharacter* chr = CharacterManager::sys()->GetCharacterConst(chara);
    if (chr == nullptr) {
        return;
    }
    gf::GfComDynamics* dynamics = chr->GetObject()->getComponent<gf::GfComDynamics>(gf::GFCOM_SLOT_DYNAMICS);
    if (dynamics == nullptr) {
        return;
    }
    dynamics->m_updater.m_timeScale = speed * 0.01f;
    data->dynamicsChara = chara;
    data->dynamicsSpeed = speed;
}

void BattleGlobal::DeleteSlow(unsigned int id) {
    if (id != 0) {
        for (SLOW_PROC_DATA& data : m_slowProc) {
            if (data.id == id) {
                data.Finalize();
                m_slowProc.erase(&data);
                return;
            }
        }
    }
}

void BattleGlobal::NotifyMapChange() {
    BattleEndInitialize(true);
    pad_8374[30] = 0;
    for (int i = 0; i < 2; i++) {
        m_pause[i] = 0;
    }
    m_mapChangeFlags = 0;
    DeleteSlowAll();
    DeleteElementalComboCamera();
    m_elementalCombo.m_immortal = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    DeleteUniteComboDirection();
    FinalizeJingle();
    m_nextAttackId = 1;
    m_attackData.clear();
    if (pad_5d6e == 1) {  // the original compares against 1 (cmp #1), not zero
        gf::GfMenuObjVision::close(3, nullptr);
        pad_5d6e = 0;
    }
    if (m_visionContext != nullptr) {
        m_visionContext->release();
        m_visionContext = nullptr;
    }
    m_visionContext = nullptr;
    EndOCG();
    pad_bit6 = false;
    pad_bit7 = false;
    pad_bit15 = false;
    pad_818.clear();
    pad_bit13 = true;
}

void BattleGlobal::DeleteSlowAll() {
    ::mm::mtl::FixedVector<SLOW_PROC_DATA, 20> list = m_slowProc;
    for (SLOW_PROC_DATA& data : list) {
        data.Finalize();
    }
}

void BattleGlobal::RegisterFutureView(gf::GF_OBJ_HANDLE* handle, float time, unsigned int id, int type, int arts,
                                      int value) {
    if (m_futureView != 0 || pad_5d60 > 0.0f) {
        return;
    }
    {
        ::mm::mtl::FixedVector<unsigned char, CharacterManager::CHARACTER_NUM> list;
        Utility::GetCharacterList(list, handle, static_cast<Utility::CHECK_CHR_NUM_MODE>(0), 0x12);
        CharacterManager* manager = CharacterManager::sys();
        bool found452 = false;
        bool found453 = false;
        for (unsigned char index : list) {
            const BattleCharacter* chr = manager->GetCharacterConst(index);
            if (chr->m_bdatID == 0x452) {
                pad_5d6b = chr->m_voiceIndex;
                if (found453) {
                    break;
                }
                found452 = true;
            } else if (chr->m_bdatID == 0x453) {
                pad_5d6c = chr->m_voiceIndex;
                if (found452) {
                    break;
                }
                found453 = true;
            }
        }
    }
    pad_5d48 = handle;
    m_futureView = 1;
    m_futureViewAttackID = id;
    pad_5d60 = time;
    pad_5d68 = (type & 7) | (arts << 3);
    pad_5d6a = value;
    SetPause(5, true);
}

bool BattleGlobal::InputLeverGachaStick(float angle) {
    // counts when there is no angle yet, or the stick moved far enough (a sixth of a turn from the latest angle, a
    // third from the one that counted; both across the wrap at +-pi)
    bool count = true;
    if (m_leverGachaStickAngle != 0xFFFF) {
        bool near = true;
        if (m_leverGachaStickLastAngle != 0xFFFF) {
            float last = m_leverGachaStickLastAngle * 0.0001f;
            near = !(::fabsf(angle - last) >= 1.0471976f &&
                     ::fabsf(angle - (last + (last < angle ? 6.2831855f : -6.2831855f))) >= 1.0471976f);
        }
        if (near) {
            float prev = m_leverGachaStickAngle * 0.0001f;
            count = ::fabsf(angle - prev) >= 2.0943952f &&
                    ::fabsf(angle - (prev + (prev < angle ? 6.2831855f : -6.2831855f))) >= 2.0943952f;
        }
    }
    m_leverGachaStickLastAngle = angle * 10000.0f;
    if (!count) {
        return false;
    }
    m_leverGachaStickAngle = m_leverGachaStickLastAngle;
    m_leverGachaCount++;
    m_leverGachaInput = true;
    return true;
}

bool BattleGlobal::InputLeverGachaButton(LEVER_GACHA_DATA::BUTTON button) {
    if (button <= 3) {
        if (m_leverGachaButtonTime[button] > 0.0f) {
            return false;
        }
        for (unsigned int i = 0; i < 4; i++) {
            if (i == button) {
                m_leverGachaButtonTime[i] = 1.0f / 3.0f;
            } else {
                m_leverGachaButtonTime[i] -= 0.11111112f;  // one ulp above 1/9 (the original's constant)
            }
        }
        m_leverGachaCount++;
        m_leverGachaInput = true;
        return true;
    }
    return false;
}

void BattleGlobal::CreateSpecialEffect(int type) {
    DeleteSpecialEffect(type);
    const char* name = nullptr;
    switch (type) {
        case 0:
            name = "cmn_020_007";
            break;
    }
    if (name == nullptr || m_specialEffect.size() >= m_specialEffect.capacity()) {
        return;
    }
    fw::EffectManager* manager = fw::EffectManager::sys();
    unsigned int handle = manager->create(name, nullptr, true);
    if (handle != 0) {
        SpecialEffect effect;
        effect.handle = handle;
        effect.type = type;
        m_specialEffect.push_back(effect);
        // Proposed name, not the original's: the symbols leave it unnamed (lbl_7100B937F0)
        static const mm::Vec3 s_pos(-1122.0f, -493.0f, 0.0f);
        manager->setParam(handle, s_pos, mm::Vec3::unit);
    }
    DataManager::sys()->SetSpecialEffects(2, true);
}

void BattleGlobal::DeleteSpecialEffect(int type) {
    for (SpecialEffect& effect : m_specialEffect) {
        if (effect.type == type) {
            if (effect.handle != 0 && fw::EffectManager::sys() != nullptr) {
                fw::EffectManager::sys()->dead(effect.handle);
                effect.handle = 0;
            }
            if (effect.type == 0) {
                DataManager::sys()->SetSpecialEffects(2, false);
            }
            effect.type = -1;
            m_specialEffect.erase(&effect);
            return;
        }
    }
}

void BattleGlobal::DeleteDelayElementalComboSlow(float delay) {
    SLOW_PROC_DATA* data = GetSlowProcData(m_elementalCombo.m_slowId);
    if (data != nullptr) {
        data->deleteDelay = delay;
        data->pad_8 = 0;
    }
}

void BattleGlobal::DeleteElementalComboSlow() {
    DeleteSlow(m_elementalCombo.m_slowId);
    m_elementalCombo.m_slowId = 0;
    for (int i = 0; i < 2; i++) {
        if (m_elementalCombo.m_slowEffect[i] != 0) {
            if (m_elementalCombo.m_slowCaster[i] != nullptr) {
                m_elementalCombo.m_slowCaster[i]->setSpeed(m_elementalCombo.m_slowEffect[i], 1.0f);
            } else if (fw::EffectManager::sys() != nullptr) {
                fw::EffectManager::sys()->setSpeed(m_elementalCombo.m_slowEffect[i], 1.0f);
            }
            m_elementalCombo.m_slowCaster[i] = nullptr;
            m_elementalCombo.m_slowEffect[i] = 0;
        }
    }
}

void BattleGlobal::RegisterElementalComboSlow() {
    DeleteElementalComboSlow();
    unsigned int id = RegisterSlow(0.01f, 10.0f, 0.0f);
    if (id != 0) {
        m_elementalCombo.m_slowId = id;
        for (int i = 0; i < 2; i++) {
            if (m_elementalCombo.m_slowEffect[i] != 0) {
                if (m_elementalCombo.m_slowCaster[i] != nullptr) {
                    m_elementalCombo.m_slowCaster[i]->setSpeed(m_elementalCombo.m_slowEffect[i], 100.0f);
                } else if (fw::EffectManager::sys() != nullptr) {
                    fw::EffectManager::sys()->setSpeed(m_elementalCombo.m_slowEffect[i], 100.0f);
                }
            }
        }
    }
}

bool BattleGlobal::IsPause(int kind) const {
    if (kind < 0) {
        for (int i = 0; i < 2; i++) {
            if (m_pause[i] != 0) {
                return true;
            }
        }
        return false;
    }
    int byte = kind >> 3;
    int bit = kind & 7;
    return (m_pause[byte] >> bit) & 1;
}

}  // namespace btl
