/*
 *  gucefIMAGE: GUCEF module providing image utilities
 *
 *  Copyright (C) 1998 - 2024.  Dinand Vanvelzen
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

#include <string.h>

#ifndef GUCEF_CORE_DVOSWRAP_H
#include "DVOSWRAP.h"
#define GUCEF_CORE_DVOSWRAP_H
#endif /* GUCEF_CORE_DVOSWRAP_H ? */

#ifndef GUCEF_CORE_C_IOACCESS_H
#include "gucefCORE_c_ioaccess.h"
#define GUCEF_CORE_C_IOACCESS_H
#endif /* GUCEF_CORE_C_IOACCESS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_CORE_GENERICPLUGINAPI_H
#include "gucefCORE_GenericPluginAPI.h"
#define GUCEF_CORE_GENERICPLUGINAPI_H
#endif /* GUCEF_CORE_GENERICPLUGINAPI_H ? */

#ifndef GUCEF_CORE_CVALUEMAPBUILDER_H
#include "gucefCORE_CValueMapBuilder.h"
#define GUCEF_CORE_CVALUEMAPBUILDER_H
#endif /* GUCEF_CORE_CVALUEMAPBUILDER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_IMAGE_IMAGEDATA_H
#include "gucefIMAGE_c_imagedata.h"               /* C-style shared header for image related types */
#define GUCEF_IMAGE_IMAGEDATA_H
#endif /* GUCEF_IMAGE_IMAGEDATA_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_IMAGE_CIMGCODEC_H
#include "gucefIMAGE_CIMGCodec.h"
#define GUCEF_IMAGE_CIMGCODEC_H
#endif /* GUCEF_IMAGE_CIMGCODEC_H ? */

#include "gucefIMAGE_CImageCodecPlugin.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace IMAGE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString CImageCodecPlugin::ImageCodecFamilyName = "ImageCodec";

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

enum EImageCodecPluginFuncPtrType
{
    ICPLUGINFUNCPTR_ENCODEIMAGE = 0     ,
    ICPLUGINFUNCPTR_DECODEIMAGE         ,
    ICPLUGINFUNCPTR_DECODEIMAGEMETADATA ,
    ICPLUGINFUNCPTR_FREEIMAGESTORAGE    ,

