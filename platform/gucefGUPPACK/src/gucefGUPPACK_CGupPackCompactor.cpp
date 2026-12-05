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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKBUILDER_H
#include "gucefGUPPACK_CGupPackBuilder.h"
#define GUCEF_GUPPACK_CGUPPACKBUILDER_H
#endif /* GUCEF_GUPPACK_CGUPPACKBUILDER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFILEVOLUMESINK_H
#include "gucefGUPPACK_CGupPackFileVolumeSink.h"
#define GUCEF_GUPPACK_CGUPPACKFILEVOLUMESINK_H
#endif /* GUCEF_GUPPACK_CGUPPACKFILEVOLUMESINK_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKINDEX_H
#include "gucefGUPPACK_CGupPackIndex.h"
#define GUCEF_GUPPACK_CGUPPACKINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKINDEX_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPACKVERSION_H
#include "gucefGUPPACK_CGupPackPackVersion.h"
#define GUCEF_GUPPACK_CGUPPACKPACKVERSION_H
#endif /* GUCEF_GUPPACK_CGUPPACKPACKVERSION_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#include "gucefGUPPACK_CGupPackPackRootSource.h"
#define GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#endif /* GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H
#include "gucefGUPPACK_CGupPackResultIndex.h"
#define GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATERUN_H
#include "gucefGUPPACK_CGupPackUpdateRun.h"
#define GUCEF_GUPPACK_CGUPPACKUPDATERUN_H
#endif /* GUCEF_GUPPACK_CGUPPACKUPDATERUN_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#include "gucefGUPPACK_CGupPackFileVolumeOpener.h"
#define GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#endif /* GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCHUNKER_H
#include "gucefGUPPACK_CGupPackChunker.h"
#define GUCEF_GUPPACK_CGUPPACKCHUNKER_H
#endif /* GUCEF_GUPPACK_CGUPPACKCHUNKER_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKJOB_H
#include "gucefGUPPACK_IGupPackJob.h"
#define GUCEF_GUPPACK_IGUPPACKJOB_H
#endif /* GUCEF_GUPPACK_IGUPPACKJOB_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKJOBTASKCONSUMER_H
#include "gucefGUPPACK_CGupPackJobTaskConsumer.h"
#define GUCEF_GUPPACK_CGUPPACKJOBTASKCONSUMER_H
#endif /* GUCEF_GUPPACK_CGUPPACKJOBTASKCONSUMER_H ? */

#include "gucefGUPPACK_CGupPackCompactor.h"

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

