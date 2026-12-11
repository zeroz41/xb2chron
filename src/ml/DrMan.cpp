#define MM_LIB_FROM_XBRD
#include "classes/ml/DrMan.h"
#include "ml/DrCreator.h"
#include "ml/DrMdlMan.h"
#include "ml/DrEnvironmentMan.h"
#include "ml/DrEnvColiMan.h"
#include "ml/DrCalcMan.h"
#include "ml/DrCalcClipMan.h"
#include "ml/DrShdLgtMan.h"
#include "ml/DrShdLgtGlobalIBL.h"
#include "ml/DrPixlMan.h"
#include "classes/ml/DrAPCache.h"
#include "ml/DrShdMan.h"
#include "ml/CriticalSection.h"
#include "classes/ml/DrMdlBase.h"
#include "classes/ml/DrMdoMat.h"
#include "classes/ml/DrMdoCtl.h"
#include "classes/ml/DrMdlObj.h"
#include "classes/ml/DrMdoCtlNom.h"
#include "classes/ml/DrMdoCtlPos.h"
#include "classes/ml/DrMdoCtlSeamAll.h"
#include "classes/ml/DrMdoGrpObj.h"
#include "classes/ml/DrMan.h"
#include "ml/DrMdoSmlShadowMan.h"
#include "classes/ml/DrMemHandleAllocator.h"
#include "classes/ml/IDrDrawCallback.h"
#include "ml/MdoWrkMatRes.h"
#include "cloud/CloudShaderMan.h"
#include "ml/DrIniSys.h"
#include "mtl/MemManager.h"
#include "ml/DrMdoMpfMan.h"
#include "classes/ml/FileResTh.h"
#include "classes/ml/DrPixlShadowObj.h"
#include "ml/DrMdoVertexMan.h"
#include "ml/DrMdoTextureMan.h"
#include "ml/DrMdoSamplerMan.h"
#include "ml/DrMdoZSortMan.h"
#include "ml/DrMdoTexSimpleMan.h"
#include "ml/DrResOccUniformObj.h"
#include "ml/DrResEtcUniformObj.h"
#include "ml/DrGpuCheckRender.h"
#include "ml/DrResFilterData.h"
#include "ml/WorkUtil.h"
#include "classes/ml/Scn.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include <string.h>
#include <stdlib.h>
#include "stdio.h"
#include "grlib/CGLibTexture.h"
#include "classes/grlib/context/CGLibSystemContext.h"
#include "ml/DrIrrVolMan.h"
#include "classes/ml/DrCalcTexStreamMan.h"
#include "classes/cloud/CloudMan.h"
#include "csvb/CsvbData.h"
#include "classes/ml/DrGpuCheckObj.h"
#include "classes/ml/DrStmReadCheck.h"
#include "classes/ml/DrMdoCtlMpf.h"
#include "classes/ml/DrMdoCtlCldMdl.h"
#include "classes/ml/DrMdoCtlDammy.h"
#include "ml/DrPixlPostMan.h"
#include "ml/DrPixlPostObjRainDrop.h"
#include "classes/ml/ScnObjModel.h"
#include "ml/DrIBLMan.h"
#include "ml/DrFogMan.h"
#include "ml/DrLightMan.h"
#include "ml/DrPixlTileParm.h"
#include "ml/DrPixlPostParm.h"
#include "ml/DrGlobalIBLMan.h"
#include "ml/DrCalcGpuCost.h"
#include "classes/ml/DrPixlMemMan.h"
#include "grlib/CGLibState.h"
#include "ml/DrPixlMdlSampler.h"

namespace cloud {
using namespace grlib;

}  // namespace cloud

