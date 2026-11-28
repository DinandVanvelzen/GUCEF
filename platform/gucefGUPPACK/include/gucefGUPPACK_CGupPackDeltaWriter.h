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

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAWRITER_H
#define GUCEF_GUPPACK_CGUPPACKDELTAWRITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAFORMAT_H
#include "gucefGUPPACK_CGupPackDeltaFormat.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAFORMAT_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKSECURITYSETTINGS_H
#include "gucefGUPPACK_CGupPackSecuritySettings.h"
#define GUCEF_GUPPACK_CGUPPACKSECURITYSETTINGS_H
#endif /* GUCEF_GUPPACK_CGUPPACKSECURITYSETTINGS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKVERSIONID_H
#include "gucefGUPPACK_CGupPackVersionId.h"
#define GUCEF_GUPPACK_CGUPPACKVERSIONID_H
#endif /* GUCEF_GUPPACK_CGUPPACKVERSIONID_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAENTRY_H
#include "gucefGUPPACK_CGupPackDeltaEntry.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAENTRY_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAENTRY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKSTRINGPOOL_H
#include "gucefGUPPACK_CGupPackStringPool.h"
#define GUCEF_GUPPACK_CGUPPACKSTRINGPOOL_H
#endif /* GUCEF_GUPPACK_CGUPPACKSTRINGPOOL_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCRYPTO_H
#include "gucefGUPPACK_CGupPackCrypto.h"
#define GUCEF_GUPPACK_CGUPPACKCRYPTO_H
#endif /* GUCEF_GUPPACK_CGUPPACKCRYPTO_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Writes a delta pack (`.guppackdelta`, spec section 14) in one pass: the carried blocks go out as they are added,
 *  the tables, the signed root and the header at the end. The instructions are sorted by path when the pack is
 *  finished, so the output does not depend on the order in which the entries were added.
 *
 *  The writer is the format level of the delta generation: it knows nothing about roots or comparisons.
 *  Usage: configure, Begin(), AddCodec() / AddArchiveType() / AddNewBlock() / AddBlockRef() / AddEntry() in any
 *  order, SetResultIndex() if the result is a signed pack, Finish().
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackDeltaWriter
{
    public:

    /** the output has to be empty and to support writing and seeking. The security settings are copied */
    CGupPackDeltaWriter( CORE::CIOAccess& output, const CGupPackSecuritySettings& security );
    ~CGupPackDeltaWriter();

    /** the version that the delta applies to, and the one that it makes */
    void SetVersions( const CGupPackVersionId& base, const CGupPackVersionId& result );

    /** the blocks of the result are cut by content defined chunking with these sizes; otherwise they are fixed at 1 << blockSizeLog2 */
    void SetChunking( bool contentDefined, UInt32 blockSizeLog2, UInt32 minSize, UInt32 avgSize, UInt32 maxSize );

    /** the carried blocks are sealed with the key of the security settings: the cipher and the key are listed in the delta */
    void SetBlocksEncrypted( bool encrypted );

    void SetCreatorTool( const CORE::CString& creatorTool );

    /** starts the delta: derives the keys and reserves the header. False if the keys cannot be derived or the output cannot be written */
    bool Begin( void );

    /** a row of the codec table of the delta, which the carried blocks and the entries refer to; the same codec gives the same row */
    UInt16 AddCodec( const CORE::CString& family, const CORE::CString& type, const CORE::CString::StringMap& params );

    /** the 1 based ordinal of an archive type in the manifest, for CGupPackDeltaEntry::SetArchiveTypeIdx() */
    UInt16 AddArchiveType( const CORE::CString& archiveType );

    /**
     *  Writes a block that the delta carries, unless it holds the block already.
     *  @param storedBytes the block as the pack stores it: compressed or raw, sealed when the pack is encrypted
     *  @param codecIdx a row of the codec table of the delta, 0xFFFF when stored raw
     *  @param cipherIdx 0 when sealed, else 0xFFFF; the same for keyIdx
     *  @param newBlockIndex the row of the new block table that holds the block
     */
    bool AddNewBlock( const UInt8* blockId32   ,
                      const void* storedBytes  ,
                      UInt32 storedSize        ,
                      UInt32 plainSize         ,
                      UInt16 codecIdx          ,
                      UInt16 cipherIdx         ,
                      UInt16 keyIdx            ,
                      UInt32 flags             ,
                      UInt32& newBlockIndex    );

    /** whether the delta carries the block already, and its row */
    bool FindNewBlock( const UInt8* blockId32, UInt32& newBlockIndex ) const;

    /** a block of the content of an entry of the result: a block that the delta carries, or a block of the base; gives the row of the block reference table */
    UInt32 AddBlockRef( const UInt8* blockId32, UInt32 plainSize, bool carried, UInt32 index );

    /** adds an instruction; its block references are the rows that AddBlockRef() gave */
    bool AddEntry( const CGupPackDeltaEntry& entry );

    /** the signed index of the result, as CGupPackResultIndex::Build() makes it. Only for a result that is a signed pack */
    void SetResultIndex( const CORE::CDynamicBuffer& blob );

    /** writes the tables, the signed root and the header. After this the writer cannot be used any more */
    bool Finish( void );

    bool IsFinished( void ) const;

    /** the size of the delta pack once it is finished */
    UInt64 GetSize( void ) const;

    UInt32 GetNewBlockCount( void ) const;
    UInt32 GetBlockRefCount( void ) const;
    UInt32 GetEntryCount( void ) const;

    /** the root digest of the delta pack that was written, which identifies it. False before Finish() or when not signed */
    bool GetRootDigest( UInt8* digest32 ) const;

    const CORE::CString& GetError( void ) const;

    private:

    CGupPackDeltaWriter( const CGupPackDeltaWriter& src );
    CGupPackDeltaWriter& operator=( const CGupPackDeltaWriter& src );

    struct SBlockKey
    {
        UInt8 id[ 32 ];
        bool operator<( const SBlockKey& other ) const { return memcmp( id, other.id, 32 ) < 0; }
    };

    struct SWrittenSection
    {
        UInt32 typeId;
        UInt32 recordSize;
        UInt32 recordCount;
        UInt64 offset;
        UInt64 size;                /**< stored bytes */
        UInt64 plainSize;
        UInt16 flags;
        UInt16 cipherIdx;
        UInt16 keyIdx;
        UInt8 digest[ 32 ];
    };

    typedef GUCEF::map< SBlockKey, UInt32 >         TBlockMap;
    typedef GUCEF::vector< CGupPackDeltaEntry >     TEntryVector;
    typedef GUCEF::vector< SWrittenSection >        TSectionVector;
    typedef GUCEF::vector< CORE::CString >          TStringVector;

    bool Fail( const CORE::CString& message );
    bool WriteBytes( const void* data, UInt64 size );
    bool PadToAlignment( UInt64 alignment );
    bool WriteSection( UInt32 typeId, const CORE::CDynamicBuffer& content, UInt32 recordSize, UInt32 recordCount, bool protect );

    private:

    CORE::CIOAccess& m_output;
    CGupPackSecuritySettings m_security;
    CGupPackVersionId m_base;
    CGupPackVersionId m_result;
    bool m_contentDefined;
    UInt32 m_blockSizeLog2;
    UInt32 m_cdcMin;
    UInt32 m_cdcAvg;
    UInt32 m_cdcMax;
    bool m_blocksEncrypted;
    CORE::CString m_creatorTool;
    bool m_begun;
    bool m_finished;
    CORE::CString m_error;
    UInt64 m_pos;
    UInt64 m_dataSize;
    SGupPackKeySet m_keys;
    bool m_protect;

    CGupPackStringPool m_strings;
    CORE::CDynamicBuffer m_codecTable;
    GUCEF::map< CORE::CString, UInt16 > m_codecKeys;
    UInt32 m_codecCount;
    TStringVector m_archiveTypes;
    CORE::CDynamicBuffer m_newBlocks;
    UInt32 m_newBlockCount;
    TBlockMap m_newBlockIndex;
    CORE::CDynamicBuffer m_blockRefs;
    UInt32 m_blockRefCount;
    TEntryVector m_entries;
    CORE::CDynamicBuffer m_resultIndex;
    TSectionVector m_written;
    UInt8 m_rootDigest[ 32 ];
    bool m_haveRootDigest;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKDELTAWRITER_H ? */
