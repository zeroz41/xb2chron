#include "classes/ui/UIListInfoBase.h"
#include "classes/ui/UIListInfo.h"
#include "gf/QuestID.h"
#include "gf/QuestListAcc.h"
#include "gf/GfQuestInfo.h"
#include "classes/gf/GfMenuQuestList.h"
#include "mm/mtl/Vector.h"
#include "classes/gf/GfAllocator.h"

namespace gf {

GfMenuQuestList::GfMenuQuestList() : ::ui::UIListInfo< ::gf::QuestID>(getAllocator(ALLOCATOR(0))) {}

GfMenuQuestList::~GfMenuQuestList() {
    ;  // the original stores the table: its body had a statement the build compiles away
}

GfMenuQuestList* GfMenuQuestList::create() {
#line 41
    GfMenuQuestList* list = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfMenuQuestList;
    list->addRef();
    return list;
}

}  // namespace gf

template void ui::UIListInfo<gf::QuestID>::addContents(const gf::QuestID&);
