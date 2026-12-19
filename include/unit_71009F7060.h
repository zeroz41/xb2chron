#ifndef UNIT_71009F7060_H
#define UNIT_71009F7060_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/Tools/Common/AkLock.h"
#include "unit_7100A48490.h"
#include "unit_7100A89490.h"
#include "unit_7100A06DD0.h"
#include "unit_7100A5D500.h"  // TUnk_E5CD48Visitor (slot 42)

// Wwise (Audiokinetic) 2024.1 node classes of unit_71009F7060 (no symbols or RTTI): known by their tables only, the
// names are placeholders (TUnk_<table>) and the member names roles, none is the original's.

// table 0x7100E59D90 (D2 fn_7100A02710, D0 fn_7100A029B0 traps: abstract; 0xE8 bytes): a node level directly under the
// node root, beside TUnk_E5C258, with a child array at +0xD0. Adds slots 87 (the child count) and 88 (pure). Its
// destructor is inline (TUnk_E59980's has it inlined; its own copy comes out with the table at the end of the unit).
// It overrides the root's slots 11..14, 16, 18, 19 and 42; 70 and 71 are the root's.
class TUnk_E59D90 : public TUnk_A4BE10 {
public:
    TUnk_E59D90() {}
    virtual ~TUnk_E59D90() {}
    // Slot 11 (fn_7100A02790): adds in_pChild when slot 88 allows it: files it by key, makes this its parent (slot 7)
    // and takes a reference; AK_Fail without memory, else slot 88's answer.
    AKRESULT fn_7100A4CB50(TUnk_A4BE10* in_pChild) override {
        AKRESULT eResult = fn_71009FFFE0(in_pChild);
        if (eResult == AK_Success) {
            bool bExists;
            TUnk_A4BE10** ppChild = m_children.fn_71009780C0(in_pChild->m_key, bExists);
            if (!ppChild) {
                return AK_Fail;
            }
            *ppChild = in_pChild;
            in_pChild->fn_7100A4C490(this);
            AddRef();
        }
        return eResult;
    }
    // Slot 12 (fn_71009F82D0): slot 11 on the node with key in_id (looked up with a reference, released after).
    AKRESULT fn_7100A4CB60(AkNodeObjectKey in_id) override {
        if (!in_id.m_id) {
            return AK_InvalidID;
        }
        TUnk_A4BE10* pChild = fn_7100978260(in_id);
        if (!pChild) {
            return AK_IDNotFound;
        }
        AKRESULT eResult = fn_7100A4CB50(pChild);
        pChild->Release();
        return eResult;
    }
    // Slot 13 (fn_7100A02820): unparents in_pChild, takes it out of m_children, runs slot 15 on it, drops the
    // reference slot 11 took.
    void fn_7100A4CB70(TUnk_A4BE10* in_pChild) override {
        if (in_pChild->fn_7100975EB0()) {
            in_pChild->fn_7100A4C490(0);
            m_children.Unset(in_pChild->m_key);
            fn_7100A4CBA0(in_pChild);
            Release();
        }
    }
    // Slot 14 (fn_7100A02940): slot 13 on the child with in_id's id, when there is one.
    void fn_7100A4CB80(AkNodeObjectKey in_id) override {
        TUnk_A4BE10** ppChild = m_children.Exists(in_id.m_id);
        if (ppChild) {
            fn_7100A4CB70(*ppChild);
        }
    }
    // Slot 16 (fn_71009F8380): adds the nodes of in_pKeys, then removes every child whose id is not among them.
    void fn_7100A4CC30(const AkNodeObjectKey* in_pKeys, AkUInt32 in_uCount) override {
        for (AkUInt32 i = 0; i < in_uCount; ++i) {
            fn_7100A4CB60(in_pKeys[i]);
        }
        if (m_children.m_length > in_uCount) {
            TUnk_A4BE10** it = m_children.m_items;
            while (it != m_children.m_items + m_children.m_length) {
                bool bFound = false;
                for (AkUInt32 i = 0; i < in_uCount; ++i) {
                    if ((*it)->m_key == in_pKeys[i].m_id) {
                        bFound = true;
                        break;
                    }
                }
                if (bFound) {
                    ++it;
                } else {
                    fn_7100A4CB70(*it);
                }
            }
        }
    }
    // Slot 18 (fn_71009F84C0): each child's ids at io_uIndex while there is room, then its own children one level down.
    void fn_7100A4CC80(AkUInt32& io_uNumItems, TUnk_A4CC80Info* out_pInfos, AkUInt32& io_uIndex,
                       AkUInt32 in_iDepth) override {
        for (TUnk_A4BE10** it = m_children.m_items; it != m_children.m_items + m_children.m_length; ++it) {
            if (io_uIndex < io_uNumItems) {
                out_pInfos[io_uIndex].m_id = (*it)->m_key;
                out_pInfos[io_uIndex].m_parentId = (*it)->fn_7100975EB0()->m_key;
                out_pInfos[io_uIndex].m_iDepth = in_iDepth;
            }
            ++io_uIndex;
            if (io_uIndex == io_uNumItems) {
                break;
            }
            (*it)->fn_7100A4CC80(io_uNumItems, out_pInfos, io_uIndex, in_iDepth + 1);
            if (io_uIndex == io_uNumItems) {
                break;
            }
        }
    }
    // Slot 19 (fn_71009F85E0): hands its arguments to each child in m_children (as TUnk_E54528's).
    void fn_7100A4B310(AkNodeArray<TUnk_A6F9E0*>& io_active, AkNodeArray<TUnk_A6F9E0*>& io_inactive,
                       AkNodeArray<TUnk_SwitchArg>& io_gameSyncs, bool in_bIsActive, TUnk_A70410* in_pGameObj,
                       AkUInt32 in_uUpdateGameSync, AkUInt32 in_uNewGameSyncValue) override {
        for (TUnk_A4BE10** it = m_children.m_items; it != m_children.m_items + m_children.m_length; ++it) {
            (*it)->fn_7100A4B310(io_active, io_inactive, io_gameSyncs, in_bIsActive, in_pGameObj, in_uUpdateGameSync,
                                 in_uNewGameSyncValue);
        }
    }
    // Slot 42 (fn_71009F8A00, also in TUnk_E59980's and TUnk_E59408's tables): the walker's slot 2 on each child,
    // stopping at the first answer other than AK_Success.
    AKRESULT fn_7100A4CE70(TUnk_E5CD48Visitor* in_pWalker) override {
        TUnk_A4BE10** it = m_children.m_items;
        while (it != m_children.m_items + m_children.m_length) {
            AKRESULT eResult = in_pWalker->fn_7100A5E250(*it++);
            if (eResult != AK_Success) {
                return eResult;
            }
        }
        return AK_Success;
    }
    virtual AkUInt32 fn_7100A029A0() { return m_children.m_length; }  // slot 87
    // Slot 88: whether in_pChild may be added (AK_Success; slot 11 adds it only then; named after TUnk_E59980's
    // overrider; the SDK's CanAddChild role, inferred).
    virtual AKRESULT fn_71009FFFE0(TUnk_A4BE10* in_pChild) = 0;

