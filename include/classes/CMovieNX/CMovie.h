#ifndef CLASSES_CMOVIENX_CMOVIE_H
#define CLASSES_CMOVIENX_CMOVIE_H

#include "classes/ICMovie.h"
#include "ml/CriticalSection.h"

namespace mm { namespace mtl { class IAllocator; }}

// table none; named after its constructor fn_710071B820 (unit_7100719F30 holds its code). Switch 2's movie player:
// CMovieNX::CMovie's constructor news it (0x6E8 bytes; Switch 1's MovieDecoderPlayer was 0xB60) and forwards most
// of its slots to it. The field names are not the original's.
class TUnk_71B820 {
public:
    TUnk_71B820();  // fn_710071B820
    ~TUnk_71B820();  // fn_710071BAA0
    int fn_710071BDA0(mm::mtl::IAllocator* allocator);  // CMovie::initialize's: keeps the allocator at 0x8
    void fn_710071BC00();  // CMovie::finalize's
    int fn_710071C2C0(const char* path);  // CMovie::set_file's (after the decode job is synced)
    void fn_710071EDC0();  // CMovie::play's while m_started is clear
    void fn_710071EF00();  // CMovie::stop's
    void fn_710071EF80();  // CMovie::pause's (and doHomeMenu(true)'s)
    void fn_710071F000();  // CMovie::play's while m_started is set (and doHomeMenu(false)'s)
    void fn_710071F070(int flag);  // CMovie's slot 10 (it passes its bool, widened)
    int fn_710071F090(long* posUs);  // CMovie::pos's: 0 and the position in microseconds when it succeeds
    bool fn_710071F1E0();  // CMovie::isstandby's
    unsigned char* fn_710071F280();  // CMovie::update's: the frame its decode job converts (while F2A0 is true)
    bool fn_710071F2A0();  // CMovie::update's: a frame is ready
    void fn_710071F2C0(bool);  // CMovie::update calls it with true while F2A0 is true
    unsigned char pad_0[0x148];
    int m_width;  // 0x148: fw::MovieManager::set_file sizes its layer by it
    int m_height;  // 0x14C
    unsigned char pad_150[0x260];
    bool m_finished;  // 0x3B0: CMovie::isplaying returns its inverse
    unsigned char pad_3b1[0x5F];
    bool m_paused;  // 0x410: CMovie::ispause returns it
    unsigned char pad_411[0x1];
    bool m_started;  // 0x412: CMovie::play resumes (F000) while it is set, starts (EDC0) otherwise
    unsigned char pad_413[0x2D5];
};

namespace CMovieNX {
// table 0x7100E4BE90 (Switch 2); 0x70 bytes (fw::MovieManager::initialize news ::CMovie, which adds no field, with
// 0x70; the deleting destructors delete 0x70)
class CMovie : public ::ICMovie {
public:
    CMovie();  // fn_7100719560
    virtual ~CMovie();  // slot 0 (fn_7100719630)
    virtual void initialize(mm::mtl::IAllocator*);  // slot 2
    virtual void finalize();  // slot 3
    virtual bool update(unsigned char*, int, int, int, bool);  // slot 4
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
    // slot 20 (Switch 2): inline (movie_manager.cpp keeps the one copy): returns the bool at 0x10
    virtual bool fn_7100188580() { return m_flag10; }
    // Switch 2: the player's movie width and height (fw::MovieManager::set_file sizes its layer by them)
    int fn_7100719CD0();
    int fn_7100719CE0();
    // the decode job the constructor enters on m_jobGroup (it runs fn_71007197C0 on the movie)
    static unsigned int fn_7100719610(void* movie, void*);
    // the decode job's body: converts the player's NV12 frame into update's buffer
    void fn_71007197C0();
    // fields (Switch 2; the names are not the original's)
    TUnk_71B820* m_player;  // 0x8: the constructor news it, the destructor deletes it
    bool m_flag10;  // 0x10: slot 20 returns it (the constructor clears it; nothing here sets it)
    void* m_unused;  // 0x18: only the constructor touches it (clears it)
    ml::CriticalSection m_cs;  // 0x20
    unsigned char* m_src;  // 0x48: update's: the player's frame (fn_710071F280), null while none is ready
    unsigned char* m_dst;  // 0x50: update's buffer
    int m_pixelSize;  // 0x58: update's fourth argument
    int m_srcWidth;  // 0x5C: the player's m_width at update
    int m_srcHeight;  // 0x60
    int m_dstWidth;  // 0x64: update's second argument
    int m_dstHeight;  // 0x68: update's third argument
    int m_jobGroup;  // 0x6C: the constructor's WorkCpu::createGroupHandle(1)
};
}  // namespace CMovieNX

#endif
