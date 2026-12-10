#ifndef CLASSES_GF_UNIT_710053DA00_H
#define CLASSES_GF_UNIT_710053DA00_H

#include "classes/gf/IGfObjListener.h"

namespace gf {
// Switch 2 only: an object of unit_710053DA00 that GfGameWaveBattle reaches through fn_710054D600 (+0x8 of its 0xA0
// object). It keeps a list of 0x10-byte nodes from +0x8 (u8 next index at node+9, head at +0x11) whose values carry an
// id at +0x8 (fn_710053D9E0). The mplus_ai plugin's aiSize (the Switch 2 twin of btl_ai's, which asks
// ai::AiManager::getNumFromId) asks it. No symbol, RTTI or donor names it (the name is not the original's).
// Table lbl_7100E3C738 (0xAA8 bytes): a GfObjManager listener (constructor fn_710053DE50 adds it, destructor
// fn_710053DF40 removes it; slot 0 fn_710053ED90).
class GfWaveBattleAiList : public ::gf::IGfObjListener {
public:
    GfWaveBattleAiList();
    virtual ~GfWaveBattleAiList();  // slot 1
    virtual void listenerGfObj(OBJEVT evt, GF_OBJ_HANDLE* handle, unsigned int arg);
    // the number of entries whose id is `id`
    int fn_710053E780(int id);

    unsigned char pad_8[0xAA0];
};
}  // namespace gf

#endif
