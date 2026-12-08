#define MM_LIB_FROM_GRLIB
#include "classes/grlib/CGLibManager.h"
#include "classes/grlib/context/CGLibSystemContext.h"
#include "grlib/CGLibMemHandle.h"
#include "ml/font/File.h"
#include "ml/font/FontSys.h"
#include "mtl/MemManager.h"

void FontSys::get_texture(unsigned short code) {
    unsigned short key = code;
    if ((key & 0xFF00) == 0xFF00) {
        key &= 0xFF;
    }
    for (Node* node = m_table[hash(key) % TABLE_SIZE]; node != nullptr; node = node->m_next) {
        if (node->m_code == key) {
            Glyph* glyph = node->m_glyph;
            m_width = glyph->m_width;
            m_height = glyph->m_height;
            m_ux = glyph->m_ux;
            m_vy = glyph->m_vy;
            m_uw = glyph->m_uw;
            m_vh = glyph->m_vh;
            return;
        }
    }
    m_vh = 0.0f;
    m_uw = 0.0f;
    m_vy = 0.0f;
    m_ux = 0.0f;
    m_height = 0.0f;
    m_width = 0.0f;
}

grlib::CGLibTextureBuffer* FontSys::get_texobj() {
    return m_texobj;
}

float FontSys::get_width() const {
    return m_width;
}

float FontSys::get_height() const {
    return m_height;
}

float FontSys::get_ux() const {
    return m_ux;
}

float FontSys::get_vy() const {
    return m_vy;
}

float FontSys::get_uw() const {
    return m_uw;
}

float FontSys::get_vh() const {
    return m_vh;
}

File::File(void* data, unsigned long size) {
    m_data = data;
    m_err = 1;
    m_pos = 0;
    m_size = size;
    if (!data) {
        m_err = 0;
    }
}
