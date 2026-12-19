#include "unit_7100986600.h"
#include "unit_710097EF80.h"  // TUnk_97EF00
#include "unit_7100A02D00.h"  // TUnk_E5A270

TUnk_E56578::~TUnk_E56578() {
    for (TUnk_PlaylistNode** it = m_children.m_items; it != m_children.m_items + m_children.m_length; ++it) {
        TUnk_PlaylistNode* pChild = *it;
        if (pChild) {
            pChild->~TUnk_PlaylistNode();
            fn_710096C3B0(2, pChild);
        }
    }
    m_children.term();
}

void TUnk_E56578::fn_71009866E0() {
    if (!m_bMarked && m_pParent) {
        m_pParent->fn_71009866E0();
    }
    m_bMarked = true;
}

AkUInt32 TUnk_E56578::fn_710097AFB0() {
    return 0;
}

TUnk_PlaylistInfo* fn_7100986E80(AkUInt32 in_eMode, AkUInt16 in_uCount, AkUInt16 in_uValue) {
    switch (in_eMode) {
    case 2:
    case 3: {
        if (in_uCount == 0) {
            return 0;
        }
        TUnk_E5CE20* pInfo = AkNew(0, TUnk_E5CE20(in_uCount));
        if (pInfo && pInfo->fn_7100A602E0(in_uValue) != AK_Success) {
            pInfo->fn_7100A60260();
            return 0;
        }
        return pInfo;
    }
    case 0:
    case 1:
        if (in_uCount == 0) {
            return 0;
        }
        return AkNew(0, TUnk_E5CE68());
    }
    return 0;
}

TUnk_986F70::TUnk_986F70()
    : m_pTrack(0), m_uValue(0), m_iTime(-1), m_uSegmentID(0), m_uPlaylistItemID(0), m_bValid(false), m_iLoopCount(0) {}

TUnk_986F70::~TUnk_986F70() {}

void TUnk_986F70::fn_71009878C0() {}

bool TUnk_986F70::fn_71009872D0(const TUnk_CtxBlock& in_block) {
    TUnk_E5A1F0 reader(in_block.m_pBlock, in_block.m_uSize);
    AkUInt32 uCount;  // the block's leading count (see fn_7100988EF0), not kept
    AkUInt8 uValid;
    if (!reader.Read(uCount) || !reader.Read(m_uSegmentID) || !reader.Read(m_uPlaylistItemID) || !reader.Read(uValid) ||
        !reader.Read(m_iLoopCount)) {
        return false;
    }
    m_bValid = uValid != 0;
    // The block is read on as bytes after the head.
    const AkUInt8* pBytes = reinterpret_cast<const AkUInt8*>(in_block.m_pBlock);
    TUnk_E5A270 infoReader(pBytes + reader.fn_7100A03230(), in_block.m_uSize - reader.fn_7100A03230());
    return fn_7100989420(&infoReader) == AK_Success;
}

TUnk_988FC0Ref TUnk_986F70::fn_7100988EF0() {
    TUnk_988FC0Ref ref;
    ref.m_block.m_pBlock = 0;
    ref.m_block.m_uSize = 0;
    ref.m_block.m_pool = -1;
    TUnk_E5A218 counter;
    if (fn_7100989100(&counter) == AK_Success) {
        TUnk_E5A298 writer;
        writer.fn_7100A03610(0);
        if (writer.Reserve(counter.Count()) && fn_7100989100(&writer) == AK_Success) {
            AkInt32 cBytes = writer.Count();
            // The block starts with the walk's leading 1 (its count; see the declaration).
            ref.m_block.m_pBlock = reinterpret_cast<AkInt32*>(writer.Detach());
            ref.m_block.m_uSize = cBytes;
            ref.m_block.m_pool = 0;
        }
    }
    return ref;
}

AKRESULT TUnk_986F70::fn_7100989100(AK::IWriteBytes* in_pWriter) {
    if (!in_pWriter->Write<AkUInt32>(1) || !in_pWriter->Write<AkUInt32>(m_uSegmentID) ||
        !in_pWriter->Write<AkUInt32>(m_uPlaylistItemID) || !in_pWriter->Write<AkUInt8>(m_bValid) ||
        !in_pWriter->Write<AkInt16>(m_iLoopCount)) {
        return AK_Fail;
    }
    if (fn_7100989620(in_pWriter) != AK_Success) {
        return AK_Fail;
    }
    if (!in_pWriter->Write<AkUInt16>(m_levels.m_length)) {
        return AK_Fail;
    }
    for (TUnk_WalkerLevel* it = m_levels.Begin(); it != m_levels.End(); ++it) {
        if (it->fn_7100986AD0(in_pWriter) != AK_Success) {
            return AK_Fail;
        }
    }
    return AK_Success;
}

void TUnk_986F70::fn_7100988DA0() {
    TUnk_988FC0Ref ref = fn_7100988EF0();
    m_blocks.AddLast(TUnk_WalkerBlock(ref.m_block));
    fn_71009878E0();
}

void TUnk_986F70::fn_7100988FB0() { fn_71009878E0(); }

