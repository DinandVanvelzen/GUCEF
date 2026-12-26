/*
 *  AssetConverterLib: plans the steps of a build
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
#include <string.h>

#include <algorithm>
#include <string.h>

#include <algorithm>
#include <string.h>

#include <algorithm>
#include <string.h>

#include <algorithm>
#include <string.h>

#include <algorithm>
#include <string.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#include "AssetConverterLib_CAssetKindRegistry.h"
#define ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETKINDREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#include "AssetConverterLib_CAssetPluginRegistry.h"
#define ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPROFILE_H
#include "AssetConverterLib_CCookProfile.h"
#define ASSETCONVERTERLIB_CCOOKPROFILE_H
#endif /* ASSETCONVERTERLIB_CCOOKPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CAUTHOREDINPUTFILES_H
#include "AssetConverterLib_CAuthoredInputFiles.h"
#define ASSETCONVERTERLIB_CAUTHOREDINPUTFILES_H
#endif /* ASSETCONVERTERLIB_CAUTHOREDINPUTFILES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDFOLDERCONTENT_H
#include "AssetConverterLib_CPackBuildFolderContent.h"
#define ASSETCONVERTERLIB_CPACKBUILDFOLDERCONTENT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDFOLDERCONTENT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDFOLDERTEXTURES_H
#include "AssetConverterLib_CPackBuildFolderTextures.h"
#define ASSETCONVERTERLIB_CPACKBUILDFOLDERTEXTURES_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDFOLDERTEXTURES_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#include "AssetConverterLib_CIPackBuildObserver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDOBSERVER_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#include "AssetConverterLib_CIPackBuildSourceResolver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H
#include "AssetConverterLib_CIPackBuildStepExecutor.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSTEPEXECUTOR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCACHE_H
#include "AssetConverterLib_CPackBuildCache.h"
#define ASSETCONVERTERLIB_CPACKBUILDCACHE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCACHE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCONFIGURATIONRESOLVER_H
#include "AssetConverterLib_CPackBuildConfigurationResolver.h"
#define ASSETCONVERTERLIB_CPACKBUILDCONFIGURATIONRESOLVER_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCONFIGURATIONRESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCONVERTSTEPEXECUTOR_H
#include "AssetConverterLib_CPackBuildConvertStepExecutor.h"
#define ASSETCONVERTERLIB_CPACKBUILDCONVERTSTEPEXECUTOR_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCONVERTSTEPEXECUTOR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDCOOKSTEPEXECUTOR_H
#include "AssetConverterLib_CPackBuildCookStepExecutor.h"
#define ASSETCONVERTERLIB_CPACKBUILDCOOKSTEPEXECUTOR_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDCOOKSTEPEXECUTOR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPATHMAP_H
#include "AssetConverterLib_CPackBuildPathMap.h"
#define ASSETCONVERTERLIB_CPACKBUILDPATHMAP_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPATHMAP_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#include "AssetConverterLib_CPackBuildPlan.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANREQUEST_H
#include "AssetConverterLib_CPackBuildPlanRequest.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLANREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCE_H
#include "AssetConverterLib_CPackBuildReference.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H
#include "AssetConverterLib_CPackBuildReferenceIndex.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEREWRITER_H
#include "AssetConverterLib_CPackBuildReferenceRewriter.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEREWRITER_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEREWRITER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSOURCE_H
#include "AssetConverterLib_CPackBuildSource.h"
#define ASSETCONVERTERLIB_CPACKBUILDSOURCE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSOURCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#include "AssetConverterLib_CPackBuildStepContext.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPKEY_H
#include "AssetConverterLib_CPackBuildStepKey.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPKEY_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPKEY_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPREGISTRY_H
#include "AssetConverterLib_CPackBuildStepRegistry.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPREGISTRY_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#include "AssetConverterLib_CPackProjectPathRules.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#include "AssetConverterLib_CPlatformProfile.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILE_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILE_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#include "AssetConverterLib_CPlatformProfileRegistry.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILEREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#include "AssetConverterLib_CPlatformProfileResolver.h"
#define ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H
#endif /* ASSETCONVERTERLIB_CPLATFORMPROFILERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CIASSETCOOKER_H
#include "AssetConverterLib_CIAssetCooker.h"
#define ASSETCONVERTERLIB_CIASSETCOOKER_H
#endif /* ASSETCONVERTERLIB_CIASSETCOOKER_H ? */

#ifndef ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#include "AssetConverterLib_CSimplifyMeshesPostProcessor.h"
#define ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#include "AssetConverterLib_CSurfaceImportance.h"
#define ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#endif /* ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#include "AssetConverterLib_CSurfaceTransferSettings.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#include "AssetConverterLib_CTransferSurfacePostProcessor.h"
#define ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H ? */

#include "AssetConverterLib_CPackBuildPlanner.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CPackBuildPlanner::Version;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const ConversionPrefix = "conversion ";
const char* const FolderPrefix = "folder ";
const char* const SidecarEnding = ".conversion.json";
const char* const VectorItemType = "vector";
const char* const PlaceholderDigest = "0000000000000000000000000000000000000000000000000000000000000000";

typedef GUCEF::map< CORE::CString, CORE::CString > TTextMap;
typedef GUCEF::map< CORE::CString, size_t > TIndexMap;
typedef GUCEF::map< CORE::CString, const CPackProjectItem* > TItemMap;

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** The part of a format before the ":" */
CORE::CString
ContainerOf( const CORE::CString& format )
{GUCEF_TRACE;

    const Int32 separator = format.HasChar( ':' );
    return separator < 0 ? format : format.SubstrToIndex( (UInt32) separator, true );
}

/*-------------------------------------------------------------------------*/

