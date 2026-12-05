/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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
#include <algorithm>

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_CORECODECTYPES_H
#include "gucefCORE_CoreCodecTypes.h"
#define GUCEF_CORE_CORECODECTYPES_H
#endif /* GUCEF_CORE_CORECODECTYPES_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#include "gucefGUPPACK_CGupPackRootVersion.h"
#define GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#endif /* GUCEF_GUPPACK_CGUPPACKROOTVERSION_H ? */

#include "gucefGUPPACK_CGupPackDeltaWriter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
AppendTlv( CORE::CDynamicBuffer& buffer, UInt16 type, bool critical, const void* value, UInt32 length )
{
    CGupPackFormat::PutU16( buffer, type );
    CGupPackFormat::PutU16( buffer, critical ? 1 : 0 );
    CGupPackFormat::PutU32( buffer, length );
    CGupPackFormat::PutBytes( buffer, value, length );
}

/*-------------------------------------------------------------------------*/

namespace {

bool
EntryNameLess( const CGupPackDeltaEntry& a, const CGupPackDeltaEntry& b )
{
    return CGupPackRootVersion::ComparePaths( a.GetName(), b.GetName() ) < 0;
}

}

/*-------------------------------------------------------------------------*/

CGupPackDeltaWriter::CGupPackDeltaWriter( CORE::CIOAccess& output, const CGupPackSecuritySettings& security )
    : m_output( output )
    , m_security( security )
    , m_base()
    , m_result()
    , m_contentDefined( false )
    , m_blockSizeLog2( CGupPackFormat::DefaultBlockSizeLog2 )
    , m_cdcMin( 0 )
    , m_cdcAvg( 0 )
    , m_cdcMax( 0 )
    , m_blocksEncrypted( false )
    , m_creatorTool( "guppack delta" )
    , m_begun( false )
    , m_finished( false )
    , m_error()
    , m_pos( 0 )
    , m_dataSize( 0 )
    , m_keys()
    , m_protect( false )
    , m_strings()
    , m_codecTable( true )
    , m_codecKeys()
    , m_codecCount( 0 )
    , m_archiveTypes()
    , m_newBlocks( true )
    , m_newBlockCount( 0 )
    , m_newBlockIndex()
    , m_blockRefs( true )
    , m_blockRefCount( 0 )
    , m_entries()
    , m_resultIndex( true )
    , m_written()
    , m_haveRootDigest( false )
{GUCEF_TRACE;

    memset( m_rootDigest, 0, sizeof( m_rootDigest ) );
}

/*-------------------------------------------------------------------------*/

