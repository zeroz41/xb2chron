#ifndef CLASSES_CMOVIENX_CMOVIE_H
#define CLASSES_CMOVIENX_CMOVIE_H

#include "classes/ICMovie.h"

namespace mm { namespace mtl { class IAllocator; }}
class MovieDecoderPlayer;

namespace CMovieNX {
// table none (its derived classes'): ::CMovie's destructor goes straight to PtrSingleton<ICMovie>'s, so this one is
// inline and empty
class CMovie : public ::ICMovie {
public:
    virtual ~CMovie() {}  // slot 0
    virtual void initialize(mm::mtl::IAllocator*);  // slot 2
    virtual void finalize();  // slot 3
    virtual void update(unsigned char*, int, int, int, bool);  // slot 4
    virtual void fn_7100719C80();  // slot 5 (Switch 2): WorkCpu::sync on its job group
    virtual int set_file(char const*);  // slot 6
    virtual int fn_7100719CF0(char const*);  // slot 7 (Switch 2): DevFileTh::getRealName on the name, returns 0
    virtual void* fn_7100719D30();  // slot 8 (Switch 2): returns null
    virtual bool fn_7100719D40();  // slot 9 (Switch 2): slot 8's result != null
    virtual void fn_7100719D70(bool);  // slot 10 (Switch 2): passes the flag to its player (fn_710071F070)
    virtual float get_length();  // slot 11
    virtual float pos();  // slot 12
    virtual void play();  // slot 13
    virtual void pause();  // slot 14
    virtual void stop();  // slot 15
    virtual bool isstandby();  // slot 16
    virtual bool ispause();  // slot 17
    virtual bool isplaying();  // slot 18
    virtual void doHomeMenu(bool);  // slot 19
    // slot 20 (Switch 2): inline there (movie_manager.cpp keeps the one copy): returns the bool at 0x10, a field
    // Switch 2 has where Switch 1's layout below has m_frame
    virtual bool fn_7100188580();
    // Switch 2: the player's movie width and height (fw::MovieManager::set_file sizes its layer by them) ([m_player + 0x148/0x14c])
    int fn_7100719CD0();
    int fn_7100719CE0();
    // fields: fw::MovieManager::open makes it 0x28 bytes (the names are not the original's)
    MovieDecoderPlayer* m_player;
    unsigned char* m_frame;  // a 1280x720 NV12 frame (initialize fills it, finalize frees it)
    unsigned long m_frameSize;
    mm::mtl::IAllocator* m_allocator;
};
}  // namespace CMovieNX

#endif
