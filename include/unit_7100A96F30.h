#ifndef UNIT_7100A96F30_H
#define UNIT_7100A96F30_H

#include "unit_7100A70AE0.h"

// Wwise spatial-audio code with no symbols, RTTI or donor; the class is known by its table only (TUnk_<table>) and
// the functions stay fn_<addr>.

// What TUnk_E5E978::fn_7100A97E40 keeps at +0x40 (TUnk_E60678's slot 2 passes fn_7100B3C0E0, its destructor null).
// The arguments are not read yet (role name, not the original's).
typedef void (*TUnk_E5E978Handler)();

// table 0x7100E5E978 (no RTTI; D2 fn_7100A97D00, D0 fn_7100A97DC0): a listed component of a game object (its base's
// table 0x7100E5E9A0, list lbl_71011CAB30), 0x50 bytes from pool 4 (built inline by TUnk_E60678's slot 2,
// fn_7100B3BFC0), kept at TUnk_A70410::m_pLinkedComp. Two pool-0 arrays at +0x20 / +0x30, the handler at +0x40.
class TUnk_E5E978 : public SpatialListedComponent<TUnk_E5E978> {
public:
    void fn_7100A96F30();                                  // empties both arrays (their lengths = 0)
    void fn_7100A97E40(TUnk_E5E978Handler in_pHandler);  // a new handler marks the game object's positions dirty
};

#endif