    AkNodeHybridArray<TUnk_A4BE10*, 8> m_children;  // +0xD0 (role name)
};

// An item of TUnk_E59980's list at +0x110 (0x18 bytes, items of 0x20; role names, not the original's).
struct TUnk_E59980Entry {
    AkUInt32 m_uBusID;        // +0x0 (role unproven)
    AkReal32 m_fTargetValue;  // +0x4 (role unproven)
    AkInt32 m_iTimeA;         // +0x8 (role unproven)
    AkInt32 m_iTimeB;         // +0xC (role unproven)
    AkUInt32 m_eCurve;        // +0x10 (role unproven)
    AkUInt32 m_uList;         // +0x14 (role unproven)
};

// An item of TUnk_E59980's fade lists at +0x138 / +0x160 (0x28 bytes, items of 0x30): a key and its fade (role names,
// not the original's).
struct TUnk_E59980KeyedFade {
    AkUInt32 m_uKey;            // +0x0 (role unproven)
    TUnk_E5A348 m_fade;         // +0x8
};

// table 0x7100E59980 (constructor fn_71009FDE10, D2 fn_71009FDEC0, D0 fn_71009FE470; 0x190 bytes): a bus-like node
// (inferred, the SDK's CAkBus role): a second child array at +0xE8 (slot 87 counts both), three item lists, and a
// place in s_buses while it lives. Its slots 89/90 (A026D0 = 4, A026E0 = 1) override TUnk_A1F340's type slots, 92 its
// slot fn_7100A08420 (index 1). Its own type slots and the base-thunk copies sit with TUnk_E59D90's at the end of the
// unit (inline).
class TUnk_E59980 : public TUnk_E59D90 {
public:
    TUnk_E59980();
    virtual ~TUnk_E59980();

