/*
 *  AssetStoreConverterHook_TestApp: Test application for the converter hook of the primary asset store (AssetStoreConverterHook)
 *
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

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CIARCHIVEWRITER_H
#include "gucefVFS_CIArchiveWriter.h"
#define GUCEF_VFS_CIARCHIVEWRITER_H
#endif /* GUCEF_VFS_CIARCHIVEWRITER_H ? */

#ifndef GUCEF_ASSETSTORE_H
#include "gucefASSETSTORE.h"
#define GUCEF_ASSETSTORE_H
#endif /* GUCEF_ASSETSTORE_H ? */

#ifndef GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#include "gucefASSETSTORE_CLocalAssetStoreService.h"
#define GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H ? */

#ifndef GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#include "gucefASSETSTORE_CPrimaryAssetStore.h"
#define GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#endif /* GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORAGESCAN_H
#include "gucefASSETSTORE_CAssetStorageScan.h"
#define GUCEF_ASSETSTORE_CASSETSTORAGESCAN_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORAGESCAN_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSUBARCHIVELEASE_H
#include "gucefASSETSTORE_CAssetSubArchiveLease.h"
#define GUCEF_ASSETSTORE_CASSETSUBARCHIVELEASE_H
#endif /* GUCEF_ASSETSTORE_CASSETSUBARCHIVELEASE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETREPROCESSREQUEST_H
#include "gucefASSETSTORE_CAssetReprocessRequest.h"
#define GUCEF_ASSETSTORE_CASSETREPROCESSREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETREPROCESSREQUEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREJSON_H
#include "gucefASSETSTORE_CAssetStoreJson.h"
#define GUCEF_ASSETSTORE_CASSETSTOREJSON_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREJSON_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETNAMEHINTS_H
#include "gucefASSETSTORE_CAssetNameHints.h"
#define GUCEF_ASSETSTORE_CASSETNAMEHINTS_H
#endif /* GUCEF_ASSETSTORE_CASSETNAMEHINTS_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETSTORECONVERTERHOOK_H
#include "AssetStoreConverterHook.h"
#define ASSETSTORECONVERTERHOOK_H
#endif /* ASSETSTORECONVERTERHOOK_H ? */

#ifndef TESTHOOKSUPPORT_H
#include "TestHookSupport.h"
#define TESTHOOKSUPPORT_H
#endif /* TESTHOOKSUPPORT_H ? */

#ifndef TESTPIPELINECOOKER_H
#include "TestPipelineCooker.h"
#define TESTPIPELINECOOKER_H
#endif /* TESTPIPELINECOOKER_H ? */

#include "TestHookMembers.h"

using namespace GUCEF;
using namespace GUCEF::CORE;
using namespace GUCEF::ASSETSTORE;
using namespace GUCEF::ASSETSTORECONVERTER;
using namespace HOOKTEST;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const MemberPluginGroup = "AssetStoreConverterHookMemberPlugins";

const char* const Walker = "Species/Creatures.zip/Walker/walker.gltf";
const char* const Deep = "Species/Creatures.zip/inner.zip/Deep/deep.gltf";
const char* const Loose = "Loose/loose.gltf";
const char* const Missing = "Species/Creatures.zip/Walker/not-there.gltf";
const char* const ArchiveFile = "Species/Creatures.zip";
const char* const NestedFile = "Species/Creatures.zip/inner.zip";

bool
AddMemberPlugin( const CString& name )
{
    #ifdef GUCEF_DEBUG_MODE
    const CString first = "$MODULEDIR$/" + name + "_d";
    const CString second = "$MODULEDIR$/" + name;
    #else
    const CString first = "$MODULEDIR$/" + name;
    const CString second = "$MODULEDIR$/" + name + "_d";
    #endif
    CPluginControl& pluginControl = CCoreGlobal::Instance()->GetPluginControl();
    if ( pluginControl.AddPluginFromDir( first, MemberPluginGroup, true ) )
        return true;
    return pluginControl.AddPluginFromDir( second, MemberPluginGroup, true );
}

bool
WriteZip( const CString& fsPath, const CString::StringVector& names, const GUCEF::vector< CDynamicBuffer >& contents )
{
    VFS::CVFS::TArchiveWriterPtr writer = VFS::CVfsGlobal::Instance()->GetVfs().CreateArchiveWriter( "zip" );
    if ( writer.IsNULL() || names.size() != contents.size() )
        return false;
    CreateDirs( StripFilename( fsPath ) );
    CFileAccess output( fsPath, "wb" );
    if ( !output.IsValid() || !writer->Open( output ) )
        return false;
    VFS::CArchiveWriterEntrySettings settings;
    for ( size_t i=0; i<names.size(); ++i )
    {
        CDynamicBuffer copy( contents[ i ] );
        CDynamicBufferAccess access( copy );
        if ( !writer->AddFile( names[ i ], access, settings ) )
            return false;
    }
    return writer->Close();
}

void
AddEntry( CString::StringVector& names, GUCEF::vector< CDynamicBuffer >& contents, const CString& name, const CString& text )
{
    CDynamicBuffer buffer;
    buffer.CopyFrom( text, 0, false );
    buffer.SetDataSize( text.ByteSize() - 1 );
    names.push_back( name );
    contents.push_back( buffer );
}

