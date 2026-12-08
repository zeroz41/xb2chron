#ifndef CLASSES_ML_DRMDOGRPOBJ_H
#define CLASSES_ML_DRMDOGRPOBJ_H

#include "classes/ml/DrMdlBase.h"
#include "classes/ml/DrResMdoSortGrp.h"
#include "classes/ml/DrMdoGrpList.h"

namespace ml { class DrPixlShadowCacheObj; }
namespace ml { class DrMdlObj; }

namespace ml {
// table 0x7100B7AC78
class DrMdoGrpObj : public ::ml::DrMdlBase {
public:
    DrMdoGrpObj(int viewNum, unsigned int listNum);
    virtual ~DrMdoGrpObj();  // slot 0
    virtual void update();  // slot 2
    virtual void dispOffUpdate();  // slot 3
    virtual void resourceInit() {}  // slot 5
    virtual void shadowRender();  // slot 6
    virtual bool shadowCacheRender(ml::DrPixlShadowCacheObj&);  // slot 7
    virtual void shadowCacheOnlyRender();  // slot 9
    virtual void callShadowCacheUpdate(unsigned long);  // slot 11
    virtual void occRender();  // slot 12
    // a model of the group from a model resource and its name (fw::EffectManager::createMdl hands on its resource,
    // name and last argument; the parameter names are not the original's)
    // Switch 2 takes an int after the name (createMdl's second argument; handed to the new model's slot-17 setup with
    // the name)
    DrMdlObj* createInstantMdl(const void* res, const char* name, int value, unsigned int option);
    void callNomSetupRender();
    void callZSortNomZpreePassRender();
    void callZSortThicknessRenderFirst();
    void callZSortThicknessRenderSecond();
    void callZSortNomRender();
    void callZSortGBuffRender();
    void callZSortLightPrePassRender();
    void callZSortNomAlphaRender();
    void callZSortNomSpAlphaRender();
    void callZSortNomRefractionRender();

    DrResMdoSortGrp m_sortGrp;  // 0x28
    // Switch 2: the model lists and their loops moved into a member (sizeof 0xC8: the D0's operator delete size)
    DrMdoGrpList m_list;  // 0x48
};
}  // namespace ml

#endif
