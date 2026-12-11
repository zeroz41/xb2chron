#ifndef CLASSES_GMK_TUNK_E47640_H
#define CLASSES_GMK_TUNK_E47640_H

#include "classes/gmk/AGmkBase.h"

namespace gf { class GF_OBJ_HANDLE; }

namespace gmk {
// Switch 2 only: the gimmick of kind 0x41 (getGmkType fn_71006B9600 returns it), table lbl_7100E47640; its
// functions are in GmkElevator.cpp's range (destructors fn_71006B9550 / fn_71006B95B0, dispose fn_71006AB1F0, update
// fn_71006AB340, onGobEvent fn_71006AB7C0). No symbol, RTTI or donor names it.
class TUnk_E47640 : public ::gmk::AGmkBase {
public:
    virtual ~TUnk_E47640();  // slot 0
    virtual gmk::GmkType getGmkType() const { return TYPE; }  // slot 2
    virtual void dispose();  // slot 5
    virtual void update(float);  // slot 6
    virtual void onGobEvent(gf::IGfObjListener::OBJEVT, gf::GF_OBJ_HANDLE*);  // slot 8
    static const gmk::GmkType TYPE = gmk::GmkType(0x41);

    // an object handle, (GF_OBJ_HANDLE*)-1 for none (unit_71005B9C90's fn_71005BA1C0 tests it; the name is not the
    // original's)
    gf::GF_OBJ_HANDLE* m_handle;  // 0x48
};
}  // namespace gmk

#endif
