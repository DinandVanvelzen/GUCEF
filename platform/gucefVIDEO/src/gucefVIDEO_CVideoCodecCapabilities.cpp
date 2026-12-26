/*
 *  gucefVIDEO: GUCEF module providing video decoding and playback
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

#include <algorithm>

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_VIDEO_CVIDEOGLOBAL_H
#include "gucefVIDEO_CVideoGlobal.h"
#define GUCEF_VIDEO_CVIDEOGLOBAL_H
#endif /* GUCEF_VIDEO_CVIDEOGLOBAL_H ? */

#ifndef GUCEF_VIDEO_CVIDEOCODECREGISTRY_H
#include "gucefVIDEO_CVideoCodecRegistry.h"
#define GUCEF_VIDEO_CVIDEOCODECREGISTRY_H
#endif /* GUCEF_VIDEO_CVIDEOCODECREGISTRY_H ? */

#include "gucefVIDEO_CVideoCodecCapabilities.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VIDEO {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
NormalizeTypeName( const CORE::CString& type )
{GUCEF_TRACE;

    CORE::CString normalized = type.Lowercase();
    if ( 0 == normalized.HasChar( '.' ) )
        normalized = normalized.CutChars( 1, true );
    return normalized;
}

/*-------------------------------------------------------------------------*/

static bool
IsLessByVideoType( const CVideoCodecCapabilities::CVideoCodecInfo& left  ,
                   const CVideoCodecCapabilities::CVideoCodecInfo& right )
{GUCEF_TRACE;

    return left.m_type < right.m_type;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CVideoCodecCapabilities::CVideoCodecInfo::CVideoCodecInfo( void )
    : m_type()
    , m_canDecode( false )
    , m_canEncode( false )
    , m_supportsAlpha( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVideoCodecCapabilities::CVideoCodecCapabilities( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CVideoCodecCapabilities::GetCodecs( TVideoCodecInfoVector& codecs )
{GUCEF_TRACE;

    codecs.clear();
    CORE::CString::StringVector types;
    CVideoGlobal::Instance()->GetVideoCodecRegistry().GetRegisteredObjNames( types );

    for ( size_t i=0; i<types.size(); ++i )
    {
        CVideoCodecInfo info;
        if ( !TryGetCodec( types[ i ], info ) )
            continue;

        bool known = false;
        for ( size_t n=0; n<codecs.size(); ++n )
            known = known || codecs[ n ].m_type == info.m_type;
        if ( !known )
            codecs.push_back( info );
    }
    std::sort( codecs.begin(), codecs.end(), IsLessByVideoType );
}

/*-------------------------------------------------------------------------*/

bool
CVideoCodecCapabilities::TryGetCodec( const CORE::CString& type ,
                                      CVideoCodecInfo& info     )
{GUCEF_TRACE;

    info = CVideoCodecInfo();
    const CORE::CString normalized = NormalizeTypeName( type );
    if ( normalized.IsNULLOrEmpty() )
        return false;

    CVideoCodecRegistry::TVideoCodecPtr codec;
    if ( !CVideoGlobal::Instance()->GetVideoCodecRegistry().TryFindCodec( normalized, codec ) || codec.IsNULL() )
        return false;

    info.m_type = normalized;
    info.m_canDecode = true;
    info.m_canEncode = codec->CanEncode();
    info.m_supportsAlpha = false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVideoCodecCapabilities::CanEncodeFormat( const CORE::CString& container ,
                                          const CORE::CString& encoding  )
{GUCEF_TRACE;

    const CORE::CString normalizedContainer = NormalizeTypeName( container );
    if ( normalizedContainer.IsNULLOrEmpty() )
        return false;

    CVideoCodecRegistry::TVideoCodecPtr codec;
    if ( !CVideoGlobal::Instance()->GetVideoCodecRegistry().TryFindCodec( normalizedContainer, codec ) || codec.IsNULL() )
        return false;
    if ( !codec->CanEncode() )
        return false;

    const CORE::CString normalizedEncoding = encoding.Lowercase();
    if ( normalizedEncoding.IsNULLOrEmpty() )
        return true;

    CORE::CValueList options;
    options.Set( "codec", normalizedEncoding );
    options.Set( "threads", CORE::CString( "1" ) );
    CORE::CDynamicBuffer bytes;
    CORE::CDynamicBufferAccess access( &bytes, false );
    TVideoSinkPtr sink;
    return codec->OpenSink( access, CVideoFormat( 16, 16, IMAGE::PSF_RGBA, 25, 1 ), CIVideoCodec::TAudioFormatVector(), sink, options ) && !sink.IsNULL();
}

/*-------------------------------------------------------------------------*/

void
CVideoCodecCapabilities::ParseFormat( const CORE::CString& format ,
                                      CORE::CString& container    ,
                                      CORE::CString& encoding     )
{GUCEF_TRACE;

    container.Clear();
    encoding.Clear();
    const CORE::CString lowered = format.Lowercase();
    if ( lowered.IsNULLOrEmpty() )
        return;

    const Int32 colon = lowered.HasChar( ':', true );
    if ( colon < 0 )
    {
        container = NormalizeTypeName( lowered );
    }
    else
    {
        container = NormalizeTypeName( lowered.SubstrToIndex( (UInt32) colon, true ) );
        encoding = lowered.CutChars( (UInt32) colon + 1, true );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VIDEO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
