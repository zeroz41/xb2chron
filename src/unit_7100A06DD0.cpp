#include "unit_7100A02D00.h"
#include "unit_7100A06DD0.h"

#include <string.h>

#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "unit_710096A780.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A987D0.h"
#include "AkAudiolib/Common/TUnk_E5B198.h"  // TUnk_E5B8A0

TUnk_A06E20* TUnk_A06E20::fn_7100A06DD0() {
    return AkNew(0, TUnk_A06E20());
}

void TUnk_A06E20::fn_7100A06E10() {
    ++m_iRefCount;
}

void TUnk_A06E20::fn_7100A06E20() {
    if (--m_iRefCount == 0) {
        for (AkNodeArray<TUnk_A06E20Item>::Iterator it = m_items.BeginIt(); it != m_items.EndIt(); ++it) {
            if ((*it).m_pNode && (*it).m_pAltList) {
                (*it).m_pNode->fn_7100A3A2C0((*it).m_pAltList);
            }
        }
        m_items.term();
        AkDelete(0, this);
    }
}

void fn_7100A06F00() {}

TUnk_A06F20Table g_pluginDataTable;

AKRESULT fn_7100A06F20(AkUInt32 in_busID, AkUInt64 in_gameObjID, AkUInt8 in_eType, AkUInt32 in_uCompanyID,
                       AkUInt32 in_uPluginID, void* in_pData, AkUInt32 in_uSize, bool in_bOwned) {
    AkUInt32 pluginID = in_eType + (in_uCompanyID << 4) + (in_uPluginID << 16);
    TUnk_A06F20Record* pRecord = g_pluginDataTable.Find(in_busID, in_gameObjID, pluginID);
    if (pRecord != g_pluginDataTable.End()) {
        if (pRecord->m_block.m_bOwned) {
            fn_710096C3B0(5, pRecord->m_block.m_pData);
        }
        if (in_pData) {
            pRecord->m_block.m_pData = in_pData;
            pRecord->m_block.m_uSize = in_uSize;
            pRecord->m_block.m_bOwned = in_bOwned;
            return AK_Success;
        }
        AkNodeArray<TUnk_A06F20Record>::Iterator it;
        it.pItem = g_pluginDataTable.Find(in_busID, in_gameObjID, pluginID);
        if (it != g_pluginDataTable.EndIt()) {
            g_pluginDataTable.Erase(it);
        }
        return AK_Success;
    }
    if (!in_pData) {
        return AK_Success;
    }
    pRecord = g_pluginDataTable.Find(in_busID, in_gameObjID, pluginID);
    if (pRecord == g_pluginDataTable.End()) {
        pRecord = g_pluginDataTable.AddLast();
        if (!pRecord) {
            if (in_bOwned) {
                fn_710096C3B0(5, in_pData);
            }
            return AK_InsufficientMemory;
        }
        pRecord->m_key.m_busID = in_busID;
        pRecord->m_key.m_gameObjID = in_gameObjID;
        pRecord->m_key.m_pluginID = pluginID;
    }
    pRecord->m_block.m_pData = in_pData;
    pRecord->m_block.m_uSize = in_uSize;
    pRecord->m_block.m_bOwned = in_bOwned;
    return AK_Success;
}

void fn_7100A071C0(AkUInt32 in_uKind, AkUInt64 in_gameObjID, AkUInt32 in_uID, void*& out_rpData,
                   AkUInt32& out_rDataSize) {
    TUnk_A06F20Record* pRecord = g_pluginDataTable.Find(in_uKind, in_gameObjID, in_uID);
    if (pRecord != g_pluginDataTable.End()) {
        out_rpData = pRecord->m_block.m_pData;
        out_rDataSize = pRecord->m_block.m_uSize;
        return;
    }
    if (in_gameObjID != (AkUInt64)-1) {
        pRecord = g_pluginDataTable.Find(in_uKind, (AkUInt64)-1, in_uID);
        if (pRecord != g_pluginDataTable.End()) {
            out_rpData = pRecord->m_block.m_pData;
            out_rDataSize = pRecord->m_block.m_uSize;
            return;
        }
    }
    out_rpData = 0;
    out_rDataSize = 0;
}

void fn_7100A072C0() {
    for (AkNodeArray<TUnk_A06F20Record>::Iterator it = g_pluginDataTable.BeginIt(); it != g_pluginDataTable.EndIt();
         ++it) {
        if ((*it).m_block.m_bOwned && (*it).m_block.m_pData) {
            fn_710096C3B0(5, (*it).m_block.m_pData);
        }
    }
    g_pluginDataTable.term();
}

TUnk_A07570::TUnk_A07570() : m_uDepth(0), m_pNodes(0), m_uProbability(100), m_value(0) {}

TUnk_A07570::~TUnk_A07570() {
    if (m_pNodes) {
        fn_710096C3B0(1, m_pNodes);
    }
}

AKRESULT TUnk_A07570::fn_7100A075B0(void* in_pData, AkUInt32 in_uSize, AkUInt32 in_uDepth) {
    if (m_pNodes) {
        fn_710096C3B0(1, m_pNodes);
        m_pNodes = 0;
    }
    if (in_uSize) {
        m_pNodes = static_cast<TUnk_A07570Node*>(fn_710096C370(1, in_uSize));
        if (!m_pNodes) {
            return AK_InsufficientMemory;
        }
        memcpy(m_pNodes, in_pData, in_uSize);
    }
    m_uDepth = in_uDepth;
    return AK_Success;
}

bool TUnk_A07570::fn_7100A07E20(AkStateMap<AkUInt32, AkUInt32>& io_map) {
    AkUInt32 uDepth = m_uDepth;
    if (uDepth == 1) {
        TUnk_A07570Node* pRoot = m_pNodes;
        AkUInt16 uIndex = pRoot->m_children.m_uIndex;
        AkUInt16 uCount = pRoot->m_children.m_uCount;
        for (AkUInt32 i = 0; i < uCount; ++i) {
            TUnk_A07570Node& node = m_pNodes[uIndex + i];
            io_map.Set(node.m_key, node.m_audioNodeID);
        }
    }
    return uDepth == 1;
}


TUnk_E5A308* TUnk_E5A308::fn_7100A080F0() {
    return AkNew(1, TUnk_E5A308());
}

TUnk_E5A308::TUnk_E5A308() : m_pBlock30(0), m_pBlock38(0) {}

AkUInt32 TUnk_E5A308::fn_7100A083C0() {
    return 0;
}

AkUInt32 TUnk_E5A308::fn_7100A083D0() {
    return 14;
}

void TUnk_E5A308::fn_7100A083E0() {
    AkDelete(1, this);
}

void TUnk_E5A308::fn_7100A08420() {
    fn_7100A1F340(this, 8);
}

AKRESULT TUnk_E5A348::fn_7100A08430() {
    if (m_pTransition) {
        g_pTransitionManager->fn_7100A91EC0(m_pTransition, this);
        m_pTransition = 0;
    }
    return AK_Success;
}

AKRESULT TUnk_E5A348::fn_7100A08480(TUnk_E59980* in_pBus) {
    m_pBus = in_pBus;
    m_pTransition = 0;
    m_fValue = 0.0f;
    m_bActive = false;
    return AK_Success;
}