namespace ml {
// the shader library files DrIniSys reads (data of this file, in its order)
const char* SYSTEM_INI_FILE = "/monolib/shader/lib_nx.ini";
// 2.0.0's symbols name it
const char* SYSTEM_INI_DLC_FILE = "/monolib/shader/lib_dlc_nx.ini";
const char* DITHER_FILE01 = "dither1";
const char* DITHER_FILE02 = "dither2";
const char* DITHER_FILE03 = "dither3";
const char* VOLUME_FILE = "volume";
const char* AMBBRDF_FILE = "ambientbrdf";
const char* TOON_GRAD_FILE = "toon_grad";  // 1.0.0's name (the symbols leave it unnamed, lbl_7100B7A4A8)
const char* TOON_GRAD_NIGHT_FILE = "toon_grad_night";  // 1.0.0's name (lbl_7100B7A4B0)
// 2.0.0's symbols name it
const char* TOON_GRAD_DLC_FILE = "toon_dlc_grad";
// 2.0.0's symbols name it
const char* TOON_GRAD_NIGHT_DLC_FILE = "toon_dlc_grad_night";
const char* TOON_RIM_FILE = "toon_rim";
const char* DUMMY_CUBEMAP_FILE = "dummy_cube";
const char* MIRROR_BALL_MDL_FILE = "mirror_ball";
const char* WETNESS_CSVB_FILE = "wetness_param";
const char* RAIN_DROP_FILE = "rain_drop";
const char* RAIN_DROP_DEPTH_FILE = "rain_drop_depth";
const char* GLASS_BREAKAGE = "glassbr.data";
const char* CAM_LGT_FILE = "night_light";
const char* ORIENTATION_FILE = "orientation";
const char* FLAG_WAVE0_FILE = "flag_wave_0";
const char* FLAG_WAVE1_FILE = "flag_wave_1";

const char* DrIniSys::s_pAttrDlcTbl[1] = {"toonShadowAlphaDLC"};

// Proposed name, not the original's: the symbols leave it unnamed (lbl_71015E9398). The path DrIniSys formats
// its file names into.
static char s_pathBuf[0x200];

// the unit's .bss after s_pathBuf, in the original's address order (0x71011C4090-0x71011C40B4)
DrMan* DrMan::s_pTop;
bool DrMan::s_bSRGBMode;
bool DrMan::s_bFogSRGB;
int DrMan::s_nDblIdx;
int DrMan::s_nDblMemIdx;
int DrMan::s_nDblNowIdx;
int DrMan::s_nTriNowIdx;
int DrMan::s_nTriStockIdx;
int DrMan::s_nTriIdx;
// s_nDblStockIdx (.data 0x7100E8CE08, starts at 1) belongs here too, but the splits end the unit's .data just before it

DrIniSys::DrIniSys(DrMan* drMan)
    : m_pDrMan(drMan),
      m_mirrorBallRes(nullptr),
      m_mirrorBall(nullptr),
      m_active(true),
      m_camLight(nullptr),
      m_glassBreakage(nullptr),
      m_filterLut(nullptr),
      m_iblEnvPath(DUMMY_CUBEMAP_FILE),
      m_wetnessCsv(nullptr),
      m_dlcIniValue(0.5f) {
    memset(m_texRes, 0, sizeof(m_texRes));
    m_iblEnvPath.format("%sshader/%s.witex", "/monolib/", DUMMY_CUBEMAP_FILE);
    m_ndsrRes = nullptr;
}

DrIniSys::~DrIniSys() { dataWorkClear(); }

void DrIniSys::dataWorkClear() {
    for (int i = 0; i < 18; i++) {
        if (m_texRes[i] != nullptr) {
            m_texture[i].release();
            if (m_texRes[i] != nullptr) {
                m_texRes[i]->Release();
                m_texRes[i] = nullptr;
            }
        }
    }
    if (m_mirrorBallRes != nullptr) {
        m_mirrorBallRes->Release();
        m_mirrorBallRes = nullptr;
    }
    if (m_camLight != nullptr) {
        m_camLight->Release();
        m_camLight = nullptr;
    }
    if (m_glassBreakage != nullptr) {
        m_glassBreakage->Release();
        m_glassBreakage = nullptr;
    }
    if (m_filterLut != nullptr) {
        m_filterLut->Release();
        m_filterLut = nullptr;
    }
    if (m_wetnessCsv != nullptr) {
        delete m_wetnessCsv;
        m_wetnessCsv = nullptr;
    }
    if (m_ndsrRes != nullptr) {
        m_ndsrRes->Release();
        m_ndsrRes = nullptr;
    }
}

bool DrIniSys::fn_71007CBB40(const char* name) {
    if (strcmp("Sun", name) == 0) {
        return false;
    }
    return strcmp("Camera", name) == 0;
}

// reads up to three comma-separated numbers of an ini value into color; a missing one stays 0.5 (s_pathBuf holds the
// number being read)
void DrIniSys::getdrColor3Work(mm::Col3& color, const char* text) {
    float value[3] = {0.5f, 0.5f, 0.5f};
    int len = 0;
    int count = 0;
    for (int i = 0; i < 0x400; i++) {
        char c = text[i];
        if (c == ',') {
            s_pathBuf[len] = '\0';
            value[count] = atof(s_pathBuf);
            len = 0;
            if (++count > 2) {
                break;
            }
        } else if (c == '\0') {
            break;
        } else {
            s_pathBuf[len++] = c;
        }
    }
    if (len >= 2 && count <= 2) {
        s_pathBuf[len] = '\0';
        value[count] = atof(s_pathBuf);
    }
    color = mm::Col3(value[0], value[1], value[2]);
}

FileResTh* DrIniSys::readTextureMapFile(const char* name) {
    snprintf(s_pathBuf, sizeof(s_pathBuf), "/monolib/shader/%s.witex", name);
    FileResTh* res = nullptr;
    if (Scn* scn = mm::mtl::PtrSingleton<Scn>::sys()) {
        res = scn->allocEntryRes(s_pathBuf);
    }
    if (res == nullptr) {
        res = new (WorkUtil::getWorkMem(), nullptr, 0) FileResTh();
        res->loadBlock(m_pDrMan->m_fileHandle, s_pathBuf, 0x1000, 0);
    }
    return res;
}

void DrIniSys::loadRainDropTexture() {
    const char* name0 = RAIN_DROP_FILE;
    if (m_texRes[13] != nullptr) {
        m_texRes[13]->Release();
        m_texRes[13] = nullptr;
    }
    FileResTh* res13 = readTextureMapFile(name0);
    m_texRes[13] = res13;
    const void* data13 = res13->m_data;
    unsigned int size13 = res13->m_size;
    grlib::CGLibTexture::createTextureImagePtrs(m_texture[13], data13, size13, false, nullptr, true);
    const char* name1 = RAIN_DROP_DEPTH_FILE;
    if (m_texRes[14] != nullptr) {
        m_texRes[14]->Release();
        m_texRes[14] = nullptr;
    }
    FileResTh* res14 = readTextureMapFile(name1);
    m_texRes[14] = res14;
    const void* data14 = res14->m_data;
    unsigned int size14 = res14->m_size;
    grlib::CGLibTexture::createTextureImagePtrs(m_texture[14], data14, size14, false, nullptr, true);
    if (DrPixlPostObjRainDrop* rainDrop = m_pDrMan->m_pixlMan->m_cate[0].m_postMan->m_rainDrop) {
        rainDrop->requestUseLoadedDepth();
    }
}

void DrIniSys::loadToonGradTexture() {
    const char* names[2] = {TOON_GRAD_FILE, TOON_GRAD_NIGHT_FILE};
    const char* dlcNames[2] = {TOON_GRAD_DLC_FILE, TOON_GRAD_NIGHT_DLC_FILE};
    const char** list = m_pDrMan->m_dlcShaderMode == 1 ? dlcNames : names;
    for (int i = 0; i < 2; i++) {
        if (m_texRes[4 + i] != nullptr) {
            m_texRes[4 + i]->Release();
            m_texRes[4 + i] = nullptr;
        }
        FileResTh* res = readTextureMapFile(list[i]);
        m_texRes[4 + i] = res;
        const void* data = res->m_data;
        unsigned int size = res->m_size;
        grlib::CGLibTexture::createTextureImagePtrs(m_texture[4 + i], data, size, false, nullptr, true);
    }
}

void DrIniSys::loadIBLEnvTexture() {
    FileResTh* res = nullptr;
    if (Scn* scn = mm::mtl::PtrSingleton<Scn>::sys()) {
        res = scn->allocEntryRes(m_iblEnvPath.m_str);
    }
    if (res != nullptr) {
        return;
    }
    res = new (WorkUtil::getWorkMem(), nullptr, 0) FileResTh();
    if (res->loadBlock(m_pDrMan->m_fileHandle, m_iblEnvPath.m_str, 0x1000, 0)) {
        if (m_texRes[12] != nullptr) {
            m_texRes[12]->Release();
            m_texRes[12] = nullptr;
        }
        m_texRes[12] = res;
        grlib::CGLibTexture::createTextureImagePtrs(m_texture[12], res->m_data, res->m_size, false, nullptr, true);
    }
}

void DrIniSys::loadGlassBreakage() {
    snprintf(s_pathBuf, sizeof(s_pathBuf), "/monolib/shader/%s", GLASS_BREAKAGE);
    FileResTh* res = nullptr;
    if (Scn* scn = mm::mtl::PtrSingleton<Scn>::sys()) {
        res = scn->allocEntryRes(s_pathBuf);
    }
    if (res == nullptr) {
        res = new (WorkUtil::getWorkMem(), nullptr, 0) FileResTh();
        res->loadBlock(m_pDrMan->m_fileHandle, s_pathBuf, 0x1000, 0);
    }
    m_glassBreakage = res;
}

void DrIniSys::loadCameraLight() {
    snprintf(s_pathBuf, sizeof(s_pathBuf), "/monolib/shader/%s.wilgt", CAM_LGT_FILE);
    FileResTh* res = nullptr;
    if (Scn* scn = mm::mtl::PtrSingleton<Scn>::sys()) {
        res = scn->allocEntryRes(s_pathBuf);
    }
    if (res == nullptr) {
        res = new (WorkUtil::getWorkMem(), nullptr, 0) FileResTh();
        res->loadBlock(m_pDrMan->m_fileHandle, s_pathBuf, 0x1000, 0);
    }
    m_camLight = res;
}

void DrIniSys::loadFlagWaveTexture() {
    const char* name0 = FLAG_WAVE0_FILE;
    if (m_texRes[16] != nullptr) {
        m_texRes[16]->Release();
        m_texRes[16] = nullptr;
    }
    FileResTh* res16 = readTextureMapFile(name0);
    m_texRes[16] = res16;
    const void* data16 = res16->m_data;
    unsigned int size16 = res16->m_size;
    grlib::CGLibTexture::createTextureImagePtrs(m_texture[16], data16, size16, false, nullptr, true);
    const char* name1 = FLAG_WAVE1_FILE;
    if (m_texRes[17] != nullptr) {
        m_texRes[17]->Release();
        m_texRes[17] = nullptr;
    }
    FileResTh* res17 = readTextureMapFile(name1);
    m_texRes[17] = res17;
    grlib::CGLibTexture::createTextureImagePtrs(m_texture[17], res17->m_data, res17->m_size, false, nullptr, true);
}

void DrIniSys::loadFilterLutTexture() {
    if (m_pDrMan->m_dlcShaderMode == 1) {
        snprintf(s_pathBuf, sizeof(s_pathBuf), "/monolib/shader/filterlut_dlc.%s", "wiltp");
    } else {
        snprintf(s_pathBuf, sizeof(s_pathBuf), "/monolib/shader/filterlut.%s", "wiltp");
    }
    if (m_filterLut != nullptr) {
        m_filterLut->Release();
        m_filterLut = nullptr;
    }
    FileResTh* res = nullptr;
    if (Scn* scn = mm::mtl::PtrSingleton<Scn>::sys()) {
        res = scn->allocEntryRes(s_pathBuf);
    }
    if (res == nullptr) {
        res = new (WorkUtil::getWorkMem(), nullptr, 0) FileResTh();
        res->loadBlock(m_pDrMan->m_fileHandle, s_pathBuf, 0x1000, 0);
    }
    m_filterLut = res;
    m_pDrMan->m_filterData->setFilterData(res->m_data);
}

void DrIniSys::fn_71007CC4E0() {
    snprintf(s_pathBuf, sizeof(s_pathBuf), "/monolib/shader/ndsr.pck");
    FileResTh* res = nullptr;
    if (Scn* scn = mm::mtl::PtrSingleton<Scn>::sys()) {
        res = scn->allocEntryRes(s_pathBuf);
    }
    if (res == nullptr) {
        res = new (WorkUtil::getWorkMem(), nullptr, 0) FileResTh();
        res->loadBlock(m_pDrMan->m_fileHandle, s_pathBuf, 0x1000, 0);
    }
    m_ndsrRes = res;
    grlib::context::CGLibSystemContext::sys()->fn_71008EA810(res->m_data, res->m_size);
}

// 0x71007CC920: the symbols call it loadTextureImpl(unsigned int, const char*), but it reads no argument; its bytes are
// 2.0.0's loadToonRimTexture (0x71008DEB98); DrMan::debugUpdate calls it, and 2.0.0's reloadUpdate inlines it between
// loadToonGradTexture and the volume load
void DrIniSys::loadToonRimTexture() {
    if (m_texRes[6] != nullptr) {
        m_texRes[6]->Release();
        m_texRes[6] = nullptr;
    }
    FileResTh* res = readTextureMapFile(TOON_RIM_FILE);
    m_texRes[6] = res;
    grlib::CGLibTexture::createTextureImagePtrs(m_texture[6], res->m_data, res->m_size, false, nullptr, true);
}

void DrIniSys::setupDlcIni(int mode) {
    if (mode == 1) {
        FileResTh* res = nullptr;
        if (Scn* scn = mm::mtl::PtrSingleton<Scn>::sys()) {
            res = scn->allocEntryRes(SYSTEM_INI_DLC_FILE);
        }
        if (res == nullptr) {
            res = new (WorkUtil::getWorkMem(), nullptr, 0) FileResTh();
            res->loadBlock(m_pDrMan->m_fileHandle, SYSTEM_INI_DLC_FILE, 0, 0);
        }
        float value = m_postParm.m_toonShadowAlpha;
        const char* data = static_cast<const char*>(res->m_data);
        char line[0x800];
        int len = 0;
        for (long i = 0; i < res->m_size; i++) {
            char c = data[i];
            if (c != '\n' && c != '\r') {
                line[len++] = c;
            } else {
                if (len == 0) {
                    continue;
                }
                int n = 0;
                for (int j = 0; j < len; j++) {
                    if (line[j] != '\t' && line[j] != ' ') {
                        line[n++] = line[j];
                    }
                }
                line[n] = '\0';
                int pos = -1;
                for (int j = 0; j < n; j++) {
                    if (line[j] == '=') {
                        pos = j;
                        break;
                    }
                }
                if (pos != -1) {
                    line[pos] = '\0';
                    if (strcmp(s_pAttrDlcTbl[0], line) == 0) {
                        value = atof(&line[pos + 1]);
                    }
                }
                len = 0;
            }
        }
        res->Release();
        m_postParm.m_toonShadowAlpha = value;
    } else {
        m_postParm.m_toonShadowAlpha = m_dlcIniValue;
    }
    m_pDrMan->m_postParm[0]->m_toonShadowAlpha = m_postParm.m_toonShadowAlpha;
}

void DrIniSys::loadMirrorBallModel() {
    snprintf(s_pathBuf, sizeof(s_pathBuf), "/monolib/shader/%s.wimdo", MIRROR_BALL_MDL_FILE);
    FileResTh* res = nullptr;
    if (Scn* scn = mm::mtl::PtrSingleton<Scn>::sys()) {
        res = scn->allocEntryRes(s_pathBuf);
    }
    if (res == nullptr) {
        res = new (WorkUtil::getWorkMem(), nullptr, 0) FileResTh();
        res->loadBlock(m_pDrMan->m_fileHandle, s_pathBuf, 0x1000, 0);
        if (res == nullptr) {
            return;
        }
    }
    if (m_mirrorBall != nullptr) {
        m_mirrorBall->setDelete();
    }
    if (m_mirrorBallRes != nullptr) {
        m_mirrorBallRes->Release();
        m_mirrorBallRes = nullptr;
    }
    m_mirrorBallRes = res;
    m_mirrorBall = mm::mtl::PtrSingleton<Scn>::sys()->createMdl(res->m_data, s_pathBuf, 0);
}

void DrIniSys::getWetnessSetting(unsigned short row, WetSetting& setting) const {
    if (m_wetnessCsv->GetRowCount() == 0) {
        setting.m_enable = false;
        setting.m_param1 = 0;
        setting.m_param2 = 0;
        setting.m_value = m_postParm.m_wetDefault;
        return;
    }
    row = (row == 0 || row >= m_wetnessCsv->GetRowCount()) ? 0 : row;
    setting.m_enable = m_wetnessCsv->GetInt(row, 0) == 1;
    setting.m_param1 = m_wetnessCsv->GetInt(row, 1);
    setting.m_param2 = m_wetnessCsv->GetInt(row, 2);
    setting.m_value = m_wetnessCsv->GetColumCount(row) >= 4 ? m_wetnessCsv->GetFloat(row, 3) : m_postParm.m_wetDefault;
}

const void* DrIniSys::getGlassBreakage() const { return m_glassBreakage->m_data; }

DrMan::~DrMan() {
    WorkCpu::removeBackgroundListener(this);
    m_pixlMan->pixelEndMode();
    if (m_freeBuf != nullptr) {
        mtl::MemManager::deallocate(m_freeBuf, 0, 0);
        m_freeBuf = nullptr;
    }
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 3; j++) {
            if (m_dispOff.m_buf[i][j].m_value.m_bits != nullptr) {
                mtl::MemManager::deallocate(m_dispOff.m_buf[i][j].m_value.m_bits, 0, 0);
                m_dispOff.m_buf[i][j].m_value.m_bits = nullptr;
            }
        }
    }
    if (m_mdlMan != nullptr) {
        delete m_mdlMan;
        m_mdlMan = nullptr;
    }
    if (m_cloudMan != nullptr) {
        delete m_cloudMan;
        m_cloudMan = nullptr;
    }
    for (int i = 0; i < 4; i++) {
        if (m_envMan[i] != nullptr) {
            delete m_envMan[i];
            m_envMan[i] = nullptr;
        }
        if (m_viewIBLMan[i] != nullptr) {
            delete m_viewIBLMan[i];
            m_viewIBLMan[i] = nullptr;
        }
        if (m_iblMan[i] != nullptr) {
            delete m_iblMan[i];
            m_iblMan[i] = nullptr;
        }
        if (m_viewLightMan[i] != nullptr) {
            delete m_viewLightMan[i];
            m_viewLightMan[i] = nullptr;
        }
        if (m_viewFogMan[i] != nullptr) {
            delete m_viewFogMan[i];
            m_viewFogMan[i] = nullptr;
        }
    }
    if (m_pixlMan != nullptr) {
        delete m_pixlMan;
        m_pixlMan = nullptr;
    }
    if (m_irrVolMan != nullptr) {
        delete m_irrVolMan;
        m_irrVolMan = nullptr;
    }
    for (int i = 0; i < 4; i++) {
        if (m_postParm[i] != nullptr) {
            delete m_postParm[i];
            m_postParm[i] = nullptr;
        }
    }
    if (m_tileParm != nullptr) {
        delete m_tileParm;
        m_tileParm = nullptr;
    }
    if (m_pMdlSampler != nullptr) {
        delete m_pMdlSampler;
        m_pMdlSampler = nullptr;
    }
    for (int i = 0; i < 4; i++) {
        if (m_viewCalcMan[i] != nullptr) {
            delete m_viewCalcMan[i];
            m_viewCalcMan[i] = nullptr;
        }
    }
    if (m_shdMan != nullptr) {
        delete m_shdMan;
        m_shdMan = nullptr;
    }
    if (m_filterData != nullptr) {
        delete m_filterData;
        m_filterData = nullptr;
    }
    if (m_texStreamMan != nullptr) {
        delete m_texStreamMan;
        m_texStreamMan = nullptr;
    }
    if (m_gpuCost != nullptr) {
        delete m_gpuCost;
        m_gpuCost = nullptr;
    }
    if (m_iniSys != nullptr) {
        delete m_iniSys;
        m_iniSys = nullptr;
    }
    if (m_pixlMemMan != nullptr) {
        delete m_pixlMemMan;
        m_pixlMemMan = nullptr;
    }
    if (m_apCache != nullptr) {
        delete m_apCache;
        m_apCache = nullptr;
    }
    if (m_workHandle.m_handle != 0) {
        mtl::MemManager::erase(m_workHandle);
        m_workHandle = mtl::ALLOC_HANDLE();
    }
    if (m_resHandle.m_handle != 0) {
        mtl::MemManager::erase(m_resHandle);
        m_resHandle = mtl::ALLOC_HANDLE();
    }
    if (m_allocHandle.m_handle != 0) {
        mtl::MemManager::erase(m_allocHandle);
        m_allocHandle = mtl::ALLOC_HANDLE();
    }
    if (m_subHandle.m_handle != 0) {
        mtl::MemManager::erase(m_subHandle);
        m_subHandle = mtl::ALLOC_HANDLE();
    }
    if (m_fileHandle.m_handle != 0) {
        mtl::MemManager::erase(m_fileHandle);
        m_fileHandle = mtl::ALLOC_HANDLE();
    }
    if (m_queryHandle.m_handle != 0) {
        mtl::MemManager::erase(m_queryHandle);
        m_queryHandle = mtl::ALLOC_HANDLE();
    }
    if (m_topHandle.m_handle != 0) {
        mtl::MemManager::erase(m_topHandle);
        m_topHandle = mtl::ALLOC_HANDLE();
    }
    s_pTop = nullptr;
    grlib::CGLibState::setPixelResidentArea(false, 0);
}

