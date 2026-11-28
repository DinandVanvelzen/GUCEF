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

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFORMAT_H
#include "vfspluginGUPPACK_CGupPackFormat.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H
#include "vfspluginGUPPACK_CGupPackCrypto.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H ? */

#include "vfspluginGUPPACK_CGupPackCipher.h"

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

CGupPackCipher::CGupPackCipher( void )
    : m_instance()
    , m_aad( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackCipher::~CGupPackCipher()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CGupPackCipher::Init( const UInt8* encKey32 )
{GUCEF_TRACE;

    m_instance.Unlink();
    CORE::CCodecRegistry::TICodecPtr codec = CORE::CCoreGlobal::Instance()->GetCodecRegistry().TryGetCodec( CORE::CoreCodecTypes::EncryptionCodec, CGupPackCrypto::CipherTypeName() );
    if ( codec.IsNULL() )
        return false;
    CORE::CValueList params;
    params.Set( "key", CORE::CVariant( encKey32, CGupPackCrypto::KeySize ) );
    if ( !codec->CreateInstance( params, m_instance ) || m_instance.IsNULL() )
    {
        m_instance.Unlink();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackCipher::IsReady( void ) const
{GUCEF_TRACE;

    return !m_instance.IsNULL();
}

/*-------------------------------------------------------------------------*/

CORE::CDynamicBuffer&
CGupPackCipher::GetAadScratch( void )
{GUCEF_TRACE;

    return m_aad;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackCipher::Open( const void* aad, UInt32 aadSize, const void* sealed, UInt32 sealedSize, CORE::CDynamicBuffer& output )
{GUCEF_TRACE;

    if ( m_instance.IsNULL() || sealedSize < (UInt32) ( CGupPackCrypto::NonceSize + CGupPackCrypto::TagSize ) )
        return false;

    const UInt8* bytes = static_cast< const UInt8* >( sealed );
    CORE::SCodecCallArgs args;
    memset( &args, 0, sizeof( args ) );
    args.structSize = sizeof( args );
    args.nonce = bytes;
    args.nonceSize = CGupPackCrypto::NonceSize;
    args.aad = aad;
    args.aadSize = aadSize;

    // the output is written after what it holds; on a failure it is put back and wiped
    const UInt32 sizeBefore = output.GetDataSize();
    if ( !m_instance->Process( GUCEF_CODEC_PROCESS_DECODE_MESSAGE, bytes + CGupPackCrypto::NonceSize, sealedSize - CGupPackCrypto::NonceSize, &args, output ) )
    {
        if ( output.GetDataSize() > sizeBefore )
            CORE::SecureWipe( static_cast< UInt8* >( output.GetBufferPtr() ) + sizeBefore, output.GetDataSize() - sizeBefore );
        output.SetDataSize( sizeBefore );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackCipher::Seal( const UInt8* sivKey32, const void* aad, UInt32 aadSize, const void* plain, UInt32 plainSize, CORE::CDynamicBuffer& output )
{GUCEF_TRACE;

    if ( m_instance.IsNULL() )
        return false;

    UInt8 nonce[ CGupPackCrypto::NonceSize ];
    CGupPackCrypto::MakeSivNonce( sivKey32, aad, aadSize, plain, plainSize, nonce );

    CORE::SCodecCallArgs args;
    memset( &args, 0, sizeof( args ) );
    args.structSize = sizeof( args );
    args.nonce = nonce;
    args.nonceSize = CGupPackCrypto::NonceSize;
    args.aad = aad;
    args.aadSize = aadSize;

    const UInt32 sizeBefore = output.GetDataSize();
    CGupPackFormat::PutBytes( output, nonce, CGupPackCrypto::NonceSize );
    if ( !m_instance->Process( GUCEF_CODEC_PROCESS_ENCODE_MESSAGE, plain, plainSize, &args, output ) )
    {
        output.SetDataSize( sizeBefore );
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
