/*
 *  AssetWorkbenchLib: reads a model file into a scene of the converter, to be edited or shown without a conversion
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#include "AssetConverterLib_CAssetPluginRegistry.h"
#define ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKMANIFEST_H
#include "AssetConverterLib_CAssetPackManifest.h"
#define ASSETCONVERTERLIB_CASSETPACKMANIFEST_H
#endif /* ASSETCONVERTERLIB_CASSETPACKMANIFEST_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETNORMALISER_H
#include "AssetConverterLib_CAssetNormaliser.h"
#define ASSETCONVERTERLIB_CASSETNORMALISER_H
#endif /* ASSETCONVERTERLIB_CASSETNORMALISER_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#include "AssetConverterLib_CSceneMath.h"
#define ASSETCONVERTERLIB_CSCENEMATH_H
#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETLOADCONTROL_H
#include "AssetWorkbenchLib_CAssetLoadControl.h"
#define ASSETWORKBENCHLIB_CASSETLOADCONTROL_H
#endif /* ASSETWORKBENCHLIB_CASSETLOADCONTROL_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#define ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#endif /* ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#include "AssetWorkbenchLib_CCookedOutputResolver.h"
#define ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#endif /* ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"
#define ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H
#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSTAGEBACKEND_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKPREVIEWPOSTPROCESSOR_H
#include "AssetWorkbenchLib_CPackPreviewPostProcessor.h"
#define ASSETWORKBENCHLIB_CPACKPREVIEWPOSTPROCESSOR_H
#endif /* ASSETWORKBENCHLIB_CPACKPREVIEWPOSTPROCESSOR_H ? */

#ifndef ASSETWORKBENCHLIB_CSOURCEMODELFOLDER_H
#include "AssetWorkbenchLib_CSourceModelFolder.h"
#define ASSETWORKBENCHLIB_CSOURCEMODELFOLDER_H
#endif /* ASSETWORKBENCHLIB_CSOURCEMODELFOLDER_H ? */

#include "AssetWorkbenchLib_CSourceModelReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

using ASSETCONVERTER::CAssetScene;
using ASSETCONVERTER::CAssetSkin;
using ASSETCONVERTER::CAssetSubMesh;
using ASSETCONVERTER::CSceneMath;

/*-------------------------------------------------------------------------*/

bool
IsImportCancelled( void* context )
{GUCEF_TRACE;

    return GUCEF_NULL != context && static_cast< const CAssetLoadControl* >( context )->IsCancelled();
}

/*-------------------------------------------------------------------------*/

void
ReportImportProgress( void* context, Float32 fraction )
{GUCEF_TRACE;

    if ( GUCEF_NULL != context )
        static_cast< CAssetLoadControl* >( context )->SetProgress( fraction * 0.8f );
}

/*-------------------------------------------------------------------------*/

