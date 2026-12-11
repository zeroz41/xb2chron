#include "ml/font/File.h"

File::File(void* data, unsigned long size) {
    m_data = data;
    m_err = 1;
    m_pos = 0;
    m_size = size;
    if (!data) {
        m_err = 0;
    }
}

File::~File() {
    if (m_data) {
        m_data = nullptr;
    }
}

unsigned char File::read_byte() {
    unsigned char value = *(static_cast<unsigned char*>(m_data) + m_pos);
    m_pos += 1;
    return value;
}

unsigned short File::read_le16() {
    unsigned short value = *reinterpret_cast<unsigned short*>(static_cast<unsigned char*>(m_data) + m_pos);
    m_pos += 2;
    return value;
}

unsigned int File::read_le32() {
    unsigned int value = *reinterpret_cast<unsigned int*>(static_cast<unsigned char*>(m_data) + m_pos);
    m_pos += 4;
    return value;
}

unsigned long File::pos() {
    return m_pos;
}

unsigned long File::pos(unsigned long pos) {
    m_pos = pos;
    return 0;
}

bool File::is_eof() {
    return m_pos >= m_size;
}
