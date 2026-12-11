#ifndef ML_DRMDONOMCLONE_H
#define ML_DRMDONOMCLONE_H

namespace ml { class DrMdoCtlNom; }

namespace ml {
// Copies one normal model's work into another (DrResMdoMat/DrResMdoMeshObj assignments, the etc params). Empty
// (no fields, no table). On Switch 2, DrMdoCtlNom::cloneMdlObj and DrMdoNomAfterImage::captureObj make a local one
// and call its constructor and destructor out of line (Switch 1 had both classes derive from it).
class DrMdoNomClone {
public:
    DrMdoNomClone();
    ~DrMdoNomClone();
    bool cloneMdlObj(DrMdoCtlNom* dst, const DrMdoCtlNom* src);
};
}  // namespace ml

#endif