DrMan* DrMan::getIns() { return s_pTop; }

DrMan* DrMan::get() { return s_pTop; }

void DrMan::createAddRenderSystem(DR_VIEW_PARAM* param) {
    CS lock(*getCriticalSection());
    int idx = s_nDblStockIdx;
    m_addViewParam[idx][m_addViewNum[idx]] = *param;
    m_addViewNum[idx]++;
}

void DrMan::setModelTexture(DR_MODEL_TEXTURE* texture, unsigned int slot) {
    CS lock(*getCriticalSection());
    int idx = s_nDblStockIdx;
    m_modelTexture[idx][slot] = *texture;
    m_modelTextureReq[idx] |= 1 << slot;
}

void DrMan::resetModelTexture(unsigned int slot) {
    CS lock(*getCriticalSection());
    int idx = s_nDblStockIdx;
    m_modelTexture[idx][slot].m_texture = nullptr;
    m_modelTexture[idx][slot].m_enable = false;
    m_modelTextureReq[idx] |= 1 << slot;
}

void DrMan::deleteAddRenderSystem(unsigned int index) {
    CS lock(*getCriticalSection());
    int idx = s_nDblStockIdx;
    m_delViewIdx[idx][m_delViewNum[idx]] = index;
    m_delViewNum[idx]++;
}