    ICPLUGINFUNCPTR_COUNT
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef UInt32 ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TIMGCODECPLUGFPTR_EncodeImage ) ( void* pluginData, void* codecData, const char* codecType, TImage* imageInput, CORE::TIOAccess* output ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef UInt32 ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TIMGCODECPLUGFPTR_DecodeImage ) ( void* pluginData, void* codecData, const char* codecType, CORE::TIOAccess* input, TImage** imageOutput, void** imageData ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef UInt32 ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TIMGCODECPLUGFPTR_DecodeImageMetaData ) ( void* pluginData, void* codecData, const char* codecType, CORE::TIOAccess* input, CORE::TValueMapParserCallbacks* mapCallbacks ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;
typedef UInt32 ( GUCEF_PLUGIN_CALLSPEC_PREFIX *TIMGCODECPLUGFPTR_FreeImageStorage ) ( TImage* image, void* imageData ) GUCEF_PLUGIN_CALLSPEC_SUFFIX;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CImageCodecPlugin::CImageCodecPlugin( void )
    : CORE::CStdCodecPlugin()
{GUCEF_TRACE;

    memset( m_icFuncPointers, 0, sizeof( m_icFuncPointers ) );
}

/*-------------------------------------------------------------------------*/

CImageCodecPlugin::~CImageCodecPlugin()
{GUCEF_TRACE;

    Unlink();
}

/*-------------------------------------------------------------------------*/

bool
CImageCodecPlugin::Link( void* modulePtr                        ,
                        CORE::TPluginMetaDataPtr pluginMetaData )
{GUCEF_TRACE;

    // Unloading->Loading must be done explicitly
    if ( IsLoaded() ) return false;

    // The image exports first: a module without them, a codec plugin of another kind for example, is left untouched
    m_icFuncPointers[ ICPLUGINFUNCPTR_ENCODEIMAGE ] = CORE::GetFunctionAddress( modulePtr                    ,
                                                                                "IMGCODECPLUGIN_EncodeImage" ,
                                                                                5*sizeof(void*)              ).funcPtr;
    m_icFuncPointers[ ICPLUGINFUNCPTR_DECODEIMAGE ] = CORE::GetFunctionAddress( modulePtr                    ,
                                                                                "IMGCODECPLUGIN_DecodeImage" ,
                                                                                6*sizeof(void*)              ).funcPtr;
    m_icFuncPointers[ ICPLUGINFUNCPTR_DECODEIMAGEMETADATA ] = CORE::GetFunctionAddress( modulePtr                            ,
                                                                                        "IMGCODECPLUGIN_DecodeImageMetaData" ,
                                                                                        6*sizeof(void*)                      ).funcPtr;
    m_icFuncPointers[ ICPLUGINFUNCPTR_FREEIMAGESTORAGE ] = CORE::GetFunctionAddress( modulePtr           ,
                                                                                     "IMGCODECPLUGIN_FreeImageStorage" ,
                                                                                     2*sizeof( void* )                 ).funcPtr;

    // Verify that all function pointers are loaded correctly
    if ( ( GUCEF_NULL != m_icFuncPointers[ ICPLUGINFUNCPTR_ENCODEIMAGE ] )         &&
         ( GUCEF_NULL != m_icFuncPointers[ ICPLUGINFUNCPTR_DECODEIMAGE ] )         &&
         ( GUCEF_NULL != m_icFuncPointers[ ICPLUGINFUNCPTR_DECODEIMAGEMETADATA ] ) &&
         ( GUCEF_NULL != m_icFuncPointers[ ICPLUGINFUNCPTR_FREEIMAGESTORAGE ] )     )
    {
        // Then the basic codec interface
        if ( CORE::CStdCodecPlugin::Link( modulePtr, pluginMetaData ) )
        {
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "ImageCodecPlugin: Successfully linked module : " + CORE::PointerToString( modulePtr ) );
            return true;
        }
    }
    else
    if ( ( GUCEF_NULL == m_icFuncPointers[ ICPLUGINFUNCPTR_ENCODEIMAGE ] )         &&
         ( GUCEF_NULL == m_icFuncPointers[ ICPLUGINFUNCPTR_DECODEIMAGE ] )         &&
         ( GUCEF_NULL == m_icFuncPointers[ ICPLUGINFUNCPTR_DECODEIMAGEMETADATA ] ) &&
         ( GUCEF_NULL == m_icFuncPointers[ ICPLUGINFUNCPTR_FREEIMAGESTORAGE ] )     )
    {
        // Not an error here: a module without a given type is offered to every plugin manager, and the plugin
        // control reports a module that none, or not the one of its given type, takes
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "ImageCodecPlugin: Module " << CORE::PointerToString( modulePtr ) << " is not an image codec plugin, it has none of its exports" );
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ImageCodecPlugin: Failed to locate the required exports in module: " + CORE::PointerToString( modulePtr ) );
    }

    // We failed to link the functions :(
    memset( m_icFuncPointers, 0, sizeof( m_icFuncPointers ) );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CImageCodecPlugin::Unlink( void )
{GUCEF_TRACE;

    if ( !CORE::CStdCodecPlugin::Unlink() ) return false;
    memset( m_icFuncPointers, 0, sizeof( m_icFuncPointers ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImageCodecPlugin::Encode( const CImage& inputImage       ,
                           CORE::CIOAccess& encodedOutput ,
                           const CString& typeName        )
{GUCEF_TRACE;

    // a plugin that is not linked (or lacks the function) has nothing to call
    if ( GUCEF_NULL == m_icFuncPointers[ ICPLUGINFUNCPTR_ENCODEIMAGE ] )
        return false;

    TImage* cStyleImage = inputImage.CreateCStyleAccess();

    bool success = ( 0 != ( (TIMGCODECPLUGFPTR_EncodeImage) m_icFuncPointers[ ICPLUGINFUNCPTR_ENCODEIMAGE ] )( m_pluginData                 ,
                                                                                                               GUCEF_NULL                         ,
                                                                                                               typeName.C_String()          ,
                                                                                                               cStyleImage                  ,
                                                                                                               encodedOutput.CStyleAccess() ) );
    inputImage.FreeCStyleAccess( cStyleImage );

    return success;
}

/*-------------------------------------------------------------------------*/

CORE::CICodecPlugin::CCodecPtr
CImageCodecPlugin::FindImageCodec( const CString& typeName )
{GUCEF_TRACE;

    CCodecSet codecs;
    if ( GetCodecs( codecs ) )
    {
        CCodecSet::const_iterator family = codecs.find( ImageCodecFamilyName );
        if ( codecs.end() != family )
        {
            CCodecFamilySet::const_iterator codec = (*family).second.find( typeName );
            if ( (*family).second.end() != codec )
                return (*codec).second;
        }
    }
    return CCodecPtr();
}

/*-------------------------------------------------------------------------*/

bool
CImageCodecPlugin::Encode( const CImage& inputImage       ,
                           CORE::CIOAccess& encodedOutput ,
                           const CString& typeName        ,
                           const CORE::CValueList& params )
{GUCEF_TRACE;

    // the image function of the plugin has no parameters, its codec link does
    CCodecPtr codec;
    if ( params.GetKeyCount() > 0 )
        codec = FindImageCodec( typeName );
    if ( codec.IsNULL() )
        return Encode( inputImage, encodedOutput, typeName );

    const UInt32 serializedSize = CIMGCodec::GetSerializedImageSize( inputImage );
    if ( 0 == serializedSize )
        return false;

    CORE::CDynamicBuffer inputBuffer( serializedSize, true );
    CORE::CDynamicBufferAccess bufferAccess( &inputBuffer, false );
    if ( !CIMGCodec::SerializeImage( inputImage, bufferAccess ) )
        return false;
    bufferAccess.Setpos( 0 );
    return codec->Encode( bufferAccess, encodedOutput, params );
}

/*-------------------------------------------------------------------------*/

bool
CImageCodecPlugin::Decode( CORE::CIOAccess& encodedInput ,
                           CImage& outputImage           ,
                           const CString& typeName       )
{GUCEF_TRACE;

    // a plugin that is not linked (or lacks the function) has nothing to call
    if ( GUCEF_NULL == m_icFuncPointers[ ICPLUGINFUNCPTR_DECODEIMAGE ] )
        return false;

     TImage* cStyleImage = GUCEF_NULL;
     void* cStyleImageData = GUCEF_NULL;

     if ( 0 != ( (TIMGCODECPLUGFPTR_DecodeImage) m_icFuncPointers[ ICPLUGINFUNCPTR_DECODEIMAGE ] )( m_pluginData                 ,
                                                                                                    GUCEF_NULL                         ,
                                                                                                    typeName.C_String()          ,
                                                                                                    encodedInput.CStyleAccess()  ,
                                                                                                    &cStyleImage                 ,
                                                                                                    &cStyleImageData             ) )
    {
        if ( GUCEF_NULL != cStyleImage )
        {
            outputImage.Assign( *cStyleImage );
            ( (TIMGCODECPLUGFPTR_FreeImageStorage) m_icFuncPointers[ ICPLUGINFUNCPTR_FREEIMAGESTORAGE ] )( cStyleImage, cStyleImageData );
            return true;
        }
    }

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CImageCodecPlugin::Encode( CORE::CIOAccess& source ,
                           CORE::CIOAccess& dest   ,
                           const CString& typeName )
{GUCEF_TRACE;

    return CORE::CStdCodecPlugin::Encode( source               ,
                                          dest                 ,
                                          ImageCodecFamilyName ,
                                          typeName             );
}

/*-------------------------------------------------------------------------*/

bool
CImageCodecPlugin::Encode( CORE::CIOAccess& source        ,
                           CORE::CIOAccess& dest          ,
                           const CString& typeName        ,
                           const CORE::CValueList& params )
{GUCEF_TRACE;

    CCodecPtr codec = FindImageCodec( typeName );
    return !codec.IsNULL() && codec->Encode( source, dest, params );
}

/*-------------------------------------------------------------------------*/

bool
CImageCodecPlugin::Decode( CORE::CIOAccess& source ,
                           CORE::CIOAccess& dest   ,
                           const CString& typeName )
{GUCEF_TRACE;

    return CORE::CStdCodecPlugin::Decode( source               ,
                                          dest                 ,
                                          ImageCodecFamilyName ,
                                          typeName             );
}

/*-------------------------------------------------------------------------*/

bool 
CImageCodecPlugin::DecodeMetaData( CORE::CIOAccess& encodedInput ,
                                   CORE::CValueList& metaData    ,
                                   const CString& typeName       )
{GUCEF_TRACE;

    // a plugin that is not linked (or lacks the function) has nothing to call
    if ( GUCEF_NULL == m_icFuncPointers[ ICPLUGINFUNCPTR_DECODEIMAGEMETADATA ] )
        return false;

    CORE::CValueMapBuilder mapBuilder;

    if ( 0 != ( (TIMGCODECPLUGFPTR_DecodeImageMetaData) m_icFuncPointers[ ICPLUGINFUNCPTR_DECODEIMAGEMETADATA ] )( m_pluginData               ,
                                                                                                                GUCEF_NULL                    ,
                                                                                                                typeName.C_String()           ,
                                                                                                                encodedInput.CStyleAccess()   ,
                                                                                                                &mapBuilder.GetCStyleAccess() ) )
    {
        metaData = mapBuilder.map;
        return true;
    }

    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace IMAGE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
