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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKINDEX_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKINDEX_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFORMAT_H
#include "vfspluginGUPPACK_CGupPackFormat.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKDECODER_H
#include "vfspluginGUPPACK_CGupPackDecoder.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKDECODER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKDECODER_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H
#include "vfspluginGUPPACK_CGupPackCrypto.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTRUSTPOLICY_H
#include "vfspluginGUPPACK_CGupPackTrustPolicy.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTRUSTPOLICY_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKTRUSTPOLICY_H ? */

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The header of a pack (spec section 3.2) */
struct SGupPackHeader
{
    UInt16 formatMajor;
    UInt16 formatMinor;
    UInt32 headerSize;
    UInt32 wordCount;               /**< 1 + extWordCount */
    UInt64 compat[ 4 ];
    UInt64 roCompat[ 4 ];
    UInt64 incompat[ 4 ];
    UInt8 packId[ 16 ];
    UInt8 titleId[ 16 ];
    UInt64 generation;
    UInt64 sectionTableOffset;
    UInt32 sectionCount;
    UInt32 sectionEntrySize;
    UInt8 blockAlignmentLog2;
    UInt8 viewGranularityLog2;
    UInt8 layout;
    UInt8 extWordCount;
    UInt64 localStateOffset;
    UInt64 localStateSize;
};

/** One entry of the section table (spec section 3.3) */
struct SGupPackSectionEntry
{
    UInt32 typeId;
    UInt16 sectionVersion;
    UInt16 flags;
    UInt32 recordSize;
    UInt32 recordCount;
    UInt64 offset;
    UInt64 storedSize;
    UInt64 plainSize;
    UInt16 codecIdx;
    UInt16 cipherIdx;
    UInt16 keyIdx;
};

/** One row of the BlockTable (spec section 4.10) */
struct SGupPackBlock
{
    UInt8 blockId[ 32 ];
    UInt32 storedSize;
    UInt32 plainSize;
    UInt16 codecIdx;
    UInt16 cipherIdx;
    UInt16 keyIdx;
    UInt16 dictIdx;
    UInt32 flags;
};

/** One row of the EntryTable (spec section 4.11) */
struct SGupPackEntry
{
    UInt8 pathTag[ 16 ];
    UInt32 firstBlock;
    UInt32 blockCount;
    UInt32 offsetInFirstBlock;
    UInt32 flags;
    UInt64 size;
    UInt32 nameOffset;
    UInt32 metadataIdx;
    UInt32 extOffset;
    UInt32 extSize;
    UInt16 archiveTypeIdx;
    UInt16 codecIdx;
};

/** Where a block lies: the volume and the offset in it (the location map of the LocalState) */
struct SGupPackBlockLocation
{
    UInt32 volumeIndex;
    UInt64 offset;
};

/** A row of the VolumeTable: a volume file of a pack in the split layout */
struct SGupPackVolume
{
    UInt32 flags;
    UInt64 maxSize;
    UInt8 volumeId[ 16 ];
    UInt64 requiredSize;        /**< the end of the last block that the location map places in the volume, 0 = no block */
};

/** The limits that a reader applies to a pack (spec section 7.7), the defaults are those of the specification */
struct SGupPackLimits
{
    SGupPackLimits( void )
        : maxEntries( 4194304 )
        , maxBlocks( 16777216 )
        , maxSectionPlainSize( (UInt64) 1024 * 1024 * 1024 )
        , maxSmallSectionSize( 1024 * 1024 )
        , maxIndexMemory( (UInt64) 2048 * 1024 * 1024 )
        , maxStreamEntrySize( (UInt64) 256 * 1024 * 1024 )
        , maxRecordSize( 4096 )
        , maxNestingDepth( 3 )
        , maxMountsPerTree( 4096 )
        , maxVolumes( 4096 )
    {}

