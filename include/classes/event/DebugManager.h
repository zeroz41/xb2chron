#ifndef CLASSES_EVENT_DEBUGMANAGER_H
#define CLASSES_EVENT_DEBUGMANAGER_H

namespace event { enum MSG_TYPE : int; }

#include "mm/mtl/FixStr.h"
#include "classes/event/IManager.h"
#include "classes/mm/mtl/Singleton.h"

namespace event {
// table 0x7100B3BFD0; base at 0x0 event::IManager, base at 0x8 mm::mtl::Singleton<event::DebugManager>
class DebugManager : public IManager, public mm::mtl::Singleton<DebugManager> {
public:
    // inline on Switch 2: its D0 and thunks follow the unit's last function (emitted with the vtable), D0 inlines
    // the empty body and getPtr's __cxa_atexit registration is gone (the D1 has no code references)
    virtual ~DebugManager() {}  // slot 0
    // the constructor (out of line: the unit has it at its own address, Singleton<T>::getPtr calls it)
    DebugManager();
    virtual void OnEventProc(event::MSG_TYPE);  // slot 2
    bool isMovieDebug() const;
    // whether bit <bit> of m_flags is set (Manager::isDebugPlayOnetime tests bit 3, UIManager::startNewGameWait
    // bit 12; 1.0.0 inlines these tests too); the name is not the original's
    bool testFlag(unsigned int bit) const { return (m_flags >> bit) & 1; }
    // sets bit <bit> of m_flags (Manager::stop sets bit 4, failureSkip bits 8 and 0); the name is not the original's
    void setFlag(unsigned int bit) { m_flags |= 1 << bit; }
    void render();
    // formats the message into a 512-byte buffer and shows it for 90 frames (bit 1)
    void playMessage(const char* format, ...);
    // 1.0.0's DebugManager::update (0x7100096898); 3.0.1 inlines it into OnEventProc
    void update() {
        if (m_flags & 2) {
            if (m_messageTime-- <= 0) {
                m_flags &= ~2;
            }
        }
        if (m_flags & 4) {
            if (m_warningTime-- <= 0) {
                m_flags &= ~4;
            }
        }
    }

private:
    // 1.0.0's setX(bool)/isX() pairs set and test its bits (setMovieDebug: bit 16); the name is not the original's
    unsigned int m_flags;  // 0x10
    mm::mtl::FixStr<256> m_message;  // 0x14: playMessage's text; the name is not the original's
    // frames left of the message (bit 1) and the warning (bit 2); the name is not the original's
    int m_messageTime;  // 0x118
    mm::mtl::FixStr<256> pad_11c;
    int m_warningTime;  // 0x220
    int pad_224;  // signed: render compares it with cmp #1, b.lt
public:
    // (public: ModelObj::setupModel reads it)
    // a blade id per driver id 1..15: ModelObj::setupModel gives an event's driver this blade when its OPTION
    // names none (outside isGameTypeIra's mode); index 0 is unused (the name is not the original's)
    unsigned int m_driverBlades[16];
    // Switch 2's D0 deletes 0x270 bytes (0x268 on Switch 1) and 0x10..0x224 keep their offsets (render, OnEventProc):
    // 8 more bytes after pad_228: the constructor zeroes the first byte (0x71000BEDD0's strb), nothing here reads them
    bool m_reserved268;  // the name is not the original's
    unsigned char pad_269[0x7];
};
}  // namespace event

#endif