    // Overrides of the root's pure slots (bodies not written).
    void fn_7100A10380(AkUInt32 in_index, const TUnk_A70410* in_pGameObj) override;  // slot 2: fn_71009FFFA0 (to fn_7100A9A5E0)
    void fn_7100A4C490(TUnk_A4BE10* in_pParent) override;  // slot 7 (fn_7100A01D00): empty
    // Slot 11 (fn_7100A00100): takes in_pChild from its old output bus (slot 13 there; nothing to do when it is this
    // bus), then as TUnk_E59D90's, but files a bus (type 4) in m_busChildren and makes this its output bus (slot 9);
    // AK_InsufficientMemory without memory.
    AKRESULT fn_7100A4CB50(TUnk_A4BE10* in_pChild) override;
    void fn_7100A4CB70(TUnk_A4BE10* in_pChild) override;  // slot 13 (fn_7100A00200)
    // Slot 14 (fn_7100A003C0): as TUnk_E59D90's, in m_busChildren for a bus key.
    void fn_7100A4CB80(AkNodeObjectKey in_id) override;
    // Slot 23 (fn_71009FE680, not written: the two-array walk near-miss is in lane s1's wip): hands it to every child,
    // m_busChildren first, then m_children.
    // Slot 21 (fn_71009FE560): while the bus is in use, every child of both arrays from the last one, as from a bus;
    // whether any answered true (inferred: the SDK's CAkBus::ExecuteAction).
    bool fn_7100977330(AkNodeActionParams& io_params) override;
    void fn_71009764A0(TUnk_A70410* in_pGameObj, TUnk_A4BE10* in_pNode, AkUInt32 in_playingID) override;
    void fn_7100975180(TUnk_975C60Params& in_rParams) override;  // slot 24
    void fn_7100976540(AkReal32 in_fMuteRatio, const TUnk_A43A80Arg* in_pItem, bool in_bIsFromBus) override;  // slot 26
    void fn_7100976700(AkReal32 in_fMuteRatio, TUnk_A70410* in_pGameObj, const TUnk_A43A80Arg* in_pItem,
                       bool in_bFlag) override;  // slot 27
    // slot 28 (fn_71009FE750): fn_7100A9A340 while the bus has an output bus
    void fn_7100976840(AkUInt32 in_id, TUnk_A70410* in_pGameObj, AkReal32 in_fValue) override;
    void fn_7100976980() override;  // slot 30
    void fn_7100976A80(TUnk_976A80Func in_pFunc, const TUnk_SwitchRtpcKey& in_key, void* in_pCookie) override;  // slot 31
    void fn_7100976BA0(bool in_bFlag, TUnk_A70410* in_pGameObj) override;  // slot 32 (fn_71009FFFB0)
    void fn_7100976CE0(AkUInt32 in_uValue, bool in_bFlag, TUnk_A70410* in_pGameObj) override;  // slot 33 (fn_71009FFFC0)
    void fn_7100976E20(TUnk_A70410* in_pGameObj) override;  // slot 34 (fn_71009FFFD0)
    AKRESULT fn_7100A4ACF0(TUnk_A4ACF0Params& io_params, bool in_bNewInstance, bool in_bSwitchingBus) override;  // slot 37
    void fn_7100A4AE90(TUnk_A4ACF0Params& io_params) override;  // slot 38
    // Slot 39: counts the bus's users (both kinds), then the output bus's; never the parent's (fn_7100A010C0).
    bool fn_7100A52050(AkUInt16 in_uForwardFlags) override;
    void fn_7100A52140(AkUInt16 in_uForwardFlags) override;  // slot 40 (fn_7100A01110): the reverse
    // Slot 46 (fn_71009FF1C0, not written): the modulator manager for the bus when its +0x50 block says so, then the
    // output bus's slot 46 (with the bus's id) when in_scope.m_bBusCheck is set or the output bus passes its tests.
    void fn_7100A4CE90(const TUnk_9FA500Record& in_params, const TUnk_A4CE90Scope& in_scope,
                       TUnk_A39CA0* io_pData) override;
    void fn_7100A488A0() override;  // slot 48
    void fn_7100A49250(AkUInt32 in_propID, TUnk_A70410* in_pGameObj, AkUInt32 in_eValueMeaning,
                       AkReal32 in_fTargetValue, AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) override;  // slot 49
    // Slot 51 (fn_7100A01FC0): as TUnk_E5C258's, for the bus's global entry only (nothing for a game object).
    void fn_7100A492F0(TUnk_A70410* in_pGameObj, AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) override;
    // slot 52 (fn_7100A02030): the node root's
    void fn_7100A51460(TUnk_A70410* in_pGameObj, AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) override;
    void fn_7100A49450(AkUInt32 in_eFadeCurve, AkInt32 in_transitionTime) override;  // slot 53 (fn_7100A02040)
    void fn_7100A4AF80(AkUInt16 in_uMax) override;  // slot 57 (fn_7100A00B90)
    TUnk_A4BE10* fn_7100A4AA70(AkUInt32 in_uIndex, TUnk_A4AA70Result& out_result,
                               TUnk_A70410* in_pGameObj) override;           // slot 64 (fn_7100A01D80)
    TUnk_A0B8D0* fn_7100A4A9F0(const void* in_pGameObj) override;  // slot 65 (fn_7100A01D70)
    void fn_7100A4ABE0(AkUInt32 in_uIndex, AkUInt32 in_uDataIndex, AkUInt32& out_uDataID,
                       const void* in_pGameObj) override;                   // slot 66 (fn_7100A01E90)
    AKRESULT fn_7100A4A3E0(AkUInt8*& io_pData, AkUInt32& io_ulDataSize) override;  // slot 73 (fn_7100A012F0)
    // slot 74 (fn_7100A01BF0): the child list, then the mask bits 48/49
    AKRESULT fn_7100A4A540(AkUInt8*& io_pData, AkUInt32& io_ulDataSize, bool in_bFlag) override;
    AKRESULT fn_7100A4A720(AkUInt8*& io_pData, AkUInt32& io_ulDataSize) override;  // slot 75 (fn_7100A01C40)
    AkUInt32 fn_7100A029A0() override;  // slot 87 (fn_71009F8AB0): both child arrays' counts
    AKRESULT fn_71009FFFE0(TUnk_A4BE10* in_pChild) override;  // slot 88
    // Slots 83..85 (fn_71009FF330 / F370 / F3B0): property 0x1D sets m_bBit4, 0x1B/0x1C m_bBit5 (85 takes a mask of
    // ids); 84/85 then run the root's, 83 only for the other ids.
    void fn_7100A4F200(AkUInt32 in_id, AkNodeParamTarget* io_pTarget, AkReal32 in_fValue,
                       AkReal32 in_fDelta) override;
    void fn_7100A4F2E0(bool in_bFlag, AkUInt32 in_uValue) override;
    void fn_7100A4F380(bool in_bFlag, const AkUInt64& in_uMask) override;
    // Slot 72 (fn_71009F8AA0, inline): slot 28 without the root's mask test.
    void fn_7100977110(AkUInt32 in_id, TUnk_A70410* in_pGameObj, AkReal32 in_fValue) override {
        fn_7100976840(in_id, in_pGameObj, in_fValue);
    }
    AkUInt32 fn_7100A083C0() override { return 4; }  // slot 89
    AkUInt32 fn_7100A083D0() override { return 1; }  // slot 90
    // Slot 91: reads its bank data (91 for an unexpected kind; not written; the bank readers fn_71009F1580 and
    // TUnk_9F3320::fn_71009F0760<TUnk_E59408> call it on a new bus; inferred the SDK's SetInitialValues).
    virtual AKRESULT fn_7100A01780(AkUInt8* in_pData, AkUInt32 in_ulDataSize);
    void fn_7100A08420() override { fn_7100A1F340(this, 1); }  // slot 92: back to index 1