/** The pack: a model beside a zip, in the zip a model with its picture and a zip, in that zip another model with its picture */
bool
WriteMemberPack( const CString& packFsFolder, const CString& buildFsFolder, const CString& packVfsFolder )
{
    CDynamicBuffer png;
    if ( !MakePng( 16, 16, png ) )
        return false;
    CString::StringVector innerNames;
    GUCEF::vector< CDynamicBuffer > innerContents;
    AddEntry( innerNames, innerContents, "Deep/deep.gltf", MakeTriangleGltf( "SM_Deep", "deepskin.png" ) );
    innerNames.push_back( "Deep/deepskin.png" );
    innerContents.push_back( png );
    const CString innerPath = CombinePath( buildFsFolder, "inner.zip" );
    CDynamicBuffer inner;
    if ( !WriteZip( innerPath, innerNames, innerContents ) || !inner.LoadContentFromFile( innerPath ) )
        return false;
    CString::StringVector names;
    GUCEF::vector< CDynamicBuffer > contents;
    AddEntry( names, contents, "Walker/walker.gltf", MakeTriangleGltf( "SM_Walker", "walkerskin.png" ) );
    names.push_back( "Walker/walkerskin.png" );
    contents.push_back( png );
    names.push_back( "inner.zip" );
    contents.push_back( inner );
    if ( !WriteZip( CombinePath( CombinePath( packFsFolder, "Species" ), "Creatures.zip" ), names, contents ) )
        return false;
    return WriteVfsFile( packVfsFolder + "/Loose/loose.gltf", MakeTriangleGltf( "SM_Loose", "looseskin.png" ) ) && WriteVfsFile( packVfsFolder + "/Loose/looseskin.png", png );
}

bool
WaitForEnd( CIAssetStoreService& service, const CString& jobId, CAssetJobEntry& job )
{
    for ( UInt32 waited=0; waited<120000; waited+=10 )
    {
        if ( ASSETSTORE_STATUS_OK == service.GetJob( jobId, job ) && job.IsEnded() )
            return true;
        PumpFor( 10 );
    }
    return false;
}

/** Starts the job and waits for its end; the status of the start */
TAssetStoreStatus
RunStoreJob( CIAssetStoreService& service, const CAssetPipelineRequest& request, CAssetJobEntry& job, CAssetServiceDocument& result )
{
    CAssetServiceResult started;
    const TAssetStoreStatus status = service.StartPipelineJob( CString::Empty, request, started );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    if ( !WaitForEnd( service, started.id, job ) )
        return ASSETSTORE_STATUS_TIMED_OUT;
    service.GetJobResult( started.id, CString::Empty, CString::Empty, 0, result );
    return ASSETSTORE_STATUS_OK;
}

CAssetPipelineRequest
Regenerate( const CString& operation, const CString& packId, const CString& first, const CString& second = CString::Empty, bool acceptErrors = false )
{
    CAssetReprocessRequest spec;
    spec.operation = operation;
    spec.packId = packId;
    if ( !first.IsNULLOrEmpty() )
        spec.assets.push_back( first );
    if ( !second.IsNULLOrEmpty() )
        spec.assets.push_back( second );
    spec.cook = true;
    spec.acceptErrors = acceptErrors;
    spec.caller = "test-owner";
    CAssetPipelineRequest request;
    spec.ToRequest( request );
    request.operation = spec.operation;
    request.packId = spec.packId;
    return request;
}

CString
Dump( const CDataNode& node )
{
    CString text;
    CAssetStoreJson::ToText( node, text );
    return text;
}

/**
 *  The cooked output of an asset as the readers of a store find it: the cache entry of the asset below the intermediate folder,
 *  its cooked files below the folder of the profile in the cooked folder, and the entry current for the bytes of the member
 */
bool
IsCookedAndCurrent( const CString& original, const CString& intermediate, const CString& cooked, const CString& assetPath, CString& problem )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    ASSETCONVERTER::CAssetCacheEntry entry;
    if ( !entry.Load( ASSETCONVERTER::CAssetCacheEntry::GetEntryPath( intermediate, assetPath ) ) )
    {
        problem = "no cache entry";
        return false;
    }
    UInt32 meshes = 0;
    UInt32 pictures = 0;
    for ( size_t f=0; f<entry.m_files.size(); ++f )
    {
        if ( !entry.m_files[ f ].IsCooked() )
            continue;
        const CString recorded = ASSETCONVERTER::CVfsPaths::Normalize( entry.m_files[ f ].path );
        // recorded where it was cooked (the cooked folder, or a staging folder that was put there): the path below the cooked area
        const Int32 at = ( "/" + recorded ).HasSubstr( "/gucef-ogre3d/", false );
        if ( at < 0 )
        {
            problem = "a cooked file outside of a cooked area: " + recorded;
            return false;
        }
        CString there = ASSETCONVERTER::CVfsPaths::Normalize( recorded );
        if ( !there.StartsWith( ASSETCONVERTER::CVfsPaths::Normalize( cooked ) + "/" ) )
            there = cooked + "/" + ( "/" + recorded ).CutChars( (UInt32) at + 14, true );
        if ( !vfs.FileExists( there ) )
        {
            problem = "a cooked file is not there: " + there;
            return false;
        }
        const CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( there );
        if ( "mesh" == extension )
            ++meshes;
        if ( "png" == extension || "dds" == extension )
            ++pictures;
    }
    if ( 0 == meshes || entry.m_cookPending )
    {
        problem = "no cooked mesh, or the cooking did not finish";
        return false;
    }
    CAssetSubArchiveLease lease( "test:current" );
    CString::StringVector paths;
    paths.push_back( assetPath );
    if ( !lease.OpenFor( original, paths, problem ) )
        return false;
    CString detail;
    bool sourceVerified = false;
    const ASSETCONVERTER::TActivityReason reason = ASSETCONVERTER::CAssetPipeline::CheckStoredEntry( entry, original + "/" + assetPath, CString::Empty, detail, sourceVerified );
    if ( ASSETCONVERTER::ACTIVITYREASON_UNCHANGED != reason || !sourceVerified )
    {
        problem = "not current: " + CString( ASSETCONVERTER::ToString( reason ) ) + " " + detail;
        return false;
    }
    return true;
}

