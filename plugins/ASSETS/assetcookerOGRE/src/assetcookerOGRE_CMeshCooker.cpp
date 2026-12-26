/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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
#include <math.h>
#include <string.h>

#include "OgreMeshManager.h"
#include "OgreMaterialManager.h"
#include "OgreMeshSerializer.h"
#include "OgreSubMesh.h"
#include "OgreHardwareBufferManager.h"
#include "OgreAnimation.h"
#include "OgreAnimationTrack.h"
#include "OgreKeyFrame.h"
#include "OgrePose.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "pluginglueOGRE_CSkinningLayout.h"

#ifndef ASSETCONVERTERLIB_CBONESUBSETSPLITTER_H
#include "AssetConverterLib_CBoneSubsetSplitter.h"
#define ASSETCONVERTERLIB_CBONESUBSETSPLITTER_H
#endif /* ASSETCONVERTERLIB_CBONESUBSETSPLITTER_H ? */

#include "assetcookerOGRE_CBufferDataStream.h"
#include "assetcookerOGRE_CLodCooker.h"
#include "assetcookerOGRECOMMON_CMaterialGraphCook.h"
#include "assetcookerOGRE_CMaterialGraphChecker.h"
#include "assetcookerOGRE_COgreCookEnvironment.h"
#include "assetcookerOGRE_CVertexPacker.h"

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSIMPLIFIEDLEVELS_H
#include "assetcookerOGRECOMMON_CSimplifiedLevels.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSIMPLIFIEDLEVELS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSIMPLIFIEDLEVELS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CHIDDENFACENAMES_H
#include "assetcookerOGRECOMMON_CHiddenFaceNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CHIDDENFACENAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CHIDDENFACENAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#ifndef ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#include "AssetConverterLib_CIndexOrderOptimiser.h"
#define ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H
#endif /* ASSETCONVERTERLIB_CINDEXORDEROPTIMISER_H ? */

#ifndef ASSETCONVERTERLIB_CLEVELTEXTUREFITTER_H
#include "AssetConverterLib_CLevelTextureFitter.h"
#define ASSETCONVERTERLIB_CLEVELTEXTUREFITTER_H
#endif /* ASSETCONVERTERLIB_CLEVELTEXTUREFITTER_H ? */

#ifndef ASSETCONVERTERLIB_CWEIGHTCHANNELSAMPLER_H
#include "AssetConverterLib_CWeightChannelSampler.h"
#define ASSETCONVERTERLIB_CWEIGHTCHANNELSAMPLER_H
#endif /* ASSETCONVERTERLIB_CWEIGHTCHANNELSAMPLER_H ? */

#include "assetcookerOGRE_CMeshCooker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceName = "ogre";
static const UInt32 MaxWeights = 4;

