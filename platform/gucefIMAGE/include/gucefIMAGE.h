/*
 *  gucefIMAGE: GUCEF module providing image utilities
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/*
 *      This is the main include header for the gucefIMAGE library.
 *      It is part of a framework called GUCEF.
 *      All classes in this library have to do with image manipulation and
 *      loading saving of image data into/from a generic storage structure.
 */

#ifndef GUCEFIMAGE_H
#define GUCEFIMAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef __cplusplus

namespace GUCEF
{
    /**
     *  Namespace for all image manipulation functionality within GUCEF
     *  All classes in this namespace have to do with image manipulation and
     *  loading saving of image data into/from a generic storage structure.
     */
    namespace IMAGE
    {
    }
}

#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      Library specific macros and generic macros
 */
#ifndef GUCEFIMAGE_MACROS_H
#include "gucefIMAGE_macros.h"
#define GUCEFIMAGE_MACROS_H
#endif /* GUCEFIMAGE_MACROS_H ? */

/*
 *      Image data storage structure
 */
#ifndef GUCEF_IMAGE_IMAGEDATA_H
#include "gucefIMAGE_c_imagedata.h"
#define GUCEF_IMAGE_IMAGEDATA_H
#endif /* GUCEF_IMAGE_IMAGEDATA_H ? */

/*---------------------------------------------------------------------------/

        C++ includes

/---------------------------------------------------------------------------*/
#ifdef __cplusplus

/*
 *  class that represents an image
 */
#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

/*
 *  class that represents an 2D pixel grid called a pixelmap
 */
#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

/*
 *  Class that specializes the CICodec to a more convenient interface
 *  serves as an abstract base class for implementations of image codecs
 */
#ifndef GUCEF_IMAGE_CIMGCODEC_H
#include "gucefIMAGE_CIMGCodec.h"
#define GUCEF_IMAGE_CIMGCODEC_H
#endif /* GUCEF_IMAGE_CIMGCODEC_H ? */

#ifndef GUCEF_IMAGE_CIMAGECODECPLUGINMANAGER_H
#include "gucefIMAGE_CImageCodecPluginManager.h"
#define GUCEF_IMAGE_CIMAGECODECPLUGINMANAGER_H
#endif /* GUCEF_IMAGE_CIMAGECODECPLUGINMANAGER_H ? */

#ifndef GUCEF_IMAGE_CIMAGECODECREGISTRY_H
#include "gucefIMAGE_CImageCodecRegistry.h"
#define GUCEF_IMAGE_CIMAGECODECREGISTRY_H
#endif /* GUCEF_IMAGE_CIMAGECODECREGISTRY_H ? */

#ifndef GUCEF_IMAGE_CIMAGEGLOBAL_H
#include "gucefIMAGE_CImageGlobal.h"
#define GUCEF_IMAGE_CIMAGEGLOBAL_H
#endif /* GUCEF_IMAGE_CIMAGEGLOBAL_H ? */

#ifndef GUCEF_IMAGE_CIMAGEUPSCALERREGISTRY_H
#include "gucefIMAGE_CImageUpscalerRegistry.h"
#define GUCEF_IMAGE_CIMAGEUPSCALERREGISTRY_H
#endif /* GUCEF_IMAGE_CIMAGEUPSCALERREGISTRY_H ? */

#ifndef GUCEF_IMAGE_CMMPXIMAGEUPSCALER_H
#include "gucefIMAGE_CMmpxImageUpscaler.h"
#define GUCEF_IMAGE_CMMPXIMAGEUPSCALER_H
#endif /* GUCEF_IMAGE_CMMPXIMAGEUPSCALER_H ? */

/*
 *  Image processing: resampling, mip chains, channel operations and the compressor registry
 */
#ifndef GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#include "gucefIMAGE_CPixelMapResampler.h"
#define GUCEF_IMAGE_CPIXELMAPRESAMPLER_H
#endif /* GUCEF_IMAGE_CPIXELMAPRESAMPLER_H ? */

#ifndef GUCEF_IMAGE_CMIPCHAINSETTINGS_H
#include "gucefIMAGE_CMipChainSettings.h"
#define GUCEF_IMAGE_CMIPCHAINSETTINGS_H
#endif /* GUCEF_IMAGE_CMIPCHAINSETTINGS_H ? */

#ifndef GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#include "gucefIMAGE_CMipChainGenerator.h"
#define GUCEF_IMAGE_CMIPCHAINGENERATOR_H
#endif /* GUCEF_IMAGE_CMIPCHAINGENERATOR_H ? */

#ifndef GUCEF_IMAGE_CCONTENTRESAMPLER_H
#include "gucefIMAGE_CContentResampler.h"
#define GUCEF_IMAGE_CCONTENTRESAMPLER_H
#endif /* GUCEF_IMAGE_CCONTENTRESAMPLER_H ? */

#ifndef GUCEF_IMAGE_CNORMALVARIANCE_H
#include "gucefIMAGE_CNormalVariance.h"
#define GUCEF_IMAGE_CNORMALVARIANCE_H
#endif /* GUCEF_IMAGE_CNORMALVARIANCE_H ? */

#ifndef GUCEF_IMAGE_CCHANNELOPERATIONS_H
#include "gucefIMAGE_CChannelOperations.h"
#define GUCEF_IMAGE_CCHANNELOPERATIONS_H
#endif /* GUCEF_IMAGE_CCHANNELOPERATIONS_H ? */

#ifndef GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H
#include "gucefIMAGE_CImageCompressorRegistry.h"
#define GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H
#endif /* GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H ? */

