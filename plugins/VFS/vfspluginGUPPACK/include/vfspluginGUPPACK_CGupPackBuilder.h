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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKBUILDER_H
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKBUILDER_H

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

#ifndef GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKVOLUMESINK_H
#include "vfspluginGUPPACK_IGupPackVolumeSink.h"
#define GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKVOLUMESINK_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_IGUPPACKVOLUMESINK_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCIPHER_H
#include "vfspluginGUPPACK_CGupPackCipher.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCIPHER_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCIPHER_H ? */

#ifndef GUCEF_CORE_CICODECINSTANCE_H
#include "gucefCORE_CICodecInstance.h"
#define GUCEF_CORE_CICODECINSTANCE_H
#endif /* GUCEF_CORE_CICODECINSTANCE_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H
#include "vfspluginGUPPACK_CGupPackCrypto.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKCRYPTO_H ? */

#ifndef GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKBUILDTASK_H
#include "vfspluginGUPPACK_CGupPackBuildTask.h"
#define GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKBUILDTASK_H
#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKBUILDTASK_H ? */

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

/**
 *  Signs the index of a pack that is built, for builds where the signing key is not on the build machine (detached
 *  signing): the builder hands over the bytes to sign and gets the signature and the public key back.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP IGupPackSigner
{
    public:

    virtual ~IGupPackSigner() {}

    virtual bool Sign( const UInt8* signatureInput, UInt32 signatureInputSize, UInt8* signature64, UInt8* publicKey32 ) = 0;
};

/** What protection a pack that is built gets (spec section 7) */
struct GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP SGupPackSecuritySettings
{
    SGupPackSecuritySettings( void );

    bool sign;                      /**< sign the index: profile 1 and up */
    UInt8 signingSeed[ 32 ];        /**< the Ed25519 seed to sign with, unless a signer is given */
    IGupPackSigner* signer;         /**< not owned; signs instead of the seed */
    UInt32 channel;                 /**< the release channel in the signed root */
    UInt32 claimedProfile;          /**< 0 to 4, informative only */

    bool encryptBlocks;             /**< profile 2 and up */
    bool protectSections;           /**< profile 3: the entry table, the names and the extensions are encrypted */
    bool hiddenNames;               /**< profile 3: path tags are keyed, the pack is not listable unless 'listable' */
    bool listable;                  /**< with hidden names: keep the names in a protected section so that a key holder can list */
    UInt8 keyId[ 16 ];
    UInt8 contentDomainId[ 16 ];
    UInt32 keyGeneration;
    UInt8 contentKey[ 32 ];         /**< the content key; wiped when the builder is destroyed */
};

/** The settings of a pack that is built */
struct GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP SGupPackBuilderSettings
{
    SGupPackBuilderSettings( void );

    IGupPackVolumeSink* volumeSink; /**< not owned; when given the pack is built in the split layout: the output holds the index and the volumes the blocks */
    UInt64 maxVolumeSize;           /**< the size at which a new volume is started, 0 = one volume. A passthrough entry is never split over volumes */
    bool useWorkers;                /**< compress, seal and hash the blocks on the worker threads (the output is the same either way) */
    bool overlay;                   /**< a patch pack: it holds the entries that are new or changed and binds the exact base. Needs a signature */
    UInt8 basePackId[ 16 ];         /**< of the base that a patch pack binds */
    UInt8 baseRootDigest[ 32 ];     /**< the root digest of that base, as GetRootDigest() of the builder of the base or of the loaded index gives it */

    CORE::CString packName;
    UInt8 packId[ 16 ];
    UInt8 titleId[ 16 ];
    UInt64 generation;
    UInt32 blockSizeLog2;           /**< 14 to 20, default 16 (64 KiB) */
    UInt32 alignmentLog2;           /**< 9 to 21, default 12 (4 KiB) */
    UInt32 viewGranularityLog2;     /**< default 16 */
    bool useSolidBlocks;            /**< pack small entries into shared blocks */
    UInt32 solidMaxEntrySize;       /**< entries up to this size are packed into solid blocks, 0 = a quarter of the block size */
    CORE::CString creatorTool;
    SGupPackSecuritySettings security;
};

/** How an entry is compressed */
enum EGupPackCompressionScope
{
    GUPPACK_SCOPE_NONE = 0,         /**< stored as is */
    GUPPACK_SCOPE_BLOCK,            /**< every block compressed separately, random access */
    GUPPACK_SCOPE_STREAM            /**< the whole entry is one compressed stream, cut into blocks for storage */
};

/** The settings of one entry that is added */
struct GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP SGupPackEntrySettings
{
    SGupPackEntrySettings( void );

