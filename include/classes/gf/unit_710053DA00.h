#ifndef CLASSES_GF_UNIT_710053DA00_H
#define CLASSES_GF_UNIT_710053DA00_H

#include "classes/gf/IGfObjListener.h"
#include "mm/mtl/FixedList.h"

namespace fw { class UpdateInfo; }
namespace gf { class GfWaveBattleAiData; }

namespace gf {
// Switch 2 only: an object of unit_710053DA00 that GfGameWaveBattle reaches through fn_710054D600 (+0x8 of its 0xA0
// object): the wave battle's twin of ai::AiManager (a FixedList of 128 GfWaveBattleAiData) with the 32 script slots
// of ai::AiScriptManager (script ids from 36, each started from its GfBdatMP Ai row's "Script"). The mplus_ai
// plugin's aiSize (the Switch 2 twin of btl_ai's, which asks ai::AiManager::getNumFromId) asks it. No symbol, RTTI
// or donor names it (the name is not the original's).
// Table lbl_7100E3C738 (0xAA8 bytes): a GfObjManager listener (constructor fn_710053DE50 adds it, destructor
// fn_710053DF40 removes it; slot 0 fn_710053ED90).
class GfWaveBattleAiList : public ::gf::IGfObjListener {
public:
    typedef mm::mtl::FixedList<GfWaveBattleAiData*, 128> DataList;
    enum { SCRIPT_COUNT = 32, FIRST_SCRIPT_ID = 36 };
    // ai::AiScriptManager's states (the names describe the transitions; the original names are unknown)
    enum ScriptState { Empty, PendingLoad, Loading, Active, PendingDestroy, PendingReload };
    // one script slot (the name is not the original's)
    struct Script {
        // loads, starts and ends the slot's script as its state asks (ai::AiScriptManager::_update's case for one
        // slot; the name is not the original's)
        void fn_710053E330();

        int m_index;  // the slot's index: its script id is FIRST_SCRIPT_ID + it (the name is not the original's)
        int m_id;     // the GfBdatMP Ai row (the name is not the original's)
        int m_users;  // the AI data using it (the name is not the original's)
        ScriptState m_state;
    };
    // the 32 slots, all empty (the name is not the original's)
    struct ScriptTable {
        ScriptTable();

        Script m_scripts[SCRIPT_COUNT];
    };

    GfWaveBattleAiList();
    virtual ~GfWaveBattleAiList();  // slot 1
    virtual void listenerGfObj(OBJEVT evt, GF_OBJ_HANDLE* handle, unsigned int arg);
    // every AI data deleted and its script released, the slots updated, then all emptied (ai::AiManager::_clear's
    // place; the name is not the original's)
    void fn_710053DFC0();
    // the AI data updated, then the script slots (ai::AiManager::update's place; the name is not the original's)
    void fn_710053E1E0(const fw::UpdateInfo& info);
    // a new AI data for the handle and its Ai row, its script slot taken (ai::AiManager::regist's place; the name
    // is not the original's)
    void fn_710053E470(GF_OBJ_HANDLE* handle, int id);
    // the handle's AI data deleted and its script released (ai::AiManager::unregist's place; the name is not the
    // original's)
    void fn_710053E5A0(GF_OBJ_HANDLE* handle);
    // the index-th AI data of the row `id`, nullptr without one (ai::AiManager::getDataFromId's place)
    GfWaveBattleAiData* fn_710053E6E0(int id, int index);
    // the number of entries whose id is `id` (ai::AiManager::getNumFromId's place)
    int fn_710053E780(int id);
    // every script slot emptied (the name is not the original's)
    void fn_710053E7F0();
    // the slot of the row `id`, -1 without one (the name is not the original's)
    int fn_710053E900(int id);
    // the first empty slot, -1 without one (the name is not the original's)
    int fn_710053EB80();

    DataList m_dataList;         // the name is not the original's
    ScriptTable m_scriptTable;   // the name is not the original's
};
}  // namespace gf

#endif
