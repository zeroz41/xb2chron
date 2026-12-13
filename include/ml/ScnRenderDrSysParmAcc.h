#ifndef ML_SCNRENDERDRSYSPARMACC_H
#define ML_SCNRENDERDRSYSPARMACC_H

namespace ml { class DrMan; }
namespace ml { class DrPixlPostParm; }
namespace mm { class Vec3; }
namespace ml { class ScnRenderDrSys; }
namespace ml { class ScnRenderDrViewCtrl; }
namespace grlib { class CGLibTextureBuffer; }

namespace ml {
// a texture a scene's models are drawn with: setModelTexture passes the texture and the flag to DrMan as a
// DR_MODEL_TEXTURE, in the slot it names (the field names are not the original's)
struct ScnRenderDrMdlTexture {
    grlib::CGLibTextureBuffer* m_texture;
    unsigned int m_slot;
    bool m_enable;  // UIScreenObject::createOnMemory sets it
};

// access to a scene renderer's parameters, through its DrMan
class ScnRenderDrSysParmAcc {
public:
    ScnRenderDrSysParmAcc();  // DrMan::get()'s, view 0
    ScnRenderDrSysParmAcc(ScnRenderDrSys* render, int view);
    void setDOFOverride(bool enable);
    void setGlbSpd(float speed);  // SW2: DrMan::m_glbSpd
    void setMdlSpd(float speed);  // SW2: DrMan::m_mdlSpd
    void setToneMap(bool enable);
    void setOverrideToneMap(float value);
    // Switch 2 only (0x71007B2780, between setOverrideToneMap and setMotBlurOverride; not in 2.0.0): stores its flag
    // in DrMan::m_launchFlag400Off; FrameworkLauncher::mlthFnBuild passes !(build flags & 0x400). No name yet
    void fn_71007B2780(bool enable);
    void setMotBlurOverride(bool enable);
    void setMotBlur(bool enable);
    void setMotBlurDefault(bool enable);
    void setDOF(bool enable);
    bool isDOF() const;
    void setDoFPixlRatio(float ratio);
    void setDoFDistance(float distance);
    void setDoFRange(float range);
    void setDoFStrength(float strength);
    void setDoFLens(float lens);
    void setDoFBlend(float blend);
    void setDofHLvMode(bool enable);
    void setDofPixlLv(int level);  // 0..2, else 0
    void setDOFAutoFocus(bool enable);
    void setDOFFocusNum(int num);  // 0..11, else 0
    void setDOFFocusMin(float min);
    float getDoFPixlRatio() const;
    float getDoFDistance() const;
    float getDoFRange() const;
    float getDoFStrength() const;
    float getDoFLens() const;
    float getDoFBlend() const;
    bool isDofHLvMode() const;
    int getDofPixlLv() const;
    bool isDOFAutoFocus() const;
    int getDOFFocusNum() const;
    float getDOFFocusMin() const;
    void setPlaneCloudNum(unsigned int num);
    void setGlobalWind(const mm::Vec3& power);
    void setAutoReduction(bool enable);
    void setColorFilterOverride(bool enable);
    void setColorFilterNum(int num);
    void setColorFilterFarNum(int num);
    void setColorFilterFrm(float frame);
    void setRainDrop(bool enable);
    void setTimeVal(float time);  // the time of day, 0..1 of 24 hours
    void setWeather(int weather);
    void setWeatherFrame(float frame);
    // 2.0.0's symbols name it: sets a DrMan flag (DrMan::weatherFrmEnd). 1.0.0's getWeatherFrame at this place
    // forwarded to DrPixlPostParm::getWeatherFrame; 2.0.0 has both, and 3.0.1 only this one.
    void weatherFrmEnd();
    void setSeamMapAddPosMode(bool enable);
    void setSeamMapReadPos(const mm::Vec3& pos);
    void setSelectIdDisp(int index, bool off);  // off: DrMan::offGblIdx, else setGblIdx
    bool isMdlAllMiddleTexStm() const;
    bool isSeamMapRead() const;
    void setToonDirLightScale(bool enable);
    void setToonAmbient(bool enable);
    void setPlayerPos(const mm::Vec3& pos);
    void setCameraLight(bool enable);
    void createAddRenderView(ScnRenderDrViewCtrl* view);
    void deleteAddRenderView(ScnRenderDrViewCtrl* view);
    void setModelTexture(const ScnRenderDrMdlTexture& texture);
    void resetModelTexture(unsigned int slot);
    void setGlassBr(bool enable, unsigned int arg);
    bool isGlassBr();
    void setViewRenderSkip(unsigned int view, bool skip);
    void resetScene();
    void setAutoResetScene(bool enable);
    void setGamma(float gamma);
    void setCaptureMode(bool enable);
    // 2.0.0's symbols name it. What it does: stores the flag as a word at 0x1D50 of DrMan::get()'s DrMan (not through
    // the accessor's own m_drMan).
    void setRenderTexMode(bool flag);
    // Switch 2 only (0x71007B2D90, 0x71007B2DC0, 0x71007B2DF0, in this run of setters after setRenderTexMode; the
    // fw::RenderParam setters call them on a view-0 accessor): store the flag as a byte at 0x1D83, the flag as a
    // byte at 0x1D84 and the float at 0x1D88 of DrMan::get()'s DrMan. No names yet
    void fn_71007B2D90(bool flag);
    void fn_71007B2DC0(bool flag);
    void fn_71007B2DF0(float value);
    // Switch 2 only (0x71007B2E20, in this run of setters after setRenderTexMode): stores its float at 0x1F98 of
    // DrMan::get()'s DrMan; SeqManager's logout passes 0 after the glass break check. No name yet
    void fn_71007B2E20(float value);
    // 2.0.0's symbols name it. A member: its code is in this unit and reads the accessor's m_drMan. What it does:
    // returns DrMan::isSeamMapOn's answer on m_drMan; GfMapManager::isExistObj asks it (on a just-constructed
    // accessor) when no map object exists.
    bool isSeamMapOn() const;
    // Switch 2 only (no symbol names it; after setSelectIdDisp in the unit): stores mode clamped to 0..5 in DrMan's
    // m_seamReadErrMode (0x1DC0); fw::RenderParam::fn_710018FA70 calls it
    void fn_71007B2AB0(int mode);

    DrMan* m_drMan;                  // the renderer's (its 0x10)
    DrPixlPostParm* m_postParm;      // the DrMan's for the view (the name is not the original's)
    int m_view;                      // the constructor's
};
}  // namespace ml

#endif
