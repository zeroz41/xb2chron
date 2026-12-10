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

float ARTS_DATA::GetHitWeightRate(int hit) const {
    float rate = 0.0f;
    if (static_cast<unsigned int>(hit) < 16) {
        unsigned int total = m_hitWeightTotal;
        if (total != 0) {
            unsigned int weight = m_hits[hit].weight;
            if (weight != 0) {
                if (weight < total) {
                    rate = static_cast<float>(weight) / static_cast<float>(static_cast<int>(total));
                } else {
                    rate = 1.0f;
                }
                if (pad_8_28 >= 2) {
                    rate /= static_cast<float>(pad_8_28);
                }
                if (pad_10_23 >= 2) {
                    rate /= static_cast<float>(pad_10_23);
                }
                if (m_hitRow != 0) {
                    unsigned char num = Bdat::getValCheckU8(gf::GfDataBdat::getFP(gf::BDAT_BTL_Bullet), "AddAtkNum", m_hitRow);
                    if (num != 0) {
                        rate *= 1.0f / static_cast<float>(num + 1);
                    }
                }
            }
        }
    }
    return rate;
}

int ARTS_DATA::CheckHealArts(int index) const {
    if (m_kind == 3) {
        return 1;
    }
    if (index >= 1) {
        unsigned short enhance = m_levels[index - 1].m_enhance;
        if (enhance != 0) {
            ENHANCE_EFFECT_DATA data;
            if (DataManager::GetEnhanceData(enhance, data, false) && data.m_effect == 0x182) {
                return 2;
            }
        }
    }
    return 0;
}

float ARTS_SLOT_DATA::AddRecast(float add, bool scaled) {
    float added = 0.0f;
    if (pad_0_31 || m_artsID == 0) {
        return added;
    }
    unsigned short time = m_recastTime[(m_level == 0 || m_level == 7) ? 0 : m_level - 1];
    if (time == 0) {
        m_recast = 1.0f;
        added = 0.0f;
    } else {
        float full = static_cast<float>(time);
        added = scaled ? full * add : add;
        float current = full * m_recast;
        float recast = added + current;
        if (recast >= full) {
            added = full - current;
            m_recast = 1.0f;
        } else if (recast <= 0.0f) {
            m_recast = 0.0f;
            return -current;
        } else {
            m_recast = recast / full;
            return added;
        }
    }
    switch (m_dataType) {
    case 0:
        if (pad_0_14 <= 2) {
            BattleCharacter* chr = CharacterManager::sys()->GetCharacterConst(m_charaIndex);
            if (chr != nullptr && chr->IsControlCharacter()) {
                BattleGlobal::sys()->Tutorial(static_cast<BTL_TUTORIAL_COND>(2), 0, nullptr);
            }
        }
        break;
    case 1: {
        BattleCharacter* chr = CharacterManager::sys()->GetCharacterConst(m_charaIndex);
        if (chr != nullptr && chr->IsControlCharacterGroup()) {
            BattleGlobal::sys()->Tutorial(static_cast<BTL_TUTORIAL_COND>(3), 0, nullptr);
            if (pad_0_14 == 2) {
                BattleGlobal::sys()->Tutorial(static_cast<BTL_TUTORIAL_COND>(4), 0, nullptr);
            }
        }
        break;
    }
    }
    return added;
}

void ARTS_SLOT_DATA::ResetRecast(bool initial, bool) {
    if (m_artsID == 0) {
        return;
    }
    m_recast = 0.0f;
    if (pad_0_31 || !initial) {
        return;
    }
    ARTS_DATA data;
    GetArtsData(data);
    unsigned int initialRecast = data.m_initialRecast;
    if (initialRecast != 0) {
        m_recast = static_cast<float>(initialRecast) * 0.01f;
    }
}

void ARTS_PALETTE_DATA::ResetArtsRecast(bool initial) {
    if (initial) {
        for (int i = 0; i < 19; i++) {
            m_slots[i].ResetRecast(true, false);
        }
    } else {
        for (int i = 0; i < 19; i++) {
            if (m_slots[i].m_artsID != 0) {
                m_slots[i].m_recast = 0.0f;
            }
        }
    }
}

unsigned int ARTS_PALETTE_DATA::GetFightComboFlag(float recast, int first, int last) const {
    if (recast <= 0.0f && first == 0 && last == 18) {
        return m_fightComboMask;
    }
    unsigned int mask = 0;
    for (int i = first; i <= last; i++) {
        const ARTS_SLOT_DATA& slot = m_slots[i];
        if (slot.m_artsID == 0 || slot.m_recast < recast) {
            continue;
        }
        ARTS_DATA data;
        slot.GetArtsData(data);
        mask |= data.m_fightCombo != 0 ? 1u << data.m_fightCombo : 0u;
    }
    return mask;
}

void ARTS_SLOT_DATA::GetArtsData(ARTS_DATA& data) const {
    DataManager::sys()->GetArtsData(static_cast<ARTS_DATA::DATA_TYPE>(m_dataType), m_artsID, data);
}

void ARTS_PALETTE_DATA::ResetAllRecast() {
    for (int i = 0; i < 19; i++) {
        if (m_slots[i].m_artsID != 0) {
            m_slots[i].m_recast = 0.0f;
        }
    }
    if (m_talentSlot.m_artsID != 0) {
        m_talentSlot.m_recast = 0.0f;
    }
    for (int i = 0; i < 3; i++) {
        if (m_supportSlots[i].m_artsID != 0) {
            m_supportSlots[i].m_recast = 0.0f;
        }
    }
}

const ARTS_SLOT_DATA* ARTS_PALETTE_DATA::GetSlotDataConst(int slot, bool alternate) const {
    if (slot == 15) {
        return &m_talentSlot;
    }
    int index = alternate ? slot + 16 : slot;
    return &m_slots[index];
}

const ARTS_SLOT_DATA* ARTS_PALETTE_DATA::GetSupportSlotDataConst(int slot) const {
    return &m_supportSlots[slot];
}

}
