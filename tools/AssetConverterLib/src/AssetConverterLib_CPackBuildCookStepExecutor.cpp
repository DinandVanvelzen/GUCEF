/*
 *  AssetConverterLib: cooks an intermediate for an engine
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

#include <algorithm>

#include <algorithm>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCACHEENTRY_H
#include "AssetConverterLib_CAssetCacheEntry.h"
#define ASSETCONVERTERLIB_CASSETCACHEENTRY_H
#endif /* ASSETCONVERTERLIB_CASSETCACHEENTRY_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKMANIFEST_H
#include "AssetConverterLib_CAssetPackManifest.h"
#define ASSETCONVERTERLIB_CASSETPACKMANIFEST_H
#endif /* ASSETCONVERTERLIB_CASSETPACKMANIFEST_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#include "AssetConverterLib_CAssetPluginRegistry.h"
#define ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPHASELOCK_H
#include "AssetConverterLib_CCookPhaseLock.h"
#define ASSETCONVERTERLIB_CCOOKPHASELOCK_H
#endif /* ASSETCONVERTERLIB_CCOOKPHASELOCK_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPROFILE_H
#include "AssetConverterLib_CCookProfile.h"
#define ASSETCONVERTERLIB_CCOOKPROFILE_H
#endif /* ASSETCONVERTERLIB_CCOOKPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKSETTINGS_H
#include "AssetConverterLib_CCookSettings.h"
#define ASSETCONVERTERLIB_CCOOKSETTINGS_H
#endif /* ASSETCONVERTERLIB_CCOOKSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CIASSETCOOKER_H
#include "AssetConverterLib_CIAssetCooker.h"
#define ASSETCONVERTERLIB_CIASSETCOOKER_H
#endif /* ASSETCONVERTERLIB_CIASSETCOOKER_H ? */

#ifndef ASSETCONVERTERLIB_CIASSETIMPORTER_H
#include "AssetConverterLib_CIAssetImporter.h"
#define ASSETCONVERTERLIB_CIASSETIMPORTER_H
#endif /* ASSETCONVERTERLIB_CIASSETIMPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CIMPORTSETTINGSBUILDER_H
#include "AssetConverterLib_CImportSettingsBuilder.h"
#define ASSETCONVERTERLIB_CIMPORTSETTINGSBUILDER_H
#endif /* ASSETCONVERTERLIB_CIMPORTSETTINGSBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCONVERTSTEPEXECUTOR_H
#include "AssetConverterLib_CPackBuildConvertStepExecutor.h"
#define ASSETCONVERTERLIB_CPACKBUILDCONVERTSTEPEXECUTOR_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCONVERTSTEPEXECUTOR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSOURCE_H
#include "AssetConverterLib_CPackBuildSource.h"
#define ASSETCONVERTERLIB_CPACKBUILDSOURCE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSOURCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#include "AssetConverterLib_CPackBuildStep.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEP_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#include "AssetConverterLib_CPackBuildStepContext.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#include "AssetConverterLib_CPackBuildStepResult.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#include "AssetConverterLib_CPackProjectItem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTITEM_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTLINK_H
#include "AssetConverterLib_CPackProjectLink.h"
#define ASSETCONVERTERLIB_CPACKPROJECTLINK_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTLINK_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODER_H
#include "AssetConverterLib_CTextureEncoder.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODER_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#include "AssetConverterLib_CPlatformProfileResolver.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CPackBuildCookStepExecutor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const size_t MaxNamedErrors = 3;

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CAssetPluginRegistry&
GetPlugins( void )
{GUCEF_TRACE;

    return CAssetConverterGlobal::Instance()->GetPluginRegistry();
}

/*-------------------------------------------------------------------------*/

bool
IsScene( const CORE::CString& path )
{GUCEF_TRACE;

    return path.EndsWith( ".scene" ) || path.EndsWith( ".scene.json" );
}

/*-------------------------------------------------------------------------*/

bool
IsMesh( const CORE::CString& path )
{GUCEF_TRACE;

    return "mesh" == CVfsPaths::ExtensionOf( path );
}