namespace {

/** the SHA-256 of what a stream holds, from its start */
bool
HashStream( CORE::CIOAccess& stream, UInt8* digest32 )
{GUCEF_TRACE;

    CORE::CSha256 hash;
    CORE::CDynamicBuffer chunk( 1024 * 1024, true );
    chunk.SetDataSize( 1024 * 1024 );
    if ( 0 != stream.Setpos( 0 ) )
        return false;
    for ( ;; )
    {
        const UInt32 read = stream.Read( chunk.GetBufferPtr(), 1, 1024 * 1024 );
        if ( read == 0 )
            break;
        hash.Update( chunk.GetConstBufferPtr(), read );
    }
    hash.Final( digest32 );
    return true;
}

/*-------------------------------------------------------------------------*/

/** how an entry of the merged tree was stored, so that the rebuilt pack stores it the same way */
CGupPackEntrySettings
DeriveEntrySettings( const CGupPackLayerChain& chain, const CGupPackLayerEntry& entry, const CGupPackCompactionSettings& settings, bool encrypting )
{GUCEF_TRACE;

    CGupPackEntrySettings result;
    if ( settings.GetOverrideCompression() )
        result = settings.GetEntryDefaults();
    UInt32 flags = 0;
    if ( entry.GetLayer() == 0 )
    {
        const CGupPackIndex& index = chain.GetBase()->GetIndex();
        const SGupPackEntry& e = index.GetEntry( entry.GetIndex() );
        flags = e.flags;
        if ( !settings.GetOverrideCompression() )
        {
            if ( 0 != ( flags & CGupPackFormat::EntryFlagCompressed ) )
            {
                result.SetScope( 0 != ( flags & CGupPackFormat::EntryFlagStreamCompressed ) ? GUPPACK_SCOPE_STREAM : GUPPACK_SCOPE_BLOCK );
                const CORE::CString* name = index.GetCodecNamePtr( e.codecIdx );
                const CGupPackCodecDescriptor* descriptor = index.GetCodecDescriptorPtr( e.codecIdx );
                if ( GUCEF_NULL != name && GUCEF_NULL != descriptor )
                {
                    const Int32 slash = name->HasChar( '/', true );
                    if ( slash > 0 )
                    {
                        result.SetCodecFamily( name->SubstrToIndex( (UInt32) slash, true ) );
                        result.SetCodecType( name->CutChars( (UInt32) slash + 1, true ) );
                    }
                    CORE::CString::StringMap params;
                    for ( CORE::CValueList::TValueMap::const_iterator i = descriptor->params.GetDataBeginIterator(); i != descriptor->params.GetDataEndIterator(); ++i )
                        if ( !(*i).second.empty() )
                            params[ (*i).first.AsString() ] = (*i).second[ 0 ].AsString();
                    result.SetCodecParams( params );
                }
            }
            else
                result.SetScope( GUPPACK_SCOPE_NONE );
        }
        if ( 0 != ( flags & CGupPackFormat::EntryFlagIsArchive ) )
        {
            result.SetIsArchive( true );
            result.SetArchiveType( index.GetEntryArchiveType( e ) );
        }
    }
    else
    {
        const CGupPackDeltaReader& delta = *chain.GetLayer( entry.GetLayer() - 1 ).GetPointerAlways();
        const CGupPackDeltaEntry& instruction = delta.GetEntry( entry.GetIndex() );
        flags = instruction.GetResultEntryFlags();
        if ( !settings.GetOverrideCompression() )
        {
            if ( 0 != ( flags & CGupPackFormat::EntryFlagCompressed ) )
            {
                result.SetScope( 0 != ( flags & CGupPackFormat::EntryFlagStreamCompressed ) ? GUPPACK_SCOPE_STREAM : GUPPACK_SCOPE_BLOCK );
                CORE::CString family, type;
                CORE::CString::StringMap params;
                if ( instruction.GetCodecIdx() != CGupPackFormat::NoIndex16 && delta.GetCodec( instruction.GetCodecIdx(), family, type, params ) )
                {
                    result.SetCodecFamily( family );
                    result.SetCodecType( type );
                    result.SetCodecParams( params );
                }
            }
            else
                result.SetScope( GUPPACK_SCOPE_NONE );
        }
        if ( 0 != ( flags & CGupPackFormat::EntryFlagIsArchive ) )
        {
            result.SetIsArchive( true );
            result.SetArchiveType( delta.GetArchiveType( instruction.GetArchiveTypeIdx() ) );
        }
    }
    result.SetPassthrough( !encrypting && 0 != ( flags & CGupPackFormat::EntryFlagPassthrough ) );
    if ( entry.GetHasModificationTime() )
        result.SetModificationTimeMs( entry.GetModificationTimeMs() );
    return result;
}

/*-------------------------------------------------------------------------*/

bool
Reassemble( CGupPackUpdateRun& run, CGupPackLayerChain& chain, const CORE::CString& finalPath, const GUCEF::vector< CORE::CString >& removePaths )
{GUCEF_TRACE;

    CORE::CString error;
    CGupPackResultIndex index;
    {
        const TGupPackDeltaReaderPtr top = chain.GetLayer( chain.GetLayerCount() - 1 );
        if ( !top->VerifyResultIndex( error ) )
            return run.Fail( GUPPACK_UPDATE_DELTA_REFUSED, "The signed index of the top layer does not verify: " + error );
        CORE::CDynamicBuffer blob( true );
        if ( !top->GetResultIndex( blob ) || !index.Parse( blob, error ) )
            return run.Fail( GUPPACK_UPDATE_DELTA_REFUSED, "The signed index of the top layer cannot be read: " + error );
    }

    // what comes from the layers and what from the base pack, before the chain lets go of its files
    UInt32 carried = 0, total = 0, table = 0;
    if ( index.FindSectionIndex( CGupPackFormat::SectionTypeBlockTable, table ) )
    {
        const SGupPackSectionEntry& section = index.GetSection( table );
        const UInt8* rows = index.GetSectionBytes( table );
        total = section.recordCount;
        for ( UInt32 b = 0; b < section.recordCount; ++b )
        {
            UInt32 layer = 0;
            if ( chain.FindBlockLayer( rows + (size_t) b * section.recordSize, layer ) && layer != 0 )
                ++carried;
        }
    }

    TGupPackBlockSourcePtr blocks = chain.GetBlockSource();
    const CGupPackVersionId base = chain.GetBaseVersion();
    const CGupPackVersionId result = chain.GetTopVersion();
    TGupPackReaderPtr baseReader = chain.GetBase();
    chain.Clear();
    if ( !run.InstallPack( index, *blocks.GetPointerAlways(), finalPath, base, result, removePaths, &baseReader ) )
        return false;
    run.GetOutcome().SetBlocksFromDelta( carried );
    run.GetOutcome().SetBlocksCopied( total - carried );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
Rebuild( CGupPackUpdateRun& run, CGupPackLayerChain& chain, const CORE::CString& finalPath, const GUCEF::vector< CORE::CString >& removePaths, const CGupPackCompactionSettings& settings )
{GUCEF_TRACE;

    TGupPackFileAccessPtr fileAccess = run.GetFileAccess();
    const CGupPackIndex& baseIndex = chain.GetBase()->GetIndex();
    const CGupPackVersionId base = chain.GetBaseVersion();
    const CGupPackVersionId top = chain.GetTopVersion();

    // the settings of the new pack: the caller's, and what the base pack had where nothing is overridden
    CGupPackBuilderSettings bs = settings.GetBuilder();
    bs.SetPackId( top.GetPackId() );
    bs.SetTitleId( top.GetTitleId() );
    bs.SetGeneration( top.GetGeneration() );
    bs.SetOverlay( false );
    bs.SetBlockObserver( GUCEF_NULL );
    bs.SetUseWorkers( run.GetSettings().GetUseWorkers() );
    if ( bs.GetCreatorTool().IsNULLOrEmpty() )
        bs.SetCreatorTool( "gucefGUPPACK compaction" );
    CORE::CString baseName;
    if ( bs.GetPackName().IsNULLOrEmpty() && baseIndex.GetPackName( baseName ) )
        bs.SetPackName( baseName );
    if ( !settings.GetOverrideChunking() )
    {
        UInt32 log2 = 0;
        while ( log2 < 31 && ( (UInt32) 1 << ( log2 + 1 ) ) <= baseIndex.GetNominalBlockSize() )
            ++log2;
        bs.SetBlockSizeLog2( log2 );
        bs.SetChunkingMode( baseIndex.HasVariableBlocks() ? GUPPACK_CHUNKING_CONTENT_DEFINED : GUPPACK_CHUNKING_FIXED );
        bs.SetCdcMinSize( baseIndex.GetCdcMinSize() );
        bs.SetCdcMaxSize( baseIndex.GetCdcMaxSize() );
    }
    bool encrypting = bs.GetSecurity().GetEncryptBlocks();
    if ( !settings.GetOverrideProtection() )
    {
        encrypting = baseIndex.HasEncryptedBlocks();
        bs.GetSecurity().SetEncryptBlocks( encrypting );
        bs.GetSecurity().SetProtectSections( baseIndex.HasIncompat( CGupPackFormat::IncompatProtectedSections ) );
        bs.GetSecurity().SetHiddenNames( baseIndex.HasHiddenNames() );
        bs.GetSecurity().SetListable( true );
        if ( encrypting || bs.GetSecurity().GetProtectSections() )
        {
            const SGupPackKeySet* keys = baseIndex.GetKeySet( 0 );
            UInt8 contentKey[ 32 ];
            if ( GUCEF_NULL == keys || GUCEF_NULL == run.GetSettings().GetPolicy().GetKeyProvider() ||
                 !run.GetSettings().GetPolicy().GetKeyProvider()->GetContentKey( keys->keyId, keys->contentDomainId, keys->keyGeneration, contentKey ) )
                return run.Fail( GUPPACK_UPDATE_NEEDS_KEY, "The base pack is protected and the key provider of the policy has no content key for it: a rebuild keeps the protection and needs the key" );
            bs.GetSecurity().SetKeyId( keys->keyId );
            bs.GetSecurity().SetContentDomainId( keys->contentDomainId );
            bs.GetSecurity().SetKeyGeneration( keys->keyGeneration );
            bs.GetSecurity().SetContentKey( contentKey );
        }
    }
    if ( bs.GetSecurity().GetEncryptBlocks() || bs.GetSecurity().GetProtectSections() )
    {
        bool haveKey = false;
        for ( int i = 0; i < 32; ++i )
            if ( bs.GetSecurity().GetContentKey()[ i ] != 0 )
                haveKey = true;
        if ( !haveKey )
            return run.Fail( GUPPACK_UPDATE_NEEDS_KEY, "The new pack is to be protected and no content key was given" );
    }
    const bool splitBase = baseIndex.IsSplit();
    UInt64 volumeLimit = splitBase && baseIndex.GetVolumeCount() > 0 ? baseIndex.GetVolume( 0 ).maxSize : 0;
    bool split = splitBase;
    if ( settings.GetOverrideLayout() )
    {
        split = GUCEF_NULL != settings.GetBuilder().GetVolumeSink() || settings.GetBuilder().GetMaxVolumeSize() != 0;
        volumeLimit = settings.GetBuilder().GetMaxVolumeSize();
    }
    if ( split )
        bs.SetMaxVolumeSize( volumeLimit );

    CGupPackUpdateJournal journal( fileAccess, run.GetObserver() );
    CORE::CString error;
    if ( !journal.Begin( CGupPackUpdateJournal::TARGET_PACK, finalPath, base, top, error ) )
        return run.JournalFailed( journal, "the journal of the update cannot be written", error );
    const CORE::CString stageIndex = CGupPackUpdateRun::Join( journal.GetStagePath(), CGupPackUpdateRun::LeafOf( finalPath ) );
    CGupPackFileVolumeSink sink( stageIndex, fileAccess );
    if ( split )
        bs.SetVolumeSink( &sink );
    else
        bs.SetVolumeSink( GUCEF_NULL );

    // the digests of the merged content, which the new pack has to give back
    const UInt32 entryCount = chain.GetEntryCount();
    GUCEF::vector< UInt8 > digests( (size_t) entryCount * 32, 0 );
    for ( UInt32 i = 0; i < entryCount; ++i )
    {
        if ( chain.GetEntry( i ).GetDirectory() )
            continue;
        CORE::CString refusal;
        CORE::IOAccessPtr file = chain.OpenFile( i, &refusal );
        if ( file.IsNULL() || !HashStream( *file, &digests[ (size_t) i * 32 ] ) )
            return run.Abandon( journal, GUPPACK_UPDATE_BLOCK_MISSING, "The content of " + chain.GetEntry( i ).GetPath() + " cannot be read: " + refusal );
        if ( !run.Progress( GUPPACK_UPDATE_CHECKING_DELTA, i + 1, entryCount ) )
            return run.Abandon( journal, GUPPACK_UPDATE_CANCELLED, "The update was cancelled" );
    }

    // the new pack through the builder
    if ( !journal.Step( "the new pack is made in the stage: " + stageIndex ) )
        return run.Abandon( journal, GUPPACK_UPDATE_STOPPED, "stopped" );
    {
        CORE::IOAccessPtr output = fileAccess->Create( stageIndex );
        if ( output.IsNULL() )
            return run.Abandon( journal, GUPPACK_UPDATE_IO_ERROR, "The new pack cannot be made in the stage: " + stageIndex );
        CGupPackBuilder builder( *output, bs );
        for ( UInt32 i = 0; i < entryCount; ++i )
        {
            const CGupPackLayerEntry& entry = chain.GetEntry( i );
            if ( entry.GetDirectory() )
            {
                if ( !builder.AddDirectory( entry.GetPath() ) )
                    return run.Abandon( journal, GUPPACK_UPDATE_IO_ERROR, "A directory cannot be added to the new pack: " + entry.GetPath() + ": " + builder.GetError() + builder.GetRefusal() );
                continue;
            }
            CORE::CString refusal;
            CORE::IOAccessPtr file = chain.OpenFile( i, &refusal );
            if ( file.IsNULL() )
                return run.Abandon( journal, GUPPACK_UPDATE_BLOCK_MISSING, "The content of " + entry.GetPath() + " cannot be read: " + refusal );
            if ( !builder.AddEntry( entry.GetPath(), *file, DeriveEntrySettings( chain, entry, settings, bs.GetSecurity().GetEncryptBlocks() ) ) )
                return run.Abandon( journal, GUPPACK_UPDATE_IO_ERROR, "An entry cannot be added to the new pack: " + entry.GetPath() + ": " + builder.GetError() + builder.GetRefusal() );
            if ( !run.Progress( GUPPACK_UPDATE_STAGING, i + 1, entryCount ) )
                return run.Abandon( journal, GUPPACK_UPDATE_CANCELLED, "The update was cancelled" );
        }
        if ( !builder.Finish() )
            return run.Abandon( journal, GUPPACK_UPDATE_IO_ERROR, "The new pack cannot be finished: " + builder.GetError() );
        output->Flush();
    }

    // the new pack under the policy, and the content that it gives back against the content that was merged
    if ( !run.Progress( GUPPACK_UPDATE_VERIFYING, 0, entryCount ) )
        return run.Abandon( journal, GUPPACK_UPDATE_CANCELLED, "The update was cancelled" );
    CGupPackVersionId newVersion;
    {
        CGupPackTrustPolicy verifyPolicy = run.GetSettings().GetPolicy();
        verifyPolicy.SetStateStore( GUCEF_NULL );
        if ( bs.GetSecurity().GetSign() && verifyPolicy.GetTrustAnchorCount() == 0 && !verifyPolicy.GetAcceptUnverified() )
        {
            UInt8 publicKey[ 32 ];
            if ( CGupPackCrypto::SignaturePublicKey( bs.GetSecurity().GetSigningSeed(), publicKey ) )
                verifyPolicy.AddTrustAnchor( publicKey, CGupPackTrustPolicy::AnyChannel );
        }
        CORE::CString verifyError;
        TGupPackReaderPtr staged = CGupPackUpdateRun::LoadPack( fileAccess, stageIndex, verifyPolicy, verifyError );
        if ( staged.IsNULL() )
            return run.Abandon( journal, GUPPACK_UPDATE_VERIFY_FAILED, "The new pack does not verify: " + verifyError );
        CGupPackPackRootSource stagedRoot( staged, "the new pack" );
        IGupPackRootSource::TEntryVector stagedEntries;
        if ( !stagedRoot.Enumerate( stagedEntries ) )
            return run.Abandon( journal, GUPPACK_UPDATE_VERIFY_FAILED, "The entries of the new pack cannot be listed: " + stagedRoot.GetErrorMessage() );
        UInt32 stagedFiles = 0, mergedFiles = 0;
        for ( size_t e = 0; e < stagedEntries.size(); ++e )
            if ( !stagedEntries[ e ].GetDirectory() )
                ++stagedFiles;
        for ( UInt32 i = 0; i < entryCount; ++i )
        {
            if ( chain.GetEntry( i ).GetDirectory() )
                continue;
            ++mergedFiles;
            UInt8 digest[ 32 ];
            if ( !stagedRoot.GetContentDigest( chain.GetEntry( i ).GetPath(), digest ) || 0 != memcmp( digest, &digests[ (size_t) i * 32 ], 32 ) )
                return run.Abandon( journal, GUPPACK_UPDATE_VERIFY_FAILED, "The new pack does not give back the content of " + chain.GetEntry( i ).GetPath() );
        }
        if ( stagedFiles != mergedFiles )
            return run.Abandon( journal, GUPPACK_UPDATE_VERIFY_FAILED, "The new pack has another number of files than the chain" );
        if ( !CGupPackPackVersion::Resolve( staged, "the new pack", run.GetSettings().GetUseWorkers(), newVersion, verifyError ) )
            return run.Abandon( journal, GUPPACK_UPDATE_VERIFY_FAILED, "The version of the new pack cannot be found: " + verifyError );
    }

    GUCEF::vector< CORE::CString > stagedFiles;
    GUCEF::vector< UInt64 > stagedSizes;
    stagedFiles.push_back( stageIndex );
    {
        CORE::IOAccessPtr file = fileAccess->OpenForRead( stageIndex );
        stagedSizes.push_back( file.IsNULL() ? 0 : file->GetSize() );
    }
    for ( UInt32 v = 0; v < 65536 && fileAccess->FileExists( sink.GetVolumePath( v ) ); ++v )
    {
        stagedFiles.push_back( sink.GetVolumePath( v ) );
        CORE::IOAccessPtr file = fileAccess->OpenForRead( sink.GetVolumePath( v ) );
        stagedSizes.push_back( file.IsNULL() ? 0 : file->GetSize() );
    }
    run.GetOutcome().SetFilesWritten( (UInt32) stagedFiles.size() );
    UInt64 written = 0;
    for ( size_t f = 0; f < stagedSizes.size(); ++f )
        written += stagedSizes[ f ];
    run.GetOutcome().SetBytesWritten( written );

    TGupPackReaderPtr baseReader = chain.GetBase();
    chain.Clear();
    return run.InstallStagedPack( journal, finalPath, stagedFiles, stagedSizes, newVersion, removePaths, GUCEF_NULL, &baseReader );
}

}   // anonymous namespace

/*-------------------------------------------------------------------------*/

void
CGupPackCompactor::Evaluate( const CGupPackLayerChain& chain, const CGupPackCompactionPolicy& policy, UInt32 measuredMountMilliseconds, CGupPackCompactionDecision& decision )
{GUCEF_TRACE;

    CGupPackLayerMetrics metrics;
    chain.GetMetrics( metrics );
    policy.Evaluate( metrics, measuredMountMilliseconds, decision );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackCompactor::Compact( CGupPackLayerChain& chain                           ,
                            const CORE::CString& basePackPath                   ,
                            const CORE::CString& outputPackPath                 ,
                            const GUCEF::vector< CORE::CString >& layerPaths    ,
                            const CGupPackCompactionSettings& settings          ,
                            CGupPackUpdateOutcome& outcome                      )
{GUCEF_TRACE;

    CGupPackUpdateRun run( settings.GetUpdate(), outcome );
    const CORE::CString finalPath = outputPackPath.IsNULLOrEmpty() ? basePackPath : outputPackPath;
    const bool inPlace = outputPackPath.IsNULLOrEmpty() || outputPackPath == basePackPath;
    if ( chain.GetLayerCount() == 0 )
        return run.Fail( GUPPACK_UPDATE_UNSUPPORTED, "The chain has no layers: there is nothing to compact" );
    if ( !chain.IsBuilt() && !chain.Build() )
        return run.Fail( GUPPACK_UPDATE_DELTA_REFUSED, "The chain cannot be merged: " + chain.GetErrorMessage() );

    // the files of the layers that go with the base pack are the files next to it
    GUCEF::vector< CORE::CString > removePaths;
    if ( inPlace )
    {
        const CORE::CString directory = CGupPackUpdateRun::DirectoryOf( basePackPath ).ReplaceChar( '\\', '/' );
        for ( size_t i = 0; i < layerPaths.size(); ++i )
        {
            if ( CGupPackUpdateRun::DirectoryOf( layerPaths[ i ] ).ReplaceChar( '\\', '/' ) != directory )
                return run.Fail( GUPPACK_UPDATE_UNSUPPORTED, "A delta pack that is removed with the compaction has to be in the directory of the base pack: " + layerPaths[ i ] );
            removePaths.push_back( layerPaths[ i ] );
        }
    }

    if ( !run.RecoverPath( finalPath ) )
        return false;

    const TGupPackDeltaReaderPtr& top = chain.GetLayer( chain.GetLayerCount() - 1 );
    const bool canReassemble = top->HasResultIndex() && chain.GetTopVersion().GetKind() == GUPPACK_VERSION_SIGNED_ROOT;
    if ( settings.GetMode() == GUPPACK_COMPACT_REASSEMBLE && !canReassemble )
        return run.Fail( GUPPACK_UPDATE_DELTA_REFUSED, "The top layer carries no signed index of its result: the pack of the publisher cannot be reassembled, rebuild it" );
    const bool reassemble = settings.GetMode() == GUPPACK_COMPACT_REASSEMBLE || ( settings.GetMode() == GUPPACK_COMPACT_AUTO && canReassemble );

    if ( !run.Progress( GUPPACK_UPDATE_CHECKING_BASE, 0, 0 ) )
        return false;
    if ( reassemble )
        return Reassemble( run, chain, finalPath, removePaths );
    return Rebuild( run, chain, finalPath, removePaths, settings );
}

/*-------------------------------------------------------------------------*/

namespace {

class CCompactJob : public IGupPackJob
{
    public:

    CCompactJob( const TGupPackLayerChainPtr& chain, const CORE::CString& basePackPath, const CORE::CString& outputPackPath,
                 const GUCEF::vector< CORE::CString >& layerPaths, const CGupPackCompactionSettings& settings, const TGupPackUpdateOutcomePtr& outcome )
        : m_chain( chain ), m_basePackPath( basePackPath ), m_outputPackPath( outputPackPath ), m_layerPaths( layerPaths ), m_settings( settings ), m_outcome( outcome )
    {GUCEF_TRACE;}

    virtual bool Run( CORE::CFutureResultSource& completion ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CObserver observer( m_settings.GetUpdate().GetObserver(), completion );
        CGupPackUpdateSettings update = m_settings.GetUpdate();
        update.SetObserver( &observer );
        m_settings.SetUpdate( update );
        CGupPackCompactor::Compact( *m_chain.GetPointerAlways(), m_basePackPath, m_outputPackPath, m_layerPaths, m_settings, *m_outcome.GetPointerAlways() );
        return m_outcome->GetFailure() != GUPPACK_UPDATE_CANCELLED;
    }

    private:

    class CObserver : public IGupPackUpdateObserver
    {
        public:

        CObserver( IGupPackUpdateObserver* inner, CORE::CFutureResultSource& completion ) : m_inner( inner ), m_completion( completion ) {GUCEF_TRACE;}

        virtual bool OnProgress( EGupPackUpdateStage stage, UInt64 done, UInt64 total ) GUCEF_VIRTUAL_OVERRIDE
        {GUCEF_TRACE;

            if ( m_completion.IsCancellationRequested() && stage != GUPPACK_UPDATE_SWITCHING && stage != GUPPACK_UPDATE_FINISHING )
                return false;
            return GUCEF_NULL == m_inner || m_inner->OnProgress( stage, done, total );
        }

        virtual bool OnJournalStep( UInt32 step, const CORE::CString& description ) GUCEF_VIRTUAL_OVERRIDE
        {GUCEF_TRACE;

            return GUCEF_NULL == m_inner || m_inner->OnJournalStep( step, description );
        }

        private:

        IGupPackUpdateObserver* m_inner;
        CORE::CFutureResultSource m_completion;
    };

    TGupPackLayerChainPtr m_chain;
    CORE::CString m_basePackPath;
    CORE::CString m_outputPackPath;
    GUCEF::vector< CORE::CString > m_layerPaths;
    CGupPackCompactionSettings m_settings;
    TGupPackUpdateOutcomePtr m_outcome;
};

}   // anonymous namespace

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CGupPackCompactor::CompactAsync( const TGupPackLayerChainPtr& chain                   ,
                                 const CORE::CString& basePackPath                    ,
                                 const CORE::CString& outputPackPath                  ,
                                 const GUCEF::vector< CORE::CString >& layerPaths     ,
                                 const CGupPackCompactionSettings& settings           ,
                                 TGupPackUpdateOutcomePtr& outcome                    )
{GUCEF_TRACE;

    outcome = TGupPackUpdateOutcomePtr( GUCEF_NEW CGupPackUpdateOutcome() );
    return CGupPackJobTaskConsumer::Queue( TGupPackJobPtr( GUCEF_NEW CCompactJob( chain, basePackPath, outputPackPath, layerPaths, settings, outcome ) ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
