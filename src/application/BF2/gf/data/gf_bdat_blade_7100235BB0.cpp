#include "classes/gf/IDataBdat.h"
#include "classes/gf/GfBdatBlade.h"
#include "plugin/Bdat.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfDataBdat.h"

namespace gf {

unsigned int GfBdatBlade::getBLD_IdeaEnd() const {
    return Bdat::getIdTop(m_fpBLD_Idea->m_fp) + Bdat::getIdCount(m_fpBLD_Idea->m_fp);
}

}
