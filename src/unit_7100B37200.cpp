#include "AK/SoundEngine/unit_7100B28E90.h"
#include "unit_7100AD42F0.h"  // TUnk_B383E0
#include "TUnk_E60558.h"  // TUnk_ADCB20 (the m_children items the destructor deletes)
#include "unit_71009D4A80.h"  // TUnk_E58100 (the game object's listener)

TUnk_B383E0::TUnk_B383E0() {}

TUnk_B383E0::~TUnk_B383E0() {
    for (AkPoolKeyArray<AkUInt64, AkUInt64, 9>* it = m_lists.m_pItems; it != m_lists.m_pItems + m_lists.m_uLength;
         ++it) {
        it->Term();
    }
    m_lists.Term();
}

bool TUnk_B383E0::fn_7100B39380(AkUInt64 in_key) {
    bool bRemoved = false;
    for (AkPoolKeyArray<AkUInt64, AkUInt64, 9>* it = m_lists.m_pItems; it != m_lists.m_pItems + m_lists.m_uLength;
         ++it) {
        bRemoved |= it->Unset(in_key);
    }
    return bRemoved;
}

// fn_7100B394A0: the key array's Set, out of line (its caller fn_7100B38960 is not written yet).
template AkUInt64* AkPoolKeyArray<AkUInt64, AkUInt64, 9>::Set(AkUInt64 in_key);

void TUnk_B36EE0::fn_7100B37320() {
    m_bSet = false;
    for (TUnk_B35C00* it = m_entries.m_pItems; it != m_entries.m_pItems + m_entries.m_uLength; ++it)
        it->m_uState = 0;
}

void TUnk_B3D500::fn_7100B3BF60(SpatialVisitContext* io_pCtx) {
    for (SpatialNodeOwner** it = m_owners.m_pItems; it != m_owners.m_pItems + m_owners.m_uLength; ++it)
        (*it)->fn_7100B01BA0(io_pCtx);
}

TUnk_E60678::~TUnk_E60678() {
    if (m_pLinked) {
        --m_pLinked->m_uLinkCount;
        m_pLinked = 0;
    }
    m_positions.Term();
    m_part.fn_7100B2A640(this);
    m_records.Term();
    TUnk_E5E978* pComp = m_pGameObj->m_pLinkedComp;
    if (pComp) {
        pComp->fn_7100A96F30();
        pComp->fn_7100A97E40(0);
    }
    m_blocks.fn_7100B0EA20();
    m_slots[2].fn_7100B3E0C0();
    m_slots[1].fn_7100B3E0C0();
    m_slots[0].fn_7100B3E0C0();
    m_firstArray.Term();
}

AKRESULT TUnk_E60678::fn_71009DA480(AkUInt64 in_id) {
    TUnk_A70410* pGameObj = m_pGameObj;
    TUnk_E5E978* pComp = pGameObj->m_pLinkedComp;
    if (!pComp) {
        pComp = AkNew(4, TUnk_E5E978());
        if (!pComp)
            return AK_Fail;
        pGameObj->m_pLinkedComp = pComp;
        pComp->m_pGameObj = pGameObj;
        if (pComp->fn_71009DA480(pGameObj->m_id) != AK_Success) {
            AkDelete(4, pComp);
            pGameObj->m_pLinkedComp = 0;
            return AK_Fail;
        }
    }
    pComp->fn_7100A97E40(fn_7100B3C0E0);
    return AK_Success;
}

AkUInt32 TUnk_E60678::fn_7100B3CC80() {
    AkUInt32 uLimit = m_iLimit == -1 ? g_spatialSettings.m_uDefaultLimit : m_iLimit;
    return uLimit < 32 ? uLimit : 32;
}

bool TUnk_E60678::fn_7100B3CE60() {
    AkUInt32 uLimit = m_iLimit == -1 ? g_spatialSettings.m_uDefaultLimit : m_iLimit;
    if (uLimit == 0)
        return false;
    return m_pGameObj->m_pTracker->fn_7100A71D70();
}

AkReal32 TUnk_E60678::fn_7100B3CE90() { return m_pGameObj->m_pTracker->fn_7100A71F20() + m_fOffset; }

bool TUnk_E60678::fn_7100B3CED0() { return m_pGameObj->m_pTracker->fn_7100A71D80(); }

void TUnk_E60678::fn_7100B3CEE0(AkUInt32 in_uKey, AkUInt32 in_uId, const SpatialImageSettings& in_settings,
                                 const char* in_pName) {
    m_part.fn_7100B2A790(in_uKey, in_uId, in_settings, in_pName);
    m_pGameObj->m_pTracker->fn_7100A737C0();
}

void TUnk_E60678::fn_7100B3CF20(AkUInt32 in_uKey, AkUInt32 in_uId) {
    m_part.fn_7100B2A8C0(in_uKey, in_uId);
    m_pGameObj->m_pTracker->fn_7100A737C0();
}

void TUnk_E60678::fn_7100B3CF60(AkUInt32 in_uKey) {
    m_part.fn_7100B2A940(in_uKey);
    m_pGameObj->m_pTracker->fn_7100A737C0();
}

bool TUnk_E60678::fn_7100B3CFA0() {
    if (g_spatialSettings.m_uTrackerTest == 0)
        return false;
    return m_pGameObj->m_pTracker->fn_7100A71D30();
}

