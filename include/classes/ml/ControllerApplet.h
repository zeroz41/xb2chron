#ifndef CLASSES_ML_CONTROLLERAPPLET_H
#define CLASSES_ML_CONTROLLERAPPLET_H

#include "nn/ec.h"

namespace ml {

// the controller support applet (fw::PadManager::updateControlPadNo shows it)
class ControllerApplet {
public:
    // shows the applet in single-player mode and selects the chosen controller; true when it succeeded
    static bool showApplet();
};

// the shop applets next to it (gf::GfMenuObjAnnounce::MainListener::reciveEvent calls both; 2.0.0's symbols name
// the classes): show the add-on content list or the information page of one of two application ids picked by the
// flag; the flag's meaning is unknown. Inline: the caller inlines both (the binary has no copy of either)
class ShopAddOnContentApplet {
public:
    static bool showApplet(int flag) {
        nn::ApplicationId id;
        if (flag != 0) {
            id.value = 0x0100E95004038000ul;
        } else {
            id.value = 0x0100F3400332C000ul;
        }
        nn::ec::ShowShopAddOnContentList(id);
        return true;
    }
};

class ShopApplicationApplet {
public:
    static bool showApplet(int flag) {
        nn::ApplicationId id;
        if (flag != 0) {
            id.value = 0x0100E95004038000ul;
        } else {
            id.value = 0x0100F3400332C000ul;
        }
        nn::ec::ShowShopApplicationInformation(id);
        return true;
    }
};

}  // namespace ml

#endif
