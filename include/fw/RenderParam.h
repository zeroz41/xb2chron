#ifndef FW_RENDERPARAM_H
#define FW_RENDERPARAM_H

namespace mm { class Vec3; }

namespace fw {
// the camera (view) a render setting is for: it is the view index ml::ScnRenderDrSysParmAcc and
// ml::ScnRenderDrEnvColi take
enum CAMERA_TYPE : int;

// the game's access to the scene renderer's settings: each builds an ml::ScnRenderDrSysParmAcc on the Framework's
// scene renderer for a view and hands it on (no table; the parameter names are not the original's)
class RenderParam {
public:
    static void initialize();
    static void finalize();
    static void setPlayerPosition(const mm::Vec3& pos, CAMERA_TYPE type);
    // whether pos is in a room of the environment collision
    static bool isRoom(const mm::Vec3& pos, CAMERA_TYPE type);
    static void setMotionBlur(bool enable, CAMERA_TYPE type);
    // the time of day from hours and minutes
    static void setTime(unsigned int hour, unsigned int minute, CAMERA_TYPE type);
    // the weather, changing over sec seconds (ml::ScnRenderDrSysParmAcc::setWeatherFrame gets sec over
    // ml::DevGraph::getFrameSyncSec); 2.0.0's symbols spell the float
    static void setWeather(unsigned int weather, float sec, CAMERA_TYPE type);
    static int getWindIndex(CAMERA_TYPE type);
    static void setGlobalWindPower(const mm::Vec3& power, CAMERA_TYPE type);
    static void setColorFilter(int num, int farNum, float time, CAMERA_TYPE type);
    static void resetColorFilter(float time, CAMERA_TYPE type);
    static void setCloudSea(unsigned int num);
    static void resetScene();
    // 2.0.0's symbols name it. It takes no object (it sits among RenderParam's, after finalize). What it does:
    // whether the seam map is read (ml::ScnRenderDrSysParmAcc::isSeamMapRead for view 0 of the Framework's scene
    // renderer).
    static bool isSeamMapRead();
    // 2.0.0's symbols name it. It takes no object, and it sits at the start of CommonResource.cpp's split (1.0.0's
    // CommonResource.o starts at search; its code is RenderParam's pattern, so it likely ends the unit before). What
    // it does: builds an ml::ScnRenderDrSysParmAcc for view 0 of the Framework's scene renderer and hands the flag
    // to its setRenderTexMode (DrMan's word at 0x1D50). Called by gf::GfManager::initialize and resetGameType.
    static void setRenderTypeDlc(bool flag);
    // new on Switch 2 (between setRenderTypeDlc and fn_710018FFB0 in CommonResource.cpp's split, same accessor
    // pattern): hands the flag to fn_71007B2D90 (DrMan's byte at 0x1D83); when it is false it also clears what
    // fn_710018FFB0 and fn_7100190010 set. event::Manager::update calls it. No name yet
    static void fn_710018FF40(bool flag);
    // new on Switch 2 (after setRenderTypeDlc in CommonResource.cpp's split): builds an ml::ScnRenderDrSysParmAcc
    // for view 0 of the Framework's scene renderer and hands the flag to fn_71007B2DC0 (DrMan's byte at 0x1D84).
    // event::CamMotion::play and stop call it.
    static void fn_710018FFB0(bool flag);
    // new on Switch 2, the float partner of fn_710018FFB0: hands value to fn_71007B2DF0 (DrMan's float at 0x1D88).
    // event::CamMotion::play and stop call it (stop with 0).
    static void fn_7100190010(float value);
    // new on Switch 2 (in PointerMap's split, before setWeather): builds an ml::ScnRenderDrSysParmAcc for view 0
    // of the Framework's scene renderer and hands value to fn_71007B2AB0, which clamps it to 0..5 and stores it in
    // DrMan's word at 0x1DC0. gf::GfPlayComEventFade::update calls it with 4 before isSeamMapRead.
    static void fn_710018FA70(int value);
};
}  // namespace fw

#endif
