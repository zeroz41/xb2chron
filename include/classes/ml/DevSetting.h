#ifndef CLASSES_ML_DEVSETTING_H
#define CLASSES_ML_DEVSETTING_H

#include "classes/mm/mtl/PtrSingleton.h"
#include "mm/mtl/FixedVector.h"

namespace ml { class DevSetting; }

namespace ml {
// a language the device setting names (fw::LangUtil keeps them as fw::LangType of the same value)
enum LangType : unsigned int {};
// how far the console's auto-sleep is extended: DevSettingNx::setAutoSleepExtended takes 0 (not), 1, 2 (unsafe)
enum SleepExtendType {};
class DevSettingNx;
}  // namespace ml

namespace ml {
// table 0x7100B761B0
class DevSetting : public ::mm::mtl::PtrSingleton< ::ml::DevSetting> {
public:
    // inline: ml::DeviceNx::createDevice builds it (the original has no out-of-line copy)
    DevSetting() : m_impl(nullptr) {}
    virtual ~DevSetting();  // slot 0
    static LangType getLang();  // the device's language
    // the languages there are; returns list (the null-object path returns it, the other its impl's answer). Switch 2
    // holds 17 (the list's size sits at 0x48; DevSettingNx::getLangList skips the end value 17, Switch 1's 15)
    static mm::mtl::FixedVector<LangType, 17>& getLangList(mm::mtl::FixedVector<LangType, 17>& list);
    static void setAutoSleepExtended(SleepExtendType type);

    // 0x08 the platform object: the destructor deletes it, the statics forward to it (the name is not the original's)
    DevSettingNx* m_impl;
    // the language getLang returns without a platform object; DevSettingNx::initialize sets it
    static LangType m_defaultLang;
};
}  // namespace ml

#endif