UInt32
LeaseCount( const CString& file )
{
    return VFS::CVfsGlobal::Instance()->GetVfs().GetSubArchiveHost().GetLeaseCount( "/" + file, CString::Empty );
}

const char* const FirstModel = "Models/SM_Tri_01.gltf";
const char* const SecondModel = "Models/SM_Tri_02.gltf";

/** What a plain conversion of the pack did with each of its two models: "cached", "converted", ... */
bool
ConvertPlain( CPrimaryAssetStore& store, const CString& packId, const CString& intermediate, CString& first, CString& second )
{
    first.Clear();
    second.Clear();
    CAssetConversionOutcome outcome;
    ASSETCONVERTER::CConversionReport report;
    if ( ASSETSTORE_STATUS_OK != store.ConvertPack( packId, outcome ) || !report.LoadJson( intermediate + "/report.json" ) )
    {
        GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "RegenerationCache: " << outcome.message );
        return false;
    }
    const ASSETCONVERTER::CConversionReportEntry* one = report.FindEntry( FirstModel );
    const ASSETCONVERTER::CConversionReportEntry* two = report.FindEntry( SecondModel );
    if ( GUCEF_NULL == one || GUCEF_NULL == two )
        return false;
    first = ASSETCONVERTER::ToString( one->GetStatus() );
    second = ASSETCONVERTER::ToString( two->GetStatus() );
    GUCEF_LOG( LOGLEVEL_NORMAL, "RegenerationCache: plain conversion: " << FirstModel << " " << first << ", " << SecondModel << " " << second );
    return true;
}

/** Both models kept; their cache entries name no staging folder and the converted files of the catalogue are there */
bool
IsBothCached( CPrimaryAssetStore& store, const CString& packId, const CString& intermediate )
{
    CString first;
    CString second;
    if ( !ConvertPlain( store, packId, intermediate, first, second ) || "cached" != first || "cached" != second )
        return false;
    const char* const models[] = { FirstModel, SecondModel };
    for ( UInt32 m=0; m<2; ++m )
    {
        const CString entry = ReadVfsText( ASSETCONVERTER::CAssetCacheEntry::GetEntryPath( intermediate, models[ m ] ) );
        if ( entry.IsNULLOrEmpty() || entry.HasSubstr( "/staging/" ) >= 0 )
        {
            GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "RegenerationCache: the cache entry of " << models[ m ] << " names a staging folder: " << entry );
            return false;
        }
    }
    TAssetRecordVector assets;
    if ( ASSETSTORE_STATUS_OK != store.GetAssets( packId, assets ) )
        return false;
    UInt32 converted = 0;
    for ( size_t a=0; a<assets.size(); ++a )
    {
        if ( assets[ a ].m_convertedPath.IsNULLOrEmpty() )
            continue;
        CString vfsPath;
        CString message;
        if ( ASSETSTORE_STATUS_OK != store.GetAssetConvertedVfsPath( assets[ a ].m_assetId, vfsPath, message ) || !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( vfsPath ) )
            return false;
        ++converted;
    }
    return 2 == converted;
}