void DrMdlMan::addDelList(int view) {
    m_mdlDelLists[view].deleteAll();
    m_gpuCheckDelLists[view].deleteAll();
    DrMdlBase* obj = m_mdlAddLists[DrMan::s_nDblIdx].m_pTop;
    while (obj != nullptr) {
        if (obj->m_viewNum == view) {
            obj->resourceInit();
            DrMdlBase* next = obj->m_pNext;
            m_mdlAddLists[DrMan::s_nDblIdx].remove(obj);
            m_mdlLists[view].pushBack(obj);
            obj = next;
        } else {
            obj = obj->m_pNext;
        }
    }
    DrGpuCheckObj* check = m_gpuCheckAddLists[DrMan::s_nDblIdx].m_head;
    while (check != nullptr) {
        if (check->m_type == view) {
            DrGpuCheckObj* next = check->m_next;
            m_gpuCheckAddLists[DrMan::s_nDblIdx].remove(check);
            m_gpuCheckLists[view].pushBack(check);
            check = next;
        } else {
            check = check->m_next;
        }
    }
    m_smlShadowMan->addObjList(view);
}

void DrMdlMan::setupEnd() {
    int idx = DrMan::s_nDblIdx;
    m_mdlAddLists[idx].m_pTop = nullptr;
    m_mdlAddLists[idx].m_pTail = nullptr;
    m_gpuCheckAddLists[idx].m_head = nullptr;
    m_gpuCheckAddLists[idx].m_tail = nullptr;
    m_smlShadowMan->delObjList();
    m_texSimpleMan->update();
    m_textureMan->update();
    m_vertexMan->update();
    DrResChankList<DrStmReadCheck>& addList = m_stmLoadAddLists[DrMan::s_nDblIdx];
    for (DrStmReadCheck* obj = addList.m_head; obj != nullptr;) {
        DrStmReadCheck* next = obj->m_next;
        addList.remove(obj);
        m_stmLoadList.pushBack(obj);
        obj = next;
    }
    addList = DrResChankList<DrStmReadCheck>();
    for (DrStmReadCheck* obj = m_stmLoadList.m_head; obj != nullptr;) {
        bool done = obj->update();
        DrStmReadCheck* next = obj->m_next;
        if (done) {
            m_stmLoadList.remove(obj);
            delete obj;
        }
        obj = next;
    }
}

void DrMan::end() {
    if (m_cloudMan != nullptr) {
        m_cloudMan->end();
    }
    for (int i = 0; i < m_callBackNum; i++) {
        m_callBack[i]->end();
    }
    m_endFlag = m_endFlagReq;
    m_curViewInfo = &m_viewInfo[0];
    m_calcMan = m_viewCalcMan[0];
    m_postParmIdx = 0;
    m_lightMan = m_viewLightMan[0];
    m_fogMan = m_viewFogMan[0];
    m_curEnvMan = m_envMan[0];
    m_pixlMan->setupCate(0);
    DrMdlMan* mdlMan = m_mdlMan;
    mdlMan->m_pPassReq = mdlMan->m_passReq[0];
    mdlMan->m_curZSortMan = mdlMan->m_zsortMan[0];
    mdlMan->m_pMdlList = &mdlMan->m_mdlLists[0];
    mdlMan->pad_238 = 0;
    mdlMan->m_pGpuCheckList = &mdlMan->m_gpuCheckLists[0];
    mdlMan->m_smlShadowMan->m_viewIdx = 0;
    m_shdMan->setupCate(0);
}

void DrMan::apply(int) {
    m_mpfWindPower = m_glbSpd * m_mpfWindRate;
    DrMdlMan* mdlMan = m_mdlMan;
    if (mdlMan->m_mpfMan != nullptr) {
        mdlMan->m_mpfMan->begin();
    }
    mdlMan->m_vertexMan->begin();
    mdlMan->m_occUniform->begin();
    mdlMan->m_etcUniform->begin();
    mdlMan->m_samplerMan->begin();
    for (long i = 0; i < 4; i++) {
        if (m_viewInfo[static_cast<int>(i)].m_enable) {
            applyView(i);
        } else {
            DrMdlMan* mdlMan = m_mdlMan;
            mdlMan->pad_238 = i;
            mdlMan->m_pPassReq = mdlMan->m_passReq[i];
            mdlMan->m_pMdlList = &mdlMan->m_mdlLists[i];
            mdlMan->m_pGpuCheckList = &mdlMan->m_gpuCheckLists[i];
            for (DrMdlBase* obj = mdlMan->m_pMdlList->m_pTop; obj != nullptr; obj = obj->m_pNext) {
                obj->noOffScreenUpdate();
            }
            for (DrGpuCheckObj* check = mdlMan->m_pGpuCheckList->m_head; check != nullptr; check = check->m_next) {
                check->update();
            }
        }
    }
    m_calcMan = m_viewCalcMan[0];
    m_lightMan = m_viewLightMan[0];
    m_fogMan = m_viewFogMan[0];
    m_curEnvMan = m_envMan[0];
    m_curIBLMan = m_viewIBLMan[0];
    m_curIBLGlobalMan = m_iblMan[0];
    m_pixlMan->setupCate(0);
    mdlMan = m_mdlMan;
    mdlMan->m_pPassReq = mdlMan->m_passReq[0];
    mdlMan->m_curZSortMan = mdlMan->m_zsortMan[0];
    mdlMan->m_pMdlList = &mdlMan->m_mdlLists[0];
    mdlMan->pad_238 = 0;
    mdlMan->m_pGpuCheckList = &mdlMan->m_gpuCheckLists[0];
    mdlMan->m_smlShadowMan->m_viewIdx = 0;
    m_shdMan->setupCate(0);
    mdlMan = m_mdlMan;
    if (mdlMan->m_mpfMan != nullptr) {
        mdlMan->m_mpfMan->update();
    }
    mdlMan->m_vertexMan->end();
    mdlMan->m_occUniform->end();
    mdlMan->m_etcUniform->end();
    m_pixlMan->lastUpdate();
    m_texStreamMan->entryJob();
}

