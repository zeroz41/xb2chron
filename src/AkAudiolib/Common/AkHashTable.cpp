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
