#ifndef GF_MSGDEBUGACTIVATECOMPONENTWINDOW_H
#define GF_MSGDEBUGACTIVATECOMPONENTWINDOW_H

#include "fw/Message.h"

namespace gf {

// message 0x1000003: GfComPropertyPc::procMsgActivateComponentDebugWindow takes it (its symbol names the class; its
// body is empty) and GfComPropertyPc::recieveMessage hands it 0x1000003, as 1.0.0's GfComDynamics did. Most
// components answer it with true and nothing else. The same id on Switch 2 (fw/Message.h).
class MsgDebugActivateComponentWindow : public ::fw::Message {
public:
    static const unsigned int ID = 0x1000003;
};

}  // namespace gf

#endif