bool
RegenerateStored( CIAssetStoreService& service, const CString& operation, const CString& packId, const CString& asset = CString::Empty )
{
    CAssetJobEntry job;
    CAssetServiceDocument result;
    if ( ASSETSTORE_STATUS_OK != RunStoreJob( service, Regenerate( operation, packId, asset ), job, result ) )
        return false;
    if ( ASSETJOB_STATE_DONE != job.state )
        GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "RegenerationCache: " << job.message );
    return ASSETJOB_STATE_DONE == job.state;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformHookArchiveMemberTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ConverterHook.ArchiveMembers" );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    bool plugins = AddMemberPlugin( "vfspluginZIP" );
    plugins = AddMemberPlugin( "assetcookerOGRE" ) && plugins;
    const CString dir = MountFreshDirectory( "members", "membertest" );
    const CString original = "membertest/main/original/SelfVendor/Member Pack";

    {
        CPipelineConverterHook hook;
        CConverterHookSettings hookSettings = hook.GetSettings();
        hookSettings.cookTarget = "ogre";
        hook.SetSettings( hookSettings );
        CAssetStoreServiceConfig config;
        config.implementationId = CAssetStoreServiceConfig::LocalImplementationId;
        config.primaryStore.locations.clear();
        CAssetStorageLocation main;
        main.locationId = "main";
        main.name = "Main";
        main.vfsRoot = "membertest/main";
        config.primaryStore.locations.push_back( main );
        config.primaryStore.defaultLocationId = "main";
        config.primaryStore.database.backendName = "vfstables";
        config.primaryStore.database.database = "membertest/catalogue/db";
        config.primaryStore.database.backendOptions.SetAllowMultipleValues( false );
        config.primaryStore.database.backendOptions.Set( "syncWrites", CVariant( "false" ) );
        config.loadDownloadQueue = false;
        config.startDownloads = false;
        config.converterHook = &hook;
        CLocalAssetStoreService service( config );
        CString packId;
        CString intermediate;
        CString cooked;

        GUCEF_TESTFW_TESTCASE( "A pack folder with a zip that holds a zip is adopted by the storage scan; what it counts as content packed in an archive is what the converter looks into" )
            try
            {
                ASSERT_TRUE( plugins );
                ASSERT_TRUE( WriteMemberPack( CombinePath( dir, "main/original/SelfVendor/Member Pack" ), CombinePath( dir, "build" ), original ) );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.Open() );
                CPrimaryAssetStore* store = service.GetPrimaryStore();
                ASSERT_TRUE( GUCEF_NULL != store );
                CAssetStorageScanSettings scanSettings;
                scanSettings.settleSeconds = 0;
                store->SetStorageScanSettings( scanSettings );
                CAssetStorageScanReport report;
                {
                    CAssetStorageScan scan( *store );
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == scan.Run( report ) );
                }
                CAssetPackRecord pack;
                CString assetPath;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store->FindPackOfVfsPath( original + "/" + ArchiveFile, pack, assetPath ) );
                packId = pack.m_packId;
                const CPackStorageLayout layout( pack.m_rootPath );
                intermediate = layout.GetIntermediateFolder( "membertest/main", CString::Empty );
                cooked = layout.GetCookedFolder( "membertest/main", CString::Empty );
                const char* const names[] = { "a.zip", "a.7z", "a.rar", "a.unitypackage", "a.mhpkg", "a.iso", "a.pak", "a.pck", "a.tar", "a.glb" };
                for ( UInt32 i=0; i<sizeof( names ) / sizeof( names[ 0 ] ); ++i )
                    ASSERT_TRUE( ASSETCONVERTER::CAssetPackContext::IsContentArchive( names[ i ] ) == CAssetNameHints::IsArchiveExtension( CAssetNameHints::GetExtension( names[ i ] ) ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "convert_file of a member of a zip converts and cooks that member: the outputs are where the readers of the store look, current for the bytes of the member, and no lease stays" )
            try
            {
                CAssetPipelineRequest request;
                request.operation = CAssetPipelineOperations::ConvertFile;
                request.sourcePath = original + "/" + Walker;
                CAssetJobEntry job;
                CAssetServiceDocument result;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == RunStoreJob( service, request, job, result ) );
                ASSERT_TRUE( ASSETJOB_STATE_DONE == job.state && ASSETSTORE_STATUS_OK == job.status );
                const CString report = ReadVfsText( intermediate + "/report.json" );
                ASSERT_TRUE( report.HasSubstr( Walker ) >= 0 && report.HasSubstr( Deep ) < 0 && report.HasSubstr( "unmatched" ) < 0 );
                CString problem;
                const bool current = IsCookedAndCurrent( original, intermediate, cooked, Walker, problem );
                if ( !current )
                    GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "ArchiveMembers: " << problem << " report: " << report );
                ASSERT_TRUE( current );
                ASSERT_TRUE( vfs.FileExists( intermediate + "/Species/Creatures.zip/Walker/walker.gltf" ) );
                // the picture beside the model inside the zip went with it
                ASSERT_TRUE( ReadVfsText( intermediate + "/.cache/" + Walker + ".cache.json" ).HasSubstr( "walkerskin" ) >= 0 );
                ASSERT_TRUE( 0 == LeaseCount( original + "/" + ArchiveFile ) );
                TAssetRecordVector assets;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.GetPrimaryStore()->GetAssets( packId, assets ) );
                UInt32 converted = 0;
                for ( size_t a=0; a<assets.size(); ++a )
                    if ( !assets[ a ].m_convertedPath.IsNULLOrEmpty() && assets[ a ].m_originalPath.HasSubstr( Walker ) >= 0 )
                        ++converted;
                ASSERT_TRUE( 1 == converted );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "convert_file of a member of a zip inside a zip; the outputs of the first member stay" )
            try
            {
                CAssetPipelineRequest request;
                request.operation = CAssetPipelineOperations::ConvertFile;
                request.sourcePath = original + "/" + Deep;
                CAssetJobEntry job;
                CAssetServiceDocument result;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == RunStoreJob( service, request, job, result ) );
                ASSERT_TRUE( ASSETJOB_STATE_DONE == job.state );
                CString problem;
                const bool deep = IsCookedAndCurrent( original, intermediate, cooked, Deep, problem );
                if ( !deep )
                    GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "ArchiveMembers: " << problem );
                ASSERT_TRUE( deep );
                ASSERT_TRUE( IsCookedAndCurrent( original, intermediate, cooked, Walker, problem ) );
                const CString references = ReadVfsText( cooked + "/references.json" );
                ASSERT_TRUE( references.HasSubstr( "walker" ) >= 0 && references.HasSubstr( "deep" ) >= 0 );
                ASSERT_TRUE( 0 == LeaseCount( original + "/" + ArchiveFile ) && 0 == LeaseCount( original + "/" + NestedFile ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "A job asked for assets of which none is there fails and names them, in the job, the result and the report text; the outputs of the pack stay" )
            try
            {
                const CString before = ReadVfsText( intermediate + "/report.json" );
                const CString requests[] = { Missing, "Species/Nothing.zip/model.gltf", "Nothing/**", "Species/Creatures.zip/Walker/walkerskin.png" };
                const TAssetStoreStatus statuses[] = { ASSETSTORE_STATUS_NOT_FOUND, ASSETSTORE_STATUS_NOT_FOUND, ASSETSTORE_STATUS_UNSUPPORTED, ASSETSTORE_STATUS_UNSUPPORTED };
                for ( UInt32 r=0; r<4; ++r )
                {
                    // accepting errors does not make a run that did nothing a success
                    CAssetJobEntry job;
                    CAssetServiceDocument result;
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == RunStoreJob( service, Regenerate( CAssetPipelineOperations::AssetRegenerateIntermediate, packId, requests[ r ], CString::Empty, 1 == r % 2 ), job, result ) );
                    ASSERT_TRUE( ASSETJOB_STATE_FAILED == job.state );
                    ASSERT_TRUE( statuses[ r ] == job.status && statuses[ r ] == result.status );
                    ASSERT_TRUE( job.message.HasSubstr( requests[ r ] ) >= 0 );
                    ASSERT_TRUE( result.message.HasSubstr( requests[ r ] ) >= 0 );
                    ASSERT_TRUE( Dump( result.document ).HasSubstr( "was asked for" ) >= 0 );
                }
                ASSERT_TRUE( before == ReadVfsText( intermediate + "/report.json" ) );
                CString problem;
                ASSERT_TRUE( IsCookedAndCurrent( original, intermediate, cooked, Walker, problem ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "A partly answered request names what is not answered: a missing file fails the job unless errors are accepted, a glob that matches nothing is reported" )
            try
            {
                CAssetJobEntry job;
                CAssetServiceDocument result;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == RunStoreJob( service, Regenerate( CAssetPipelineOperations::AssetRegenerateIntermediate, packId, Walker, Missing ), job, result ) );
                ASSERT_TRUE( ASSETJOB_STATE_FAILED == job.state && job.message.HasSubstr( Missing ) >= 0 );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == RunStoreJob( service, Regenerate( CAssetPipelineOperations::AssetRegenerateIntermediate, packId, Walker, Missing, true ), job, result ) );
                ASSERT_TRUE( ASSETJOB_STATE_DONE == job.state && Dump( result.document ).HasSubstr( Missing ) >= 0 );
                const CString accepted = ReadVfsText( intermediate + "/report.json" );
                ASSERT_TRUE( accepted.HasSubstr( "\"unmatched\"" ) >= 0 && accepted.HasSubstr( Missing ) >= 0 );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == RunStoreJob( service, Regenerate( CAssetPipelineOperations::AssetRegenerateIntermediate, packId, "Species/Creatures.zip/Walker/*.gltf", "Nothing/**" ), job, result ) );
                ASSERT_TRUE( ASSETJOB_STATE_DONE == job.state && Dump( result.document ).HasSubstr( "Nothing/**" ) >= 0 );
                CString problem;
                ASSERT_TRUE( IsCookedAndCurrent( original, intermediate, cooked, Walker, problem ) && IsCookedAndCurrent( original, intermediate, cooked, Deep, problem ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "A conversion of the whole pack includes the members of its archives, and the pack index lists them" )
            try
            {
                CAssetJobEntry job;
                CAssetServiceDocument result;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == RunStoreJob( service, Regenerate( CAssetPipelineOperations::PackRegenerateIntermediate, packId, CString::Empty ), job, result ) );
                ASSERT_TRUE( ASSETJOB_STATE_DONE == job.state );
                const char* const all[] = { Walker, Deep, Loose };
                for ( UInt32 a=0; a<3; ++a )
                {
                    CString problem;
                    const bool current = IsCookedAndCurrent( original, intermediate, cooked, all[ a ], problem );
                    if ( !current )
                        GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "ArchiveMembers: " << all[ a ] << ": " << problem );
                    ASSERT_TRUE( current );
                }
                ASSETCONVERTER::CConversionReport report;
                ASSERT_TRUE( report.LoadJson( intermediate + "/report.json" ) );
                ASSERT_TRUE( 3 == report.GetAssetCount( ASSETCONVERTER::ASSETSTATUS_CONVERTED ) + report.GetAssetCount( ASSETCONVERTER::ASSETSTATUS_APPROXIMATED ) );
                CString indexText;
                CString::StringVector indexFiles;
                VFS::CVFS::TStringVector listed;
                vfs.GetFileList( listed, intermediate, true, true, CString::Empty, GUCEF_UINT32MAX );
                for ( size_t f=0; f<listed.size(); ++f )
                    if ( ASSETCONVERTER::CVfsPaths::NameOf( listed[ f ] ).HasSubstr( "pack-index" ) >= 0 )
                        indexText += ReadVfsText( listed[ f ] );
                ASSERT_TRUE( indexText.HasSubstr( "walker" ) >= 0 && indexText.HasSubstr( "deep" ) >= 0 && indexText.HasSubstr( "Creatures.zip" ) >= 0 );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "A cook of one member alone keeps the members of the other archives in the references of the profile, without listing every archive" )
            try
            {
                CAssetConversionRequest request;
                request.pack.m_packId = "pkMembers";
                request.pack.m_sourceId = "disk";
                request.pack.m_title = "Direct members";
                request.pack.m_licence.m_licenceClass = "owned";
                request.sourceVfsPath = original;
                request.convertedVfsFolder = "membertest/direct/intermediate";
                request.cookedVfsFolder = "membertest/direct/cooked";
                request.convertedPathPrefix = "intermediate";
                request.cookedPathPrefix = "cooked";
                TAssetRecordVector assets;
                CAssetConversionOutcome outcome;
                const TAssetStoreStatus whole = hook.ConvertPack( request, assets, outcome );
                if ( ASSETSTORE_STATUS_OK != whole )
                    GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "ArchiveMembers: " << outcome.message );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == whole && 3 == outcome.record.convertedCount + outcome.record.approximatedCount );
                ASSERT_TRUE( vfs.DeleteFile( "membertest/direct/cooked/references.json", true ) );
                request.cookOnly = true;
                request.assetGlobs.push_back( Walker );
                request.reportVfsPath = "membertest/direct/cooked/cook-report.json";
                const TAssetStoreStatus cook = hook.ConvertPack( request, assets, outcome );
                if ( ASSETSTORE_STATUS_OK != cook )
                    GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "ArchiveMembers: " << outcome.message );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == cook );
                const CString references = ReadVfsText( "membertest/direct/cooked/references.json" );
                ASSERT_TRUE( references.HasSubstr( Walker ) >= 0 && references.HasSubstr( Deep ) >= 0 && references.HasSubstr( Loose ) >= 0 );
                ASSERT_TRUE( 0 == LeaseCount( original + "/" + ArchiveFile ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "Runs of single assets through the store leave the references and sizes of the profile with the files where they are; the cooked files of one member can be made again" )
            try
            {
                CAssetJobEntry job;
                CAssetServiceDocument result;
                const char* const one[] = { Walker, Deep };
                for ( UInt32 a=0; a<2; ++a )
                {
                    ASSERT_TRUE( ASSETSTORE_STATUS_OK == RunStoreJob( service, Regenerate( CAssetPipelineOperations::AssetRegenerateIntermediate, packId, one[ a ] ), job, result ) );
                    ASSERT_TRUE( ASSETJOB_STATE_DONE == job.state );
                }
                CString references = ReadVfsText( cooked + "/references.json" );
                ASSERT_TRUE( references.HasSubstr( Walker ) >= 0 && references.HasSubstr( Loose ) >= 0 && references.HasSubstr( "staging" ) < 0 );
                ASSERT_TRUE( ReadVfsText( cooked + "/sizes.json" ).HasSubstr( "\"inclusiveSize\": 0," ) < 0 );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == RunStoreJob( service, Regenerate( CAssetPipelineOperations::AssetRegenerateTarget, packId, Walker ), job, result ) );
                if ( ASSETJOB_STATE_DONE != job.state )
                    GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "ArchiveMembers: " << job.message );
                ASSERT_TRUE( ASSETJOB_STATE_DONE == job.state );
                references = ReadVfsText( cooked + "/references.json" );
                ASSERT_TRUE( references.HasSubstr( Walker ) >= 0 && references.HasSubstr( Deep ) >= 0 && references.HasSubstr( Loose ) >= 0 && references.HasSubstr( "staging" ) < 0 );
                CString problem;
                const bool current = IsCookedAndCurrent( original, intermediate, cooked, Walker, problem );
                if ( !current )
                    GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "ArchiveMembers: " << problem );
                ASSERT_TRUE( current );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "The pack context: a file asked for by path is taken from the VFS, its neighbours are found by name, no lease is taken on the archives it passes through" )
            try
            {
                VFS::CVfsSubArchiveHost& host = vfs.GetSubArchiveHost();
                const UInt32 perOwner = host.GetMaxOpenSubArchivesPerOwner();
                host.SetMaxOpenSubArchivesPerOwner( 1 );
                ASSETCONVERTER::CAssetPackManifest manifest;
                manifest.m_id = "members";
                manifest.m_source = "/" + original;
                {
                    ASSETCONVERTER::CAssetPackContext context;
                    ASSERT_TRUE( context.Open( manifest ) );
                    ASSERT_TRUE( !context.HasFile( Deep ) && !context.HasFile( Walker ) );
                    CString problem;
                    ASSERT_TRUE( context.AddRequestedFile( Deep, problem ) );
                    ASSERT_TRUE( context.HasFile( Deep ) && !context.AreArchivesExpanded() );
                    CString::StringVector found;
                    ASSERT_TRUE( context.FindFilesByName( "DEEPSKIN.PNG", found ) && 1 == found.size() && vfs.FileExists( found[ 0 ] ) );
                    ASSERT_TRUE( !context.AddRequestedFile( Missing, problem ) && !problem.IsNULLOrEmpty() );
                    ASSERT_TRUE( !context.AddRequestedFile( "Species/Creatures.zip/../Loose/loose.gltf", problem ) );
                    ASSETCONVERTER::CAssetPackContext::TImporterVector importers;
                    ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry().GetImporters( importers );
                    context.ExpandArchives( importers );
                    ASSERT_TRUE( context.GetArchiveProblems().empty() );
                    ASSERT_TRUE( context.HasFile( Walker ) && context.HasFile( Deep ) && context.HasFile( Loose ) && context.HasFile( ArchiveFile ) );
                    ASSERT_TRUE( 0 == LeaseCount( original + "/" + NestedFile ) && 0 == LeaseCount( original + "/" + ArchiveFile ) );
                }
                ASSERT_TRUE( 0 == LeaseCount( original + "/" + ArchiveFile ) && 0 == LeaseCount( original + "/" + NestedFile ) );
                {
                    // an archive file the manifest leaves out stays closed
                    manifest.m_exclude.push_back( NestedFile );
                    ASSETCONVERTER::CAssetPackContext context;
                    ASSERT_TRUE( context.Open( manifest ) );
                    ASSETCONVERTER::CAssetPackContext::TImporterVector importers;
                    context.ExpandArchives( importers );
                    ASSERT_TRUE( context.HasFile( Walker ) && !context.HasFile( Deep ) );
                }
                host.SetMaxOpenSubArchivesPerOwner( perOwner );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "The pack context of a source that is itself an archive file looks into the archives inside it, for the whole pack and for a file asked for by path" )
            try
            {
                VFS::CVfsSubArchiveHost& host = vfs.GetSubArchiveHost();
                host.UnmountAll();
                ASSETCONVERTER::CAssetPackManifest manifest;
                manifest.m_id = "zipsource";
                manifest.m_source = "/" + original + "/" + ArchiveFile;
                {
                    ASSETCONVERTER::CAssetPackContext context;
                    ASSERT_TRUE( context.Open( manifest ) && context.IsArchiveMounted() );
                    ASSERT_TRUE( context.HasFile( "Walker/walker.gltf" ) && context.HasFile( "inner.zip" ) && !context.HasFile( "inner.zip/Deep/deep.gltf" ) );
                    CString problem;
                    ASSERT_TRUE( context.AddRequestedFile( "inner.zip/Deep/deep.gltf", problem ) );
                    CString::StringVector found;
                    ASSERT_TRUE( context.FindFilesByName( "deepskin.png", found ) && 1 == found.size() && vfs.FileExists( found[ 0 ] ) );
                }
                {
                    ASSETCONVERTER::CAssetPackContext context;
                    ASSERT_TRUE( context.Open( manifest ) );
                    ASSETCONVERTER::CAssetPackContext::TImporterVector importers;
                    ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry().GetImporters( importers );
                    context.ExpandArchives( importers );
                    ASSERT_TRUE( context.GetArchiveProblems().empty() );
                    ASSERT_TRUE( context.HasFile( "inner.zip/Deep/deep.gltf" ) && context.HasFile( "inner.zip/Deep/deepskin.png" ) && context.HasFile( "Walker/walker.gltf" ) );
                    ASSERT_TRUE( 1 == host.GetOpenCount() );
                }
                // what was opened inside the mounted source went with it
                ASSERT_TRUE( 0 == host.GetOpenCount() );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "A pack with 40 zips converts within the limits of open archives, without a lease and with fewer places than it has zips" )
            try
            {
                const UInt32 zips = 40;
                const CString many = "membertest/many/original";
                const CString buildFolder = CombinePath( dir, "manybuild" );
                CString::StringVector memberNames;
                memberNames.push_back( "model.gltf" );
                memberNames.push_back( "skin.png" );
                GUCEF::vector< CDynamicBuffer > memberContents;
                CDynamicBuffer png;
                ASSERT_TRUE( MakePng( 16, 16, png ) );
                const CString gltf = MakeTriangleGltf( "SM_Many", "skin.png" );
                CDynamicBuffer gltfBytes;
                gltfBytes.Append( gltf.C_String(), gltf.ByteSize()-1, true );
                memberContents.push_back( gltfBytes );
                memberContents.push_back( png );
                ASSERT_TRUE( CreateDirs( CombinePath( dir, "many/original/Zips" ) ) && CreateDirs( buildFolder ) );
                bool written = true;
                for ( UInt32 z=0; z<zips; ++z )
                    written = WriteZip( CombinePath( CombinePath( dir, "many/original/Zips" ), "part" + ToString( z ) + ".zip" ), memberNames, memberContents ) && written;
                ASSERT_TRUE( written );

                VFS::CVfsSubArchiveHost& host = vfs.GetSubArchiveHost();
                host.UnmountAll();
                const UInt32 maxOpen = host.GetMaxOpenSubArchives();
                ASSERT_TRUE( 64 == maxOpen && 16 == host.GetMaxOpenSubArchivesPerOwner() );
                host.SetMaxOpenSubArchives( 8 );

                CAssetConversionRequest request;
                request.pack.m_packId = "pkMany";
                request.pack.m_sourceId = "disk";
                request.pack.m_title = "Many zips";
                request.pack.m_licence.m_licenceClass = "owned";
                request.sourceVfsPath = many;
                request.convertedVfsFolder = "membertest/many/intermediate";
                request.cookedVfsFolder = "membertest/many/cooked";
                request.convertedPathPrefix = "intermediate";
                request.cookedPathPrefix = "cooked";
                TAssetRecordVector assets;
                CAssetConversionOutcome outcome;
                const TAssetStoreStatus converted = hook.ConvertPack( request, assets, outcome );
                if ( ASSETSTORE_STATUS_OK != converted )
                    GUCEF_ERROR_LOG( LOGLEVEL_IMPORTANT, "ArchiveMembers: " << outcome.message );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == converted );
                ASSERT_TRUE( zips == outcome.record.convertedCount + outcome.record.approximatedCount );
                ASSERT_TRUE( host.GetOpenCount() <= 8 );
                UInt32 leases = 0;
                for ( UInt32 z=0; z<zips; ++z )
                    leases += LeaseCount( many + "/Zips/part" + ToString( z ) + ".zip" );
                ASSERT_TRUE( 0 == leases );
                host.SetMaxOpenSubArchives( maxOpen );
                host.UnmountAll();
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        service.Close();
    }

    // the archives that stayed open without a lease go before the plugin that reads them
    vfs.GetSubArchiveHost().UnmountAll();
    UnmountDirectory( "members" );
    CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( MemberPluginGroup );
}

