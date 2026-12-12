#ifndef GF_GFREQCOMMAND_H
#define GF_GFREQCOMMAND_H

namespace gf { class GF_OBJ_HANDLE; class GfMapjumpInfo; class GfReqParam; class RQ_SETUP_PARTY; class RQ_SETUP_PARTY_DRIVER; enum SAVESLOT : int; }
namespace gf {
// the requests GfReqManager queues (GfReqManager's table comment names them gf::GfReqCommand's): only the ones
// called so far are declared
class GfReqCommand {
public:
    // after a blade's weapon changes: returns the request's handle, -1 when no party driver engages the blade
    static unsigned int reqRebuildPartyWeapon(unsigned int blade);
    // both return the request's handle (GfPlayComResetBlade::update keeps it for GfReqManager::isValid)
    static unsigned int reqChangeBladeWithSetId(unsigned int slot, int setId, bool flag);
    // 2.0.0's symbols name it, with no arguments (1.0.0's reqChangeBladeWithBladeId took a slot and a blade)
    static unsigned int reqPartySwitchForIra();
    // a wait-event request (GfPlayComWaitEvent::start keeps the handle and waits on GfReqManager::isValid)
    static unsigned int reqWaitEvent(float time, GF_OBJ_HANDLE* handle);
    // a map jump request: returns its handle (GfPlayComMapjump::start keeps it for GfReqManager::isValid)
    static unsigned int reqMapjump(const GfMapjumpInfo& info);
    // 2.0.0's symbols name it (its GfGameUtil::execAutoSave calls it too): returns its handle
    // (GfPlayComIraCampSave::start passes slot 22 and waits on GfReqManager::isValid)
    static unsigned int reqAutoSave(SAVESLOT slot);
    // the fld script plugin's startScript passes (0, name, true) and ignores the returned handle
    static unsigned int reqStartScript(unsigned int id, const char* name, bool start);
    // a save request: returns its handle (GfMenuObjBladeCreate::seqSave passes slot 22 and waits on
    // GfReqManager::isValid)
    static unsigned int reqSave(SAVESLOT slot);
    // GfManager::finalize's: the game framework's teardown; returns the request's handle (then stops the queue)
    static unsigned int reqDestroyGf();
    static unsigned int reqSaveOption();
    // 2.0.0's symbols name it. What it does: queues the save request for the slot with the request's second flag set
    // (reqSave leaves both clear); GfMenuObjBalloon::seqSave calls it.
    static unsigned int reqSaveForLastGame(SAVESLOT slot);
    // a party change request (execChangeParty runs it): returns its handle (SCOM_EXEC_CURRENT_BLADE::exec passes
    // the party GfGameParty::getCurrentPartyInfo fills after GfGameUtil::setBladeSelect)
    static unsigned int reqChangeParty(const RQ_SETUP_PARTY& party);
    // the drivers alone (GfMenuObjUtil::setupPartyDriver passes the party GfGameParty::getCurrentPartyInfo fills
    // with its drivers): returns the request's handle
    static unsigned int reqChangeParty(const RQ_SETUP_PARTY_DRIVER& party);
    // Placeholder name: new in 3.0.1. A member because it sits between reqChangeParty and reqChangeBladeWithSetId
    // and queues execChangeParty. What it does: queues a party change built from GfGameParty::getCurrentPartyInfo,
    // passed through fn_710063DFA0 first.
    static unsigned int fn_710063E640();
    // Placeholder name: a member because it sits between reqChangeParty and execChangeParty, which hand it their
    // party. What it does: moves the party's drivers (an Ira game: each party's members) forward over empty slots.
    static void fn_710063DFA0(RQ_SETUP_PARTY& party);

    // Placeholder name: 1.0.0 has the same function after execMapjump, unnamed too (fn_71005BE790). A member
    // because execChangeBladeWithSetId tail-calls it with its request's slot and set id. What it does: changes the
    // slot's blade to the set's.
    static void fn_710063FFA0(unsigned int slot, int setId);
    // Placeholder name: new on Switch 2, between execStartScript and its own exec fn_7100640B10. A member because it
    // queues a request like the req* above: -1 while fn_71006415A0 finds fn_7100640B10 queued, else the handle
    // GfReqManager::addCommand returns for an 8-byte request holding (flag, value). PadBattle's "screen_shot"
    // action passes (false, 0); TitleMain::update and ChainAttackManager call it too.
    static unsigned int fn_7100640A90(bool flag, int value);
    // Placeholder name: fn_7100640A90's exec, right after it (no symbol names it). What it does: hides the UI object
    // the request names (none: every menu unless its flag is set), waits four frames, saves a screenshot to the
    // album, then shows them again.
    static void fn_7100640B10(const GfReqParam* param);

    static void execSave(const GfReqParam* param);
    static void execSaveOption(const GfReqParam* param);
    static void execWaitEvent(const GfReqParam* param);
    static void execRebuildPartyWeapon(const GfReqParam* param);
    static void execChangeParty(const GfReqParam* param);
    static void execChangeBladeWithSetId(const GfReqParam* param);
    static void execPartySwitchForIra(const GfReqParam* param);
    static void execMapjump(const GfReqParam* param);
    static void execDestroyGf(const GfReqParam* param);
    static void execStartScript(const GfReqParam* param);
};
}  // namespace gf

#endif
