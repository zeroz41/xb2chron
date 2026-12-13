#ifndef UNIT_71009E7230_H
#define UNIT_71009E7230_H

#include "unit_71009CF7B0.h"
#include "unit_71009743E0.h"
#include "unit_7100A48490.h"

// Wwise (Audiokinetic) 2024.1 action classes, no symbols or RTTI: known by their tables only, the names are not the
// original's.

// An action with a list of excepted objects (table lbl_7100E585E8, 0x48 bytes; constructor fn_71009E7270 and
// destructor fn_71009E72B0 out of line, D0 fn_71009E7340; slot 9 pure). Lead (inferred, not applied): the SDK's
// CAkActionExcept. Its derived actions (unit_71009E97B0, unit_71009E9980) call the two structors.
class TUnk_E585E8 : public TUnk_E58508 {
public:
    TUnk_E585E8(AkUInt16 in_eActionType);  // fn_71009E7270
    virtual ~TUnk_E585E8();                // fn_71009E72B0

    // Reads the excepted list from a bank stream (fn_71009E7360; lead: SetExceptParams); the action-specific readers
    // of the derived classes end in it.
    AKRESULT fn_71009E7360(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize);

    // +0x38: the excepted objects (pool 0; the name is not the original's).
    AkNodeArray<AkNodeObjectKey> m_exceptList;
};

#endif