/*-------------------------------------------------------------------------*/

void
PerformHookRegenerationCacheTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ConverterHook.RegenerationCache" );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CString dir = MountFreshDirectory( "regencache", "regencachetest" );
    CreateDirs( CombinePath( dir, "main" ) );

    ASSETCONVERTER::CAssetPluginRegistry& plugins = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
    ASSETCONVERTER::TAssetCookerPtr cooker( GUCEF_NEW CPipelineTestCooker() );
    const bool registered = plugins.RegisterCooker( cooker );

    {
        CPipelineConverterHook hook;
        CConverterHookSettings hookSettings = hook.GetSettings();
        hookSettings.cookTarget = "testcook";
        hook.SetSettings( hookSettings );
        CAssetStoreServiceConfig config;
        config.implementationId = CAssetStoreServiceConfig::LocalImplementationId;
        config.primaryStore.locations.clear();
        CAssetStorageLocation main;
        main.locationId = "main";
        main.name = "Main";
        main.vfsRoot = "regencachetest/main";
        config.primaryStore.locations.push_back( main );
        config.primaryStore.defaultLocationId = "main";
        config.primaryStore.database.backendName = "vfstables";
        config.primaryStore.database.database = "regencachetest/catalogue/db";
        config.primaryStore.database.backendOptions.SetAllowMultipleValues( false );
        config.primaryStore.database.backendOptions.Set( "syncWrites", CVariant( "false" ) );
        config.loadDownloadQueue = false;
        config.startDownloads = false;
        config.converterHook = &hook;
        CLocalAssetStoreService service( config );
        CString packId;
        CString intermediate;

        GUCEF_TESTFW_TESTCASE( "A plain conversion of a pack that did not change keeps every asset" )
            try
            {
                ASSERT_TRUE( WriteGltfPack( "regencachetest/source/Regen", "Regen Pack", "{ \"name\": \"CC BY 4.0\" }", 2 ) );
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == service.Open() );
                CPrimaryAssetStore* store = service.GetPrimaryStore();
                ASSERT_TRUE( GUCEF_NULL != store );
                CAssetIngestRequest request;
                request.sourceId = "disk";
                request.contentPath = "regencachetest/source/Regen";
                request.keep = "both";
                CAssetIngestResult result;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store->Ingest( request, result ) && ASSETPACK_STATE_INGESTED == result.state );
                packId = result.packId;
                CAssetPackRecord pack;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store->GetPack( packId, pack ) );
                intermediate = CPackStorageLayout( pack.m_rootPath ).GetIntermediateFolder( "regencachetest/main", CString::Empty );
                ASSERT_TRUE( IsBothCached( *store, packId, intermediate ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "After a regeneration of the intermediate, put in place from its staging folder, a plain conversion keeps every asset" )
            try
            {
                ASSERT_TRUE( RegenerateStored( service, CAssetPipelineOperations::PackRegenerateIntermediate, packId ) );
                ASSERT_TRUE( IsBothCached( *service.GetPrimaryStore(), packId, intermediate ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "After a regeneration of the cooked files alone a plain conversion keeps every asset" )
            try
            {
                ASSERT_TRUE( RegenerateStored( service, CAssetPipelineOperations::PackRegenerateTarget, packId ) );
                ASSERT_TRUE( IsBothCached( *service.GetPrimaryStore(), packId, intermediate ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "After a regeneration of a rig edited asset a plain conversion keeps it, and a later change or removal of its document is seen" )
            try
            {
                CPrimaryAssetStore& store = *service.GetPrimaryStore();
                const CString document = intermediate + "/Models/SM_Tri_01.rigedit.json";
                ASSERT_TRUE( WriteVfsFile( document, CString( "{ \"format\": \"gucef.rigedit\", \"version\": 1, \"operations\": [] }" ) ) );
                CString first;
                CString second;
                ASSERT_TRUE( ConvertPlain( store, packId, intermediate, first, second ) && "cached" != first && "cached" == second );
                ASSERT_TRUE( RegenerateStored( service, CAssetPipelineOperations::PackRegenerateIntermediate, packId ) );
                ASSERT_TRUE( vfs.FileExists( document ) );
                ASSERT_TRUE( IsBothCached( store, packId, intermediate ) );

                // a regeneration of the one asset, then of the cooked files alone
                ASSERT_TRUE( RegenerateStored( service, CAssetPipelineOperations::AssetRegenerateIntermediate, packId, FirstModel ) );
                ASSERT_TRUE( IsBothCached( store, packId, intermediate ) );
                ASSERT_TRUE( RegenerateStored( service, CAssetPipelineOperations::AssetRegenerateTarget, packId, FirstModel ) );
                ASSERT_TRUE( IsBothCached( store, packId, intermediate ) );

                // changed after a regeneration
                ASSERT_TRUE( RegenerateStored( service, CAssetPipelineOperations::PackRegenerateIntermediate, packId ) );
                ASSERT_TRUE( WriteVfsFile( document, CString( "{ \"format\": \"gucef.rigedit\", \"version\": 1, \"operations\": [ ] }\n" ) ) );
                ASSERT_TRUE( ConvertPlain( store, packId, intermediate, first, second ) && "cached" != first && "cached" == second );
                ASSERT_TRUE( IsBothCached( store, packId, intermediate ) );

                // removed after a regeneration
                ASSERT_TRUE( RegenerateStored( service, CAssetPipelineOperations::PackRegenerateIntermediate, packId ) );
                ASSERT_TRUE( vfs.DeleteFile( document, true ) );
                ASSERT_TRUE( ConvertPlain( store, packId, intermediate, first, second ) && "cached" != first && "cached" == second );
                ASSERT_TRUE( IsBothCached( store, packId, intermediate ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "After a regeneration an output that is gone is made again, of that asset alone" )
            try
            {
                CPrimaryAssetStore& store = *service.GetPrimaryStore();
                ASSERT_TRUE( RegenerateStored( service, CAssetPipelineOperations::PackRegenerateIntermediate, packId ) );
                CAssetPackRecord pack;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == store.GetPack( packId, pack ) );
                const CString cooked = CPackStorageLayout( pack.m_rootPath ).GetCookedFolder( "regencachetest/main", CString::Empty );
                const CString mesh = cooked + "/" + packId + "/SM_Tri_01.mesh";
                ASSERT_TRUE( vfs.FileExists( mesh ) && vfs.DeleteFile( mesh, true ) );
                CString first;
                CString second;
                ASSERT_TRUE( ConvertPlain( store, packId, intermediate, first, second ) && "cached" != first && "cached" == second );
                ASSERT_TRUE( vfs.FileExists( mesh ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        service.Close();
    }

    if ( registered )
        plugins.UnregisterCooker( cooker->GetTargetName() );
    UnmountDirectory( "regencache" );
}

/*-------------------------------------------------------------------------*/