    EGupPackCompressionScope scope;
    CORE::CString codecFamily;      /**< default CompressionCodec */
    CORE::CString codecType;        /**< default deflate */
    CORE::CString::StringMap codecParams;
    bool passthrough;               /**< stored raw and contiguous so that it can be mounted without copying (nested archives) */
    bool isArchive;                 /**< the entry is an archive that the VFS can mount */
    CORE::CString archiveType;      /**< the VFS archive type of such an entry, for example guppack or zip */
    UInt64 modificationTimeMs;      /**< milliseconds since the Unix epoch, UTC, 0 = not stored */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Builds a pack in the single file layout, unsigned and unencrypted, from entries that are added one by one.
 *  The output has to support seeking and writing and has to be empty when the builder is made.
 *  Usage: AddEntry() any number of times, Finish().
 *
 *  Data goes to the output as entries are added, an entry at a time, so a pack of any size can be built; only
 *  the index (names, blocks) is kept in memory until Finish(). Stream compressed entries are held in memory
 *  while they are compressed.
 *
 *  The blocks are made (compressed, sealed, hashed) by the workers of the plugin, a window of them ahead of the
 *  one that is written, and are written in the order that they were added, so that the output does not depend
 *  on the number of workers. Only the thread that adds entries writes.
 */
class GUCEF_VFSPLUGIN_GUPPACK_EXPORT_CPP CGupPackBuilder
{
    public:

    CGupPackBuilder( CORE::CIOAccess& output, const SGupPackBuilderSettings& settings = SGupPackBuilderSettings() );
    ~CGupPackBuilder();

    /**
     *  adds an entry; the name is a canonical path or a VFS path with a leading slash.
     *  An entry that is refused (a name that is not valid, a duplicate, a codec that is not there) is not added and
     *  the builder can be used for other entries; a failure to read the source or to write the output ends the builder.
     */
    bool AddEntry( const CORE::CString& name              ,
                   CORE::CIOAccess& source                ,
                   const SGupPackEntrySettings& settings  );

    /** adds an entry from memory */
    bool AddEntry( const CORE::CString& name              ,
                   const void* data                       ,
                   UInt64 size                            ,
                   const SGupPackEntrySettings& settings  );

    /** adds an empty directory (directories that hold entries need no entry of their own) */
    bool AddDirectory( const CORE::CString& name );

    /** adds a tombstone: in the pack set the entry of the base that has this path is gone. Only for a pack with an overlay binding */
    bool AddTombstone( const CORE::CString& name );

    /** the root digest of the signed pack that was built, which a patch pack binds as its base. False before Finish() or when not signed */
    bool GetRootDigest( UInt8* digest32 ) const;

    /** writes the index and the header. After this the builder cannot be used any more */
    bool Finish( void );

    bool IsFinished( void ) const;
    UInt32 GetEntryCount( void ) const;
    const CORE::CString& GetError( void ) const;

    private:

    /** the most tasks that are made ahead: two per worker and one that is written, with at most eight workers */
    enum { MaxWindow = 18 };

    CGupPackBuilder( const CGupPackBuilder& src );
    CGupPackBuilder& operator=( const CGupPackBuilder& src );

    struct SBuiltBlock
    {
        UInt8 blockId[ 32 ];
        UInt32 storedSize;
        UInt32 plainSize;
        UInt16 codecIdx;
        UInt16 cipherIdx;
        UInt16 keyIdx;
        UInt32 flags;
        UInt32 volume;
        UInt64 offset;
    };

    struct SBuiltEntry
    {
        CORE::CString name;
        UInt8 pathTag[ 16 ];
        UInt32 firstBlock;
        UInt32 blockCount;
        UInt32 offsetInFirstBlock;
        UInt32 flags;
        UInt64 size;
        UInt16 archiveTypeIdx;
        UInt16 codecIdx;
        CORE::CDynamicBuffer extensions;
        SBuiltEntry( void ) : name(), firstBlock( 0 ), blockCount( 0 ), offsetInFirstBlock( 0 ), flags( 0 ), size( 0 ), archiveTypeIdx( CGupPackFormat::NoIndex16 ), codecIdx( CGupPackFormat::NoIndex16 ), extensions( true ) {}
    };

    struct SSolidMember
    {
        UInt32 entryIndex;
        UInt32 offset;
    };

    typedef GUCEF::vector< SBuiltBlock >    TBlockVector;
    typedef GUCEF::vector< SBuiltEntry >    TEntryVector;
    typedef GUCEF::vector< SSolidMember >   TSolidMemberVector;
    typedef GUCEF::vector< CORE::CString >  TStringVector;