void DrMan::applyView(int view) {
    m_curViewInfo = &m_viewInfo[view];
    m_postParmIdx = view;
    m_drawWorkInfo[view].m_subPass = view;
    m_drawWorkInfo[view].m_viewFlag = m_viewFlag;
    m_drawWorkInfo[view].m_viewFlag2 = m_viewFlag2;
    m_filterData->m_curFilter = view;
    m_calcMan = m_viewCalcMan[view];
    m_lightMan = m_viewLightMan[view];
    m_fogMan = m_viewFogMan[view];
    m_curEnvMan = m_envMan[view];
    m_curIBLMan = m_viewIBLMan[view];
    m_curIBLGlobalMan = m_iblMan[view];
    DrMdlMan* mdlMan = m_mdlMan;
    mdlMan->pad_238 = view;
    mdlMan->m_pPassReq = mdlMan->m_passReq[view];
    mdlMan->m_curZSortMan = mdlMan->m_zsortMan[view];
    mdlMan->m_pMdlList = &mdlMan->m_mdlLists[view];
    mdlMan->m_pGpuCheckList = &mdlMan->m_gpuCheckLists[view];
    mdlMan->m_smlShadowMan->m_viewIdx = view;
    m_shdMan->setupCate(view);
    m_pixlMan->setupCate(view);
    m_apCache->begin();
    m_pixlMan->updateShadowDisplayList();
    m_calcMan->begin();
    m_lightMan->stockBegin();
    m_lightMan->update();
    m_fogMan->update();
    m_curEnvMan->update();
    m_filterData->update(view);
    m_curIBLMan->update();
    m_curIBLGlobalMan->update();
    m_shdMan->beforeUpdateCate(view);
    m_fogMan->calcTbl();
    m_pixlMan->beforUpdate(view);
    for (int i = 0; i < m_callBackNum; i++) {
        m_callBack[i]->apply(&m_drawWorkInfo[m_postParmIdx]);
    }
    m_mdlMan->fn_71007D0F60();
    for (int i = 0; i < m_callBackNum; i++) {
        m_callBack[i]->fn_7100174870(&m_drawWorkInfo[m_postParmIdx]);
    }
    m_mdlMan->apply();
    m_lightMan->stockEnd();
    m_shdMan->updateCate(view);
    m_pixlMan->afterUpdate(view);
    m_calcMan->end();
}

void DrMdlMan::fn_71007D0F60() {
    m_pPassReq[0] = false;
    m_pPassReq[1] = false;
    m_pPassReq[2] = false;
    m_pPassReq[3] = false;
    m_pPassReq[4] = false;
    m_pPassReq[5] = false;
    m_pPassReq[6] = false;
    m_pPassReq[7] = false;
    m_pPassReq[8] = false;
    m_pPassReq[9] = false;
    m_pPassReq[10] = false;
    m_pPassReq[11] = false;
    m_pPassReq[12] = false;
    m_curZSortMan->beginViewWorld();
    // the DrMdoGrpObj models (type 5) wait for apply, after the callbacks' slot 5
    for (DrMdlBase* obj = m_pMdlList->m_pTop; obj != nullptr; obj = obj->m_pNext) {
        if (obj->m_mdlType == 5) {
            continue;
        }
        if ((obj->m_dispFlags & 1) && (m_shadowViewMask & (1 << obj->m_groups))) {
            obj->update();
        } else {
            obj->dispOffUpdate();
        }
    }
}

void DrMdlMan::apply() {
    for (DrMdlBase* obj = m_pMdlList->m_pTop; obj != nullptr; obj = obj->m_pNext) {
        if (obj->m_mdlType != 5) {
            continue;
        }
        if ((obj->m_dispFlags & 1) && (m_shadowViewMask & (1 << obj->m_groups))) {
            obj->update();
        } else {
            obj->dispOffUpdate();
        }
    }
    pad_240 &= ~(1 << pad_238);
    m_gpuCheckRender->beginUpdate();
    bool render = false;
    for (DrGpuCheckObj* check = m_pGpuCheckList->m_head; check != nullptr; check = check->m_next) {
        render |= check->update();
    }
    m_gpuCheckRender->endUpdate();
    if (render) {
        pad_240 |= 1 << pad_238;
    }
    if (pad_238 == 0) {
        DrMan* man = m_pDrMan;
        if (man->m_cloudMan != nullptr) {
            man->m_cloudMan->apply(&man->m_drawWorkInfo[man->m_postParmIdx], m_curZSortMan);
        }
    }
    m_curZSortMan->endViewWorld();
    m_pPassReq[6] = m_smlShadowMan->checkDisp();
}

bool DrMan::loopCnt() { return true; }

void DrMan::render(int) {
    if (m_renderStop != 0) {
        return;
    }
    m_tileParm->begin(DrPixlTileParm::TileType(0));
    for (int i = 3; i >= 0; i--) {
        if (m_viewInfo[i].m_enable && !m_viewInfo[i].m_renderLate) {
            renderView(i);
        }
    }
    for (int i = 3; i >= 0; i--) {
        if (m_viewInfo[i].m_enable && m_viewInfo[i].m_renderLate) {
            renderView(i);
        }
    }
    m_postParm[m_postParmIdx]->resetWeatherFrame();
    m_weatherFrameReq[s_nDblIdx] = false;
    m_pixlMan->setMainRenderTarget();
    m_tileParm->end(DrPixlTileParm::TileType(0));
}

void DrMan::blurCallBackRender() {
    for (int i = 0; i < m_callBackNum; i++) {
        m_callBack[i]->blurRender(&m_drawWorkInfo[m_postParmIdx]);
    }
}

void DrMan::tail() {
    m_texStreamMan->jobWait();
    s_nDblIdx = !s_nDblIdx;
    s_nDblStockIdx = !s_nDblIdx;
    if (!m_mdlDblPause) {
        s_nDblMemIdx = s_nDblIdx;
    }
    s_nDblNowIdx = s_nDblIdx;
    s_nTriNowIdx = s_nTriNowIdx > 1 ? 0 : s_nTriNowIdx + 1;
    m_irrVolMan->tail();
    if (m_cloudMan != nullptr) {
        m_cloudMan->tail();
    }
}

bool DrMan::isIBLHalfRes() const { return true; }

void DrMan::setCallBack(IDrDrawCallback* callback) {
    if (m_callBackNum < 16) {
        m_callBack[m_callBackNum] = callback;
        m_callBackNum++;
    }
}

void DrMan::releaseCallBack(IDrDrawCallback* callback) {
    for (int i = 0; i < m_callBackNum; i++) {
        if (m_callBack[i] == callback) {
            for (; i < m_callBackNum - 1; i++) {
                m_callBack[i] = m_callBack[i + 1];
            }
            m_callBackNum--;
            m_callBack[m_callBackNum] = nullptr;
            return;
        }
    }
}

void DrMan::openPixelDebugWindow(WinProc* proc) {}

void DrMan::openHistgramDebugWindow(WinProc* proc) {}

void DrMan::setAutoReduction(bool enable) { m_gpuCost->m_autoReduction = enable; }

const mm::Vec3& DrMan::getGlobalWind() const { return m_globalWind[s_nDblNowIdx]; }

bool DrMan::isSRGBMode() { return s_bSRGBMode; }

bool DrMan::isFogSRGB() { return s_bFogSRGB; }

