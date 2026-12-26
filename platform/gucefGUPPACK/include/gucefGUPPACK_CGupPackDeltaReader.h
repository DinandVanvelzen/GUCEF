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

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAREADER_H
#define GUCEF_GUPPACK_CGUPPACKDELTAREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAFORMAT_H
#include "gucefGUPPACK_CGupPackDeltaFormat.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAFORMAT_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKVERSIONID_H
#include "gucefGUPPACK_CGupPackVersionId.h"
#define GUCEF_GUPPACK_CGUPPACKVERSIONID_H
#endif /* GUCEF_GUPPACK_CGUPPACKVERSIONID_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAENTRY_H
#include "gucefGUPPACK_CGupPackDeltaEntry.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAENTRY_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAENTRY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTASTATISTICS_H
#include "gucefGUPPACK_CGupPackDeltaStatistics.h"
#define GUCEF_GUPPACK_CGUPPACKDELTASTATISTICS_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTASTATISTICS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#include "gucefGUPPACK_CGupPackTrustPolicy.h"
#define GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H
#endif /* GUCEF_GUPPACK_CGUPPACKTRUSTPOLICY_H ? */

#ifndef GUCEF_GUPPACK_SGUPPACKKEYSET_H
#include "gucefGUPPACK_SGupPackKeySet.h"
#define GUCEF_GUPPACK_SGUPPACKKEYSET_H
#endif /* GUCEF_GUPPACK_SGUPPACKKEYSET_H ? */

#ifndef GUCEF_GUPPACK_SGUPPACKSECTIONENTRY_H
#include "gucefGUPPACK_SGupPackSectionEntry.h"
#define GUCEF_GUPPACK_SGUPPACKSECTIONENTRY_H
#endif /* GUCEF_GUPPACK_SGUPPACKSECTIONENTRY_H ? */

#ifndef GUCEF_GUPPACK_SGUPPACKDELTABLOCKREF_H
#include "gucefGUPPACK_SGupPackDeltaBlockRef.h"
#define GUCEF_GUPPACK_SGUPPACKDELTABLOCKREF_H
#endif /* GUCEF_GUPPACK_SGUPPACKDELTABLOCKREF_H ? */

