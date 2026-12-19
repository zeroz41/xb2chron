// Wwise (Audiokinetic) sound engine code with no symbols: the open-addressing hash tables of AkHashTable.cpp (see
// AkHashTable.h; the names are not the original's).
#include "AkAudiolib/Common/AkHashTable.h"

#include "AK/Tools/NX/AkPlatformFuncs.h"

void fn_7100A2AC60(AkHashTableBase<AkUInt32>* io_pTable, AK::IAkPluginMemAlloc* in_pAlloc) {
    if (io_pTable && io_pTable->m_pKeys) {
        in_pAlloc->Free(io_pTable->m_pKeys);
        io_pTable->m_pKeys = 0;
        io_pTable->m_pbOccupied = 0;
        io_pTable->m_pValues = 0;
        io_pTable->m_uNumSlots = 0;
        io_pTable->m_uNumUsed = 0;
    }
}

void fn_7100A2B310(AkHashTableBase<AkUInt64>* io_pTable, AK::IAkPluginMemAlloc* in_pAlloc) {
    if (io_pTable && io_pTable->m_pKeys) {
        in_pAlloc->Free(io_pTable->m_pKeys);
        io_pTable->m_pKeys = 0;
        io_pTable->m_pbOccupied = 0;
        io_pTable->m_pValues = 0;
        io_pTable->m_uNumSlots = 0;
        io_pTable->m_uNumUsed = 0;
    }
}

void fn_7100A2B360(AkHashTableBase<AkUInt64>* io_pTable) {
    if (io_pTable && io_pTable->m_pKeys) {
        AkUInt32 uNumSlots = io_pTable->m_uNumSlots;
        AKPLATFORM::AkMemSet(io_pTable->m_pbOccupied, 0, uNumSlots);
        io_pTable->m_uNumUsed = 0;
    }
}

AkInt32 fn_7100A2AD40(AkHashTableBase<AkUInt32>* io_pTable, AK::IAkPluginMemAlloc* in_pAlloc) {
    AkUInt32* pOldKeys = io_pTable->m_pKeys;
    bool* pbOldOccupied = io_pTable->m_pbOccupied;
    AkUInt8* pOldValues = io_pTable->m_pValues;
    AkUInt32 uOldNumSlots = io_pTable->m_uNumSlots;
    AkUInt32 uNumSlots = uOldNumSlots == 0 ? 2 : uOldNumSlots * 2;
    AkUInt32 uAlign = io_pTable->m_uValueAlign;
    AkUInt32 uOccupiedOffset = uNumSlots * sizeof(AkUInt32);
    AkUInt32 uValuesOffset = (uOccupiedOffset + uNumSlots + uAlign - 1) & ~(uAlign - 1);
    AkUInt32 uSize = uValuesOffset + uNumSlots * io_pTable->m_uValueSize;
    AkUInt8* pBlock = static_cast<AkUInt8*>(
        in_pAlloc->Malign(uSize, uAlign, "D:/wwise/SDK/source/SoundEngine/AkAudiolib/Common/AkHashTable.cpp", 198));
    if (!pBlock) {
        return -1;
    }
    AkUInt32* pKeys = reinterpret_cast<AkUInt32*>(pBlock);
    bool* pbOccupied = reinterpret_cast<bool*>(pBlock + uOccupiedOffset);
    AkUInt8* pValues = pBlock + uValuesOffset;
    AKPLATFORM::AkMemSet(pBlock, 0, uSize);
    io_pTable->m_pKeys = pKeys;
    io_pTable->m_pbOccupied = pbOccupied;
    io_pTable->m_pValues = pValues;
    io_pTable->m_uNumSlots = uNumSlots;
    io_pTable->m_uNumUsed = 0;
    if (pOldKeys) {
        AkUInt32 uValueSize = io_pTable->m_uValueSize;
        for (AkInt32 i = 0; i < (AkInt32)uOldNumSlots; i++) {
            if (pbOldOccupied[i]) {
                AkUInt32 uIndex = fn_7100A2AEA0(io_pTable, pOldKeys[i]);
                AKPLATFORM::AkMemCpy(pValues + uIndex * uValueSize, pOldValues + i * uValueSize, uValueSize);
            }
        }
        in_pAlloc->Free(pOldKeys);
    }
    return uNumSlots;
}

AkInt32 fn_7100A2B440(AkHashTableBase<AkUInt64>* io_pTable, AK::IAkPluginMemAlloc* in_pAlloc) {
    AkUInt64* pOldKeys = io_pTable->m_pKeys;
    bool* pbOldOccupied = io_pTable->m_pbOccupied;
    AkUInt8* pOldValues = io_pTable->m_pValues;
    AkUInt32 uOldNumSlots = io_pTable->m_uNumSlots;
    AkUInt32 uNumSlots = uOldNumSlots == 0 ? 2 : uOldNumSlots * 2;
    AkUInt32 uAlign = io_pTable->m_uValueAlign;
    AkUInt32 uOccupiedOffset = uNumSlots * sizeof(AkUInt64);
    AkUInt32 uValuesOffset = (uOccupiedOffset + uNumSlots + uAlign - 1) & ~(uAlign - 1);
    AkUInt32 uSize = uValuesOffset + uNumSlots * io_pTable->m_uValueSize;
    AkUInt8* pBlock = static_cast<AkUInt8*>(
        in_pAlloc->Malign(uSize, uAlign, "D:/wwise/SDK/source/SoundEngine/AkAudiolib/Common/AkHashTable.cpp", 198));
    if (!pBlock) {
        return -1;
    }
    AkUInt64* pKeys = reinterpret_cast<AkUInt64*>(pBlock);
    bool* pbOccupied = reinterpret_cast<bool*>(pBlock + uOccupiedOffset);
    AkUInt8* pValues = pBlock + uValuesOffset;
    AKPLATFORM::AkMemSet(pBlock, 0, uSize);
    io_pTable->m_pKeys = pKeys;
    io_pTable->m_pbOccupied = pbOccupied;
    io_pTable->m_pValues = pValues;
    io_pTable->m_uNumSlots = uNumSlots;
    io_pTable->m_uNumUsed = 0;
    if (pOldKeys) {
        AkUInt32 uValueSize = io_pTable->m_uValueSize;
        for (AkInt32 i = 0; i < (AkInt32)uOldNumSlots; i++) {
            if (pbOldOccupied[i]) {
                AkUInt32 uIndex = fn_7100A2B5A0(io_pTable, pOldKeys[i]);
                AKPLATFORM::AkMemCpy(pValues + uIndex * uValueSize, pOldValues + i * uValueSize, uValueSize);
            }
        }
        in_pAlloc->Free(pOldKeys);
    }
    return uNumSlots;
}
