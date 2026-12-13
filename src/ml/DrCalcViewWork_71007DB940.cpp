// Switch 2's second translation unit of the texture streamer (0x71007DB940, up to the next unit): the memory objects and
// the stream lists' texture work (DrCalcTexStmObj, DrCalcStmWork)
#define MM_LIB_FROM_XBRD
#include "classes/ml/DrCalcStmListObj.h"
#include "classes/ml/DrCalcTexStmObj.h"
#include "grlib/CGLibTextureBuffer.h"

namespace ml {

DrCalcTexStmObj::DrCalcTexStmObj() : m_pMem(), m_size(), m_flags(), m_reserved28() {}

DrCalcStmWork::DrCalcStmWork() {
    m_pTex = nullptr;
    m_ready = false;
    m_num = 0;
}

DrCalcStmWork::~DrCalcStmWork() { fn_71007DBAC0(); }

void DrCalcStmWork::fn_71007DBAC0() {
    for (int i = 0; i < m_num; i++) {
        m_pTex[i].release();
    }
    m_num = 0;
    m_ready = false;
}

int DrCalcStmWork::fn_71007DBA30(unsigned int num) { return num * sizeof(grlib::CGLibTextureBuffer); }

int DrCalcStmWork::createWork(unsigned char* buf, unsigned int num) {
    m_num = num;
    m_pTex = reinterpret_cast<grlib::CGLibTextureBuffer*>(buf);
    for (int i = 0; i < m_num; i++) {
        new (&m_pTex[i]) grlib::CGLibTextureBuffer();
    }
    return fn_71007DBA30(num);
}

void DrCalcStmWork::fn_71007DBB40() {
    for (int i = 0; i < m_num; i++) {
        m_pTex[i].release();
    }
    m_ready = false;
}

grlib::CGLibTextureBuffer* DrCalcStmWork::fn_71007DBBA0(unsigned int idx) {
    return m_ready ? &m_pTex[idx] : nullptr;
}

void DrCalcStmWork::fn_71007DBBC0() { m_ready = true; }

}