    // Under s_lock: takes the bus out of s_pendingBuses when bit 6 of +0x18C says it is listed there and runs slot
    // 26 on it, then terms the array once it is empty.
    void fn_71009FE0A0();
    void fn_7100A01540();
    static TUnk_E59980* fn_71009FE520();  // a new one from pool 2 (fn_71009F5EA0 calls it)
    // Whether the bus has no output bus (a top bus; TUnk_1CA618::fn_71009DD060 calls it; role unproven).
    bool fn_71009FE770() const;
    // The sum of the fade values in m_fadesA (in_uList 0) or m_fadesB (otherwise; compared as a word, not a bool), at
    // least m_fMinVolumeDB (TUnk_E5A348's slot fn_7100A084A0 calls it; role unproven).
    AkReal32 fn_71009FE9E0(AkUInt32 in_uList);
    // Bus work run when m_uState is 2 (0x1FC bytes).
    void fn_7100A00BC0();
    void fn_7100A006E0(AkUInt32 in_uKey, AkReal32 in_fTargetValue, AkInt32 in_transitionTime, AkUInt32 in_eFadeCurve,
                       AkUInt32 in_uList);
    void fn_7100A00900(AkUInt32 in_uKey, AkInt32 in_transitionTime, AkUInt32 in_eFadeCurve, AkUInt32 in_uList);
    void fn_7100A00A60(AkUInt32 in_uKey);
    // Slot 38's check when the bus has m_uReserved and entries: a 0x38-byte message object (pool 1, TUnk_E5A180) with
    // m_uReserved, the bus's key...; AK_Success makes m_uState 2 (not written).
    AKRESULT fn_7100A00DC0();
    // Empty: TUnk_E5A348's slot 2 (fn_7100A084A0) calls it on its bus when its transition ends (fn_7100A00A50).
    void fn_7100A00A50();
    // When m_uState is 2: clears it and runs fn_7100A00BC0 (role unproven).
    void fn_7100A01190();
    // Property 0x3E of m_props, 0 when unset (fn_7100A9D180 calls it; role unproven).
    AkUInt32 fn_7100A02220();
    // Clamps io_fValue to property 0x3F (0 when unset) .. property 0x40 (100 when unset) (fn_7100A9D180 calls it;
    // role from the body).
    void fn_7100A02280(AkReal32& io_fValue);
    // Whether in_pBus is this bus or one of the output buses up from it (TUnk_A4BE10's fn_7100A4B000 asks the node's
    // output bus; role from the body).
    bool fn_7100A01160(TUnk_A4BE10* in_pBus);
    // TUnk_E5E320::fn_7100A88260 on this bus, then on the output buses up from it, until one answers true (callers
    // fn_7100984100, fn_7100A51F40; role from the body).
    bool fn_7100A01D20(AkUInt32 in_id, AkNodeArray<AkUInt32>& io_ids);
    // Sets m_channelConfig (a standard configuration keeps the supported speakers of its mask and counts them), then
    // tells the lower engine (fn_7100A9A6D0 with m_key) when it changed (role from the body).
    void fn_7100A011B0(AkChannelConfig in_channelConfig);
    // Sets m_iBusId on the bus and, when it changed, on its bus children (recursively); a top bus then has the lower
    // engine's mode set (fn_7100A9A6F0 with true) (role from the body; fn_7100A025E0 and TUnk_1CA618 call it).
    void fn_7100A02540(AkInt32 in_iBusId);
    // m_iBusId, else the first one set up the output buses (kept in m_iBusId); -1 when none is (inline in
    // fn_7100A025E0; role name, not the original's).
    AkInt32 ResolveBusId() {
        if (m_iBusId == -1) {
            for (TUnk_E59980* pBus = static_cast<TUnk_E59980*>(m_pOutputBus); pBus;
                 pBus = static_cast<TUnk_E59980*>(pBus->m_pOutputBus)) {
                if (pBus->m_iBusId != -1) {
                    m_iBusId = pBus->m_iBusId;
                    return m_iBusId;
                }
            }
            return -1;
        }
        return m_iBusId;
    }
    // Every bus in s_buses whose (resolved) id is in_iOldId takes in_iNewId (fn_7100A02540) (role from the body).
    static void fn_7100A025E0(AkInt32 in_iOldId, AkInt32 in_iNewId);
    // Mutes every bus of s_pendingBuses (slot 26 with ratio 0 and the bus as a 0x71 item) once, then tells
    // g_initSettings' background-music callback (inferred: the SDK's CAkBus::MuteBackgroundMusic).
    static void fn_7100A02340();
    // Undoes it: slot 26 with each bus's property 7 of its global values (1 when unset) (inferred: the SDK's
    // CAkBus::UnmuteBackgroundMusic).
    static void fn_7100A02420();

