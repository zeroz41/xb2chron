#ifndef CLASSES_LAYER_LAYEROBJFONT_H
#define CLASSES_LAYER_LAYEROBJFONT_H
#include "classes/layer/LayerObj.h"
#include "layer/LayerAccFontObj.h"
#include "classes/layer/LayerFontDrawBuffer.h"

namespace layer { class LayerFontIconObj; }
namespace layer { class LayerFontResObj; }
namespace layer { class LayerFontStyleObj; }
namespace layer { class LayerResViewPortInfo; }

namespace layer {
// a font layer object. Derived from LayerObj: LayerAccFontObj hands its layer object to these methods unadjusted, and
// its fields follow LayerObj's. The field names follow LayerAccFontObj's accessors (not the original's).
class LayerObjFont : public ::layer::LayerObj {
public:
    // LayerObjTopFont's constructor (out of line on Switch 2, 0x710091C780) inlines it: every field zero
    LayerObjFont()
        : m_work(nullptr), m_newWork(), m_oldWork(nullptr), m_viewData(nullptr), m_font(nullptr), m_style(nullptr),
          m_icon(nullptr), m_colorMap(nullptr), m_styleIndex(0), m_colorMapPattern(0), m_fontPixelX(0), m_fontPixelY(0),
          m_fontPixelWidth(0), m_fontPixelHeight(0), m_horizontal(), m_vertical(), m_displayArea(), m_dispSetting(),
          m_slopeRot(0.0f), m_borderWeightFlags(0), m_borderWeightDef(0.0f), m_borderWeight{0.0f, 0.0f} {}
    void setMsg(const unsigned char* text, const LayerFontResObj* font, const LayerFontStyleObj* style,
                const LayerFontIconObj* icon, unsigned int styleIndex);
    void setColorMap(const LayerFontIconObj* colorMap, unsigned int pattern);
    void setBorderWeight(float weight);
    void setSlopeRot(float rot);
    float getBorderWeight() const;
    float getSlopeRot() const;
    // releases the font's work (LayerObjTopFont's destructor, after LayerObj::baseRelease)
    void workRelease();
    // LayerObjTopFont::applyParams
    void updateShaderParms(const LayerRenderView* view, const LayerResMatrix& matrix, const LayerResColor& color);

    // the text's work (LayerFontDrawBuffer::createChar): setMsg makes one per LayerManager::s_nStkIdx,
    // applyPartsSetup moves the s_nDebIdx one to m_work, the old one to m_oldWork, and frees that one a frame later
    // (the names are not the original's)
    LayerFontDrawBuffer::Work* m_work;
    LayerFontDrawBuffer::Work* m_newWork[3];  // 0x438: workRelease releases all three
    LayerFontDrawBuffer::Work* m_oldWork;  // 0x268
    // 0x270: LayerObjTopFont::finalRender sets it as the viewport when no mask object applies (as
    // LayerObjTopTexObj::m_viewData; the name is not the original's)
    LayerResViewPortInfo* m_viewData;
    // what setMsg(text) draws with (named after setMsg's parameters)
    const LayerFontResObj* m_font;
    const LayerFontStyleObj* m_style;
    const LayerFontIconObj* m_icon;
    const LayerFontIconObj* m_colorMap;  // setColorMap
    unsigned int m_styleIndex;  // setMsg(text)
    unsigned int m_colorMapPattern;  // setColorMap
    unsigned short m_fontPixelX;  // getFontPixelX
    unsigned short m_fontPixelY;  // getFontPixelY
    unsigned short m_fontPixelWidth;  // getFontPixelWidth
    unsigned short m_fontPixelHeight;  // getFontPixelHeight
    LayerFontHorizontal m_horizontal;  // set/getHorizontal
    LayerFontVertical m_vertical;  // set/getVertical
    LayerFontDisplayArea m_displayArea;  // set/getDisplayArea
    LayerFontSetting m_dispSetting;  // setDispSetting
    float m_slopeRot;  // setSlopeRot
    // setBorderWeight sets a bit per LayerManager::s_nStkIdx; getBorderWeight reads that slot, else the s_nDebIdx
    // slot, else m_borderWeightDef (the names are not the original's)
    unsigned short m_borderWeightFlags;
    unsigned char pad_2BE[0x2];
    float m_borderWeightDef;
    float m_borderWeight[2];
};
}  // namespace layer

#endif
