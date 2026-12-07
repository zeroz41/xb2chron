#define MM_LIB_FROM_MONOLIB_MM
#include "classes/ml/IniParser.h"
#include "classes/ml/LanguageInfo.h"
#include "ml/MlMem.h"
#include "mtl/MemManager.h"
#include <string.h>

namespace ml {

LanguageInfo::LanguageInfo() : pad_08(nullptr), pad_28(nullptr), pad_30(0) {}

LanguageInfo::~LanguageInfo() {}

void LanguageInfo::initialize(mtl::ALLOC_HANDLE) {
    get()->m_table.reserve(MlMem::getProductMem(), 64);
}

}  // namespace ml
