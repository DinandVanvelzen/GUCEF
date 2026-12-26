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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ASSETSTORE_H
#include "gucefASSETSTORE.h"
#define GUCEF_ASSETSTORE_H
#endif /* GUCEF_ASSETSTORE_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef ASSETSTORECONVERTERHOOK_H
#include "AssetStoreConverterHook.h"
#define ASSETSTORECONVERTERHOOK_H
#endif /* ASSETSTORECONVERTERHOOK_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONCALL_H
#include "AssetStoreConverterHook_CPipelineOperationCall.h"
#define ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONCALL_H
#endif /* ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONCALL_H ? */

#ifndef TESTHOOKSUPPORT_H
#include "TestHookSupport.h"
#define TESTHOOKSUPPORT_H
#endif /* TESTHOOKSUPPORT_H ? */

#ifndef TESTPIPELINECOOKER_H
#include "TestPipelineCooker.h"
#define TESTPIPELINECOOKER_H
#endif /* TESTPIPELINECOOKER_H ? */

#include "TestHookTargets.h"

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

const char* const TargetsPluginGroup = "AssetStoreConverterHookTargets";
const char* const Base = "hooktargets";

bool
LoadCookerPlugin( const CString& name )
{
    #ifdef GUCEF_DEBUG_MODE
    const CString first = "$MODULEDIR$/" + name + "_d";
    const CString second = "$MODULEDIR$/" + name;
    #else
    const CString first = "$MODULEDIR$/" + name;
    const CString second = "$MODULEDIR$/" + name + "_d";
    #endif
    CPluginControl& pluginControl = CCoreGlobal::Instance()->GetPluginControl();
    if ( pluginControl.AddPluginFromDir( first, TargetsPluginGroup, true ) )
        return true;
    return pluginControl.AddPluginFromDir( second, TargetsPluginGroup, true );
}

bool
HasConverter( const CAssetConversionRecord& record, const CString& key )
{
    for ( CString::StringSet::const_iterator e=record.converters.begin(); e!=record.converters.end(); ++e )
        if ( 0 == (*e).HasSubstr( key + "/", true ) )
            return true;
    return false;
}

CAssetPackRecord
MakePack( void )
{
    CAssetPackRecord pack;
    pack.m_packId = "pkTargets";
    pack.m_sourceId = "disk";
    pack.m_title = "Targets pack";
    pack.m_licence.m_licenceClass = "attribution";
    pack.m_licence.m_name = "CC BY 4.0";
    return pack;
}

/** A request with the cooked areas of the two targets "ogre" and "testcook" below 'folder' */
void
MakeRequest( const CString& folder, CAssetConversionRequest& request )
{
    request = CAssetConversionRequest();
    request.pack = MakePack();
    request.sourceVfsPath = CString( Base ) + "/src";
    request.convertedVfsFolder = folder + "/intermediate";
    request.convertedPathPrefix = "intermediate";
    request.cookedVfsFolder = folder + "/gucef-ogre3d/pkTargets";
    request.cookedPathPrefix = "gucef-ogre3d";
    request.cookedResourcePath = "pkTargets";
    request.targetEntries.push_back( CAssetConversionTargetEntry( "ogre", request.cookedVfsFolder, request.cookedPathPrefix, request.cookedResourcePath ) );
    request.targetEntries.push_back( CAssetConversionTargetEntry( "testcook", folder + "/testcook/pkTargets", "testcook", "pkTargets" ) );
}