bool
IsSameContainer( const CORE::CString& first, const CORE::CString& second )
{GUCEF_TRACE;

    return first == second || ( ( "jpg" == first || "jpeg" == first ) && ( "jpg" == second || "jpeg" == second ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
GetKindOfExtension( const CORE::CString& extension )
{GUCEF_TRACE;

    return CAssetKindRegistry::GetKindId( CAssetConverterGlobal::Instance()->GetPluginRegistry().GetKinds().GetKindOfPath( "file." + extension ) );
}

/*-------------------------------------------------------------------------*/

/** "gltf" intermediates have either ending */
bool
TakesExtension( const CORE::CString& format, const CORE::CString& extension )
{GUCEF_TRACE;

    return format == extension || ( "gltf" == format && "glb" == extension );
}

/*-------------------------------------------------------------------------*/

/** What a rewrite step has to know of a file that is named */
void
AddMapEntry( CORE::CDataNode& map, const CPackBuildPathMapEntry& entry, size_t input )
{GUCEF_TRACE;

    CORE::CDataNode* node = map.FindChild( entry.GetSourcePath() );
    if ( GUCEF_NULL == node )
        node = map.AddChild( entry.GetSourcePath(), GUCEF_DATATYPE_OBJECT );
    node->SetAttribute( "path", entry.GetPackPath() );
    CPackProject::WriteText( *node, "pack", entry.GetPackId() );
    if ( !entry.IsRequired() )
        node->SetAttribute( "required", false );
    if ( input > 0 )
        node->SetAttribute( "input", (UInt32) input );
}

/*-------------------------------------------------------------------------*/

/** Whether the place is for a file of gucefANIMATION, which every engine plays as the converter writes it */
bool
IsAnimationFile( const CORE::CString& path )
{GUCEF_TRACE;

    static const char* const endings[] = { ".gucanim", ".gucskel.json", ".animgraph.json", ".rigmap.json" };
    for ( size_t e=0; e<sizeof( endings ) / sizeof( endings[ 0 ] ); ++e )
        if ( path.EndsWith( endings[ e ] ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** The operation that makes a format, empty when nothing here knows it */
CORE::CString
GetOperationOfFormat( const CORE::CString& format )
{GUCEF_TRACE;

    if ( format == CPackProjectPlacement::FormatCopy || format == CPackProjectPlacement::FormatIntermediate )
        return CPackBuildStep::OperationCopy;
    if ( format == CPackProjectPlacement::FormatEngine )
        return CPackBuildStep::OperationCook;
    const CORE::CString container = ContainerOf( format );
    if ( "dds" == container || "ktx" == container )
        return CPackBuildStep::OperationTexture;
    const CORE::CString kind = GetKindOfExtension( container );
    if ( "image" == kind || "texture" == kind )
        return CPackBuildStep::OperationImage;
    if ( "audio" == kind )
        return CPackBuildStep::OperationAudio;
    if ( "video" == kind )
        return CPackBuildStep::OperationVideo;
    TAssetExporterPtr exporter;
    if ( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetExporter( container, exporter ) )
        return CPackBuildStep::OperationConvert;
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** Copies a value of the profile into the settings of a step; an absent one leaves the choice to the executor */
void
CopyValue( const CORE::CDataNode& document, const CORE::CString& path, CORE::CDataNode& settings, const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CVariant value;
    if ( CPlatformProfileResolver::FindValue( document, path, value ) )
        settings.SetAttribute( name, value );
}

/*-------------------------------------------------------------------------*/

CORE::CString
ReadProfileText( const CORE::CDataNode& document, const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CVariant value;
    return CPlatformProfileResolver::FindValue( document, path, value ) ? value.AsString() : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** The set of values of the profile for a sound */
CORE::CString
GetAudioUsage( const CPackProjectItem& item )
{GUCEF_TRACE;

    return "music" == item.GetUsage() || "speech" == item.GetUsage() ? item.GetUsage() : CORE::CString( "effect" );
}

/*-------------------------------------------------------------------------*/

/** Marks the rule with the parts of an item, against one that a step has of its own */
const char* const SettingOfItem = "ofItem";

/** Whether the rules have the parts that the item gave them */
bool
HasPartsOfItem( const CORE::CDataNode& rules )
{GUCEF_TRACE;

    const CORE::CDataNode* const importance = rules.FindChild( CSurfaceImportance::SettingsName );
    return GUCEF_NULL != importance && CPackProject::ReadFlag( *importance, SettingOfItem, false );
}

/*-------------------------------------------------------------------------*/

/** Whether the source of a picture, a texture or a sound is not such a file but holds one, as the package of an engine does */
bool
NeedsConversion( const CPackBuildSource& source, const CORE::CString& operation )
{GUCEF_TRACE;

    if ( CPackBuildStep::OperationImage != operation && CPackBuildStep::OperationTexture != operation && CPackBuildStep::OperationAudio != operation )
        return false;
    const CORE::CString kind = GetKindOfExtension( CVfsPaths::ExtensionOf( source.GetLink().GetAssetPath() ) );
    if ( "image" == kind || "texture" == kind || "audio" == kind || "video" == kind )
        return false;

    // a source that is not here can still have its conversion in the cache
    return source.GetOriginalVfsPath().IsNULLOrEmpty() || CPackBuildConvertStepExecutor::HasImporter( source.GetOriginalVfsPath() );
}

/*-------------------------------------------------------------------------*/

/** The settings of a step that a project stores; the others follow from the machine or from the placement */
void
MakeStoredSettings( const CPackBuildStep& step, CORE::CDataNode& settings )
{GUCEF_TRACE;

    settings = CORE::CDataNode( "settings", GUCEF_DATATYPE_OBJECT );
    if ( CPackBuildStep::OperationSource == step.GetOperation() || CPackBuildStep::OperationRewrite == step.GetOperation() )
        return;
    if ( CPackBuildStep::OperationConvert == step.GetOperation() )
    {
        CPackProject::WriteText( settings, "to", CPackProject::ReadText( step.GetSettings(), "to" ) );
        const CORE::CDataNode* rules = step.GetSettings().FindChild( "rules" );
        if ( GUCEF_NULL != rules )
        {
            CORE::CDataNode stored( *rules );
            if ( HasPartsOfItem( stored ) )
                stored.DelChild( CSurfaceImportance::SettingsName );
            CPackProject::WriteObject( settings, "rules", stored );
        }
        return;
    }
    if ( CPackBuildStep::OperationCook == step.GetOperation() )
    {
        CPackProject::WriteText( settings, "engine", CPackProject::ReadText( step.GetSettings(), "engine" ) );
        CPackProject::WriteText( settings, "cookProfile", CPackProject::ReadText( step.GetSettings(), "cookProfile" ) );
        return;
    }
    settings = step.GetSettings();
    settings.SetName( "settings" );
}

/*-------------------------------------------------------------------------*/

/** The pinned step of a stored workflow for an operation in a variant, NULL for none */
const CPackProjectWorkflowStep*
FindPinned( const CPackProjectWorkflow& workflow, const CORE::CString& variantName, const CORE::CString& operation )
{GUCEF_TRACE;

    CORE::CString target;
    CORE::CString variant;
    CPackProjectVariantSelector::SplitVariantName( variantName, target, variant );
    for ( size_t b=0; b<workflow.GetBranches().size(); ++b )
    {
        bool applies = false;
        for ( size_t v=0; v<workflow.GetBranches()[ b ].GetVariants().size(); ++v )
            applies = applies || CPackProjectVariantSelector( workflow.GetBranches()[ b ].GetVariants()[ v ] ).Matches( target, variant );
        for ( size_t s=0; applies && s<workflow.GetBranches()[ b ].GetSteps().size(); ++s )
            if ( workflow.GetBranches()[ b ].GetSteps()[ s ].IsPinned() && workflow.GetBranches()[ b ].GetSteps()[ s ].GetOperation() == operation )
                return &workflow.GetBranches()[ b ].GetSteps()[ s ];
    }
    for ( size_t s=0; s<workflow.GetTrunk().size(); ++s )
        if ( workflow.GetTrunk()[ s ].IsPinned() && workflow.GetTrunk()[ s ].GetOperation() == operation )
            return &workflow.GetTrunk()[ s ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** "a1", "b1", ... for the steps of the branches, "s1", ... for those of the trunk */
CORE::CString
MakeBranchPrefix( size_t branch )
{GUCEF_TRACE;

    static const char letters[] = "abcdefghijklmnopqrtuvwxyz";   // not the "s" of the trunk
    static const size_t count = sizeof( letters ) - 1;
    const CORE::CString letter( letters + branch % count, 1 );
    return branch < count ? letter : letter + CORE::UInt32ToString( (UInt32) ( branch / count ) ) + "-";
}

/*-------------------------------------------------------------------------*/

/** A file of an item in an output, for the workflow of the item */
class CPlacedFile
{
    public:

    CPlacedFile( const CPackBuildPlanOutput& output, const CPackBuildPlanEntry& entry )
        : m_output( &output )
        , m_entry( &entry )
    {GUCEF_TRACE;

    }

    const CORE::CString& GetVariant( void ) const
    {GUCEF_TRACE;

        return m_output->GetVariant();
    }

    const CORE::CString& GetPack( void ) const
    {GUCEF_TRACE;

        return m_output->GetPackId();
    }

    const CPackBuildPlanEntry& GetEntry( void ) const
    {GUCEF_TRACE;

        return *m_entry;
    }

    /** The same for two variants that end in the same way */
    CORE::CString GetIdentity( void ) const
    {GUCEF_TRACE;

        return m_entry->GetStepId() + "\n" + m_output->GetPackId() + "\n" + m_entry->GetPackPath();
    }

    private:

    const CPackBuildPlanOutput* m_output;
    const CPackBuildPlanEntry* m_entry;
};
typedef GUCEF::vector< CPlacedFile > TPlacedFileVector;

/*-------------------------------------------------------------------------*/

/** Makes the workflows that a project stores from a plan */
class CWorkflowProjector
{
    public:

    explicit CWorkflowProjector( const CPackBuildPlan& plan )
        : m_plan( &plan )
        , m_steps()
        , m_files()
        , m_variants()
    {GUCEF_TRACE;

        for ( size_t s=0; s<plan.GetSteps().size(); ++s )
            m_steps[ plan.GetSteps()[ s ].GetId() ] = s;
        for ( size_t o=0; o<plan.GetOutputs().size(); ++o )
        {
            const CPackBuildPlanOutput& output = plan.GetOutputs()[ o ];
            m_variants.insert( output.GetVariant() );
            for ( size_t e=0; e<output.GetEntries().size(); ++e )
            {
                const CPackBuildPlanEntry& entry = output.GetEntries()[ e ];
                if ( entry.GetFile().IsNULLOrEmpty() && ( entry.GetOwnerItemId().IsNULLOrEmpty() || entry.GetOwnerItemId() == entry.GetItemId() ) )
                    m_files[ entry.GetItemId() ].push_back( CPlacedFile( output, entry ) );
            }
        }
    }

    /** False when a pinned step no longer fits */
    bool Project( const CORE::CString& itemId, const CPackProjectWorkflow& stored, CPackProjectWorkflow& workflow, TPackProjectProblemVector& problems ) const
    {GUCEF_TRACE;

        const TFileMap::const_iterator found = m_files.find( itemId );
        CPackProjectWorkflow projected;
        projected.SetPlannerVersion( CPackBuildPlanner::Version );
        projected.SetUnknownMembers( stored.GetUnknownMembers() );
        if ( found == m_files.end() )
        {
            workflow = stored;
            return true;
        }
        const TPlacedFileVector& files = (*found).second;

        // what each variant does, and how many variants do it
        typedef GUCEF::map< CORE::CString, CORE::CString::StringVector > TChainMap;
        typedef GUCEF::map< CORE::CString, CORE::CString::StringSet > TUserMap;
        TChainMap chains;
        TUserMap users;
        CORE::CString::StringVector variants;
        CORE::CString::StringSet packs;
        for ( size_t f=0; f<files.size(); ++f )
        {
            if ( chains.end() == chains.find( files[ f ].GetVariant() ) )
                variants.push_back( files[ f ].GetVariant() );
            CORE::CString::StringVector& chain = chains[ files[ f ].GetVariant() ];
            packs.insert( files[ f ].GetPack() );
            CORE::CString::StringVector steps;
            GetChain( files[ f ].GetEntry().GetStepId(), steps );
            steps.push_back( files[ f ].GetIdentity() );
            for ( size_t s=0; s<steps.size(); ++s )
            {
                users[ steps[ s ] ].insert( files[ f ].GetVariant() );
                if ( chain.end() == std::find( chain.begin(), chain.end(), steps[ s ] ) )
                    chain.push_back( steps[ s ] );
            }
        }
        std::sort( variants.begin(), variants.end() );
        const bool isEverywhere = variants.size() == m_variants.size();

        GUCEF::map< CORE::CString, const CPlacedFile* > places;
        for ( size_t f=0; f<files.size(); ++f )
            places[ files[ f ].GetIdentity() ] = &files[ f ];

        // steps that all variants share are the trunk
        TTextMap ids;
        CORE::CString::StringSet usedPins;
        const CORE::CString::StringVector& first = chains[ variants.front() ];
        for ( size_t s=0; s<first.size(); ++s )
        {
            const bool isPlace = places.end() != places.find( first[ s ] );
            if ( users[ first[ s ] ].size() < variants.size() || ( isPlace && !isEverywhere ) )
                continue;
            AddStep( first[ s ], places, packs.size() > 1, variants.front(), stored, "s", ids, usedPins, projected.GetTrunk() );
        }
        TIndexMap branches;
        for ( size_t v=0; v<variants.size(); ++v )
        {
            const CORE::CString::StringVector& chain = chains[ variants[ v ] ];
            CORE::CString identity;
            for ( size_t s=0; s<chain.size(); ++s )
                if ( ids.end() == ids.find( chain[ s ] ) )
                    identity += chain[ s ] + "\n\n";
            if ( identity.IsNULLOrEmpty() )
                continue;
            const TIndexMap::const_iterator same = branches.find( identity );
            if ( same != branches.end() )
            {
                projected.GetBranches()[ (*same).second ].GetVariants().push_back( variants[ v ] );
                continue;
            }
            const size_t number = projected.GetBranches().size();
            branches[ identity ] = number;
            projected.GetBranches().push_back( CPackProjectWorkflowBranch() );
            CPackProjectWorkflowBranch& branch = projected.GetBranches().back();
            branch.GetVariants().push_back( variants[ v ] );
            TTextMap branchIds( ids );
            for ( size_t s=0; s<chain.size(); ++s )
                if ( ids.end() == ids.find( chain[ s ] ) )
                    AddStep( chain[ s ], places, packs.size() > 1, variants[ v ], stored, MakeBranchPrefix( number ), branchIds, usedPins, branch.GetSteps() );
        }

        // a pinned step that nothing uses any more is the work of a person: it stays, and is reported
        bool fits = true;
        KeepPins( itemId, stored.GetTrunk(), CORE::CString::StringVector( 1, "*" ), usedPins, projected, problems, fits );
        for ( size_t b=0; b<stored.GetBranches().size(); ++b )
            KeepPins( itemId, stored.GetBranches()[ b ].GetSteps(), stored.GetBranches()[ b ].GetVariants(), usedPins, projected, problems, fits );
        workflow = projected;
        return fits;
    }

    /** The steps up to a step along the main input, the first one first */
    void GetChain( const CORE::CString& stepId, CORE::CString::StringVector& steps ) const
    {GUCEF_TRACE;

        steps.clear();
        TIndexMap::const_iterator at = m_steps.find( stepId );
        while ( at != m_steps.end() )
        {
            const CPackBuildStep& step = m_plan->GetSteps()[ (*at).second ];
            if ( step.GetOperation() != CPackBuildStep::OperationFetch )   // whether an original is here depends on the machine
                steps.insert( steps.begin(), step.GetId() );
            at = step.GetInputSteps().empty() ? m_steps.end() : m_steps.find( step.GetInputSteps().front() );
        }
    }

    private:

    typedef GUCEF::map< CORE::CString, TPlacedFileVector > TFileMap;

    void AddStep( const CORE::CString& identity, const GUCEF::map< CORE::CString, const CPlacedFile* >& places, bool hasSeveralPacks, const CORE::CString& variant, const CPackProjectWorkflow& stored,
                  const CORE::CString& prefix, TTextMap& ids, CORE::CString::StringSet& usedPins, TPackProjectWorkflowStepVector& steps ) const
    {GUCEF_TRACE;

        CPackProjectWorkflowStep added;
        added.SetId( prefix + CORE::UInt32ToString( (UInt32) steps.size() + 1 ) );
        CORE::CString input;
        const GUCEF::map< CORE::CString, const CPlacedFile* >::const_iterator place = places.find( identity );
        if ( place != places.end() )
        {
            const CPlacedFile& file = *(*place).second;
            added.SetOperation( CPackBuildStep::OperationPack );
            added.SetSettings( CORE::CDataNode( "settings", GUCEF_DATATYPE_OBJECT ) );
            added.GetSettings().SetAttribute( "path", file.GetEntry().GetPackPath() );
            if ( hasSeveralPacks )
                added.GetSettings().SetAttribute( "pack", file.GetPack() );
            input = file.GetEntry().GetStepId();
        }
        else
        {
            const CPackBuildStep& step = m_plan->GetSteps()[ (*m_steps.find( identity )).second ];
            added.SetOperation( step.GetOperation() );
            MakeStoredSettings( step, added.GetSettings() );
            if ( step.IsPinned() )
            {
                added.SetIsPinned( true );
                const CPackProjectWorkflowStep* pinned = FindPinned( stored, variant, step.GetOperation() );
                if ( GUCEF_NULL != pinned )
                {
                    added.SetSettings( pinned->GetSettings() );
                    added.SetUnknownMembers( pinned->GetUnknownMembers() );
                    usedPins.insert( pinned->GetId() );
                }
            }
            input = step.GetInputSteps().empty() ? CORE::CString::Empty : step.GetInputSteps().front();
        }
        CORE::CString::StringVector chain;
        GetChain( input, chain );
        if ( !chain.empty() && ids.end() != ids.find( chain.back() ) )
            added.GetInputs().push_back( ids[ chain.back() ] );
        ids[ identity ] = added.GetId();
        steps.push_back( added );
    }

    static void KeepPins( const CORE::CString& itemId, const TPackProjectWorkflowStepVector& stored, const CORE::CString::StringVector& variants, const CORE::CString::StringSet& usedPins,
                          CPackProjectWorkflow& projected, TPackProjectProblemVector& problems, bool& fits )
    {GUCEF_TRACE;

        for ( size_t s=0; s<stored.size(); ++s )
        {
            if ( !stored[ s ].IsPinned() || usedPins.end() != usedPins.find( stored[ s ].GetId() ) )
                continue;
            fits = false;
            problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_WARNING, CPackProjectProblem::CodeUnknownId,
                                                           "The pinned step \"" + stored[ s ].GetOperation() + "\" no longer fits the workflow; it is kept and not used", itemId ) );
            CPackProjectWorkflowBranch branch;
            branch.SetVariants( variants );
            branch.GetSteps().push_back( stored[ s ] );
            branch.GetSteps().back().GetInputs().clear();
            branch.GetSteps().back().SetId( MakeBranchPrefix( projected.GetBranches().size() ) + "1" );
            projected.GetBranches().push_back( branch );
        }
    }

    const CPackBuildPlan* m_plan;
    TIndexMap m_steps;
    TFileMap m_files;
    CORE::CString::StringSet m_variants;
};

/*-------------------------------------------------------------------------*/

/** The profile of a variant with its overrides */
class CVariantValues
{
    public:

    CVariantValues( void )
        : m_profile()
        , m_digest()
        , m_isValid( false )
    {GUCEF_TRACE;

    }

    void Resolve( const CPlatformProfileRegistry& registry, const CPackProjectVariant& variant, const CORE::CString& variantName, TPackProjectProblemVector& problems )
    {GUCEF_TRACE;

        TPackProjectProblemVector found;
        m_isValid = CPlatformProfileResolver( registry ).ResolveVariant( variant, m_profile, m_digest, found );
        for ( size_t p=0; p<found.size(); ++p )
        {
            if ( found[ p ].GetVariant().IsNULLOrEmpty() )
                found[ p ].SetVariant( variantName );
            problems.push_back( found[ p ] );
        }
        if ( !m_isValid && 0 == CPackProjectProblem::CountErrors( found ) )
        {
            problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeProfile, "The profile \"" + variant.GetProfileId() + "\" cannot be used" ) );
            problems.back().SetVariant( variantName );
        }
    }

    const CPlatformProfile& GetProfile( void ) const
    {GUCEF_TRACE;

        return m_profile;
    }

    const CORE::CString& GetDigest( void ) const
    {GUCEF_TRACE;

        return m_digest;
    }

    bool IsValid( void ) const
    {GUCEF_TRACE;

        return m_isValid;
    }

    private:

    CPlatformProfile m_profile;
    CORE::CString m_digest;
    bool m_isValid;
};

/*-------------------------------------------------------------------------*/

/** One run of the planner */
class CPlanBuilder
{
    public:

    CPlanBuilder( const CPackBuildPlanRequest& request, CPackBuildPlan& plan )
        : m_request( &request )
        , m_project( request.GetProject() )
        , m_plan( &plan )
        , m_items()
        , m_values()
        , m_isWantedOutput()
        , m_wantedItems()
        , m_openItems()
        , m_changedItems()
        , m_unavailableItems()
        , m_blockedItems()
        , m_sources()
        , m_stepAt()
        , m_stepOfIdentity()
        , m_outputs()
        , m_reported()
        , m_places()
    {GUCEF_TRACE;

    }

    bool Build( void );

    private:

    typedef GUCEF::map< CORE::CString, CVariantValues > TValuesMap;
    typedef GUCEF::map< CORE::CString, CPackBuildSource > TSourceMap;
    typedef GUCEF::map< CORE::CString, std::pair< size_t, size_t > > TPlaceMap;
    typedef GUCEF::map< CORE::CString, TPlaceMap > TPlacesMap;

    CPlanBuilder( const CPlanBuilder& src );              /**< not implemented */
    CPlanBuilder& operator=( const CPlanBuilder& src );   /**< not implemented */

    /** Once per item, code and text */
    void AddProblem( EPackProblemSeverity severity, const CORE::CString& code, const CORE::CString& text, const CORE::CString& itemId = CORE::CString::Empty, const CORE::CString& variant = CORE::CString::Empty );

    void AddProblems( const TPackProjectProblemVector& problems, const CORE::CString& variant );

    bool IsWanted( const CORE::CString& itemId ) const;

    /** The items of the request with those that their index files name */
    void SelectItems( void );

    void AddOutputs( void );

    bool IsPackSelected( const CORE::CString& packId ) const;

    bool IsVariantSelected( const CORE::CString& target, const CORE::CString& variant ) const;

    void CheckConfiguration( const CPackBuildPlanOutput& output );

    const CPackBuildSource& GetSource( const CPackProjectItem& item );

    /** The id of the step; one with the same work is used again. 'output' is the result of a source */
    CORE::CString AddStep( CPackBuildStep& step, const CORE::CString& variant, const CPackBuildCacheEntry* output );

    void Evaluate( CPackBuildStep& step, const CORE::CString& variant );

    CORE::CString AddSource( const CPackProjectItem& item, const CORE::CString& variant );

    CORE::CString AddSourceOf( const CPackProjectItem& item, const CPackProjectLink& link, const CPackBuildSource& source, const CORE::CString& variant );

    CORE::CString AddExactSource( const CPackProjectItem& item, const CORE::CString& variant );

    CORE::CString AddFolderTextures( const CPackProjectItem& item, const CORE::CString& variant, const CORE::CString& folderStep );
    void AddViewOfTransfer( const CORE::CString& variant, CPackBuildStep& step ) const;
    static void AddParts( const CPackProjectItem& item, CPackBuildStep& step );
    CORE::CString AddConversion( const CPackProjectItem& item, const CORE::CString& format, const CORE::CString& variant );

    CORE::CString AddCook( const CPackProjectItem& item, const CPackProjectPlacement& placement, const CORE::CString& variant );

    /** Lays the settings of the pinned step over those of the step */
    void ApplyPin( const CPackProjectItem& item, const CORE::CString& variant, CPackBuildStep& step ) const;

    void PlaceItem( const CPackProjectItem& item, size_t outputIndex );

    void LeaveOutMissing( void );

    void AddCompanions( void );

    void CheckPaths( void );

    void AddRewrites( void );

    /** The entry with the place in an output of the variant, GUCEF_NULL for none */
    const CPackBuildPlanEntry* FindPlace( const CORE::CString& variant, const CORE::CString& packPath );

    /** Whether everything that comes with the files of the variant is known */
    bool AreAllPlacesKnown( const CORE::CString& variant ) const;

    void AddRewrite( const CPackProjectIndex* index, size_t outputIndex, size_t entryIndex, const CPackBuildPathMap& pathMap, CORE::CString::StringSet& named );

    void Prune( void );

    void MarkNeeded( void );

    void Summarise( void );

    void CheckLocked( void );

    /** The steps that a result is made from, up to those whose results are there */
    void CollectNeeded( const CORE::CString& stepId, bool throughExisting, CORE::CString::StringSet& needed ) const;

    CORE::CString GetResultPath( const CORE::CString& stepId ) const;

    const CPackBuildPlanRequest* m_request;
    const CPackProject* m_project;
    CPackBuildPlan* m_plan;
    TItemMap m_items;
    TValuesMap m_values;
    GUCEF::vector< bool > m_isWantedOutput;
    CORE::CString::StringSet m_wantedItems;
    CORE::CString::StringSet m_openItems;
    CORE::CString::StringSet m_changedItems;
    CORE::CString::StringSet m_unavailableItems;
    CORE::CString::StringSet m_blockedItems;
    TSourceMap m_sources;
    TIndexMap m_stepAt;
    TTextMap m_stepOfIdentity;
    TPackBuildStepOutputMap m_outputs;
    CORE::CString::StringSet m_reported;
    TPlacesMap m_places;                /**< per variant the output and the entry of each place, once the entries are complete */
};

/*-------------------------------------------------------------------------*/

void
CPlanBuilder::AddProblem( EPackProblemSeverity severity, const CORE::CString& code, const CORE::CString& text, const CORE::CString& itemId, const CORE::CString& variant )
{GUCEF_TRACE;

    if ( !m_reported.insert( itemId + "\n" + code + "\n" + text + "\n" + variant ).second )
        return;
    m_plan->GetProblems().push_back( CPackProjectProblem::Make( severity, code, text, itemId ) );
    m_plan->GetProblems().back().SetVariant( variant );
}

/*-------------------------------------------------------------------------*/

void
CPlanBuilder::AddProblems( const TPackProjectProblemVector& problems, const CORE::CString& variant )
{GUCEF_TRACE;

    for ( size_t p=0; p<problems.size(); ++p )
    {
        if ( !m_reported.insert( problems[ p ].GetItemId() + "\n" + problems[ p ].GetCode() + "\n" + problems[ p ].GetText() + "\n" + variant + "\n" + problems[ p ].GetPlace() + "\n" + problems[ p ].GetPath() ).second )
            continue;
        m_plan->GetProblems().push_back( problems[ p ] );
        if ( m_plan->GetProblems().back().GetVariant().IsNULLOrEmpty() )
            m_plan->GetProblems().back().SetVariant( variant );
    }
}

/*-------------------------------------------------------------------------*/

bool
CPlanBuilder::IsWanted( const CORE::CString& itemId ) const
{GUCEF_TRACE;

    return m_request->GetItems().empty() || m_wantedItems.end() != m_wantedItems.find( itemId );
}

/*-------------------------------------------------------------------------*/

const CPackBuildSource&
CPlanBuilder::GetSource( const CPackProjectItem& item )
{GUCEF_TRACE;

    const TSourceMap::const_iterator found = m_sources.find( item.GetId() );
    if ( found != m_sources.end() )
        return (*found).second;
    CPackBuildSource& source = m_sources[ item.GetId() ];
    if ( !m_request->GetResolver()->Resolve( item.GetLink(), source ) && source.GetReason().IsNULLOrEmpty() )
        source.SetReason( "There is no mount \"" + item.GetLink().GetMount() + "\"" );
    source.SetLink( item.GetLink() );
    return source;
}

/*-------------------------------------------------------------------------*/

void
CPlanBuilder::SelectItems( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_request->GetItems().size(); ++i )
    {
        if ( m_items.end() == m_items.find( m_request->GetItems()[ i ] ) )
            AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeUnknownId, "There is no item \"" + m_request->GetItems()[ i ] + "\"", m_request->GetItems()[ i ] );
        m_wantedItems.insert( m_request->GetItems()[ i ] );
    }
    for ( size_t x=0; !m_request->GetItems().empty() && x<m_project->GetIndexes().size(); ++x )
    {
        const CPackProjectIndex& index = m_project->GetIndexes()[ x ];
        const TItemMap::const_iterator item = m_items.find( index.GetItemId() );
        if ( item == m_items.end() || m_wantedItems.end() == m_wantedItems.find( index.GetItemId() ) || !(*item).second->GetLink().IsLinked() )
            continue;
        const CORE::CString path = GetSource( *(*item).second ).GetOriginalVfsPath();
        TPackBuildReferenceUseVector uses;
        TPackProjectProblemVector problems;
        if ( !path.IsNULLOrEmpty() )
            CPackBuildReferenceIndex().Read( *m_project, index, path, uses, problems );
        for ( size_t u=0; u<uses.size(); ++u )
            if ( !uses[ u ].GetItemId().IsNULLOrEmpty() )
                m_wantedItems.insert( uses[ u ].GetItemId() );
    }
}

/*-------------------------------------------------------------------------*/

bool
CPlanBuilder::IsPackSelected( const CORE::CString& packId ) const
{GUCEF_TRACE;

    return m_request->GetPacks().empty() || m_request->GetPacks().end() != std::find( m_request->GetPacks().begin(), m_request->GetPacks().end(), packId );
}

/*-------------------------------------------------------------------------*/

bool
CPlanBuilder::IsVariantSelected( const CORE::CString& target, const CORE::CString& variant ) const
{GUCEF_TRACE;

    bool matches = m_request->GetVariants().empty();
    for ( size_t v=0; v<m_request->GetVariants().size(); ++v )
        matches = matches || CPackProjectVariantSelector( m_request->GetVariants()[ v ] ).Matches( target, variant );
    return matches;
}

/*-------------------------------------------------------------------------*/

void
CPlanBuilder::AddOutputs( void )
{GUCEF_TRACE;

    for ( size_t p=0; p<m_request->GetPacks().size(); ++p )
        if ( GUCEF_NULL == m_project->FindPack( m_request->GetPacks()[ p ] ) )
            AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeUnknownId, "There is no pack \"" + m_request->GetPacks()[ p ] + "\"" );
    for ( size_t v=0; v<m_request->GetVariants().size(); ++v )
    {
        bool matches = false;
        for ( size_t t=0; t<m_project->GetTargets().size(); ++t )
            for ( size_t n=0; n<m_project->GetTargets()[ t ].GetVariants().size(); ++n )
                matches = matches || CPackProjectVariantSelector( m_request->GetVariants()[ v ] ).Matches( m_project->GetTargets()[ t ].GetId(), m_project->GetTargets()[ t ].GetVariants()[ n ].GetId() );
        if ( !matches )
            AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeUnknownId, "The selector \"" + m_request->GetVariants()[ v ] + "\" matches no variant" );
    }

    TTextMap fileNames;
    for ( size_t p=0; p<m_project->GetPacks().size(); ++p )
    {
        const CPackProjectPack& pack = m_project->GetPacks()[ p ];
        for ( size_t t=0; t<m_project->GetTargets().size(); ++t )
        {
            const CPackProjectTarget& target = m_project->GetTargets()[ t ];
            for ( size_t v=0; v<target.GetVariants().size(); ++v )
            {
                const CPackProjectVariant& variant = target.GetVariants()[ v ];
                const CORE::CString name = CPackProjectVariantSelector::MakeVariantName( target.GetId(), variant.GetId() );
                if ( !pack.IsBuiltFor( target.GetId(), variant.GetId() ) )
                    continue;

                // an index can name a file of a pack that was not asked for, and a stored workflow covers all variants
                const bool isVariantSelected = IsVariantSelected( target.GetId(), variant.GetId() );
                const bool isSelected = isVariantSelected && IsPackSelected( pack.GetId() );
                if ( !isVariantSelected && !m_request->IsLocked() )
                    continue;

                TValuesMap::iterator values = m_values.find( name );
                if ( values == m_values.end() )
                {
                    m_values[ name ].Resolve( *m_request->GetProfiles(), variant, name, m_plan->GetProblems() );
                    values = m_values.find( name );
                    if ( m_request->IsLocked() && (*values).second.IsValid() && variant.GetProfileDigest() != (*values).second.GetDigest() )
                        AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeLocked,
                                    variant.GetProfileDigest().IsNULLOrEmpty() ? "The project has no digest of the profile \"" + variant.GetProfileId() + "\"" : "The profile \"" + variant.GetProfileId() + "\" is not the one the project was planned with",
                                    CORE::CString::Empty, name );
                }
                if ( !(*values).second.IsValid() )
                    continue;

                CPackBuildPlanOutput output;
                output.SetPackId( pack.GetId() );
                output.SetVariant( name );
                output.SetProfileId( variant.GetProfileId() );
                output.SetProfileDigest( (*values).second.GetDigest() );
                TPackProjectProblemVector problems;
                CPackBuildConfigurationResolver::Resolve( *m_project, pack, target.GetId(), variant.GetId(), (*values).second.GetProfile(), output.GetConfiguration(), problems );
                output.SetFileName( pack.MakeOutputName( m_project->GetName(), target.GetId(), variant.GetId() ) );
                if ( "folder" == output.GetConfiguration().GetOutputKind() && output.GetFileName().EndsWith( ".guppack" ) )
                    output.SetFileName( CVfsPaths::WithoutExtension( output.GetFileName() ) );
                if ( isSelected )
                {
                    AddProblems( problems, name );
                    const CORE::CString key = CPackProjectPathRules::MakeCaseKey( output.GetFileName() );
                    if ( fileNames.end() != fileNames.find( key ) )
                        AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeOutput, "The outputs " + fileNames[ key ] + " and " + pack.GetId() + " for " + name + " have one name: \"" + output.GetFileName() + "\"" );
                    fileNames[ key ] = pack.GetId() + " for " + name;
                    CheckConfiguration( output );
                }
                m_plan->GetOutputs().push_back( output );
                m_isWantedOutput.push_back( isSelected );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CPlanBuilder::CheckConfiguration( const CPackBuildPlanOutput& output )
{GUCEF_TRACE;

    const CPackBuildConfiguration& configuration = output.GetConfiguration();
    if ( m_request->IsRelease() )
    {
        if ( PACKPROTECTION_OPEN == configuration.GetSecurity().GetProtection() )
            AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeKey, "The pack \"" + output.GetPackId() + "\" is not signed, which a release has to be", CORE::CString::Empty, output.GetVariant() );
        else
        if ( configuration.GetSecurity().IsDevelopment() )
            AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeKey, "The pack \"" + output.GetPackId() + "\" uses development keys, which a release must not", CORE::CString::Empty, output.GetVariant() );
    }

    CORE::CString::StringVector runtimeCodecs;
    if ( !CPlatformProfileResolver::FindList( m_values[ output.GetVariant() ].GetProfile().GetFacts(), "runtimeCodecs", runtimeCodecs ) || "folder" == configuration.GetOutputKind() )
        return;
    CORE::CString::StringSet codecs;
    codecs.insert( configuration.GetDefaultCodec() );
    for ( size_t r=0; r<configuration.GetCompressionRules().size(); ++r )
        codecs.insert( configuration.GetCompressionRules()[ r ].GetCodec() );
    for ( CORE::CString::StringSet::const_iterator c = codecs.begin(); c != codecs.end(); ++c )
        if ( !(*c).IsNULLOrEmpty() && *c != "store" && *c != "passthrough" && runtimeCodecs.end() == std::find( runtimeCodecs.begin(), runtimeCodecs.end(), *c ) )
            AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeRuntimeCodec, "The profile \"" + output.GetProfileId() + "\" does not list the codec \"" + *c + "\" that the pack \"" + output.GetPackId() + "\" is compressed with", CORE::CString::Empty, output.GetVariant() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPlanBuilder::GetResultPath( const CORE::CString& stepId ) const
{GUCEF_TRACE;

    const TPackBuildStepOutputMap::const_iterator output = m_outputs.find( stepId );
    if ( output == m_outputs.end() || (*output).second.GetVfsFolder().IsNULLOrEmpty() || (*output).second.GetResult().GetMainFile().IsNULLOrEmpty() )
        return CORE::CString::Empty;
    return CVfsPaths::Join( (*output).second.GetVfsFolder(), (*output).second.GetResult().GetMainFile() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPlanBuilder::AddStep( CPackBuildStep& step, const CORE::CString& variant, const CPackBuildCacheEntry* output )
{GUCEF_TRACE;

    // sources are the same for all items that use the file; other steps are when they do the same to the same
    CORE::CDataNode identity( "step", GUCEF_DATATYPE_OBJECT );
    identity.SetAttribute( "op", step.GetOperation() );
    CPackProject::WriteTextList( identity, "inputs", step.GetInputSteps() );
    CPackProject::WriteTextList( identity, "files", step.GetInputFiles() );
    CPackProject::WriteObject( identity, "settings", step.GetSettings() );
    if ( CPackBuildStep::OperationRewrite == step.GetOperation() )
        identity.SetAttribute( "item", step.GetItemId() );
    const CORE::CString identityHash = CCanonicalJson::Hash( identity );
    const TTextMap::const_iterator same = m_stepOfIdentity.find( identityHash );
    if ( same != m_stepOfIdentity.end() )
    {
        CPackBuildStep& present = m_plan->GetSteps()[ m_stepAt[ (*same).second ] ];
        if ( present.GetVariants().end() == std::find( present.GetVariants().begin(), present.GetVariants().end(), variant ) )
            present.GetVariants().push_back( variant );
        present.SetIsPinned( present.IsPinned() || step.IsPinned() );
        return present.GetId();
    }

    const CORE::CString base = step.GetItemId() + "/" + step.GetOperation();
    step.SetId( base );
    for ( UInt32 number=2; m_stepAt.end() != m_stepAt.find( step.GetId() ); ++number )
        step.SetId( base + "-" + CORE::UInt32ToString( number ) );
    step.GetVariants().push_back( variant );
    if ( GUCEF_NULL != output )
        m_outputs[ step.GetId() ] = *output;
    else
        Evaluate( step, variant );
    m_stepOfIdentity[ identityHash ] = step.GetId();
    m_stepAt[ step.GetId() ] = m_plan->GetSteps().size();
    m_plan->GetSteps().push_back( step );
    return step.GetId();
}

/*-------------------------------------------------------------------------*/

void
CPlanBuilder::Evaluate( CPackBuildStep& step, const CORE::CString& variant )
{GUCEF_TRACE;

    const TIPackBuildStepExecutorPtr executor = CAssetConverterGlobal::Instance()->GetPackBuildStepRegistry().Find( step.GetOperation() );
    if ( executor.IsNULL() )
    {
        step.SetState( PACKBUILDSTEPSTATE_BLOCKED );
        step.SetReason( "Nothing is registered for the step \"" + step.GetOperation() + "\"" );
        return;
    }
    CPackBuildStepContext context;
    const TItemMap::const_iterator item = m_items.find( step.GetItemId() );
    CPackBuildPlanner::MakeContext( *m_project, item != m_items.end() ? (*item).second : GUCEF_NULL, m_request->GetResolver(), step, m_outputs, context );
    context.SetProfile( &m_values[ variant ].GetProfile() );

    CPackBuildCacheEntry ready;
    CORE::CString storeReason;
    bool exists = GUCEF_NULL != context.GetItem() && CPackBuildPlanner::FindInStore( GetSource( *context.GetItem() ), step, ready, storeReason );
    CORE::CString knownDigest;
    const bool hasKey = CPackBuildPlanner::MakeKey( context, m_outputs, m_request->GetCache(), step, knownDigest );
    if ( exists )
    {
        CPackBuildPlanner::AddDependencies( ready.GetResult(), step );
        ready.SetKey( step.GetKey() );
    }
    else
        exists = hasKey && GUCEF_NULL != m_request->GetCache() && m_request->GetCache()->Peek( step.GetKey(), ready );
    if ( exists )
    {
        step.SetState( PACKBUILDSTEPSTATE_EXISTS );
        step.SetResultVfsFolder( ready.GetVfsFolder() );
        step.SetResultFiles( ready.GetResult().GetFiles() );
        step.SetEstimatedSize( ready.GetSizeInBytes() );
        m_outputs[ step.GetId() ] = ready;
        return;
    }
    if ( !knownDigest.IsNULLOrEmpty() )
    {
        // what comes after can be there although this is not
        CPackBuildCacheEntry known;
        known.GetResult().GetDetails().SetNodeType( GUCEF_DATATYPE_OBJECT );
        known.GetResult().GetDetails().SetAttribute( "digest", knownDigest );
        m_outputs[ step.GetId() ] = known;
    }

    CORE::CString reason;
    if ( executor->IsBlocked( context, reason ) )
    {
        step.SetState( PACKBUILDSTEPSTATE_BLOCKED );
        step.SetReason( reason );
        return;
    }
    step.SetState( PACKBUILDSTEPSTATE_WILL_RUN );
    step.SetReason( storeReason );
    CORE::CDataNode previous;
    if ( GUCEF_NULL != m_request->GetCache() && m_request->GetCache()->LoadKeyParts( CPackBuildPlanner::MakeStepName( *m_project, step ), previous ) )
    {
        const CORE::CString difference = CPackBuildStepKey::DescribeDifference( previous, step.GetKeyParts() );
        if ( !difference.IsNULLOrEmpty() )
        {
            step.SetState( PACKBUILDSTEPSTATE_STALE );
            step.SetReason( storeReason.IsNULLOrEmpty() ? difference : storeReason + "; " + difference );
        }
        else
        if ( storeReason.IsNULLOrEmpty() )
            step.SetReason( "its result is no longer there" );
    }
    else
    if ( storeReason.IsNULLOrEmpty() )
        step.SetReason( "there is no result yet" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPlanBuilder::AddSource( const CPackProjectItem& item, const CORE::CString& variant )
{GUCEF_TRACE;

    return AddSourceOf( item, item.GetLink(), GetSource( item ), variant );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPlanBuilder::AddSourceOf( const CPackProjectItem& item, const CPackProjectLink& link, const CPackBuildSource& source, const CORE::CString& variant )
{GUCEF_TRACE;

    CPackBuildStep step;
    step.SetOperation( CPackBuildStep::OperationSource );
    step.SetItemId( item.GetId() );
    step.SetSettings( CORE::CDataNode( "settings", GUCEF_DATATYPE_OBJECT ) );
    CPackProject::WriteText( step.GetSettings(), "mount", link.GetMount() );
    CPackProject::WriteText( step.GetSettings(), "sourcePack", link.GetSourcePack() );
    CPackProject::WriteText( step.GetSettings(), "path", link.GetAssetPath() );
    CPackProject::WriteText( step.GetSettings(), "sha256", link.GetSha256() );

    CPackBuildCacheEntry output;
    output.GetResult().SetMainFile( CVfsPaths::NameOf( link.GetAssetPath() ) );
    output.GetResult().GetFiles().push_back( output.GetResult().GetMainFile() );
    output.GetResult().SetContentClass( "data" );
    output.GetResult().GetDetails().SetNodeType( GUCEF_DATATYPE_OBJECT );
    const bool isFolder = link.IsFolder() && link.GetPickedMount().IsNULLOrEmpty();
    CPackBuildFolderContent content;
    CORE::CString contentReason;
    if ( isFolder )
    {
        step.GetSettings().SetAttribute( "folder", true );
        CPackProject::WriteTextList( step.GetSettings(), "without", link.GetWithout() );
        output.GetResult().GetDetails().SetAttribute( "folder", true );
    }
    if ( isFolder && !source.GetOriginalVfsPath().IsNULLOrEmpty() && content.Read( source.GetOriginalVfsPath(), link.GetWithout(), contentReason ) )
    {
        output.SetVfsFolder( source.GetOriginalVfsPath() );
        output.GetResult().SetMainFile( content.GetFiles().front() );
        output.GetResult().GetFiles() = content.GetFiles();
        output.GetResult().SetIsSuccess( true );
        output.SetSizeInBytes( content.GetSizeInBytes() );
        output.SetFiles( content.GetDigests() );
        output.GetResult().GetDetails().SetAttribute( "digest", content.GetDigest() );
        step.SetKey( content.GetDigest() );
        step.GetInputFiles().push_back( source.GetOriginalVfsPath() );
        step.SetResultVfsFolder( output.GetVfsFolder() );
        step.SetResultFiles( output.GetResult().GetFiles() );
        step.SetEstimatedSize( output.GetSizeInBytes() );
        step.SetState( PACKBUILDSTEPSTATE_EXISTS );
        if ( PACKSOURCEAVAILABILITY_CHANGED == source.GetAvailability() )
            step.SetReason( source.GetReason() );
        return AddStep( step, variant, &output );
    }
    if ( !isFolder && !source.GetOriginalVfsPath().IsNULLOrEmpty() )
    {
        output.SetVfsFolder( CVfsPaths::FolderOf( source.GetOriginalVfsPath() ) );
        output.GetResult().SetMainFile( CVfsPaths::NameOf( source.GetOriginalVfsPath() ) );
        output.GetResult().GetFiles()[ 0 ] = output.GetResult().GetMainFile();
        output.GetResult().SetIsSuccess( true );
        output.SetSizeInBytes( source.GetOriginalSize() );
        const CORE::CString digest = source.GetOriginalSha256().IsNULLOrEmpty() ? CContentHash::HashFile( source.GetOriginalVfsPath() ) : source.GetOriginalSha256();
        output.GetFiles().SetNodeType( GUCEF_DATATYPE_OBJECT );
        output.GetFiles().SetAttribute( output.GetResult().GetMainFile(), digest );
        output.GetResult().GetDetails().SetAttribute( "digest", digest );
        step.SetKey( digest );
        step.GetInputFiles().push_back( source.GetOriginalVfsPath() );
        step.SetResultVfsFolder( output.GetVfsFolder() );
        step.SetResultFiles( output.GetResult().GetFiles() );
        step.SetEstimatedSize( output.GetSizeInBytes() );
        step.SetState( PACKBUILDSTEPSTATE_EXISTS );
        if ( PACKSOURCEAVAILABILITY_CHANGED == source.GetAvailability() )
            step.SetReason( source.GetReason() );
        return AddStep( step, variant, &output );
    }

    // the digest of the link tells what is made from it
    if ( !link.GetSha256().IsNULLOrEmpty() )
        output.GetResult().GetDetails().SetAttribute( "digest", link.GetSha256() );
    step.SetKey( link.GetSha256() );
    step.SetReason( contentReason.IsNULLOrEmpty() ? source.GetReason() : contentReason );
    if ( PACKSOURCEAVAILABILITY_FETCHABLE != source.GetAvailability() )
    {
        step.SetState( PACKBUILDSTEPSTATE_MISSING_SOURCE );
        return AddStep( step, variant, &output );
    }
    step.SetState( PACKBUILDSTEPSTATE_EXISTS );
    CPackBuildStep fetch;
    fetch.SetOperation( CPackBuildStep::OperationFetch );
    fetch.SetItemId( item.GetId() );
    fetch.SetSettings( step.GetSettings() );
    fetch.SetState( PACKBUILDSTEPSTATE_WILL_RUN );
    fetch.SetReason( "the original is not on this machine" );
    fetch.GetInputSteps().push_back( AddStep( step, variant, &output ) );
    return AddStep( fetch, variant, &output );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPlanBuilder::AddExactSource( const CPackProjectItem& item, const CORE::CString& variant )
{GUCEF_TRACE;

    CPackProjectLink picked;
    if ( item.GetLink().GetPickedLink( picked ) )
    {
        // made from the original by something outside of the project
        CPackBuildSource content;
        if ( !m_request->GetResolver()->Resolve( picked, content ) && content.GetReason().IsNULLOrEmpty() )
            content.SetReason( "There is no mount \"" + picked.GetMount() + "\"" );
        content.SetLink( picked );
        if ( PACKSOURCEAVAILABILITY_CHANGED == content.GetAvailability() && m_changedItems.insert( item.GetId() ).second && IsWanted( item.GetId() ) )
            AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeItemChanged, content.GetReason(), item.GetId() );
        return AddSourceOf( item, picked, content, variant );
    }

    // the area and the source pack are the start of the path in the mount: what is before them is the root of the store
    const CPackBuildSource& source = GetSource( item );
    CORE::CString folder = CVfsPaths::Normalize( source.GetIntermediateVfsFolder() );
    if ( folder.IsNULLOrEmpty() )
        folder = CPackBuildConvertStepExecutor::GetSourceFolder( source );
    CORE::CString path;
    if ( !item.GetLink().GetSourcePack().IsNULLOrEmpty() && folder.EndsWith( "/" + item.GetLink().GetSourcePack() ) )
        path = CVfsPaths::Join( CVfsPaths::FolderOf( folder.CutChars( item.GetLink().GetSourcePack().Length() + 1, false ) ), item.GetLink().GetPickedPath() );

    CPackBuildStep step;
    step.SetOperation( CPackBuildStep::OperationSource );
    step.SetItemId( item.GetId() );
    step.SetSettings( CORE::CDataNode( "settings", GUCEF_DATATYPE_OBJECT ) );
    CPackProject::WriteText( step.GetSettings(), "mount", item.GetLink().GetMount() );
    CPackProject::WriteText( step.GetSettings(), "path", item.GetLink().GetPickedPath() );
    step.GetSettings().SetAttribute( "exactFile", true );
    CPackBuildCacheEntry output;
    output.GetResult().SetMainFile( CVfsPaths::NameOf( item.GetLink().GetPickedPath() ) );
    output.GetResult().GetFiles().push_back( output.GetResult().GetMainFile() );
    output.GetResult().SetContentClass( "data" );
    const CORE::CString digest = !path.IsNULLOrEmpty() && VFS::CVfsGlobal::Instance()->GetVfs().FileExists( path ) ? CContentHash::HashFile( path ) : CORE::CString::Empty;
    if ( digest.IsNULLOrEmpty() )
    {
        step.SetState( PACKBUILDSTEPSTATE_MISSING_SOURCE );
        step.SetReason( "The picked file \"" + item.GetLink().GetPickedPath() + "\" is not there" );
        return AddStep( step, variant, &output );
    }
    output.SetVfsFolder( CVfsPaths::FolderOf( path ) );
    output.GetResult().SetIsSuccess( true );
    output.SetSizeInBytes( VFS::CVfsGlobal::Instance()->GetVfs().GetFileSize( path ) );
    output.GetFiles().SetNodeType( GUCEF_DATATYPE_OBJECT );
    output.GetFiles().SetAttribute( output.GetResult().GetMainFile(), digest );
    output.GetResult().GetDetails().SetNodeType( GUCEF_DATATYPE_OBJECT );
    output.GetResult().GetDetails().SetAttribute( "digest", digest );
    step.SetKey( digest );
    step.GetInputFiles().push_back( path );
    step.SetResultVfsFolder( output.GetVfsFolder() );
    step.SetResultFiles( output.GetResult().GetFiles() );
    step.SetEstimatedSize( output.GetSizeInBytes() );
    step.SetState( PACKBUILDSTEPSTATE_EXISTS );
    return AddStep( step, variant, &output );
}

/*-------------------------------------------------------------------------*/

void
CPlanBuilder::ApplyPin( const CPackProjectItem& item, const CORE::CString& variant, CPackBuildStep& step ) const
{GUCEF_TRACE;

    const CPackProjectWorkflowStep* pinned = FindPinned( item.GetWorkflow(), variant, step.GetOperation() );
    if ( GUCEF_NULL == pinned )
        return;
    step.SetIsPinned( true );
    CPlatformProfileResolver::Merge( step.GetSettings(), pinned->GetSettings() );
}

/*-------------------------------------------------------------------------*/

/** The step after a folder that makes its textures in the size and format of the pack, for an item with settings for it; else the step of the folder */
CORE::CString
CPlanBuilder::AddFolderTextures( const CPackProjectItem& item, const CORE::CString& variant, const CORE::CString& folderStep )
{GUCEF_TRACE;

    const CORE::CString mainFile = m_outputs[ folderStep ].GetResult().GetMainFile();
    if ( GUCEF_NULL == FindPinned( item.GetWorkflow(), variant, CPackBuildStep::OperationTexture ) || mainFile.IsNULLOrEmpty() || !m_outputs[ folderStep ].GetResult().IsSuccess() )
        return folderStep;
    CPackBuildStep step;
    step.SetOperation( CPackBuildStep::OperationTexture );
    step.SetItemId( item.GetId() );
    step.SetSettings( CORE::CDataNode( "settings", GUCEF_DATATYPE_OBJECT ) );
    CopyValue( m_values[ variant ].GetProfile().GetDefaults(), "image.maxSize", step.GetSettings(), "maxSize" );
    ApplyPin( item, variant, step );
    step.GetSettings().SetAttribute( "folder", true );
    step.GetSettings().SetAttribute( "main", mainFile );
    CPackProject::WriteTextList( step.GetSettings(), "without", item.GetLink().GetWithout() );
    CORE::CString problem;
    if ( !CPackBuildFolderTextures::Check( step.GetSettings(), problem ) )
    {
        if ( IsWanted( item.GetId() ) )
            AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeStepFailed, problem, item.GetId(), variant );
        return CORE::CString::Empty;
    }
    step.GetInputSteps().push_back( folderStep );
    return AddStep( step, variant, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

/** What a bake of textures needs to know of the product and the engine, for a conversion that asks for one and does not say it itself */
void
CPlanBuilder::AddViewOfTransfer( const CORE::CString& variant, CPackBuildStep& step ) const
{GUCEF_TRACE;

    CORE::CDataNode* const rules = step.GetSettings().FindChild( "rules" );
    CORE::CDataNode* const transfer = GUCEF_NULL != rules ? rules->FindChild( CTransferSurfacePostProcessor::TypeName ) : GUCEF_NULL;
    if ( GUCEF_NULL == transfer )
        return;
    const TValuesMap::const_iterator found = m_values.find( variant );
    const CORE::CDataNode* const values = found != m_values.end() ? &(*found).second.GetProfile().GetDefaults() : GUCEF_NULL;
    if ( !transfer->GetAttributeValueOrChildValueByName( "pixelSizeAtNearest" ).IsInitialized() )
    {
        Float32 pixelSize = m_project->GetView().GetAttributeValueOrChildValueByName( "pixelSizeAtNearest" ).AsFloat32( 0.0f, true );
        const CORE::CDataNode* const cook = GUCEF_NULL != values ? values->FindChild( "cook" ) : GUCEF_NULL;
        if ( GUCEF_NULL != cook )
            pixelSize = cook->GetAttributeValueOrChildValueByName( "pixelSizeAtNearest" ).AsFloat32( pixelSize, true );
        if ( pixelSize > 0.0f )
            transfer->SetAttribute( "pixelSizeAtNearest", pixelSize );
    }
    TAssetCookerPtr cooker;
    if ( !transfer->GetAttributeValueOrChildValueByName( "tangentFrame" ).IsInitialized() && GUCEF_NULL != values &&
         CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetCooker( ReadProfileText( *values, "engine" ), cooker ) )
        transfer->SetAttribute( "tangentFrame", CSurfaceTransferSettings::TangentFrameToString( cooker->UsesNormalisedTangentFrame() ? CSurfaceTransferSettings::TANGENTFRAME_NORMALISED
                                                                                                                                         : CSurfaceTransferSettings::TANGENTFRAME_INTERPOLATED ) );
}

/*-------------------------------------------------------------------------*/

/** The parts of the item, for a conversion that reduces its meshes or bakes their surface. A rule for the parts in the step itself goes before those of the item */
void
CPlanBuilder::AddParts( const CPackProjectItem& item, CPackBuildStep& step )
{GUCEF_TRACE;

    CORE::CDataNode* const rules = step.GetSettings().FindChild( "rules" );
    if ( GUCEF_NULL == rules || item.GetParts().empty() || GUCEF_NULL != rules->FindChild( CSurfaceImportance::SettingsName ) ||
         ( GUCEF_NULL == rules->FindChild( CSimplifyMeshesPostProcessor::TypeName ) && GUCEF_NULL == rules->FindChild( CTransferSurfacePostProcessor::TypeName ) ) )
        return;
    CORE::CDataNode* const importance = rules->AddChild( CSurfaceImportance::SettingsName, GUCEF_DATATYPE_OBJECT );
    importance->SetAttribute( SettingOfItem, true );
    CSurfacePart::Serialize( item.GetParts(), *importance->AddChild( CSurfaceImportance::SettingParts, GUCEF_DATATYPE_ARRAY ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPlanBuilder::AddConversion( const CPackProjectItem& item, const CORE::CString& format, const CORE::CString& variant )
{GUCEF_TRACE;

    const CPackBuildSource& source = GetSource( item );
    CPackBuildStep step;
    step.SetOperation( CPackBuildStep::OperationConvert );
    step.SetItemId( item.GetId() );
    step.GetInputSteps().push_back( AddSource( item, variant ) );
    step.SetSettings( CORE::CDataNode( "settings", GUCEF_DATATYPE_OBJECT ) );
    step.GetSettings().SetAttribute( "to", format );
    ApplyPin( item, variant, step );
    AddViewOfTransfer( variant, step );
    AddParts( item, step );

    // an intermediate names the files it shares with its source by the way from one folder to the other
    CORE::CDataNode links( "links", GUCEF_DATATYPE_OBJECT );
    const CORE::CString owner = item.GetLink().GetMount() + ":/" + item.GetLink().GetSourcePack();
    CORE::CString folder = CPackBuildConvertStepExecutor::GetSourceFolder( source );
    CORE::CDataNode known;
    if ( folder.IsNULLOrEmpty() && GUCEF_NULL != m_request->GetCache() && m_request->GetCache()->LoadKeyParts( FolderPrefix + owner, known ) )
        folder = CPackProject::ReadText( known, "source" );
    CPackProject::WriteText( links, "owner", owner );
    CPackProject::WriteText( links, "source", folder );
    if ( GUCEF_NULL != m_request->GetCache() )
        CPackProject::WriteText( links, "cache", m_request->GetCache()->GetFolder() );
    CPackProject::WriteObject( step.GetSettings(), "links", links );

    if ( !source.GetIntermediateVfsFolder().IsNULLOrEmpty() )
    {
        CORE::CString::StringVector placements;
        CAuthoredInputFiles::GetDefaultPlacements( placements );
        CAuthoredInputFiles::ListOfAsset( source.GetIntermediateVfsFolder(), item.GetLink().GetAssetPath(), placements, step.GetInputFiles() );
    }
    return AddStep( step, variant, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPlanBuilder::AddCook( const CPackProjectItem& item, const CPackProjectPlacement& placement, const CORE::CString& variant )
{GUCEF_TRACE;

    const CPlatformProfile& values = m_values[ variant ].GetProfile();
    CPackBuildStep step;
    step.SetOperation( CPackBuildStep::OperationCook );
    step.SetItemId( item.GetId() );
    step.SetSettings( CORE::CDataNode( "settings", GUCEF_DATATYPE_OBJECT ) );
    step.GetSettings().SetAttribute( "cookProfile", ReadProfileText( values.GetDefaults(), "cookProfile" ) );
    ApplyPin( item, variant, step );
    step.GetSettings().SetAttribute( "engine", ReadProfileText( values.GetDefaults(), "engine" ) );   // a pin changes how, not for what
    const CORE::CString profileName = CPackProject::ReadText( step.GetSettings(), "cookProfile" );
    CCookProfile profile;
    if ( !profile.ApplyPreset( profileName ) )
    {
        AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeProfile, "There is no cook profile \"" + profileName + "\"", item.GetId(), variant );
        return CORE::CString::Empty;
    }
    profile.m_name = profileName;
    // the view is that of the product; a platform profile and an item can have another one
    profile.m_pixelSizeAtNearest = std::max( m_project->GetView().GetAttributeValueOrChildValueByName( "pixelSizeAtNearest" ).AsFloat32( 0.0f ), 0.0f );
    CORE::CDataNode document( "profile", GUCEF_DATATYPE_OBJECT );
    profile.Serialize( document );
    const CORE::CDataNode* changes[] = { values.GetDefaults().FindChild( "cook" ), step.GetSettings().FindChild( "cook" ) };
    for ( size_t c=0; c<2; ++c )
    {
        if ( GUCEF_NULL == changes[ c ] )
            continue;
        CORE::CDataNode change( *changes[ c ] );
        change.DelAttribute( "name" );
        change.DelAttribute( "preset" );
        CPlatformProfileResolver::Merge( document, change );
        profile.Deserialize( document );
        document = CORE::CDataNode( "profile", GUCEF_DATATYPE_OBJECT );
        profile.Serialize( document );
    }
    step.GetSettings().DelChild( "cook" );
    CPackProject::WriteObject( step.GetSettings(), "profile", document );
    CPackProject::WriteText( step.GetSettings(), "resourcePath", CPackBuildCookStepExecutor::MakeResourcePath( placement.GetPath(), item.GetLink().GetAssetPath() ) );
    const CORE::CString outputPath = CPackBuildCookStepExecutor::MakeOutputPath( placement.GetPath(), item.GetLink().GetAssetPath() );
    if ( !outputPath.IsNULLOrEmpty() )
        step.GetSettings().SetAttribute( "outputPath", outputPath );
    step.GetSettings().SetAttribute( "file", CVfsPaths::NameOf( placement.GetPath() ) );
    step.GetSettings().SetAttribute( "place", placement.GetPath() );
    step.GetInputSteps().push_back( AddConversion( item, "gltf", variant ) );
    if ( GUCEF_NULL != m_plan->GetSteps()[ m_stepAt[ step.GetInputSteps().front() ] ].GetSettings().FindChild( "rules" ) )
        step.GetSettings().SetAttribute( "ownConversion", true );
    return AddStep( step, variant, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

void
CPlanBuilder::PlaceItem( const CPackProjectItem& item, size_t outputIndex )
{GUCEF_TRACE;

    const CORE::CString variant = m_plan->GetOutputs()[ outputIndex ].GetVariant();
    const bool isReported = m_isWantedOutput[ outputIndex ] && IsWanted( item.GetId() );
    CORE::CString targetId;
    CORE::CString variantId;
    CPackProjectVariantSelector::SplitVariantName( variant, targetId, variantId );
    const CPackProjectPlacement* placement = item.FindPlacement( m_plan->GetOutputs()[ outputIndex ].GetPackId(), targetId, variantId );
    if ( GUCEF_NULL == placement )
        return;
    if ( !item.GetLink().IsLinked() )
    {
        m_openItems.insert( item.GetId() );
        if ( isReported && item.IsRequired() )
            AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeItemOpen, "No source is chosen" + ( item.GetLink().GetUnresolvedPath().IsNULLOrEmpty() ? CORE::CString::Empty : "; \"" + item.GetLink().GetUnresolvedPath() + "\" of the table was not found" ), item.GetId() );
        else
        if ( isReported )
        {
            // an item that may be left out needs no attention, unless it names a source that was not found
            const CORE::CString& unresolvedPath = item.GetLink().GetUnresolvedPath();
            if ( unresolvedPath.IsNULLOrEmpty() )
                AddProblem( PACKPROBLEMSEVERITY_NOTE, CPackProjectProblem::CodeItemOpen, "No source is chosen; the item is optional and is left out", item.GetId() );
            else
                AddProblem( PACKPROBLEMSEVERITY_WARNING, CPackProjectProblem::CodeItemOpen, "No source is chosen; \"" + unresolvedPath + "\" of the table was not found; the item is left out", item.GetId() );
        }
        return;
    }
    const CPackBuildSource& source = GetSource( item );
    if ( PACKSOURCEAVAILABILITY_CHANGED == source.GetAvailability() )
    {
        m_changedItems.insert( item.GetId() );
        if ( isReported )
            AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeItemChanged, source.GetReason(), item.GetId() );
    }
    if ( isReported && m_request->IsLocked() && item.GetLink().GetSha256().IsNULLOrEmpty() )
        AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeLocked, "The project has no digest of the original", item.GetId() );

    const CPlatformProfile& profile = m_values[ variant ].GetProfile();
    TPackProjectProblemVector problems;
    CORE::CString format = CPackBuildPlanner::SelectFormat( item, *placement, profile, problems );
    if ( isReported )
        AddProblems( problems, variant );
    if ( format.IsNULLOrEmpty() )
        return;
    CORE::CString operation = GetOperationOfFormat( format );
    if ( operation.IsNULLOrEmpty() )
    {
        m_blockedItems.insert( item.GetId() );
        if ( isReported )
            AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeCodecMissing, "No codec for the format \"" + format + "\" is loaded", item.GetId(), variant );
        return;
    }

    if ( item.GetLink().IsFolder() && CPackProjectPlacement::FormatCopy != format )
    {
        m_blockedItems.insert( item.GetId() );
        if ( isReported )
            AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeCodecMissing, "A folder is packed as it is and cannot be made into \"" + format + "\"", item.GetId(), variant );
        return;
    }

    CPackBuildPlanEntry entry;
    entry.SetItemId( item.GetId() );
    entry.SetPackPath( placement->GetPath() );
    const CORE::CString engine = ReadProfileText( profile.GetDefaults(), "engine" );
    if ( CPackProjectPlacement::FormatIntermediate == format )
    {
        CPackBuildStep step;
        step.SetOperation( operation );
        step.SetItemId( item.GetId() );
        step.SetSettings( CORE::CDataNode( "settings", GUCEF_DATATYPE_OBJECT ) );
        step.GetSettings().SetAttribute( "file", CVfsPaths::NameOf( placement->GetPath() ) );
        ApplyPin( item, variant, step );
        step.GetInputSteps().push_back( AddConversion( item, "gltf", variant ) );
        entry.SetStepId( AddStep( step, variant, GUCEF_NULL ) );
    }
    else
    if ( CPackBuildStep::OperationCopy == operation )
    {
        // the bytes of the stage that was picked
        if ( PACKASSETSTAGE_COOKED == item.GetLink().GetPickedStage() && item.GetLink().GetPickedTarget() != engine )
        {
            if ( isReported )
                AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeCookerMissing, "The picked file was made for \"" + item.GetLink().GetPickedTarget() + "\" and the variant uses \"" + engine + "\"", item.GetId(), variant );
            return;
        }
        if ( !item.GetLink().GetPickedMount().IsNULLOrEmpty() )
            entry.SetStepId( AddExactSource( item, variant ) );
        else
        if ( PACKASSETSTAGE_ORIGINAL == item.GetLink().GetPickedStage() )
            entry.SetStepId( AddSource( item, variant ) );
        else
        if ( item.GetLink().IsExactFile() || PACKASSETSTAGE_COOKED == item.GetLink().GetPickedStage() )
            entry.SetStepId( AddExactSource( item, variant ) );
        else
        {
            const CORE::CString extension = CVfsPaths::ExtensionOf( item.GetLink().GetPickedPath() );
            entry.SetStepId( AddConversion( item, "glb" == extension ? CORE::CString( "gltf" ) : extension, variant ) );
        }
    }
    else
    if ( CPackBuildStep::OperationCook == operation )
        entry.SetStepId( AddCook( item, *placement, variant ) );
    else
    if ( CPackBuildStep::OperationConvert == operation )
        entry.SetStepId( AddConversion( item, format, variant ) );
    else
    {
        CPackBuildStep step;
        step.SetOperation( operation );
        step.SetItemId( item.GetId() );
        CORE::CDataNode& settings = step.GetSettings();
        settings = CORE::CDataNode( "settings", GUCEF_DATATYPE_OBJECT );
        if ( CPackBuildStep::OperationVideo == operation )
        {
            const CORE::CString ofProfile = ReadProfileText( profile.GetDefaults(), "video.format" );
            if ( format == ContainerOf( format ) && ContainerOf( ofProfile ) == format )
                format = ofProfile;
            CopyValue( profile.GetDefaults(), "video.maxWidth", settings, "maxWidth" );
            CopyValue( profile.GetDefaults(), "video.maxHeight", settings, "maxHeight" );
            CopyValue( profile.GetDefaults(), "video.maxFps", settings, "maxFps" );
            CopyValue( profile.GetRatios(), "video.kilobitsPerSecond", settings, "kilobitsPerSecond" );
        }
        else
        {
            CPackProject::WriteText( settings, "usage", item.GetUsage() );
            if ( CPackBuildStep::OperationAudio == operation )
            {
                const CORE::CString usage = GetAudioUsage( item );
                CopyValue( profile.GetDefaults(), "audio." + usage + ".quality", settings, "quality" );
                CopyValue( profile.GetDefaults(), "audio." + usage + ".sampleRate", settings, "sampleRate" );
                CopyValue( profile.GetDefaults(), "audio." + usage + ".channels", settings, "channels" );
                CopyValue( profile.GetRatios(), usage + ".kilobitsPerSecond", settings, "kilobitsPerSecond" );
            }
            else
                CopyValue( profile.GetDefaults(), "image.maxSize", settings, "maxSize" );
        }
        settings.SetAttribute( "format", format );
        if ( CPackBuildStep::OperationTexture == operation && format == ContainerOf( format ) )
        {
            // which block format fits is known when the picture is read
            CopyValue( profile.GetRatios(), "normalmap" == item.GetUsage() ? "normal.bitsPerPixel" : "colour.bitsPerPixel", settings, "bitsPerPixel" );
            CORE::CString::StringVector families;
            CPlatformProfileResolver::FindList( profile.GetFacts(), "gpu.textureFamilies", families );
            CPackProject::WriteTextList( settings, "textureFamilies", families );
        }
        ApplyPin( item, variant, step );
        format = CPackProject::ReadText( settings, "format" );
        if ( GetOperationOfFormat( format ) != operation )
        {
            if ( isReported )
                AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeCodecMissing, "The pinned step \"" + operation + "\" cannot make the format \"" + format + "\"", item.GetId(), variant );
            return;
        }
        step.GetInputSteps().push_back( NeedsConversion( source, operation ) ? AddConversion( item, "gltf", variant ) : AddSource( item, variant ) );
        entry.SetStepId( AddStep( step, variant, GUCEF_NULL ) );
        if ( !IsSameContainer( CVfsPaths::ExtensionOf( entry.GetPackPath() ), ContainerOf( format ) ) )
            entry.SetPackPath( CVfsPaths::WithoutExtension( entry.GetPackPath() ) + "." + ContainerOf( format ) );
    }
    if ( entry.GetStepId().IsNULLOrEmpty() )
        return;
    entry.SetFormat( format );
    if ( item.GetLink().IsFolder() )
    {
        const CORE::CString mainFile = m_outputs[ entry.GetStepId() ].GetResult().GetMainFile();
        entry.SetStepId( AddFolderTextures( item, variant, entry.GetStepId() ) );
        if ( entry.GetStepId().IsNULLOrEmpty() )
            return;
        // the first file stands for the folder; the others are its companions
        entry.SetPackPath( CVfsPaths::Join( placement->GetPath(), mainFile ) );
        m_plan->GetOutputs()[ outputIndex ].GetEntries().push_back( entry );
        return;
    }

    // a target that cannot read a file has no use for it
    CORE::CString::StringVector runtimeCodecs;
    const CORE::CString container = CVfsPaths::ExtensionOf( entry.GetPackPath() );
    const CORE::CString kind = GetKindOfExtension( container );
    if ( isReported && CPackBuildStep::OperationCook != operation && ( "image" == kind || "texture" == kind || "audio" == kind || "video" == kind ) && CPlatformProfileResolver::FindList( profile.GetFacts(), "runtimeCodecs", runtimeCodecs ) )
    {
        bool isListed = false;
        for ( size_t c=0; c<runtimeCodecs.size(); ++c )
            isListed = isListed || IsSameContainer( ContainerOf( runtimeCodecs[ c ] ), container );
        if ( !isListed )
            AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeRuntimeCodec, "The profile \"" + profile.GetId() + "\" does not list \"" + container + "\" among what the target can read", item.GetId(), variant );
    }
    static const char* const lossyEndings[] = { "mp3", "ogg", "opus", "m4a", "aac", "wma" };
    const CORE::CString sourceContainer = CVfsPaths::ExtensionOf( item.GetLink().GetAssetPath() );
    for ( size_t l=0; isReported && CPackBuildStep::OperationAudio == operation && l<sizeof( lossyEndings ) / sizeof( lossyEndings[ 0 ] ); ++l )
        if ( sourceContainer == lossyEndings[ l ] && sourceContainer != container && "wav" != container && "flac" != container )
            AddProblem( PACKPROBLEMSEVERITY_WARNING, CPackProjectProblem::CodeLossySource, "The original is a ." + sourceContainer + " file, which has lost quality already; it loses more as ." + container, item.GetId() );

    m_plan->GetOutputs()[ outputIndex ].GetEntries().push_back( entry );
}

/*-------------------------------------------------------------------------*/

void
CPlanBuilder::CollectNeeded( const CORE::CString& stepId, bool throughExisting, CORE::CString::StringSet& needed ) const
{GUCEF_TRACE;

    CORE::CString::StringVector queue( 1, stepId );
    for ( size_t q=0; q<queue.size(); ++q )
    {
        const TIndexMap::const_iterator at = m_stepAt.find( queue[ q ] );
        if ( at == m_stepAt.end() || !needed.insert( queue[ q ] ).second )
            continue;
        const CPackBuildStep& step = m_plan->GetSteps()[ (*at).second ];
        if ( throughExisting || PACKBUILDSTEPSTATE_EXISTS != step.GetState() )
            for ( size_t i=0; i<step.GetInputSteps().size(); ++i )
                queue.push_back( step.GetInputSteps()[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CPlanBuilder::LeaveOutMissing( void )
{GUCEF_TRACE;

    for ( size_t o=0; o<m_plan->GetOutputs().size(); ++o )
    {
        CPackBuildPlanOutput& output = m_plan->GetOutputs()[ o ];
        TPackBuildPlanEntryVector kept;
        for ( size_t e=0; e<output.GetEntries().size(); ++e )
        {
            const CPackBuildPlanEntry& entry = output.GetEntries()[ e ];
            const CPackProjectItem& item = *m_items[ entry.GetItemId() ];
            const bool isReported = m_isWantedOutput[ o ] && IsWanted( item.GetId() );
            CORE::CString::StringSet needed;
            CollectNeeded( entry.GetStepId(), false, needed );
            bool isMissing = false;
            for ( CORE::CString::StringSet::const_iterator n = needed.begin(); n != needed.end(); ++n )
            {
                const CPackBuildStep& step = m_plan->GetSteps()[ m_stepAt[ *n ] ];
                if ( PACKBUILDSTEPSTATE_MISSING_SOURCE == step.GetState() )
                {
                    isMissing = true;
                    m_unavailableItems.insert( item.GetId() );
                    if ( isReported )
                        AddProblem( item.IsRequired() ? PACKPROBLEMSEVERITY_ERROR : PACKPROBLEMSEVERITY_WARNING, CPackProjectProblem::CodeItemUnavailable, step.GetReason() + ( item.IsRequired() ? "" : "; the item is left out" ), item.GetId() );
                }
                if ( PACKBUILDSTEPSTATE_BLOCKED == step.GetState() )
                {
                    m_blockedItems.insert( item.GetId() );
                    if ( isReported )
                        AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackBuildStep::OperationCook == step.GetOperation() ? CPackProjectProblem::CodeCookerMissing : CPackProjectProblem::CodeCodecMissing, step.GetReason(), item.GetId(), output.GetVariant() );
                }
            }
            if ( !isMissing || item.IsRequired() )
                kept.push_back( entry );
        }
        output.GetEntries().swap( kept );
    }
}

/*-------------------------------------------------------------------------*/

void
CPlanBuilder::AddCompanions( void )
{GUCEF_TRACE;

    for ( size_t o=0; o<m_plan->GetOutputs().size(); ++o )
    {
        CPackBuildPlanOutput& output = m_plan->GetOutputs()[ o ];
        const size_t count = output.GetEntries().size();
        for ( size_t e=0; e<count; ++e )
        {
            const CPackBuildPlanEntry entry = output.GetEntries()[ e ];
            const CPackBuildStep& step = m_plan->GetSteps()[ m_stepAt[ entry.GetStepId() ] ];
            if ( CPackBuildStep::OperationCook != step.GetOperation() && CPackBuildStep::OperationConvert != step.GetOperation() && !CPackProject::ReadFlag( step.GetSettings(), "folder", false ) )
                continue;
            if ( PACKBUILDSTEPSTATE_EXISTS != step.GetState() )
            {
                output.SetAreDependenciesKnown( false );
                continue;
            }
            TPackBuildPlanEntryVector companions;
            CPackBuildPlanner::MakeCompanionEntries( step, m_outputs[ step.GetId() ], entry, companions );
            output.GetEntries().insert( output.GetEntries().end(), companions.begin(), companions.end() );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CPlanBuilder::CheckPaths( void )
{GUCEF_TRACE;

    for ( size_t o=0; o<m_plan->GetOutputs().size(); ++o )
    {
        CPackBuildPlanOutput& output = m_plan->GetOutputs()[ o ];
        TIndexMap paths;
        TTextMap cases;
        TPackBuildPlanEntryVector kept;
        kept.reserve( output.GetEntries().size() );
        for ( size_t e=0; e<output.GetEntries().size(); ++e )
        {
            const CPackBuildPlanEntry& entry = output.GetEntries()[ e ];
            const TIndexMap::const_iterator same = paths.find( entry.GetPackPath() );
            if ( same == paths.end() )
            {
                paths[ entry.GetPackPath() ] = kept.size();
                const CORE::CString caseKey = CPackProjectPathRules::MakeCaseKey( entry.GetPackPath() );
                if ( cases.end() != cases.find( caseKey ) && m_isWantedOutput[ o ] )
                    AddProblem( PACKPROBLEMSEVERITY_WARNING, CPackProjectProblem::CodePathCase, "\"" + entry.GetPackPath() + "\" and \"" + cases[ caseKey ] + "\" differ in letter case only", entry.GetItemId(), output.GetVariant() );
                cases[ caseKey ] = entry.GetPackPath();
                kept.push_back( entry );
                continue;
            }

            // equal content is stored once; what is not made yet is compared when it is
            const CPackBuildPlanEntry& other = kept[ (*same).second ];
            const CPackBuildCacheEntry& first = m_outputs[ other.GetStepId() ];
            const CPackBuildCacheEntry& second = m_outputs[ entry.GetStepId() ];
            const CORE::CString firstDigest = CPackProject::ReadText( first.GetFiles(), other.GetFile().IsNULLOrEmpty() ? first.GetResult().GetMainFile() : other.GetFile() );
            const CORE::CString secondDigest = CPackProject::ReadText( second.GetFiles(), entry.GetFile().IsNULLOrEmpty() ? second.GetResult().GetMainFile() : entry.GetFile() );
            if ( other.GetStepId() == entry.GetStepId() && other.GetFile() == entry.GetFile() && other.GetItemId() == entry.GetItemId() )
                continue;
            if ( firstDigest.IsNULLOrEmpty() || secondDigest.IsNULLOrEmpty() )
                kept.push_back( entry );
            else
            if ( firstDigest != secondDigest && m_isWantedOutput[ o ] )
                AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodePathConflict, "\"" + entry.GetPackPath() + "\" is the place of \"" + other.GetItemId() + "\" too, with other content", entry.GetItemId(), output.GetVariant() );
        }
        output.GetEntries().swap( kept );
    }
}

/*-------------------------------------------------------------------------*/

const CPackBuildPlanEntry*
CPlanBuilder::FindPlace( const CORE::CString& variant, const CORE::CString& packPath )
{GUCEF_TRACE;

    TPlacesMap::iterator places = m_places.find( variant );
    if ( places == m_places.end() )
    {
        places = m_places.insert( TPlacesMap::value_type( variant, TPlaceMap() ) ).first;
        for ( size_t o=0; o<m_plan->GetOutputs().size(); ++o )
            for ( size_t e=0; m_plan->GetOutputs()[ o ].GetVariant() == variant && e<m_plan->GetOutputs()[ o ].GetEntries().size(); ++e )
                (*places).second[ m_plan->GetOutputs()[ o ].GetEntries()[ e ].GetPackPath() ] = std::pair< size_t, size_t >( o, e );
    }
    const TPlaceMap::const_iterator found = (*places).second.find( packPath );
    return found == (*places).second.end() ? GUCEF_NULL : &m_plan->GetOutputs()[ (*found).second.first ].GetEntries()[ (*found).second.second ];
}

/*-------------------------------------------------------------------------*/

bool
CPlanBuilder::AreAllPlacesKnown( const CORE::CString& variant ) const
{GUCEF_TRACE;

    for ( size_t o=0; o<m_plan->GetOutputs().size(); ++o )
        if ( m_plan->GetOutputs()[ o ].GetVariant() == variant && !m_plan->GetOutputs()[ o ].AreDependenciesKnown() )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPlanBuilder::AddRewrite( const CPackProjectIndex* index, size_t outputIndex, size_t entryIndex, const CPackBuildPathMap& pathMap, CORE::CString::StringSet& named )
{GUCEF_TRACE;

    const CPackBuildPlanEntry entry = m_plan->GetOutputs()[ outputIndex ].GetEntries()[ entryIndex ];
    const CORE::CString variant = m_plan->GetOutputs()[ outputIndex ].GetVariant();
    const CPackProjectItem& item = *m_items[ entry.GetItemId() ];
    const bool isReported = m_isWantedOutput[ outputIndex ] && IsWanted( item.GetId() );
    const CORE::CString sourcePath = CPackBuildReferenceIndex::MakeItemSourcePath( item );

    CPackBuildStep step;
    step.SetOperation( CPackBuildStep::OperationRewrite );
    step.SetItemId( item.GetId() );
    step.GetInputSteps().push_back( entry.GetStepId() );
    step.SetSettings( CORE::CDataNode( "settings", GUCEF_DATATYPE_OBJECT ) );
    CPackProjectIndex drawing;
    if ( GUCEF_NULL == index )
    {
        drawing.SetCodec( "gupvgfx" );
        drawing.SetItemId( item.GetId() );
    }
    const CPackProjectIndex& declaration = GUCEF_NULL != index ? *index : drawing;
    CORE::CDataNode document( "index", GUCEF_DATATYPE_OBJECT );
    declaration.Serialize( document, CORE::CDataNodeSerializableSettings() );
    CPackProject::WriteObject( step.GetSettings(), "index", document );

    CORE::CDataNode used( "map", GUCEF_DATATYPE_OBJECT );
    const CORE::CString path = GetResultPath( entry.GetStepId() );
    CORE::CDynamicBuffer bytes;
    if ( path.IsNULLOrEmpty() || !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, path, "rb" ) )
    {
        if ( isReported )
            AddProblem( PACKPROBLEMSEVERITY_WARNING, CPackProjectProblem::CodeReference, "The references of the file can only be checked when it is here", item.GetId(), variant );
        const TPackBuildPathMapEntryVector& entries = pathMap.GetEntries();
        for ( size_t i=0; i<entries.size(); ++i )
            AddMapEntry( used, entries[ i ], 0 );
    }
    else
    {
        TPackBuildReferenceVector references;
        TPackBuildReferenceUseVector uses;
        TPackProjectProblemVector ignored;
        CPackBuildReferenceIndex::Find( declaration, bytes, sourcePath, references, uses, ignored );
        TPackProjectProblemVector problems;
        CORE::CDynamicBuffer rewritten;
        const CPackBuildReferenceRewriter rewriter;
        bool fits = GUCEF_NULL != index ? rewriter.Rewrite( *m_project, declaration, bytes, pathMap, rewritten, problems )
                                              : rewriter.RewriteDrawing( sourcePath, bytes, pathMap, rewritten, problems );
        if ( isReported )
            AddProblems( problems, variant );

        // a reference to a place in the packs: what is there is an item or comes with one
        for ( size_t u=0; u<uses.size(); ++u )
        {
            CORE::CString packPath;
            if ( uses[ u ].IsIgnored() || !CPackBuildReferenceIndex::GetPlaceInPacks( uses[ u ].GetSourcePath(), packPath ) )
                continue;
            const CPackBuildPlanEntry* target = FindPlace( variant, packPath );
            if ( GUCEF_NULL != target )
            {
                named.insert( target->GetItemId() );
                continue;
            }
            if ( !AreAllPlacesKnown( variant ) )
                continue;
            fits = false;
            if ( isReported )
            {
                CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeReference, "Nothing in the packs has the place \"" + packPath + "\"", item.GetId() );
                problem.SetVariant( variant );
                problem.SetPlace( uses[ u ].GetPlace() );
                problem.SetPath( packPath );
                m_plan->GetProblems().push_back( problem );
            }
        }

        bool ambiguous = false;
        for ( size_t u=0; u<uses.size(); ++u )
        {
            const CPackBuildPathMapEntry* target = uses[ u ].IsIgnored() || uses[ u ].GetSourcePath().IsNULLOrEmpty() ? GUCEF_NULL : pathMap.Find( uses[ u ].GetSourcePath(), ambiguous );
            if ( GUCEF_NULL == target )
                continue;
            named.insert( target->GetItemId() );
            size_t input = 0;

            // the size and the digest of a file are known once it is made
            const CORE::CDataNode* also = references[ u ].GetDeclaration() < declaration.GetReferences().size() ? &declaration.GetReferences()[ references[ u ].GetDeclaration() ].GetAlso() : GUCEF_NULL;
            CORE::CDataNode::TAttributeMap::const_iterator a;
            bool needsFile = false;
            if ( GUCEF_NULL != also )
                for ( a = also->AttributeBegin(); a != also->AttributeEnd(); ++a )
                    needsFile = needsFile || (*a).second.AsString().HasSubstr( "{size}", true ) >= 0 || (*a).second.AsString().HasSubstr( "{digest}", true ) >= 0;
            if ( needsFile && !target->GetPackPath().IsNULLOrEmpty() )
                for ( size_t o=0; o<m_plan->GetOutputs().size(); ++o )
                    for ( size_t e=0; m_plan->GetOutputs()[ o ].GetVariant() == variant && m_plan->GetOutputs()[ o ].GetPackId() == target->GetPackId() && e<m_plan->GetOutputs()[ o ].GetEntries().size(); ++e )
                        if ( m_plan->GetOutputs()[ o ].GetEntries()[ e ].GetPackPath() == target->GetPackPath() && m_plan->GetOutputs()[ o ].GetEntries()[ e ].GetStepId() != entry.GetStepId() )
                        {
                            const CORE::CString& made = m_plan->GetOutputs()[ o ].GetEntries()[ e ].GetStepId();
                            CORE::CString::StringVector::const_iterator at = std::find( step.GetInputSteps().begin() + 1, step.GetInputSteps().end(), made );
                            input = (size_t) ( at - step.GetInputSteps().begin() );
                            if ( at == step.GetInputSteps().end() )
                                step.GetInputSteps().push_back( made );
                        }
            AddMapEntry( used, *target, input );
        }
        if ( !fits )
        {
            m_blockedItems.insert( item.GetId() );
            return;
        }
        if ( GUCEF_NULL == index && rewritten.GetDataSize() == bytes.GetDataSize() && 0 == memcmp( rewritten.GetConstBufferPtr(), bytes.GetConstBufferPtr(), bytes.GetDataSize() ) )
            return;
        const CPackBuildPathMapEntry* self = pathMap.Find( sourcePath, ambiguous );
        if ( GUCEF_NULL != self )
            AddMapEntry( used, *self, 0 );
    }
    CPackProject::WriteObject( step.GetSettings(), "map", used );
    const CORE::CString id = AddStep( step, variant, GUCEF_NULL );
    m_plan->GetOutputs()[ outputIndex ].GetEntries()[ entryIndex ].SetStepId( id );
}

/*-------------------------------------------------------------------------*/

void
CPlanBuilder::AddRewrites( void )
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, const CPackProjectIndex* > indexes;
    for ( size_t x=0; x<m_project->GetIndexes().size(); ++x )
        indexes[ m_project->GetIndexes()[ x ].GetItemId() ] = &m_project->GetIndexes()[ x ];

    CORE::CString::StringSet named;
    for ( TValuesMap::const_iterator v = m_values.begin(); v != m_values.end(); ++v )
    {
        CPackBuildPathMap pathMap;
        bool isBuilt = false;
        for ( size_t o=0; o<m_plan->GetOutputs().size(); ++o )
        {
            if ( m_plan->GetOutputs()[ o ].GetVariant() != (*v).first )
                continue;
            for ( size_t e=0; e<m_plan->GetOutputs()[ o ].GetEntries().size(); ++e )
            {
                const CPackBuildPlanEntry& entry = m_plan->GetOutputs()[ o ].GetEntries()[ e ];
                const GUCEF::map< CORE::CString, const CPackProjectIndex* >::const_iterator index = indexes.find( entry.GetItemId() );
                const bool isDrawing = VectorItemType == m_items[ entry.GetItemId() ]->GetType() && "gupvgfx" == CVfsPaths::ExtensionOf( entry.GetPackPath() );
                if ( !entry.GetFile().IsNULLOrEmpty() || ( index == indexes.end() && !isDrawing ) )
                    continue;
                if ( !isBuilt )
                {
                    // sizes and digests stand in for those that the build finds
                    TPackProjectProblemVector problems;
                    pathMap.Build( *m_project, *m_plan, (*v).first, problems );
                    AddProblems( problems, (*v).first );
                    const TPackBuildPathMapEntryVector places = pathMap.GetEntries();
                    for ( size_t i=0; i<places.size(); ++i )
                        if ( !places[ i ].GetPackPath().IsNULLOrEmpty() )
                            pathMap.SetFileFacts( places[ i ].GetPackId(), places[ i ].GetPackPath(), 1, PlaceholderDigest );
                    isBuilt = true;
                }
                AddRewrite( index != indexes.end() ? (*index).second : GUCEF_NULL, o, e, pathMap, named );
            }
        }
    }
    if ( m_project->GetIndexes().empty() || !m_request->GetItems().empty() )
        return;
    CORE::CString::StringSet noted;
    for ( size_t o=0; o<m_plan->GetOutputs().size(); ++o )
    {
        for ( size_t e=0; m_isWantedOutput[ o ] && e<m_plan->GetOutputs()[ o ].GetEntries().size(); ++e )
        {
            const CORE::CString itemId = m_plan->GetOutputs()[ o ].GetEntries()[ e ].GetItemId();
            if ( named.end() == named.find( itemId ) && indexes.end() == indexes.find( itemId ) && noted.insert( itemId ).second )
                AddProblem( PACKPROBLEMSEVERITY_NOTE, CPackProjectProblem::CodeReference, "No index names the item; it may be unused", itemId );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CPlanBuilder::CheckLocked( void )
{GUCEF_TRACE;

    const CWorkflowProjector projector( *m_plan );
    const CORE::CDataNodeSerializableSettings settings;
    for ( size_t i=0; i<m_project->GetItems().size(); ++i )
    {
        const CPackProjectItem& item = m_project->GetItems()[ i ];
        if ( !IsWanted( item.GetId() ) )
            continue;
        CPackProjectWorkflow workflow;
        TPackProjectProblemVector problems;
        projector.Project( item.GetId(), item.GetWorkflow(), workflow, problems );
        CORE::CDataNode stored( "workflow", GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode present( "workflow", GUCEF_DATATYPE_OBJECT );
        item.GetWorkflow().Serialize( stored, settings );
        workflow.Serialize( present, settings );
        if ( CCanonicalJson::Hash( stored ) != CCanonicalJson::Hash( present ) )
            AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeLocked, item.GetWorkflow().GetTrunk().empty() && item.GetWorkflow().GetBranches().empty() ? "The project has no workflow for the item" : "The workflow of the item is not the one in the project", item.GetId() );
    }
}

/*-------------------------------------------------------------------------*/

void
CPlanBuilder::Prune( void )
{GUCEF_TRACE;

    TPackBuildPlanOutputVector outputs;
    CORE::CString::StringSet used;
    for ( size_t o=0; o<m_plan->GetOutputs().size(); ++o )
    {
        if ( !m_isWantedOutput[ o ] )
            continue;
        outputs.push_back( m_plan->GetOutputs()[ o ] );
        TPackBuildPlanEntryVector& entries = outputs.back().GetEntries();
        TPackBuildPlanEntryVector kept;
        for ( size_t e=0; e<entries.size(); ++e )
        {
            if ( !IsWanted( entries[ e ].GetItemId() ) )
                continue;
            kept.push_back( entries[ e ] );
            CollectNeeded( entries[ e ].GetStepId(), true, used );
        }
        entries.swap( kept );
    }
    m_plan->GetOutputs().swap( outputs );
    m_isWantedOutput.assign( m_plan->GetOutputs().size(), true );

    CORE::CString::StringSet variants;
    for ( size_t o=0; o<m_plan->GetOutputs().size(); ++o )
        variants.insert( m_plan->GetOutputs()[ o ].GetVariant() );
    TPackBuildStepVector steps;
    m_stepAt.clear();
    for ( size_t s=0; s<m_plan->GetSteps().size(); ++s )
    {
        if ( used.end() == used.find( m_plan->GetSteps()[ s ].GetId() ) )
            continue;
        m_stepAt[ m_plan->GetSteps()[ s ].GetId() ] = steps.size();
        steps.push_back( m_plan->GetSteps()[ s ] );
        CORE::CString::StringVector kept;
        for ( size_t v=0; v<steps.back().GetVariants().size(); ++v )
            if ( variants.end() != variants.find( steps.back().GetVariants()[ v ] ) )
                kept.push_back( steps.back().GetVariants()[ v ] );
        steps.back().SetVariants( kept );
    }
    m_plan->GetSteps().swap( steps );
}

/*-------------------------------------------------------------------------*/

void
CPlanBuilder::MarkNeeded( void )
{GUCEF_TRACE;

    CORE::CString::StringSet needed;
    for ( size_t o=0; o<m_plan->GetOutputs().size(); ++o )
        for ( size_t e=0; e<m_plan->GetOutputs()[ o ].GetEntries().size(); ++e )
            CollectNeeded( m_plan->GetOutputs()[ o ].GetEntries()[ e ].GetStepId(), false, needed );
    for ( size_t s=0; s<m_plan->GetSteps().size(); ++s )
    {
        CPackBuildStep& step = m_plan->GetSteps()[ s ];
        if ( needed.end() != needed.find( step.GetId() ) || PACKBUILDSTEPSTATE_EXISTS == step.GetState() )
            continue;
        step.SetState( PACKBUILDSTEPSTATE_EXISTS );
        step.SetReason( "not needed: what is made from it is there" );
    }
}

/*-------------------------------------------------------------------------*/

void
CPlanBuilder::Summarise( void )
{GUCEF_TRACE;

    CORE::CString::StringSet unfinished;
    for ( size_t o=0; o<m_plan->GetOutputs().size(); ++o )
    {
        CPackBuildPlanOutput& output = m_plan->GetOutputs()[ o ];
        output.SetKnownSize( 0 );
        output.SetUnknownSizeCount( 0 );
        for ( size_t e=0; e<output.GetEntries().size(); ++e )
        {
            CPackBuildPlanEntry& entry = output.GetEntries()[ e ];
            const CPackBuildStep& step = m_plan->GetSteps()[ m_stepAt[ entry.GetStepId() ] ];
            const CPackBuildCacheEntry& result = m_outputs[ entry.GetStepId() ];
            if ( PACKBUILDSTEPSTATE_EXISTS == step.GetState() && !result.GetVfsFolder().IsNULLOrEmpty() )
            {
                entry.SetSize( (UInt64) VFS::CVfsGlobal::Instance()->GetVfs().GetFileSize( CVfsPaths::Join( result.GetVfsFolder(), entry.GetFile().IsNULLOrEmpty() ? result.GetResult().GetMainFile() : entry.GetFile() ) ) );
                output.SetKnownSize( output.GetKnownSize() + entry.GetSize() );
            }
            else
            {
                output.SetUnknownSizeCount( output.GetUnknownSizeCount() + 1 );
                unfinished.insert( entry.GetItemId() );
            }
        }
    }

    m_plan->SetItemStates( CORE::CDataNode( "itemStates", GUCEF_DATATYPE_OBJECT ) );
    GUCEF::map< CORE::CString, TPackItemStatus > states;
    for ( size_t i=0; i<m_project->GetItems().size(); ++i )
    {
        const CPackProjectItem& item = m_project->GetItems()[ i ];
        if ( !IsWanted( item.GetId() ) )
            continue;
        TPackItemStatus status = PACKITEMSTATUS_READY;
        if ( !item.GetLink().IsLinked() )
            status = PACKITEMSTATUS_OPEN;
        else
        if ( m_changedItems.end() != m_changedItems.find( item.GetId() ) )
            status = PACKITEMSTATUS_CHANGED;
        else
        if ( m_unavailableItems.end() != m_unavailableItems.find( item.GetId() ) )
            status = PACKITEMSTATUS_UNAVAILABLE;
        else
        if ( m_blockedItems.end() != m_blockedItems.find( item.GetId() ) )
            status = PACKITEMSTATUS_BLOCKED;
        else
        if ( unfinished.end() != unfinished.find( item.GetId() ) || m_sources.end() == m_sources.find( item.GetId() ) )
            status = PACKITEMSTATUS_LINKED;
        states[ item.GetId() ] = status;
        m_plan->GetItemStates().SetAttribute( item.GetId(), CORE::CString( PackItemStatusToString( status ) ) );
    }
    for ( size_t o=0; o<m_plan->GetOutputs().size(); ++o )
        for ( size_t e=0; e<m_plan->GetOutputs()[ o ].GetEntries().size(); ++e )
            m_plan->GetOutputs()[ o ].GetEntries()[ e ].SetStatus( states[ m_plan->GetOutputs()[ o ].GetEntries()[ e ].GetItemId() ] );
}

/*-------------------------------------------------------------------------*/

bool
CPlanBuilder::Build( void )
{GUCEF_TRACE;

    *m_plan = CPackBuildPlan();
    m_plan->SetProjectRevision( m_request->GetProjectRevision() );
    m_plan->SetPlannerVersion( CPackBuildPlanner::Version );
    m_plan->GetItemStates().SetNodeType( GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == m_project || GUCEF_NULL == m_request->GetProfiles() || GUCEF_NULL == m_request->GetResolver() )
    {
        AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeUnreadable, "A plan needs a project, profiles and a resolver of sources" );
        return false;
    }
    m_project->Validate( m_plan->GetProblems() );
    for ( size_t i=0; i<m_project->GetItems().size(); ++i )
        m_items[ m_project->GetItems()[ i ].GetId() ] = &m_project->GetItems()[ i ];
    SelectItems();
    AddOutputs();
    for ( size_t i=0; i<m_project->GetItems().size(); ++i )
    {
        if ( GUCEF_NULL != m_request->GetObserver() )
        {
            if ( m_request->GetObserver()->IsCancelRequested() )
            {
                AddProblem( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeStepFailed, "The planning was cancelled" );
                return false;
            }
            m_request->GetObserver()->OnProgress( (UInt32) i, (UInt32) m_project->GetItems().size(), m_project->GetItems()[ i ].GetId() );
        }
        // without an index the items that nobody asked for change nothing
        const CPackProjectItem& item = m_project->GetItems()[ i ];
        if ( m_items[ item.GetId() ] != &item || ( !IsWanted( item.GetId() ) && m_project->GetIndexes().empty() && VectorItemType != item.GetType() ) )
            continue;
        for ( size_t o=0; o<m_plan->GetOutputs().size(); ++o )
            PlaceItem( item, o );
    }
    LeaveOutMissing();
    AddCompanions();
    CheckPaths();
    AddRewrites();
    if ( m_request->IsLocked() )
        CheckLocked();
    Prune();
    MarkNeeded();
    Summarise();
    return m_plan->CanRun();
}

}

/*-------------------------------------------------------------------------*/

CPackBuildPlanner::CPackBuildPlanner( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackBuildPlanner::~CPackBuildPlanner()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildPlanner::Plan( const CPackBuildPlanRequest& request, CPackBuildPlan& plan )
{GUCEF_TRACE;

    CPlanBuilder builder( request, plan );
    return builder.Build();
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildPlanner::ProjectWorkflow( const CPackBuildPlan& plan, const CORE::CString& itemId, const CPackProjectWorkflow& stored, CPackProjectWorkflow& workflow, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    return CWorkflowProjector( plan ).Project( itemId, stored, workflow, problems );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildPlanner::SelectFormat( const CPackProjectItem& item, const CPackProjectPlacement& placement, const CPlatformProfile& profile, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    const CORE::CString engine = ReadProfileText( profile.GetDefaults(), "engine" );
    const bool hasEngine = !engine.IsNULLOrEmpty() && engine != CPlatformProfile::EngineNone;
    CORE::CString format = placement.GetFormat();
    if ( format.IsNULLOrEmpty() || format == CPackProjectPlacement::FormatAuto )
    {
        format = CPackProjectPlacement::FormatCopy;
        CORE::CString ofProfile;
        if ( item.GetLink().IsExactFile() || item.GetLink().IsFolder() )
            return format;
        if ( "image" == item.GetType() || "texture" == item.GetType() )
        {
            ofProfile = ReadProfileText( profile.GetDefaults(), "ui" == item.GetUsage() ? "image.ui" : "image.photo" );
            if ( CPackProjectPlacement::FormatAuto == ofProfile )
            {
                // the container; which block format it holds depends on the picture
                CORE::CString::StringVector families;
                CPlatformProfileResolver::FindList( profile.GetFacts(), "gpu.textureFamilies", families );
                CORE::CVariant rate;
                const bool isNormalMap = "normalmap" == item.GetUsage();
                CPlatformProfileResolver::FindValue( profile.GetRatios(), isNormalMap ? "normal.bitsPerPixel" : "colour.bitsPerPixel", rate );
                ofProfile = ContainerOf( CPlatformProfileResolver::SelectTextureFormat( rate.AsFloat64( 4.0 ), families, true, isNormalMap ) );
                if ( ofProfile.IsNULLOrEmpty() )
                {
                    problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeProfile, "The profile \"" + profile.GetId() + "\" lists no texture format that the item can have", item.GetId() ) );
                    return CORE::CString::Empty;
                }
            }
        }
        else
        if ( "audio" == item.GetType() )
            ofProfile = ReadProfileText( profile.GetDefaults(), "audio." + GetAudioUsage( item ) + ".format" );
        else
        if ( "video" == item.GetType() )
            ofProfile = ReadProfileText( profile.GetDefaults(), "video.format" );
        else
        if ( ( "animation" == item.GetType() || "skeleton" == item.GetType() ) && IsAnimationFile( placement.GetPath() ) )
            ofProfile = CPackProjectPlacement::FormatIntermediate;
        else
        if ( "model" == item.GetType() || "material" == item.GetType() || "scene" == item.GetType() || "particle" == item.GetType() || "animation" == item.GetType() || "skeleton" == item.GetType() || "prefab" == item.GetType() )
            ofProfile = CPackProjectPlacement::FormatEngine;
        if ( !ofProfile.IsNULLOrEmpty() )
            format = ofProfile;
    }
    if ( CPackProjectPlacement::FormatEngine == format && !hasEngine )
    {
        problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeCookerMissing, "The profile \"" + profile.GetId() + "\" has no engine to cook the item for; give the place the format \"copy\" or another profile", item.GetId() ) );
        return CORE::CString::Empty;
    }
    return format;
}

/*-------------------------------------------------------------------------*/

void
CPackBuildPlanner::UpdateProject( const CPackBuildPlan& plan, CPackProject& project, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    const CWorkflowProjector projector( plan );
    for ( size_t i=0; i<project.GetItems().size(); ++i )
    {
        CPackProjectWorkflow workflow;
        projector.Project( project.GetItems()[ i ].GetId(), project.GetItems()[ i ].GetWorkflow(), workflow, problems );
        project.GetItems()[ i ].SetWorkflow( workflow );
    }
    for ( size_t t=0; t<project.GetTargets().size(); ++t )
        for ( size_t v=0; v<project.GetTargets()[ t ].GetVariants().size(); ++v )
            for ( size_t o=0; o<plan.GetOutputs().size(); ++o )
                if ( plan.GetOutputs()[ o ].GetVariant() == CPackProjectVariantSelector::MakeVariantName( project.GetTargets()[ t ].GetId(), project.GetTargets()[ t ].GetVariants()[ v ].GetId() ) )
                    project.GetTargets()[ t ].GetVariants()[ v ].SetProfileDigest( plan.GetOutputs()[ o ].GetProfileDigest() );
}

/*-------------------------------------------------------------------------*/

void
CPackBuildPlanner::MakeContext( const CPackProject& project, const CPackProjectItem* item, CIPackBuildSourceResolver* resolver, const CPackBuildStep& step, const TPackBuildStepOutputMap& outputs, CPackBuildStepContext& context )
{GUCEF_TRACE;

    context = CPackBuildStepContext();
    context.SetStep( &step );
    context.SetItem( item );
    context.SetProject( &project );
    context.SetResolver( resolver );
    if ( !step.GetVariants().empty() )
        context.SetVariant( step.GetVariants().front() );
    for ( size_t i=0; i<step.GetInputSteps().size(); ++i )
    {
        const TPackBuildStepOutputMap::const_iterator output = outputs.find( step.GetInputSteps()[ i ] );
        const CPackBuildCacheEntry input = output != outputs.end() ? (*output).second : CPackBuildCacheEntry();
        // a file that is not here yet still has a name, which tells its format
        context.GetInputPaths().push_back( input.GetVfsFolder().IsNULLOrEmpty() ? input.GetResult().GetMainFile() : CVfsPaths::Join( input.GetVfsFolder(), input.GetResult().GetMainFile() ) );
        context.GetInputFolders().push_back( input.GetVfsFolder() );
        context.GetInputResults().push_back( input.GetResult() );
    }
    context.GetInputPaths().insert( context.GetInputPaths().end(), step.GetInputFiles().begin(), step.GetInputFiles().end() );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildPlanner::FindInStore( const CPackBuildSource& source, const CPackBuildStep& step, CPackBuildCacheEntry& found, CORE::CString& reason )
{GUCEF_TRACE;

    found = CPackBuildCacheEntry();
    reason.Clear();
    if ( CPackBuildStep::OperationConvert == step.GetOperation() )
    {
        if ( GUCEF_NULL != step.GetSettings().FindChild( "rules" ) )
        {
            reason = "converted here because the item has rules of its own";
            return false;
        }
        if ( source.GetIntermediateVfsPath().IsNULLOrEmpty() || !TakesExtension( CPackProject::ReadText( step.GetSettings(), "to" ), CVfsPaths::ExtensionOf( source.GetIntermediateVfsPath() ) ) )
            return false;
        if ( source.IsIntermediateStale() )
        {
            reason = "converted again because the intermediate of the store is older than its original";
            return false;
        }
        CORE::CString::StringVector missing;
        CORE::CString fault;
        if ( !CPackBuildConvertStepExecutor::Describe( source.GetIntermediateVfsFolder(), CPackBuildConvertStepExecutor::GetSourceFolder( source ), source.GetLink().GetAssetPath(), found.GetResult(), missing, fault ) || !missing.empty() )
        {
            reason = "converted again because the intermediate of the store is not complete";
            found = CPackBuildCacheEntry();
            return false;
        }
        found.SetVfsFolder( source.GetIntermediateVfsFolder() );
    }
    else
    if ( CPackBuildStep::OperationCook == step.GetOperation() )
    {
        if ( CPackProject::ReadFlag( step.GetSettings(), "ownConversion", false ) || GUCEF_NULL != step.GetSettings().FindChild( "rules" ) )
        {
            reason = "cooked here because the item has rules of its own";
            return false;
        }
        CCookProfile profile;
        const CORE::CDataNode* document = step.GetSettings().FindChild( "profile" );
        if ( GUCEF_NULL == document || !profile.Deserialize( *document ) ||
             !CPackBuildCookStepExecutor::FindInStore( source, CPackProject::ReadText( step.GetSettings(), "engine" ), profile, CPackProject::ReadText( step.GetSettings(), "place" ), found.GetVfsFolder(), found.GetResult(), reason ) )
        {
            found = CPackBuildCacheEntry();
            return false;
        }
    }
    else
        return false;
    return DescribeFiles( found );
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildPlanner::DescribeFiles( CPackBuildCacheEntry& output )
{GUCEF_TRACE;

    output.SetFiles( CORE::CDataNode( "files", GUCEF_DATATYPE_OBJECT ) );
    output.SetSizeInBytes( 0 );
    for ( size_t f=0; f<output.GetResult().GetFiles().size(); ++f )
    {
        const CORE::CString path = CVfsPaths::Join( output.GetVfsFolder(), output.GetResult().GetFiles()[ f ] );
        const CORE::CString digest = CContentHash::HashFile( path );
        if ( digest.IsNULLOrEmpty() )
            return false;
        output.GetFiles().SetAttribute( output.GetResult().GetFiles()[ f ], digest );
        output.SetSizeInBytes( output.GetSizeInBytes() + ( VFS::CVfsGlobal::Instance()->GetVfs().GetFileSize( path ) ) );
    }
    return !output.GetResult().GetFiles().empty();
}

/*-------------------------------------------------------------------------*/

void
CPackBuildPlanner::MakePathMap( const CPackBuildStep& step, const TPackBuildStepOutputMap& outputs, CPackBuildPathMap& pathMap )
{GUCEF_TRACE;

    const CORE::CDataNode* map = step.GetSettings().FindChild( "map" );
    if ( GUCEF_NULL == map )
        return;
    for ( CORE::CDataNode::const_iterator m = map->ConstBegin(); m != map->ConstEnd(); ++m )
    {
        CPackBuildPathMapEntry entry;
        entry.SetSourcePath( (*m)->GetName() );
        entry.SetPackPath( CPackProject::ReadText( *(*m), "path" ) );
        entry.SetIsRequired( CPackProject::ReadFlag( *(*m), "required", true ) );
        entry.SetIsPrimary( true );
        const size_t input = (size_t) CPackProject::ReadNumber( *(*m), "input", 0 );
        if ( input > 0 && input < step.GetInputSteps().size() )
        {
            const TPackBuildStepOutputMap::const_iterator output = outputs.find( step.GetInputSteps()[ input ] );
            if ( output != outputs.end() && !(*output).second.GetVfsFolder().IsNULLOrEmpty() )
            {
                entry.SetSize( (UInt64) VFS::CVfsGlobal::Instance()->GetVfs().GetFileSize( CVfsPaths::Join( (*output).second.GetVfsFolder(), (*output).second.GetResult().GetMainFile() ) ) );
                entry.SetSha256( CPackProject::ReadText( (*output).second.GetFiles(), (*output).second.GetResult().GetMainFile() ) );
            }
        }
        pathMap.Add( entry );
    }
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildPlanner::MakeKey( const CPackBuildStepContext& context, const TPackBuildStepOutputMap& outputs, const CPackBuildCache* cache, CPackBuildStep& step, CORE::CString& knownDigest )
{GUCEF_TRACE;

    step.GetKey().Clear();
    knownDigest.Clear();
    const TIPackBuildStepExecutorPtr executor = CAssetConverterGlobal::Instance()->GetPackBuildStepRegistry().Find( step.GetOperation() );
    if ( executor.IsNULL() )
        return false;
    CORE::CString::StringVector digests;
    for ( size_t i=0; i<step.GetInputSteps().size(); ++i )
    {
        const TPackBuildStepOutputMap::const_iterator output = outputs.find( step.GetInputSteps()[ i ] );
        digests.push_back( output != outputs.end() ? GetDigest( (*output).second ) : CORE::CString::Empty );
    }
    for ( size_t f=0; f<step.GetInputFiles().size(); ++f )
    {
        // the name says what a file beside the input is for
        const CORE::CString digest = CContentHash::HashFile( step.GetInputFiles()[ f ] );
        digests.push_back( digest.IsNULLOrEmpty() ? digest : CContentHash::HashText( CVfsPaths::NameOf( step.GetInputFiles()[ f ] ) + "\n" + digest ) );
    }
    CORE::CDataNode versions( "plugins", GUCEF_DATATYPE_OBJECT );
    executor->GetPluginVersions( context, versions );
    if ( !CPackBuildStepKey::Make( step, executor->GetVersion(), digests, versions, step.GetKeyParts(), step.GetKey() ) )
        return false;
    CORE::CDataNode known;
    if ( CPackBuildStep::OperationConvert != step.GetOperation() || GUCEF_NULL == cache || !cache->LoadKeyParts( ConversionPrefix + step.GetKey(), known ) )
        return true;

    const CORE::CDataNode* recorded = known.FindChild( "dependencies" );
    if ( GUCEF_NULL == recorded )
        return true;
    bool isSame = true;
    CORE::CDataNode dependencies( "dependencies", GUCEF_DATATYPE_OBJECT );
    for ( CORE::CDataNode::TAttributeMap::const_iterator d = recorded->AttributeBegin(); d != recorded->AttributeEnd(); ++d )
    {
        const CORE::CString before = (*d).second.AsString();
        const CORE::CString digest = VFS::CVfsGlobal::Instance()->GetVfs().FileExists( (*d).first ) ? CContentHash::HashFile( (*d).first ) : before;
        isSame = isSame && digest == before;
        dependencies.SetAttribute( (*d).first, digest );
    }
    CPackProject::WriteObject( step.GetKeyParts(), "dependencies", dependencies );
    step.SetKey( CCanonicalJson::Hash( step.GetKeyParts() ) );
    if ( isSame )
        knownDigest = CPackProject::ReadText( known, "digest" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPackBuildPlanner::AddDependencies( const CPackBuildStepResult& result, CPackBuildStep& step )
{GUCEF_TRACE;

    const CORE::CDataNode* read = result.GetDetails().FindChild( "dependencies" );
    if ( CPackBuildStep::OperationConvert != step.GetOperation() || GUCEF_NULL == read || step.GetKey().IsNULLOrEmpty() )
        return;
    CORE::CDataNode dependencies( "dependencies", GUCEF_DATATYPE_OBJECT );
    for ( CORE::CDataNode::TAttributeMap::const_iterator d = read->AttributeBegin(); d != read->AttributeEnd(); ++d )
        dependencies.SetAttribute( (*d).first, (*d).second.AsString() );
    step.GetKeyParts().DelChild( "dependencies" );
    CPackProject::WriteObject( step.GetKeyParts(), "dependencies", dependencies );
    step.SetKey( CCanonicalJson::Hash( step.GetKeyParts() ) );
}

/*-------------------------------------------------------------------------*/

void
CPackBuildPlanner::RememberConversion( const CPackBuildStep& step, const CPackBuildCacheEntry& output, CPackBuildCache& cache )
{GUCEF_TRACE;

    if ( CPackBuildStep::OperationConvert != step.GetOperation() || step.GetKey().IsNULLOrEmpty() )
        return;
    CORE::CDataNode parts( step.GetKeyParts() );
    const CORE::CDataNode* dependencies = step.GetKeyParts().FindChild( "dependencies" );
    CORE::CDataNode known( "conversion", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL != dependencies )
        CPackProject::WriteObject( known, "dependencies", *dependencies );
    known.SetAttribute( "digest", GetDigest( output ) );
    parts.DelChild( "dependencies" );
    cache.StoreKeyParts( ConversionPrefix + CCanonicalJson::Hash( parts ), known );

    // where the source was, for when it is not there: the name of the folder is a part of the key
    const CORE::CDataNode* links = step.GetSettings().FindChild( "links" );
    if ( GUCEF_NULL == links || CPackProject::ReadText( *links, "source" ).IsNULLOrEmpty() )
        return;
    CORE::CDataNode folder( "folder", GUCEF_DATATYPE_OBJECT );
    folder.SetAttribute( "source", CPackProject::ReadText( *links, "source" ) );
    cache.StoreKeyParts( FolderPrefix + CPackProject::ReadText( *links, "owner" ), folder );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildPlanner::GetDigest( const CPackBuildCacheEntry& output )
{GUCEF_TRACE;

    const CORE::CString stated = CPackProject::ReadText( output.GetResult().GetDetails(), "digest" );
    if ( !stated.IsNULLOrEmpty() )
        return stated;
    if ( 0 == output.GetFiles().GetAttCount() )
        return CORE::CString::Empty;
    if ( 1 == output.GetFiles().GetAttCount() )
        return (*output.GetFiles().AttributeBegin()).second.AsString();
    CORE::CDataNode parts( "result", GUCEF_DATATYPE_OBJECT );
    parts.SetAttribute( "main", output.GetResult().GetMainFile() );
    CPackProject::WriteObject( parts, "files", output.GetFiles() );
    const CORE::CDataNode* dependencies = output.GetResult().GetDetails().FindChild( "dependencies" );
    if ( GUCEF_NULL != dependencies )
        CPackProject::WriteObject( parts, "dependencies", *dependencies );
    return CCanonicalJson::Hash( parts );
}

/*-------------------------------------------------------------------------*/

void
CPackBuildPlanner::MakeCompanionEntries( const CPackBuildStep& step, const CPackBuildCacheEntry& output, const CPackBuildPlanEntry& mainEntry, GUCEF::vector< CPackBuildPlanEntry >& entries )
{GUCEF_TRACE;

    entries.clear();
    const bool isCook = CPackBuildStep::OperationCook == step.GetOperation();
    const bool isFolder = CPackProject::ReadFlag( output.GetResult().GetDetails(), "folder", false );
    if ( !isCook && !isFolder && CPackBuildStep::OperationConvert != step.GetOperation() )
        return;
    CORE::CString::StringVector files;
    if ( isCook )
        CPackBuildCookStepExecutor::GetCompanions( output.GetResult(), files );
    else
        files = output.GetResult().GetFiles();
    const CORE::CString resourcePath = CPackProject::ReadFlag( output.GetResult().GetDetails(), "isResourceName", false ) ? CORE::CString::Empty : CPackProject::ReadText( step.GetSettings(), "resourcePath" );
    const CORE::CString mainFolder = CVfsPaths::FolderOf( output.GetResult().GetMainFile() );
    CORE::CString placeOfFolder;
    if ( isFolder && mainEntry.GetPackPath().Length() > output.GetResult().GetMainFile().Length() )
        placeOfFolder = mainEntry.GetPackPath().CutChars( output.GetResult().GetMainFile().Length() + 1, false );
    for ( size_t f=0; f<files.size(); ++f )
    {
        CPackBuildPlanEntry entry;
        if ( isCook )
            entry.SetPackPath( CVfsPaths::Join( resourcePath, files[ f ] ) );
        else
        if ( isFolder )
            entry.SetPackPath( CVfsPaths::Join( placeOfFolder, files[ f ] ) );
        else
        {
            CORE::CString relative = files[ f ];
            if ( files[ f ] == output.GetResult().GetMainFile() || files[ f ].EndsWith( SidecarEnding ) || ( !mainFolder.IsNULLOrEmpty() && !CVfsPaths::MakeRelative( mainFolder, files[ f ], relative ) ) )
                continue;
            entry.SetPackPath( CVfsPaths::Join( CVfsPaths::FolderOf( mainEntry.GetPackPath() ), relative ) );
        }
        if ( files[ f ] == output.GetResult().GetMainFile() && entry.GetPackPath() == mainEntry.GetPackPath() )
            continue;
        entry.SetItemId( mainEntry.GetItemId() );
        entry.SetOwnerItemId( mainEntry.GetItemId() );
        entry.SetStepId( step.GetId() );
        entry.SetFile( files[ f ] );
        entry.SetFormat( mainEntry.GetFormat() );
        entry.SetStatus( mainEntry.GetStatus() );
        entries.push_back( entry );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildPlanner::MakeStepName( const CPackProject& project, const CPackBuildStep& step )
{GUCEF_TRACE;

    return project.GetName() + "|" + step.GetId();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