TUnk_PlaylistInfo* TUnk_986F70::fn_7100986740(TUnk_E56578* in_pNode) {
    AkUInt32 uKey = in_pNode->m_uPlaylistItemID;
    TUnk_WalkerInfo* pKept = m_infos.Exists(uKey);
    if (pKept) {
        return pKept->m_pInfo;
    }
    TUnk_PlaylistInfo* pInfo;
    TUnk_PlaylistInfo* pTrackInfo = m_pTrack->fn_710097ABE0(uKey);
    if (pTrackInfo) {
        pInfo = pTrackInfo->fn_7100A610B0(in_pNode->childCount());
    } else {
        pInfo = fn_7100986900(in_pNode);
    }
    if (!pInfo) {
        return 0;
    }
    TUnk_WalkerInfo kept;
    kept.m_pInfo = pInfo;
    kept.m_uCount = in_pNode->childCount();
    if (!m_infos.Set(uKey, kept)) {
        pInfo->fn_7100A60260();
        return 0;
    }
    return pInfo;
}

// Not identical (sole emitter of AkNodeArray<TUnk_WalkerLevel>::GrowArray(), fn_7100989D60, which is): 3 instructions
// differ: the original compares iMin with iMax before the random block's subtraction (ours folds them into subs) and
// tests the info for null again before destroying it on the failure path.
AKRESULT TUnk_986F70::fn_7100987420(TUnk_E56578* in_pNode) {
    TUnk_WalkerLevel level;
    level.m_eKind = in_pNode->m_eMode;
    level.m_pNode = in_pNode;
    AkInt16 iLoop = in_pNode->m_loop.m_iLoop;
    level.m_uFlags = (iLoop == 0) ? 3 : 1;
    if (iLoop != 0 && (in_pNode->m_loop.m_iLoopMin != 0 || in_pNode->m_loop.m_iLoopMax != 0)) {
        AkInt16 iMin = AkMax(1, iLoop + in_pNode->m_loop.m_iLoopMin);
        AkInt16 iMax = iLoop + in_pNode->m_loop.m_iLoopMax;
        if (iMin != iMax) {
            AkInt32 iRandom = AkRandomNext();
            iLoop = iRandom % (iMax - iMin + 1) + iMin;
        }
    }
    level.m_uLoop = iLoop;
    // Modes 1 and 3 keep their info in m_infos.
    bool bKept = (level.m_eKind & ~2u) == 1;
    if (bKept) {
        level.m_pInfo = fn_7100986740(in_pNode);
        level.m_uFlags = 3;
    } else {
        level.m_pInfo = fn_7100986900(in_pNode);
    }
    if (level.m_pInfo) {
        if (m_levels.AddLast(level)) {
            return AK_Success;
        }
    }
    if (!bKept && level.m_pInfo) {
        level.m_pInfo->fn_7100A60260();
    }
    return AK_Fail;
}

TUnk_988FC0Ref TUnk_986F70::fn_7100988FC0() {
    TUnk_988FC0Ref ref;
    ref.m_block.m_pBlock = 0;
    ref.m_block.m_uSize = 0;
    ref.m_block.m_pool = -1;
    if (m_blocks.m_length != 0) {
        const TUnk_CtxBlock& first = m_blocks.Begin()->m_block;
        ref.m_block.m_pBlock = first.m_pBlock;
        ref.m_block.m_uSize = first.m_uSize;
        ref.m_block.m_pool = first.m_pool;
        if (ref.m_block.m_pBlock) {
            ++*ref.m_block.m_pBlock;
        }
        m_blocks.Erase(0);
        TUnk_986F70 walker;
        walker.m_pTrack = m_pTrack;
        walker.fn_71009872D0(ref.m_block);
        for (AkStateMap<AkUInt32, TUnk_WalkerInfo>::Iterator it = walker.m_infos.Begin(); it != walker.m_infos.End(); ++it) {
            if (!walker.m_pTrack->fn_710097AC40((*it).key, (*it).item.m_pInfo, (*it).item.m_uCount)) {
                break;
            }
        }
        walker.fn_71009875C0();
    }
    return ref;
}

bool TUnk_986F70::fn_7100989290(const TUnk_CtxBlock& in_block) {
    TUnk_E5A270 reader(in_block.m_pBlock, in_block.m_uSize);
    return fn_71009892F0(&reader) == AK_Success;
}

AKRESULT TUnk_986F70::fn_7100989420(AK::IReadBytes* in_pReader) {
    AKRESULT eResult = AK_Fail;
    AkUInt16 uCount;
    if (in_pReader->Read<AkUInt16>(uCount)) {
        for (AkUInt32 i = 0; i < uCount; ++i) {
            AkUInt32 uKey;
            AkUInt8 eMode;
            AkUInt16 uItems;
            if (!in_pReader->Read<AkUInt32>(uKey)) {
                return AK_Fail;
            }
            if (!in_pReader->Read<AkUInt8>(eMode)) {
                return AK_Fail;
            }
            if (!in_pReader->Read<AkUInt16>(uItems)) {
                return AK_Fail;
            }
            TUnk_PlaylistInfo* pInfo = fn_7100986E80(eMode, uItems, 0);
            if (!pInfo) {
                return AK_Fail;
            }
            TUnk_WalkerInfo kept;
            kept.m_pInfo = pInfo;
            kept.m_uCount = uItems;
            if (!m_infos.Set(uKey, kept)) {
                return AK_Fail;
            }
            if (pInfo->fn_7100A61190(in_pReader, uItems) != AK_Success) {
                return AK_Fail;
            }
        }
        eResult = AK_Success;
    }
    return eResult;
}

