#ifndef UNIT_71009F3A30_H
#define UNIT_71009F3A30_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100A6FA10.h"  // TUnk_A6FDB0

// Wwise (Audiokinetic) 2024.1 code of unit_71009F3A30 (the bank manager's slots, see TUnk_9F3320 in
// unit_71009CF7B0.h), no symbols or RTTI: the names are not the original's.

// Under the global lock (TUnk_A1F540): the state manager's fn_7100A89680(true). The bus destructor
// (unit_71009F7060's TUnk_E59980) runs it when the last bus goes.
void fn_71009F3A30();

// A source description read from bank data (0x28 bytes, zeroed first; TUnk_9F3320::fn_71009F3A70 fills it, its callers
// hand m_uPluginID and m_media to TUnk_A6F9E0::fn_7100A6FC70; inferred the SDK's AkBankSourceData). The names are not
// the original's.
struct TUnk_9F3A70Source {
    AkUInt8 pad_0[4];
    AkUInt32 m_uPluginID;   // +0x4: its low 4 bits are the plug-in type (AkPluginType)
    TUnk_A6FDB0 m_media;    // +0x8
    AkUInt8* m_pParams;     // +0x18: a plug-in source's parameter block (in the bank data)
    AkUInt32 m_uParamsSize; // +0x20
};

class TUnk_9EB7D0;

// An item of a media entry's data list (from pool 16; TUnk_9EB340::fn_71009EB340 unlinks and frees it when its count
// drops to 0). The names are not the original's.
class TUnk_9F3CF0 {
public:
    // Gives the data back to its pool when the item owns it (types 1 and 4).
    void fn_71009F3CF0();

    TUnk_9F3CF0* m_pNextItem;  // +0x0
    AkUInt8* m_pData;          // +0x8: compared with a media handle's data
    AkUInt32 m_uSize;          // +0x10: m_pData's size (a media handle takes it with the data)
    AkUInt16 m_uRefCount;      // +0x14
    AkUInt8 m_eType;           // +0x16
    bool m_bFlag17;            // +0x17: the release frees a type 1 item only when it is set (role unproven)
    union {
        AkInt32 m_iPool;       // +0x18: the pool of m_pData (types 1 and 4)
        // +0x18: type 2: the loaded bank holding the data (a media handle takes a load count on it,
        // TUnk_9F33E0::fn_71009EFD60 / fn_71009F33E0)
        TUnk_9EB7D0* m_pSlot;
    };
};

#endif