    AkNodeHybridArray<TUnk_A4BE10*, 8> m_busChildren;  // +0xE8: walked with m_children (fn_71009FE680) (role name)
    // +0x100: the constructor zeroes it; slot 38 (fn_7100A00FF0) runs fn_7100A00DC0 only when it is set, and that
    // passes it on (role unproven).
    AkUInt32 m_uReserved;
    // +0x104 (zeroed with +0x100 by one store): the bus's channel configuration (TUnk_A2AB10::fn_7100A2AA20 hands it
    // out; fn_7100A9BD70 tests its type and channel count).
    AkChannelConfig m_channelConfig;
    AkReal32 m_fMinVolumeDB;    // +0x108: -96.3 from the constructor (role unproven)
    AkStatePoolList<TUnk_E59980Entry> m_entries;  // +0x110 (role unproven)
    AkStatePoolList<TUnk_E59980KeyedFade> m_fadesA;    // +0x138 (role unproven)
    AkStatePoolList<TUnk_E59980KeyedFade> m_fadesB;    // +0x160 (role unproven)
    // +0x188: -1 from the constructor: then fn_7100A025E0 takes the first one set up the output buses (+0x78) (role
    // unproven).
    AkInt32 m_iBusId;
    // +0x18C bits 0..2: 0 from the constructor; fn_7100A01190 tests for 2 and clears it (role unproven)
    AkUInt8 m_uState : 3;
    AkUInt8 m_bBit3 : 1;        // 0 from the constructor (role unproven)
    AkUInt8 m_bBit4 : 1;        // 1 from the constructor (role unproven)
    AkUInt8 m_bBit5 : 1;        // 1 from the constructor (role unproven)
    AkUInt8 m_bPending : 1;     // bit 6: listed in s_pendingBuses (fn_71009FE0A0)
    AkUInt8 m_bBit7 : 1;        // not set by the constructor (role unproven)

