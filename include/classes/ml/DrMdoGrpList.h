#ifndef CLASSES_ML_DRMDOGRPLIST_H
#define CLASSES_ML_DRMDOGRPLIST_H

#include "ml/DrMdlMan.h"

namespace ml { class DrMdlBase; }
namespace ml { class DrMdlObj; }
namespace ml { class DrPixlShadowCacheObj; }
namespace mm { struct Vec3; }

namespace ml {
// Switch 2: the model lists of a DrMdoGrpObj (its member at 0x48, sizeof 0x80; no table). Switch 1 kept these fields
// and loops in DrMdoGrpObj itself; Switch 2's DrMdoGrpObj members only forward to the functions below, which sit in
// the DrResFetch unit (0x71008712D0..0x7100872A20). The class name and the field names are not the original's; the
// functions keep their placeholder names, each comment names the Switch 1 DrMdoGrpObj member whose body it carries.
class DrMdoGrpList {
public:
    typedef DrMdlMan::MdlList MdlList;

    // only DrMdoGrpObj's constructor makes one; clears the lists, m_listMax and m_pListBuf
    DrMdoGrpList();
    // calls fn_7100871320 (out of line: DrMdoGrpObj's destructor calls fn_7100871320 itself, then this)
    ~DrMdoGrpList();

    // deletes every model and frees m_pListBuf (models with m_dispFlags bit 13 go to DrMdlMan::fn_71007D3980
    // instead)
    void fn_7100871320();
    // DrMdoGrpObj's constructor: m_listMax = listNum clamped to 1..255, allocates m_pLists and m_ppList
    void fn_7100871780(unsigned int listNum);
    // DrMdoGrpObj::createInstantMdl: appends obj to m_entryList for list listIdx
    void fn_7100871850(DrMdlBase* obj, int listIdx);
    // DrMdoGrpObj::createInstantMdl: a model made by DrMdlMan::fn_71007D38C0, appended to m_createList
    DrMdlObj* fn_7100871890(const void* res, const char* name, int value, int listIdx);
    // DrMdoGrpObj's update (slot 2): updates the models, collects the lists that hold any into m_ppList and returns
    // whether any shown model (DrMdoCtlNom m_stateFlags bit 7) gave its box (max, min)
    bool fn_7100871960(mm::Vec3& max, mm::Vec3& min, unsigned int mask);
    // moves the new models into their lists and deletes the deleted ones (Switch 1's DrMdoGrpObj::updateList)
    void fn_7100871B20();
    // DrMdoGrpObj::dispOffUpdate
    void fn_7100871FA0();
    // DrMdoGrpObj::shadowRender
    void fn_7100872040(unsigned int mask);
    // DrMdoGrpObj::shadowCacheRender
    bool fn_7100872100(DrPixlShadowCacheObj& cacheObj, unsigned int mask);
    // DrMdoGrpObj::shadowCacheOnlyRender
    void fn_71008721E0(unsigned int mask);
    // DrMdoGrpObj::occRender
    void fn_7100872280(unsigned int mask);
    // DrMdoGrpObj::callShadowCacheUpdate
    void fn_7100872340(unsigned long value);
    // DrMdoGrpObj::callNomSetupRender and the callZSort* passes, in that order (DrMdoGrpObj passes the shadow view
    // mask to each; they do not read it)
    void fn_71008723E0(unsigned int mask);
    void fn_7100872480(unsigned int mask);
    void fn_7100872520(unsigned int mask);
    void fn_71008725C0(unsigned int mask);
    void fn_7100872660(unsigned int mask);
    void fn_7100872700(unsigned int mask);
    void fn_71008727A0(unsigned int mask);
    void fn_7100872840(unsigned int mask);
    void fn_71008728E0(unsigned int mask);
    void fn_7100872980(unsigned int mask);

    MdlList* m_pLists;  // 0x0, m_listMax lists at the start of m_pListBuf
    MdlList** m_ppList;  // 0x8, after the MdlList entries in the same allocation; the lists that hold models
    MdlList m_addLists[2];  // 0x10, by DrMan::s_nDblIdx; fn_7100871B20 moves them into m_pLists after resourceInit
    MdlList m_entryList;  // 0x30, fn_7100871850 appends to it; moved into m_pLists after resourceInit
    MdlList m_createList;  // 0x40, fn_7100871890 appends to it; moved into m_pLists
    MdlList m_delList;  // 0x50, the deleted models fn_7100871B20 deletes
    MdlList m_reservedList;  // 0x60, only the constructor clears it (not the original's)
    int m_listMax;  // 0x70
    int m_listNum;  // 0x74, the count of m_ppList the passes walk
    void* m_pListBuf;  // 0x78, m_listMax * 0x18 bytes
};
}  // namespace ml

#endif
