#ifndef CLASSES_EFFECT_SYSTEMMANAGER_H
#define CLASSES_EFFECT_SYSTEMMANAGER_H

#include "mm/mtl/FixedVector.h"
#include "mm/mtl/FixedArray.h"
#include "classes/ml/threadval.h"
#include "ptlib/forcefield/FfManager.h"
#include "effect/SendParam.h"

namespace mtl { class ALLOC_HANDLE; }
namespace ptlib { class DrDrawWorkInfoEF; }

namespace effect {
class IEffectCallBack;

// table 0x7100E52648 (Switch 2; Switch 1 0x7100B80770), 0x1B0350 bytes (create)
class SystemManager {
public:
    // one queued request of the es_ functions, run by es_command_core (the field names are not the original's)
    // the es_ functions build one on the stack (the send parameters default-constructed) and copy it into the queue
    struct Command {
        unsigned int m_type;
        unsigned char pad_4[0x4];
        unsigned long m_data;  // the resource, pack or instance the command works on
        unsigned int m_handle;
        SendParam m_param;
        // the arguments of the command types that need more than the send parameters
        union {
            bool m_flag;  // es_create's flag
            int m_disp;   // es_set_disp's value
            // es_set_param_cas's caster and values; es_fade_core (null caster) and es_remove_cas use the caster and
            // the frames
            struct {
                const void* m_cas;
                union {
                    int m_frames;
                    struct {
                        bool m_hasName;
                        unsigned char m_type;
                        unsigned short m_flag;
                    } m_info;
                };
                float m_rate;
                char m_name[16];
            } m_cas;
        };
    };
    // one bond (kizuna) line's points as the emitters read them: the emitter manager keeps two sets of eight
    // (fw::EffectManager::update hands each line's to updateKizunaPos; the field names are not the original's)
    struct KizunaWork {
        // a FixedArray as the emitters' (Switch 2's updateKizunaPos copies it with its out-of-line copy assignment)
        mm::mtl::FixedArray<mm::Vec3, 20> m_points;
        unsigned long pad_140;
        bool pad_148[4][2];  // updateKizunaPos copies the first of each pair, then the second
        bool pad_150;
        bool pad_151;
        bool pad_152;
        float pad_154;
        float pad_158;
        float pad_15c;
        float pad_160;
        // updateKizunaPos adds the new value and keeps the sum within -100..100 (the names are not the original's)
        float m_scrollA;
        float m_scrollB;
        float pad_16c;
    };

    // Switch 2's is out of line (create calls it, 0x71008AC680)
    SystemManager();
    virtual ~SystemManager();  // slot 0

