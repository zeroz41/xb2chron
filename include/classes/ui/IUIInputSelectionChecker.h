#ifndef CLASSES_UI_IUIINPUTSELECTIONCHECKER_H
#define CLASSES_UI_IUIINPUTSELECTIONCHECKER_H

namespace ui {
// what ui::UIInputLayer asks whether a selection can be chosen (1.0.0's UIInputManager::setSelectionChecker takes
// one); no table of its own in the module: its instances are gf::SelectionChecker and gf::GfMenuObjChainAttack's
// base at 0x28. On Switch 2 slots 0/1 are the destructor (gf::SelectionChecker's table 0x7100E39938 holds an empty D2
// and a sized-delete D0; GfMenuObjChainAttack's second table holds this-adjusting destructor thunks), isEnableSelect is
// slot 2
class IUIInputSelectionChecker {
public:
    virtual ~IUIInputSelectionChecker() {}  // slots 0/1
    // true when the layer id's selection select can be chosen (UIInputLayer::isEnableSelect passes its id)
    virtual bool isEnableSelect(unsigned int id, int select) = 0;  // slot 2
};
}  // namespace ui

#endif