    UInt32 maxEntries;
    UInt32 maxBlocks;
    UInt64 maxSectionPlainSize;
    UInt32 maxSmallSectionSize;     /**< SignedRoot and SignatureTable */
    UInt64 maxIndexMemory;          /**< all decoded sections of one pack together */
    UInt64 maxStreamEntrySize;
    UInt32 maxRecordSize;
    UInt32 maxNestingDepth;
    UInt32 maxMountsPerTree;
    UInt32 maxVolumes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The index of a pack: the header and the sections, read, checked against the rules of the specification and parsed.
 *  A loaded index is immutable and can be read from several threads.
 *
 *  Packs that are signed, that have protected sections or encrypted blocks, split volumes, overlays and the other
 *  features that are not implemented yet are refused with STATUS_UNSUPPORTED naming the feature, as the
 *  specification requires for an incompat feature that a reader does not know.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackIndex
{
    public:

    enum EStatus
    {
        STATUS_NOT_LOADED = 0,
        STATUS_OK,
        STATUS_IO_ERROR,            /**< the source could not be read */
        STATUS_NOT_A_PACK,          /**< the magic or the endian check does not match */
        STATUS_UNSUPPORTED,         /**< a version or feature that this reader does not implement */
        STATUS_DAMAGED,             /**< the structure breaks a rule of the specification */
        STATUS_REFUSED,             /**< the policy of the application does not accept the pack: no trust, no key, wrong title or generation */
        STATUS_LIMIT                /**< the pack is larger than the limits allow */
    };

    CGupPackIndex( void );

    /**
     *  Reads and checks the index from a pack.
     *  @param source an access object on the index file (the whole pack in the single file layout)
     *  @param sourceSize the size of the pack in bytes
     */
    bool Load( CORE::CIOAccess& source, UInt64 sourceSize, const SGupPackLimits& limits = SGupPackLimits(), const CGupPackTrustPolicy* policy = GUCEF_NULL );

    /** whether the pack is signed and the signature verified against a trust anchor of the policy */
    bool IsVerified( void ) const;

    /** whether the pack is protected in any way: its blocks have to be opened with keys */
    bool HasEncryptedBlocks( void ) const;

    /** the keys of a row of the key table, NULL if there is none */
    const SGupPackKeySet* GetKeySet( UInt16 keyIdx ) const;

    /** the family and type of a codec as one name, "CompressionCodec/deflate"; false if there is no such row */
    bool GetCodecName( UInt16 codecIdx, CORE::CString& name ) const;

    /** the same name without a copy, NULL if there is no such row */
    const CORE::CString* GetCodecNamePtr( UInt16 codecIdx ) const;

    UInt32 GetClaimedProfile( void ) const;
    UInt32 GetChannel( void ) const;

    /** SHA-256 of the signed root: what a patch pack binds as its base. Only a verified pack has one */
    bool GetRootDigest( UInt8* digest32 ) const;

    /** the base that the pack binds (overlay packs): the pack id and the exact root digest of the base */
    bool HasBase( void ) const;
    const UInt8* GetBasePackId( void ) const;
    const UInt8* GetBaseRootDigest( void ) const;

    void Clear( void );

    EStatus GetStatus( void ) const;
    const CORE::CString& GetErrorMessage( void ) const;

    const SGupPackHeader& GetHeader( void ) const;
    UInt64 GetSourceSize( void ) const;
    bool HasIncompat( UInt32 bit ) const;
    bool HasCompat( UInt32 bit ) const;
    bool HasHiddenNames( void ) const;

    UInt32 GetEntryCount( void ) const;
    const SGupPackEntry& GetEntry( UInt32 index ) const;

    UInt32 GetBlockCount( void ) const;
    const SGupPackBlock& GetBlock( UInt32 index ) const;
    const SGupPackBlockLocation& GetBlockLocation( UInt32 index ) const;

    /** whether the blocks are in volume files next to the index file (the split layout) */
    bool IsSplit( void ) const;
    UInt32 GetVolumeCount( void ) const;
    const SGupPackVolume& GetVolume( UInt32 index ) const;

    /** the sum of the plain sizes of the blocks before the given one (the blocks of an entry are consecutive) */
    UInt64 GetBlockPlainStart( UInt32 blockIndex ) const;

    /** finds the entry of a canonical path, false if there is none; tombstones are found too */
    bool FindEntry( const CORE::CString& canonicalPath, UInt32& entryIndex ) const;

    /** the name of an entry from the NameTable, false if the entry has none */
    bool GetEntryName( const SGupPackEntry& entry, CORE::CString& name ) const;

    /** the descriptor of a CodecTable row, false if the index is not valid */
    bool GetCodecDescriptor( UInt16 codecIdx, CGupPackCodecDescriptor& descriptor ) const;

    /** the descriptor of a CodecTable row without a copy, NULL if there is no such row */
    const CGupPackCodecDescriptor* GetCodecDescriptorPtr( UInt16 codecIdx ) const;

    /** the bytes of one extension item of an entry, false if the entry does not have it */
    bool GetEntryExtension( const SGupPackEntry& entry, UInt16 itemType, const UInt8*& value, UInt32& valueSize ) const;

    /** the archive type of an entry that is an archive: from the manifest list, or empty */
    CORE::CString GetEntryArchiveType( const SGupPackEntry& entry ) const;

    UInt32 GetNominalBlockSize( void ) const;
    bool GetPackName( CORE::CString& name ) const;

    private:

    CGupPackIndex( const CGupPackIndex& src );
    CGupPackIndex& operator=( const CGupPackIndex& src );

    typedef GUCEF::vector< SGupPackEntry >              TEntryVector;
    typedef GUCEF::vector< SGupPackBlock >              TBlockVector;
    typedef GUCEF::vector< SGupPackBlockLocation >      TLocationVector;
    typedef GUCEF::vector< SGupPackVolume >             TVolumeVector;
    typedef GUCEF::vector< CGupPackCodecDescriptor >    TCodecVector;
    typedef GUCEF::vector< UInt64 >                     TUInt64Vector;
    typedef GUCEF::vector< CORE::CString >              TStringVector;

    bool Fail( EStatus status, const CORE::CString& message );
    bool ReadAt( CORE::CIOAccess& source, UInt64 offset, void* dest, UInt32 size );
    bool LoadHeader( CORE::CIOAccess& source );
    bool LoadSectionTable( CORE::CIOAccess& source );
    bool LoadSection( CORE::CIOAccess& source, UInt32 typeId, bool required, CORE::CDynamicBuffer& data, bool& present );
    const SGupPackSectionEntry* FindSection( UInt32 typeId ) const;
    bool ParseStrings( const CORE::CDynamicBuffer& data );
    bool ParseCodecTable( const CORE::CDynamicBuffer& data );
    bool ParseCipherTable( const CORE::CDynamicBuffer& data );
    bool ParseKeyTable( const CORE::CDynamicBuffer& data );
    bool VerifySignedRoot( CORE::CIOAccess& source );
    bool CheckProfile( void );
    void ComputePathTag( const CORE::CString& canonicalPath, UInt8* tag16 ) const;
    bool ParseManifest( const CORE::CDynamicBuffer& data );
    bool ParseBlocks( const CORE::CDynamicBuffer& data );
    bool ParseEntries( const CORE::CDynamicBuffer& data );
    bool ParseLocalState( const CORE::CDynamicBuffer& data );
    bool ParseVolumes( const CORE::CDynamicBuffer& data );
    bool ValidateNames( void );
    bool ValidateEntries( void );
    bool ValidateLocations( void );
    bool GetString( UInt32 offset, CORE::CString& value ) const;
    bool ParseParams( UInt32 offset, UInt32 size, CORE::CValueList& params ) const;

    private:

    SGupPackLimits m_limits;
    EStatus m_status;
    CORE::CString m_errorMessage;
    UInt64 m_sourceSize;
    SGupPackHeader m_header;
    GUCEF::vector< SGupPackSectionEntry > m_sections;
    UInt64 m_indexMemory;

    CORE::CDynamicBuffer m_strings;
    CORE::CDynamicBuffer m_names;
    CORE::CDynamicBuffer m_extensions;
    TCodecVector m_codecs;
    TStringVector m_codecNames;         /**< the family and type of every codec row as one name */
    TStringVector m_archiveTypes;
    CORE::CString m_packName;
    TBlockVector m_blocks;
    TLocationVector m_locations;
    TVolumeVector m_volumes;
    TUInt64Vector m_blockPlainStart;    /**< one more than blocks: the total at the end */
    TEntryVector m_entries;
    UInt32 m_nominalBlockSizeLog2;
    UInt32 m_cipherCount;
    UInt32 m_keyCount;

    // security
    struct SRootRow
    {
        UInt32 typeId;
        UInt8 digest[ 32 ];
    };
    CGupPackTrustPolicy m_policy;
    bool m_havePolicy;
    bool m_signed;
    bool m_verified;
    UInt32 m_claimedProfile;
    UInt32 m_channel;
    GUCEF::vector< SRootRow > m_rootRows;
    UInt8 m_rootDigest[ 32 ];
    UInt8 m_basePackId[ 16 ];
    UInt8 m_baseRootDigest[ 32 ];
    bool m_hasBase;
    GUCEF::vector< SGupPackKeySet > m_keySets;
    UInt16 m_pathTagKeyIdx;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKINDEX_H ? */