    static SystemManager* get();
    static SystemManager*& getPtr();  // the system's manager, null while there is none
    static bool isValid();
    static void testUpdate(float delta);
    static void testRender(const ptlib::DrDrawWorkInfoEF* info);
    static SystemManager* create(const ptlib::DrDrawWorkInfoEF* info);
    static void destroy();
    static void setUserFuncClear();
    static void setUserAllocFunc(void* (*alloc)(void*, unsigned int, unsigned int, const char*, unsigned int),
                                 void (*free)(void*, void*),
                                 void* (*alloc2)(void*, unsigned int, unsigned int, const char*, unsigned int),
                                 void (*free2)(void*, void*), mtl::ALLOC_HANDLE (*handle)(),
                                 mtl::ALLOC_HANDLE (*handle2)());
    static void setUserFileFunc(void* (*load)(const char*, int&), void (*release)(void*));
    static void setUserOutputString(void (*print)(const char*), void (*warn)(const char*));
    static void setUserDrFunc(void* (*a)(const void*, int, const char*, int, const void*, int), void (*b)(void*),
                              void* (*c)(unsigned int, int), void (*d)(unsigned int, void*), void (*e)(void*, void*),
                              void (*f)(void*, void*), void (*g)(void*, void*), void (*h)(void*, float),
                              void (*i)(void*, void*), void (*j)(unsigned int, void*, void*),
                              void (*k)(unsigned int, void*, void*), void (*l)(unsigned int, void*, void*),
                              void (*m)(void*), void* (*n)(int, int), void (*o)(void*));
    void updateCam(const ptlib::DrDrawWorkInfoEF* info);
    void MainLoop(const ptlib::DrDrawWorkInfoEF* info);
    void es_command_core();
    // registers effect resource `data` (`size` bytes); null when it cannot
    void* es_regist(void* data, unsigned int size);
    void es_free(void* handle);
    // the same for an effect pack's resource; returns `data`
    void* es_pack_regist(void* data, unsigned int size);
    void es_pack_free(unsigned long pack);
    void es_pause(bool pause);
    // an effect from an effect resource (efb), its handle
    unsigned int es_create(void* efb, bool flag);
    // the same with the send parameters `param` (fw::EffectManager::create(name, pack, param, flag) passes them)
    unsigned int es_create(void* efb, const SendParam* param, bool flag);
    // drops a caster's send (fw::EffectManager::remove passes the EffectCasterSend of its caster, null for none)
    void es_remove_cas(void* cas);
    // 2.0.0's symbols name it. What it does: hands the flag on to ptlib::ParticleManager::get()'s manager; GfMapManager
    // (through fw::EffectManager::setDisableCollision) passes false before building a map's data, true before
    // destroying it.
    void setDisableCollision(bool flag);
    // the instance handle's effect fades out over `frames` (fw::EffectManager::kill passes 1, remove -1, dead 0)
    void es_fade_core(void* instance, unsigned int handle, int frames);
    void es_set_disp(unsigned int handle, int disp);
    void es_set_alpha(unsigned int handle, float alpha);
    void es_set_speed(unsigned int handle, float speed);
    void es_set_category(unsigned int handle, unsigned int category);
    void es_set_viewnum(unsigned int handle, int viewnum);
    void es_set_param_pos_only(unsigned int handle, const SendParam* param);
    void es_set_param_pos_only2(unsigned int handle, const SendParam* param);
    void es_set_param(unsigned int handle, const SendParam* param);
    // the caster's values for the effect; EffectManager::setParam(handle, caster, rate) passes "", 2, rate, 0 (the
    // names of the parameters are not the original's)
    void es_set_param_cas(unsigned int handle, const IEffectCallBack* cas, const char* name, int type, float rate,
                          int flag);
    int es_isalive(unsigned int handle);  // above 0 while the handle's effect lives
    int es_getDeadFlag(unsigned int handle);  // -1 for an unknown handle
    bool es_is_loop(void* data) const;
    bool es_contais_cam_axis(void* data);
    void es_clearall(bool flag);
    // writes m_globalSpeed, the speed es_command_core applies (SW1's setGlobalSpeed did the same); Switch 2 has
    // no symbol for it (0x71008AEE80)
    void setGlobalSpeed(float speed);
    // Switch 2 only: the same for m_reserved330 and m_reserved338 (0x71008AEE20, 0x71008AEE50: inlined into every
    // caller, no symbol)
    void fn_71008AEE20(float speed);
    void fn_71008AEE50(float speed);
    // Switch 2 only: fn_71008AEEF0 keeps name in ptlib::emitter::EmitterManager::get()'s 0x46d0, fn_71008AEF20
    // clears it; fn_71008AEF40 and fn_71008AEF70 store flag in its bytes 0x46d8 and 0x46d9 (fw::EffectManager's
    // fn_7100174460, fn_7100174490 and fn_71001744B0 call them)
    void fn_71008AEEF0(const char* name);
    void fn_71008AEF20();
    void fn_71008AEF40(bool flag);
    void fn_71008AEF70(bool flag);
    void setCategorySpd(unsigned int category, float speed);
    void begin();
    void end();
    void apply(const ptlib::DrDrawWorkInfoEF* info);
    void opacityRender(const ptlib::DrDrawWorkInfoEF* info);
    void alphaRender(const ptlib::DrDrawWorkInfoEF* info);
    void lastRender(const ptlib::DrDrawWorkInfoEF* info);
    void finalRender(const ptlib::DrDrawWorkInfoEF* info);
    void blurRender(const ptlib::DrDrawWorkInfoEF* info);
    void tail(bool flag);
    // Switch 2 only (0x71008AF390): unless flag is set or ptlib::ParticleManager's fx parameters hold their byte 0xD,
    // flips m_secondBuffer (fw::EffectManager::fn_7100170860 calls it on the frames Framework::tail skips)
    void fn_71008AF390(bool flag);
    void moveMain();
    void getNum(unsigned int& a, unsigned int& b, unsigned int& c);
    void updateKizunaPos(int index, KizunaWork& work);

    // the field names are not the original's
    bool m_reserved8;          // the constructor clears it; no reader found (not the original's name)
    bool m_enableUpdate;       // apply runs MainLoop while set
    bool m_enableAlphaRender;  // alphaRender draws while set
    bool m_dispEmitterList;    // testUpdate prints the emitter list (DISP_EMITTER_LIST_START) while set
    bool m_flagC;              // create sets it; nothing in 3.0.1 reads it
    unsigned char pad_d[0x3];
    // tail hands them to the force-field manager (AddForceParam is 16-aligned: the vector ends at 0x218)
    mm::mtl::FixedVector<ptlib::AddForceParam, 8> m_addForces;
    // 0x220 (Switch 2: SW1's two queues and their write side became a threadval, mask 0x10, table lbl_7100E52668;
    // 0x1B0110 bytes): the es_ functions queue their requests on m_cpu, es_command_core runs m_render's, tail
    // walks every calculation copy
    ml::threadval<mm::mtl::FixedVector<Command, 1152> > m_commands;
    float m_reserved330[2];  // 0x1B0330 (Switch 2) fn_71008AEE20 writes the side m_writeSide is not; no reader found
    float m_reserved338[2];  // 0x1B0338 (Switch 2) fn_71008AEE50 writes the side m_writeSide is not; no reader found
    float m_globalSpeed[2];  // 0x1B0340 setGlobalSpeed writes the side m_writeSide is not, es_command_core reads it
    bool m_clearAllFlag;     // 0x1B0348 es_clearall's flag, for emitter_set_free_all
    bool m_destroyFlag;      // destroy clears it before the destructor; nothing in 3.0.1 reads it
    bool m_testRenderFlagA;  // testRender tests it
    bool m_testRenderFlagB;  // testRender tests it
    unsigned char m_writeSide;  // 0x1B034C
    // the stream renderers lock and unlock the second half of their double buffer while set
    // a byte, not a bool: the readers compare it with 0 (cmp, cset), which a bool load would not need
    unsigned char m_secondBuffer;
    unsigned char m_frameCount;     // MainLoop counts the main view's frames
    unsigned char m_clearAllCount;  // 0x1B034F es_clearall starts it, tail counts it up, MainLoop clears everything at 3
};
}  // namespace effect

namespace ml {
// the queue's copy (VALUE table slot 0, 0x71008AFBD0) copies no command: it only empties dst
template <>
void threadval<mm::mtl::FixedVector<effect::SystemManager::Command, 1152> >::VALUE::fn_7100BBFCE0(VALUE* dst) const;
}  // namespace ml

#endif