bool DrMan::isAllMiddelTexStmChk() const { return m_allMiddelTexStmChk[s_nDblStockIdx]; }

void DrMan::setSeamMapStmOk(bool ok) { m_seamMapStmOk[s_nDblIdx] = ok; }

bool DrMan::isSeamMapStmOk() const { return m_seamMapStmOk[s_nDblStockIdx]; }

void DrMan::bkgHomeMenu(bool enable) {
    if (enable) {
        m_homeMenu = true;
    }
}

DrMdlMan::~DrMdlMan() {
    deleteAll();
    if (m_occUniform != nullptr) {
        delete m_occUniform;
        m_occUniform = nullptr;
    }
    if (m_etcUniform != nullptr) {
        delete m_etcUniform;
        m_etcUniform = nullptr;
    }
    if (m_gpuCheckRender != nullptr) {
        delete m_gpuCheckRender;
        m_gpuCheckRender = nullptr;
    }
    if (m_texSimpleMan != nullptr) {
        delete m_texSimpleMan;
        m_texSimpleMan = nullptr;
    }
    if (m_smlShadowMan != nullptr) {
        delete m_smlShadowMan;
        m_smlShadowMan = nullptr;
    }
    if (m_vertexMan != nullptr) {
        delete m_vertexMan;
        m_vertexMan = nullptr;
    }
    if (m_textureMan != nullptr) {
        delete m_textureMan;
        m_textureMan = nullptr;
    }
    if (m_samplerMan != nullptr) {
        delete m_samplerMan;
        m_samplerMan = nullptr;
    }
    for (int i = 0; i < 4; i++) {
        if (m_zsortMan[i] != nullptr) {
            delete m_zsortMan[i];
            m_zsortMan[i] = nullptr;
        }
    }
    if (m_mpfMan != nullptr) {
        delete m_mpfMan;
        m_mpfMan = nullptr;
    }
}

void DrMdlMan::deleteAll() {
    for (int i = 0; i < 2; i++) {
        m_stmLoadAddLists[i].deleteAll();
    }
    m_stmLoadList.deleteAll();
    for (int i = 0; i < 4; i++) {
        m_mdlLists[i].deleteAll();
        m_gpuCheckLists[i].deleteAll();
    }
    for (int i = 0; i < 2; i++) {
        m_mdlAddLists[i].deleteAll();
    }
    m_reuseList.deleteAll();
    for (int i = 0; i < 2; i++) {
        m_gpuCheckAddLists[i].deleteAll();
    }
    for (int i = 0; i < 4; i++) {
        m_mdlDelLists[i].deleteAll();
        m_gpuCheckDelLists[i].deleteAll();
    }
}

DrMdlObj* DrMdlMan::createMdl(const void* resource, const char* name, int view) {
    CS lock(*DrMan::getCriticalSection());
    // the kind of model the resource header (magic, version) holds
    const int* header = static_cast<const int*>(resource);
    int kind = [](const int* header) {
        switch (header[0]) {
        case 0x53494D44:  // "DMIS"
            return header[1] == 0x2780 ? 2 : 0;
        case 0x4D454D44:  // "DMEM"
            return header[1] == 0x2780 ? 3 : 0;
        case 0x4D534D44:  // "DMSM"
            return header[1] == 0x2780 ? 4 : 0;
        case 0x4D584D44:  // "DMXM"
            return header[1] == 0x2780 ? 1 : 0;
        case 0x444C4D43:  // "CMLD"
            return header[1] == 0x2712 ? 5 : 0;
        default:
            return 0;
        }
    }(header);
    DrMdlObj* obj;
    switch (kind) {
    case 1:
        obj = new (m_pDrMan->m_resHandle, nullptr, 0) DrMdoCtlNom(resource, name, m_pDrMan, view);
        break;
    case 2:
        obj = new (m_pDrMan->m_resHandle, nullptr, 0) DrMdoCtlPos(resource, name, m_pDrMan, view);
        break;
    case 3:
        obj = new (m_pDrMan->m_resHandle, nullptr, 0) DrMdoCtlMpf(resource, name, m_pDrMan, view);
        break;
    case 4:
        obj = new (m_pDrMan->m_resHandle, nullptr, 0) DrMdoCtlSeamAll(resource, name, m_pDrMan, view);
        break;
    default:
        if (kind == 5) {
            obj = new (m_pDrMan->m_resHandle, nullptr, 0) DrMdoCtlCldMdl(resource, m_pDrMan, view);
        } else {
            obj = new (m_pDrMan->m_resHandle, nullptr, 0) DrMdoCtlDammy(resource, m_pDrMan, view);
        }
        break;
    }
    m_mdlAddLists[DrMan::s_nDblStockIdx].pushBack(obj);
    return obj;
}

// Switch 2 ignores the argument: it only clears the single-alpha bit
void DrMdlObj::setDblBuffAlpha(bool) { m_ctlFlags2 &= ~CTL2_SINGLE_ALPHA; }

DrMdoGrpObj* DrMdlMan::createInstantGrp(int view, unsigned int listNum) {
    CS lock(*DrMan::getCriticalSection());
    DrMdoGrpObj* obj = new (m_pDrMan->m_resHandle, nullptr, 0) DrMdoGrpObj(view, listNum);
    obj->resourceInit();
    m_mdlLists[view].pushBack(obj);
    return obj;
}

DrGpuCheckBase* DrMdlMan::createGpuCheckObj(int type) {
    CS lock(*DrMan::getCriticalSection());
    DrGpuCheckObj* obj = new (m_pDrMan->m_resHandle, nullptr, 0) DrGpuCheckObj(type, false);
    m_gpuCheckAddLists[DrMan::s_nDblStockIdx].pushBack(obj);
    return obj;
}

DrGpuCheckBase* DrMdlMan::createEffGpuCheckObj(int type) {
    CS lock(*DrMan::getCriticalSection());
    DrGpuCheckObj* obj = new (m_pDrMan->m_resHandle, nullptr, 0) DrGpuCheckObj(type, true);
    m_gpuCheckLists[type].pushBack(obj);
    return obj;
}

DrStmReadCheck* DrMdlMan::createStmLoadObj(const char* name) {
    CS lock(*DrMan::getCriticalSection());
    DrStmReadCheck* obj = new (m_pDrMan->m_resHandle, nullptr, 0) DrStmReadCheck(name);
    m_stmLoadAddLists[DrMan::s_nDblStockIdx].pushBack(obj);
    return obj;
}

DrMdlBase* DrMdlMan::fn_71007D38C0(const void* res, const char* name, int value) {
    DrMdlBase* next;
    for (DrMdlBase* obj = m_reuseList.m_pTop; obj != nullptr; obj = next) {
        next = obj->m_pNext;
        if (obj->fn_71007D4940(res, name, value)) {
            m_reuseList.erase(obj);
            return obj;
        }
    }
    return nullptr;
}

void DrMdlMan::fn_71007D3980(DrMdlBase* obj) {
    // DrMdlBase's slot 17 body, inline
    obj->m_deleteWait = 0xF0;
    obj->m_dispFlags &= ~0x38;
    m_reuseList.pushBack(obj);
}

bool DrMdlMan::shadowRender(DrPixlShadowObj* shadowObj) {
    DrMan* man = m_pDrMan;
    if (man->m_shadowRenderOff || man->m_mdlShadowOff) {
        return false;
    }
    DrPixlMan* pixlMan = man->m_pixlMan;
    pixlMan->setShadowObj(shadowObj);
    shadowObj->m_flags &= ~1;
    for (DrMdlBase* obj = m_pMdlList->m_pTop; obj != nullptr; obj = obj->m_pNext) {
        if ((obj->m_dispFlags & 1) && (m_shadowViewMask & (1 << obj->m_groups))) {
            obj->shadowRender();
        }
    }
    if (shadowObj->renderEnd()) {
        pixlMan->resetRenderTarget();
        return true;
    }
    return false;
}

bool DrMdlMan::shadowCacheRender(DrPixlShadowCacheObj& cacheObj) {
    for (DrMdlBase* obj = m_pMdlList->m_pTop; obj != nullptr; obj = obj->m_pNext) {
        if ((obj->m_dispFlags & 1) && (m_shadowViewMask & (1 << obj->m_groups))) {
            if (!obj->shadowCacheRender(cacheObj)) {
                return false;
            }
        }
    }
    return true;
}