#ifndef GUCEF_IMAGE_CBLOCKROWENCODER_H
#include "gucefIMAGE_CBlockRowEncoder.h"
#define GUCEF_IMAGE_CBLOCKROWENCODER_H
#endif /* GUCEF_IMAGE_CBLOCKROWENCODER_H ? */

#ifndef GUCEF_IMAGE_CBC6HBLOCKENCODER_H
#include "gucefIMAGE_CBc6hBlockEncoder.h"
#define GUCEF_IMAGE_CBC6HBLOCKENCODER_H
#endif /* GUCEF_IMAGE_CBC6HBLOCKENCODER_H ? */

#ifndef GUCEF_IMAGE_CBLOCKIMAGECOMPRESSOR_H
#include "gucefIMAGE_CBlockImageCompressor.h"
#define GUCEF_IMAGE_CBLOCKIMAGECOMPRESSOR_H
#endif /* GUCEF_IMAGE_CBLOCKIMAGECOMPRESSOR_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPCOMPOSITOR_H
#include "gucefIMAGE_CPixelMapCompositor.h"
#define GUCEF_IMAGE_CPIXELMAPCOMPOSITOR_H
#endif /* GUCEF_IMAGE_CPIXELMAPCOMPOSITOR_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAPBLUR_H
#include "gucefIMAGE_CPixelMapBlur.h"
#define GUCEF_IMAGE_CPIXELMAPBLUR_H
#endif /* GUCEF_IMAGE_CPIXELMAPBLUR_H ? */

/*
 *  Built-in PNG encoder, image codec "png"
 */
#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

/*
 *      texture containers with their mipmap levels, and the levels as separate files
 */
#ifndef GUCEF_IMAGE_CDDSIMAGECODEC_H
#include "gucefIMAGE_CDdsImageCodec.h"
#define GUCEF_IMAGE_CDDSIMAGECODEC_H
#endif /* GUCEF_IMAGE_CDDSIMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CDDSFILE_H
#include "gucefIMAGE_CDdsFile.h"
#define GUCEF_IMAGE_CDDSFILE_H
#endif /* GUCEF_IMAGE_CDDSFILE_H ? */

#ifndef GUCEF_IMAGE_CCUBEMAPPREFILTER_H
#include "gucefIMAGE_CCubemapPrefilter.h"
#define GUCEF_IMAGE_CCUBEMAPPREFILTER_H
#endif /* GUCEF_IMAGE_CCUBEMAPPREFILTER_H ? */

#ifndef GUCEF_IMAGE_CKTX2IMAGECODEC_H
#include "gucefIMAGE_CKtx2ImageCodec.h"
#define GUCEF_IMAGE_CKTX2IMAGECODEC_H
#endif /* GUCEF_IMAGE_CKTX2IMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CKTX1IMAGECODEC_H
#include "gucefIMAGE_CKtx1ImageCodec.h"
#define GUCEF_IMAGE_CKTX1IMAGECODEC_H
#endif /* GUCEF_IMAGE_CKTX1IMAGECODEC_H ? */

#ifndef GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#include "gucefIMAGE_CBlockCompression.h"
#define GUCEF_IMAGE_CBLOCKCOMPRESSION_H
#endif /* GUCEF_IMAGE_CBLOCKCOMPRESSION_H ? */

#ifndef GUCEF_IMAGE_CMIPLEVELFILESET_H
#include "gucefIMAGE_CMipLevelFileSet.h"
#define GUCEF_IMAGE_CMIPLEVELFILESET_H
#endif /* GUCEF_IMAGE_CMIPLEVELFILESET_H ? */

/*
 *      animated sprites on pages
 */
#ifndef GUCEF_IMAGE_CSPRITEANIMATION_H
#include "gucefIMAGE_CSpriteAnimation.h"
#define GUCEF_IMAGE_CSPRITEANIMATION_H
#endif /* GUCEF_IMAGE_CSPRITEANIMATION_H ? */

#ifndef GUCEF_IMAGE_CISPRITESHEETSOURCE_H
#include "gucefIMAGE_CISpriteSheetSource.h"
#define GUCEF_IMAGE_CISPRITESHEETSOURCE_H
#endif /* GUCEF_IMAGE_CISPRITESHEETSOURCE_H ? */

#ifndef GUCEF_IMAGE_CSPRITESHEET_H
#include "gucefIMAGE_CSpriteSheet.h"
#define GUCEF_IMAGE_CSPRITESHEET_H
#endif /* GUCEF_IMAGE_CSPRITESHEET_H ? */

#ifndef GUCEF_IMAGE_CSPRITESHEETSET_H
#include "gucefIMAGE_CSpriteSheetSet.h"
#define GUCEF_IMAGE_CSPRITESHEETSET_H
#endif /* GUCEF_IMAGE_CSPRITESHEETSET_H ? */

#ifndef GUCEF_IMAGE_CSPRITESHEETCACHE_H
#include "gucefIMAGE_CSpriteSheetCache.h"
#define GUCEF_IMAGE_CSPRITESHEETCACHE_H
#endif /* GUCEF_IMAGE_CSPRITESHEETCACHE_H ? */

#ifndef GUCEF_IMAGE_CSPRITEPLAYER_H
#include "gucefIMAGE_CSpritePlayer.h"
#define GUCEF_IMAGE_CSPRITEPLAYER_H
#endif /* GUCEF_IMAGE_CSPRITEPLAYER_H ? */

#endif /* __cplusplus ? */
/*--------------------------------------------------------------------------*/

#endif /* GUCEFIMAGE_H ? */

