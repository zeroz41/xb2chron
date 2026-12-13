#ifndef ML_DRRESFILTERDATA_H
#define ML_DRRESFILTERDATA_H

namespace grlib { class CGLibTextureBuffer; }

namespace ml {
class DrMan;
// DrMan::m_filterData. Only what DrIniSys::loadFilterLutTexture calls is declared.
class DrResFilterData {
public:
    // One per view (the constructor sets four). Field names are not the original's.
    struct Filter {
        // the reset the constructor and setFilterData give every filter (the constructor's stores come after its
        // own fields, so Filter has no constructor of its own; the name is not the original's)
        void reset() {
            m_far = 1000.0f;
            m_angle = 60.0f;
            m_nextNum = 0;
            m_nextFarNum = 0;
            m_num = 0;
            m_farNum = 0;
            m_rate = 1.0f;
        }
        // 0x0: setFilterData points them all at its first texture (the name is not the original's)
        grlib::CGLibTextureBuffer* m_tex[4];
        // 0x20/0x22: the filter numbers update takes from DrPixlPostParm (m_num/m_farNum follow them); the
        // constructor clears 0x20-0x28 in one 8-byte store (names inferred, not the original's)
        unsigned short m_nextNum;
        unsigned short m_nextFarNum;
        // 0x24/0x26: the filter numbers DrPixlPostObjDepthofField::update compares with DrPixlPostParm's
        // m_colorFilterNum/m_colorFilterFarNum (names inferred)
        unsigned short m_num;
        unsigned short m_farNum;
        unsigned char pad_28[0x4];
        float m_far;      // 0x2C: the constructor sets 1000
        float m_angle;    // 0x30: the constructor sets 60
        float m_rate;     // 0x34: the constructor sets 1
    };
    // an entry of the filter data (0x1C bytes); the name is not the original's
    // one texture of setFilterData's data (the names are not the original's)
    struct Entry {
        unsigned int m_imageOfs;   // 0x0: the image's offset from the data
        unsigned int m_imageSize;  // 0x4
        unsigned int m_id;  // 0x8: findFilterTexture's key
        unsigned char pad_C[0x10];
    };
    // setFilterData's data (the names are not the original's)
    struct Data {
        unsigned char pad_0[0x8];
        int m_texNum;           // 0x8: the textures
        unsigned int m_texOfs;  // 0xC: offset of the textures' Entry list from the data
    };
    DrResFilterData(DrMan* drMan);
    ~DrResFilterData();
    // the texture of the entry with the id, else the first texture
    grlib::CGLibTextureBuffer* findFilterTexture(unsigned int id) const;
    // takes the data of the filter LUT file DrIniSys::loadFilterLutTexture read
    void setFilterData(const void* data);
    // DrMan::applyView's call with the view index
    void update(int view);
    // moves the view's filter toward its next filters (2.0.0 0x710098CA40; the name is the symbol's)
    void updateColorFileter(int view);

    DrMan* m_drMan;                        // 0x00
    const Entry* m_entries;                // 0x08: setFilterData's data
    Filter m_filter[4];                    // 0x10
    grlib::CGLibTextureBuffer* m_texture;  // 0xF0: m_texNum of them, one per entry
    int m_texNum;                          // 0xF8
    unsigned char pad_FC[0x4];
    int m_curFilter;                       // 0x100: the constructor clears it; the m_filter in use (name inferred)
};
}  // namespace ml

#endif
