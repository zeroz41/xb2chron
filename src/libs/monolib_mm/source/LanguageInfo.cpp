#define MM_LIB_FROM_MONOLIB_MM
#include "classes/ml/IniParser.h"
#include "classes/ml/LanguageInfo.h"
#include "ml/MlMem.h"
#include "mtl/MemManager.h"
#include <string.h>

namespace ml {

#ifndef XC2_SW2
// Switch 2 has none of IniParser (2.0.0 and Switch 1's 3.0.1 put getCode, splitToken, parse, getLine, getKeyValue
// and KeyParam's copy before LanguageInfo in this unit; Switch 2's unit has none of them), and with this function's
// "" first in the strings, initialize's "no name" would not start the string section (the original's adr needs it to)
const char* IniParser::getKeyValue(const char* key, const char* section) const {
    for (const KeyParam* it = m_keys.begin(); it != m_keys.end(); ++it) {
        if (strcmp(it->m_section.m_str, section) == 0 && strcmp(it->m_key.m_str, key) == 0) {
            return it->m_value.m_str;
        }
    }
    return "";
}
#endif

LanguageInfo::LanguageInfo() : pad_08(nullptr), pad_28(nullptr), pad_30(0) {}

LanguageInfo::~LanguageInfo() {}

void LanguageInfo::initialize(mtl::ALLOC_HANDLE) {
    get()->m_table.reserve(MlMem::getProductMem(), 64);
}

}  // namespace ml
