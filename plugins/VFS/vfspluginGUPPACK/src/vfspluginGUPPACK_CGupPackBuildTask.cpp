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

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFORMAT_H
#include "vfspluginGUPPACK_CGupPackFormat.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFORMAT_H ? */

#include "vfspluginGUPPACK_CGupPackBuildTask.h"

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

SGupPackBuildCodec::SGupPackBuildCodec( void )
    : family()
    , type()
    , params()
    , name()
{GUCEF_TRACE;

    memset( paramsDigest, 0, sizeof( paramsDigest ) );
}

/*-------------------------------------------------------------------------*/

SGupPackBuildContext::SGupPackBuildContext( void )
    : cipher()
    , compressor()
    , compressorFor( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

SGupPackBuildShared::SGupPackBuildShared( void )
    : keys( GUCEF_NULL )
    , contexts( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

SGupPackBuildTask::SGupPackBuildTask( void )
    : plain( true )
    , compressWith( GUCEF_NULL )
    , codecIdx( CGupPackFormat::NoIndex16 )
    , flags( 0 )
    , aligned( true )
    , shared( GUCEF_NULL )
    , ok( false )
    , error()
    , outCodecIdx( CGupPackFormat::NoIndex16 )
    , cipherIdx( CGupPackFormat::NoIndex16 )
    , keyIdx( CGupPackFormat::NoIndex16 )
    , outSize( 0 )
    , outData( GUCEF_NULL )
    , compressed( true )
    , sealed( true )
    , m_state( 0 )
    , m_done( 0 )
{GUCEF_TRACE;

    memset( blockId, 0, sizeof( blockId ) );
}

/*-------------------------------------------------------------------------*/

void
SGupPackBuildTask::Prepare( void )
{GUCEF_TRACE;

    m_state.Store( 0 );
}

/*-------------------------------------------------------------------------*/

bool
SGupPackBuildTask::TryClaim( void )
{GUCEF_TRACE;

    Int32 expected = 0;
    return m_state.CompareExchangeStrong( expected, 1 );
}

/*-------------------------------------------------------------------------*/

void
SGupPackBuildTask::SignalDone( void )
{GUCEF_TRACE;

    m_state.Store( 2 );
    m_done.Post();
}

/*-------------------------------------------------------------------------*/

void
SGupPackBuildTask::WaitForWorker( void )
{GUCEF_TRACE;

    // the worker that claimed the task posts exactly once, which is taken here, so that the count is zero when the task is reused
    while ( 0 != m_done.WaitOrTimeout( 1000 ) )
    {
    }
}

/*-------------------------------------------------------------------------*/

bool
SGupPackBuildTask::Compress( SGupPackBuildContext& context        ,
                             const SGupPackBuildCodec& codec      ,
                             const void* data                     ,
                             UInt32 size                          ,
                             CORE::CDynamicBuffer& output         ,
                             CORE::CString& error                 )
{GUCEF_TRACE;

    // the instance of the codec is kept for the blocks that follow, which nearly always have the same codec
    if ( context.compressor.IsNULL() || context.compressorFor != &codec )
    {
        context.compressor.Unlink();
        context.compressorFor = GUCEF_NULL;
        CORE::CCodecRegistry::TICodecPtr codecPtr = CORE::CCoreGlobal::Instance()->GetCodecRegistry().TryGetCodec( codec.family, codec.type );
        if ( codecPtr.IsNULL() )
        {
            error = "The codec " + codec.name + " is not available";
            return false;
        }

        CORE::CValueList params;
        for ( CORE::CString::StringMap::const_iterator i = codec.params.begin(); i != codec.params.end(); ++i )
            params.Set( (*i).first, CORE::CVariant( (*i).second ) );

        if ( !codecPtr->CreateInstance( params, context.compressor ) || context.compressor.IsNULL() )
        {
            context.compressor.Unlink();
            error = "The codec " + codec.name + " could not make an instance";
            return false;
        }
        context.compressorFor = &codec;
    }

    if ( !context.compressor->Process( GUCEF_CODEC_PROCESS_ENCODE_MESSAGE, data, size, GUCEF_NULL, output ) )
    {
        error = "The codec failed to compress: " + context.compressor->GetLastErrorMessage();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
SGupPackBuildTask::Execute( void )
{GUCEF_TRACE;

    ok = false;
    error.Clear();
    cipherIdx = CGupPackFormat::NoIndex16;
    keyIdx = CGupPackFormat::NoIndex16;
    outCodecIdx = CGupPackFormat::NoIndex16;

    const UInt32 plainSize = plain.GetDataSize();
    const bool sealIt = GUCEF_NULL != shared->keys && 0 == ( flags & CGupPackFormat::BlockFlagPassthrough );
    const void* stored = plain.GetConstBufferPtr();
    UInt32 storedSize = plainSize;

    if ( GUCEF_NULL != compressWith || sealIt )
    {
        CORE::CTRefCountedPool< SGupPackBuildContext >::TRef context = shared->contexts->Acquire();

        if ( GUCEF_NULL != compressWith )
        {
            compressed.Clear( true );
            if ( !Compress( *context, *compressWith, stored, plainSize, compressed, error ) )
                return;
            if ( compressed.GetDataSize() < plainSize )
            {
                stored = compressed.GetConstBufferPtr();
                storedSize = compressed.GetDataSize();
                outCodecIdx = codecIdx;
            }
        }

        // a block of a protected pack is sealed: its stored bytes are the nonce, the ciphertext and the tag. The blocks of
        // an entry that is stored for passthrough are not, they are bytes of another pack that protects itself
        if ( sealIt )
        {
            if ( !context->cipher.IsReady() && !context->cipher.Init( shared->keys->blockKey ) )
            {
                error = "The cipher of the pack is not available";
                return;
            }
            UInt8 noDigest[ 32 ];
            memset( noDigest, 0, sizeof( noDigest ) );
            const bool compressedBlock = outCodecIdx != CGupPackFormat::NoIndex16;
            CORE::CDynamicBuffer& aad = context->cipher.GetAadScratch();
            CGupPackCrypto::MakeBlockAad( aad, *shared->keys, compressedBlock ? compressWith->name : CORE::CString::Empty,
                                          compressedBlock ? compressWith->paramsDigest : noDigest,
                                          CGupPackFormat::NoIndex16, plainSize, flags );
            sealed.Clear( true );
            if ( !context->cipher.Seal( shared->keys->blockSivKey, aad.GetConstBufferPtr(), aad.GetDataSize(), stored, storedSize, sealed ) )
            {
                error = "A block cannot be sealed";
                return;
            }
            stored = sealed.GetConstBufferPtr();
            storedSize = sealed.GetDataSize();
            cipherIdx = 0;
            keyIdx = 0;
        }
    }

    CORE::CSha256::Hash( stored, storedSize, blockId );
    outData = stored;
    outSize = storedSize;
    ok = true;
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
