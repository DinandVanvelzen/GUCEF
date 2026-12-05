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

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#include "gucefGUPPACK_CGupPackNativeFileAccess.h"
#define GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#include "gucefGUPPACK_CGupPackFileVolumeOpener.h"
#define GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H
#endif /* GUCEF_GUPPACK_CGUPPACKFILEVOLUMEOPENER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPACKVERSION_H
#include "gucefGUPPACK_CGupPackPackVersion.h"
#define GUCEF_GUPPACK_CGUPPACKPACKVERSION_H
#endif /* GUCEF_GUPPACK_CGUPPACKPACKVERSION_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#include "gucefGUPPACK_CGupPackRootVersion.h"
#define GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#endif /* GUCEF_GUPPACK_CGUPPACKROOTVERSION_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H
#include "gucefGUPPACK_CGupPackContentDigester.h"
#define GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H
#endif /* GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKLAYERBLOCKSOURCE_H
#include "gucefGUPPACK_CGupPackLayerBlockSource.h"
#define GUCEF_GUPPACK_CGUPPACKLAYERBLOCKSOURCE_H
#endif /* GUCEF_GUPPACK_CGUPPACKLAYERBLOCKSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKTREEBLOCKSOURCE_H
#include "gucefGUPPACK_CGupPackTreeBlockSource.h"
#define GUCEF_GUPPACK_CGUPPACKTREEBLOCKSOURCE_H
#endif /* GUCEF_GUPPACK_CGUPPACKTREEBLOCKSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTACONTENTACCESS_H
#include "gucefGUPPACK_CGupPackDeltaContentAccess.h"
#define GUCEF_GUPPACK_CGUPPACKDELTACONTENTACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTACONTENTACCESS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPACKASSEMBLER_H
#include "gucefGUPPACK_CGupPackPackAssembler.h"
#define GUCEF_GUPPACK_CGUPPACKPACKASSEMBLER_H
#endif /* GUCEF_GUPPACK_CGUPPACKPACKASSEMBLER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H
#include "gucefGUPPACK_CGupPackResultIndex.h"
#define GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKRESULTINDEX_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#include "gucefGUPPACK_CGupPackPackRootSource.h"
#define GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#endif /* GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATEJOURNAL_H
#include "gucefGUPPACK_CGupPackUpdateJournal.h"
#define GUCEF_GUPPACK_CGUPPACKUPDATEJOURNAL_H
#endif /* GUCEF_GUPPACK_CGUPPACKUPDATEJOURNAL_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKUPDATERUN_H
#include "gucefGUPPACK_CGupPackUpdateRun.h"
#define GUCEF_GUPPACK_CGUPPACKUPDATERUN_H
#endif /* GUCEF_GUPPACK_CGUPPACKUPDATERUN_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKJOBTASKCONSUMER_H
#include "gucefGUPPACK_CGupPackJobTaskConsumer.h"
#define GUCEF_GUPPACK_CGUPPACKJOBTASKCONSUMER_H
#endif /* GUCEF_GUPPACK_CGUPPACKJOBTASKCONSUMER_H ? */

#include "gucefGUPPACK_CGupPackDeltaApplier.h"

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

typedef GUCEF::map< CORE::CString, CGupPackRootEntry > TEntryMap;

/*-------------------------------------------------------------------------*/

bool
HasEntryBelow( const TEntryMap& entries, const CORE::CString& directory )
{GUCEF_TRACE;

    const CORE::CString prefix = directory + "/";
    TEntryMap::const_iterator i = entries.lower_bound( prefix );
    if ( i == entries.end() )
        return false;
    const UInt32 length = CGupPackFormat::ByteLength( prefix );
    return CGupPackFormat::ByteLength( (*i).first ) >= length && 0 == memcmp( (*i).first.C_String(), prefix.C_String(), length );
}

/*-------------------------------------------------------------------------*/

bool
CopyBuffered( CORE::CIOAccess& source, CORE::CIOAccess& destination, CORE::CSha256& hash, UInt64& count, CGupPackUpdateJournal& journal )
{GUCEF_TRACE;

    CORE::CDynamicBuffer chunk( 1024 * 1024, true );
    chunk.SetDataSize( 1024 * 1024 );
    for ( ;; )
    {
        const UInt32 read = source.Read( chunk.GetBufferPtr(), 1, 1024 * 1024 );
        if ( read == 0 )
            break;
        hash.Update( chunk.GetConstBufferPtr(), read );
        if ( read != destination.Write( chunk.GetConstBufferPtr(), 1, read ) )
            return false;
        count += read;
    }
    return true;
}

}   // anonymous namespace

