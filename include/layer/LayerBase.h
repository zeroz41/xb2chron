#ifndef LAYER_LAYERBASE_H
#define LAYER_LAYERBASE_H

namespace layer {
// a layer object's kind (LayerBase::m_objType; the name is from 2.0.0's LayerFontIconObj constructor, its enumerators'
// names are not known: 9 font style, 10 font, 11 font icon, 12 font colour map)
enum LAYER_TYPE {};

// the base of the layer objects: LayerObj, LayerObjLayout and LayerObjWork's tables hold its (empty) destructor, and
// UIObject passes its LayerBase to LayerAccLayoutBinary::setLayoutObj as a LayerObj
class LayerBase {
public:
    // LayerObj's constructor (0x71009133B0) runs it first: the state byte, the kind, then the links
    LayerBase() {
        m_state = 0xCC;
        m_objType = 0;
        m_prev = nullptr;
        m_next = nullptr;
    }
    virtual ~LayerBase() {}  // slot 0
    // its owner's end of it: UIFontManager's destructor calls slot 2 of the font objects LayerAccManager made, as
    // LayerObj's slot 2 (release)
    virtual void release() = 0;  // slot 2
    // its place in its manager's LayerLinkList (LayerFontManager's lists; the names are those LayerLinkList uses)
    LayerBase* m_prev;  // 0x8
    LayerBase* m_next;  // 0x10
    // its kind: UIObject::importDisplaySize reads a memory object's size (5) and a font object's (2) through their
    // accessors (the name is not the original's)
    int m_objType;
    // 0x1C: 0xCC when made, 0x22 once released (every kind: LayerObj, LayerFontStyleObj, LayerFontIconObj and
    // LayerFontResObj set it the same way; the name is not the original's)
    unsigned char m_state;
};
}  // namespace layer

#endif