void DrMdlMan::shadowCacheAddRender(int index) {
    for (DrMdlBase* obj = m_pMdlList->m_pTop; obj != nullptr; obj = obj->m_pNext) {
        if ((obj->m_dispFlags & 1) && (m_shadowViewMask & (1 << obj->m_groups))) {
            obj->shadowCacheAddRender(index);
        }
    }
}

void DrMdlMan::callShadowCacheUpdate(unsigned long value) {
    for (DrMdlBase* obj = m_pMdlList->m_pTop; obj != nullptr; obj = obj->m_pNext) {
        obj->callShadowCacheUpdate(value);
    }
}

void DrMdlMan::addMpfObj() {
    if (m_mpfMan != nullptr) {
        m_mpfMan->addMpfObj();
    } else {
        m_mpfMan = new (m_pDrMan->m_workHandle, nullptr, 0) DrMdoMpfMan(m_pDrMan);
    }
}

void DrMdlMan::delMpfObj() {
    if (m_mpfMan != nullptr && m_mpfMan->delMpfObj()) {
        if (m_mpfMan != nullptr) {
            delete m_mpfMan;
            m_mpfMan = nullptr;
        }
    }
}

DrMdlObj::DrMdlObj(int viewNum) : DrMdoCtl(viewNum) {}

void DrMdlObj::chageShadowObject(DrMdoSmlShadowMan* shadowMan) {
    if (m_pSmlShadowObj != nullptr) {
        shadowMan->changeViewNum(m_pSmlShadowObj, m_viewNum);
    }
}

int DrMdlObj::getNodeIdx(const char* name) const { return DrMdoNode::getNodeIdx(name); }

const char* DrMdlObj::getNodeName(int index) const { return DrMdoNode::getNodeName(index); }

void DrMdlObj::setResBoneMat(int index, const mm::Mat44& mat) { DrMdoNode::setNodeMatrix(index, mat); }

const mm::Mat44& DrMdlObj::getResBoneMat(int index) const { return getNodeMatrix(index); }

mm::Mat44* DrMdlObj::getResBoneMatPtr(int index) { return getNodeMatrixPtr(index); }

MdoNodeWork* DrMdlObj::fn_71007D3DF0(int index) { return fn_7100832B30(index); }

void DrMdlObj::setFrame(float frame) { setMatAnmFrme(frame); }

void DrMdlObj::setMatrix(const mm::Mat44& matrix) { DrMdoCtl::setMatrix(matrix); }

void DrMdlObj::setOffsetPos(const mm::Vec3& pos) { DrMdoCtl::setOffsetPos(pos); }

int DrMdlObj::getNodeMax() const { return m_nodeMax; }

void DrMdlObj::setAlwaysMiddleTexStm(bool enable) {
    if (enable) {
        m_ctlFlags |= 0x20000;
    } else {
        m_ctlFlags &= ~0x20000;
    }
}

void DrMdlObj::setGpuClip(bool enable) {
    if (enable) {
        m_ctlFlags &= ~0x10000;
    } else {
        m_ctlFlags |= 0x10000;
    }
}

void DrMdlObj::setOcclusionQuery(bool enable) {
    if (enable) {
        m_ctlFlags &= ~0x40000;
    } else {
        m_ctlFlags |= 0x40000;
    }
}

void DrMdlObj::setAlwaysTexStm(bool enable) {
    if (enable) {
        m_ctlFlags |= 0x4;
    } else {
        m_ctlFlags &= ~0x4;
    }
}

bool DrMdlObj::isMdlTexStm() const { return true; }

bool DrMdlObj::isMemTexStm() const { return (m_ctlFlags & 0x2002) != 0x2; }

const mm::Vec3& DrMdlObj::getAABBMax() const { return m_aabbMax; }

const mm::Vec3& DrMdlObj::getAABBMin() const { return m_aabbMin; }

void DrMdlObj::getInitialVertexAABBMax(mm::Vec3& out, bool scaled) const {
    const MdsMdlTopHeader* top = m_pWrkMatRes->m_pMdlTop;
    out = mm::Vec3(top->m_max[0], top->m_max[1], top->m_max[2]);
    if (scaled) {
        out *= m_scale;
    }
}

void DrMdlObj::getInitialVertexAABBMin(mm::Vec3& out, bool scaled) const {
    const MdsMdlTopHeader* top = m_pWrkMatRes->m_pMdlTop;
    out = mm::Vec3(top->m_min[0], top->m_min[1], top->m_min[2]);
    if (scaled) {
        out *= m_scale;
    }
}

bool DrMdlObj::isGpuRender() const { return m_gpuRender; }

void DrMdlObj::setSpAlphaMode(bool enable) {
    if (!m_spAlphaSet) {
        m_singleSpAlpha = enable;
        m_spAlphaSet = true;
    } else {
        m_ctlFlags2 |= CTL2_SP_ALPHA_SLOT << DrMan::s_nTriStockIdx;
        m_spAlpha[DrMan::s_nTriStockIdx] = enable;
    }
}

void DrMdlObj::setCamCheckMode(bool enable) {
    if (enable) {
        m_ctlFlags |= 0x10000000;
    } else {
        m_ctlFlags &= ~0x10000000;
    }
}

bool DrMdlObj::isCamCheckResl() const { return (m_ctlFlags >> 29) & 1; }

void DrMdlObj::setAlpha(float alpha) {
    if (m_ctlFlags2 & CTL2_SINGLE_ALPHA) {
        m_singleAlpha = alpha;
    } else {
        m_ctlFlags2 |= CTL2_ALPHA_SLOT << DrMan::s_nTriStockIdx;
        m_alpha[DrMan::s_nTriStockIdx] = alpha;
    }
}

float DrMdlObj::getAlpha() const {
    if (m_ctlFlags2 & CTL2_SINGLE_ALPHA) {
        return m_singleAlpha;
    }
    return m_alpha[DrMan::s_nTriStockIdx];
}

void DrMdlObj::setWriteStencil(bool enable) {
    if (enable) {
        if (m_ctlFlags & 0x10) {
            return;
        }
        m_ctlFlags |= 0x10;
    } else {
        if (!(m_ctlFlags & 0x10)) {
            return;
        }
        m_ctlFlags &= ~0x10;
    }
    m_dispFlags &= ~0x1C0;  // SW2: three bits after setDeleteCall's three 8 << index bits
}

MdoRimBloomWrk* DrMdlObj::getRimBloomWrk(unsigned int bank) {
    if (m_pWrkMatRes == nullptr) {
        return nullptr;
    }
    if (m_pWrkMatRes->m_pRimBloomWrk == nullptr) {
        return nullptr;
    }
    return &m_pWrkMatRes->m_pRimBloomWrk[bank];
}

void DrMdlObj::setAceColor(int index, const mm::Col3& color) {
    if (m_pWrkMatRes != nullptr && m_pWrkMatRes->m_pAce != nullptr) {
        m_pWrkMatRes->m_pAce->m_color[index] = color;
    }
}

void DrMdlObj::setAceVal(int index, float value) {
    if (m_pWrkMatRes != nullptr && m_pWrkMatRes->m_pAce != nullptr) {
        m_pWrkMatRes->m_pAce->m_val[index] = value;
    }
}

DrMdoGrpObj::DrMdoGrpObj(int viewNum, unsigned int listNum) : DrMdlBase(viewNum), m_sortGrp(this) {
    m_mdlType = 5;
    m_list.fn_7100871780(listNum);
}

DrMdoGrpObj::~DrMdoGrpObj() { m_list.fn_7100871320(); }

void DrMdoGrpObj::dispOffUpdate() { m_list.fn_7100871FA0(); }

void DrMdoGrpObj::shadowRender() { m_list.fn_7100872040(DrMan::s_pTop->m_mdlMan->m_shadowViewMask); }

bool DrMdoGrpObj::shadowCacheRender(DrPixlShadowCacheObj& cacheObj) {
    m_list.fn_7100872100(cacheObj, DrMan::s_pTop->m_mdlMan->m_shadowViewMask);
    return true;
}

