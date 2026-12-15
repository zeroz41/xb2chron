#ifndef CLASSES_EVENT_SEMANAGER_H
#define CLASSES_EVENT_SEMANAGER_H

#include "event/CvType.h"
#include "classes/event/SeObj.h"
#include "classes/event/IManager.h"
#include "classes/mm/mtl/Singleton.h"
#include "mm/mtl/FixedArray.h"
#include "mm/mtl/FixedVector.h"

namespace event { enum MSG_TYPE : int; }

namespace event {
// table 0x7100B3D428; base at 0x0 event::IManager, base at 0x8 mm::mtl::Singleton<event::SeManager>
class SeManager : public IManager, public mm::mtl::Singleton<SeManager> {
public:
    virtual ~SeManager() {}  // slot 0
    SeManager();  // out of line (Singleton<SeManager>::getPtr calls it)
    // called by the evt_setup script plugin (application/BF2/ScriptPlayText); a result its callers ignore is declared void
    void load(const char* name);
    void play(int id, const char* name, float wait, float fadeIn, float fadeOut, float volume);
    void changeVolume(int id, float volume, float frame);
    void pan(int id, float pan, float frame, CV_TYPE type);
    virtual void OnEventProc(event::MSG_TYPE);  // slot 2
    void update();
    // 1.0.0 has both out of line (0x71000EB084, 0x71000EB348); 3.0.1 inlines them into OnEventProc
    void clear();
    void render();

    unsigned int pad_10;  // bit 0: render draws the playing slots (1.0.0's setDisp sets it, inferred)
    // load counts the sounds it asked GfGameEvent to create; the name is not the original's
    int m_loadCount;  // 0x14
    // the sound slots play/changeVolume/pan address by id; the name is not the original's
    // (the destructor calls FixedArray<SeObj, 32>'s out-of-line destructor)
    mm::mtl::FixedArray<SeObj, 32> m_objs;  // 0x18
    // play appends the slot it started unless it is already here; the name is not the original's
    mm::mtl::FixedVector<SeObj*, 32> m_playObjs;  // 0x5318 (count at 0x5418)
};
}  // namespace event

#endif
