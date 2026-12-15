#ifndef CLASSES_GF_GFOBJSETUP_H
#define CLASSES_GF_GFOBJSETUP_H

#include "mm/mtl/RTTI.h"
#include "mm/Vec3.h"
#include "classes/gf/GfInitParam.h"
#include "classes/gf/DataParamAcc.h"
namespace fw { class Transform; }
namespace mm { class Mat44; }
namespace gf {
class GF_OBJ_HANDLE;
class GfInitParamDriver;
class GfInitParamBlade;
class GfInitParamMapSeamless;
class GfInitParamMapLodAnim;
class GfInitParamEnemy;
class GfInitParamNpc;
class GfInitParamMob;
class GfInitParamGimmick;
class GfInitParamFobj;
class GfInitParamWeapon;
class GfInitParamEnWeapon;
class GfInitParamBelonging;
class GfInitParamExtra;
class GfInitParamEventObj;
class GfInitParamUiObj;

// table 0x7100B6A4C8
class GfObjSetup {
public:
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0
    virtual ~GfObjSetup() {}  // slot 1
    virtual unsigned int getFootStep() const;  // slot 3
    virtual unsigned int getFootStepEffect() const;  // slot 4
    virtual unsigned int getEnArrangeID() const { return 0; }  // slot 5
    void setInitialScale(float scale);
    static GfObjSetup* createSetupParam(GF_OBJ_HANDLE* handle, const GfInitParamDriver& param);
    static GfObjSetup* createSetupParam(GF_OBJ_HANDLE* handle, const GfInitParamBlade& param);
    static GfObjSetup* createSetupParam(GF_OBJ_HANDLE* handle, const GfInitParamMapSeamless& param);
    static GfObjSetup* createSetupParam(GF_OBJ_HANDLE* handle, const GfInitParamMapLodAnim& param);
    static GfObjSetup* createSetupParam(GF_OBJ_HANDLE* handle, const GfInitParamEnemy& param);
    static GfObjSetup* createSetupParam(GF_OBJ_HANDLE* handle, const GfInitParamNpc& param);
    static GfObjSetup* createSetupParam(GF_OBJ_HANDLE* handle, const GfInitParamMob& param);
    static GfObjSetup* createSetupParam(GF_OBJ_HANDLE* handle, const GfInitParamGimmick& param);
    static GfObjSetup* createSetupParam(GF_OBJ_HANDLE* handle, const GfInitParamFobj& param);
    static GfObjSetup* createSetupParam(GF_OBJ_HANDLE* handle, const GfInitParamWeapon& param);
    static GfObjSetup* createSetupParam(GF_OBJ_HANDLE* handle, const GfInitParamEnWeapon& param);
    static GfObjSetup* createSetupParam(GF_OBJ_HANDLE* handle, const GfInitParamBelonging& param);
    static GfObjSetup* createSetupParam(GF_OBJ_HANDLE* handle, const GfInitParamExtra& param);
    static GfObjSetup* createSetupParam(GF_OBJ_HANDLE* handle, const GfInitParamEventObj& param);
    static GfObjSetup* createSetupParam(GF_OBJ_HANDLE* handle, const GfInitParamUiObj& param);
    // takes a matrix's translation and its rotation (euler angles, scale removed) as the object's initial ones
    // (GfFieldLodColiAnim::createPosInfos)
    void setInitialTransform(const mm::Mat44& mtx);
    // takes a transform as the object's initial one (GfObjUtil::copyTransformToSetup)
    void setInitialTransform(const fw::Transform& transform);
    static mm::mtl::RTTI m_rtti;
    // the blade an all-weapon setup carries, 0 without one (inline: DataObjDriver::getWeaponType and getAttribute
    // load m_allWeaponBlade before testing m_isAllWeapon, which a getter's dereferenceable `this` allows; the name
    // is not the original's)
    unsigned int getAllWeaponBlade() const { return m_isAllWeapon ? m_allWeaponBlade : 0; }