void DrMdoGrpObj::shadowCacheOnlyRender() { m_list.fn_71008721E0(DrMan::s_pTop->m_mdlMan->m_shadowViewMask); }

void DrMdoGrpObj::occRender() { m_list.fn_7100872280(DrMan::s_pTop->m_mdlMan->m_shadowViewMask); }

void DrMdoGrpObj::callShadowCacheUpdate(unsigned long value) { m_list.fn_7100872340(value); }

void DrMdoGrpObj::callNomSetupRender() { m_list.fn_71008723E0(DrMan::s_pTop->m_mdlMan->m_shadowViewMask); }

void DrMdoGrpObj::callZSortNomZpreePassRender() { m_list.fn_7100872480(DrMan::s_pTop->m_mdlMan->m_shadowViewMask); }

void DrMdoGrpObj::callZSortThicknessRenderFirst() { m_list.fn_7100872520(DrMan::s_pTop->m_mdlMan->m_shadowViewMask); }

void DrMdoGrpObj::callZSortThicknessRenderSecond() { m_list.fn_71008725C0(DrMan::s_pTop->m_mdlMan->m_shadowViewMask); }

void DrMdoGrpObj::callZSortNomRender() { m_list.fn_7100872660(DrMan::s_pTop->m_mdlMan->m_shadowViewMask); }

void DrMdoGrpObj::callZSortGBuffRender() { m_list.fn_7100872700(DrMan::s_pTop->m_mdlMan->m_shadowViewMask); }

void DrMdoGrpObj::callZSortLightPrePassRender() { m_list.fn_71008727A0(DrMan::s_pTop->m_mdlMan->m_shadowViewMask); }

void DrMdoGrpObj::callZSortNomAlphaRender() { m_list.fn_7100872840(DrMan::s_pTop->m_mdlMan->m_shadowViewMask); }

void DrMdoGrpObj::callZSortNomSpAlphaRender() { m_list.fn_71008728E0(DrMan::s_pTop->m_mdlMan->m_shadowViewMask); }

void DrMdoGrpObj::callZSortNomRefractionRender() { m_list.fn_7100872980(DrMan::s_pTop->m_mdlMan->m_shadowViewMask); }
bool DrMdlBase::shadowCacheRender(DrPixlShadowCacheObj&) { return true; }

void DrMdlBase::setDisp(bool enable) {
    if (enable) {
        m_dispFlags |= 0x1;
    } else {
        m_dispFlags &= ~0x1;
    }
}

void DrMdlBase::setDeleteCall(int index) { m_dispFlags |= 8 << index; }

void* DrMemHandleAllocator::allocate(unsigned long size, unsigned long alignment) {
    return mtl::MemManager::allocate(m_allocHandle, size, alignment, "no name", 0);
}

void DrMemHandleAllocator::deallocate(void* memory) {
    if (memory != nullptr) {
        mtl::MemManager::deallocate(memory, 0, false);
    }
}

}  // namespace ml

namespace ml {
CriticalSection* DrMan::getCriticalSection() {
    // the name is not the original's: the symbols leave it unnamed (lbl_71015E95B8)
    static CriticalSection s_criticalSection;
    return &s_criticalSection;
}

// 2.0.0 names it (0x71008E6F28). Nothing calls it on Switch 2, so the link drops its code, but its guarded static
// stays in the unit's merged .bss between getCriticalSection's guard and section (lbl_71011C40C8 + 0x8..0x1C)
const mm::Col3& DrMdlObj::getAceColor(int index) const {
    if (m_pWrkMatRes->m_pAce != nullptr) {
        return m_pWrkMatRes->m_pAce->m_color[index];
    }
    // the name is not the original's
    static mm::Col3 s_noColor(0.0f, 0.0f, 0.0f);
    return s_noColor;
}

void DrMan::setAlphaRenderTarget() {
    m_apCache->begin();
    m_pixlMan->resetRenderTarget();
    m_pixlMan->alphaRenderTarget();
}

void DrMan::setGblIdx(int index, bool defer) {
    if ((m_dispOff.m_cpu->m_value.m_bits[index >> 5] & (1 << (index & 0x1F))) == 0) {
        m_dispOff.m_cpu->m_value.m_bits[index >> 5] |= 1 << (index & 0x1F);
        if (defer) {
            m_shadowCacheReq[s_nDblStockIdx] = 1;
        } else {
            m_pixlMan->callShadowCacheVariance();
        }
    }
}

void DrMan::offGblIdx(int index, bool defer) {
    if ((m_dispOff.m_cpu->m_value.m_bits[index >> 5] & (1 << (index & 0x1F))) != 0) {
        m_dispOff.m_cpu->m_value.m_bits[index >> 5] &= ~(1 << (index & 0x1F));
        if (defer) {
            m_shadowCacheReq[s_nDblStockIdx] = 1;
        } else {
            m_pixlMan->callShadowCacheVariance();
        }
    }
}

bool DrMan::isIBLSkip() const { return m_iblSkip || !m_shdMan->m_lgtMan->m_pGlobalIBL->isEnable(); }

bool DrMan::isTemporalUPSToGlobalIBL() const {
    if (m_iblSkip) {
        return false;
    }
    return m_shdMan->m_lgtMan->m_pGlobalIBL->isEnable();
}

void DrMan::setTimeVal(float time) {
    if (time > 1.0f) {
        m_timeVal.m_cpu->m_value.m_time = 1.0f;
    } else if (time < 0.0f) {
        m_timeVal.m_cpu->m_value.m_time = 0.0f;
    } else {
        m_timeVal.m_cpu->m_value.m_time = time;
    }
}

void DrMan::weatherFrmEnd() { m_weatherFrameReq[s_nDblStockIdx] = true; }

bool DrMan::isWeatherFrmEnd() { return m_weatherFrameReq[s_nDblIdx] != 0; }

void DrMan::setGlobalWind(const mm::Vec3& power) {
    mm::Vec3& wind = m_globalWind[s_nDblStockIdx];
    wind.x = power.x;
    wind.y = power.y;
    wind.z = power.z;
}

void DrMan::setAllMiddelTexStmChk(bool check) { m_allMiddelTexStmChk[s_nDblIdx] |= check; }

void DrMan::setSeamMapOn() { m_seamCalc[s_nDblIdx] = true; }

void DrMan::fn_71007D2220() { m_texStreamMan->fn_71007D8420(); }

void DrMan::fn_71007D26B0(bool on) { m_shadowDirUniformOn = on; }

int DrMan::fn_71007D2750() const { return m_viewWorkValue0; }

int DrMan::fn_71007D2760() const { return m_viewWorkValue1; }

void DrMan::fn_71007D2840() { m_seamCalcReq[s_nDblIdx] = true; }

bool DrMan::isSeamMapOn() const { return m_seamCalc[s_nDblStockIdx]; }

DrCreator::DrCreator() : m_pDrMan(DrMan::s_pTop) {}

DrMdlObj* DrCreator::createMdl(const void* resource, const char* name, int arg) {
    return m_pDrMan->m_mdlMan->createMdl(resource, name, arg);
}

DrMdoGrpObj* DrCreator::createInstantGrp(int arg, unsigned int viewNum) {
    return m_pDrMan->m_mdlMan->createInstantGrp(arg, viewNum);
}

DrEnvironmentObj* DrCreator::createLgt(const void* resource, int view) {
    return m_pDrMan->m_envMan[view]->createObj(resource);
}

DrEnvColiObj* DrCreator::createEnvColi(const void* resource, int view) {
    return m_pDrMan->m_envMan[view]->m_envColiMan->createObj(resource);
}

DrCalcClipObj* DrCreator::createClipObj(const void* resource, int view) {
    return m_pDrMan->m_viewCalcMan[view]->m_pClipMan->createClipObj(resource);
}

DrGpuCheckBase* DrCreator::createGpuCheckObj(int arg) { return m_pDrMan->m_mdlMan->createGpuCheckObj(arg); }

DrStmReadCheck* DrCreator::createStmLoadObj(const char* name) { return m_pDrMan->m_mdlMan->createStmLoadObj(name); }
}  // namespace ml