/*-------------------------------------------------------------------------*/

TGupPackDeltaReaderPtr
CGupPackDeltaApplier::LoadDelta( const CORE::CString& deltaPath, const CGupPackUpdateSettings& settings, CORE::CString& error )
{GUCEF_TRACE;

    TGupPackFileAccessPtr fileAccess = settings.GetFileAccess().IsNULL() ? CGupPackNativeFileAccess::Make() : settings.GetFileAccess();
    TGupPackDeltaReaderPtr delta( GUCEF_NEW CGupPackDeltaReader() );
    if ( !delta->LoadFromFile( fileAccess, deltaPath, &settings.GetPolicy() ) )
    {
        error = "The delta pack is not accepted: " + deltaPath + ": " + delta->GetErrorMessage();
        return TGupPackDeltaReaderPtr();
    }
    return delta;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaApplier::Recover( const CORE::CString& path, const CGupPackUpdateSettings& settings, CGupPackUpdateOutcome& outcome )
{GUCEF_TRACE;

    CGupPackUpdateRun run( settings, outcome );
    if ( !run.RecoverPath( path ) )
        return false;
    run.GetOutcome().SetSuccess( true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaApplier::ApplyToPack( const TGupPackDeltaReaderPtr& delta     ,
                                   const CORE::CString& packPath           ,
                                   const CORE::CString& outputPackPath     ,
                                   const CGupPackUpdateSettings& settings  ,
                                   CGupPackUpdateOutcome& outcome          )
{GUCEF_TRACE;

    CGupPackUpdateRun run( settings, outcome );
    TGupPackFileAccessPtr fileAccess = run.GetFileAccess();
    const CORE::CString finalPath = outputPackPath.IsNULLOrEmpty() ? packPath : outputPackPath;

    // an update that was cut comes first
    if ( !run.RecoverPath( finalPath ) || ( finalPath != packPath && !run.RecoverPath( packPath ) ) )
        return false;
    if ( !run.CheckDelta( delta ) )
        return false;

    // the installed version, and the binding of the delta to it, before anything is written
    if ( !run.Progress( GUPPACK_UPDATE_CHECKING_BASE, 0, 0 ) )
        return false;
    CORE::CString error;
    TGupPackReaderPtr installed = CGupPackUpdateRun::LoadPack( fileAccess, packPath, settings.GetPolicy(), error );
    if ( installed.IsNULL() )
        return run.Fail( GUPPACK_UPDATE_IO_ERROR, error );
    CGupPackVersionId baseVersion;
    const CGupPackDeltaReader::EBaseCheck baseCheck = CGupPackPackVersion::Match( *delta.GetPointerAlways(), installed, "the installed pack " + packPath, settings.GetUseWorkers(), baseVersion, error );
    if ( !run.ReportBaseCheck( baseCheck, error ) )
        return false;

    // the result has to be a signed pack that the carried index describes
    if ( !run.Progress( GUPPACK_UPDATE_CHECKING_DELTA, 0, 0 ) )
        return false;
    const CGupPackVersionId& resultVersion = delta->GetResultVersion();
    if ( resultVersion.GetKind() != GUPPACK_VERSION_SIGNED_ROOT || !delta->HasResultIndex() )
        return run.Fail( GUPPACK_UPDATE_DELTA_REFUSED, "The delta pack carries no signed index of the result, or its result is not a signed pack: it cannot be applied to a pack" );
    if ( !delta->VerifyResultIndex( error ) )
        return run.Fail( GUPPACK_UPDATE_DELTA_REFUSED, "The signed index of the result does not verify: " + error );
    CORE::CDynamicBuffer blob( true );
    CGupPackResultIndex index;
    if ( !delta->GetResultIndex( blob ) || !index.Parse( blob, error ) )
        return run.Fail( GUPPACK_UPDATE_DELTA_REFUSED, "The signed index of the result cannot be read: " + error );

    CORE::CTSharedPtr< CGupPackLayerBlockSource, MT::CMutex > blocks( GUCEF_NEW CGupPackLayerBlockSource() );
    blocks->SetBase( installed );
    blocks->AddLayer( delta );
    blocks->Prepare();

    // what comes from the delta and what is copied from the installed pack
    UInt32 carried = 0, total = 0, table = 0;
    if ( index.FindSectionIndex( CGupPackFormat::SectionTypeBlockTable, table ) )
    {
        const SGupPackSectionEntry& section = index.GetSection( table );
        const UInt8* rows = index.GetSectionBytes( table );
        total = section.recordCount;
        for ( UInt32 b = 0; b < section.recordCount; ++b )
        {
            UInt32 layer = 0, at = 0;
            if ( blocks->GetProvider( rows + (size_t) b * section.recordSize, layer, at ) && layer != 0 )
                ++carried;
        }
    }

    const GUCEF::vector< CORE::CString > nothingToRemove;
    if ( !run.InstallPack( index, *blocks.GetPointerAlways(), finalPath, baseVersion, resultVersion, nothingToRemove, &installed ) )
        return false;
    run.GetOutcome().SetBlocksFromDelta( carried );
    run.GetOutcome().SetBlocksCopied( total - carried );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaApplier::ApplyToTree( const TGupPackDeltaReaderPtr& delta     ,
                                   IGupPackRootSource& base                ,
                                   const CORE::CString& baseDirectory      ,
                                   const CORE::CString& outputDirectory    ,
                                   const CGupPackUpdateSettings& settings  ,
                                   CGupPackUpdateOutcome& outcome          )
{GUCEF_TRACE;

    CGupPackUpdateRun run( settings, outcome );
    TGupPackFileAccessPtr fileAccess = run.GetFileAccess();

    const CORE::CString baseDir = CGupPackUpdateRun::StripTrailingSeparators( baseDirectory );
    const CORE::CString outDir = CGupPackUpdateRun::StripTrailingSeparators( outputDirectory );
    const bool inPlace = !baseDir.IsNULLOrEmpty() && ( outDir.IsNULLOrEmpty() || outDir == baseDir );
    if ( !inPlace && outDir.IsNULLOrEmpty() )
        return run.Fail( GUPPACK_UPDATE_UNSUPPORTED, "A base that is not a directory is not changed in place: give the directory that the new tree is made in" );
    const CORE::CString finalRoot = inPlace ? baseDir : outDir;

    if ( !run.RecoverPath( finalRoot ) )
        return false;
    if ( !run.CheckDelta( delta ) )
        return false;
    const CGupPackDeltaReader& d = *delta.GetPointerAlways();

    // the installed version
    if ( !run.Progress( GUPPACK_UPDATE_CHECKING_BASE, 0, 0 ) )
        return false;
    IGupPackRootSource::TEntryVector baseEntries;
    if ( !base.Enumerate( baseEntries ) )
        return run.Fail( GUPPACK_UPDATE_IO_ERROR, "The base cannot be listed: " + base.GetErrorMessage() );
    CGupPackContentDigester digester( base, settings.GetUseWorkers() );
    CGupPackVersionId baseVersion;
    CORE::CString error;
    TGupPackReaderPtr basePackReader = base.GetPackReader();
    if ( !basePackReader.IsNULL() )
    {
        // a pack is the base: it is identified by its signed root or by its content, whichever the delta names
        const CGupPackDeltaReader::EBaseCheck baseCheck = CGupPackPackVersion::Match( d, basePackReader, base.GetDescription(), settings.GetUseWorkers(), baseVersion, error );
        if ( !run.ReportBaseCheck( baseCheck, error ) )
            return false;
    }
    else
    {
        if ( !CGupPackRootVersion::Resolve( base, baseEntries, digester, d.GetBaseVersion(), baseVersion, error ) )
            return run.Fail( GUPPACK_UPDATE_IO_ERROR, "The version of the base cannot be found: " + error );
        const CGupPackDeltaReader::EBaseCheck baseCheck = d.CheckBase( baseVersion );
        d.CheckBase( baseVersion, error );
        if ( !run.ReportBaseCheck( baseCheck, error ) )
            return false;
    }
    {
        // the content digests of the files of the base: those of the files that stay are part of the catalog of the result
        GUCEF::vector< CORE::CString > baseFiles;
        for ( size_t i = 0; i < baseEntries.size(); ++i )
            if ( !baseEntries[ i ].GetDirectory() )
                baseFiles.push_back( baseEntries[ i ].GetPath() );
        if ( !digester.Compute( baseFiles ) )
            return run.Fail( GUPPACK_UPDATE_IO_ERROR, "The content of the base cannot be read: " + digester.GetErrorMessage() );
    }
    const CGupPackVersionId& resultVersion = d.GetResultVersion();
    if ( resultVersion.GetKind() != GUPPACK_VERSION_CONTENT_CATALOG )
        return run.Fail( GUPPACK_UPDATE_UNSUPPORTED, "The result of the delta pack is a signed pack: apply it to a pack, a tree is not turned into a signed pack" );
    if ( !inPlace && fileAccess->DirectoryExists( outDir ) )
        return run.Fail( GUPPACK_UPDATE_UNSUPPORTED, "The directory for the new tree exists already: " + outDir );

    // the instructions have to fit the base, and stay inside of the tree
    if ( !run.Progress( GUPPACK_UPDATE_CHECKING_DELTA, 0, 0 ) )
        return false;
    TEntryMap result;
    for ( size_t i = 0; i < baseEntries.size(); ++i )
        result[ baseEntries[ i ].GetPath() ] = baseEntries[ i ];
    const TEntryMap original = result;
    GUCEF::vector< UInt32 > staged;
    GUCEF::set< CORE::CString > deletedDirectories, addedDirectories;
    UInt64 stageTotal = 0;
    for ( UInt32 i = 0; i < d.GetEntryCount(); ++i )
    {
        const CGupPackDeltaEntry& instruction = d.GetEntry( i );
        const CORE::CString& path = instruction.GetName();
        if ( !CGupPackUpdateRun::IsSafeRelativePath( path ) )
            return run.Fail( GUPPACK_UPDATE_DELTA_REFUSED, "The delta pack has a path that is not allowed in a tree: " + path );
        TEntryMap::iterator found = result.find( path );
        const bool exists = found != result.end();
        switch ( instruction.GetOperation() )
        {
            case CGupPackDeltaFormat::OpAdd:
            {
                if ( exists || HasEntryBelow( result, path ) )
                    return run.Fail( GUPPACK_UPDATE_DELTA_REFUSED, "The delta pack adds a path that the installed version has: " + path );
                CGupPackRootEntry entry;
                entry.SetPath( path );
                entry.SetDirectory( instruction.GetDirectory() );
                entry.SetSize( instruction.GetDirectory() ? 0 : instruction.GetResultSize() );
                if ( instruction.GetDirectory() )
                {
                    if ( instruction.GetExplicitDirectory() )
                        result[ path ] = entry;
                    addedDirectories.insert( path );
                }
                else
                {
                    result[ path ] = entry;
                    staged.push_back( i );
                    stageTotal += instruction.GetResultSize();
                }
                break;
            }
            case CGupPackDeltaFormat::OpChange:
            {
                if ( !exists || (*found).second.GetDirectory() || instruction.GetDirectory() || (*found).second.GetSize() != instruction.GetBaseSize() )
                    return run.Fail( GUPPACK_UPDATE_DELTA_REFUSED, "The delta pack changes a path that is not a file of the installed version, or one of another size: " + path );
                (*found).second.SetSize( instruction.GetResultSize() );
                staged.push_back( i );
                stageTotal += instruction.GetResultSize();
                break;
            }
            case CGupPackDeltaFormat::OpAttributes:
                if ( !exists || (*found).second.GetDirectory() || instruction.GetDirectory() )
                    return run.Fail( GUPPACK_UPDATE_DELTA_REFUSED, "The delta pack changes the attributes of a path that is not a file of the installed version: " + path );
                break;
            case CGupPackDeltaFormat::OpDelete:
                if ( instruction.GetDirectory() )
                {
                    if ( exists && !(*found).second.GetDirectory() )
                        return run.Fail( GUPPACK_UPDATE_DELTA_REFUSED, "The delta pack deletes a directory where the installed version has a file: " + path );
                    deletedDirectories.insert( path );
                    if ( exists )
                        result.erase( found );
                }
                else
                {
                    if ( !exists || (*found).second.GetDirectory() || (*found).second.GetSize() != instruction.GetBaseSize() )
                        return run.Fail( GUPPACK_UPDATE_DELTA_REFUSED, "The delta pack deletes a file that the installed version does not have, or one of another size: " + path );
                    result.erase( found );
                }
                break;
            default:
                return run.Fail( GUPPACK_UPDATE_DELTA_REFUSED, "The delta pack has an instruction that is not known" );
        }
    }
    // a path is a file or a directory in the result, never both
    for ( TEntryMap::const_iterator e = result.begin(); e != result.end(); ++e )
        if ( !(*e).second.GetDirectory() && HasEntryBelow( result, (*e).first ) )
            return run.Fail( GUPPACK_UPDATE_DELTA_REFUSED, "The delta pack makes a file of a path that is also a directory: " + (*e).first );
    for ( GUCEF::set< CORE::CString >::const_iterator dd = deletedDirectories.begin(); dd != deletedDirectories.end(); ++dd )
        if ( HasEntryBelow( result, *dd ) )
            return run.Fail( GUPPACK_UPDATE_DELTA_REFUSED, "The delta pack deletes a directory and leaves files in it: " + *dd );

    // the blocks that the references of the delta lead to
    TGupPackBlockSourcePtr blocks;
    TGupPackReaderPtr basePack = base.GetPackReader();
    if ( !basePack.IsNULL() )
    {
        CORE::CTSharedPtr< CGupPackLayerBlockSource, MT::CMutex > layered( GUCEF_NEW CGupPackLayerBlockSource() );
        layered->SetBase( basePack );
        layered->AddLayer( delta );
        layered->Prepare();
        blocks = layered;
    }
    else
    {
        CORE::CTSharedPtr< CGupPackTreeBlockSource, MT::CMutex > made( GUCEF_NEW CGupPackTreeBlockSource( base, delta, &settings.GetPolicy() ) );
        if ( !made->Prepare( settings.GetUseWorkers() ) )
            return run.Fail( d.HasEncryptedBlocks() ? GUPPACK_UPDATE_NEEDS_KEY : GUPPACK_UPDATE_BLOCK_MISSING, made->GetErrorMessage() );
        blocks = made;
    }
    for ( size_t s = 0; s < staged.size(); ++s )
    {
        const CGupPackDeltaEntry& instruction = d.GetEntry( staged[ s ] );
        for ( UInt32 b = 0; b < instruction.GetBlockRefCount(); ++b )
        {
            const SGupPackDeltaBlockRef& ref = d.GetBlockRef( instruction.GetFirstBlockRef() + b );
            if ( 0 == ( ref.flags & CGupPackDeltaFormat::BlockRefNew ) && !blocks->HasBlock( ref.blockId ) )
                return run.Fail( GUPPACK_UPDATE_BLOCK_MISSING, "A block that the delta pack refers to for " + instruction.GetName() + " is not in the base" );
        }
    }

    // where files are made: the files that change are made in the stage, and for a new directory every file of the tree
    CGupPackUpdateJournal journal( fileAccess, settings.GetObserver() );
    if ( !journal.Begin( CGupPackUpdateJournal::TARGET_TREE, finalRoot, baseVersion, resultVersion, error ) )
        return run.JournalFailed( journal, "the journal of the update cannot be written", error );

    if ( !inPlace )
    {
        for ( TEntryMap::const_iterator e = result.begin(); e != result.end(); ++e )
        {
            if ( !(*e).second.GetDirectory() && original.find( (*e).first ) != original.end() && !(*e).second.GetDirectory() )
            {
                bool changed = false;
                for ( size_t s = 0; s < staged.size(); ++s )
                    if ( d.GetEntry( staged[ s ] ).GetName() == (*e).first )
                        changed = true;
                if ( !changed )
                    stageTotal += (*e).second.GetSize();
            }
        }
    }

    GUCEF::set< CORE::CString > stagedPaths;
    for ( size_t s = 0; s < staged.size(); ++s )
        stagedPaths.insert( d.GetEntry( staged[ s ] ).GetName() );
    UInt64 stagedBytes = 0;
    CGupPackContentDigester resultDigests( base, false );
    GUCEF::vector< CORE::CString > resultFiles;
    for ( TEntryMap::const_iterator e = result.begin(); e != result.end(); ++e )
        if ( !(*e).second.GetDirectory() )
            resultFiles.push_back( (*e).first );

    // the files that the delta makes, from its blocks, checked against the digest that it gives
    for ( size_t s = 0; s < staged.size(); ++s )
    {
        const CGupPackDeltaEntry& instruction = d.GetEntry( staged[ s ] );
        if ( !journal.Step( "a file of the new version is made in the stage: " + instruction.GetName() ) )
            return run.Abandon( journal, GUPPACK_UPDATE_STOPPED, "stopped" );
        CGupPackDeltaContentAccess* content = GUCEF_NEW CGupPackDeltaContentAccess( delta, staged[ s ], blocks );
        CORE::IOAccessPtr contentPtr( content );
        if ( !content->IsResolvable() )
            return run.Abandon( journal, GUPPACK_UPDATE_BLOCK_MISSING, "The content of " + instruction.GetName() + " cannot be put together: " + content->GetRefusalReason() );
        const CORE::CString stagePath = CGupPackUpdateRun::Join( journal.GetStagePath(), instruction.GetName() );
        CORE::IOAccessPtr output = fileAccess->Create( stagePath );
        if ( output.IsNULL() )
            return run.Abandon( journal, GUPPACK_UPDATE_IO_ERROR, "A file cannot be made in the stage: " + stagePath );
        CORE::CSha256 hash;
        UInt64 count = 0;
        if ( !CopyBuffered( *contentPtr, *output, hash, count, journal ) )
            return run.Abandon( journal, GUPPACK_UPDATE_IO_ERROR, "A file cannot be written in the stage: " + stagePath );
        output->Flush();
        output.Unlink();
        UInt8 digest[ 32 ];
        hash.Final( digest );
        if ( count != instruction.GetResultSize() || ( instruction.GetHasContentDigest() && !CORE::CSha256::ConstantTimeEquals( digest, instruction.GetContentDigest(), 32 ) ) )
            return run.Abandon( journal, GUPPACK_UPDATE_VERIFY_FAILED, "The content of " + instruction.GetName() + " is not what the delta pack says it is" );
        resultDigests.Set( instruction.GetName(), digest );
        stagedBytes += count;
        if ( !run.Progress( GUPPACK_UPDATE_STAGING, stagedBytes, stageTotal ) )
            return run.Abandon( journal, GUPPACK_UPDATE_CANCELLED, "The update was cancelled" );
    }

    // a tree in a new place holds everything: the files that did not change are copied from the base
    if ( !inPlace )
    {
        for ( size_t f = 0; f < resultFiles.size(); ++f )
        {
            if ( stagedPaths.find( resultFiles[ f ] ) != stagedPaths.end() )
                continue;
            if ( !journal.Step( "a file of the base is copied into the stage: " + resultFiles[ f ] ) )
                return run.Abandon( journal, GUPPACK_UPDATE_STOPPED, "stopped" );
            CORE::IOAccessPtr input = base.OpenFile( resultFiles[ f ] );
            const CORE::CString stagePath = CGupPackUpdateRun::Join( journal.GetStagePath(), resultFiles[ f ] );
            CORE::IOAccessPtr output = fileAccess->Create( stagePath );
            if ( input.IsNULL() || output.IsNULL() )
                return run.Abandon( journal, GUPPACK_UPDATE_IO_ERROR, "A file cannot be copied into the stage: " + resultFiles[ f ] );
            CORE::CSha256 hash;
            UInt64 count = 0;
            if ( !CopyBuffered( *input, *output, hash, count, journal ) )
                return run.Abandon( journal, GUPPACK_UPDATE_IO_ERROR, "A file cannot be copied into the stage: " + resultFiles[ f ] );
            output->Flush();
            output.Unlink();
            UInt8 digest[ 32 ], known[ 32 ];
            hash.Final( digest );
            if ( !digester.Get( resultFiles[ f ], known ) || !CORE::CSha256::ConstantTimeEquals( digest, known, 32 ) )
                return run.Abandon( journal, GUPPACK_UPDATE_VERIFY_FAILED, "A file of the base changed while it was copied: " + resultFiles[ f ] );
            resultDigests.Set( resultFiles[ f ], digest );
            stagedBytes += count;
            if ( !run.Progress( GUPPACK_UPDATE_STAGING, stagedBytes, stageTotal ) )
                return run.Abandon( journal, GUPPACK_UPDATE_CANCELLED, "The update was cancelled" );
        }
    }
    else
    {
        // the files that stay are those of the base, whose digests are known
        for ( size_t f = 0; f < resultFiles.size(); ++f )
        {
            UInt8 known[ 32 ];
            if ( stagedPaths.find( resultFiles[ f ] ) == stagedPaths.end() && digester.Get( resultFiles[ f ], known ) )
                resultDigests.Set( resultFiles[ f ], known );
        }
    }
    run.GetOutcome().SetBytesWritten( stagedBytes );
    run.GetOutcome().SetFilesWritten( (UInt32) ( inPlace ? staged.size() : resultFiles.size() ) );

    // the new tree against the content catalog digest of the version that the delta makes
    if ( !run.Progress( GUPPACK_UPDATE_VERIFYING, 0, 1 ) )
        return run.Abandon( journal, GUPPACK_UPDATE_CANCELLED, "The update was cancelled" );
    {
        IGupPackRootSource::TEntryVector resultEntries;
        for ( TEntryMap::const_iterator e = result.begin(); e != result.end(); ++e )
            resultEntries.push_back( (*e).second );
        UInt8 catalog[ 32 ];
        CORE::CString verifyError;
        if ( !CGupPackRootVersion::ComputeCatalogDigest( resultEntries, resultDigests, catalog, verifyError ) )
            return run.Abandon( journal, GUPPACK_UPDATE_VERIFY_FAILED, "The content catalog of the new tree cannot be made: " + verifyError );
        if ( !CORE::CSha256::ConstantTimeEquals( catalog, resultVersion.GetDigest(), 32 ) )
            return run.Abandon( journal, GUPPACK_UPDATE_VERIFY_FAILED, "The new tree is not the version that the delta pack says it makes: its content catalog digest differs" );
    }

    // the files that are moved
    GUCEF::set< CORE::CString > createDirectories;
    if ( !inPlace )
    {
        createDirectories.insert( finalRoot );
        for ( size_t f = 0; f < resultFiles.size(); ++f )
        {
            CGupPackUpdateItem item;
            item.SetKind( GUPPACK_ITEM_ADD );
            item.SetFinalPath( CGupPackUpdateRun::Join( finalRoot, resultFiles[ f ] ) );
            item.SetStagePath( CGupPackUpdateRun::Join( journal.GetStagePath(), resultFiles[ f ] ) );
            item.SetSize( result[ resultFiles[ f ] ].GetSize() );
            journal.AddItem( item );
            for ( CORE::CString parent = CGupPackUpdateRun::ParentOf( resultFiles[ f ] ); !parent.IsNULLOrEmpty(); parent = CGupPackUpdateRun::ParentOf( parent ) )
                createDirectories.insert( CGupPackUpdateRun::Join( finalRoot, parent ) );
        }
        for ( TEntryMap::const_iterator e = result.begin(); e != result.end(); ++e )
        {
            if ( !(*e).second.GetDirectory() )
                continue;
            createDirectories.insert( CGupPackUpdateRun::Join( finalRoot, (*e).first ) );
            for ( CORE::CString parent = CGupPackUpdateRun::ParentOf( (*e).first ); !parent.IsNULLOrEmpty(); parent = CGupPackUpdateRun::ParentOf( parent ) )
                createDirectories.insert( CGupPackUpdateRun::Join( finalRoot, parent ) );
        }
    }
    else
    {
        // the directories that the installed tree has, to find the ones that the update makes
        GUCEF::set< CORE::CString > existing;
        for ( TEntryMap::const_iterator e = original.begin(); e != original.end(); ++e )
        {
            if ( (*e).second.GetDirectory() )
                existing.insert( (*e).first );
            for ( CORE::CString parent = CGupPackUpdateRun::ParentOf( (*e).first ); !parent.IsNULLOrEmpty(); parent = CGupPackUpdateRun::ParentOf( parent ) )
                existing.insert( parent );
        }
        for ( UInt32 i = 0; i < d.GetEntryCount(); ++i )
        {
            const CGupPackDeltaEntry& instruction = d.GetEntry( i );
            const CORE::CString& path = instruction.GetName();
            CGupPackUpdateItem item;
            item.SetFinalPath( CGupPackUpdateRun::Join( finalRoot, path ) );
            item.SetStagePath( CGupPackUpdateRun::Join( journal.GetStagePath(), path ) );
            item.SetBackupPath( CGupPackUpdateRun::Join( journal.GetBackupPath(), path ) );
            if ( instruction.GetOperation() == CGupPackDeltaFormat::OpAdd && !instruction.GetDirectory() )
            {
                item.SetKind( GUPPACK_ITEM_ADD );
                item.SetSize( instruction.GetResultSize() );
                journal.AddItem( item );
                for ( CORE::CString parent = CGupPackUpdateRun::ParentOf( path ); !parent.IsNULLOrEmpty(); parent = CGupPackUpdateRun::ParentOf( parent ) )
                    if ( existing.find( parent ) == existing.end() )
                        createDirectories.insert( CGupPackUpdateRun::Join( finalRoot, parent ) );
            }
            else if ( instruction.GetOperation() == CGupPackDeltaFormat::OpAdd )
            {
                if ( instruction.GetExplicitDirectory() )
                {
                    createDirectories.insert( CGupPackUpdateRun::Join( finalRoot, path ) );
                    for ( CORE::CString parent = CGupPackUpdateRun::ParentOf( path ); !parent.IsNULLOrEmpty(); parent = CGupPackUpdateRun::ParentOf( parent ) )
                        if ( existing.find( parent ) == existing.end() )
                            createDirectories.insert( CGupPackUpdateRun::Join( finalRoot, parent ) );
                }
            }
            else if ( instruction.GetOperation() == CGupPackDeltaFormat::OpChange )
            {
                item.SetKind( GUPPACK_ITEM_REPLACE );
                item.SetSize( instruction.GetResultSize() );
                journal.AddItem( item );
            }
            else if ( instruction.GetOperation() == CGupPackDeltaFormat::OpDelete )
            {
                if ( instruction.GetDirectory() )
                    journal.AddDirectoryToRemove( CGupPackUpdateRun::Join( finalRoot, path ) );
                else
                {
                    item.SetKind( GUPPACK_ITEM_REMOVE );
                    journal.AddItem( item );
                }
            }
        }
    }
    for ( GUCEF::set< CORE::CString >::const_iterator c = createDirectories.begin(); c != createDirectories.end(); ++c )
        journal.AddDirectoryToCreate( *c );

    return run.Switch( journal, resultVersion );
}

/*-------------------------------------------------------------------------*/

namespace {

/** forwards to the observer of the caller and cancels when the future of the task was asked to */
class CJobObserver : public IGupPackUpdateObserver
{
    public:

    CJobObserver( IGupPackUpdateObserver* inner, CORE::CFutureResultSource& completion ) : m_inner( inner ), m_completion( completion ) {GUCEF_TRACE;}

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

class CApplyPackJob : public IGupPackJob
{
    public:

    CApplyPackJob( const TGupPackDeltaReaderPtr& delta, const CORE::CString& packPath, const CORE::CString& outputPackPath,
                   const CGupPackUpdateSettings& settings, const TGupPackUpdateOutcomePtr& outcome )
        : m_delta( delta ), m_packPath( packPath ), m_outputPackPath( outputPackPath ), m_settings( settings ), m_outcome( outcome ) {GUCEF_TRACE;}

    virtual bool Run( CORE::CFutureResultSource& completion ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CJobObserver observer( m_settings.GetObserver(), completion );
        m_settings.SetObserver( &observer );
        CGupPackDeltaApplier::ApplyToPack( m_delta, m_packPath, m_outputPackPath, m_settings, *m_outcome.GetPointerAlways() );
        return m_outcome->GetFailure() != GUPPACK_UPDATE_CANCELLED;
    }

    private:

    TGupPackDeltaReaderPtr m_delta;
    CORE::CString m_packPath;
    CORE::CString m_outputPackPath;
    CGupPackUpdateSettings m_settings;
    TGupPackUpdateOutcomePtr m_outcome;
};

class CApplyTreeJob : public IGupPackJob
{
    public:

    CApplyTreeJob( const TGupPackDeltaReaderPtr& delta, IGupPackRootSource& base, const CORE::CString& baseDirectory, const CORE::CString& outputDirectory,
                   const CGupPackUpdateSettings& settings, const TGupPackUpdateOutcomePtr& outcome )
        : m_delta( delta ), m_base( base ), m_baseDirectory( baseDirectory ), m_outputDirectory( outputDirectory ), m_settings( settings ), m_outcome( outcome ) {GUCEF_TRACE;}

    virtual bool Run( CORE::CFutureResultSource& completion ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CJobObserver observer( m_settings.GetObserver(), completion );
        m_settings.SetObserver( &observer );
        CGupPackDeltaApplier::ApplyToTree( m_delta, m_base, m_baseDirectory, m_outputDirectory, m_settings, *m_outcome.GetPointerAlways() );
        return m_outcome->GetFailure() != GUPPACK_UPDATE_CANCELLED;
    }

    private:

    TGupPackDeltaReaderPtr m_delta;
    IGupPackRootSource& m_base;
    CORE::CString m_baseDirectory;
    CORE::CString m_outputDirectory;
    CGupPackUpdateSettings m_settings;
    TGupPackUpdateOutcomePtr m_outcome;
};

}   // anonymous namespace

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CGupPackDeltaApplier::ApplyToPackAsync( const TGupPackDeltaReaderPtr& delta     ,
                                        const CORE::CString& packPath           ,
                                        const CORE::CString& outputPackPath     ,
                                        const CGupPackUpdateSettings& settings  ,
                                        TGupPackUpdateOutcomePtr& outcome       )
{GUCEF_TRACE;

    outcome = TGupPackUpdateOutcomePtr( GUCEF_NEW CGupPackUpdateOutcome() );
    return CGupPackJobTaskConsumer::Queue( TGupPackJobPtr( GUCEF_NEW CApplyPackJob( delta, packPath, outputPackPath, settings, outcome ) ) );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CGupPackDeltaApplier::ApplyToTreeAsync( const TGupPackDeltaReaderPtr& delta     ,
                                        IGupPackRootSource& base                ,
                                        const CORE::CString& baseDirectory      ,
                                        const CORE::CString& outputDirectory    ,
                                        const CGupPackUpdateSettings& settings  ,
                                        TGupPackUpdateOutcomePtr& outcome       )
{GUCEF_TRACE;

    outcome = TGupPackUpdateOutcomePtr( GUCEF_NEW CGupPackUpdateOutcome() );
    return CGupPackJobTaskConsumer::Queue( TGupPackJobPtr( GUCEF_NEW CApplyTreeJob( delta, base, baseDirectory, outputDirectory, settings, outcome ) ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
