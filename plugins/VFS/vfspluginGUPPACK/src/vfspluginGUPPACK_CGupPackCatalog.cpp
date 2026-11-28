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

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFORMAT_H
#include "vfspluginGUPPACK_CGupPackFormat.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H
#include "vfspluginGUPPACK_CGupPackCrypto.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTRUSTPOLICY_H
#include "vfspluginGUPPACK_CGupPackTrustPolicy.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTRUSTPOLICY_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTRUSTPOLICY_H ? */

#include "vfspluginGUPPACK_CGupPackCatalog.h"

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

static const UInt32 CatalogHeaderSize = 64;
static const UInt32 CatalogEntrySize = 96;

/*-------------------------------------------------------------------------*/

SGupPackCatalogEntry::SGupPackCatalogEntry( void )
    : generation( 0 )
    , minGeneration( 0 )
    , flags( 0 )
{GUCEF_TRACE;

    memset( packId, 0, sizeof( packId ) );
    memset( rootDigest, 0, sizeof( rootDigest ) );
}

/*-------------------------------------------------------------------------*/

CGupPackCatalog::CGupPackCatalog( void )
    : m_channel( 0 )
    , m_catalogVersion( 0 )
    , m_issuedUtcMs( 0 )
    , m_expiresUtcMs( 0 )
    , m_entries()
{GUCEF_TRACE;

    memset( m_titleId, 0, sizeof( m_titleId ) );
}

/*-------------------------------------------------------------------------*/

void CGupPackCatalog::SetTitleId( const UInt8* titleId16 ) { memcpy( m_titleId, titleId16, 16 ); }
void CGupPackCatalog::SetChannel( UInt32 channel ) { m_channel = channel; }
void CGupPackCatalog::SetCatalogVersion( UInt64 version ) { m_catalogVersion = version; }
void CGupPackCatalog::SetValidity( UInt64 issuedUtcMs, UInt64 expiresUtcMs ) { m_issuedUtcMs = issuedUtcMs; m_expiresUtcMs = expiresUtcMs; }
void CGupPackCatalog::AddEntry( const SGupPackCatalogEntry& entry ) { m_entries.push_back( entry ); }
UInt32 CGupPackCatalog::GetEntryCount( void ) const { return (UInt32) m_entries.size(); }
UInt64 CGupPackCatalog::GetCatalogVersion( void ) const { return m_catalogVersion; }
UInt32 CGupPackCatalog::GetChannel( void ) const { return m_channel; }
UInt64 CGupPackCatalog::GetExpiresUtcMs( void ) const { return m_expiresUtcMs; }

/*-------------------------------------------------------------------------*/

void
CGupPackCatalog::MakeStoreKey( const UInt8* titleId16, UInt32 channel, UInt8* key16 )
{GUCEF_TRACE;

    // the records of catalogs and of packs share a store: the key of a catalog cannot be the id of a pack
    CORE::CDynamicBuffer input( true );
    CGupPackFormat::PutBytes( input, "GUPPACK1/catalog", 16 );
    CGupPackFormat::PutBytes( input, titleId16, 16 );
    CGupPackFormat::PutU32( input, channel );
    UInt8 digest[ 32 ];
    CORE::CSha256::Hash( input.GetConstBufferPtr(), input.GetDataSize(), digest );
    memcpy( key16, digest, 16 );
}

/*-------------------------------------------------------------------------*/

