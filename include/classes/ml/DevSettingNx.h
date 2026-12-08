#ifndef CLASSES_ML_DEVSETTINGNX_H
#define CLASSES_ML_DEVSETTINGNX_H

#include "classes/ml/DevSetting.h"

namespace ml {
// Proposed name, not the original's: the symbols leave it unnamed (lbl_7100ECA000). th_dev_file_nx.cpp's .bss
// byte: which language DevSettingNx::getLang reports, 0 the device's, 1 Japanese (Framework::initialize: when
// "bdat/jp.bin" is there), 2 (Framework::initialize: the config's flag at 0x3C).
extern unsigned char g_devLangMode;
// table 0x7100B769C8
class DevSettingNx {
public:
    // out of line on Switch 2 (ml::DeviceNx::createDevice calls it); unlike Switch 1's inline copy it leaves the
    // language mode alone (it only stores the table)
    DevSettingNx();
    virtual ~DevSettingNx();  // slot 0
    virtual void initialize();  // slot 2
    virtual void finalize();  // slot 3
    // the device's language, 15 for none (1.0.0's name; initialize asserts "getLang() is DEV_LANG_INVALID!!")
    virtual LangType getLang() const;  // slot 4
    // 2.0.0's symbols name it. It fills DevSettingNx's slot 5. What it does: DevSetting::getLangList clears its
    // list and passes it here; returns the list (its epilogue moves the parameter to x0, and getLangList returns
    // what it answers).
    virtual mm::mtl::FixedVector<LangType, 17>& getLangList(mm::mtl::FixedVector<LangType, 17>& list) const;  // slot 5
    virtual void setAutoSleepExtended(SleepExtendType type);  // slot 6
    virtual bool isAutoSleepExtended() const;  // slot 7

    // a language and its code ("ja", "en-US", ...): the unit's static initializer builds a table of 15 in its
    // merged .bss block (lbl_7100ECDF40+0x2E8), so it has a constructor. The names are not the original's.
    struct LangCode {
        LangCode(LangType lang, const char* code) : m_lang(lang), m_code(code) {}
        LangType m_lang;
        const char* m_code;
    };
};
}  // namespace ml

#endif
