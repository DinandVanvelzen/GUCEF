/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#include <math.h>
#include <algorithm>
#include "OgreMeshManager.h"
#include "OgreMeshManager2.h"
#include "OgreMeshSerializer.h"
#include "OgreMesh2Serializer.h"
#include "Vao/OgreVaoManager.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#include "pluginglueOGRENEXT_COgreNextLineLockScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#ifndef ASSETCONVERTERLIB_CBONESUBSETSPLITTER_H
#include "AssetConverterLib_CBoneSubsetSplitter.h"
#define ASSETCONVERTERLIB_CBONESUBSETSPLITTER_H
#endif /* ASSETCONVERTERLIB_CBONESUBSETSPLITTER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHPREPARATION_H
#include "AssetConverterLib_CMeshPreparation.h"
#define ASSETCONVERTERLIB_CMESHPREPARATION_H
#endif /* ASSETCONVERTERLIB_CMESHPREPARATION_H ? */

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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSIMPLIFIEDLEVELS_H
#include "assetcookerOGRECOMMON_CSimplifiedLevels.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSIMPLIFIEDLEVELS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSIMPLIFIEDLEVELS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CHIDDENFACENAMES_H
#include "assetcookerOGRECOMMON_CHiddenFaceNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CHIDDENFACENAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CHIDDENFACENAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CAUTHOREDLODMESH_H
#include "assetcookerOGRENEXT_CAuthoredLodMesh.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CAUTHOREDLODMESH_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CAUTHOREDLODMESH_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CCOOKEDFILEBUFFER_H
#include "assetcookerOGRENEXT_CCookedFileBuffer.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CCOOKEDFILEBUFFER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CCOOKEDFILEBUFFER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CLODCOOKER_H
#include "assetcookerOGRENEXT_CLodCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CLODCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CLODCOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CLODSTRATEGYSCOPE_H
#include "assetcookerOGRENEXT_CLodStrategyScope.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CLODSTRATEGYSCOPE_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CLODSTRATEGYSCOPE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#include "assetcookerOGRENEXT_COgreNextCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H
#include "assetcookerOGRENEXT_CSkeletonCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CVERTEXPACKER_H
#include "assetcookerOGRENEXT_CVertexPacker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CVERTEXPACKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CVERTEXPACKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CV1MESHBUILDER_H
#include "assetcookerOGRENEXT_CV1MeshBuilder.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CV1MESHBUILDER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CV1MESHBUILDER_H ? */