    bool Fail( const CORE::CString& message );
    bool Refuse( const CORE::CString& message );
    bool WriteBytes( const void* data, UInt64 size );
    bool WriteZeros( UInt64 size );
    bool PadToAlignment( UInt64 alignment );
    UInt16 GetCodecIndex( const SGupPackEntrySettings& settings );
    UInt32 AddString( const CORE::CString& value );
    UInt32 AddParams( const CORE::CString::StringMap& params, UInt32& paramsSize );
    bool AcquireTask( TGupPackBuildTaskRef& task );
    bool DispatchTask( TGupPackBuildTaskRef& task, UInt32 flags, bool aligned, const SGupPackBuildCodec* compressWith, UInt16 codecIdx );
    bool CommitOldest( void );
    bool DrainTasks( void );
    bool BeginVolume( void );
    bool WriteVolumeBytes( const void* data, UInt64 size );
    bool PlaceInVolume( UInt32 storedSize, bool aligned, UInt32& volume, UInt64& offset );
    bool CloseVolume( void );
    bool FlushSolid( void );
    bool AddToSolid( UInt32 entryIndex, const void* data, UInt32 size, const SGupPackEntrySettings& settings );
    bool BeginEntry( const CORE::CString& name, const SGupPackEntrySettings& settings, UInt32& entryIndex );
    bool AddEntryData( UInt32 entryIndex, TGupPackBuildTaskRef& task, bool wasFirst, const SGupPackEntrySettings& settings );
    bool AddStreamEntry( UInt32 entryIndex, const void* data, UInt32 size, const SGupPackEntrySettings& settings );
    bool WriteSection( UInt32 typeId, const CORE::CDynamicBuffer& content, UInt32 recordSize, UInt32 recordCount, bool protect = false );
    bool Secured( void ) const;
    void MakePathTag( const CORE::CString& canonicalPath, UInt8* tag16 ) const;
    UInt16 GetArchiveTypeOrdinal( const CORE::CString& archiveType );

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
        UInt8 digest[ 32 ];         /**< SHA-256 of the stored bytes */
    };

    private:

    CORE::CIOAccess& m_output;
    SGupPackBuilderSettings m_settings;
    bool m_finished;
    CORE::CString m_error;          /**< a failure of the output or of the data: the builder cannot be used any more */
    CORE::CString m_refusal;        /**< the reason that the last entry was refused, the builder is still usable */
    UInt64 m_pos;
    TBlockVector m_blocks;
    TEntryVector m_entries;
    TStringVector m_archiveTypes;
    CORE::CString::StringSet m_names;
    CORE::CString::StringSet m_collisionKeys;
    CORE::CDynamicBuffer m_stringTable;
    GUCEF::map< CORE::CString, UInt32 > m_stringOffsets;
    CORE::CDynamicBuffer m_codecTable;
    UInt32 m_codecCount;
    GUCEF::map< CORE::CString, UInt16 > m_codecKeys;    /**< descriptor key to the index */
    bool m_anySolid;
    bool m_anyStream;
    bool m_anyDirectory;
    UInt64 m_dataStart;
    UInt8 m_rootDigest[ 32 ];
    bool m_haveRootDigest;
    bool m_anyTombstone;

    // the split layout
    CORE::IOAccessPtr m_volume;                         /**< the volume that blocks are written to */
    UInt64 m_volumePos;
    GUCEF::vector< UInt8 > m_volumeIds;                 /**< 16 bytes per volume that was made */
    UInt32 m_volumeCount;

    // the solid block that is being filled
    CORE::CDynamicBuffer m_solidBuffer;
    TSolidMemberVector m_solidMembers;
    SGupPackEntrySettings m_solidSettings;
    bool m_solidOpen;

    GUCEF::vector< SWrittenSection > m_written;

    // security
    SGupPackKeySet m_keys;
    UInt32 m_cipherCountUsed;
    GUCEF::vector< SGupPackBuildCodec* > m_buildCodecs; /**< a row for every row of the codec table; owned, the rows do not move */

    // the blocks that are being made: the oldest is written first
    SGupPackBuildShared m_shared;
    TGupPackBuildContextPool* m_contexts;
    TGupPackBuildTaskPool* m_tasks;
    GUCEF::vector< TGupPackBuildTaskRef > m_inflight;   /**< a ring of the tasks that are not written yet */
    UInt32 m_inflightHead;
    UInt32 m_inflightCount;
    UInt32 m_window;                                    /**< how many tasks are made ahead of the one that is written */
    UInt32 m_nextBlockIndex;                            /**< the index that the next block that is dispatched gets */
    bool m_useWorkers;
    bool m_workersResolved;
    SGupPackBuildContext m_inlineContext;               /**< for what the builder compresses itself: stream compressed entries */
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

#endif /* GUCEF_VFSPLUGIN_GUPPACK_CGUPPACKBUILDER_H ? */
