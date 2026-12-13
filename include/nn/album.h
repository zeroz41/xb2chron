#ifndef NN_ALBUM_H
#define NN_ALBUM_H

#include "nn/result.h"

namespace nn { namespace album {

// the SDK's album report option (whether the system reports the saved screenshot)
enum AlbumReportOption {};
// the SDK's capture of the current screen into the album (GfReqCommand's screenshot request calls it)
Result SaveCurrentScreenshot(AlbumReportOption option);

}}  // namespace nn::album

#endif
