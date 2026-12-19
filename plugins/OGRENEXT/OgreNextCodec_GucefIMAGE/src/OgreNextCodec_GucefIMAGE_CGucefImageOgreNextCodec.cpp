/*
 *  OgreNextCodec_GucefIMAGE: OgreNext plugin that decodes and encodes the image formats of gucefIMAGE for OgreNext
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

#include <string.h>

#include "OgreException.h"
#include "OgreDataStream.h"
#include "OgreMemoryAllocatorConfig.h"

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_COGREDATASTREAMTOIOACCESS_H
#include "pluginglueOGRECOMMON_COgreDataStreamToIOAccess.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_COGREDATASTREAMTOIOACCESS_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_COGREDATASTREAMTOIOACCESS_H ? */

#ifndef GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGENEXTCONVERTER_H
#include "OgreNextCodec_GucefIMAGE_CGucefImageNextConverter.h"
#define GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGENEXTCONVERTER_H
#endif /* GUCEF_OGRENEXTCODEC_GUCEFIMAGE_CGUCEFIMAGENEXTCONVERTER_H ? */

#include "OgreNextCodec_GucefIMAGE_CGucefImageOgreNextCodec.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGucefImageOgreNextCodec::CGucefImageOgreNextCodec( const Ogre::String& extension )
    : Ogre::ImageCodec2()
    , m_extension( extension )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGucefImageOgreNextCodec::~CGucefImageOgreNextCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Ogre::String
CGucefImageOgreNextCodec::getType( void ) const
{GUCEF_TRACE;

    return m_extension;
}

/*-------------------------------------------------------------------------*/

Ogre::String
CGucefImageOgreNextCodec::magicNumberToFileExt( const char* magicNumberPtr, size_t maxbytes ) const
{GUCEF_TRACE;

    return Ogre::String();
}

/*-------------------------------------------------------------------------*/

Ogre::Codec::ValidationStatus
CGucefImageOgreNextCodec::validateMagicNumber( const char* magicNumberPtr, size_t maxbytes ) const
{GUCEF_TRACE;

    return CodecUnknown;
}

/*-------------------------------------------------------------------------*/

Ogre::Codec::DecodeResult
CGucefImageOgreNextCodec::decode( Ogre::DataStreamPtr& input ) const
{GUCEF_TRACE;

    if ( !input )
    {
        OGRE_EXCEPT( Ogre::Exception::ERR_INVALIDPARAMS, "No stream to decode " + m_extension + " from", "CGucefImageOgreNextCodec::decode" );
    }

    // the codecs of gucefIMAGE need to be able to move around in the data, and read it from the start
    OGRENEXTCOMMON::COgreDataStreamToIOAccess access( input );
    if ( 0 != access.Setpos( 0 ) )
    {
        OGRE_EXCEPT( Ogre::Exception::ERR_INVALIDPARAMS, "The stream " + input->getName() + " cannot be positioned at its start, it cannot be decoded as " + m_extension,
                     "CGucefImageOgreNextCodec::decode" );
    }

    IMAGE::CImage decoded;
    if ( !decoded.Load( access, m_extension.c_str(), true, false ) )
    {
        OGRE_EXCEPT( Ogre::Exception::ERR_INVALIDPARAMS, "gucefIMAGE could not decode the stream " + input->getName() + " as " + m_extension,
                     "CGucefImageOgreNextCodec::decode" );
    }

    // the image data frees its pixels, also when the conversion fails
    CodecDataPtr codecData( OGRE_NEW ImageData2() );
    ImageData2* imageData = static_cast< ImageData2* >( codecData.get() );

    Ogre::String problem;
    if ( !CGucefImageNextConverter::ToImageData( decoded, *imageData, problem ) )
    {
        OGRE_EXCEPT( Ogre::Exception::ERR_INVALIDPARAMS, "The " + m_extension + " image " + input->getName() + " cannot be used by OgreNext: " + problem,
                     "CGucefImageOgreNextCodec::decode" );
    }

    DecodeResult result;
    result.first.reset();
    result.second = codecData;
    return result;
}

/*-------------------------------------------------------------------------*/

Ogre::DataStreamPtr
CGucefImageOgreNextCodec::encode( Ogre::MemoryDataStreamPtr& input, CodecDataPtr& codecData ) const
{GUCEF_TRACE;

    // the type of the data is compared by name: ImageData2 is not visible outside of OgreNext, a dynamic cast is not reliable
    const ImageData2* imageData = GUCEF_NULL == codecData.get() || "ImageData2" != codecData->dataType() ? GUCEF_NULL : static_cast< const ImageData2* >( codecData.get() );
    if ( GUCEF_NULL == imageData )
    {
        OGRE_EXCEPT( Ogre::Exception::ERR_INVALIDPARAMS, "Encoding as " + m_extension + " needs the data of an OgreNext image", "CGucefImageOgreNextCodec::encode" );
    }

    IMAGE::CImage toEncode;
    Ogre::String problem;
    if ( !CGucefImageNextConverter::FromImageData( *imageData, toEncode, problem ) )
    {
        OGRE_EXCEPT( Ogre::Exception::ERR_INVALIDPARAMS, "The OgreNext image cannot be encoded as " + m_extension + ": " + problem, "CGucefImageOgreNextCodec::encode" );
    }

    CORE::CDynamicBuffer encoded( true );
    CORE::CDynamicBufferAccess encodedAccess( encoded );
    if ( !toEncode.Save( encodedAccess, m_extension.c_str() ) || 0 == encoded.GetDataSize() )
    {
        OGRE_EXCEPT( Ogre::Exception::ERR_NOT_IMPLEMENTED, "gucefIMAGE has no encoder for " + m_extension + " that can write this image", "CGucefImageOgreNextCodec::encode" );
    }

    Ogre::MemoryDataStreamPtr result( OGRE_NEW Ogre::MemoryDataStream( (size_t) encoded.GetDataSize() ) );
    memcpy( result->getPtr(), encoded.GetConstBufferPtr(), (size_t) encoded.GetDataSize() );
    return result;
}

/*-------------------------------------------------------------------------*/

void
CGucefImageOgreNextCodec::encodeToFile( Ogre::MemoryDataStreamPtr& input, const Ogre::String& outFileName, CodecDataPtr& codecData ) const
{GUCEF_TRACE;

    OGRE_EXCEPT( Ogre::Exception::ERR_NOT_IMPLEMENTED, "Writing " + m_extension + " files is not supported, encode to memory and write through the file access of GUCEF",
                 "CGucefImageOgreNextCodec::encodeToFile" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
