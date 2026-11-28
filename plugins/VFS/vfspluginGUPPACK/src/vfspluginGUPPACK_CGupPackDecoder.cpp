/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CCODECREGISTRY_H
#include "CCodecRegistry.h"
#define GUCEF_CORE_CCODECREGISTRY_H
#endif /* GUCEF_CORE_CCODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CORECODECTYPES_H
#include "gucefCORE_CoreCodecTypes.h"
#define GUCEF_CORE_CORECODECTYPES_H
#endif /* GUCEF_CORE_CORECODECTYPES_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKDECODER_H
#include "vfspluginGUPPACK_CGupPackDecoder.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKDECODER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKDECODER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** the input slice size: the output of one slice is at most about a thousand times this for deflate */
static const UInt32 DecoderInputSliceSize = 4096;

/*-------------------------------------------------------------------------*/

CGupPackCodecDescriptor::CGupPackCodecDescriptor( void )
    : family()
    , type()
    , params()
    , isValid( false )
{GUCEF_TRACE;

    memset( paramsDigest, 0, sizeof( paramsDigest ) );
}

/*-------------------------------------------------------------------------*/

CGupPackDecoder::CGupPackDecoder( void )
    : m_instance()
    , m_outputAtStart( 0 )
    , m_error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CGupPackDecoder::Init( const CGupPackCodecDescriptor& descriptor )
{GUCEF_TRACE;

    m_instance.Unlink();
    if ( !descriptor.isValid )
    {
        m_error = "The codec descriptor is not valid";
        return false;
    }

    CORE::CCodecRegistry::TICodecPtr codec = CORE::CCoreGlobal::Instance()->GetCodecRegistry().TryGetCodec( descriptor.family, descriptor.type );
    if ( codec.IsNULL() )
    {
        m_error = "The codec " + descriptor.family + "/" + descriptor.type + " is not available";
        return false;
    }
    if ( !codec->CreateInstance( descriptor.params, m_instance ) || m_instance.IsNULL() )
    {
        m_error = "The codec " + descriptor.family + "/" + descriptor.type + " could not make an instance";
        m_instance.Unlink();
        return false;
    }
    m_error.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDecoder::IsReady( void ) const
{GUCEF_TRACE;

    return !m_instance.IsNULL();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDecoder::Feed( const void* data              ,
                       UInt32 size                   ,
                       bool first                    ,
                       bool last                     ,
                       UInt64 maxTotalOutput         ,
                       CORE::CDynamicBuffer& output  )
{GUCEF_TRACE;

    if ( m_instance.IsNULL() )
    {
        m_error = "The decoder has no codec instance";
        return false;
    }

    if ( first )
        m_outputAtStart = output.GetDataSize();

    const UInt8* bytes = static_cast< const UInt8* >( data );
    UInt32 offset = 0;
    bool atFirstSlice = first;
    do
    {
        const UInt32 sliceSize = ( size - offset > DecoderInputSliceSize ) ? DecoderInputSliceSize : ( size - offset );
        const bool atLastSlice = last && ( offset + sliceSize >= size );

        UInt32 flags = GUCEF_CODEC_PROCESS_DECODE;
        if ( atFirstSlice )
            flags |= GUCEF_CODEC_PROCESS_BEGIN;
        if ( atLastSlice )
            flags |= GUCEF_CODEC_PROCESS_FINAL;
        if ( !atFirstSlice && !atLastSlice )
            flags |= GUCEF_CODEC_PROCESS_UPDATE;

        if ( !m_instance->Process( flags, bytes + offset, sliceSize, GUCEF_NULL, output ) )
        {
            m_error = "The codec failed to decode: " + m_instance->GetLastErrorMessage();
            return false;
        }

        const UInt64 produced = (UInt64) output.GetDataSize() - m_outputAtStart;
        if ( produced > maxTotalOutput )
        {
            m_error = "The decoded data is larger than the pack declares";
            return false;
        }

        offset += sliceSize;
        atFirstSlice = false;
    }
    while ( offset < size );

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDecoder::DecodeWhole( const void* data              ,
                              UInt32 size                   ,
                              UInt32 expectedOutputSize     ,
                              CORE::CDynamicBuffer& output  )
{GUCEF_TRACE;

    const UInt32 sizeBefore = output.GetDataSize();
    if ( !Feed( data, size, true, true, expectedOutputSize, output ) )
    {
        output.SetDataSize( sizeBefore );
        return false;
    }
    if ( output.GetDataSize() - sizeBefore != expectedOutputSize )
    {
        m_error = "The decoded data is smaller than the pack declares";
        output.SetDataSize( sizeBefore );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackDecoder::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDecoder::DecodeWhole( const CGupPackCodecDescriptor& descriptor ,
                              const void* data                          ,
                              UInt32 size                               ,
                              UInt32 expectedOutputSize                 ,
                              CORE::CDynamicBuffer& output              ,
                              CORE::CString& error                      )
{GUCEF_TRACE;

    CGupPackDecoder decoder;
    if ( !decoder.Init( descriptor ) )
    {
        error = decoder.GetError();
        return false;
    }
    if ( !decoder.DecodeWhole( data, size, expectedOutputSize, output ) )
    {
        error = decoder.GetError();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