TAssetRecordVector
MakeAssets( void )
{
    TAssetRecordVector assets;
    for ( UInt32 m=1; m<=2; ++m )
    {
        CAssetRecord asset;
        asset.m_assetId = "asTargets" + ToString( m );
        asset.m_packId = "pkTargets";
        asset.m_name = "SM_Tri_0" + ToString( m );
        asset.m_kind = "static-model";
        asset.m_sourceFormat = "gltf";
        asset.m_originalPath = "Models/SM_Tri_0" + ToString( m ) + ".gltf";
        assets.push_back( asset );
    }
    return assets;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformHookCookTargetTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ConverterHook.CookTargets" );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    ASSETCONVERTER::CAssetPluginRegistry& plugins = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
    ASSETCONVERTER::TAssetCookerPtr ogre;
    if ( !plugins.TryGetCooker( "ogre", ogre ) )
        LoadCookerPlugin( "assetcookerOGRE" );
    const bool ogreLoaded = plugins.TryGetCooker( "ogre", ogre );
    ASSETCONVERTER::TAssetCookerPtr second;
    const bool secondWasThere = plugins.TryGetCooker( "testcook", second );
    if ( !secondWasThere )
    {
        second = ASSETCONVERTER::TAssetCookerPtr( GUCEF_NEW CPipelineTestCooker() );
        plugins.RegisterCooker( second );
    }
    MountFreshDirectory( "hooktargets", Base );

    GUCEF_TESTFW_TESTCASE( "Settings: the list of targets round trips, has no duplicates, and replaces the single target" )
        try
        {
            CConverterHookSettings settings;
            CString::StringVector listed;
            settings.GetListedCookTargets( listed );
            ASSERT_TRUE( listed.empty() && settings.cookTargets.empty() );

            settings.cookTarget = "ogre";
            settings.GetListedCookTargets( listed );
            ASSERT_TRUE( 1 == listed.size() && "ogre" == listed[ 0 ] );

            settings.cookTargets.push_back( "ogrenext" );
            settings.cookTargets.push_back( CString::Empty );
            settings.cookTargets.push_back( "ogre" );
            settings.cookTargets.push_back( "ogrenext" );
            settings.GetListedCookTargets( listed );
            ASSERT_TRUE( 2 == listed.size() && "ogrenext" == listed[ 0 ] && "ogre" == listed[ 1 ] );

            CDataNode node( "settings", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( settings.Serialize( node, CDataNodeSerializableSettings() ) );
            CConverterHookSettings back;
            ASSERT_TRUE( back.Deserialize( node, CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( "ogre" == back.cookTarget && 4 == back.cookTargets.size() );
            back.GetListedCookTargets( listed );
            ASSERT_TRUE( 2 == listed.size() && "ogrenext" == listed[ 0 ] && "ogre" == listed[ 1 ] );

            // a document without the list keeps the single target and an empty list
            CDataNode single( "settings", GUCEF_DATATYPE_OBJECT );
            single.SetAttribute( "cookTarget", "ogre" );
            ASSERT_TRUE( back.Deserialize( single, CDataNodeSerializableSettings() ) );
            ASSERT_TRUE( back.cookTargets.empty() && "ogre" == back.cookTarget );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Manifest: every target of the request that is cooked gets its output and resource path; the list sets the order" )
        try
        {
            CPipelineConverterHook hook;
            CConverterHookSettings settings = hook.GetSettings();
            settings.cookTargets.push_back( "testcook" );
            settings.cookTargets.push_back( "ogre" );
            hook.SetSettings( settings );
            CAssetConversionRequest request;
            MakeRequest( "hooktargets/manifest", request );
            request.targetEntries[ 1 ].cookedResourcePath = "other/pkTargets";
            ASSETCONVERTER::CAssetPackManifest manifest;
            CString problem;
            ASSERT_TRUE( ogreLoaded && hook.BuildManifest( request, manifest, problem ) );
            ASSERT_TRUE( 2 == manifest.m_cookTargets.size() && "testcook" == manifest.m_cookTargets[ 0 ] && "ogre" == manifest.m_cookTargets[ 1 ] );
            ASSERT_TRUE( 2 == manifest.m_targetOutputs.size() );
            if ( 2 != manifest.m_targetOutputs.size() )
                throw 1;
            ASSERT_TRUE( "testcook" == manifest.m_targetOutputs[ 0 ].target && "/hooktargets/manifest/testcook/pkTargets" == manifest.m_targetOutputs[ 0 ].output && "other/pkTargets" == manifest.m_targetOutputs[ 0 ].outputResourcePath );
            ASSERT_TRUE( "ogre" == manifest.m_targetOutputs[ 1 ].target && "/hooktargets/manifest/gucef-ogre3d/pkTargets" == manifest.m_targetOutputs[ 1 ].output && "pkTargets" == manifest.m_targetOutputs[ 1 ].outputResourcePath );
            ASSERT_TRUE( "hooktargets/manifest/gucef-ogre3d/pkTargets" == manifest.GetOutputPath() && "pkTargets" == manifest.m_outputResourcePath );

            // a request without a list of targets keeps the single output of the default target
            CAssetConversionRequest legacy = request;
            legacy.targetEntries.clear();
            ASSERT_TRUE( hook.BuildManifest( legacy, manifest, problem ) );
            ASSERT_TRUE( manifest.m_targetOutputs.empty() && "hooktargets/manifest/gucef-ogre3d/pkTargets" == manifest.GetOutputPath() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A listed target without a cooker is reported at the settings and left out of the manifest while another listed target has its cooker" )
        try
        {
            CPipelineConverterHook hook;
            CConverterHookSettings settings = hook.GetSettings();
            settings.cookTargets.push_back( "ogre" );
            settings.cookTargets.push_back( "nosuchtarget" );
            hook.SetSettings( settings );
            CString::StringVector missing;
            ASSERT_TRUE( ogreLoaded && !hook.CheckCookTargets( missing ) );
            ASSERT_TRUE( 1 == missing.size() && "nosuchtarget" == missing[ 0 ] );
            CString::StringVector run;
            CPipelineConverterHook::GetCookTargetsOfRun( settings, run );
            ASSERT_TRUE( 1 == run.size() && "ogre" == run[ 0 ] );
            CAssetConversionRequest request;
            MakeRequest( "hooktargets/missing", request );
            ASSETCONVERTER::CAssetPackManifest manifest;
            CString problem;
            ASSERT_TRUE( hook.BuildManifest( request, manifest, problem ) );
            ASSERT_TRUE( 1 == manifest.m_cookTargets.size() && "ogre" == manifest.m_cookTargets[ 0 ] && 1 == manifest.m_targetOutputs.size() );

            // no listed target has a cooker: the list stays, the run fails for the missing cooker
            settings.cookTargets.clear();
            settings.cookTargets.push_back( "nosuchtarget" );
            CPipelineConverterHook::GetCookTargetsOfRun( settings, run );
            ASSERT_TRUE( 1 == run.size() && "nosuchtarget" == run[ 0 ] );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The operations of the pipeline take the targets named, else the enabled targets of the store that have a cooker" )
        try
        {
            CAssetPipelineRequest named;
            named.cookTargets.push_back( "testcook" );
            CAssetServiceDocument result;
            CPipelineOperationSettings operationSettings;
            CString::StringVector targets;
            CPipelineOperationCall namedCall( named, GUCEF_NULL, result, operationSettings );
            namedCall.GetCookTargets( targets );
            ASSERT_TRUE( 1 == targets.size() && "testcook" == targets[ 0 ] );

            CAssetPipelineRequest unnamed;
            CPipelineOperationCall unnamedCall( unnamed, GUCEF_NULL, result, operationSettings );
            unnamedCall.GetCookTargets( targets );
            // "ogre" is enabled and loaded; "ogrenext" is disabled in the built-in table and "testcook" is not in it
            ASSERT_TRUE( ogreLoaded && 1 == targets.size() && "ogre" == targets[ 0 ] );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END;

    CAssetConversionOutcome both;
    {
        CPipelineConverterHook hook;
        CConverterHookSettings settings = hook.GetSettings();
        settings.cookTargets.push_back( "ogre" );
        settings.cookTargets.push_back( "testcook" );
        hook.SetSettings( settings );

        GUCEF_TESTFW_TESTCASE( "One run with the real Ogre cooker and a second cooker fills both cooked areas, with one report and one cache entry for both targets" )
            try
            {
                ASSERT_TRUE( ogreLoaded && WriteGltfPack( CString( Base ) + "/src", "Targets Pack", "{ \"name\": \"CC BY 4.0\" }", 2 ) );
                CAssetConversionRequest request;
                MakeRequest( "hooktargets/both", request );
                TAssetRecordVector assets = MakeAssets();
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.ConvertPack( request, assets, both ) );
                ASSERT_TRUE( 2 == both.record.convertedCount && 0 == both.record.failedCount );
                ASSERT_TRUE( vfs.FileExists( "hooktargets/both/gucef-ogre3d/pkTargets/references.json" ) && vfs.FileExists( "hooktargets/both/gucef-ogre3d/pkTargets/sizes.json" ) );
                ASSERT_TRUE( vfs.FileExists( "hooktargets/both/testcook/pkTargets/references.json" ) && vfs.FileExists( "hooktargets/both/testcook/pkTargets/sizes.json" ) );
                ASSERT_TRUE( vfs.FileExists( "hooktargets/both/testcook/pkTargets/pkTargets/SM_Tri_01.mesh" ) );
                ASSERT_FALSE( vfs.DirExists( "hooktargets/both/gucef-ogre3d/pkTargets/ogre" ) || vfs.DirExists( "hooktargets/both/testcook/pkTargets/testcook" ) );
                ASSERT_TRUE( vfs.FileExists( "hooktargets/both/intermediate/report.json" ) );
                ASSERT_TRUE( HasConverter( both.record, "cooker:ogre" ) && HasConverter( both.record, "cooker:testcook" ) );
                CString reason;
                ASSERT_FALSE( hook.IsConversionStale( both.record, reason ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "A conversion that was not cooked for a listed target is stale, one that was is not" )
            try
            {
                CAssetConversionRecord recorded = both.record;
                CString reason;
                ASSERT_TRUE( HasConverter( recorded, "cooker:testcook" ) );
                for ( CString::StringSet::iterator e=recorded.converters.begin(); e!=recorded.converters.end(); )
                {
                    if ( 0 == (*e).HasSubstr( "cooker:testcook/", true ) )
                        recorded.converters.erase( e++ );
                    else
                        ++e;
                }
                ASSERT_TRUE( hook.IsConversionStale( recorded, reason ) && reason.HasSubstr( "cook target testcook" ) >= 0 );
                ASSERT_FALSE( hook.IsConversionStale( both.record, reason ) );

                // a listed target without a cooker does not make a conversion stale
                CConverterHookSettings withMissing = hook.GetSettings();
                withMissing.cookTargets.push_back( "nosuchtarget" );
                CPipelineConverterHook other( withMissing );
                ASSERT_FALSE( other.IsConversionStale( both.record, reason ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "A run of one target keeps the files and the cache entry of the other target: the next run of both finds both cached" )
            try
            {
                CConverterHookSettings one = hook.GetSettings();
                one.cookTargets.clear();
                one.cookTargets.push_back( "ogre" );
                CPipelineConverterHook oneHook( one );
                CAssetConversionRequest request;
                MakeRequest( "hooktargets/both", request );
                request.reconvert = true;
                TAssetRecordVector assets = MakeAssets();
                CAssetConversionOutcome outcome;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == oneHook.ConvertPack( request, assets, outcome ) );
                ASSERT_TRUE( HasConverter( outcome.record, "cooker:ogre" ) && !HasConverter( outcome.record, "cooker:testcook" ) );
                ASSERT_TRUE( vfs.FileExists( "hooktargets/both/testcook/pkTargets/pkTargets/SM_Tri_01.mesh" ) );

                request.reconvert = false;
                CAssetConversionOutcome again;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == hook.ConvertPack( request, assets, again ) );
                ASSERT_TRUE( 2 == again.record.cachedCount && 0 == again.record.convertedCount );
                ASSERT_TRUE( vfs.FileExists( "hooktargets/both/testcook/pkTargets/pkTargets/SM_Tri_01.mesh" ) && vfs.FileExists( "hooktargets/both/gucef-ogre3d/pkTargets/references.json" ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "A run for two targets that fails takes its cooked files away from the areas of both, and leaves a file that is not of the run" )
            try
            {
                ASSERT_TRUE( WriteGltfPack( CString( Base ) + "/srcbroken", "Targets broken", "{ \"name\": \"CC BY 4.0\" }", 2 ) );
                ASSERT_TRUE( WriteVfsFile( CString( Base ) + "/srcbroken/Models/SM_Tri_02.gltf", CString( "this is not JSON at all" ) ) );
                ASSERT_TRUE( WriteVfsFile( "hooktargets/failed/testcook/pkTargets/kept.txt", CString( "of another run" ) ) );
                CAssetConversionRequest request;
                MakeRequest( "hooktargets/failed", request );
                request.sourceVfsPath = CString( Base ) + "/srcbroken";

                // with the partial result kept both areas have the file of the model that converts
                request.keepPartialResult = true;
                TAssetRecordVector assets = MakeAssets();
                CAssetConversionOutcome outcome;
                ASSERT_TRUE( ASSETSTORE_STATUS_FAILED == hook.ConvertPack( request, assets, outcome ) );
                CString::StringVector cooked;
                vfs.GetFileList( cooked, "hooktargets/failed/testcook/pkTargets", true, true, "*.mesh", GUCEF_UINT32MAX );
                ASSERT_TRUE( !cooked.empty() );
                cooked.clear();
                vfs.GetFileList( cooked, "hooktargets/failed/gucef-ogre3d/pkTargets", true, true, "*.mesh", GUCEF_UINT32MAX );
                ASSERT_TRUE( !cooked.empty() );

                request.keepPartialResult = false;
                request.reconvert = true;
                assets = MakeAssets();
                ASSERT_TRUE( ASSETSTORE_STATUS_FAILED == hook.ConvertPack( request, assets, outcome ) );
                cooked.clear();
                vfs.GetFileList( cooked, "hooktargets/failed/gucef-ogre3d/pkTargets", true, true, "*.mesh", GUCEF_UINT32MAX );
                ASSERT_TRUE( cooked.empty() );
                cooked.clear();
                vfs.GetFileList( cooked, "hooktargets/failed/testcook/pkTargets", true, true, CString::Empty, GUCEF_UINT32MAX );
                ASSERT_TRUE( 1 == cooked.size() && cooked[ 0 ].HasSubstr( "kept.txt" ) >= 0 );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "A listed target without a cooker: the run cooks the other target and the missing one is not recorded" )
            try
            {
                CConverterHookSettings withMissing = hook.GetSettings();
                withMissing.cookTargets.clear();
                withMissing.cookTargets.push_back( "nosuchtarget" );
                withMissing.cookTargets.push_back( "ogre" );
                CPipelineConverterHook missingHook( withMissing );
                CAssetConversionRequest request;
                MakeRequest( "hooktargets/missing", request );
                TAssetRecordVector assets = MakeAssets();
                CAssetConversionOutcome outcome;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == missingHook.ConvertPack( request, assets, outcome ) );
                ASSERT_TRUE( HasConverter( outcome.record, "cooker:ogre" ) && !HasConverter( outcome.record, "cooker:nosuchtarget" ) );
                ASSERT_TRUE( vfs.FileExists( "hooktargets/missing/gucef-ogre3d/pkTargets/references.json" ) );
                ASSERT_FALSE( vfs.DirExists( "hooktargets/missing/testcook" ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;

        GUCEF_TESTFW_TESTCASE( "One run with the Ogre cooker and the OgreNext cooker fills the cooked areas of both, and one of the targets alone leaves the other's files" )
            try
            {
                LoadCookerPlugin( "assetcookerOGRENEXT" );
                ASSETCONVERTER::TAssetCookerPtr ogreNext;
                ASSERT_TRUE( ogreLoaded && plugins.TryGetCooker( "ogrenext", ogreNext ) );
                CConverterHookSettings lines = hook.GetSettings();
                lines.cookTargets.clear();
                lines.cookTargets.push_back( "ogre" );
                lines.cookTargets.push_back( "ogrenext" );
                CPipelineConverterHook linesHook( lines );
                CAssetConversionRequest request;
                MakeRequest( "hooktargets/lines", request );
                request.targetEntries[ 1 ] = CAssetConversionTargetEntry( "ogrenext", "hooktargets/lines/gucef-ogrenext/pkTargets", "gucef-ogrenext", "pkTargets" );
                TAssetRecordVector assets = MakeAssets();
                CAssetConversionOutcome outcome;
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == linesHook.ConvertPack( request, assets, outcome ) );
                ASSERT_TRUE( 2 == outcome.record.convertedCount && 0 == outcome.record.failedCount );
                ASSERT_TRUE( HasConverter( outcome.record, "cooker:ogre" ) && HasConverter( outcome.record, "cooker:ogrenext" ) );
                ASSERT_TRUE( vfs.FileExists( "hooktargets/lines/gucef-ogre3d/pkTargets/references.json" ) && vfs.FileExists( "hooktargets/lines/gucef-ogre3d/pkTargets/sizes.json" ) );
                ASSERT_TRUE( vfs.FileExists( "hooktargets/lines/gucef-ogrenext/pkTargets/references.json" ) && vfs.FileExists( "hooktargets/lines/gucef-ogrenext/pkTargets/sizes.json" ) );
                ASSERT_TRUE( vfs.FileExists( "hooktargets/lines/gucef-ogre3d/pkTargets/Models/SM_Tri_01/mesh0.mesh" ) && vfs.FileExists( "hooktargets/lines/gucef-ogrenext/pkTargets/Models/SM_Tri_01/mesh0.mesh" ) );

                CConverterHookSettings one = lines;
                one.cookTargets.pop_back();
                CPipelineConverterHook oneHook( one );
                request.reconvert = true;
                CAssetConversionOutcome alone;
                assets = MakeAssets();
                ASSERT_TRUE( ASSETSTORE_STATUS_OK == oneHook.ConvertPack( request, assets, alone ) );
                ASSERT_TRUE( vfs.FileExists( "hooktargets/lines/gucef-ogrenext/pkTargets/Models/SM_Tri_01/mesh0.mesh" ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END;
    }

    if ( !secondWasThere )
        plugins.UnregisterCooker( second->GetTargetName() );
    UnmountDirectory( "hooktargets" );
    // the cooker is code of the plugin: no reference may outlive the unload
    ogre.Unlink();
    CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( TargetsPluginGroup );
}