    // lbl_71011CAB50: the buses waiting for fn_71009FE0A0 (under s_lock) (proposed name).
    static AkNodeArray<TUnk_E59980*> s_pendingBuses;
    // lbl_71011CAB60: every bus (under the global lock TUnk_A1F540; fn_7100A025E0 walks it by m_iBusId) (proposed name).
    static AkNodeArray<TUnk_E59980*> s_buses;
    // lbl_71011CAB70: set while the background music is muted (fn_7100A02340 / fn_7100A02420; proposed name).
    static bool s_bBGMMuted;
    // lbl_71011CAB71: cleared when the last bus goes (proposed name; role unproven).
    static bool s_bBusesListed;
    // lbl_71011CAB78: the lock of s_pendingBuses (proposed name).
    static CAkLock s_lock;
};

// table 0x7100E59408 (factory fn_71009F8180, pool 2; constructor fn_71009F8050, D2 fn_71009F80A0, D0 fn_71009F80D0;
// 0x190 bytes): a TUnk_E59980 answering 4 / 2 in the type slots.
class TUnk_E59408 : public TUnk_E59980 {
public:
    // fn_71009F8050 (not written: it calls TUnk_E59980's constructor, which a body here inlines. F8050..F8AF0 reads like
    // another file than fn_71009FDE10's: the destructor below tail-calls the base one instead of aliasing it).
    TUnk_E59408();
    virtual ~TUnk_E59408();
    AkUInt32 fn_7100A083C0() override;  // slot 89 (fn_71009F8AC0)
    AkUInt32 fn_7100A083D0() override;  // slot 90 (fn_71009F8AD0)

    static TUnk_E59408* fn_71009F8180();  // a new one from pool 2
};

// Empty functions with no callers and no references (placeholders; role unknown).
void fn_71009FD6B0();
void fn_71009FDE00();

#endif
