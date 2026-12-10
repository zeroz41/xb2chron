#include "classes/fw/SoundResSourceManager.h"

#include "fw/Allocator.h"
#include "mm/mtl/Map.h"

namespace fw {

SoundVariableTable::SoundVariableTable() : m_variables(Allocator::getProcAllocator()) {}

SoundVariableTable::~SoundVariableTable() {}

void SoundVariableTable::setVariable(const char* name, int value) {
    mm::mtl::FixStr<64> key(name);
    mm::mtl::Map<mm::mtl::FixStr<64>, int>::iterator it = m_variables.find(key);
    if (it != m_variables.end()) {
        it->second = value;
        return;
    }
    m_variables.insert(mm::mtl::Map<mm::mtl::FixStr<64>, int>::value_type(key, value));
}

bool SoundVariableTable::getVariable(const char* name, int* value) const {
    mm::mtl::FixStr<64> key(name);
    mm::mtl::Map<mm::mtl::FixStr<64>, int>::const_iterator it = m_variables.find(key);
    if (it == m_variables.end()) {
        return false;
    }
    *value = it->second;
    return true;
}

}  // namespace fw
