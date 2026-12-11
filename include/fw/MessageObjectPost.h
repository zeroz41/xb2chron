#ifndef FW_MESSAGEOBJECTPOST_H
#define FW_MESSAGEOBJECTPOST_H
#include "classes/fw/MessageObject.h"
#include "classes/fw/MessageManager.h"

namespace fw {
// MessageObject::postMessage (declared in classes/fw/MessageObject.h; the original's body sits in
// framework/message/message_object.h). Switch 2 allocates nothing: MessageManager::push copies msg into its queue
// with the type's copy and destroy functions (StateUtilField::requestBattleStart and
// BattleCharacter::ReflectAnimationSpeed pass &msg, sizeof(T) and the two functions' addresses)
template <typename T>
void MessageObject::postMessage(fw::MessageObject* to, const T& msg, float delay) {
    if (to != nullptr && MessageManager::sys() != nullptr) {
        MessageManager::sys()->push(this, to, &msg, sizeof(T), &MessageManager::copyMessage<T>,
                                    &MessageManager::destroyMessage<T>, delay);
    }
}
}  // namespace fw

#endif
