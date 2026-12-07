#ifndef ML_DRMDOTEXTUREMAN_H
#define ML_DRMDOTEXTUREMAN_H

#include "ml/DrMdoResList.h"
#include "ml/DrResEtcTexList.h"
#include "ml/DrResMdoTexList.h"

namespace grlib { class CGLibTextureBuffer; }

namespace ml {
class DrMan;

// The model texture manager (no table: its constructor stores none). Field names are not the original's.
class DrMdoTextureMan {
public:
    DrMdoTextureMan(DrMan* drMan);
    ~DrMdoTextureMan();
    grlib::CGLibTextureBuffer* getTextureID(unsigned int id);
    // the texture list of res: the one already made (its count raised) or a new one (1.0.0 has it out of line;
    // 3.0.1 inlines it into DrMdoMat::setupMpfResource and DrMdoCtlPos::resourceInit)
    DrResMdoTexList* createTextureObj(const unsigned char* res);
    // updates every texture list and deletes the etc lists released (m_flags bit 0)
    void update();

    DrMan* m_pDrMan;                              // 0x0
    DrMdoResList<DrResMdoTexList> m_texList;      // 0x8
    DrMdoResList<DrResEtcTexList> m_etcTexList;   // 0x18: getTextureID searches it
};
}  // namespace ml

#endif
