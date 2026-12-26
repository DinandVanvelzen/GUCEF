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

#ifndef GUCEF_VIDEO_CVIDEOCODECCAPABILITIES_H
#define GUCEF_VIDEO_CVIDEOCODECCAPABILITIES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VIDEO_MACROS_H
#include "gucefVIDEO_macros.h"
#define GUCEF_VIDEO_MACROS_H
#endif /* GUCEF_VIDEO_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VIDEO {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Reports what the loaded video codecs can decode and encode, and parses "<container>:<encoding>" format strings.
 */
class GUCEF_VIDEO_PUBLIC_CPP CVideoCodecCapabilities
{
    public:

    /** Capability record for a single registered video container format */
    class GUCEF_VIDEO_PUBLIC_CPP CVideoCodecInfo
    {
        public:

        CORE::CString m_type;       /**< container format name, lower case without a leading dot */
        bool m_canDecode;           /**< videos of the format can be decoded */
        bool m_canEncode;           /**< videos of the format can be encoded */
        bool m_supportsAlpha;       /**< the encoder preserves an alpha channel */

        CVideoCodecInfo( void );
    };

    typedef GUCEF::vector< CVideoCodecInfo > TVideoCodecInfoVector;

    /** Lists all video codecs currently registered, ordered by type */
    static void GetCodecs( TVideoCodecInfoVector& codecs );

    /** Looks up capability info for a container type (case insensitive, optional leading dot) */
    static bool TryGetCodec( const CORE::CString& type ,
                             CVideoCodecInfo& info     );

    /**
     *  Returns true when the registered codec for 'container' can encode the requested 'encoding'
     *  (empty encoding checks CIVideoCodec::CanEncode() only; non-empty probes OpenSink with a minimal 16x16 frame).
     */
    static bool CanEncodeFormat( const CORE::CString& container ,
                                 const CORE::CString& encoding  );

    /**
     *  Splits "<container>" or "<container>:<encoding>" into lower-case parts (stripping any leading dot on container).
     */
    static void ParseFormat( const CORE::CString& format ,
                             CORE::CString& container    ,
                             CORE::CString& encoding     );

    private:

    CVideoCodecCapabilities( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VIDEO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VIDEO_CVIDEOCODECCAPABILITIES_H ? */
