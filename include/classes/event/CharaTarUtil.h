#ifndef CLASSES_EVENT_CHARATARUTIL_H
#define CLASSES_EVENT_CHARATARUTIL_H

#include "mm/Vec2.h"
#include "mm/Vec3.h"

namespace gf { class GF_OBJ_HANDLE; }

namespace event {
// target helpers for CharaTarPlayer and CharaTarPlayerMot (no table; the symbols name the class and its functions)
class CharaTarUtil {
public:
    static mm::Vec3 getCharaEyePos(gf::GF_OBJ_HANDLE* handle);
    static float getCharaEyeRotY(gf::GF_OBJ_HANDLE* handle);
    static mm::Vec2 calcWeight(const mm::Vec3& from, const mm::Vec3& to, float rotY);
    static mm::Vec3 calcTarget(const mm::Vec3& from, const mm::Vec3& to, float blend, const mm::Vec3& eyePos,
                               float eyeRotY);
};
}  // namespace event

#endif
