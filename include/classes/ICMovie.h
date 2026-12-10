#ifndef CLASSES_ICMOVIE_H
#define CLASSES_ICMOVIE_H

#include "classes/mm/mtl/PtrSingleton.h"

namespace mm { namespace mtl { class IAllocator; } }

// table none (its derived classes': CMovie's at 0x7100B42368 holds PtrSingleton<ICMovie>'s destructor in slot 0);
// the movie player interface fw::MovieManager calls, the one mm::mtl::PtrSingleton<ICMovie> holds
class ICMovie : public ::mm::mtl::PtrSingleton< ::ICMovie> {
public:
    virtual ~ICMovie() {}  // slot 0
    virtual void initialize(mm::mtl::IAllocator*) = 0;  // slot 2
    virtual void finalize() = 0;  // slot 3
    // slot 4: the buffer, its width and height, pixel size; Switch 2 adds a flag (fw::MovieManager's update passes
    // true while it shows the movie)
    virtual bool update(unsigned char*, int, int, int, bool) = 0;
    virtual void fn_7100719C80() = 0;  // slot 5 (Switch 2): CMovieNX::CMovie's waits for its decode job
    virtual int set_file(char const*) = 0;  // slot 6 (5 on Switch 1): 0 when it succeeds (MovieManager::set_file's)
    // slots 7-10 (Switch 2): CMovieNX::CMovie's 7 resolves a file name and returns 0, 8 returns null, 9 is 8's result
    // != null, 10 passes a flag to its player
    virtual int fn_7100719CF0(char const*) = 0;  // slot 7
    virtual void* fn_7100719D30() = 0;  // slot 8
    virtual bool fn_7100719D40() = 0;  // slot 9
    virtual void fn_7100719D70(bool) = 0;  // slot 10
    virtual float get_length() = 0;  // slot 11 (6 on Switch 1)
    virtual float pos() = 0;  // slot 12
    virtual void play() = 0;  // slot 13
    virtual void pause() = 0;  // slot 14
    virtual void stop() = 0;  // slot 15
    virtual bool isstandby() = 0;  // slot 16
    virtual bool ispause() = 0;  // slot 17
    virtual bool isplaying() = 0;  // slot 18
    virtual void doHomeMenu(bool) = 0;  // slot 19
};

#endif