/** Whether the two have the same material and streams, so that one can be added to the other */
bool
CanMerge( const CAssetSubMesh& a, const CAssetSubMesh& b )
{GUCEF_TRACE;

    if ( a.m_materialIndex != b.m_materialIndex || a.HasNormals() != b.HasNormals() || a.HasTangents() != b.HasTangents() || a.m_colours.empty() != b.m_colours.empty() )
        return false;
    if ( !a.m_colours.empty() && a.m_coloursAreBaseColour != b.m_coloursAreBaseColour )
        return false;
    for ( UInt32 u=0; u<CAssetSubMesh::MaxUvSets; ++u )
        if ( a.m_uvSets[ u ].empty() != b.m_uvSets[ u ].empty() )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** The skin that moves the submeshes of the node; -1 for none */
Int32
GetSkinOfNode( const CAssetScene& scene, size_t node )
{GUCEF_TRACE;

    const Int32 skin = scene.m_nodes[ node ].skin;
    return skin >= 0 && (size_t) skin < scene.m_skins.size() && !scene.m_skins[ skin ].joints.empty() ? skin : -1;
}

/*-------------------------------------------------------------------------*/

/** What the joint of the skin does to the vertices at rest: from the space of the mesh to the scene */
MATH::TFloat32Matrix4D
GetRestMatrix( const CAssetScene& scene, const CAssetSkin& skin, size_t joint )
{GUCEF_TRACE;

    const MATH::TFloat32Matrix4D world = CSceneMath::GetWorld( scene, (Int32) skin.joints[ joint ] );
    return joint < skin.inverseBindMatrices.size() ? CSceneMath::Multiply( world, CSceneMath::ToAffine( skin.inverseBindMatrices[ joint ] ) ) : world;
}

/*-------------------------------------------------------------------------*/

/** The place of the node in the joints of the skin; -1 when it is none */
Int32
FindJoint( const CAssetSkin& skin, UInt32 node )
{GUCEF_TRACE;

    for ( size_t j=0; j<skin.joints.size(); ++j )
        if ( skin.joints[ j ] == node )
            return (Int32) j;
    return -1;
}

/*-------------------------------------------------------------------------*/

/** The joint of the skin that the node hangs from; the first joint when it hangs from none */
UInt32
FindJointAbove( const CAssetScene& scene, const CAssetSkin& skin, size_t node )
{GUCEF_TRACE;

    Int32 current = (Int32) node;
    for ( size_t depth=0; depth<=scene.m_nodes.size() && current >= 0 && (size_t) current < scene.m_nodes.size(); ++depth )
    {
        const Int32 joint = FindJoint( skin, (UInt32) current );
        if ( joint >= 0 )
            return (UInt32) joint;
        current = scene.m_nodes[ current ].parent;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

/** The submesh in the space of the mesh of the skin, with its influences as joints of that skin */
void
AppendSkinned( const CAssetScene& scene, const CAssetSubMesh& subMesh, Int32 ownSkin, Int32 skin, ASSETCONVERTER::CAssetMesh& mesh )
{GUCEF_TRACE;

    if ( ownSkin == skin )
    {
        mesh.subMeshes.push_back( subMesh );
        mesh.subMeshes.back().m_morphTargets.clear();
        return;
    }
    const CAssetSkin& own = scene.m_skins[ ownSkin ];
    const CAssetSkin& target = scene.m_skins[ skin ];
    GUCEF::vector< UInt32 > joints;
    for ( size_t j=0; j<own.joints.size(); ++j )
        joints.push_back( FindJointAbove( scene, target, own.joints[ j ] ) );
    const MATH::TFloat32Matrix4D toMesh = CSceneMath::Multiply( CSceneMath::Inverse( GetRestMatrix( scene, target, joints[ 0 ] ) ), GetRestMatrix( scene, own, 0 ) );
    mesh.subMeshes.push_back( CAssetSubMesh() );
    CAssetSubMesh& result = mesh.subMeshes.back();
    CPackPreviewPostProcessor::AppendTransformed( subMesh, toMesh, result );
    result.m_influencesPerVertex = subMesh.m_influencesPerVertex;
    result.m_weights = subMesh.m_weights;
    result.m_joints = subMesh.m_joints;
    for ( size_t i=0; i<result.m_joints.size(); ++i )
        result.m_joints[ i ] = result.m_joints[ i ] < joints.size() ? joints[ result.m_joints[ i ] ] : 0;
}

/*-------------------------------------------------------------------------*/

/** Whether the node shows its mesh in the level: a node of no group in each of them, a group with fewer levels keeps its last one */
bool
IsInLevel( const CAssetScene& scene, size_t node, size_t level )
{GUCEF_TRACE;

    bool isInGroup = false;
    for ( size_t g=0; g<scene.m_lodGroups.size(); ++g )
    {
        const ASSETCONVERTER::CAssetLodGroup::TLevelVector& levels = scene.m_lodGroups[ g ].m_levels;
        for ( size_t l=0; l<levels.size(); ++l )
        {
            if ( levels[ l ].node != node )
                continue;
            isInGroup = true;
            if ( l == level || ( l + 1 == levels.size() && level > l ) )
                return true;
        }
    }
    return !isInGroup;
}

/*-------------------------------------------------------------------------*/

/** The geometry that the nodes show in the level as one mesh, moved by the skin (-1 for none) */
void
MakeLevel( const CAssetScene& scene, size_t level, Int32 skin, ASSETCONVERTER::CAssetMesh& skinned )
{GUCEF_TRACE;

    // the geometry without a skin, in the space of the mesh, merged by material; each vertex moves with one joint
    GUCEF::vector< CAssetSubMesh > rigid;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        const Int32 meshIndex = IsInLevel( scene, n, level ) ? scene.m_nodes[ n ].mesh : -1;
        if ( meshIndex < 0 || (size_t) meshIndex >= scene.m_meshes.size() )
            continue;
        const Int32 nodeSkin = GetSkinOfNode( scene, n );
        const ASSETCONVERTER::CAssetMesh& mesh = scene.m_meshes[ meshIndex ];
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        {
            const CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
            if ( 0 == subMesh.GetVertexCount() || subMesh.m_indices.empty() )
                continue;
            if ( skin >= 0 && nodeSkin >= 0 && subMesh.IsSkinned() )
            {
                AppendSkinned( scene, subMesh, nodeSkin, skin, skinned );
                continue;
            }
            MATH::TFloat32Matrix4D place = CSceneMath::GetWorld( scene, (Int32) n );
            UInt32 joint = 0;
            if ( skin >= 0 )
            {
                joint = FindJointAbove( scene, scene.m_skins[ skin ], n );
                place = CSceneMath::Multiply( CSceneMath::Inverse( GetRestMatrix( scene, scene.m_skins[ skin ], joint ) ), place );
            }
            size_t target = 0;
            while ( target < rigid.size() && !CanMerge( rigid[ target ], subMesh ) )
                ++target;
            if ( target == rigid.size() )
                rigid.push_back( CAssetSubMesh() );
            CPackPreviewPostProcessor::AppendTransformed( subMesh, place, rigid[ target ] );
            if ( skin >= 0 )
            {
                rigid[ target ].m_influencesPerVertex = 1;
                rigid[ target ].m_joints.insert( rigid[ target ].m_joints.end(), subMesh.GetVertexCount(), joint );
                rigid[ target ].m_weights.insert( rigid[ target ].m_weights.end(), subMesh.GetVertexCount(), 1.0f );
            }
        }
    }
    skinned.subMeshes.insert( skinned.subMeshes.end(), rigid.begin(), rigid.end() );
}

/*-------------------------------------------------------------------------*/

/** The importer of the converter that reads the file; glTF by its own importer first */
ASSETCONVERTER::TAssetImporterPtr
FindImporter( const CORE::CString& contextPath, ASSETCONVERTER::CAssetPackContext& context )
{GUCEF_TRACE;

    GUCEF::vector< ASSETCONVERTER::TAssetImporterPtr > importers;
    ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry().GetImporters( importers );
    for ( size_t i=0; i<importers.size(); ++i )
        if ( "gltf" == importers[ i ]->GetName() && importers[ i ]->CanImport( contextPath, context ) )
            return importers[ i ];
    for ( size_t i=0; i<importers.size(); ++i )
        if ( importers[ i ]->CanImport( contextPath, context ) )
            return importers[ i ];
    return ASSETCONVERTER::TAssetImporterPtr();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CSourceModelReader::IsNeeded( const CIWorkbenchStageBackend& backend, const CORE::CString& vfsPath )
{GUCEF_TRACE;

    return !backend.GetCapabilities().Has( CStageCapabilities::CAPABILITY_DIRECTSOURCEIMPORT ) && "mesh" != CAssetTypeResolver::GetExtension( vfsPath ).Lowercase();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSourceModelReader::GetSourceDescription( const CORE::CString& cookTarget )
{GUCEF_TRACE;

    return "quick look: built in memory by the " + CCookedOutputResolver::GetCookTargetEngineName( cookTarget ) + " cooker; not the converted output";
}

/*-------------------------------------------------------------------------*/

bool
CSourceModelReader::FindImporterName( const CORE::CString& vfsPath, CORE::CString& importerName, CORE::CString& problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL == ASSETCONVERTER::CAssetConverterGlobal::Instance() )
    {
        problem = "The asset converter is not available";
        return false;
    }
    const CORE::CString source = ASSETCONVERTER::CVfsPaths::Normalize( vfsPath );
    const CORE::CString name = ASSETCONVERTER::CVfsPaths::NameOf( source );
    ASSETCONVERTER::CAssetPackManifest manifest;
    manifest.m_id = "importer";
    manifest.m_title = manifest.m_id;
    manifest.m_source = "/" + ASSETCONVERTER::CVfsPaths::FolderOf( source );
    manifest.m_include.push_back( name );
    ASSETCONVERTER::CAssetPackContext context;
    CORE::CString missing;
    if ( !context.Open( manifest ) || !context.AddRequestedFile( name, missing ) )
    {
        problem = "The model " + source + " cannot be read";
        return false;
    }
    ASSETCONVERTER::TAssetImporterPtr importer = FindImporter( context.ToVfsPath( name ), context );
    if ( importer.IsNULL() )
    {
        problem = "No importer of the converter reads " + name;
        return false;
    }
    importerName = importer->GetName();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSourceModelReader::Import( const CORE::CString& vfsPath, const CORE::CString& packId, CAssetLoadControl* control, CAssetScene& scene, CORE::CString& importerName, CORE::CString& problem )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetConverterGlobal* global = ASSETCONVERTER::CAssetConverterGlobal::Instance();
    if ( GUCEF_NULL == global )
    {
        problem = "The asset converter is not available";
        return false;
    }

    // the model as a pack of its own: the folder it is in, with the model as the file asked for
    const CORE::CString source = ASSETCONVERTER::CVfsPaths::Normalize( vfsPath );
    const CORE::CString name = ASSETCONVERTER::CVfsPaths::NameOf( source );
    ASSETCONVERTER::CAssetPackManifest manifest;
    manifest.m_id = packId;
    manifest.m_title = manifest.m_id;
    manifest.m_source = "/" + ASSETCONVERTER::CVfsPaths::FolderOf( source );
    manifest.m_include.push_back( name );
    // the importer writes the pictures that are inside the model file here
    const CORE::CString pictures = CSourceModelFolder::GetPictureFolder( ASSETCONVERTER::CVfsPaths::FolderOf( source ) );
    manifest.m_intermediate = pictures.IsNULLOrEmpty() ? pictures : "/" + pictures;
    ASSETCONVERTER::CAssetPackContext context;
    if ( !context.Open( manifest ) )
    {
        problem = "The folder of " + source + " cannot be read";
        return false;
    }
    CORE::CString missing;
    if ( !context.AddRequestedFile( name, missing ) )
    {
        problem = "The model " + source + " cannot be read: " + missing;
        return false;
    }
    const CORE::CString contextPath = context.ToVfsPath( name );

    ASSETCONVERTER::TAssetImporterPtr importer = FindImporter( contextPath, context );
    if ( importer.IsNULL() )
    {
        problem = "No importer of the converter reads " + name;
        return false;
    }
    importerName = importer->GetName();
    if ( !importer->IndexPack( context ) )
    {
        problem = "The " + importerName + " importer cannot index the folder of " + name;
        return false;
    }

    importer->GetDefaultSettings( scene.m_settings );
    ASSETCONVERTER::CConversionReport report;
    report.SelectAsset( name );
    report.SetCancellationCheck( &IsImportCancelled, control );
    report.SetProgressSink( &ReportImportProgress, control );
    const bool imported = importer->Import( contextPath, context, scene, report );
    report.SetCancellationCheck( GUCEF_NULL, GUCEF_NULL );
    report.SetProgressSink( GUCEF_NULL, GUCEF_NULL );
    if ( IsImportCancelled( control ) )
    {
        problem = "Cancelled";
        return false;
    }
    if ( !imported )
    {
        problem = "The " + importerName + " importer cannot read " + name;
        return false;
    }
    // the coordinates are those of the normalised scene, as the post-processors of the converter get it
    if ( !ASSETCONVERTER::CAssetNormaliser::Normalise( scene, report ) )
    {
        problem = "The model " + name + " cannot be normalised";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSourceModelReader::Read( const CORE::CString& vfsPath, const CORE::CString& cookTarget, CAssetLoadControl* control, CAssetScene& scene, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString engine = CCookedOutputResolver::GetCookTargetEngineName( cookTarget );
    ASSETCONVERTER::CAssetConverterGlobal* global = ASSETCONVERTER::CAssetConverterGlobal::Instance();
    ASSETCONVERTER::TAssetCookerPtr cooker;
    if ( GUCEF_NULL == global || !global->GetPluginRegistry().TryGetCooker( cookTarget, cooker ) )
    {
        problem = "Convert for " + engine + " to view: the " + engine + " cooker plugin is not loaded, which builds the model in memory";
        return false;
    }
    CORE::CString importerName;
    if ( !Import( vfsPath, "quicklook", control, scene, importerName, problem ) )
        return false;
    MakeOneMesh( scene );
    if ( scene.m_meshes.empty() )
    {
        problem = "The model has no geometry";
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CSourceModelReader: Read " << vfsPath << " with the " << importerName << " importer: " << (UInt32) scene.m_meshes[ 0 ].subMeshes.size()
        << " submeshes, " << scene.m_meshes[ 0 ].GetVertexCount() << " vertices, " << scene.m_meshes[ 0 ].GetTriangleCount() << " triangles" );
    return !IsImportCancelled( control );
}

/*-------------------------------------------------------------------------*/

void
CSourceModelReader::MakeOneMesh( CAssetScene& scene )
{GUCEF_TRACE;

    // the group with the most levels gives the levels of the mesh
    size_t levelGroup = 0;
    for ( size_t g=1; g<scene.m_lodGroups.size(); ++g )
        if ( scene.m_lodGroups[ g ].m_levels.size() > scene.m_lodGroups[ levelGroup ].m_levels.size() )
            levelGroup = g;
    const size_t levelCount = scene.m_lodGroups.empty() || scene.m_lodGroups[ levelGroup ].m_levels.empty() ? 1 : scene.m_lodGroups[ levelGroup ].m_levels.size();

    // the skin of the mesh is the one with the most vertices
    GUCEF::vector< UInt32 > skinVertices( scene.m_skins.size(), 0 );
    Int32 skin = -1;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        const Int32 nodeSkin = GetSkinOfNode( scene, n );
        if ( nodeSkin < 0 || !IsInLevel( scene, n, 0 ) || scene.m_nodes[ n ].mesh < 0 || (size_t) scene.m_nodes[ n ].mesh >= scene.m_meshes.size() )
            continue;
        const ASSETCONVERTER::CAssetMesh& mesh = scene.m_meshes[ scene.m_nodes[ n ].mesh ];
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
            if ( mesh.subMeshes[ s ].IsSkinned() )
                skinVertices[ nodeSkin ] += mesh.subMeshes[ s ].GetVertexCount();
        if ( skinVertices[ nodeSkin ] > 0 && ( skin < 0 || skinVertices[ nodeSkin ] > skinVertices[ skin ] ) )
            skin = nodeSkin;
    }

    GUCEF::vector< ASSETCONVERTER::CAssetMesh > levels( levelCount );
    for ( size_t l=0; l<levelCount; ++l )
        MakeLevel( scene, l, skin, levels[ l ] );

    ASSETCONVERTER::CAssetLodGroup group;
    group.m_name = scene.m_name;
    GUCEF::vector< Float32 > heights;
    for ( size_t l=0; l<levelCount && levelCount > 1; ++l )
        heights.push_back( scene.m_lodGroups[ levelGroup ].m_levels[ l ].screenRelativeHeight );
    scene.m_lodGroups.clear();
    scene.m_meshes.clear();
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        scene.m_nodes[ n ].mesh = -1;
        scene.m_nodes[ n ].lodGroup = -1;
        scene.m_nodes[ n ].morphWeights.clear();
    }
    if ( levels[ 0 ].subMeshes.empty() )
        return;
    for ( size_t l=0; l<levelCount; ++l )
    {
        if ( levels[ l ].subMeshes.empty() )
            break;      // the last levels of a group can show nothing
        levels[ l ].name = scene.m_name + ( 0 == l ? CORE::CString::Empty : "_level" + CORE::UInt32ToString( (UInt32) l ) );
        const UInt32 node = scene.AddNode( 0 == l ? CORE::CString( "Model" ) : "ModelLevel" + CORE::UInt32ToString( (UInt32) l ), -1 );
        scene.m_nodes[ node ].mesh = (Int32) scene.m_meshes.size();
        scene.m_nodes[ node ].skin = skin;
        scene.m_meshes.push_back( levels[ l ] );
        if ( l < heights.size() )
            group.AddLevel( node, heights[ l ] );
    }
    if ( group.m_levels.size() > 1 )
    {
        for ( size_t l=0; l<group.m_levels.size(); ++l )
            scene.m_nodes[ group.m_levels[ l ].node ].lodGroup = 0;
        scene.m_lodGroups.push_back( group );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