static void
MakeCatalogSignatureInput( const void* signedBytes, UInt32 size, CORE::CDynamicBuffer& input )
{
    UInt8 digest[ 32 ];
    CORE::CSha256::Hash( signedBytes, size, digest );
    CGupPackFormat::PutBytes( input, "GUPPACK1-CATALOG-SIG", 21 );      // with its terminator
    CGupPackFormat::PutBytes( input, digest, 32 );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackCatalog::Save( const UInt8* signingSeed32, CORE::CDynamicBuffer& output ) const
{GUCEF_TRACE;

    output.Clear( false );
    CGupPackFormat::PutBytes( output, "GUPCATLG", 8 );
    CGupPackFormat::PutU16( output, CGupPackFormat::FormatMajor );
    CGupPackFormat::PutU16( output, CGupPackFormat::FormatMinor );
    CGupPackFormat::PutU32( output, (UInt32) m_entries.size() );
    CGupPackFormat::PutU32( output, CatalogEntrySize );
    CGupPackFormat::PutU32( output, m_channel );
    CGupPackFormat::PutU64( output, m_catalogVersion );
    CGupPackFormat::PutU64( output, m_issuedUtcMs );
    CGupPackFormat::PutU64( output, m_expiresUtcMs );
    CGupPackFormat::PutBytes( output, m_titleId, 16 );
    for ( size_t i = 0; i < m_entries.size(); ++i )
    {
        const SGupPackCatalogEntry& e = m_entries[ i ];
        CGupPackFormat::PutBytes( output, e.packId, 16 );
        CGupPackFormat::PutU64( output, e.generation );
        CGupPackFormat::PutU64( output, e.minGeneration );
        CGupPackFormat::PutBytes( output, e.rootDigest, 32 );
        CGupPackFormat::PutU32( output, e.flags );
        CGupPackFormat::PutU32( output, 0 );
        CGupPackFormat::PutZeros( output, 24 );
    }

    CORE::CDynamicBuffer input( true );
    MakeCatalogSignatureInput( output.GetConstBufferPtr(), output.GetDataSize(), input );
    UInt8 signature[ 64 ];
    UInt8 publicKey[ 32 ];
    if ( !CGupPackCrypto::SignaturePublicKey( signingSeed32, publicKey ) || !CGupPackCrypto::Sign( signingSeed32, input.GetConstBufferPtr(), input.GetDataSize(), signature ) )
        return false;

    CGupPackFormat::PutU32( output, 1 );
    CGupPackFormat::PutU16( output, 1 );        // Ed25519
    CGupPackFormat::PutU16( output, 0 );
    CGupPackFormat::PutU32( output, 0 );
    UInt8 keyHint[ 32 ];
    CORE::CSha256::Hash( publicKey, 32, keyHint );
    CGupPackFormat::PutBytes( output, keyHint, 32 );
    CGupPackFormat::PutBytes( output, signature, 64 );
    CGupPackFormat::PutZeros( output, 8 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackCatalog::Load( const void* data                         ,
                       UInt32 size                              ,
                       const CGupPackTrustPolicy& policy        ,
                       UInt32 expectedChannel                   ,
                       const UInt8* expectedTitleId16           ,
                       UInt64 nowUtcMs                          ,
                       IGupPackStateStore* store                ,
                       CORE::CString& error                     )
{GUCEF_TRACE;

    m_entries.clear();
    if ( size > (UInt32) MaxSize || size < CatalogHeaderSize + 4 )
    {
        error = "The catalog has a size that a catalog cannot have";
        return false;
    }
    const UInt8* p = static_cast< const UInt8* >( data );
    if ( 0 != memcmp( p, "GUPCATLG", 8 ) )
    {
        error = "This is not a catalog";
        return false;
    }
    if ( CGupPackFormat::ReadU16( p + 8 ) != (UInt16) CGupPackFormat::FormatMajor )
    {
        error = "The catalog is of a version that this reader does not implement";
        return false;
    }
    const UInt32 entryCount = CGupPackFormat::ReadU32( p + 12 );
    const UInt32 entrySize = CGupPackFormat::ReadU32( p + 16 );
    if ( entrySize < CatalogEntrySize || entrySize > 4096 || entryCount > ( size - CatalogHeaderSize - 4 ) / entrySize )
    {
        error = "The entries of the catalog do not fit in it";
        return false;
    }
    const UInt64 signedSize = (UInt64) CatalogHeaderSize + (UInt64) entryCount * entrySize;
    const UInt32 signatureCount = CGupPackFormat::ReadU32( p + signedSize );
    if ( signatureCount == 0 || signatureCount > (UInt32) MaxSignatures || signedSize + 4 + (UInt64) signatureCount * CGupPackFormat::SignatureRecordSize > size )
    {
        error = "The signatures of the catalog do not fit in it";
        return false;
    }

    // the signature comes first: nothing else of the catalog is believed before it is checked
    const UInt32 channel = CGupPackFormat::ReadU32( p + 20 );
    CORE::CDynamicBuffer input( true );
    MakeCatalogSignatureInput( p, (UInt32) signedSize, input );
    UInt32 verified = 0;
    GUCEF::vector< UInt32 > usedAnchors;
    for ( UInt32 s = 0; s < signatureCount; ++s )
    {
        const UInt8* record = p + signedSize + 4 + (size_t) s * CGupPackFormat::SignatureRecordSize;
        if ( CGupPackFormat::ReadU16( record ) != 1 )
            continue;
        for ( UInt32 a = 0; a < policy.GetTrustAnchorCount(); ++a )
        {
            UInt8 anchorKey[ 32 ];
            UInt32 anchorChannel = 0;
            if ( !policy.GetTrustAnchor( a, anchorKey, anchorChannel ) )
                continue;
            if ( anchorChannel != CGupPackTrustPolicy::AnyChannel && anchorChannel != channel )
                continue;
            bool counted = false;
            for ( size_t u = 0; u < usedAnchors.size(); ++u )
                if ( usedAnchors[ u ] == a )
                    counted = true;
            if ( counted )
                continue;
            if ( CGupPackCrypto::Verify( anchorKey, input.GetConstBufferPtr(), input.GetDataSize(), record + 40 ) )
            {
                usedAnchors.push_back( a );
                ++verified;
                break;
            }
        }
    }
    if ( verified == 0 )
    {
        error = "No signature of the catalog verifies against a trust anchor of the policy";
        return false;
    }

    // now what it says can be looked at
    if ( channel != expectedChannel )
    {
        error = "The catalog is of another channel";
        return false;
    }
    if ( 0 != memcmp( p + 48, expectedTitleId16, 16 ) )
    {
        error = "The catalog is of another title";
        return false;
    }
    const UInt64 version = CGupPackFormat::ReadU64( p + 24 );
    const UInt64 expires = CGupPackFormat::ReadU64( p + 40 );
    if ( expires <= nowUtcMs )
    {
        error = "The catalog has expired";
        return false;
    }
    UInt8 key[ 16 ];
    MakeStoreKey( expectedTitleId16, channel, key );
    UInt64 newest = 0;
    if ( GUCEF_NULL != store && store->GetHighWater( key, newest ) && version < newest )
    {
        error = "The catalog is older than a catalog that was seen before";
        return false;
    }

    GUCEF::vector< SGupPackCatalogEntry > entries;
    entries.reserve( entryCount );
    for ( UInt32 i = 0; i < entryCount; ++i )
    {
        const UInt8* r = p + CatalogHeaderSize + (size_t) i * entrySize;
        SGupPackCatalogEntry entry;
        memcpy( entry.packId, r, 16 );
        entry.generation = CGupPackFormat::ReadU64( r + 16 );
        entry.minGeneration = CGupPackFormat::ReadU64( r + 24 );
        memcpy( entry.rootDigest, r + 32, 32 );
        entry.flags = CGupPackFormat::ReadU32( r + 64 );
        if ( 0 != ( entry.flags & ~(UInt32) FlagRevoked ) || entry.minGeneration > entry.generation )
        {
            error = "A row of the catalog is not valid";
            return false;
        }
        for ( size_t e = 0; e < entries.size(); ++e )
            if ( 0 == memcmp( entries[ e ].packId, entry.packId, 16 ) )
            {
                error = "The catalog lists a pack twice";
                return false;
            }
        entries.push_back( entry );
    }

    m_channel = channel;
    m_catalogVersion = version;
    m_issuedUtcMs = CGupPackFormat::ReadU64( p + 32 );
    m_expiresUtcMs = expires;
    memcpy( m_titleId, p + 48, 16 );
    m_entries = entries;
    if ( GUCEF_NULL != store )
        store->RaiseHighWater( key, version );
    return true;
}

/*-------------------------------------------------------------------------*/

const SGupPackCatalogEntry*
CGupPackCatalog::Find( const UInt8* packId16 ) const
{GUCEF_TRACE;

    for ( size_t i = 0; i < m_entries.size(); ++i )
        if ( 0 == memcmp( m_entries[ i ].packId, packId16, 16 ) )
            return &m_entries[ i ];
    return GUCEF_NULL;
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