const UInt32 CMeshCooker::BoneCountStep;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A part of one as percent with one decimal: 0.15 is "15.0" */
CORE::CString
ToPercent( Float64 part )
{
    const UInt32 tenths = (UInt32) ( 1000.0 * part + 0.5 );
    return CORE::UInt32ToString( tenths / 10 ) + "." + CORE::UInt32ToString( tenths % 10 );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMeshCooker::SSkinningPlan::SSkinningPlan( void )
    : influences( 0 )
    , sets()
    , normals( false )
    , tangents( false )
    , bones( 0 )
    , weights( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

namespace {

/** The influences of the vertices of a submesh with a weight: the most of one vertex */
UInt32
CountInfluences( const ASSETCONVERTER::CAssetSubMesh& subMesh, UInt32& worstVertex, UInt32& highestJoint )
{
    worstVertex = 0;
    highestJoint = 0;
    UInt32 most = 0;
    const UInt32 n = subMesh.m_influencesPerVertex;
    const UInt32 vertexCount = subMesh.GetVertexCount();
    for ( UInt32 v=0; v<vertexCount && n > 0; ++v )
    {
        UInt32 count = 0;
        for ( UInt32 i=0; i<n; ++i )
        {
            const size_t at = (size_t) v * n + i;
            if ( at >= subMesh.m_weights.size() || at >= subMesh.m_joints.size() || subMesh.m_weights[ at ] <= 0.0f )
                continue;
            ++count;
            if ( subMesh.m_joints[ at ] > highestJoint )
                highestJoint = subMesh.m_joints[ at ];
        }
        if ( count > most )
        {
            most = count;
            worstVertex = v;
        }
    }
    return most;
}

/** The joints that have a weight in the submesh */
UInt32
CountUsedJoints( const ASSETCONVERTER::CAssetSubMesh& subMesh )
{
    GUCEF::vector< bool > isUsed;
    UInt32 count = 0;
    const size_t entries = std::min( std::min( subMesh.m_weights.size(), subMesh.m_joints.size() ), (size_t) subMesh.GetVertexCount() * subMesh.m_influencesPerVertex );
    for ( size_t i=0; i<entries; ++i )
    {
        if ( subMesh.m_weights[ i ] <= 0.0f )
            continue;
        const size_t joint = (size_t) subMesh.m_joints[ i ];
        if ( joint >= isUsed.size() )
            isUsed.resize( joint + 1, false );
        if ( !isUsed[ joint ] )
            ++count;
        isUsed[ joint ] = true;
    }
    return count;
}

/** Whether BuildSubMesh has tangents for the submesh: given, or made for the normal map of its material */
bool
HasTangentsAfterBuild( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetSubMesh& subMesh )
{
    const UInt32 vertexCount = subMesh.GetVertexCount();
    if ( subMesh.m_tangents.size() >= (size_t) vertexCount * 4 )
        return true;
    UInt32 uvSet = 0;
    return ASSETCONVERTER::CMeshPreparation::NeedsTangents( scene, subMesh, uvSet ) && ASSETCONVERTER::CMeshPreparation::CanGenerateTangents( subMesh, uvSet );
}

/** All influences of a vertex, strongest first and normalised to a sum of one, as 'groups' groups of four joints (16 bit) and four weights (32 bit float) */
void
WriteInfluences( const ASSETCONVERTER::CAssetSubMesh& subMesh, UInt32 vertex, UInt32 groups, UInt8* destination )
{
    ASSETCONVERTER::CMeshPreparation::TSkinInfluenceVector influences;
    const Float32 total = ASSETCONVERTER::CMeshPreparation::GatherInfluences( subMesh, vertex, influences );
    for ( UInt32 g=0; g<groups; ++g )
    {
        UInt16 handles[ 4 ] = { 0, 0, 0, 0 };
        Float32 weights[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        for ( UInt32 k=0; k<4; ++k )
        {
            const size_t i = (size_t) g * 4 + k;
            if ( i < influences.size() )
            {
                handles[ k ] = (UInt16) influences[ i ].GetJoint();
                weights[ k ] = total > 0.0f ? influences[ i ].GetWeight() / total : 0.0f;
            }
        }
        memcpy( destination, handles, sizeof( handles ) );
        destination += sizeof( handles );
        memcpy( destination, weights, sizeof( weights ) );
        destination += sizeof( weights );
    }
}
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::PlanSkinning( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetMesh& merged, UInt32 skeletonBones, TSkinningPlanVector& plans, CORE::CString& problem )
{GUCEF_TRACE;

    typedef PLUGINGLUE::OGRE::CSkinningLayout TLayout;
    plans.assign( merged.subMeshes.size(), SSkinningPlan() );
    problem.Clear();
    UInt32 most = 0;
    GUCEF::vector< UInt32 > counts( merged.subMeshes.size(), 0 );
    for ( size_t s=0; s<merged.subMeshes.size(); ++s )
    {
        const ASSETCONVERTER::CAssetSubMesh& subMesh = merged.subMeshes[ s ];
        if ( !subMesh.IsSkinned() )
            continue;
        UInt32 worstVertex = 0, highestJoint = 0;
        counts[ s ] = CountInfluences( subMesh, worstVertex, highestJoint );
        if ( counts[ s ] > most )
            most = counts[ s ];
        if ( counts[ s ] > (UInt32) TLayout::MaxInfluences )
        {
            problem = "vertex " + CORE::UInt32ToString( worstVertex ) + " of submesh " + CORE::UInt32ToString( (UInt32) s ) + " has " + CORE::UInt32ToString( counts[ s ] ) +
                      " influences: the GUCEF skinning takes at most " + CORE::UInt32ToString( (UInt32) TLayout::MaxInfluences );
            return false;
        }
    }
    if ( most <= MaxWeights )
        return true;

    // the GUCEF skinning for every submesh of the mesh: Ogre skins the other submeshes by bone assignments and would not agree on a mesh
    if ( skeletonBones > (UInt32) TLayout::MaxBones )
    {
        problem = "the skeleton has " + CORE::UInt32ToString( skeletonBones ) + " bones: the skinning palette holds at most " + CORE::UInt32ToString( (UInt32) TLayout::MaxBones ) + " per skeleton";
        return false;
    }
    for ( size_t s=0; s<merged.subMeshes.size(); ++s )
    {
        const ASSETCONVERTER::CAssetSubMesh& subMesh = merged.subMeshes[ s ];
        const CORE::CString name = "submesh " + CORE::UInt32ToString( (UInt32) s );
        if ( !subMesh.IsSkinned() )
        {
            problem = name + " has no skin weights next to submeshes with more than 4 influences per vertex: Ogre and the GUCEF skinning cannot skin one mesh together";
            return false;
        }
        if ( !subMesh.m_morphTargets.empty() )
        {
            problem = name + " has morph targets and more than 4 influences per vertex in its mesh: the morph targets cannot be combined with the GUCEF skinning";
            return false;
        }
        if ( 0 != subMesh.m_hiddenBy )
        {
            problem = name + " is hidden by a hidden face set and its mesh has more than 4 influences per vertex: the hidden face materials cannot be combined with the GUCEF skinning";
            return false;
        }
        UInt32 worstVertex = 0, highestJoint = 0;
        CountInfluences( subMesh, worstVertex, highestJoint );
        if ( highestJoint >= (UInt32) TLayout::MaxBones )
        {
            problem = name + " has a weight on joint " + CORE::UInt32ToString( highestJoint ) + ": the skinning palette holds at most " + CORE::UInt32ToString( (UInt32) TLayout::MaxBones ) + " bones per skeleton";
            return false;
        }
        SSkinningPlan& plan = plans[ s ];
        plan.influences = counts[ s ] > 0 ? counts[ s ] : 1;
        CORE::CString layoutProblem;
        if ( !TLayout::ChooseExtraSets( subMesh.GetUvSetCount(), plan.influences, plan.sets, layoutProblem ) )
        {
            problem = name + " has " + CORE::UInt32ToString( subMesh.GetUvSetCount() ) + " UV set(s) and " + CORE::UInt32ToString( plan.influences ) + " influences per vertex: " + layoutProblem;
            plans.assign( merged.subMeshes.size(), SSkinningPlan() );
            return false;
        }
        plan.normals = subMesh.HasNormals();
        plan.tangents = HasTangentsAfterBuild( scene, subMesh );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMeshCooker::GetTintedMaterialName( const CORE::CString& baseMaterialName, const ASSETCONVERTER::CAssetSubMesh& subMesh )
{GUCEF_TRACE;

    return subMesh.HasBaseColourTint() ? baseMaterialName + "/vertexColour" : baseMaterialName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMeshCooker::GetSkinnedMaterialName( const CORE::CString& baseMaterialName, const SSkinningPlan& plan, UInt32 uvSets )
{GUCEF_TRACE;

    if ( 0 == plan.influences )
        return 0 == plan.bones ? baseMaterialName : baseMaterialName + "/hwskin=" + CORE::UInt32ToString( plan.bones ) + "x" + CORE::UInt32ToString( plan.weights ) + ( plan.tangents ? "t" : "" );
    return baseMaterialName + "/skinned=" + CORE::UInt32ToString( plan.influences ) + "x" + CORE::UInt32ToString( uvSets ) + ( plan.normals ? "n" : "" ) + ( plan.tangents ? "t" : "" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMeshCooker::GetSkinningScript( const SSkinningPlan& plan )
{GUCEF_TRACE;

    if ( 0 == plan.influences )
        return 0 == plan.bones ? CORE::CString::Empty : "hardware_skinning " + CORE::UInt32ToString( plan.bones ) + " " + CORE::UInt32ToString( plan.weights ) + " linear" + ( plan.tangents ? " tangents" : "" );
    return "gucef_skinning influences " + CORE::UInt32ToString( plan.influences ) + " sets \"" + PLUGINGLUE::OGRE::CSkinningLayout::ToString( plan.sets ) + "\" normals " +
           ( plan.normals ? "true" : "false" ) + " tangents " + ( plan.tangents ? "true" : "false" );
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::PrepareSubMeshes( const ASSETCONVERTER::CAssetScene& scene            ,
                               UInt32 meshIndex                                    ,
                               UInt32 skeletonBones                                ,
                               const ASSETCONVERTER::CCookProfile& profile         ,
                               ASSETCONVERTER::CAssetMesh& prepared                ,
                               TSkinningPlanVector& plans                          ,
                               ASSETCONVERTER::CConversionReport* report           )
{GUCEF_TRACE;

    prepared = ASSETCONVERTER::CAssetMesh();
    plans.clear();
    if ( meshIndex >= scene.m_meshes.size() )
        return false;
    const CORE::CString& name = scene.m_meshes[ meshIndex ].name;
    const UInt32 mergedAway = ASSETCONVERTER::CMeshPreparation::MergeSubMeshesByMaterial( scene.m_meshes[ meshIndex ], prepared );
    if ( mergedAway > 0 && GUCEF_NULL != report )
        report->AddInfo( SourceName, name, CORE::UInt32ToString( mergedAway ) + " submesh(es) merged into others of the same material" );
    plans.assign( prepared.subMeshes.size(), SSkinningPlan() );
    if ( 0 == skeletonBones )
        return true;

    // the influences that the profile does not keep are removed first: a mesh with more than 4 left takes the GUCEF skinning
    ASSETCONVERTER::CInfluenceReduction reduction;
    UInt32 keptInfluences = std::max( profile.m_maxInfluences, (UInt32) 1 );
    if ( keptInfluences < (UInt32) PLUGINGLUE::OGRE::CSkinningLayout::MaxInfluences )
        for ( size_t s=0; s<prepared.subMeshes.size(); ++s )
            ASSETCONVERTER::CMeshPreparation::ReduceInfluences( prepared.subMeshes[ s ], keptInfluences, reduction );

    CORE::CString problem;
    if ( !PlanSkinning( scene, prepared, skeletonBones, plans, problem ) )
    {
        if ( GUCEF_NULL != report )
            report->AddError( SourceName, name, "the skinning is refused: " + problem );
        return false;
    }
    UInt32 gucefInfluences = 0;
    for ( size_t s=0; s<plans.size(); ++s )
        gucefInfluences = std::max( gucefInfluences, plans[ s ].influences );
    if ( gucefInfluences > 0 )
    {
        if ( GUCEF_NULL != report )
            report->AddInfo( SourceName, name, "skinned with " + CORE::UInt32ToString( gucefInfluences ) + " influences per vertex by the GUCEF skinning of pluginglueOGRE, as global bone handles (the skeleton has " +
                             CORE::UInt32ToString( skeletonBones ) + " bones); the materials of its submeshes are '/skinned=' variants with a gucef_skinning line" );
    }
    else
    {
        // the influences are compacted to what Ogre keeps first: the bones that count are those that remain. Then a submesh that
        // uses more bones than the profile allows is split by bone subsets
        keptInfluences = std::min( keptInfluences, MaxWeights );
        for ( size_t s=0; s<prepared.subMeshes.size(); ++s )
            ASSETCONVERTER::CMeshPreparation::ReduceInfluences( prepared.subMeshes[ s ], keptInfluences, reduction );
        const UInt32 maxBones = std::min( std::max( profile.m_maxBonesPerSubMesh, (UInt32) 1 ), (UInt32) ASSETCONVERTER::CCookProfile::MaxBonesPerSubMesh );
        ASSETCONVERTER::CAssetMesh split;
        UInt32 extraSubMeshes = 0;
        const UInt32 splitCount = ASSETCONVERTER::CBoneSubsetSplitter::Split( prepared, maxBones, split, extraSubMeshes );
        if ( splitCount > 0 )
        {
            prepared = split;
            if ( GUCEF_NULL != report )
                report->AddInfo( SourceName, name, CORE::UInt32ToString( splitCount ) + " submesh(es) use more than " + CORE::UInt32ToString( maxBones ) +
                                 " bones: split by bone subsets into " + CORE::UInt32ToString( extraSubMeshes + splitCount ) + " submeshes (the skeleton has " +
                                 CORE::UInt32ToString( skeletonBones ) + " bones)" );
        }
        plans.assign( prepared.subMeshes.size(), SSkinningPlan() );
        for ( size_t s=0; s<prepared.subMeshes.size() && profile.m_hardwareSkinning; ++s )
        {
            const ASSETCONVERTER::CAssetSubMesh& subMesh = prepared.subMeshes[ s ];
            const UInt32 usedBones = CountUsedJoints( subMesh );
            if ( 0 == usedBones )
                continue;
            UInt32 worstVertex = 0, highestJoint = 0;
            const bool hasGraph = subMesh.m_materialIndex >= 0 && (size_t) subMesh.m_materialIndex < scene.m_materials.size() &&
                                  ( OGRECOMMON::CMaterialGraphCook::HasGraph( scene.m_materials[ (size_t) subMesh.m_materialIndex ] ) ||
                                    CMaterialGraphChecker().NeedsTemplate( scene.m_materials[ (size_t) subMesh.m_materialIndex ] ) );
            plans[ s ].bones = std::max( std::min( ( usedBones + BoneCountStep - 1 ) / BoneCountStep * BoneCountStep, maxBones ), usedBones );
            plans[ s ].weights = CountInfluences( subMesh, worstVertex, highestJoint );
            plans[ s ].tangents = hasGraph && HasTangentsAfterBuild( scene, subMesh );
        }
    }
    if ( reduction.GetReducedVertices() > 0 && GUCEF_NULL != report )
        report->AddApproximation( SourceName, name, CORE::UInt32ToString( reduction.GetReducedVertices() ) + " vertices had up to " + CORE::UInt32ToString( reduction.GetMostInfluences() ) +
                                  " influences; reduced to the strongest " + CORE::UInt32ToString( keptInfluences ) + " and renormalised (the dropped influences had " +
                                  ToPercent( reduction.GetMeanLostWeight() ) + " percent of the weight of such a vertex on average, " +
                                  ToPercent( reduction.GetMaxLostWeight() ) + " percent at most)" );
    return true;
}

/*-------------------------------------------------------------------------*/

CMeshCooker::CMeshCooker( const ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
    : m_scene( scene )
    , m_report( report )
    , m_mesh()
    , m_bufferManager( GUCEF_NULL )
    , m_madeMaterials()
    , m_name()
    , m_profile()
    , m_keepsOrder()
    , m_built()
    , m_builtPlans()
    , m_isSkinned( false )
{GUCEF_TRACE;

    m_profile.m_hardwareSkinning = false;
    m_profile.m_maxBonesPerSubMesh = ASSETCONVERTER::CCookProfile::MaxBonesPerSubMesh;
    m_profile.m_maxInfluences = ASSETCONVERTER::CCookProfile::MaxInfluences;
    m_profile.m_optimiseIndices = false;
    m_profile.m_packVertices = false;
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::SetProfile( const ASSETCONVERTER::CCookProfile& profile )
{GUCEF_TRACE;

    m_profile = profile;
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::SetBufferManager( Ogre::HardwareBufferManagerBase* bufferManager )
{GUCEF_TRACE;

    m_bufferManager = bufferManager;
}

/*-------------------------------------------------------------------------*/

CMeshCooker::~CMeshCooker()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::Finish( void )
{GUCEF_TRACE;

    if ( !m_mesh )
        return;
    if ( m_profile.m_optimiseIndices && !m_mesh->hasManualLodLevel() )
    {
        for ( size_t s=0; s<m_keepsOrder.size() && s<m_mesh->getNumSubMeshes(); ++s )
            if ( !m_keepsOrder[ s ] )
                CLodCooker::OrderLevels( *m_mesh, (UInt32) s );
    }
    if ( m_profile.m_packVertices )
    {
        size_t before = 0, after = 0;
        CVertexPacker::Pack( *m_mesh, before, after );
        if ( after < before )
            m_report.AddInfo( SourceName, m_name, "vertices packed from " + CORE::UInt32ToString( (UInt32) before ) + " to " + CORE::UInt32ToString( (UInt32) after ) + " bytes" );
    }
}

/*-------------------------------------------------------------------------*/

Ogre::MeshPtr&
CMeshCooker::GetMesh( void )
{GUCEF_TRACE;

    return m_mesh;
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::Destroy( void )
{GUCEF_TRACE;

    m_keepsOrder.clear();
    m_built = ASSETCONVERTER::CAssetMesh();
    m_builtPlans.clear();
    m_isSkinned = false;
    if ( m_mesh && GUCEF_NULL != Ogre::MeshManager::getSingletonPtr() )
        Ogre::MeshManager::getSingleton().remove( m_mesh );
    m_mesh.reset();
    if ( GUCEF_NULL != Ogre::MaterialManager::getSingletonPtr() )
        for ( size_t i=0; i<m_madeMaterials.size(); ++i )
            Ogre::MaterialManager::getSingleton().remove( m_madeMaterials[ i ] );
    m_madeMaterials.clear();
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::GetMadeMaterials( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_madeMaterials.size(); ++i )
        if ( m_madeMaterials[ i ] )
            names.push_back( m_madeMaterials[ i ]->getName() );
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::Keep( void )
{GUCEF_TRACE;

    m_mesh.reset();
    m_madeMaterials.clear();
    m_built = ASSETCONVERTER::CAssetMesh();
    m_builtPlans.clear();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMeshCooker::GetHiddenFaceMaterialName( const CORE::CString& baseMaterialName, const ASSETCONVERTER::CAssetScene& scene, UInt32 hiddenBy )
{GUCEF_TRACE;

    return OGRECOMMON::CHiddenFaceNames::MaterialNameOf( baseMaterialName, scene, hiddenBy );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMeshCooker::GetHiddenFaceSubMeshName( const ASSETCONVERTER::CAssetScene& scene, UInt32 hiddenBy, UInt32 index )
{GUCEF_TRACE;

    return OGRECOMMON::CHiddenFaceNames::SubMeshNameOf( scene, hiddenBy, index );
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::UseMaterial( Ogre::SubMesh* subMesh, const CORE::CString& materialName )
{GUCEF_TRACE;

    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    const Ogre::String name = materialName.STL_String();
    Ogre::MaterialPtr material = materials.getByName( name, COgreCookEnvironment::ResourceGroupName.STL_String() );
    if ( !material )
    {
        material = materials.create( name, COgreCookEnvironment::ResourceGroupName.STL_String() );
        m_madeMaterials.push_back( material );
    }
    subMesh->setMaterial( material );
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::PrepareTangents( ASSETCONVERTER::CAssetSubMesh& subMesh, UInt32 index, bool canRenumber )
{GUCEF_TRACE;

    // a submesh without whole triangles is left out by BuildSubMesh, which says so
    const UInt32 vertexCount = subMesh.GetVertexCount();
    if ( 0 == vertexCount || subMesh.m_indices.empty() || 0 != subMesh.m_indices.size() % 3 || *std::max_element( subMesh.m_indices.begin(), subMesh.m_indices.end() ) >= vertexCount )
        return;
    UInt32 tangentUvSet = 0;
    if ( !ASSETCONVERTER::CMeshPreparation::NeedsTangents( m_scene, subMesh, tangentUvSet ) )
        return;
    // equal vertices share the tangent of all their triangles
    if ( canRenumber && m_profile.m_optimiseIndices )
        ASSETCONVERTER::CIndexOrderOptimiser::WeldVertices( subMesh, (Int32) tangentUvSet );
    UInt32 addedVertices = 0;
    if ( ASSETCONVERTER::CMeshPreparation::GenerateTangents( subMesh, tangentUvSet, canRenumber, &addedVertices ) )
        m_report.AddInfo( SourceName, m_name, "tangents of submesh " + CORE::UInt32ToString( index ) + " generated for the normal map by the rules of MikkTSpace; " + CORE::UInt32ToString( addedVertices ) + " vertices are added where their tangents differ" );
    else
        m_report.AddWarning( SourceName, m_name, "submesh " + CORE::UInt32ToString( index ) + " has a normal map but no normals or UVs to make tangents from" );
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::BuildSubMesh( const ASSETCONVERTER::CAssetSubMesh& source, UInt32 index, const CORE::CString& materialName, bool skinned, const SSkinningPlan& plan, Ogre::AxisAlignedBox& bounds )
{GUCEF_TRACE;

    const UInt32 vertexCount = source.GetVertexCount();
    if ( 0 == vertexCount || source.m_indices.empty() || 0 != source.m_indices.size() % 3 )
    {
        m_report.AddSkipped( SourceName, m_name, "submesh " + CORE::UInt32ToString( index ) + " has no triangles" );
        return false;
    }
    for ( size_t i=0; i<source.m_indices.size(); ++i )
    {
        if ( source.m_indices[ i ] >= vertexCount )
        {
            m_report.AddError( SourceName, m_name, "submesh " + CORE::UInt32ToString( index ) + " has an index beyond its vertices" );
            return false;
        }
    }

    Ogre::SubMesh* subMesh = m_mesh->createSubMesh();
    subMesh->useSharedVertices = false;
    subMesh->operationType = Ogre::RenderOperation::OT_TRIANGLE_LIST;
    UseMaterial( subMesh, materialName );

    if ( !BuildVertices( source, index, skinned, plan, *subMesh, bounds ) )
        return false;

    // the indices
    const bool wide = vertexCount > 65535;
    Ogre::IndexData* indexData = subMesh->indexData;
    indexData->indexStart = 0;
    indexData->indexCount = source.m_indices.size();
    indexData->indexBuffer = m_mesh->getHardwareBufferManager()->createIndexBuffer( wide ? Ogre::HardwareIndexBuffer::IT_32BIT : Ogre::HardwareIndexBuffer::IT_16BIT, source.m_indices.size(), Ogre::HBU_GPU_ONLY, true );
    if ( wide )
    {
        indexData->indexBuffer->writeData( 0, source.m_indices.size() * sizeof( UInt32 ), &source.m_indices[ 0 ], true );
    }
    else
    {
        GUCEF::vector< UInt16 > narrow( source.m_indices.begin(), source.m_indices.end() );
        indexData->indexBuffer->writeData( 0, narrow.size() * sizeof( UInt16 ), &narrow[ 0 ], true );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::BuildVertices( const ASSETCONVERTER::CAssetSubMesh& source, UInt32 index, bool skinned, const SSkinningPlan& plan, Ogre::SubMesh& subMesh, Ogre::AxisAlignedBox& bounds )
{GUCEF_TRACE;

    const UInt32 vertexCount = source.GetVertexCount();

    // the vertex streams, interleaved in one buffer, then laid out as Ogre wants them for the animation of the mesh
    Ogre::HardwareBufferManagerBase& buffers = *m_mesh->getHardwareBufferManager();
    Ogre::VertexData* data = OGRE_NEW Ogre::VertexData( &buffers );
    subMesh.vertexData = data;
    data->vertexCount = vertexCount;
    Ogre::VertexDeclaration* declaration = data->vertexDeclaration;
    size_t offset = 0;
    declaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
    offset += Ogre::VertexElement::getTypeSize( Ogre::VET_FLOAT3 );
    const bool normals = source.HasNormals();
    if ( normals )
    {
        declaration->addElement( 0, offset, Ogre::VET_FLOAT3, Ogre::VES_NORMAL );
        offset += Ogre::VertexElement::getTypeSize( Ogre::VET_FLOAT3 );
    }
    const bool tangents = source.m_tangents.size() >= (size_t) vertexCount * 4;
    if ( tangents )
    {
        declaration->addElement( 0, offset, Ogre::VET_FLOAT4, Ogre::VES_TANGENT );
        offset += Ogre::VertexElement::getTypeSize( Ogre::VET_FLOAT4 );
    }
    const UInt32 colourComponents = source.m_colours.empty() ? 0 : (UInt32) ( source.m_colours.size() / vertexCount );
    const bool colours = colourComponents >= 3;
    if ( colours )
    {
        declaration->addElement( 0, offset, Ogre::VET_UBYTE4_NORM, Ogre::VES_DIFFUSE );
        offset += Ogre::VertexElement::getTypeSize( Ogre::VET_UBYTE4_NORM );
    }
    // the masks of the vertices (data of the materials of the source, not colours) as the second colour of Ogre: nothing reads it
    // unless a pass asks for it, so the masks do not tint the model
    const bool masks = source.m_masks.size() == (size_t) vertexCount * 4;
    if ( masks )
    {
        declaration->addElement( 0, offset, Ogre::VET_UBYTE4_NORM, Ogre::VES_SPECULAR );
        offset += Ogre::VertexElement::getTypeSize( Ogre::VET_UBYTE4_NORM );
    }
    const UInt32 uvSets = source.GetUvSetCount();
    for ( UInt32 u=0; u<uvSets; ++u )
    {
        declaration->addElement( 0, offset, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES, (unsigned short) u );
        offset += Ogre::VertexElement::getTypeSize( Ogre::VET_FLOAT2 );
    }
    // the GUCEF skinning: the first group of four influences in the blend elements, the groups after it in texture coordinate sets
    const UInt32 groups = plan.influences > 0 ? PLUGINGLUE::OGRE::CSkinningLayout::GetGroupCount( plan.influences ) : 0;
    if ( groups > 0 )
    {
        if ( plan.normals != normals || plan.tangents != tangents )
        {
            // the material of the submesh tells the shader which streams to skin: it must agree with the streams
            m_report.AddError( SourceName, m_name, "submesh " + CORE::UInt32ToString( index ) + ": the streams for the GUCEF skinning (normals " + CORE::UInt32ToString( normals ? 1 : 0 ) + ", tangents " +
                               CORE::UInt32ToString( tangents ? 1 : 0 ) + ") differ from its plan" );
            return false;
        }
        declaration->addElement( 0, offset, Ogre::VET_USHORT4, Ogre::VES_BLEND_INDICES );
        offset += Ogre::VertexElement::getTypeSize( Ogre::VET_USHORT4 );
        declaration->addElement( 0, offset, Ogre::VET_FLOAT4, Ogre::VES_BLEND_WEIGHTS );
        offset += Ogre::VertexElement::getTypeSize( Ogre::VET_FLOAT4 );
        for ( UInt32 g=1; g<groups; ++g )
        {
            declaration->addElement( 0, offset, Ogre::VET_USHORT4, Ogre::VES_TEXTURE_COORDINATES, (unsigned short) plan.sets[ 2 * ( g - 1 ) ] );
            offset += Ogre::VertexElement::getTypeSize( Ogre::VET_USHORT4 );
            declaration->addElement( 0, offset, Ogre::VET_FLOAT4, Ogre::VES_TEXTURE_COORDINATES, (unsigned short) plan.sets[ 2 * ( g - 1 ) + 1 ] );
            offset += Ogre::VertexElement::getTypeSize( Ogre::VET_FLOAT4 );
        }
    }
    const size_t vertexSize = offset;

    GUCEF::vector< UInt8 > bytes( vertexSize * vertexCount, 0 );
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        UInt8* vertex = &bytes[ (size_t) v * vertexSize ];
        Float32* f = reinterpret_cast< Float32* >( vertex );
        size_t at = 0;
        f[ at++ ] = source.m_positions[ v*3 ]; f[ at++ ] = source.m_positions[ v*3+1 ]; f[ at++ ] = source.m_positions[ v*3+2 ];
        bounds.merge( Ogre::Vector3( source.m_positions[ v*3 ], source.m_positions[ v*3+1 ], source.m_positions[ v*3+2 ] ) );
        if ( normals )
        {
            f[ at++ ] = source.m_normals[ v*3 ]; f[ at++ ] = source.m_normals[ v*3+1 ]; f[ at++ ] = source.m_normals[ v*3+2 ];
        }
        if ( tangents )
        {
            for ( UInt32 c=0; c<4; ++c )
                f[ at++ ] = source.m_tangents[ v*4+c ];
        }
        if ( colours )
        {
            UInt8* colour = reinterpret_cast< UInt8* >( f + at );
            for ( UInt32 c=0; c<4; ++c )
            {
                Float32 value = c < colourComponents ? source.m_colours[ (size_t) v * colourComponents + c ] : 1.0f;
                value = value < 0.0f ? 0.0f : ( value > 1.0f ? 1.0f : value );
                colour[ c ] = (UInt8) ( value * 255.0f + 0.5f );
            }
            ++at;
        }
        if ( masks )
        {
            UInt8* mask = reinterpret_cast< UInt8* >( f + at );
            for ( UInt32 c=0; c<4; ++c )
            {
                Float32 value = source.m_masks[ (size_t) v * 4 + c ];
                value = value < 0.0f ? 0.0f : ( value > 1.0f ? 1.0f : value );
                mask[ c ] = (UInt8) ( value * 255.0f + 0.5f );
            }
            ++at;
        }
        for ( UInt32 u=0; u<uvSets; ++u )
        {
            f[ at++ ] = source.m_uvSets[ u ][ v*2 ];
            f[ at++ ] = source.m_uvSets[ u ][ v*2+1 ];
        }
        if ( groups > 0 )
            WriteInfluences( source, v, groups, vertex + at * sizeof( Float32 ) );
    }
    Ogre::HardwareVertexBufferSharedPtr vertexBuffer = buffers.createVertexBuffer( vertexSize, vertexCount, Ogre::HBU_GPU_ONLY, true );
    vertexBuffer->writeData( 0, bytes.size(), &bytes[ 0 ], true );
    data->vertexBufferBinding->setBinding( 0, vertexBuffer );

    bool hasPoseNormals = false;
    for ( size_t t=0; t<source.m_morphTargets.size(); ++t )
        hasPoseNormals = hasPoseNormals || source.m_morphTargets[ t ].normalDeltas.size() >= (size_t) vertexCount * 3;
    if ( groups == 0 )
    {
        // Ogre makes the organised declaration in its global manager; the vertex data destroys its declaration in the manager of the mesh
        Ogre::VertexDeclaration* automatic = declaration->getAutoOrganisedDeclaration( skinned, !source.m_morphTargets.empty(), hasPoseNormals && normals );
        Ogre::VertexDeclaration* organised = automatic->clone( &buffers );
        Ogre::HardwareBufferManager::getSingleton().destroyVertexDeclaration( automatic );
        data->reorganiseBuffers( organised, &buffers );
    }

    // the weights: the strongest four, renormalised
    if ( skinned && 0 == groups && source.IsSkinned() && source.m_influencesPerVertex > 0 )
    {
        ASSETCONVERTER::CMeshPreparation::TSkinInfluenceVector influences;
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            ASSETCONVERTER::CMeshPreparation::GatherInfluences( source, v, influences );
            if ( influences.size() > MaxWeights )
                influences.resize( MaxWeights );    // the submesh is reduced before it gets here, this keeps the limit whatever comes in
            Float32 total = 0.0f;
            for ( size_t i=0; i<influences.size(); ++i )
                total += influences[ i ].GetWeight();
            for ( size_t i=0; i<influences.size(); ++i )
            {
                Ogre::VertexBoneAssignment assignment;
                assignment.vertexIndex = v;
                assignment.boneIndex = (unsigned short) influences[ i ].GetJoint();
                assignment.weight = total > 0.0f ? influences[ i ].GetWeight() / total : 0.0f;
                subMesh.addBoneAssignment( assignment );
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::AddPoseVertices( Ogre::Pose& pose, const ASSETCONVERTER::CAssetSubMesh& subMesh, const ASSETCONVERTER::CAssetMorphTarget& target, UInt32 firstVertex, Ogre::AxisAlignedBox& bounds )
{GUCEF_TRACE;

    const UInt32 vertexCount = subMesh.GetVertexCount();
    const bool withNormals = target.normalDeltas.size() >= (size_t) vertexCount * 3 && subMesh.HasNormals();
    for ( UInt32 v=firstVertex; v<vertexCount; ++v )
    {
        Ogre::Vector3f offset( 0, 0, 0 );
        if ( target.positionDeltas.size() >= (size_t) ( v + 1 ) * 3 )
            offset = Ogre::Vector3f( target.positionDeltas[ v*3 ], target.positionDeltas[ v*3+1 ], target.positionDeltas[ v*3+2 ] );
        if ( withNormals )
        {
            // Ogre takes the normal of the moved vertex, not a difference: it blends the normals of the poses with the normal of
            // the mesh. A vertex that the target leaves alone is not in the pose, its normal would weigh in with other targets
            const Ogre::Vector3f change( target.normalDeltas[ v*3 ], target.normalDeltas[ v*3+1 ], target.normalDeltas[ v*3+2 ] );
            if ( offset != Ogre::Vector3f( 0, 0, 0 ) || change != Ogre::Vector3f( 0, 0, 0 ) )
            {
                const Ogre::Vector3f rest( subMesh.m_normals[ v*3 ], subMesh.m_normals[ v*3+1 ], subMesh.m_normals[ v*3+2 ] );
                const Ogre::Vector3f moved = rest + change;
                pose.addVertex( v, offset, moved.squaredLength() > 1e-12f ? moved.normalisedCopy() : rest );
            }
        }
        else
        if ( offset != Ogre::Vector3f( 0, 0, 0 ) )
        {
            pose.addVertex( v, offset );
        }
        if ( offset != Ogre::Vector3f( 0, 0, 0 ) )
            bounds.merge( Ogre::Vector3( subMesh.m_positions[ v*3 ] + offset.x, subMesh.m_positions[ v*3+1 ] + offset.y, subMesh.m_positions[ v*3+2 ] + offset.z ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::BuildPoses( const ASSETCONVERTER::CAssetMesh& mesh, const TUInt32Vector& animatedNodes, bool restWeightsUnbaked )
{GUCEF_TRACE;

    // a pose per target and submesh; the index of each in the mesh
    GUCEF::vector< GUCEF::vector< Int32 > > poseIndex( mesh.subMeshes.size() );
    UInt32 targetCount = 0;
    bool tangentDeltas = false;
    Ogre::AxisAlignedBox bounds = m_mesh->getBounds();
    for ( size_t s=0; s<mesh.subMeshes.size() && s<m_mesh->getNumSubMeshes(); ++s )
    {
        const ASSETCONVERTER::CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        if ( subMesh.m_morphTargets.size() > targetCount )
            targetCount = (UInt32) subMesh.m_morphTargets.size();
        for ( size_t t=0; t<subMesh.m_morphTargets.size(); ++t )
        {
            const ASSETCONVERTER::CAssetMorphTarget& target = subMesh.m_morphTargets[ t ];
            tangentDeltas = tangentDeltas || !target.tangentDeltas.empty();
            const CORE::CString name = target.name.IsNULLOrEmpty() ? "target" + CORE::UInt32ToString( (UInt32) t ) : target.name;
            Ogre::Pose* pose = m_mesh->createPose( (unsigned short) ( s + 1 ), name.STL_String() );
            poseIndex[ s ].push_back( (Int32) m_mesh->getPoseCount() - 1 );
            AddPoseVertices( *pose, subMesh, target, 0, bounds );
        }
    }
    if ( 0 == targetCount )
        return;
    m_mesh->_setBounds( bounds, false );
    m_mesh->_setBoundingSphereRadius( std::max( bounds.getMaximum().length(), bounds.getMinimum().length() ) );
    if ( restWeightsUnbaked )
        m_report.AddApproximation( SourceName, m_name, "morph targets with a default weight other than 0: Ogre poses have no base weight, the mesh rests at weight 0" );
    if ( tangentDeltas )
        m_report.AddApproximation( SourceName, m_name, "tangent deltas of morph targets are not carried: Ogre poses have positions and normals" );

    // the clips that animate the weights of a node of the mesh
    CORE::CString::StringSet names;
    for ( size_t a=0; a<m_scene.m_animations.size(); ++a )
    {
        const ASSETCONVERTER::CAssetAnimation& clip = m_scene.m_animations[ a ];
        const ASSETCONVERTER::CAssetAnimationChannel* weights = ASSETCONVERTER::CMeshPreparation::FindWeightsChannel( clip, animatedNodes );
        if ( GUCEF_NULL == weights )
            continue;

        Float32 length = clip.GetDuration();
        if ( length < 0.0f )
            length = 0.0f;
        const CORE::CString name = OGRECOMMON::COutputNames::MakeUnique( clip.name.IsNULLOrEmpty() ? "clip" + CORE::UInt32ToString( (UInt32) a ) : clip.name, CORE::CString::Empty, names );

        // the mesh is driven by one channel: another user of the mesh with weights that play differently cannot be followed
        if ( ASSETCONVERTER::CMeshPreparation::HasDifferentWeightsChannel( clip, animatedNodes, *weights ) )
            m_report.AddApproximation( SourceName, clip.name, "the mesh is shared by nodes with different weight animations: the first is used" );

        Ogre::Animation* animation = m_mesh->createAnimation( name.STL_String(), length );
        animation->setInterpolationMode( Ogre::Animation::IM_LINEAR );
        const ASSETCONVERTER::CWeightChannelSampler sampler( *weights, targetCount );
        ASSETCONVERTER::CWeightChannelSampler::TFloatVector playbackTimes;
        sampler.GetPlaybackTimes( playbackTimes );
        GUCEF::vector< Float32 > values( targetCount, 0.0f );
        for ( size_t s=0; s<poseIndex.size(); ++s )
        {
            if ( poseIndex[ s ].empty() )
                continue;
            Ogre::VertexAnimationTrack* track = animation->createVertexTrack( (unsigned short) ( s + 1 ), Ogre::VAT_POSE );
            for ( size_t k=0; k<playbackTimes.size(); ++k )
            {
                sampler.Sample( playbackTimes[ k ], &values[ 0 ] );
                const Float32 time = playbackTimes[ k ] < 0.0f ? 0.0f : ( playbackTimes[ k ] > length ? length : playbackTimes[ k ] );
                Ogre::VertexPoseKeyFrame* key = track->createVertexPoseKeyFrame( time );
                for ( size_t t=0; t<poseIndex[ s ].size(); ++t )
                    key->addPoseReference( (unsigned short) poseIndex[ s ][ t ], values[ t ] );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::Build( UInt32 meshIndex                                ,
                    const CORE::CString& resourceName               ,
                    const CORE::CString::StringVector& materialNames,
                    const CORE::CString& defaultMaterialName        ,
                    Int32 skinIndex                                 ,
                    const Ogre::SkeletonPtr& skeleton               ,
                    const TUInt32Vector& animatedNodes              )
{GUCEF_TRACE;

    Destroy();
    if ( meshIndex >= m_scene.m_meshes.size() )
        return false;
    m_name = m_scene.m_meshes[ meshIndex ].name;

    ASSETCONVERTER::CAssetMesh mesh;
    TSkinningPlanVector plans;
    const bool skinned = skinIndex >= 0 && (bool) skeleton;
    if ( !PrepareSubMeshes( m_scene, meshIndex, skinned ? (UInt32) skeleton->getNumBones() : 0, m_profile, mesh, plans, &m_report ) )
        return false;
    const ASSETCONVERTER::CMeshPreparation::TRestWeights restWeights = ASSETCONVERTER::CMeshPreparation::BakeRestWeights( m_scene, animatedNodes, mesh );
    if ( ASSETCONVERTER::CMeshPreparation::RESTWEIGHTS_BAKED == restWeights )
        m_report.AddInfo( SourceName, m_name, "default weights baked into the rest shape" );
    const bool canRenumber = ASSETCONVERTER::CIndexOrderOptimiser::CanRenumber( m_scene, meshIndex );
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        PrepareTangents( mesh.subMeshes[ s ], (UInt32) s, canRenumber );
    if ( m_profile.m_optimiseIndices )
        ASSETCONVERTER::CIndexOrderOptimiser::OptimiseMesh( m_scene, meshIndex, mesh, SourceName, m_report );
    const bool restWeightsUnbaked = ASSETCONVERTER::CMeshPreparation::RESTWEIGHTS_NOT_BAKED == restWeights;
    try
    {
        m_mesh = Ogre::MeshManager::getSingleton().createManual( resourceName.STL_String(), COgreCookEnvironment::ResourceGroupName.STL_String() );
        if ( GUCEF_NULL != m_bufferManager )
            m_mesh->setHardwareBufferManager( m_bufferManager );
        Ogre::AxisAlignedBox bounds;
        m_built.name = mesh.name;
        m_isSkinned = skinned;
        for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        {
            const Int32 material = mesh.subMeshes[ s ].m_materialIndex;
            const UInt32 hiddenBy = mesh.subMeshes[ s ].m_hiddenBy;
            CORE::CString materialName = material >= 0 && (size_t) material < materialNames.size() ? materialNames[ material ] : defaultMaterialName;
            materialName = GetSkinnedMaterialName( GetTintedMaterialName( materialName, mesh.subMeshes[ s ] ), plans[ s ], mesh.subMeshes[ s ].GetUvSetCount() );
            // the triangles that hidden face sets hide: a material variant and a submesh name that say so (the mesh keeps them)
            if ( 0 != hiddenBy )
                materialName = GetHiddenFaceMaterialName( materialName, m_scene, hiddenBy );
            if ( BuildSubMesh( mesh.subMeshes[ s ], (UInt32) s, materialName, skinned, plans[ s ], bounds ) )
            {
                m_built.subMeshes.push_back( mesh.subMeshes[ s ] );
                m_builtPlans.push_back( plans[ s ] );
                m_keepsOrder.push_back( material >= 0 && (size_t) material < m_scene.m_materials.size() && ASSETCONVERTER::ALPHAMODE_BLEND == m_scene.m_materials[ (size_t) material ].m_alphaMode );
                if ( 0 != hiddenBy )
                    m_mesh->nameSubMesh( GetHiddenFaceSubMeshName( m_scene, hiddenBy, (UInt32) ( m_mesh->getNumSubMeshes() - 1 ) ).STL_String(), (unsigned short) ( m_mesh->getNumSubMeshes() - 1 ) );
            }
        }
        if ( 0 == m_mesh->getNumSubMeshes() )
        {
            m_report.AddError( SourceName, m_name, "the mesh has no submesh with triangles" );
            Destroy();
            return false;
        }
        if ( bounds.isNull() )
            bounds.setExtents( Ogre::Vector3::ZERO, Ogre::Vector3::ZERO );
        m_mesh->_setBounds( bounds, false );
        m_mesh->_setBoundingSphereRadius( std::max( bounds.getMaximum().length(), bounds.getMinimum().length() ) );

        if ( skinned )
            m_mesh->_notifySkeleton( skeleton );
        BuildPoses( m_built, animatedNodes, restWeightsUnbaked );
    }
    catch ( const Ogre::Exception& e )
    {
        m_report.AddError( SourceName, m_name, "the mesh cannot be built: " + CORE::CString( e.getDescription() ) );
        Destroy();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::ExtendVertices( UInt32 subMeshIndex, UInt32 vertexCount )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetSubMesh& source = m_built.subMeshes[ subMeshIndex ];
    Ogre::SubMesh* subMesh = m_mesh->getSubMesh( (unsigned short) subMeshIndex );
    OGRE_DELETE subMesh->vertexData;
    subMesh->vertexData = GUCEF_NULL;
    subMesh->clearBoneAssignments();
    Ogre::AxisAlignedBox bounds;
    if ( !BuildVertices( source, subMeshIndex, m_isSkinned, m_builtPlans[ subMeshIndex ], *subMesh, bounds ) )
        return false;
    size_t target = 0;
    for ( size_t p=0; p<m_mesh->getPoseCount(); ++p )
    {
        Ogre::Pose* pose = m_mesh->getPose( p );
        if ( subMeshIndex + 1 == pose->getTarget() && target < source.m_morphTargets.size() )
            AddPoseVertices( *pose, source, source.m_morphTargets[ target++ ], vertexCount, bounds );
    }
    if ( vertexCount <= 65535 && source.GetVertexCount() > 65535 )
        CLodCooker::WriteLevelIndices( *m_mesh, subMeshIndex, 0, source.m_indices );

    // cards that were enlarged can reach out of the mesh
    if ( !bounds.isNull() )
    {
        bounds.merge( m_mesh->getBounds() );
        m_mesh->_setBounds( bounds, false );
        m_mesh->_setBoundingSphereRadius( std::max( bounds.getMaximum().length(), bounds.getMinimum().length() ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::SimplifyLevels( const ASSETCONVERTER::CAssetLodGroup::TGeneratedVector& generated, const OGRECOMMON::CLodGeneratorSettings& settings,
                             Float32 unitsToCentimetres, Float32 lodBias, OGRECOMMON::CLodTable::TLevelVector& levels, UInt32& levelCount )
{GUCEF_TRACE;

    levelCount = 0;
    if ( !m_mesh || m_built.subMeshes.size() != m_mesh->getNumSubMeshes() )
        return true;
    OGRECOMMON::CSimplifiedLevels simplified( m_scene, m_built, settings, SourceName, m_name, m_report );
    const UInt32 made = generated.empty() ? simplified.MakeTable( levels, lodBias ) : simplified.MakeGenerated( generated, unitsToCentimetres, lodBias, levels );
    if ( 0 == made )
        return true;
    try
    {
        for ( UInt32 s=0; s<m_built.subMeshes.size(); ++s )
        {
            const UInt32 vertexCount = m_built.subMeshes[ s ].GetVertexCount();
            if ( simplified.GetMesh().subMeshes[ s ].GetVertexCount() == vertexCount )
                continue;
            m_built.subMeshes[ s ] = simplified.GetMesh().subMeshes[ s ];
            if ( !ExtendVertices( s, vertexCount ) )
                return false;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        m_report.AddError( SourceName, m_name, "the vertices of the levels of detail cannot be added: " + CORE::CString( e.getDescription() ) );
        return false;
    }
    if ( !CLodCooker::SetLevels( *m_mesh, simplified.GetValues(), simplified.GetLevels(), m_report ) )
        return false;
    levelCount = made;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::FitLevels( void )
{GUCEF_TRACE;

    if ( !m_mesh || m_mesh->hasManualLodLevel() || m_built.subMeshes.size() != m_mesh->getNumSubMeshes() )
        return true;
    const UInt32 levelCount = m_mesh->getNumLodLevels();
    UInt32 changed = 0, added = 0;
    try
    {
        for ( UInt32 s=0; s<m_built.subMeshes.size() && levelCount > 1; ++s )
        {
            ASSETCONVERTER::CAssetSubMesh& source = m_built.subMeshes[ s ];
            const UInt32 vertexCount = source.GetVertexCount();
            ASSETCONVERTER::CLevelTextureFitter fitter( source );
            GUCEF::vector< TUInt32Vector > levels( levelCount );
            UInt32 changedHere = 0;
            for ( UInt32 l=1; l<levelCount; ++l )
                if ( CLodCooker::ReadLevelIndices( *m_mesh, s, l, levels[ l ] ) )
                    changedHere += fitter.FitLevel( levels[ l ] );
            if ( 0 == changedHere )
                continue;
            const UInt32 addedHere = fitter.Apply();
            if ( addedHere > 0 && !ExtendVertices( s, vertexCount ) )
                return false;
            for ( UInt32 l=1; l<levelCount; ++l )
                CLodCooker::WriteLevelIndices( *m_mesh, s, l, levels[ l ] );
            changed += changedHere;
            added += addedHere;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        m_report.AddError( SourceName, m_name, "the texture coordinates of the levels of detail cannot be fitted: " + CORE::CString( e.getDescription() ) );
        return false;
    }
    if ( changed > 0 )
        m_report.AddInfo( SourceName, m_name, CORE::UInt32ToString( changed ) + " triangle(s) of the generated levels lay over seams of the texture coordinates: fitted to one island each, " +
                                              CORE::UInt32ToString( added ) + " vertices are added for them" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::Save( const CORE::CString& vfsPath ) const
{GUCEF_TRACE;

    if ( !m_mesh )
        return false;
    try
    {
        CBufferDataStream* buffer = OGRE_NEW CBufferDataStream();
        Ogre::DataStreamPtr stream( buffer );
        Ogre::MeshSerializer serializer;
        serializer.exportMesh( m_mesh.get(), stream, Ogre::MESH_VERSION_LATEST, Ogre::Serializer::ENDIAN_LITTLE );
        if ( !buffer->StoreInVfs( vfsPath ) )
        {
            m_report.AddError( SourceName, vfsPath, "the mesh cannot be written" );
            return false;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        m_report.AddError( SourceName, vfsPath, "the mesh cannot be serialised: " + CORE::CString( e.getDescription() ) );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
