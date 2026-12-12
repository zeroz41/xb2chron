#ifndef AK_SOUNDENGINE_UNIT_7100195770_H
#define AK_SOUNDENGINE_UNIT_7100195770_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise 2024.1 low-level IO sample code (split unit unit_7100195770), no symbols, no RTTI: the base paths a file is
// looked for in, and the file system calls on Switch (nn::fs). Read like the SDK samples' CAkMultipleFileLocation
// and its NX file helpers; an inference from the code, not a name from a symbol.

struct TUnk_FileDesc;

// The base paths files are looked for in (vtable lbl_7100E1FA78, three slots; its own table and the two classes
// that derive from it, lbl_7100E1FAA0 slots 29-31 and fn_710072E4F0's table slots 33-35, share them; inferred
// CAkMultipleFileLocation).
class TUnk_E1FA78 {
public:
    // One base path: the next one, then the characters (inferred CAkMultipleFileLocation::FilePath).
    struct FilePath {
        FilePath* m_next;
    };

    TUnk_E1FA78();

    // opens a file through fn_7100195E60
    virtual int fn_7100195E40(const char* path, int openMode, bool overlapped, TUnk_FileDesc& fileDesc);
    // turns a path's backslashes into slashes
    virtual void fn_7100195FA0(char* path);
    // 1 (AK_Success) when the path names a directory, else 2 (AK_Fail)
    virtual AKRESULT fn_7100195FD0(const char* path);

    // frees every base path (inferred CAkMultipleFileLocation::Term)
    void fn_71001957A0();

    // opens or creates a file by mode (0 read, 1 to 2 write) through nn::fs; 1 (AK_Success), 31 for a bad mode,
    // 36, 66 or 104 for the file system's failures
    static int fn_7100195E60(const char* path, int openMode, bool overlapped, TUnk_FileDesc& fileDesc);

private:
    FilePath* m_paths;
    bool m_useSubfolders;  // cleared by the constructor; the name is not the original's
};

#endif
