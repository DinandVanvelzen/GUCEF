/*
 *  imgcompresspluginASTCENC: Image compressor "astcenc": ASTC 4x4 to 12x12 with the Arm ASTC encoder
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_IMAGE_CIMAGEGLOBAL_H
#include "gucefIMAGE_CImageGlobal.h"
#define GUCEF_IMAGE_CIMAGEGLOBAL_H
#endif /* GUCEF_IMAGE_CIMAGEGLOBAL_H ? */

#ifndef GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H
#include "gucefIMAGE_CImageCompressorRegistry.h"
#define GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H
#endif /* GUCEF_IMAGE_CIMAGECOMPRESSORREGISTRY_H ? */

#ifndef GUCEF_IMGCOMPRESSPLUGINASTCENC_CASTCIMAGECOMPRESSOR_H
#include "imgcompresspluginASTCENC_CAstcImageCompressor.h"
#define GUCEF_IMGCOMPRESSPLUGINASTCENC_CASTCIMAGECOMPRESSOR_H
#endif /* GUCEF_IMGCOMPRESSPLUGINASTCENC_CASTCIMAGECOMPRESSOR_H ? */

#include "imgcompresspluginASTCENC_pluginAPI.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMGCOMPRESSPLUGINASTCENC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static CAstcImageCompressor* g_compressor = GUCEF_NULL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCOMPRESSPLUGINASTCENC_ENTRY( GUCEFPlugin_Load )( CORE::UInt32 argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    g_compressor = GUCEF_NEW CAstcImageCompressor();
    if ( !IMAGE::CImageGlobal::Instance()->GetImageCompressorRegistry().Register( g_compressor ) )
    {
        GUCEF_DELETE g_compressor;
        g_compressor = GUCEF_NULL;
        return 0;
    }
    return 1;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCOMPRESSPLUGINASTCENC_ENTRY( GUCEFPlugin_Unload )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    if ( GUCEF_NULL != g_compressor )
    {
        IMAGE::CImageGlobal::Instance()->GetImageCompressorRegistry().Unregister( g_compressor->GetName() );
        GUCEF_DELETE g_compressor;
        g_compressor = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCOMPRESSPLUGINASTCENC_ENTRY( GUCEFPlugin_GetVersion )( CORE::TVersion* versionInfo ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    versionInfo->major = 1;
    versionInfo->minor = 0;
    versionInfo->patch = 0;
    versionInfo->release = 0;
}

/*-------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCOMPRESSPLUGINASTCENC_ENTRY( GUCEFPlugin_GetCopyright )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return "Copyright (C) Dinand Vanvelzen, Apache License 2.0; astcenc (Arm Limited) Apache License 2.0";
}

/*-------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
IMGCOMPRESSPLUGINASTCENC_ENTRY( GUCEFPlugin_GetDescription )( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return "Image compressor \"astcenc\": ASTC 4x4 to 12x12 with the Arm ASTC encoder";
}

/*-------------------------------------------------------------------------*/

CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
imgcompresspluginASTCENC_DecompressLevel( const char* format, CORE::Int32 isSrgb, const void* blocks, CORE::UInt32 blocksSize, CORE::UInt32 width, CORE::UInt32 height, CORE::UInt8* pixels ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    if ( GUCEF_NULL == format )
        return 0;
    const IMAGE::TColourSpace colourSpace = 0 != isSrgb ? IMAGE::COLOURSPACE_SRGB : IMAGE::COLOURSPACE_LINEAR;
    return CAstcImageCompressor::DecompressLevel( format, colourSpace, blocks, blocksSize, width, height, pixels ) ? 1 : 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMGCOMPRESSPLUGINASTCENC */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
