#ifndef CLASSES_GF_GFPLAYCOMMPLUSFIELDGIMMICK_H
#define CLASSES_GF_GFPLAYCOMMPLUSFIELDGIMMICK_H

#include "classes/gf/GfPlayCom.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "mm/mtl/RTTI.h"
namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; }

namespace gf {
// Switch 2 only: table lbl_7100E2EF80 (its PtrSingleton base's at +0x58, offset 0x10), 0x30 bytes, m_rtti
// lbl_71011A9558. The class name follows its getFuncName string "PlayComMPlusFieldGimmick" (as GfPlayComMenuCommon's
// is "PlayComMenuCommon"). It starts the GfFieldGmkDropitem drop of a gimmick and waits for it, like
// GfPlayComCollect does for GfFieldCollect. The field names are not the original's.
class GfPlayComMPlusFieldGimmick : public GfPlayCom, public mm::mtl::PtrSingleton<GfPlayComMPlusFieldGimmick> {
public:
    explicit GfPlayComMPlusFieldGimmick(GF_OBJ_HANDLE* handle);
    static GfPlayComMPlusFieldGimmick* create(GF_OBJ_HANDLE* handle);
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0
    virtual const char* getFuncName() const {  // slot 3
        static const char* func = "PlayComMPlusFieldGimmick";
        return func;
    }
    virtual void start();  // slot 4
    virtual void end();  // slot 5
    virtual bool update(const fw::UpdateInfo& info, bool flag);  // slot 6
    static mm::mtl::RTTI m_rtti;

    unsigned int m_pause;     // GfGameScene::createPlayerPause's, end() destroys it
    GF_OBJ_HANDLE* m_handle;  // the gimmick's object, start() binds the drop to it
    int m_state;              // 0 until the drop's wait is over, then 1
    float m_time;             // seconds in state 1; update gives up after 5
};
}  // namespace gf

#endif