AKRESULT TUnk_986F70::fn_7100989620(AK::IWriteBytes* in_pWriter) {
    AKRESULT eResult = AK_Fail;
    if (in_pWriter->Write<AkUInt16>(m_infos.m_length)) {
        for (AkStateMap<AkUInt32, TUnk_WalkerInfo>::Iterator it = m_infos.Begin(); it != m_infos.End(); ++it) {
            AkUInt32 uKey = (*it).key;
            AkUInt32 eMode = (*it).item.m_pInfo->fn_7100A60A50();
            if (!in_pWriter->Write<AkUInt32>(uKey)) {
                return AK_Fail;
            }
            if (!in_pWriter->Write<AkUInt8>(eMode != 0 ? 1 : 3)) {
                return AK_Fail;
            }
            if (!in_pWriter->Write<AkUInt16>((*it).item.m_uCount)) {
                return AK_Fail;
            }
            if ((*it).item.m_pInfo->fn_7100A61100(in_pWriter, (*it).item.m_uCount) != AK_Success) {
                return AK_Fail;
            }
        }
        eResult = AK_Success;
    }
    return eResult;
}

TUnk_989F50::TUnk_989F50(bool in_bFlag)
    : m_uDepth(0), m_iter(), m_uLevel(0), m_iTimeLeft(0), m_bUnbounded(true), m_bSkipCurrent(false), m_bInverse(false),
      m_bFlag(in_bFlag) {}

TUnk_989F50::TUnk_989F50(TUnk_E54930* in_pCtx, bool in_bFlag)
    : m_uDepth(0), m_iter(), m_uLevel(0), m_iTimeLeft(0), m_bUnbounded(true), m_bSkipCurrent(false), m_bInverse(false),
      m_bFlag(in_bFlag) {
    in_pCtx->fn_710098B2E0(this, false);
    m_bInverse = !in_bFlag;
}

TUnk_989F50::~TUnk_989F50() {}

AkInt64 TUnk_989F50::fn_710098A0A0() {
    if (!m_iter.m_pItem) {
        return 0x7FFFFFFFFFFFFFFF;
    }
    AkInt64 iOffset = stackOffset();
    return m_iter.fn_710098AD20() + iOffset;
}

TUnk_E551D8* TUnk_989F50::fn_710098A000(TUnk_E54108** out_ppParentNode) {
    TUnk_E56738* pSegmentCtx = m_iter.m_pItem->m_pCtx;
    if (pSegmentCtx) {
        TUnk_E551D8* pNode = pSegmentCtx->m_pNode;
        if (out_ppParentNode) {
            *out_ppParentNode = static_cast<TUnk_E54108*>(pNode->fn_7100975EB0());
        }
        return pNode;
    }
    if (out_ppParentNode) {
        *out_ppParentNode = m_iter.m_pCtx->fn_710097EED0();
        if (!*out_ppParentNode) {
            *out_ppParentNode = m_iter.m_pCtx->parentCtx()->fn_710097EED0();
        }
    }
    return 0;
}

void TUnk_989F50::fn_710098A720(AkListBareLight<TUnk_ChainCmd>& io_list, AkInt64 in_iTime) {
    in_iTime -= stackOffset();
    in_iTime -= m_iter.fn_710098AD20();
    m_iter.m_pItem->fn_7100971C80(io_list, in_iTime);
}

void TUnk_989F50::fn_710098A9E0(const TUnk_ChainIter& in_it) {
    m_bSkipCurrent = !in_it.m_pCtx->fn_710098DCB0();
    m_iter = in_it;
    m_bInverse = false;
}

void TUnk_989F50::fn_710098AA30(TUnk_97EF00* const& in_pItem) {
    AkUInt32 uLevel = m_uLevel - 1;
    if (uLevel != m_uDepth) {
        if (m_stack[uLevel] == in_pItem) {
            return;
        }
        m_iter = TUnk_ChainIter();
        // pops the stack down to the level
        for (AkInt32 i = m_uDepth - 1; i >= (AkInt32)uLevel; --i) {
            --m_uDepth;
        }
    } else {
        m_iter = TUnk_ChainIter();
    }
    m_stack[m_uDepth] = in_pItem;
    ++m_uDepth;
}

TUnk_97EF00* TUnk_989F50::fn_710098AAA0() {
    AkUInt32 uLevel = m_uLevel - 1;
    if (uLevel == m_uDepth) {
        return 0;
    }
    return m_stack[uLevel];
}

void TUnk_989F50::fn_710098AAD0(AkInt64 in_iTimeLeft, bool in_bUnbounded) {
    m_iTimeLeft = in_iTimeLeft;
    m_bUnbounded = in_bUnbounded;
}
