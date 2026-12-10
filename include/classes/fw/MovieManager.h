#ifndef CLASSES_FW_MOVIEMANAGER_H
#define CLASSES_FW_MOVIEMANAGER_H

#include "classes/fw/ManagerObject.h"
#include "classes/ml/WorkCpu.h"
#include "classes/ml/IWorkBackground.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "ml/CriticalSection.h"
#include <functional>
#include <new>

namespace CMovieNX { class CMovie; }
namespace fw { class MovieManager; }
namespace layer { class LayerBase; }
namespace mm { namespace mtl { class IAllocator; } }

namespace fw {
// table 0x7100B422C0; the base at 0x10 is mm::mtl::PtrSingleton<fw::MovieManager> (1.0.0's destructor stores its
// table there and clears its instance)
class MovieManager : public ::fw::ManagerObject,
                     public ::mm::mtl::PtrSingleton< ::fw::MovieManager>,
                     public ::ml::IWorkBackground {
public:
    typedef std::function<unsigned int(unsigned int, unsigned int)> CreateLayerFunc;
    // inline: Framework::createManager inlines it (the module has no copy); it listens to the background work.
    // Switch 2: the home-menu flags are cleared after the listener is added (createManager stores them last)
    MovieManager()
        : m_layer(0), m_layerObj(nullptr), m_movieLayerObj(nullptr), m_movie(nullptr), m_playing(false),
          m_pixelSize(3), m_idleFrames(0), m_frame(0),
          m_createLayerNull(0), m_hasCreateLayer(false) {
        ml::WorkCpu::addBackgroundListener(this);
        m_homeMenu = false;
        m_homeMenuPaused = false;
    }
    // slot 0. inline (defined in movie_manager.cpp): Switch 2's deleting destructor and its four base thunks
    // inline the whole body, and the table stays with initialize, the first virtual not inline
    inline virtual ~MovieManager();
    virtual bool initialize();  // slot 2 (Switch 2): makes the movie
    virtual bool finalize();  // slot 3 (Switch 2): closes and deletes the movie
    virtual const char* getName() const;  // slot 5
    // slot 8 (Switch 2 overrides it here, so the primary table holds it too; IWorkBackground's slot 2 the thunk)
    virtual void bkgHomeMenu(bool);
    // Switch 2: the movie layer comes from createLayer(width, height) once set_file knows the movie's size
    void open(mm::mtl::IAllocator* allocator, const CreateLayerFunc& createLayer);
    void close();
    void open(mm::mtl::IAllocator* allocator, int width, int height, unsigned int layer);
    void stop();
    void update();  // Switch 2: Framework::update's; holds the lock and runs fn_7100187870 once layers exist
    // Switch 2: update's work (makes the movie's own layer once its size is known, draws the frame)
    void fn_7100187870();
    // Switch 2: Framework::tail calls it next to the other managers' tail(); counts and waits for the movie's job
    void fn_7100187B40();
    bool set_file(const char* file);  // true when the movie takes the file
    float get_length();
    void play();
    void pause();
    bool isstandby();
    bool ispause();
    bool isplaying();
    ml::CriticalSection m_cs;  // 0x20 (Switch 2): the public functions hold it (the name is not the original's)
    // 0x48 (Switch 2): the last open's arguments; open does nothing when they repeat (the names are not the
    // original's). m_openMode: 1 the createLayer open, 2 the width/height one
    int m_openWidth;
    int m_openHeight;
    unsigned short m_openMode;
    unsigned int m_openLayer;
    mm::mtl::IAllocator* m_openAllocator;
    // the UI object the movie is drawn into (its on-memory buffer); 0: a memory layer object of its own
    unsigned int m_layer;
    // the memory layer object the movie is drawn into (made by the second open, or the UI object's)
    layer::LayerBase* m_layerObj;
    // Switch 2: the memory layer object set_file makes at the movie's own size (the name is not the original's)
    layer::LayerBase* m_movieLayerObj;
    CMovieNX::CMovie* m_movie;  // 0x78 on Switch 2 (initialize makes it, finalize deletes it)
    bool m_stopped;  // Switch 2: stop sets it, update clears it (the name is not the original's)
    bool m_playing;  // play sets it once the movie plays, stop clears it; update shows the UI object by it
    unsigned int m_pixelSize;  // update's pixel size argument to the movie (the buffer's pixel size; 1 for its own)
    // Switch 2: update's count of frames not playing, up to 5 (the name is not the original's)
    int m_idleFrames;
    unsigned char pad_8c[0x4];
    unsigned int m_frame;  // update counts its calls (the name is not the original's)
    // Switch 2: the movie's size (the player's) set_file reads (the names are not the original's)
    int m_movieWidth;
    int m_movieHeight;
    bool m_hasFile;  // Switch 2: set_file sets it with no layer of its own (the name is not the original's)
    bool m_movieLayerMade;  // Switch 2: m_movieLayerObj is made (the name is not the original's)
    bool m_playPending;  // Switch 2: play found the movie not ready (the name is not the original's)
    unsigned int m_tailCount;  // Switch 2: fn_7100187B40 counts its calls (the name is not the original's)
    // 0xb0 (Switch 2): an optional function (libc++ std::optional's layout: a null-state byte over the value, the
    // engaged flag after it; this C++14 build has no std::optional); the open with a function sets it, close
    // clears it (the names are not the original's)
    union {
        char m_createLayerNull;
        CreateLayerFunc m_createLayer;
    };
    bool m_hasCreateLayer;
    unsigned char pad_e1[0xf];  // the optional's tail padding (the function is 16-byte aligned)
    bool m_homeMenu;  // 0xf0 (Switch 2): bkgHomeMenu(true) set it (the name is not the original's)
    bool m_homeMenuPaused;  // Switch 2: the movie was paused when the HOME menu came (the name is not the original's)
};
}  // namespace fw

#endif