TUnk_E606A0::~TUnk_E606A0() {
    if (m_uLinkCount != 0) {
        for (SpatialListedComponent<TUnk_E60678>* pComp = TUnk_E60678::s_list.m_pLast; pComp; pComp = pComp->m_pPrev) {
            TUnk_E60678* pLinked = static_cast<TUnk_E60678*>(pComp);
            if (pLinked->m_pLinked == this) {
                pLinked->m_pLinked = 0;
                --m_uLinkCount;
            }
        }
    }
    m_objects.ReleaseAll();
    m_paths.fn_7100ADCBE0();
    m_queues[0].Term();
    m_queues[1].Term();
    for (TUnk_ADCB20** it = m_children.m_pItems; it != m_children.m_pItems + m_children.m_uLength; ++it) {
        if (*it)
            AkDelete(11, *it);
    }
    m_children.Term();
    m_slots[1].fn_7100B3E0C0();
    m_slots[0].fn_7100B3E0C0();
}

SpatialItemQueue* TUnk_E606A0::fn_7100B3D650(const AkUInt64& in_id) {
    bool bExists = false;
    m_queues[m_uCurrent].m_taken.Set(in_id, bExists);
    if (!bExists)
        return &m_queues[m_uCurrent];
    m_queues[m_uCurrent ^ 1].m_taken.Set(in_id, bExists);
    if (!bExists)
        return &m_queues[m_uCurrent ^ 1];
    return 0;
}

void TUnk_E606A0::fn_7100B3D700(AkUInt32 in_uFrames) {
    SpatialItemQueue& rQueue = m_queues[m_uCurrent];
    if (++rQueue.m_uFrames >= in_uFrames) {
        rQueue.m_items.RemoveAll();
        rQueue.m_taken.RemoveAll();
        rQueue.m_uFrames = 0;
        m_uCurrent ^= 1;
    }
}

void TUnk_E606A0::fn_7100B3D7A0(SpatialManager* in_pManager) {
    m_position = m_pGameObj->m_pListener->m_listener.m_transform.m_position;
    fn_7100B3BE30(in_pManager, m_pGameObj->m_pTracker, m_position);
}

TUnk_B3D790* TUnk_E606A0::fn_7100B3D790() { return 0; }

TUnk_B3D920::~TUnk_B3D920() { fn_7100B3D9E0(); }

void TUnk_B3D920::fn_7100B3D9E0() {
    m_lists.m_first.Term();
    m_third.Term();
    m_pathList.Term();
    m_pathSet.fn_7100ADCBE0();
    for (TUnk_ADCB20** it = m_children.m_pItems; it != m_children.m_pItems + m_children.m_uLength; ++it) {
        if (*it)
            AkDelete(11, *it);
    }
    m_children.Term();
}

void TUnk_B3D920::operator=(TUnk_B3D920& in_rOther) {
    m_lists.m_first.Transfer(in_rOther.m_lists.m_first);
    m_pathList.Transfer(in_rOther.m_pathList);
    m_third.Transfer(in_rOther.m_third);
    m_pathSet.fn_7100B3DE40(in_rOther.m_pathSet);
}

 TUnk_B36EE0* TUnk_B38480Map::fn_7100B38480(AkUInt64 in_key) {
    TUnk_B163A0Ref* pItem = Exists(in_key);
    if (pItem) {
        return pItem->m_pObject;
    }
    bool bExists;
    pItem = Set(in_key, bExists);
    if (!pItem) {
        return 0;
    }
    TUnk_B36EE0* pObject = AkNew(10, TUnk_B36EE0());
    pItem->m_pObject = pObject;
    if (!pObject) {
        Remove(*pItem);
    }
    return pObject;
}

void SpatialPathSet::fn_7100B3DE40(SpatialPathSet& in_rOther) {
    m_pairs.m_array.Transfer(in_rOther.m_pairs.m_array);
    m_pairs.m_uCount = in_rOther.m_pairs.m_uCount;
    in_rOther.m_pairs.m_uCount = 0;

    m_table.fn_7100ADCCA0();
    m_table.m_buckets.Term();
    m_table.m_pBlocks = 0;
    m_table.m_pBlocks = in_rOther.m_table.m_pBlocks;
    in_rOther.m_table.m_pBlocks = 0;
    m_table.m_buckets.Transfer(in_rOther.m_table.m_buckets);
    m_table.m_uCount = in_rOther.m_table.m_uCount;
    in_rOther.m_table.m_uCount = 0;

    if (m_paths.m_pItems) {
        for (TUnk_E60BB0** it = m_paths.m_pItems, **end = m_paths.m_pItems + m_paths.m_uLength; it != end; ++it) {
            if (*it) {
                (*it)->fn_7100B496C0();
                *it = 0;
            }
        }
        m_paths.m_uLength = 0;
        fn_710096C3B0(11, m_paths.m_pItems);
        m_paths.m_pItems = 0;
        m_paths.m_uReserved = 0;
    }
    m_paths.m_pItems = in_rOther.m_paths.m_pItems;
    m_paths.m_uLength = in_rOther.m_paths.m_uLength;
    m_paths.m_uReserved = in_rOther.m_paths.m_uReserved;
    in_rOther.m_paths.m_pItems = 0;
    in_rOther.m_paths.m_uLength = 0;
    in_rOther.m_paths.m_uReserved = 0;

    m_pPoolRef->Transfer(*in_rOther.m_pPoolRef);

    m_table.m_uSpare = in_rOther.m_table.m_uSpare;
    m_table.m_uBuilt = in_rOther.m_table.m_uBuilt;
    m_masksA = in_rOther.m_masksA;
    m_masksB = in_rOther.m_masksB;
    m_uState = in_rOther.m_uState;
    m_iHold = in_rOther.m_iHold;
    in_rOther.m_table.m_uSpare = 0;
    in_rOther.m_table.m_uBuilt = 0;
    in_rOther.m_masksA = SpatialPathMasks();
    in_rOther.m_masksB = SpatialPathMasks();
    in_rOther.m_uState = 0;
    in_rOther.m_iHold = 3;
}