    // which kind of object the setup makes: 3 a driver, 4 a blade (getFootStep reads the driver's or the blade's
    // data by it; the name is not the original's)
    int m_type;
    // the parameter's m_layer: the object's render layer (the constructor copies it; the name is not the original's)
    int m_layer;
    // the object's bdat row: the data objects' constructors read it (DataObjNpc, DataObjMap, DataObjMob,
    // DataObjGmk; the name is not the original's)
    unsigned int m_bdatId;
    // the id GfGameScene::isRideParty takes for the object (GfGameRide::isRideOnPair passes the leader driver's)
    // (the name is not the original's)
    unsigned int m_partyId;
    // the parameter's m_viewCam: the view camera the object is drawn for (the constructor copies it; the weapon
    // create helpers pass it on to the weapon's parameter; the name is not the original's)
    unsigned int m_viewCam;
    // the parameter's m_createType (the constructor copies it)
    int m_createType;
    // the object's initial position: setInitialTransform's (the name is not the original's)
    mm::Vec3 m_initialPos;
    // the object's initial rotation as euler angles: the constructor copies the parameter's m_initialRot with the
    // position, setInitialTransform writes them, the create helpers turn them into the transform's quaternion (the
    // name is not the original's)
    mm::Vec3 m_initialRot;
    // the object's scale: 1.0.0's setInitialScale(float) and setInitialScale(const mm::Vec3&) set it (the name is
    // not the original's)
    mm::Vec3 m_initialScale;
    // the object's normal alpha: the parameter's m_alphaNormal, a belonging's createSetupParam sets it to 1.0f or 0.0f, the
    // weapon create helpers pass it to GfObjAcc::setAlphaNormal (the name is not the original's)
    float m_alphaNormal;
    // the parameter's isAllWeapon() (the constructor stores it; the name is not the original's)
    bool m_isAllWeapon;
    // the blade an all-weapon setup carries: GfObjFactory stores a blade id in it (the party's or the Ira
    // driver's blade), DataObjDriver::getBlade returns it (the name is not the original's)
    unsigned int m_allWeaponBlade;
    // the parameter's m_gimmickType: for a gimmick its type, DataObjGmk(GF_OBJ_HANDLE*) copies it (the name is
    // not the original's)
    GimmickType m_gimmickType;
    // the parameter's m_fadeIn: the create helpers start the object's life alpha (and the product) at 0 when set
    // (the name is not the original's)
    bool m_fadeIn;
    int pad_64;
    int pad_68;

protected:
    // every kind's constructor starts so (inline: no copy of its own in the original)
    GfObjSetup(int type, const GfInitParam& param)
        : m_type(type), m_layer(param.m_layer), m_bdatId(param.m_objId), m_partyId(param.m_partyId),
          m_viewCam(param.m_viewCam), m_createType(param.m_createType), m_isAllWeapon(param.isAllWeapon()),
          m_allWeaponBlade(0),
          m_gimmickType(param.m_gimmickType), m_fadeIn(param.m_fadeIn), pad_64(-1), pad_68(-1) {
        if (param.m_hasTransform) {
            m_initialPos = param.m_initialPos;
            m_initialRot = param.m_initialRot;
        } else {
            m_initialPos = mm::Vec3::zero;
            m_initialRot = mm::Vec3::zero;
        }
        setInitialScale(param.m_scale);
        m_alphaNormal = param.m_alphaNormal;
    }
};

// the create types GfAssetFactory makes event setups for (the name is not the original's; inline in
// gf_obj_factory and in GfQuestTarget's talk icon lookup)
inline bool isEventCreateType(int type) {
    switch (type) {
    case GF_CREATE_TYPE_EVENT:
    case GF_CREATE_TYPE_EVENT_CS:
    case GF_CREATE_TYPE_EVENT_MODEL:
        return true;
    default:
        return false;
    }
}
}  // namespace gf

#endif