/*-------------------------------------------------------------------------*/

/**
 *  The file for a wanted name: with the same extension, the longest one that any file has ("a.scene.json" asks for a
 *  ".scene.json" first and then for a ".json"). Of several the one with the wanted name, else the first
 */
CORE::CString
SelectMainFile( const CORE::CString::StringVector& files, const CORE::CString& wantedName, bool& isAmbiguous )
{GUCEF_TRACE;

    isAmbiguous = false;
    CORE::CString rest = wantedName;
    Int32 dot = rest.HasChar( '.', true );
    while ( dot >= 0 )
    {
        const CORE::CString ending = rest.CutChars( (UInt32) dot, true );
        CORE::CString found;
        UInt32 count = 0;
        for ( size_t i=0; i<files.size(); ++i )
        {
            if ( !files[ i ].EndsWith( ending ) )
                continue;
            if ( CVfsPaths::NameOf( files[ i ] ) == wantedName )
                return files[ i ];
            if ( found.IsNULLOrEmpty() )
                found = files[ i ];
            ++count;
        }
        if ( count > 0 )
        {
            isAmbiguous = count > 1;
            return found;
        }
        rest = ending.CutChars( 1, true );
        dot = rest.HasChar( '.', true );
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** The number of characters that two paths have in common at their ends, in whole segments */
UInt32
GetCommonEnding( const CORE::CString& first, const CORE::CString& second )
{GUCEF_TRACE;

    const CORE::CString::StringVector a = first.ParseElements( '/', false );
    const CORE::CString::StringVector b = second.ParseElements( '/', false );
    UInt32 length = 0;
    for ( size_t i=1; i<=a.size() && i<=b.size() && a[ a.size()-i ] == b[ b.size()-i ]; ++i )
        length += a[ a.size()-i ].Length() + 1;
    return length;
}

/*-------------------------------------------------------------------------*/

/** The hash that the converter records for the settings of an asset when it cooks for the profile, of a store without settings of its own */
CORE::CString
MakeStoreSettingsHash( const CPackBuildSource& source, const CAssetCacheEntry& entry, const CCookProfile& profile )
{GUCEF_TRACE;

    static const CORE::CString importerPrefix = "importer:";
    TAssetImporterPtr importer;
    CAssetCacheEntry::TPluginVersionMap::const_iterator p = entry.m_plugins.begin();
    while ( p != entry.m_plugins.end() )
    {
        if ( (*p).first.StartsWith( importerPrefix ) )
            GetPlugins().TryGetImporter( (*p).first.CutChars( importerPrefix.Length(), true ), importer );
        ++p;
    }
    if ( importer.IsNULL() )
        return CORE::CString::Empty;

    CAssetPackManifest manifest;
    manifest.m_source = "/" + CPackBuildConvertStepExecutor::GetSourceFolder( source );
    manifest.m_intermediate = "/" + source.GetIntermediateVfsFolder();
    manifest.m_cookProfiles.push_back( profile );

    CORE::CDataNode defaults( "settings", GUCEF_DATATYPE_OBJECT );
    importer->GetDefaultSettings( defaults );
    CORE::CDataNode settings;
    CORE::CString::StringVector layers;
    CImportSettingsBuilder::Build( defaults, manifest, source.GetLink().GetAssetPath(), importer->GetName(), settings, layers );

    UInt32 maxBones = 0;
    p = entry.m_cookedBy.begin();
    while ( p != entry.m_cookedBy.end() )
    {
        TAssetCookerPtr cooker;
        const UInt32 limit = GetPlugins().TryGetCooker( (*p).first, cooker ) ? cooker->GetMaxBonesPerSubMesh() : 0;
        if ( limit > 0 && ( 0 == maxBones || limit < maxBones ) )
            maxBones = limit;
        ++p;
    }
    CORE::CDataNode processing;
    manifest.GetProcessingSettings( processing );
    processing.DelChild( "cookTargets" );
    processing.SetAttribute( "maxBones", maxBones );

    CORE::CDataNode keySettings( "settings", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* effective = keySettings.AddChild( settings );
    effective->SetName( "effective" );
    keySettings.SetAttribute( "processing", CCanonicalJson::Hash( processing ) );
    return CCanonicalJson::Hash( keySettings );
}

/*-------------------------------------------------------------------------*/

void
AddReferences( CORE::CDataNode& references, const CORE::CString& file, const CORE::CString::StringVector& named )
{GUCEF_TRACE;

    if ( named.empty() )
        return;
    CORE::CDataNode* list = references.FindOrAddChild( file, GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<named.size(); ++i )
        list->AddValueAsChild( named[ i ] );
}

}

/*-------------------------------------------------------------------------*/

CPackBuildCookStepExecutor::CPackBuildCookStepExecutor( void )
    : CIPackBuildStepExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildCookStepExecutor::~CPackBuildCookStepExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildCookStepExecutor::GetOperation( void ) const
{GUCEF_TRACE;

    return CPackBuildStep::OperationCook;
}

/*-------------------------------------------------------------------------*/

UInt32
CPackBuildCookStepExecutor::GetVersion( void ) const
{GUCEF_TRACE;

    return 1;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCookStepExecutor::RunsAlone( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCookStepExecutor::IsBlocked( const CPackBuildStepContext& context, CORE::CString& reason ) const
{GUCEF_TRACE;

    reason.Clear();
    const CORE::CString engine = CPackProject::ReadText( GetSettings( context ), "engine" );
    TAssetCookerPtr cooker;
    if ( !GetPlugins().TryGetCooker( engine, cooker ) )
        reason = "No cooker for the engine \"" + engine + "\" is loaded, plugin assetcooker" + engine.Uppercase();
    return !reason.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CPackBuildCookStepExecutor::GetPluginVersions( const CPackBuildStepContext& context, CORE::CDataNode& versions ) const
{GUCEF_TRACE;

    versions.Clear();
    versions.SetNodeType( GUCEF_DATATYPE_OBJECT );
    versions.SetAttribute( "converter", CAssetConverterGlobal::GetConverterVersion() );
    TAssetCookerPtr cooker;
    if ( GetPlugins().TryGetCooker( CPackProject::ReadText( GetSettings( context ), "engine" ), cooker ) )
        versions.SetAttribute( "cooker:" + cooker->GetTargetName(), CTextureEncoder::GetCacheVersion( cooker->GetVersion() ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildCookStepExecutor::MakeResourcePath( const CORE::CString& packPath, const CORE::CString& assetPath )
{GUCEF_TRACE;

    const CORE::CString folder = CVfsPaths::FolderOf( packPath );
    const CORE::CString assetFolder = CVfsPaths::WithoutExtension( CVfsPaths::Normalize( assetPath ) );
    if ( folder == assetFolder )
        return CORE::CString::Empty;
    if ( folder.EndsWith( "/" + assetFolder ) )
        return folder.CutChars( assetFolder.Length() + 1, false );
    return MakeOutputPath( packPath, assetPath ).IsNULLOrEmpty() ? folder : CVfsPaths::FolderOf( folder );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildCookStepExecutor::MakeOutputPath( const CORE::CString& packPath, const CORE::CString& assetPath )
{GUCEF_TRACE;

    const CORE::CString folder = CVfsPaths::FolderOf( packPath );
    const CORE::CString assetFolder = CVfsPaths::WithoutExtension( CVfsPaths::Normalize( assetPath ) );
    const CORE::CString name = CVfsPaths::NameOf( folder );
    if ( name.IsNULLOrEmpty() || folder == assetFolder || folder.EndsWith( "/" + assetFolder ) || !CVfsPaths::NameOf( packPath ).StartsWith( name + "." ) )
        return CORE::CString::Empty;
    return name;
}

/*-------------------------------------------------------------------------*/

void
CPackBuildCookStepExecutor::GetCompanions( const CPackBuildStepResult& result, CORE::CString::StringVector& files )
{GUCEF_TRACE;

    files.clear();
    CORE::CString::StringSet needed;
    CORE::CString::StringSet named;
    const CORE::CDataNode* references = result.GetDetails().FindChild( "references" );
    if ( GUCEF_NULL != references )
    {
        CORE::CDataNode::const_iterator i = references->ConstBegin();
        while ( i != references->ConstEnd() )
        {
            CORE::CString::StringVector targets;
            CPackProject::ReadTextList( *references, (*i)->GetName(), targets );
            for ( size_t t=0; t<targets.size(); ++t )
                if ( targets[ t ] != (*i)->GetName() )
                    named.insert( targets[ t ] );
            ++i;
        }
        CORE::CString::StringVector queue( 1, result.GetMainFile() );
        for ( size_t q=0; q<queue.size(); ++q )
        {
            CORE::CString::StringVector targets;
            CPackProject::ReadTextList( *references, queue[ q ], targets );
            for ( size_t t=0; t<targets.size(); ++t )
                if ( needed.insert( targets[ t ] ).second )
                    queue.push_back( targets[ t ] );
        }
    }
    const bool isWhole = IsScene( result.GetMainFile() );
    for ( size_t i=0; i<result.GetFiles().size(); ++i )
    {
        const CORE::CString& file = result.GetFiles()[ i ];
        const bool isOther = named.end() == named.find( file ) && !IsScene( file ) && !IsMesh( file );
        if ( file != result.GetMainFile() ? ( isWhole || isOther || needed.end() != needed.find( file ) ) : needed.end() != needed.find( file ) )
            files.push_back( file );
    }
    std::sort( files.begin(), files.end() );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCookStepExecutor::FindInStore( const CPackBuildSource& source, const CORE::CString& engine, const CCookProfile& profile, const CORE::CString& packPath,
                                         CORE::CString& vfsFolder, CPackBuildStepResult& result, CORE::CString& reason )
{GUCEF_TRACE;

    vfsFolder.Clear();
    result = CPackBuildStepResult();
    reason.Clear();
    const CORE::CDataNode* cooked = source.GetCooked().FindChild( engine );
    if ( GUCEF_NULL == cooked )
    {
        if ( source.GetCooked().HasChildren() )
            reason = "cooked again because the store has it for another engine only";
        return false;
    }
    if ( CPackProject::ReadFlag( *cooked, "stale", true ) )
    {
        reason = "cooked again because the cook of the store is stale";
        return false;
    }
    TAssetCookerPtr cooker;
    if ( GetPlugins().TryGetCooker( engine, cooker ) && CTextureEncoder::GetCacheVersion( cooker->GetVersion() ) != (UInt32) CPackProject::ReadNumber( *cooked, "cookerVersion", 0 ) )
    {
        reason = "cooked again because the store has it from another version of the cooker";
        return false;
    }
    CAssetCacheEntry entry;
    if ( !entry.Load( CAssetCacheEntry::GetEntryPath( source.GetIntermediateVfsFolder(), source.GetLink().GetAssetPath() ) ) )
    {
        reason = "cooked again because the store has no record of its cook";
        return false;
    }
    const CORE::CString settingsHash = CPackProject::ReadText( *cooked, "settingsHash" );
    if ( settingsHash.IsNULLOrEmpty() || settingsHash != MakeStoreSettingsHash( source, entry, profile ) )
    {
        reason = "cooked again because the store has it with other settings";
        return false;
    }

    // the record can name the folder the files were made in: what the main file has in common at its end tells where they are
    const CORE::CString mainPath = CVfsPaths::Normalize( CPackProject::ReadText( *cooked, "vfsPath" ) );
    CORE::CString recordedMain;
    UInt32 common = 0;
    for ( size_t f=0; f<entry.m_files.size(); ++f )
    {
        if ( !entry.m_files[ f ].IsCooked() || entry.m_files[ f ].target != engine )
            continue;
        const CORE::CString recorded = CVfsPaths::Normalize( entry.m_files[ f ].path );
        const UInt32 length = GetCommonEnding( recorded, mainPath );
        if ( length > common )
        {
            common = length;
            recordedMain = recorded;
        }
    }
    const CORE::CString resourcePath = CVfsPaths::Normalize( CPackProject::ReadText( *cooked, "resourcePath" ) );
    const Int32 packAt = ( "/" + mainPath ).HasSubstr( "/" + resourcePath + "/", true );
    if ( 0 == common || resourcePath.IsNULLOrEmpty() || packAt < 0 )
    {
        reason = "cooked again because the record of the store does not fit its files";
        return false;
    }
    const CORE::CString recordedRoot = common >= recordedMain.Length() ? CORE::CString::Empty : recordedMain.CutChars( common, false );
    const CORE::CString root = common >= mainPath.Length() ? CORE::CString::Empty : mainPath.CutChars( common, false );
    vfsFolder = packAt > 0 ? mainPath.SubstrToIndex( (UInt32) packAt - 1, true ) : CORE::CString::Empty;

    typedef GUCEF::map< CORE::CString, CORE::CString > TNameMap;
    TNameMap names;
    for ( size_t f=0; f<entry.m_files.size(); ++f )
    {
        if ( !entry.m_files[ f ].IsCooked() || entry.m_files[ f ].target != engine )
            continue;
        const CORE::CString recorded = CVfsPaths::Normalize( entry.m_files[ f ].path );
        CORE::CString rest;
        CORE::CString name;
        const bool isBelow = recordedRoot.IsNULLOrEmpty() ? true : CVfsPaths::MakeRelative( recordedRoot, recorded, rest );
        const CORE::CString path = CVfsPaths::Join( root, recordedRoot.IsNULLOrEmpty() ? recorded : rest );
        if ( !isBelow || !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) || ( !vfsFolder.IsNULLOrEmpty() && !CVfsPaths::MakeRelative( vfsFolder, path, name ) ) )
        {
            reason = "cooked again because the store does not have all of its files";
            return false;
        }
        names[ recorded ] = vfsFolder.IsNULLOrEmpty() ? path : name;
    }

    CORE::CDataNode references( "references", GUCEF_DATATYPE_OBJECT );
    bool hasPath = false;
    for ( size_t f=0; f<entry.m_files.size(); ++f )
    {
        const TNameMap::const_iterator name = names.find( CVfsPaths::Normalize( entry.m_files[ f ].path ) );
        if ( name == names.end() || !entry.m_files[ f ].IsCooked() || entry.m_files[ f ].target != engine )
            continue;
        result.GetFiles().push_back( (*name).second );
        hasPath = hasPath || (*name).second == packPath;
        CORE::CString::StringVector named;
        for ( size_t r=0; r<entry.m_files[ f ].references.size(); ++r )
        {
            const TNameMap::const_iterator target = names.find( CVfsPaths::Normalize( entry.m_files[ f ].references[ r ] ) );
            if ( target != names.end() )
                named.push_back( (*target).second );
        }
        AddReferences( references, (*name).second, named );
    }
    if ( !hasPath )
    {
        reason = "cooked again because of its path: the files of the store name each other by \"" + CVfsPaths::Join( resourcePath, CVfsPaths::WithoutExtension( source.GetLink().GetAssetPath() ) ) + "\"";
        result = CPackBuildStepResult();
        return false;
    }
    result.SetMainFile( packPath );
    std::sort( result.GetFiles().begin(), result.GetFiles().end() );
    result.GetFiles().erase( std::unique( result.GetFiles().begin(), result.GetFiles().end() ), result.GetFiles().end() );
    result.GetFiles().erase( std::remove( result.GetFiles().begin(), result.GetFiles().end(), packPath ), result.GetFiles().end() );
    result.GetFiles().insert( result.GetFiles().begin(), packPath );
    result.SetContentClass( "model" );
    result.GetDetails().SetNodeType( GUCEF_DATATYPE_OBJECT );
    result.GetDetails().SetAttribute( "isResourceName", true );   // the files have their names in the pack already
    CPackProject::WriteObject( result.GetDetails(), "references", references );
    result.SetIsSuccess( true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildCookStepExecutor::Execute( const CPackBuildStepContext& context, CPackBuildStepResult& result )
{GUCEF_TRACE;

    result = CPackBuildStepResult();
    CORE::CString reason;
    if ( IsBlocked( context, reason ) )
        return Fail( context, CPackProjectProblem::CodeCookerMissing, reason, result );
    if ( context.GetInputResults().empty() || context.GetInputFolders().empty() )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The cook has no intermediate", result );
    if ( IsCancelRequested( context ) )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The step was cancelled", result );

    const CORE::CDataNode& settings = GetSettings( context );
    const CORE::CString& intermediateFolder = context.GetInputFolders().front();
    const CPackBuildStepResult& intermediate = context.GetInputResults().front();
    TAssetCookerPtr cooker;
    GetPlugins().TryGetCooker( CPackProject::ReadText( settings, "engine" ), cooker );

    CCookSettings cook;
    cook.m_target = cooker->GetTargetName();
    cook.m_profile = CCookProfile( CPackProject::ReadText( settings, "cookProfile" ) );
    const CORE::CDataNode* profile = settings.FindChild( "profile" );
    if ( GUCEF_NULL != profile && !cook.m_profile.Deserialize( *profile ) )
        return Fail( context, CPackProjectProblem::CodeProfile, "The settings of the cook profile cannot be read", result );
    if ( GUCEF_NULL != context.GetItem() )
        cook.m_packId = context.GetItem()->GetLink().GetSourcePack();
    cook.m_resourcePath = CPackProject::ReadText( settings, "resourcePath" );
    cook.m_variantFolder = cook.m_resourcePath;
    cook.m_sourceRoot = CPackProject::ReadText( intermediate.GetDetails(), "sourceFolder" );
    CAssetPackManifest manifest;
    const CORE::CDataNode* rules = settings.FindChild( "rules" );
    if ( GUCEF_NULL != rules )
        CPlatformProfileResolver::Merge( manifest.m_rules, *rules );
    cook.m_lodPolicy = manifest.GetLodPolicy();
    cook.m_colliderPolicy = manifest.GetColliderPolicy();
    manifest.GetPackSettings( cook.m_settings );

    CORE::CString assetPath;
    const CORE::CDataNode* assets = intermediate.GetDetails().FindChild( "assets" );
    if ( GUCEF_NULL != assets )
    {
        for ( CORE::CDataNode::const_iterator a = assets->ConstBegin(); a != assets->ConstEnd(); ++a )
        {
            CCookSettings::SAsset asset;
            asset.assetPath = CPackProject::ReadText( *(*a), "path" );
            if ( assetPath.IsNULLOrEmpty() )
                asset.outputPath = CPackProject::ReadText( settings, "outputPath" );
            asset.sidecarFile = CConversionSidecar::GetPath( intermediateFolder, asset.assetPath );
            CORE::CString::StringVector files;
            CPackProject::ReadTextList( *(*a), "files", files );
            for ( size_t f=0; f<files.size(); ++f )
                asset.files.push_back( CVfsPaths::Join( intermediateFolder, files[ f ] ) );
            if ( assetPath.IsNULLOrEmpty() )
                assetPath = asset.assetPath;
            cook.m_assets.push_back( asset );
        }
    }
    if ( cook.m_assets.empty() )
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The intermediate has no asset to cook", result );

    CConversionReport report;
    report.SetCookTarget( cook.m_target );
    bool cooked = false;
    {
        // one cook at a time in the process
        CCookPhaseLock lock;
        lock.OnPhase( PIPELINEPHASE_COOK );
        if ( IsCancelRequested( context ) )
            return Fail( context, CPackProjectProblem::CodeStepFailed, "The step was cancelled", result );
        VFS::CVfsGlobal::Instance()->GetVfs().CreateDir( context.GetOutputVfsFolder() );
        cooked = cooker->Cook( intermediateFolder, context.GetOutputVfsFolder(), cook, report );
    }

    CORE::CString errors;
    size_t errorCount = 0;
    CORE::CString::StringVector ownFiles;
    CORE::CDataNode references( "references", GUCEF_DATATYPE_OBJECT );
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
    {
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
        {
            const CConversionReportItem& item = entries[ e ].items[ i ];
            if ( REPORTITEM_ERROR == item.kind && ++errorCount <= MaxNamedErrors )
                errors += CORE::CString( errors.IsNULLOrEmpty() ? "" : "; " ) + ( item.subject.IsNULLOrEmpty() ? CORE::CString::Empty : item.subject + ": " ) + item.message;
        }
        for ( size_t f=0; f<entries[ e ].files.size(); ++f )
        {
            const CConversionReportFile& file = entries[ e ].files[ f ];
            CORE::CString relative;
            if ( !CVfsPaths::MakeRelative( context.GetOutputVfsFolder(), CVfsPaths::Normalize( file.path ), relative ) || !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( CVfsPaths::Normalize( file.path ) ) )
                continue;
            result.GetFiles().push_back( relative );
            if ( entries[ e ].assetPath == assetPath )
                ownFiles.push_back( relative );
            CORE::CString::StringVector named;
            for ( size_t r=0; r<file.references.size(); ++r )
            {
                CORE::CString target;
                if ( CVfsPaths::MakeRelative( context.GetOutputVfsFolder(), CVfsPaths::Normalize( file.references[ r ] ), target ) )
                    named.push_back( target );
            }
            AddReferences( references, relative, named );
        }
    }
    if ( errorCount > MaxNamedErrors )
        errors += " and " + CORE::UInt32ToString( (UInt32) ( errorCount - MaxNamedErrors ) ) + " more";
    if ( !cooked || errorCount > 0 )
    {
        result.GetFiles().clear();
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The cooker of \"" + cook.m_target + "\" failed for \"" + assetPath + "\"" + ( errors.IsNULLOrEmpty() ? CORE::CString::Empty : ": " + errors ), result );
    }

    // the files of the asset itself come first: a mesh of another asset is not what was asked for
    const CORE::CString wanted = CPackProject::ReadText( settings, "file" );
    std::sort( ownFiles.begin(), ownFiles.end() );
    std::sort( result.GetFiles().begin(), result.GetFiles().end() );
    result.GetFiles().erase( std::unique( result.GetFiles().begin(), result.GetFiles().end() ), result.GetFiles().end() );
    bool isAmbiguous = false;
    result.SetMainFile( SelectMainFile( ownFiles, wanted, isAmbiguous ) );
    if ( result.GetMainFile().IsNULLOrEmpty() )
    {
        CORE::CString made;
        for ( size_t i=0; i<ownFiles.size() && i<8; ++i )
            made += CORE::CString( made.IsNULLOrEmpty() ? "" : ", " ) + ownFiles[ i ];
        result.GetFiles().clear();
        return Fail( context, CPackProjectProblem::CodeStepFailed, "The cook of \"" + assetPath + "\" for \"" + cook.m_target + "\" has no file for \"" + wanted + "\"; it made " +
                                                                   ( made.IsNULLOrEmpty() ? CORE::CString( "nothing" ) : made ), result );
    }
    result.GetFiles().erase( std::remove( result.GetFiles().begin(), result.GetFiles().end(), result.GetMainFile() ), result.GetFiles().end() );
    result.GetFiles().insert( result.GetFiles().begin(), result.GetMainFile() );
    result.SetContentClass( "model" );
    result.GetDetails().SetNodeType( GUCEF_DATATYPE_OBJECT );
    CPackProject::WriteObject( result.GetDetails(), "references", references );
    result.SetIsSuccess( true );
    if ( isAmbiguous )
        Warn( context, CPackProjectProblem::CodeStepFailed, "\"" + assetPath + "\" gives several files like \"" + wanted + "\"; \"" + CVfsPaths::NameOf( result.GetMainFile() ) + "\" is taken. A scene holds all of them", result );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
