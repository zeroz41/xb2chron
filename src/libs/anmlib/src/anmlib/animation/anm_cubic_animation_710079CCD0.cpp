#include "anm/AnimationObject.h"
#include "classes/anm/Animation.h"
#include "anm/CubicCurve.h"
#include "classes/anm/Binding.h"
#include "classes/anm/CubicAnimation.h"
#include "anm/Array.h"
#include "algorithm"
#include "new"
#include "anm/ExtraBinding.h"
#include "anm/Locomotion.h"
#include "anm/QsTransform.h"
#include "anm/SerialiseArg.h"
#include "math.h"
#include "mm/MMStdBase.h"
#include "mm/Quat.h"

namespace anm {

CubicAnimation::CubicAnimation(const SerialiseArg& arg) {}

int CubicAnimation::getImplType() const {
    return 1;
}

}
