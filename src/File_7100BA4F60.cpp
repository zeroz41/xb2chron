#define MM_LIB_FROM_GRLIB
#include "classes/grlib/CGLibManager.h"
#include "classes/grlib/context/CGLibSystemContext.h"
#include "grlib/CGLibMemHandle.h"
#include "ml/font/File.h"
#include "mtl/MemManager.h"

File::File(void* data, unsigned long size) {
    m_data = data;
    m_err = 1;
    m_pos = 0;
    m_size = size;
    if (!data) {
        m_err = 0;
    }
}