#ifndef GUCEF_GUPPACK_SGUPPACKDELTANEWBLOCK_H
#include "gucefGUPPACK_SGupPackDeltaNewBlock.h"
#define GUCEF_GUPPACK_SGUPPACKDELTANEWBLOCK_H
#endif /* GUCEF_GUPPACK_SGUPPACKDELTANEWBLOCK_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#include "gucefGUPPACK_IGupPackFileAccess.h"
#define GUCEF_GUPPACK_IGUPPACKFILEACCESS_H
#endif /* GUCEF_GUPPACK_IGUPPACKFILEACCESS_H ? */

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
 *  Reads and checks a delta pack (`.guppackdelta`, spec section 14). A loaded delta is immutable and can be read from
 *  several threads.
 *
 *  Loading follows the rules of the pack reader: the structure is bounds checked, a signed delta is accepted only when
 *  a signature verifies against a trust anchor of the policy, the digests of all signed sections are verified, and
 *  protected sections are opened with the key that the key provider of the policy gives. Nothing is read from the
 *  base: whether the delta applies to a given base is a separate question, see CheckBase().
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackDeltaReader
{
    public:

    enum EStatus
    {
        STATUS_NOT_LOADED = 0,
        STATUS_OK,
        STATUS_IO_ERROR,            /**< the source could not be read */
        STATUS_NOT_A_DELTA,         /**< the magic or the endian check does not match */
        STATUS_UNSUPPORTED,         /**< a version or feature that this reader does not implement */
        STATUS_DAMAGED,             /**< the structure breaks a rule of the specification */
        STATUS_REFUSED,             /**< the policy does not accept the delta: no trust, no key, wrong title or generation */
        STATUS_LIMIT                /**< the delta is larger than the limits allow */
    };

    /** what CheckBase() says about a base */
    enum EBaseCheck
    {
        BASE_OK = 0,                /**< the delta applies to this base */
        BASE_UNKNOWN,               /**< the identity of the base is not known */
        BASE_UNRELATED_PACK,        /**< another pack or another title */
        BASE_WRONG_GENERATION,      /**< the same pack in another generation */
        BASE_WRONG_DIGEST           /**< the same generation with other content, or identified in another way */
    };

    CGupPackDeltaReader( void );
    ~CGupPackDeltaReader();

    /**
     *  Reads and checks the delta from a source; the reader keeps the source until it is destroyed.
     *  @param policy what the application accepts; without one the delta has to be unsigned and unprotected
     */
    bool Load( CORE::IOAccessPtr source, const CGupPackTrustPolicy* policy = GUCEF_NULL );

    /** Load() of a file that the file access opens */
    bool LoadFromFile( const TGupPackFileAccessPtr& fileAccess, const CORE::CString& path, const CGupPackTrustPolicy* policy = GUCEF_NULL );

    EStatus GetStatus( void ) const;
    const CORE::CString& GetErrorMessage( void ) const;
    UInt64 GetSourceSize( void ) const;

    /** the pack and the version that the delta applies to, and the version it makes */
    const CGupPackVersionId& GetBaseVersion( void ) const;
    const CGupPackVersionId& GetResultVersion( void ) const;

    /** whether this base is the one that the delta applies to; nothing is written or changed by asking */
    EBaseCheck CheckBase( const CGupPackVersionId& base ) const;

    /** whether this base is the one that the delta applies to, and the reason if it is not */
    bool CheckBase( const CGupPackVersionId& base, CORE::CString& reason ) const;

    bool IsSigned( void ) const;
    bool IsVerified( void ) const;
    bool IsProtected( void ) const;
    bool HasEncryptedBlocks( void ) const;
    bool HasVariableBlocks( void ) const;
    bool HasResultIndex( void ) const;
    UInt32 GetChannel( void ) const;
    UInt32 GetClaimedProfile( void ) const;
    UInt64 GetFormatVersion( void ) const;

    /** SHA-256 of the signed root of the delta, which identifies it. Only a verified delta has one */
    bool GetRootDigest( UInt8* digest32 ) const;

    /** the manifest */
    const CORE::CString& GetCreatorTool( void ) const;
    UInt32 GetNominalBlockSizeLog2( void ) const;
    UInt32 GetCdcMinSize( void ) const;
    UInt32 GetCdcMaxSize( void ) const;

    /** the instructions, in ascending order of their paths */
    UInt32 GetEntryCount( void ) const;
    const CGupPackDeltaEntry& GetEntry( UInt32 index ) const;
    bool FindEntry( const CORE::CString& name, UInt32& index ) const;

    /** the block references of the content of the entries, see CGupPackDeltaEntry::GetFirstBlockRef() */
    UInt32 GetBlockRefCount( void ) const;
    const SGupPackDeltaBlockRef& GetBlockRef( UInt32 index ) const;

    /** the blocks that the delta carries */
    UInt32 GetNewBlockCount( void ) const;
    const SGupPackDeltaNewBlock& GetNewBlock( UInt32 index ) const;

    /** the stored bytes of a carried block, checked against its block id */
    bool ReadNewBlock( UInt32 index, CORE::CDynamicBuffer& stored );

    /**
     *  The plain bytes of a carried block: the stored bytes are checked against the block id, opened with the key
     *  that the key provider of the policy gives when the block is sealed, and decoded with the codec of the block.
     */
    bool ReadNewBlockPlain( UInt32 index, CORE::CDynamicBuffer& plain );

    /** a row of the codec table of the delta */
    UInt32 GetCodecCount( void ) const;
    bool GetCodec( UInt16 codecIdx, CORE::CString& family, CORE::CString& type, CORE::CString::StringMap& params ) const;
    CORE::CString GetCodecName( UInt16 codecIdx ) const;

    /** the type of archive of a 1 based ordinal of the manifest, empty if there is none */
    CORE::CString GetArchiveType( UInt16 archiveTypeIdx ) const;

    /** the key that the sealed blocks and sections use; no key material. False when the delta lists none */
    bool GetKeyInfo( UInt8* keyId16, UInt8* contentDomainId16, UInt32& keyGeneration ) const;

    /** the signed index of the result that the delta carries (CGupPackResultIndex), false if it has none */
    bool GetResultIndex( CORE::CDynamicBuffer& blob ) const;

    /** checks the carried index against the result version and the trust anchors of the policy that the delta was loaded with */
    bool VerifyResultIndex( CORE::CString& reason ) const;

    /** the counts and sizes of what the delta holds: the entries by kind and the blocks that travel and that are reused */
    void GetStatistics( CGupPackDeltaStatistics& statistics ) const;

    private:

    CGupPackDeltaReader( const CGupPackDeltaReader& src );
    CGupPackDeltaReader& operator=( const CGupPackDeltaReader& src );

    typedef GUCEF::vector< CGupPackDeltaEntry >         TEntryVector;
    typedef GUCEF::vector< SGupPackDeltaBlockRef >      TBlockRefVector;
    typedef GUCEF::vector< SGupPackDeltaNewBlock >      TNewBlockVector;
    typedef GUCEF::vector< SGupPackSectionEntry >       TSectionVector;

    class SCodec
    {
        public:

        CORE::CString family;
        CORE::CString type;
        CORE::CString::StringMap params;
        UInt8 paramsDigest[ 32 ];       /**< SHA-256 of the parameter block as stored, zero without parameters */
    };

    struct SRootRow
    {
        UInt32 typeId;
        UInt8 digest[ 32 ];
    };

    typedef GUCEF::vector< SCodec >     TCodecVector;
    typedef GUCEF::vector< SRootRow >   TRootRowVector;

    bool Fail( EStatus status, const CORE::CString& message );
    bool ReadAt( UInt64 offset, void* dest, UInt32 size ) const;
    bool LoadHeader( void );
    bool LoadSectionTable( void );
    const SGupPackSectionEntry* FindSection( UInt32 typeId ) const;
    /** whether the title, the pack and the generation that the delta makes are those that the policy accepts */
    bool CheckIdentity( void );
    bool VerifySignedRoot( void );
    bool LoadSection( UInt32 typeId, bool required, CORE::CDynamicBuffer& data, bool& present );
    bool GetString( const CORE::CDynamicBuffer& strings, UInt32 offset, CORE::CString& value ) const;
    bool ParseParams( const CORE::CDynamicBuffer& strings, UInt32 offset, UInt32 size, CORE::CString::StringMap& params ) const;
    bool ParseTables( void );
    bool ParseManifest( const CORE::CDynamicBuffer& data );
    bool ParseEntries( const CORE::CDynamicBuffer& table, const CORE::CDynamicBuffer& names, const CORE::CDynamicBuffer& extensions );
    bool CheckProfile( void );
    bool DeriveBlockKeys( void ) const;

    private:

    mutable CORE::IOAccessPtr m_source;
    mutable MT::CMutex m_sourceLock;
    UInt64 m_sourceSize;
    EStatus m_status;
    CORE::CString m_errorMessage;
    CGupPackTrustPolicy m_policy;
    bool m_havePolicy;

    // the header
    UInt16 m_formatMajor;
    UInt16 m_formatMinor;
    UInt64 m_compat;
    UInt64 m_incompat;
    UInt8 m_packId[ 16 ];
    UInt8 m_titleId[ 16 ];
    UInt64 m_baseGeneration;
    UInt64 m_resultGeneration;
    UInt64 m_sectionTableOffset;
    UInt32 m_sectionCount;
    UInt32 m_sectionEntrySize;
    UInt64 m_dataOffset;
    UInt64 m_dataSize;
    TSectionVector m_sections;

    // security
    bool m_signed;
    bool m_verified;
    UInt32 m_channel;
    UInt32 m_claimedProfile;
    UInt8 m_rootDigest[ 32 ];
    TRootRowVector m_rootRows;
    mutable SGupPackKeySet m_keys;
    mutable bool m_keysValid;
    UInt8 m_keyId[ 16 ];
    UInt8 m_contentDomainId[ 16 ];
    UInt32 m_keyGeneration;
    bool m_haveKey;
    CORE::CString m_cipherTypeName;

    // what the delta says
    CGupPackVersionId m_baseVersion;
    CGupPackVersionId m_resultVersion;
    CORE::CString m_creatorTool;
    UInt32 m_nominalBlockSizeLog2;
    UInt32 m_cdcMin;
    UInt32 m_cdcMax;
    bool m_chunkingContentDefined;
    GUCEF::vector< CORE::CString > m_archiveTypes;
    TCodecVector m_codecs;
    TEntryVector m_entries;
    TBlockRefVector m_blockRefs;
    TNewBlockVector m_newBlocks;
};

/** a loaded delta pack that is shared, for the streams that read from it */
typedef CORE::CTSharedPtr< CGupPackDeltaReader, MT::CMutex > TGupPackDeltaReaderPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKDELTAREADER_H ? */