CGupPackDeltaWriter::~CGupPackDeltaWriter()
{GUCEF_TRACE;

    m_security.Wipe();
    m_keys.Wipe();
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaWriter::SetVersions( const CGupPackVersionId& base, const CGupPackVersionId& result )
{GUCEF_TRACE;

    m_base = base;
    m_result = result;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaWriter::SetChunking( bool contentDefined, UInt32 blockSizeLog2, UInt32 minSize, UInt32 avgSize, UInt32 maxSize )
{GUCEF_TRACE;

    m_contentDefined = contentDefined;
    m_blockSizeLog2 = blockSizeLog2;
    m_cdcMin = minSize;
    m_cdcAvg = avgSize;
    m_cdcMax = maxSize;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaWriter::SetBlocksEncrypted( bool encrypted )
{GUCEF_TRACE;

    m_blocksEncrypted = encrypted;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaWriter::SetCreatorTool( const CORE::CString& creatorTool )
{GUCEF_TRACE;

    m_creatorTool = creatorTool;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaWriter::Fail( const CORE::CString& message )
{GUCEF_TRACE;

    if ( m_error.IsNULLOrEmpty() )
        m_error = message;
    return false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackDeltaWriter::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaWriter::IsFinished( void ) const
{GUCEF_TRACE;

    return m_finished;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackDeltaWriter::GetSize( void ) const
{GUCEF_TRACE;

    return m_pos;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaWriter::GetNewBlockCount( void ) const
{GUCEF_TRACE;

    return m_newBlockCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaWriter::GetBlockRefCount( void ) const
{GUCEF_TRACE;

    return m_blockRefCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaWriter::GetEntryCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaWriter::GetRootDigest( UInt8* digest32 ) const
{GUCEF_TRACE;

    if ( !m_haveRootDigest )
        return false;
    memcpy( digest32, m_rootDigest, 32 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaWriter::WriteBytes( const void* data, UInt64 size )
{GUCEF_TRACE;

    const UInt8* bytes = static_cast< const UInt8* >( data );
    while ( size > 0 )
    {
        const UInt32 chunk = size > 0x40000000ull ? 0x40000000u : (UInt32) size;
        if ( chunk != m_output.Write( bytes, 1, chunk ) )
            return Fail( "The output of the delta pack cannot be written" );
        bytes += chunk;
        size -= chunk;
        m_pos += chunk;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaWriter::PadToAlignment( UInt64 alignment )
{GUCEF_TRACE;

    const UInt64 padding = CGupPackFormat::AlignUp( m_pos, alignment ) - m_pos;
    if ( padding == 0 )
        return true;
    UInt8 zeros[ 16 ];
    memset( zeros, 0, sizeof( zeros ) );
    return WriteBytes( zeros, padding );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaWriter::Begin( void )
{GUCEF_TRACE;

    if ( m_begun )
        return Fail( "The delta pack was begun already" );
    m_begun = true;

    if ( !m_base.IsKnown() || !m_result.IsKnown() )
        return Fail( "The delta pack needs the identity of the base and of the result" );
    if ( !m_base.IsSamePack( m_result ) )
        return Fail( "The base and the result of a delta pack have to be versions of the same pack" );

    if ( m_security.GetProtectSections() )
    {
        if ( !CGupPackCrypto::DeriveKeys( m_security.GetContentKey(), m_result.GetTitleId(), m_security.GetKeyId(), m_security.GetContentDomainId(),
                                          m_security.GetKeyGeneration(), CGupPackCrypto::CipherTypeName(), m_keys ) )
            return Fail( "The keys of the delta pack cannot be derived: is there a hkdf and an xchacha20-poly1305 implementation?" );
        m_protect = true;
        m_security.WipeContentKey();
    }
    else if ( m_blocksEncrypted )
    {
        // the carried blocks are sealed already; the key is only named
        m_security.WipeContentKey();
    }

    UInt8 header[ CGupPackDeltaFormat::HeaderSize ];
    memset( header, 0, sizeof( header ) );
    if ( !WriteBytes( header, sizeof( header ) ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt16
CGupPackDeltaWriter::AddCodec( const CORE::CString& family, const CORE::CString& type, const CORE::CString::StringMap& params )
{GUCEF_TRACE;

    CORE::CString key = family + "/" + type + "|";
    for ( CORE::CString::StringMap::const_iterator i = params.begin(); i != params.end(); ++i )
        key += (*i).first + "=" + (*i).second + ";";
    GUCEF::map< CORE::CString, UInt16 >::const_iterator found = m_codecKeys.find( key );
    if ( found != m_codecKeys.end() )
        return (*found).second;

    const UInt32 familyOffset = m_strings.AddString( family );
    const UInt32 typeOffset = m_strings.AddString( type );
    UInt32 paramsSize = 0;
    const UInt32 paramsOffset = m_strings.AddParams( params, paramsSize );
    CGupPackFormat::PutU32( m_codecTable, familyOffset );
    CGupPackFormat::PutU32( m_codecTable, typeOffset );
    CGupPackFormat::PutU32( m_codecTable, paramsOffset );
    CGupPackFormat::PutU32( m_codecTable, paramsSize );
    CGupPackFormat::PutU32( m_codecTable, 1 );      // the codec supports block scope
    CGupPackFormat::PutU32( m_codecTable, 0 );
    const UInt16 index = (UInt16) m_codecCount;
    ++m_codecCount;
    m_codecKeys[ key ] = index;
    return index;
}

/*-------------------------------------------------------------------------*/

UInt16
CGupPackDeltaWriter::AddArchiveType( const CORE::CString& archiveType )
{GUCEF_TRACE;

    for ( size_t i = 0; i < m_archiveTypes.size(); ++i )
        if ( m_archiveTypes[ i ] == archiveType )
            return (UInt16) ( i + 1 );
    m_archiveTypes.push_back( archiveType );
    return (UInt16) m_archiveTypes.size();
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaWriter::FindNewBlock( const UInt8* blockId32, UInt32& newBlockIndex ) const
{GUCEF_TRACE;

    SBlockKey key;
    memcpy( key.id, blockId32, 32 );
    TBlockMap::const_iterator i = m_newBlockIndex.find( key );
    if ( i == m_newBlockIndex.end() )
        return false;
    newBlockIndex = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaWriter::AddNewBlock( const UInt8* blockId32   ,
                                  const void* storedBytes  ,
                                  UInt32 storedSize        ,
                                  UInt32 plainSize         ,
                                  UInt16 codecIdx          ,
                                  UInt16 cipherIdx         ,
                                  UInt16 keyIdx            ,
                                  UInt32 flags             ,
                                  UInt32& newBlockIndex    )
{GUCEF_TRACE;

    if ( !m_begun || m_finished || !m_error.IsNULLOrEmpty() )
        return false;
    if ( FindNewBlock( blockId32, newBlockIndex ) )
        return true;
    if ( m_newBlockCount >= (UInt32) CGupPackDeltaFormat::MaxNewBlockCount )
        return Fail( "The delta pack carries too many blocks" );

    CGupPackFormat::PutBytes( m_newBlocks, blockId32, 32 );
    CGupPackFormat::PutU32( m_newBlocks, storedSize );
    CGupPackFormat::PutU32( m_newBlocks, plainSize );
    CGupPackFormat::PutU16( m_newBlocks, codecIdx );
    CGupPackFormat::PutU16( m_newBlocks, cipherIdx );
    CGupPackFormat::PutU16( m_newBlocks, keyIdx );
    CGupPackFormat::PutU16( m_newBlocks, CGupPackFormat::NoIndex16 );
    CGupPackFormat::PutU32( m_newBlocks, flags );
    CGupPackFormat::PutU32( m_newBlocks, 0 );
    CGupPackFormat::PutU64( m_newBlocks, m_dataSize );

    if ( storedSize > 0 && !WriteBytes( storedBytes, storedSize ) )
        return false;
    m_dataSize += storedSize;

    SBlockKey key;
    memcpy( key.id, blockId32, 32 );
    newBlockIndex = m_newBlockCount;
    m_newBlockIndex[ key ] = newBlockIndex;
    ++m_newBlockCount;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CGupPackDeltaWriter::AddBlockRef( const UInt8* blockId32, UInt32 plainSize, bool carried, UInt32 index )
{GUCEF_TRACE;

    CGupPackFormat::PutBytes( m_blockRefs, blockId32, 32 );
    CGupPackFormat::PutU32( m_blockRefs, plainSize );
    CGupPackFormat::PutU32( m_blockRefs, carried ? (UInt32) CGupPackDeltaFormat::BlockRefNew : 0 );
    CGupPackFormat::PutU32( m_blockRefs, index );
    CGupPackFormat::PutU32( m_blockRefs, 0 );
    return m_blockRefCount++;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaWriter::AddEntry( const CGupPackDeltaEntry& entry )
{GUCEF_TRACE;

    if ( !m_begun || m_finished || !m_error.IsNULLOrEmpty() )
        return false;
    if ( !CGupPackFormat::IsCanonicalPath( entry.GetName() ) )
        return Fail( "The name of an instruction is not a canonical path: " + entry.GetName() );
    if ( m_entries.size() >= (size_t) CGupPackDeltaFormat::MaxEntryCount )
        return Fail( "The delta pack has too many instructions" );
    m_entries.push_back( entry );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaWriter::SetResultIndex( const CORE::CDynamicBuffer& blob )
{GUCEF_TRACE;

    m_resultIndex = blob;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaWriter::WriteSection( UInt32 typeId, const CORE::CDynamicBuffer& content, UInt32 recordSize, UInt32 recordCount, bool protect )
{GUCEF_TRACE;

    if ( !PadToAlignment( 8 ) )
        return false;
    SWrittenSection section;
    section.typeId = typeId;
    section.recordSize = recordSize;
    section.recordCount = recordCount;
    section.offset = m_pos;
    section.plainSize = content.GetDataSize();
    section.flags = 0;
    section.cipherIdx = CGupPackFormat::NoIndex16;
    section.keyIdx = CGupPackFormat::NoIndex16;

    // a protected section is sealed with its identity as associated data, so that it cannot be moved to another delta or to a pack
    CORE::CDynamicBuffer sealed( true );
    const CORE::CDynamicBuffer* stored = &content;
    if ( protect && m_protect )
    {
        CORE::CDynamicBuffer aad( true );
        CGupPackCrypto::MakeSectionAad( aad, m_keys, m_result.GetPackId(), m_result.GetGeneration(), typeId, 1, recordSize );
        if ( !CGupPackCrypto::Seal( m_keys.sectionKey, m_keys.blockSivKey, aad.GetConstBufferPtr(), aad.GetDataSize(),
                                    content.GetConstBufferPtr(), content.GetDataSize(), sealed ) )
            return Fail( "A section cannot be sealed" );
        stored = &sealed;
        section.flags |= CGupPackFormat::SectionFlagProtected;
        section.cipherIdx = 0;
        section.keyIdx = 0;
    }
    section.size = stored->GetDataSize();
    CORE::CSha256::Hash( stored->GetConstBufferPtr(), stored->GetDataSize(), section.digest );
    if ( stored->GetDataSize() > 0 && !WriteBytes( stored->GetConstBufferPtr(), stored->GetDataSize() ) )
        return false;
    m_written.push_back( section );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaWriter::Finish( void )
{GUCEF_TRACE;

    if ( !m_begun || m_finished )
        return Fail( "The delta pack is not begun or is finished" );
    if ( !m_error.IsNULLOrEmpty() )
        return false;
    m_finished = true;

    // the instructions in the order of their paths; a path occurs once
    std::sort( m_entries.begin(), m_entries.end(), EntryNameLess );
    for ( size_t i = 0; i < m_entries.size(); ++i )
    {
        const CGupPackDeltaEntry& entry = m_entries[ i ];
        if ( i > 0 && 0 == CGupPackRootVersion::ComparePaths( m_entries[ i - 1 ].GetName(), entry.GetName() ) )
            return Fail( "The delta pack has two instructions for the path " + entry.GetName() );
        if ( (UInt64) entry.GetFirstBlockRef() + entry.GetBlockRefCount() > m_blockRefCount )
            return Fail( "An instruction refers to blocks that the delta pack does not have: " + entry.GetName() );
    }

    CORE::CDynamicBuffer names( true );
    CORE::CDynamicBuffer extensions( true );
    CORE::CDynamicBuffer entryTable( true );
    for ( size_t i = 0; i < m_entries.size(); ++i )
    {
        const CGupPackDeltaEntry& entry = m_entries[ i ];
        const UInt32 nameOffset = names.GetDataSize();
        const UInt32 nameSize = CGupPackFormat::ByteLength( entry.GetName() );
        CGupPackFormat::PutU16( names, (UInt16) nameSize );
        CGupPackFormat::PutBytes( names, entry.GetName().C_String(), nameSize );
        const UInt32 extOffset = extensions.GetDataSize();
        if ( entry.GetExtensions().GetDataSize() > 0 )
            CGupPackFormat::PutBytes( extensions, entry.GetExtensions().GetConstBufferPtr(), entry.GetExtensions().GetDataSize() );

        CGupPackFormat::PutU32( entryTable, nameOffset );
        CGupPackFormat::PutU8( entryTable, (UInt8) entry.GetOperation() );
        CGupPackFormat::PutU8( entryTable, entry.GetDirectory() ? 1 : 0 );
        UInt16 flags = 0;
        if ( entry.GetExplicitDirectory() )
            flags |= CGupPackDeltaFormat::EntryFlagExplicitDirectory;
        if ( entry.GetHasContentDigest() )
            flags |= CGupPackDeltaFormat::EntryFlagHasContentDigest;
        CGupPackFormat::PutU16( entryTable, flags );
        CGupPackFormat::PutU32( entryTable, entry.GetResultEntryFlags() );
        CGupPackFormat::PutU32( entryTable, entry.GetFirstBlockRef() );
        CGupPackFormat::PutU32( entryTable, entry.GetBlockRefCount() );
        CGupPackFormat::PutU32( entryTable, entry.GetOffsetInFirstBlock() );
        CGupPackFormat::PutU64( entryTable, entry.GetResultSize() );
        CGupPackFormat::PutU64( entryTable, entry.GetBaseSize() );
        CGupPackFormat::PutU32( entryTable, entry.GetExtensions().GetDataSize() > 0 ? extOffset : 0 );
        CGupPackFormat::PutU32( entryTable, entry.GetExtensions().GetDataSize() );
        CGupPackFormat::PutU16( entryTable, entry.GetCodecIdx() );
        CGupPackFormat::PutU16( entryTable, entry.GetArchiveTypeIdx() );
        CGupPackFormat::PutU32( entryTable, 0 );
        if ( entry.GetHasContentDigest() )
            CGupPackFormat::PutBytes( entryTable, entry.GetContentDigest(), 32 );
        else
            CGupPackFormat::PutZeros( entryTable, 32 );
    }

    // the cipher and the key that the sealed blocks and sections use
    CORE::CDynamicBuffer cipherTable( true );
    CORE::CDynamicBuffer keyTable( true );
    const bool keyListed = m_blocksEncrypted || m_protect;
    if ( keyListed )
    {
        CGupPackFormat::PutU32( cipherTable, m_strings.AddString( CORE::CoreCodecTypes::EncryptionCodec ) );
        CGupPackFormat::PutU32( cipherTable, m_strings.AddString( CGupPackCrypto::CipherTypeName() ) );
        CGupPackFormat::PutU32( cipherTable, CGupPackFormat::NoOffset32 );
        CGupPackFormat::PutU32( cipherTable, 0 );
        CGupPackFormat::PutU32( cipherTable, 0 );
        CGupPackFormat::PutU32( cipherTable, 0 );
        CGupPackFormat::PutBytes( keyTable, m_security.GetKeyId(), 16 );
        CGupPackFormat::PutBytes( keyTable, m_security.GetContentDomainId(), 16 );
        CGupPackFormat::PutU32( keyTable, m_security.GetKeyGeneration() );
        CGupPackFormat::PutU16( keyTable, 0 );
        CGupPackFormat::PutU16( keyTable, 0 );
        CGupPackFormat::PutU32( keyTable, 0 );
        CGupPackFormat::PutU32( keyTable, 0 );
    }

    CORE::CDynamicBuffer manifest( true );
    {
        // the versions that the delta connects: the kind of the identity and its digest
        UInt8 version[ 36 ];
        CGupPackFormat::WriteU32( version, (UInt32) m_base.GetKind() );
        memcpy( version + 4, m_base.GetDigest(), 32 );
        AppendTlv( manifest, CGupPackDeltaFormat::ManifestBaseVersion, true, version, 36 );
        CGupPackFormat::WriteU32( version, (UInt32) m_result.GetKind() );
        memcpy( version + 4, m_result.GetDigest(), 32 );
        AppendTlv( manifest, CGupPackDeltaFormat::ManifestResultVersion, true, version, 36 );
    }
    AppendTlv( manifest, CGupPackFormat::ManifestCreatorTool, false, m_creatorTool.C_String(), CGupPackFormat::ByteLength( m_creatorTool ) );
    {
        const UInt8 mode = m_contentDefined ? 1 : 0;
        AppendTlv( manifest, CGupPackFormat::ManifestChunkingMode, true, &mode, 1 );
        const UInt8 log2 = (UInt8) m_blockSizeLog2;
        AppendTlv( manifest, CGupPackFormat::ManifestNominalBlockSizeLog2, false, &log2, 1 );
        if ( m_contentDefined )
        {
            UInt8 sizes[ 12 ];
            CGupPackFormat::WriteU32( sizes, m_cdcMin );
            CGupPackFormat::WriteU32( sizes + 4, m_cdcAvg );
            CGupPackFormat::WriteU32( sizes + 8, m_cdcMax );
            AppendTlv( manifest, CGupPackFormat::ManifestCdcSizes, false, sizes, 12 );
        }
        AppendTlv( manifest, CGupPackFormat::ManifestHashAlgorithm, true, "sha256", 6 );
        for ( size_t i = 0; i < m_archiveTypes.size(); ++i )
            AppendTlv( manifest, CGupPackFormat::ManifestArchiveType, true, m_archiveTypes[ i ].C_String(), CGupPackFormat::ByteLength( m_archiveTypes[ i ] ) );
    }

    const bool hasResultIndex = m_resultIndex.GetDataSize() > 0;
    if ( !WriteSection( CGupPackDeltaFormat::SectionTypeManifest, manifest, 0, 0, false ) ||
         !WriteSection( CGupPackDeltaFormat::SectionTypeStringTable, m_strings.GetBuffer(), 0, 0, false ) ||
         !WriteSection( CGupPackDeltaFormat::SectionTypeCodecTable, m_codecTable, CGupPackFormat::CodecRecordSize, m_codecCount, false ) ||
         !WriteSection( CGupPackDeltaFormat::SectionTypeCipherTable, cipherTable, CGupPackFormat::CipherRecordSize, keyListed ? 1 : 0, false ) ||
         !WriteSection( CGupPackDeltaFormat::SectionTypeKeyTable, keyTable, CGupPackFormat::KeyRecordSize, keyListed ? 1 : 0, false ) ||
         !WriteSection( CGupPackDeltaFormat::SectionTypeEntryTable, entryTable, CGupPackDeltaFormat::EntryRecordSize, (UInt32) m_entries.size(), true ) ||
         !WriteSection( CGupPackDeltaFormat::SectionTypeBlockRefTable, m_blockRefs, CGupPackDeltaFormat::BlockRefRecordSize, m_blockRefCount, false ) ||
         !WriteSection( CGupPackDeltaFormat::SectionTypeNewBlockTable, m_newBlocks, CGupPackDeltaFormat::NewBlockRecordSize, m_newBlockCount, false ) ||
         !WriteSection( CGupPackDeltaFormat::SectionTypeNameTable, names, 0, 0, true ) ||
         !WriteSection( CGupPackDeltaFormat::SectionTypeEntryExtensions, extensions, 0, 0, true ) )
        return false;
    if ( hasResultIndex && !WriteSection( CGupPackDeltaFormat::SectionTypeResultIndex, m_resultIndex, 0, 0, false ) )
        return false;

    UInt64 compat = 0;
    UInt64 incompat = 0;
    if ( m_security.GetSign() )
        compat |= CGupPackFormat::Bit( CGupPackDeltaFormat::CompatSigned );
    if ( hasResultIndex )
        compat |= CGupPackFormat::Bit( CGupPackDeltaFormat::CompatResultIndex );
    if ( m_protect )
        incompat |= CGupPackFormat::Bit( CGupPackDeltaFormat::IncompatProtectedSections );
    if ( m_blocksEncrypted )
        incompat |= CGupPackFormat::Bit( CGupPackDeltaFormat::IncompatEncryptedBlocks );
    if ( m_contentDefined )
        incompat |= CGupPackFormat::Bit( CGupPackDeltaFormat::IncompatVariableBlocks );

    // the signed root binds the sections, and the signature binds the root (spec section 14.5)
    if ( m_security.GetSign() )
    {
        CORE::CDynamicBuffer root( true );
        CGupPackFormat::PutBytes( root, CGupPackDeltaFormat::RootLabel(), 16 );
        CGupPackFormat::PutU32( root, 1 );
        CGupPackFormat::PutU32( root, (UInt32) m_written.size() );
        CGupPackFormat::PutU16( root, CGupPackDeltaFormat::FormatMajor );
        CGupPackFormat::PutU16( root, CGupPackDeltaFormat::FormatMinor );
        CGupPackFormat::PutU32( root, CGupPackDeltaFormat::HeaderSize );
        CGupPackFormat::PutU64( root, compat );
        CGupPackFormat::PutU64( root, incompat );
        CGupPackFormat::PutBytes( root, m_result.GetPackId(), 16 );
        CGupPackFormat::PutBytes( root, m_result.GetTitleId(), 16 );
        CGupPackFormat::PutU64( root, m_base.GetGeneration() );
        CGupPackFormat::PutU64( root, m_result.GetGeneration() );
        CGupPackFormat::PutU32( root, m_security.GetChannel() );
        CGupPackFormat::PutU32( root, m_security.GetClaimedProfile() );

        // the rows are sorted by type id, whatever the order in which the sections were written
        GUCEF::vector< size_t > rowOrder;
        for ( size_t i = 0; i < m_written.size(); ++i )
        {
            size_t at = rowOrder.size();
            while ( at > 0 && m_written[ rowOrder[ at - 1 ] ].typeId > m_written[ i ].typeId )
                --at;
            rowOrder.insert( rowOrder.begin() + at, i );
        }
        for ( size_t r = 0; r < rowOrder.size(); ++r )
        {
            const SWrittenSection& w = m_written[ rowOrder[ r ] ];
            const bool critical = w.typeId != (UInt32) CGupPackDeltaFormat::SectionTypeResultIndex;
            const UInt16 flags = (UInt16) ( ( critical ? CGupPackFormat::SectionFlagCritical : 0 ) | CGupPackFormat::SectionFlagSigned | w.flags );
            CGupPackFormat::PutU32( root, w.typeId );
            CGupPackFormat::PutU16( root, 1 );
            CGupPackFormat::PutU16( root, flags );
            CGupPackFormat::PutU32( root, w.recordSize );
            CGupPackFormat::PutU32( root, w.recordCount );
            CGupPackFormat::PutU64( root, w.size );
            CGupPackFormat::PutU64( root, w.plainSize );
            CGupPackFormat::PutU16( root, CGupPackFormat::NoIndex16 );
            CGupPackFormat::PutU16( root, w.cipherIdx );
            CGupPackFormat::PutU16( root, w.keyIdx );
            CGupPackFormat::PutU16( root, 0 );
            CGupPackFormat::PutBytes( root, w.digest, 32 );
        }

        CORE::CSha256::Hash( root.GetConstBufferPtr(), root.GetDataSize(), m_rootDigest );
        m_haveRootDigest = true;

        UInt8 signatureInput[ 64 ];
        const UInt32 signatureInputSize = CGupPackDeltaFormat::MakeSignatureInput( m_rootDigest, signatureInput );
        UInt8 signature[ 64 ];
        UInt8 publicKey[ 32 ];
        if ( GUCEF_NULL != m_security.GetSigner() )
        {
            if ( !m_security.GetSigner()->Sign( signatureInput, signatureInputSize, signature, publicKey ) )
                return Fail( "The signer did not sign the delta pack" );
        }
        else
        {
            if ( !CGupPackCrypto::SignaturePublicKey( m_security.GetSigningSeed(), publicKey ) ||
                 !CGupPackCrypto::Sign( m_security.GetSigningSeed(), signatureInput, signatureInputSize, signature ) )
                return Fail( "The delta pack cannot be signed: is there an ed25519 codec?" );
        }

        CORE::CDynamicBuffer signatureTable( true );
        CGupPackFormat::PutU16( signatureTable, 1 );    // Ed25519
        CGupPackFormat::PutU16( signatureTable, 0 );
        CGupPackFormat::PutU32( signatureTable, 0 );
        UInt8 keyHint[ 32 ];
        CORE::CSha256::Hash( publicKey, 32, keyHint );
        CGupPackFormat::PutBytes( signatureTable, keyHint, 32 );
        CGupPackFormat::PutBytes( signatureTable, signature, 64 );
        CGupPackFormat::PutZeros( signatureTable, 8 );

        if ( !WriteSection( CGupPackDeltaFormat::SectionTypeRoot, root, 0, 0, false ) ||
             !WriteSection( CGupPackDeltaFormat::SectionTypeSignatureTable, signatureTable, CGupPackFormat::SignatureRecordSize, 1, false ) )
            return false;
    }

    // the section table
    if ( !PadToAlignment( 8 ) )
        return false;
    const UInt64 tableOffset = m_pos;
    CORE::CDynamicBuffer table( true );
    for ( size_t i = 0; i < m_written.size(); ++i )
    {
        const SWrittenSection& s = m_written[ i ];
        const bool critical = s.typeId != (UInt32) CGupPackDeltaFormat::SectionTypeResultIndex;
        const bool signedSection = m_security.GetSign() && s.typeId != (UInt32) CGupPackDeltaFormat::SectionTypeRoot && s.typeId != (UInt32) CGupPackDeltaFormat::SectionTypeSignatureTable;
        CGupPackFormat::PutU32( table, s.typeId );
        CGupPackFormat::PutU16( table, 1 );
        CGupPackFormat::PutU16( table, (UInt16) ( ( critical ? CGupPackFormat::SectionFlagCritical : 0 ) | ( signedSection ? CGupPackFormat::SectionFlagSigned : 0 ) | s.flags ) );
        CGupPackFormat::PutU32( table, s.recordSize );
        CGupPackFormat::PutU32( table, s.recordCount );
        CGupPackFormat::PutU64( table, s.offset );
        CGupPackFormat::PutU64( table, s.size );
        CGupPackFormat::PutU64( table, s.plainSize );
        CGupPackFormat::PutU16( table, CGupPackFormat::NoIndex16 );
        CGupPackFormat::PutU16( table, s.cipherIdx );
        CGupPackFormat::PutU16( table, s.keyIdx );
        CGupPackFormat::PutU16( table, 0 );
    }
    if ( !WriteBytes( table.GetConstBufferPtr(), table.GetDataSize() ) )
        return false;

    // the header goes at the start
    UInt8 header[ CGupPackDeltaFormat::HeaderSize ];
    memset( header, 0, sizeof( header ) );
    memcpy( header, CGupPackDeltaFormat::Magic(), 8 );
    CGupPackFormat::WriteU16( header + 8, CGupPackDeltaFormat::FormatMajor );
    CGupPackFormat::WriteU16( header + 10, CGupPackDeltaFormat::FormatMinor );
    CGupPackFormat::WriteU32( header + 12, CGupPackDeltaFormat::HeaderSize );
    CGupPackFormat::WriteU32( header + 16, (UInt32) CGupPackFormat::EndianCheck );
    CGupPackFormat::WriteU64( header + 24, compat );
    CGupPackFormat::WriteU64( header + 32, incompat );
    memcpy( header + 40, m_result.GetPackId(), 16 );
    memcpy( header + 56, m_result.GetTitleId(), 16 );
    CGupPackFormat::WriteU64( header + 72, m_base.GetGeneration() );
    CGupPackFormat::WriteU64( header + 80, m_result.GetGeneration() );
    CGupPackFormat::WriteU64( header + 88, tableOffset );
    CGupPackFormat::WriteU32( header + 96, (UInt32) m_written.size() );
    CGupPackFormat::WriteU32( header + 100, CGupPackFormat::SectionEntryMinSize );
    CGupPackFormat::WriteU64( header + 104, CGupPackDeltaFormat::HeaderSize );
    CGupPackFormat::WriteU64( header + 112, m_dataSize );
    CGupPackFormat::WriteU32( header + 20, 0 );
    CGupPackFormat::WriteU32( header + 20, CGupPackFormat::Crc32( header, sizeof( header ) ) );

    if ( 0 != m_output.Setpos( 0 ) || sizeof( header ) != m_output.Write( header, 1, sizeof( header ) ) )
        return Fail( "The header of the delta pack cannot be written" );
    m_output.Flush();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