#include "assetcookerOGRENEXT_CMeshCooker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A part of one as percent with one decimal: 0.15 is "15.0" */
static CORE::CString
ToPercent( Float64 part )
{GUCEF_TRACE;

    const UInt32 tenths = (UInt32) ( 1000.0 * part + 0.5 );
    return CORE::UInt32ToString( tenths / 10 ) + "." + CORE::UInt32ToString( tenths % 10 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMeshCooker::CMeshCooker( const COgreNextCookEnvironment& environment      ,
                          const ASSETCONVERTER::CAssetScene& scene         ,
                          const CMaterialPlanTable& materialPlans          ,
                          ASSETCONVERTER::CConversionReport& report        )
    : m_environment( environment )
    , m_scene( scene )
    , m_materialPlans( materialPlans )
    , m_report( report )
    , m_name()
    , m_mesh()
    , m_v1Mesh()
    , m_runtimeVaoManager( GUCEF_NULL )
    , m_levels( LEVELS_NONE )
    , m_levelTable()
    , m_reductionMethod()
    , m_generatorSettings()
    , m_generatedLevels()
    , m_levelMeshes()
    , m_lodBias( 0.0f )
    , m_startLevel( 0 )
    , m_droppedLevels( 0 )
    , m_levelCount( 0 )
    , m_levelProblem()
    , m_morphTargetNames()
    , m_restWeightsBaked( false )
    , m_optimisesIndices( false )
    , m_packsVertices( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMeshCooker::~CMeshCooker()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

const Ogre::MeshPtr&
CMeshCooker::GetMesh( void ) const
{GUCEF_TRACE;

    return m_mesh;
}

/*-------------------------------------------------------------------------*/

const Ogre::v1::MeshPtr&
CMeshCooker::GetV1Mesh( void ) const
{GUCEF_TRACE;

    return m_v1Mesh;
}

/*-------------------------------------------------------------------------*/

UInt32
CMeshCooker::GetLevelCount( void ) const
{GUCEF_TRACE;

    return m_levelCount;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMeshCooker::GetLevelProblem( void ) const
{GUCEF_TRACE;

    return m_levelProblem;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CMeshCooker::GetMorphTargetNames( void ) const
{GUCEF_TRACE;

    return m_morphTargetNames;
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::HasBakedRestWeights( void ) const
{GUCEF_TRACE;

    return m_restWeightsBaked;
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::SetProfile( const ASSETCONVERTER::CCookProfile& profile )
{GUCEF_TRACE;

    m_optimisesIndices = profile.m_optimiseIndices;
    m_packsVertices = profile.m_packVertices;
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::SetReductionTable( const OGRECOMMON::CLodTable::TLevelVector& levels, const CORE::CString& method, Float32 lodBias )
{GUCEF_TRACE;

    m_levels = levels.empty() ? LEVELS_NONE : LEVELS_TABLE;
    m_levelTable = levels;
    m_reductionMethod = method;
    m_lodBias = lodBias;
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::SetGeneratorSettings( const OGRECOMMON::CLodGeneratorSettings& settings )
{GUCEF_TRACE;

    m_generatorSettings = settings;
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::SetGeneratedLevels( const ASSETCONVERTER::CAssetLodGroup::TGeneratedVector& generated, Float32 lodBias )
{GUCEF_TRACE;

    m_levels = generated.empty() ? LEVELS_NONE : LEVELS_GENERATED;
    m_generatedLevels = generated;
    m_lodBias = lodBias;
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::SetStartLevel( UInt32 level )
{GUCEF_TRACE;

    m_startLevel = level;
}

/*-------------------------------------------------------------------------*/

UInt32
CMeshCooker::GetDroppedLevelCount( void ) const
{GUCEF_TRACE;

    return m_droppedLevels;
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::SetAuthoredLevels( const TUInt32Vector& meshes, const OGRECOMMON::CLodTable::TLevelVector& levels, Float32 lodBias )
{GUCEF_TRACE;

    // the levels from near to far, as CLodTable::SortByHeight() has them, each with its mesh
    m_levelMeshes.clear();
    m_levelTable.clear();
    for ( size_t l=0; l<meshes.size() && l<levels.size(); ++l )
    {
        size_t at = m_levelTable.size();
        while ( at > 0 && m_levelTable[ at - 1 ].GetScreenRelativeHeight() < levels[ l ].GetScreenRelativeHeight() )
            --at;
        m_levelTable.insert( m_levelTable.begin() + at, levels[ l ] );
        m_levelMeshes.insert( m_levelMeshes.begin() + at, meshes[ l ] );
    }
    m_levels = m_levelMeshes.empty() ? LEVELS_NONE : LEVELS_AUTHORED;
    m_lodBias = lodBias;
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::SetRuntimeVaoManager( Ogre::VaoManager* vaoManager )
{GUCEF_TRACE;

    m_runtimeVaoManager = vaoManager;
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::Keep( void )
{GUCEF_TRACE;

    m_mesh.reset();
    m_v1Mesh.reset();
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::Destroy( void )
{GUCEF_TRACE;

    if ( !m_mesh && !m_v1Mesh )
        return;
    PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
    if ( m_mesh && GUCEF_NULL != Ogre::MeshManager::getSingletonPtr() )
        Ogre::MeshManager::getSingleton().remove( m_mesh->getHandle() );
    m_mesh.reset();
    if ( m_v1Mesh && GUCEF_NULL != Ogre::v1::MeshManager::getSingletonPtr() )
        Ogre::v1::MeshManager::getSingleton().remove( m_v1Mesh->getHandle() );
    m_v1Mesh.reset();
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::PrepareSkinning( const CORE::CString& name, ASSETCONVERTER::CAssetMesh& mesh )
{GUCEF_TRACE;

    ASSETCONVERTER::CInfluenceReduction reduction;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        ASSETCONVERTER::CMeshPreparation::ReduceInfluences( mesh.subMeshes[ s ], CV1MeshBuilder::MaxInfluences, reduction );
    if ( reduction.GetReducedVertices() > 0 )
        m_report.AddApproximation( COgreNextCooker::TargetName, name, CORE::UInt32ToString( reduction.GetReducedVertices() ) + " vertices had up to " +
                                   CORE::UInt32ToString( reduction.GetMostInfluences() ) + " influences: reduced to the strongest " + CORE::UInt32ToString( CV1MeshBuilder::MaxInfluences ) +
                                   " and renormalised (the dropped influences had " + ToPercent( reduction.GetMeanLostWeight() ) + " percent of the weight of such a vertex on average, " +
                                   ToPercent( reduction.GetMaxLostWeight() ) + " percent at most)" );

    ASSETCONVERTER::CAssetMesh split;
    UInt32 extraSubMeshes = 0;
    const UInt32 splitCount = ASSETCONVERTER::CBoneSubsetSplitter::Split( mesh, CV1MeshBuilder::MaxBonesPerSubMesh, split, extraSubMeshes );
    if ( splitCount > 0 )
    {
        mesh = split;
        m_report.AddInfo( COgreNextCooker::TargetName, name, CORE::UInt32ToString( splitCount ) + " submesh(es) use more than " + CORE::UInt32ToString( CV1MeshBuilder::MaxBonesPerSubMesh ) +
                          " bones: split by bone subsets into " + CORE::UInt32ToString( splitCount + extraSubMeshes ) + " submeshes" );
    }
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::PrepareStreams( const CORE::CString& meshName, ASSETCONVERTER::CAssetSubMesh& subMesh, UInt32 index, bool canRenumber )
{GUCEF_TRACE;

    const CORE::CString name = "submesh " + CORE::UInt32ToString( index );
    const CMaterialPlan& plan = m_materialPlans.GetPlan( subMesh.m_materialIndex );
    if ( !plan.ApplyUvSets( subMesh ) )
        m_report.AddWarning( COgreNextCooker::TargetName, meshName, name + " has no texture coordinates for a texture of its material: they are 0" );

    UInt32 tangentUvSet = 0;
    if ( plan.NeedsTangents( tangentUvSet ) && !subMesh.HasTangents() )
    {
        // equal vertices share the tangent of all their triangles
        if ( canRenumber && m_optimisesIndices )
            ASSETCONVERTER::CIndexOrderOptimiser::WeldVertices( subMesh, (Int32) tangentUvSet );
        UInt32 addedVertices = 0;
        if ( ASSETCONVERTER::CMeshPreparation::GenerateTangents( subMesh, tangentUvSet, canRenumber, &addedVertices ) )
            m_report.AddInfo( COgreNextCooker::TargetName, meshName, "tangents of " + name + " generated for the normal map by the rules of MikkTSpace; " + CORE::UInt32ToString( addedVertices ) + " vertices are added where their tangents differ" );
        else
            m_report.AddWarning( COgreNextCooker::TargetName, meshName, name + " has a normal map but no normals or texture coordinates to make tangents from" );
    }

    // the runtime multiplies the base colour by the colours of a mesh that has them, unless a graph reads them in its nodes: colours that are
    // data, or that change nothing, stay in the mesh only for a graph
    if ( !plan.ReadsVertexColours() && !subMesh.m_colours.empty() && !subMesh.HasBaseColourTint() )
    {
        if ( !subMesh.m_coloursAreBaseColour )
            m_report.AddInfo( COgreNextCooker::TargetName, meshName, "the vertex colours of " + name + " do not belong to the base colour and no material graph reads them: they are left out" );
        subMesh.m_colours.clear();
    }
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::PrepareMesh( UInt32 meshIndex, bool skinned, const TUInt32Vector& nodes, ASSETCONVERTER::CAssetMesh& mesh )
{GUCEF_TRACE;

    const ASSETCONVERTER::CAssetMesh& source = m_scene.m_meshes[ meshIndex ];

    // a lit mesh without normals would be drawn without light: those of its faces, as glTF has it
    ASSETCONVERTER::CAssetMesh withNormals( source );
    bool generated = false;
    for ( size_t s=0; s<withNormals.subMeshes.size(); ++s )
    {
        ASSETCONVERTER::CAssetSubMesh& subMesh = withNormals.subMeshes[ s ];
        if ( subMesh.HasNormals() || !m_materialPlans.GetPlan( subMesh.m_materialIndex ).IsLit() )
            continue;
        subMesh.GenerateFlatNormals();
        generated = true;
    }
    if ( generated )
        m_report.AddInfo( COgreNextCooker::TargetName, source.name, "no normals in the source: the cooked mesh has those of its faces" );

    const UInt32 mergedAway = ASSETCONVERTER::CMeshPreparation::MergeSubMeshesByMaterial( withNormals, mesh );
    if ( mergedAway > 0 )
        m_report.AddInfo( COgreNextCooker::TargetName, source.name, CORE::UInt32ToString( mergedAway ) + " submesh(es) merged into others of the same material" );
    if ( skinned )
        PrepareSkinning( source.name, mesh );

    const bool baked = ASSETCONVERTER::CMeshPreparation::RESTWEIGHTS_BAKED == ASSETCONVERTER::CMeshPreparation::BakeRestWeights( m_scene, nodes, mesh );
    if ( baked )
        m_report.AddInfo( COgreNextCooker::TargetName, source.name, "default weights baked into the rest shape" );
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        PrepareStreams( source.name, mesh.subMeshes[ s ], (UInt32) s, ASSETCONVERTER::CIndexOrderOptimiser::CanRenumber( m_scene, meshIndex ) );
    if ( m_optimisesIndices )
        ASSETCONVERTER::CIndexOrderOptimiser::OptimiseMesh( m_scene, meshIndex, mesh, COgreNextCooker::TargetName, m_report );
    return baked;
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::AddAuthoredLevels( bool skinned, const TUInt32Vector& nodes, CAuthoredLodMesh& mesh )
{GUCEF_TRACE;

    for ( size_t l=0; l<m_levelMeshes.size(); ++l )
    {
        if ( m_levelMeshes[ l ] >= m_scene.m_meshes.size() )
        {
            m_levelProblem = "level " + CORE::UInt32ToString( (UInt32) l + 1 ) + " has no mesh";
            return false;
        }
        // the weights at rest are those of the nodes that show the first level, for the shapes to go together
        ASSETCONVERTER::CAssetMesh level;
        PrepareMesh( m_levelMeshes[ l ], skinned, nodes, level );
        if ( !mesh.AddLevel( level, m_levelProblem ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::SelectMorphTargets( const ASSETCONVERTER::CAssetMesh& mesh, const TUInt32Vector& nodes, TUInt32VectorVector& selected )
{GUCEF_TRACE;

    // the targets that a clip moves go before the others when there are more than the HLMS blends
    const UInt32 targetCount = (UInt32) m_morphTargetNames.size();
    GUCEF::vector< bool > animated( targetCount, false );
    GUCEF::vector< Float32 > weights( targetCount, 0.0f );
    for ( size_t a=0; a<m_scene.m_animations.size() && targetCount > CV1MeshBuilder::MaxPosesPerSubMesh; ++a )
    {
        const ASSETCONVERTER::CAssetAnimationChannel* channel = ASSETCONVERTER::CMeshPreparation::FindWeightsChannel( m_scene.m_animations[ a ], nodes );
        if ( GUCEF_NULL == channel )
            continue;
        const ASSETCONVERTER::CWeightChannelSampler sampler( *channel, targetCount );
        for ( size_t k=0; k<channel->times.size(); ++k )
        {
            sampler.Sample( channel->times[ k ], &weights[ 0 ] );
            for ( UInt32 t=0; t<targetCount; ++t )
                animated[ t ] = animated[ t ] || 0.0f != weights[ t ];
        }
    }

    selected.clear();
    selected.resize( mesh.subMeshes.size() );
    bool tangentDeltas = false;
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        const ASSETCONVERTER::CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        CORE::CString::StringVector dropped;
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            for ( UInt32 t=0; t<subMesh.m_morphTargets.size(); ++t )
            {
                if ( animated[ t ] != ( 0 == pass ) || !CV1MeshBuilder::IsPose( subMesh, t ) )
                    continue;
                tangentDeltas = tangentDeltas || !subMesh.m_morphTargets[ t ].tangentDeltas.empty();
                if ( selected[ s ].size() < CV1MeshBuilder::MaxPosesPerSubMesh )
                    selected[ s ].push_back( t );
                else
                    dropped.push_back( m_morphTargetNames[ t ] );
            }
        }
        std::sort( selected[ s ].begin(), selected[ s ].end() );
        if ( !dropped.empty() )
        {
            CORE::CString names;
            for ( size_t d=0; d<dropped.size(); ++d )
                names += ( 0 == d ? CORE::CString::Empty : CORE::CString( ", " ) ) + dropped[ d ];
            m_report.AddApproximation( COgreNextCooker::TargetName, m_name, "submesh " + CORE::UInt32ToString( (UInt32) s ) + " has more than the " + CORE::UInt32ToString( CV1MeshBuilder::MaxPosesPerSubMesh ) +
                                       " morph targets that OgreNext blends: left out are " + names );
        }
    }
    if ( tangentDeltas )
        m_report.AddApproximation( COgreNextCooker::TargetName, m_name, "tangent deltas of morph targets are not carried: poses have positions and normals" );
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::KeepLevelsFrom( const ASSETCONVERTER::CAssetMesh& source, const Ogre::v1::Mesh& mesh, UInt32 level, ASSETCONVERTER::CAssetMesh& reduced, GUCEF::vector< GUCEF::vector< TUInt32Vector > >& levels )
{GUCEF_TRACE;

    const UInt32 levelCount = (UInt32) mesh.getNumLodLevels();
    if ( mesh.getNumSubMeshes() != source.subMeshes.size() || level >= levelCount )
        return false;
    reduced = source;
    levels.clear();
    levels.resize( source.subMeshes.size() );
    for ( size_t s=0; s<source.subMeshes.size(); ++s )
    {
        // the triangles of all the levels that stay, one behind the other, get the vertices that they use
        ASSETCONVERTER::CAssetSubMesh all( source.subMeshes[ s ] );
        all.m_indices.clear();
        TUInt32Vector counts;
        for ( UInt32 l=level; l<levelCount; ++l )
        {
            TUInt32Vector indices;
            CLodCooker::ReadLevelIndices( mesh, (UInt32) s, l, indices );
            if ( l == level && indices.empty() )
                return false;
            counts.push_back( (UInt32) indices.size() );
            all.m_indices.insert( all.m_indices.end(), indices.begin(), indices.end() );
        }
        TUInt32Vector triangles( all.m_indices.size() / 3 );
        for ( size_t t=0; t<triangles.size(); ++t )
            triangles[ t ] = (UInt32) t;
        ASSETCONVERTER::CAssetSubMesh& target = reduced.subMeshes[ s ];
        all.ExtractTriangles( triangles, target );
        TUInt32Vector indices;
        indices.swap( target.m_indices );
        target.m_indices.assign( indices.begin(), indices.begin() + counts[ 0 ] );
        size_t at = counts[ 0 ];
        for ( size_t l=1; l<counts.size(); ++l )
        {
            // a level without triangles of the submesh gets one without a surface: every level draws every submesh
            levels[ s ].push_back( counts[ l ] > 0 ? TUInt32Vector( indices.begin() + at, indices.begin() + at + counts[ l ] ) : TUInt32Vector( 3, 0 ) );
            at += counts[ l ];
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::FitLevels( const ASSETCONVERTER::CAssetMesh& source, const Ogre::v1::Mesh& mesh, ASSETCONVERTER::CAssetMesh& fitted, GUCEF::vector< GUCEF::vector< TUInt32Vector > >& levels )
{GUCEF_TRACE;

    const UInt32 levelCount = (UInt32) mesh.getNumLodLevels();
    if ( mesh.getNumSubMeshes() != source.subMeshes.size() || levelCount < 2 )
        return false;
    fitted = source;
    levels.clear();
    levels.resize( source.subMeshes.size() );
    UInt32 changed = 0, added = 0;
    for ( size_t s=0; s<fitted.subMeshes.size(); ++s )
    {
        ASSETCONVERTER::CLevelTextureFitter fitter( fitted.subMeshes[ s ] );
        for ( UInt32 l=1; l<levelCount; ++l )
        {
            TUInt32Vector indices;
            CLodCooker::ReadLevelIndices( mesh, (UInt32) s, l, indices );
            changed += fitter.FitLevel( indices );
            levels[ s ].push_back( indices.empty() ? TUInt32Vector( 3, 0 ) : indices );
        }
        added += fitter.Apply();
    }
    if ( 0 == changed )
        return false;
    m_report.AddInfo( COgreNextCooker::TargetName, m_name, CORE::UInt32ToString( changed ) + " triangle(s) of the generated levels lay over seams of the texture coordinates: fitted to one island each, " +
                                                           CORE::UInt32ToString( added ) + " vertices are added for them" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::RebuildV1Mesh( const ASSETCONVERTER::CAssetMesh& source                                ,
                            const GUCEF::vector< GUCEF::vector< TUInt32Vector > >& levels           ,
                            UInt32 level                                                            ,
                            const TUInt32VectorVector& morphTargets                                 ,
                            const CORE::CString::StringVector& materialNames                        ,
                            const CORE::CString& defaultMaterialName                                ,
                            bool skinned                                                            )
{GUCEF_TRACE;

    GUCEF::vector< Float32 > values;
    for ( UInt32 l=level+1; l<m_v1Mesh->getNumLodLevels(); ++l )
        values.push_back( (Float32) m_v1Mesh->getLodLevel( (Ogre::ushort) l ).userValue );
    CAuthoredLodMesh kept( source );
    for ( size_t s=0; s<levels.size(); ++s )
        kept.SetSubMeshLevels( (UInt32) s, levels[ s ] );
    const Ogre::String name = m_v1Mesh->getName();
    const Ogre::String group = m_v1Mesh->getGroup();
    Ogre::v1::MeshManager::getSingleton().remove( m_v1Mesh->getHandle() );
    m_v1Mesh = Ogre::v1::MeshManager::getSingleton().createManual( name, group );
    m_v1Mesh->setHardwareBufferManager( m_environment.GetHardwareBufferManager() );
    return BuildV1Mesh( kept.GetMesh(), &kept, &values, morphTargets, materialNames, defaultMaterialName, skinned, m_v1Mesh );
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::UsesSimplifier( void ) const
{GUCEF_TRACE;

    if ( m_generatorSettings.UsesEngineGenerator() )
        return false;
    return LEVELS_GENERATED == m_levels || ( LEVELS_TABLE == m_levels && !m_reductionMethod.Equals( "constant", false ) && !m_reductionMethod.Equals( "collapseCost", false ) );
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::BuildSimplified( const ASSETCONVERTER::CAssetMesh& source             ,
                              const TUInt32VectorVector& morphTargets              ,
                              const CORE::CString::StringVector& materialNames     ,
                              const CORE::CString& defaultMaterialName             ,
                              bool skinned                                         ,
                              ASSETCONVERTER::CAssetMesh& simplifiedMesh           )
{GUCEF_TRACE;

    OGRECOMMON::CSimplifiedLevels simplified( m_scene, source, m_generatorSettings, COgreNextCooker::TargetName, m_name, m_report );
    OGRECOMMON::CLodTable::TLevelVector planned;
    const UInt32 made = LEVELS_TABLE == m_levels ? simplified.MakeTable( m_levelTable, m_lodBias ) : simplified.MakeGenerated( m_generatedLevels, 100.0f, m_lodBias, planned );
    simplifiedMesh = made > 0 ? simplified.GetMesh() : source;
    CAuthoredLodMesh levels( simplifiedMesh );
    for ( size_t s=0; s<simplified.GetLevels().size() && made > 0; ++s )
        levels.SetSubMeshLevels( (UInt32) s, simplified.GetLevels()[ s ] );
    if ( !BuildV1Mesh( simplifiedMesh, made > 0 ? &levels : GUCEF_NULL, &simplified.GetValues(), morphTargets, materialNames, defaultMaterialName, skinned, m_v1Mesh ) )
        return false;
    TUInt32Vector cookedSubMeshes;
    for ( size_t s=0; s<simplifiedMesh.subMeshes.size(); ++s )
        cookedSubMeshes.push_back( (UInt32) s );
    if ( made > 0 && m_v1Mesh->getNumSubMeshes() == cookedSubMeshes.size() )
        OrderLevels( simplifiedMesh, cookedSubMeshes, *m_v1Mesh );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMeshCooker::OrderLevels( const ASSETCONVERTER::CAssetMesh& source, const TUInt32Vector& cookedSubMeshes, Ogre::v1::Mesh& mesh ) const
{GUCEF_TRACE;

    for ( size_t s=0; s<cookedSubMeshes.size() && m_optimisesIndices; ++s )
    {
        const Int32 material = source.subMeshes[ cookedSubMeshes[ s ] ].m_materialIndex;
        if ( material < 0 || (size_t) material >= m_scene.m_materials.size() || ASSETCONVERTER::ALPHAMODE_BLEND != m_scene.m_materials[ (size_t) material ].m_alphaMode )
            CLodCooker::OrderLevels( mesh, (UInt32) s );
    }
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::BuildV1Mesh( const ASSETCONVERTER::CAssetMesh& source              ,
                          const CAuthoredLodMesh* authored                      ,
                          const GUCEF::vector< Float32 >* levelValues           ,
                          const TUInt32VectorVector& morphTargets               ,
                          const CORE::CString::StringVector& materialNames      ,
                          const CORE::CString& defaultMaterialName              ,
                          bool skinned                                          ,
                          Ogre::v1::MeshPtr& mesh                               )
{GUCEF_TRACE;

    CV1MeshBuilder builder( mesh );
    TUInt32Vector cookedSubMeshes;      // the submesh of the source of each submesh of the mesh
    for ( size_t s=0; s<source.subMeshes.size(); ++s )
    {
        const ASSETCONVERTER::CAssetSubMesh& subMesh = source.subMeshes[ s ];
        CORE::CString materialName = subMesh.m_materialIndex >= 0 && (size_t) subMesh.m_materialIndex < materialNames.size() ? materialNames[ (size_t) subMesh.m_materialIndex ] : defaultMaterialName;
        if ( 0 != subMesh.m_hiddenBy )
            materialName = OGRECOMMON::CHiddenFaceNames::MaterialNameOf( materialName, m_scene, subMesh.m_hiddenBy );
        CORE::CString problem;
        if ( !builder.AddSubMesh( subMesh, materialName, skinned, problem ) )
        {
            m_report.AddSkipped( COgreNextCooker::TargetName, m_name, "submesh " + CORE::UInt32ToString( (UInt32) s ) + " is not written: " + problem );
            continue;
        }
        const UInt32 cookedIndex = (UInt32) mesh->getNumSubMeshes() - 1;
        cookedSubMeshes.push_back( (UInt32) s );
        if ( !morphTargets[ s ].empty() )
            builder.AddPoses( subMesh, morphTargets[ s ], m_morphTargetNames );
        if ( 0 != subMesh.m_hiddenBy )
            mesh->nameSubMesh( OGRECOMMON::CHiddenFaceNames::SubMeshNameOf( m_scene, subMesh.m_hiddenBy, cookedIndex ).STL_String(), (Ogre::uint16) cookedIndex );
    }
    if ( 0 == mesh->getNumSubMeshes() )
    {
        m_report.AddError( COgreNextCooker::TargetName, m_name, "the mesh has no submesh with triangles" );
        return false;
    }
    if ( GUCEF_NULL != authored )
    {
        CV1MeshBuilder::TFloatVector values;
        if ( GUCEF_NULL != levelValues )
            values = *levelValues;
        for ( size_t l=0; l<m_levelTable.size() && GUCEF_NULL == levelValues; ++l )
            values.push_back( OGRECOMMON::CLodTable::ToStrategyValue( m_levelTable[ l ].GetScreenRelativeHeight(), m_lodBias ) );
        builder.SetLevels( values );
        for ( size_t s=0; s<cookedSubMeshes.size(); ++s )
            for ( UInt32 l=0; l<authored->GetLevelCount(); ++l )
                builder.SetLevelIndices( (UInt32) s, l, authored->GetIndices( cookedSubMeshes[ s ], l ) );
        m_levelCount = authored->GetLevelCount();
    }
    builder.Finish();
    if ( GUCEF_NULL != levelValues )
        return true;

    if ( LEVELS_TABLE == m_levels )
        m_levelCount = CLodCooker::GenerateLevels( mesh, m_levelTable, m_reductionMethod, m_generatorSettings, m_lodBias, m_report );
    else
    if ( LEVELS_GENERATED == m_levels )
        m_levelCount = CLodCooker::GenerateFromSettings( mesh, m_generatedLevels, m_generatorSettings, 100.0f, m_lodBias, m_report );
    if ( m_levelCount > 0 && LEVELS_AUTHORED != m_levels )
        OrderLevels( source, cookedSubMeshes, *mesh );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::Build( UInt32 meshIndex                                                    ,
                    const CORE::CString& resourceName                                   ,
                    const CORE::CString::StringVector& materialNames                    ,
                    const CORE::CString& defaultMaterialName                            ,
                    const PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr& skeleton      ,
                    const TUInt32Vector& nodes                                          )
{GUCEF_TRACE;

    Destroy();
    if ( meshIndex >= m_scene.m_meshes.size() || !m_environment.IsPrepared() )
        return false;
    m_name = m_scene.m_meshes[ meshIndex ].name;
    m_levelCount = 0;
    m_droppedLevels = 0;
    m_levelProblem.Clear();
    const bool skinned = (bool) skeleton;
    ASSETCONVERTER::CAssetMesh source;
    m_restWeightsBaked = PrepareMesh( meshIndex, skinned, nodes, source );
    CAuthoredLodMesh authored( LEVELS_AUTHORED == m_levels ? source : ASSETCONVERTER::CAssetMesh() );
    const bool hasAuthoredLevels = LEVELS_AUTHORED == m_levels && AddAuthoredLevels( skinned, nodes, authored );
    const ASSETCONVERTER::CAssetMesh& cooked = hasAuthoredLevels ? authored.GetMesh() : source;

    ASSETCONVERTER::CMeshPreparation::GetMorphTargetNames( cooked, m_morphTargetNames );
    TUInt32VectorVector morphTargets;
    SelectMorphTargets( cooked, nodes, morphTargets );
    bool hasPoses = false;
    for ( size_t s=0; s<morphTargets.size(); ++s )
        hasPoses = hasPoses || !morphTargets[ s ].empty();
    if ( !hasPoses )
        m_morphTargetNames.clear();

    PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
    const Ogre::String name = resourceName.STL_String();
    const Ogre::String group = COgreNextCookEnvironment::ResourceGroupName.STL_String();
    bool built = false;
    try
    {
        const CLodStrategyScope lodStrategy;
        m_v1Mesh = Ogre::v1::MeshManager::getSingleton().createManual( name, group );
        m_v1Mesh->setHardwareBufferManager( m_environment.GetHardwareBufferManager() );
        const bool isSimplified = UsesSimplifier();
        ASSETCONVERTER::CAssetMesh simplifiedMesh;
        bool isBuilt = isSimplified ? BuildSimplified( cooked, morphTargets, materialNames, defaultMaterialName, skinned, simplifiedMesh ) :
                                      BuildV1Mesh( cooked, hasAuthoredLevels ? &authored : GUCEF_NULL, GUCEF_NULL, morphTargets, materialNames, defaultMaterialName, skinned, m_v1Mesh );
        if ( isBuilt && m_levelCount > 0 && LEVELS_AUTHORED != m_levels )
        {
            ASSETCONVERTER::CAssetMesh fitted, reduced;
            GUCEF::vector< GUCEF::vector< TUInt32Vector > > levels;
            const bool isFitted = !isSimplified && FitLevels( cooked, *m_v1Mesh, fitted, levels );
            if ( isFitted )
            {
                isBuilt = RebuildV1Mesh( fitted, levels, 0, morphTargets, materialNames, defaultMaterialName, skinned );
                TUInt32Vector cookedSubMeshes;
                for ( size_t s=0; s<fitted.subMeshes.size(); ++s )
                    cookedSubMeshes.push_back( (UInt32) s );
                if ( isBuilt )
                    OrderLevels( fitted, cookedSubMeshes, *m_v1Mesh );
            }
            UInt32 start = m_startLevel < m_levelCount ? m_startLevel : m_levelCount;
            while ( isBuilt && start > 0 && !KeepLevelsFrom( isFitted ? fitted : ( isSimplified ? simplifiedMesh : cooked ), *m_v1Mesh, start, reduced, levels ) )
                --start;
            if ( isBuilt && start > 0 )
            {
                isBuilt = RebuildV1Mesh( reduced, levels, start, morphTargets, materialNames, defaultMaterialName, skinned );
                m_droppedLevels = start;
            }
        }
        if ( isBuilt )
        {
            if ( skinned )
            {
                PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr linked( skeleton );
                m_v1Mesh->_notifySkeleton( linked );
                CSkeletonCooker::ForgetDefinition( skeleton );
            }
            if ( !hasPoses || GUCEF_NULL != m_runtimeVaoManager )
            {
                m_mesh = Ogre::MeshManager::getSingleton().createManual( name, group );
                m_mesh->_setVaoManager( GUCEF_NULL != m_runtimeVaoManager ? m_runtimeVaoManager : m_environment.GetVaoManager() );
                m_mesh->importV1( m_v1Mesh.get(), false, false, false );
                if ( m_packsVertices )
                {
                    size_t before = 0, after = 0;
                    CVertexPacker::Pack( *m_mesh, before, after );
                    if ( after < before )
                        m_report.AddInfo( COgreNextCooker::TargetName, m_name, "vertices packed from " + CORE::UInt32ToString( (UInt32) before ) + " to " + CORE::UInt32ToString( (UInt32) after ) + " bytes" );
                }
                m_mesh->setLodStrategyName( PLUGINGLUE::OGRENEXT::COgreNextRootSetup::DefaultLodStrategyName.STL_String() );
            }
            built = true;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        m_report.AddError( COgreNextCooker::TargetName, m_name, "the mesh cannot be built: " + CORE::CString( e.getDescription() ) );
    }
    if ( m_v1Mesh && ( m_mesh || !built ) )
    {
        Ogre::v1::MeshManager::getSingleton().remove( m_v1Mesh->getHandle() );
        m_v1Mesh.reset();
    }
    if ( skinned && built )
        CSkeletonCooker::ForgetDefinition( skeleton );
    if ( !built )
        Destroy();
    return built;
}

/*-------------------------------------------------------------------------*/

Float32
CMeshCooker::GetLastLevelValue( void ) const
{GUCEF_TRACE;

    if ( 0 == m_levelCount )
        return 0.0f;
    if ( m_mesh )
        return m_mesh->_getLodValueArray()->size() > 1 ? fabsf( m_mesh->_getLodValueArray()->back() ) : 0.0f;
    return m_v1Mesh && m_v1Mesh->getNumLodLevels() > 1 ? fabsf( m_v1Mesh->getLodLevel( (Ogre::ushort) ( m_v1Mesh->getNumLodLevels() - 1 ) ).userValue ) : 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CMeshCooker::Save( const CORE::CString& vfsPath ) const
{GUCEF_TRACE;

    if ( !m_mesh && !m_v1Mesh )
        return false;
    CCookedFileBuffer file;
    try
    {
        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        if ( m_mesh )
        {
            Ogre::MeshSerializer serializer( m_environment.GetVaoManager() );
            serializer.exportMesh( m_mesh.get(), file.OpenStream( vfsPath ), Ogre::MESH_VERSION_LATEST, Ogre::Serializer::ENDIAN_LITTLE );
        }
        else
        {
            Ogre::v1::MeshSerializer serializer;
            serializer.exportMesh( m_v1Mesh.get(), file.OpenStream( vfsPath ), Ogre::v1::MESH_VERSION_LATEST, Ogre::Serializer::ENDIAN_LITTLE );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        m_report.AddError( COgreNextCooker::TargetName, vfsPath, "the mesh cannot be serialised: " + CORE::CString( e.getDescription() ) );
        return false;
    }
    if ( !file.StoreInVfs( vfsPath ) )
    {
        m_report.AddError( COgreNextCooker::TargetName, vfsPath, "the mesh cannot be written" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
