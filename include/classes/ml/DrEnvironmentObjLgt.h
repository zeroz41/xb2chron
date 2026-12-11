#ifndef CLASSES_ML_DRENVIRONMENTOBJLGT_H
#define CLASSES_ML_DRENVIRONMENTOBJLGT_H

#include "classes/ml/DrEnvironmentObj.h"
#include <string.h>

namespace ml { class DrCalcViewWork; }
namespace ml { class DrEnvironmentLgtList; }
namespace ml { class DrLightObj; }
namespace ml { class DrShdLgtMan; }
namespace ml { struct LgtObjData; }
namespace ml { struct LgtPosTreeRange; }
namespace ml { struct LgtPosData; }
namespace ml { class DrLightObjPnt; }
namespace ml { class DrLightObjSpt; }
namespace ml { class DrFogObjGbl; }
namespace ml { struct LgtGlbFogObj; }

namespace ml {
// table 0x7100B7B270
class DrEnvironmentObjLgt : public ::ml::DrEnvironmentObj {
public:
    // out of line (0x71007ECAA0; 1.0.0 has it out of line too, Switch 1 3.0.1 inlined it into
    // DrEnvironmentMan::createObj)
    DrEnvironmentObjLgt(const void* resource, DrMan* drMan, DrLightMan* lightMan, DrFogMan* fogMan, int lgtArg);
    virtual ~DrEnvironmentObjLgt();  // slot 0
    virtual void resourceInit();  // slot 2
    virtual void update();  // slot 3
    virtual void renderLgt();  // slot 4
    virtual void debugRenderLgt();  // slot 5
    virtual void debugRenderLgt2D();  // slot 6
    virtual void setFrame(float);  // slot 7
    virtual void changeMemCall(void const*);  // slot 8

    void releaseLgt();
    void setupLgt(int);
    void setupPoint(DrEnvironmentLgtList* list, DrLightObjPnt* light, const LgtObjData* data, const LgtPosData* pos);
    void setupSpot(DrEnvironmentLgtList* list, DrLightObjSpt* light, const LgtObjData* data, const LgtPosData* pos);
    void updatePosLgt();
    void setupOfsPos();
    void setupCalcMatrix();
    void calcTreePos(const LgtPosTreeRange* node, DrCalcViewWork* work);
    void calcLgtObj(int idx, DrCalcViewWork* work);

    // per light type callbacks (s_pCallEnvRelase, s_pCallEnvChk, s_pCallCalcEnv, s_pCallLgtRender, s_pCallLgtRender2D)
    void callback_Relase_Non(DrLightObj* light);
    void callback_Relase_Point(DrLightObj* light);
    void callback_Relase_Spot(DrLightObj* light);
    bool callback_Chk_Ambinet_Directional(DrEnvironmentLgtList* list, DrCalcViewWork* work, const LgtObjData* data);
    bool callback_Chk_Point(DrEnvironmentLgtList* list, DrCalcViewWork* work, const LgtObjData* data);
    bool callback_Chk_Spot(DrEnvironmentLgtList* list, DrCalcViewWork* work, const LgtObjData* data);
    bool callback_Chk_non(DrEnvironmentLgtList* list, DrCalcViewWork* work, const LgtObjData* data);
    bool callback_Chk_LocalIBL(DrEnvironmentLgtList* list, DrCalcViewWork* work, const LgtObjData* data);
    bool callback_Calc_Ambient(DrEnvironmentLgtList* list, DrCalcViewWork* work);
    bool callback_Calc_Directional(DrEnvironmentLgtList* list, DrCalcViewWork* work);
    bool callback_Calc_Point(DrEnvironmentLgtList* list, DrCalcViewWork* work);
    bool callback_Calc_Spot(DrEnvironmentLgtList* list, DrCalcViewWork* work);
    bool callback_Calc_Non(DrEnvironmentLgtList* list, DrCalcViewWork* work);
    bool callback_Calc_LocalIBL(DrEnvironmentLgtList* list, DrCalcViewWork* work);
    void callback_Ren_Non(DrLightObj* light, DrShdLgtMan* shdLgtMan);
    void callback_Ren_Point(DrLightObj* light, DrShdLgtMan* shdLgtMan);
    void callback_Ren_Spot(DrLightObj* light, DrShdLgtMan* shdLgtMan);
    void callback_Ren2D_Non(DrLightObj* light, DrShdLgtMan* shdLgtMan);
    void callback_Ren2D_LocalIBL(DrLightObj* light, DrShdLgtMan* shdLgtMan);
    void callback_Fog_Gbl(DrFogObjGbl* fog, DrCalcViewWork* work, const LgtGlbFogObj* data);

    // indexed by LgtObjData::m_type (7 light types)
    static void (DrEnvironmentObjLgt::*s_pCallEnvRelase[7])(DrLightObj*);
    static bool (DrEnvironmentObjLgt::*s_pCallEnvChk[7])(DrEnvironmentLgtList*, DrCalcViewWork*, const LgtObjData*);
    static bool (DrEnvironmentObjLgt::*s_pCallCalcEnv[7])(DrEnvironmentLgtList*, DrCalcViewWork*);
    static void (DrEnvironmentObjLgt::*s_pCallLgtRender[7])(DrLightObj*, DrShdLgtMan*);
    static void (DrEnvironmentObjLgt::*s_pCallLgtRender2D[7])(DrLightObj*, DrShdLgtMan*);
    // indexed by LgtGlbFogObj::m_type
    static void (DrEnvironmentObjLgt::*s_pCallFogCall[1])(DrFogObjGbl*, DrCalcViewWork*, const LgtGlbFogObj*);
};
}  // namespace ml

#endif
