/*
 *  assetcookerOGRECOMMON: which levels of detail the meshes of an asset get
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CSCENEMATH_H
#include "AssetConverterLib_CSceneMath.h"
#define ASSETCONVERTERLIB_CSCENEMATH_H
#endif /* ASSETCONVERTERLIB_CSCENEMATH_H ? */

#include "assetcookerOGRECOMMON_CAssetLodPlan.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Multiplies the vectors of a stream of 'stride' values each with the upper three rows of a matrix (its translation when 'isPoint'); at unit length when 'isUnit' */
void
TransformStream( const MATH::TFloat32Matrix4D& matrix, GUCEF::vector< Float32 >& stream, UInt32 stride, bool isPoint, bool isUnit )
{GUCEF_TRACE;

    for ( size_t v=0; v+2<stream.size(); v+=stride )
    {
        const Float32 x = stream[ v ], y = stream[ v + 1 ], z = stream[ v + 2 ];
        Float32 moved[ 3 ];
        for ( UInt32 r=0; r<3; ++r )
            moved[ r ] = ( ( matrix( r, 0 ) * x + matrix( r, 1 ) * y ) + matrix( r, 2 ) * z ) + ( isPoint ? matrix( r, 3 ) : 0.0f );
        const Float32 length = isUnit ? sqrtf( ( moved[ 0 ] * moved[ 0 ] + moved[ 1 ] * moved[ 1 ] ) + moved[ 2 ] * moved[ 2 ] ) : 1.0f;
        for ( UInt32 r=0; r<3; ++r )
            stream[ v + r ] = length > 0.0f ? moved[ r ] / length : moved[ r ];
    }
}

/*-------------------------------------------------------------------------*/

void
TransformMesh( const MATH::TFloat32Matrix4D& matrix, ASSETCONVERTER::CAssetMesh& mesh )
{GUCEF_TRACE;

    // the normals go with the transposed inverse: the cofactors with the sign of the determinant
    MATH::TFloat32Matrix4D normalMatrix = matrix;
    Float32 determinant = 0.0f;
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 c=0; c<3; ++c )
        {
            const UInt32 r1 = ( r + 1 ) % 3, r2 = ( r + 2 ) % 3, c1 = ( c + 1 ) % 3, c2 = ( c + 2 ) % 3;
            normalMatrix( r, c ) = matrix( r1, c1 ) * matrix( r2, c2 ) - matrix( r1, c2 ) * matrix( r2, c1 );
            if ( 0 == r )
                determinant += matrix( r, c ) * normalMatrix( r, c );
        }
    const bool isMirrored = determinant < 0.0f;
    // the deltas of the normals keep their size next to a normal of unit length: the scale of the matrix goes out
    const Float32 scale = 0.0f != determinant ? powf( fabsf( determinant ), -2.0f / 3.0f ) * ( isMirrored ? -1.0f : 1.0f ) : 1.0f;
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 c=0; c<3; ++c )
            normalMatrix( r, c ) *= scale;

    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
    {
        ASSETCONVERTER::CAssetSubMesh& subMesh = mesh.subMeshes[ s ];
        TransformStream( matrix, subMesh.positions, 3, true, false );
        TransformStream( normalMatrix, subMesh.normals, 3, false, true );
        TransformStream( matrix, subMesh.tangents, 4, false, true );
        for ( size_t m=0; m<subMesh.morphTargets.size(); ++m )
        {
            TransformStream( matrix, subMesh.morphTargets[ m ].positionDeltas, 3, false, false );
            TransformStream( normalMatrix, subMesh.morphTargets[ m ].normalDeltas, 3, false, false );
            TransformStream( matrix, subMesh.morphTargets[ m ].tangentDeltas, 3, false, false );
        }
        if ( isMirrored )
        {
            for ( size_t v=3; v<subMesh.tangents.size(); v+=4 )
                subMesh.tangents[ v ] = -subMesh.tangents[ v ];
            subMesh.ReverseWinding();
        }
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetLodPlan::CAssetLodPlan( const ASSETCONVERTER::CCookSettings& settings    ,
                              const CORE::CString& reportSource                ,
                              ASSETCONVERTER::CConversionReport& report        )
    : m_settings( settings )
    , m_canDropGenerated( false )
    , m_reportSource( reportSource )
    , m_report( report )
    , m_facts()
    , m_auto( settings.lodPolicy.Equals( "auto", false ) )
    , m_levelNodes()
    , m_levels()
    , m_droppedLevels()
    , m_secondaryNodes()
    , m_secondaryMeshes()
    , m_generatingGroups()
    , m_noNodes()
    , m_noLevels()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetLodPlan::~CAssetLodPlan()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetLodPlan::IsDisabled( void ) const
{GUCEF_TRACE;

    return m_settings.lodPolicy.Equals( "none", false );
}

/*-------------------------------------------------------------------------*/

bool
CAssetLodPlan::IsSecondaryNode( UInt32 node ) const
{GUCEF_TRACE;

    return m_secondaryNodes.find( node ) != m_secondaryNodes.end();
}

/*-------------------------------------------------------------------------*/

bool
CAssetLodPlan::IsSecondaryMesh( UInt32 mesh ) const
{GUCEF_TRACE;

    return m_secondaryMeshes.find( mesh ) != m_secondaryMeshes.end();
}

/*-------------------------------------------------------------------------*/

const CAssetLodPlan::TUInt32Vector&
CAssetLodPlan::GetLevelNodes( UInt32 node ) const
{GUCEF_TRACE;

    GUCEF::map< UInt32, TUInt32Vector >::const_iterator found = m_levelNodes.find( node );
    return found != m_levelNodes.end() ? (*found).second : m_noNodes;
}

/*-------------------------------------------------------------------------*/

const CLodTable::TLevelVector&
CAssetLodPlan::GetLevels( UInt32 node ) const
{GUCEF_TRACE;

    GUCEF::map< UInt32, CLodTable::TLevelVector >::const_iterator found = m_levels.find( node );
    return found != m_levels.end() ? (*found).second : m_noLevels;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetLodPlan::GetDroppedLevels( UInt32 node ) const
{GUCEF_TRACE;

    GUCEF::map< UInt32, UInt32 >::const_iterator found = m_droppedLevels.find( node );
    return found != m_droppedLevels.end() ? (*found).second : 0;
}

/*-------------------------------------------------------------------------*/

void
CAssetLodPlan::MergeLodGroups( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& sidecar, TLodGroupVector& groups )
{GUCEF_TRACE;

    // the generated levels and settings come from the sidecar when the scene (read from glTF) holds none
    groups = scene.lodGroups;
    TLodGroupVector fromSidecar;
    if ( !ASSETCONVERTER::CConversionSidecar::ReadLodGroups( sidecar, scene, fromSidecar ) )
        return;
    for ( size_t s=0; s<fromSidecar.size(); ++s )
    {
        if ( !fromSidecar[ s ].HasGeneration() )
            continue;
        bool merged = false;
        for ( size_t g=0; g<groups.size() && !merged; ++g )
            if ( !groups[ g ].levels.empty() && groups[ g ].levels[ 0 ].node == fromSidecar[ s ].levels[ 0 ].node )
            {
                merged = true;
                if ( !groups[ g ].HasGeneration() )
                {
                    groups[ g ].generated = fromSidecar[ s ].generated;
                    groups[ g ].autoScreenSize = fromSidecar[ s ].autoScreenSize;
                    groups[ g ].sourceGroup = fromSidecar[ s ].sourceGroup;
                    groups[ g ].nanite = fromSidecar[ s ].nanite;
                    groups[ g ].extras = fromSidecar[ s ].extras;
                }
            }
        if ( !merged )
            groups.push_back( fromSidecar[ s ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetLodPlan::ReportFade( const ASSETCONVERTER::CAssetLodGroup& group )
{GUCEF_TRACE;

    // the fade between the levels of a source group (Unity: fade mode, animated cross fading, transition widths): the runtime
    // switches levels by the screen size and the hysteresis only, it has no fade between levels
    const CORE::CString fadeMode = group.extras.GetAttributeValueOrChildValueByName( "fadeMode" ).AsString();
    if ( fadeMode.IsNULLOrEmpty() || group.levels.size() < 2 )
        return;
    CORE::CString detail;
    if ( group.extras.IsAttribute( "animateCrossFading" ) )
        detail += CORE::CString( group.extras.GetAttributeValueOrChildValueByName( "animateCrossFading" ).AsBool( false ) ? ", animated over time" : ", driven by the screen size" );
    const CORE::CDataNode* widths = group.extras.FindChild( "fadeTransitionWidths" );
    if ( GUCEF_NULL != widths && widths->HasChildren() )
        detail += ", with transition widths";
    m_report.AddSkipped( m_reportSource, group.name, "the " + fadeMode + " fade between the levels of the group" + detail + " is not cooked: the runtime has no fade between levels, the levels switch without a fade" );
}

/*-------------------------------------------------------------------------*/

void
CAssetLodPlan::AddAuthoredLevels( const ASSETCONVERTER::CAssetScene& scene, const ASSETCONVERTER::CAssetLodGroup& group )
{GUCEF_TRACE;

    const UInt32 minLod = m_facts.GetMinLod( m_settings.profile );
    size_t first = minLod < group.levels.size() - 1 ? (size_t) minLod : group.levels.size() - 1;
    while ( first > 0 && group.levels[ first ].node >= scene.nodes.size() )
        --first;
    for ( size_t l=0; l<first; ++l )
        if ( group.levels[ l ].node < scene.nodes.size() )
            m_secondaryNodes.insert( group.levels[ l ].node );
    const UInt32 firstNode = group.levels[ first ].node;
    if ( first > 0 )
    {
        m_droppedLevels[ firstNode ] = (UInt32) first;
        m_report.AddInfo( m_reportSource, group.name, "MinLod " + CORE::UInt32ToString( minLod ) + " of the LOD settings or the profile: the first " + CORE::UInt32ToString( (UInt32) first ) + " level(s) of the group are left out" );
    }
    for ( size_t l=first+1; l<group.levels.size(); ++l )
    {
        const UInt32 levelNode = group.levels[ l ].node;
        if ( levelNode >= scene.nodes.size() )
            continue;
        m_secondaryNodes.insert( levelNode );
        const Int32 firstMesh = scene.nodes[ firstNode ].mesh;
        const Int32 levelMesh = scene.nodes[ levelNode ].mesh;
        if ( levelMesh >= 0 )
            m_secondaryMeshes.insert( (UInt32) levelMesh );
        if ( IsDisabled() )
            continue;
        CLodTable::TLevelVector& levels = m_levels[ firstNode ];
        Float32 height = group.levels[ l ].screenRelativeHeight;
        if ( m_auto && height <= 0.0f && group.autoScreenSize && firstMesh >= 0 && levelMesh >= 0 )
        {
            // the source computes the screen size of a level without one from its deviation, with the default pixel error
            height = CLodTable::AuthoredLevelHeight( scene.meshes[ (size_t) firstMesh ], scene.meshes[ (size_t) levelMesh ], 8.0f, 100.0f );
            if ( !levels.empty() && height >= levels.back().GetScreenRelativeHeight() )
                height = levels.back().GetScreenRelativeHeight() * 0.999f;
            m_report.AddInfo( m_reportSource, group.name, "level " + CORE::UInt32ToString( (UInt32) l ) + " states no screen size: " + CORE::FloatToString( height ) + " from its deviation as the source computes it" );
        }
        CLodLevel level;
        level.SetScreenRelativeHeight( height );
        level.SetHysteresis( m_facts.GetHysteresis( (UInt32) l ) );
        levels.push_back( level );
        m_levelNodes[ firstNode ].push_back( levelNode );
    }
    if ( IsDisabled() )
        m_report.AddSkipped( m_reportSource, group.name, "LOD policy none: only the first level of the group is cooked" );
}

/*-------------------------------------------------------------------------*/

void
CAssetLodPlan::BakeLevelTransforms( ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    for ( size_t g=0; g<scene.lodGroups.size(); ++g )
    {
        const ASSETCONVERTER::CAssetLodGroup& group = scene.lodGroups[ g ];
        if ( group.levels.size() < 2 || group.levels[ 0 ].node >= scene.nodes.size() )
            continue;
        const MATH::TFloat32Matrix4D firstWorld = ASSETCONVERTER::CSceneMath::GetWorld( scene, (Int32) group.levels[ 0 ].node );
        const MATH::TFloat32Matrix4D toFirst = ASSETCONVERTER::CSceneMath::Inverse( firstWorld );
        for ( size_t l=1; l<group.levels.size(); ++l )
        {
            const UInt32 levelNode = group.levels[ l ].node;
            if ( levelNode >= scene.nodes.size() || levelNode == group.levels[ 0 ].node || scene.nodes[ levelNode ].mesh < 0 || scene.nodes[ levelNode ].skin >= 0 )
                continue;
            const MATH::TFloat32Matrix4D offset = ASSETCONVERTER::CSceneMath::Multiply( toFirst, ASSETCONVERTER::CSceneMath::GetWorld( scene, (Int32) levelNode ) );
            bool isMoved = false;
            bool isFinite = true;
            for ( UInt32 r=0; r<3; ++r )
                for ( UInt32 c=0; c<4; ++c )
                {
                    isFinite = isFinite && offset( r, c ) - offset( r, c ) == 0.0f;
                    isMoved = isMoved || fabsf( offset( r, c ) - ( r == c ? 1.0f : 0.0f ) ) > 1.0e-5f;
                }
            if ( !isMoved || !isFinite )
                continue;

            const Int32 mesh = scene.nodes[ levelNode ].mesh;
            // what places the mesh by something else than its node keeps the mesh as it is
            bool isShared = !scene.instanceBatches.empty() || !scene.foliageTypes.empty() || !scene.cloths.empty() || !scene.grooms.empty();
            for ( size_t n=0; n<scene.nodes.size() && !isShared; ++n )
                isShared = n != levelNode && scene.nodes[ n ].mesh == mesh;
            if ( isShared )
            {
                ASSETCONVERTER::CAssetMesh copy( scene.meshes[ (size_t) mesh ] );
                copy.name += "_lod" + CORE::UInt32ToString( (UInt32) l );
                scene.nodes[ levelNode ].mesh = (Int32) scene.meshes.size();
                scene.meshes.push_back( copy );
            }
            TransformMesh( offset, scene.meshes[ (size_t) scene.nodes[ levelNode ].mesh ] );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetLodPlan::Build( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& sidecar )
{GUCEF_TRACE;

    m_levelNodes.clear();
    m_levels.clear();
    m_droppedLevels.clear();
    m_secondaryNodes.clear();
    m_secondaryMeshes.clear();
    m_generatingGroups.clear();
    m_facts.Read( sidecar );

    TLodGroupVector groups;
    MergeLodGroups( scene, sidecar, groups );
    for ( size_t g=0; g<groups.size(); ++g )
    {
        const ASSETCONVERTER::CAssetLodGroup& group = groups[ g ];
        if ( group.levels.empty() || group.levels[ 0 ].node >= scene.nodes.size() )
            continue;
        const Int32 firstMesh = scene.nodes[ group.levels[ 0 ].node ].mesh;
        if ( m_auto && group.HasGeneration() && firstMesh >= 0 )
        {
            m_generatingGroups[ (UInt32) firstMesh ] = group;
            if ( !group.generated.empty() && group.levels.size() > 1 )
                m_report.AddSkipped( m_reportSource, group.name, "the source mixes authored levels after the first with generated levels: the generated levels are not made" );
            if ( group.nanite )
                m_report.AddInfo( m_reportSource, group.name, "the source renders the mesh with continuous detail (Nanite): a chain of generated levels takes its place" );
        }
        ReportFade( group );
        if ( group.levels.size() > 1 )
            AddAuthoredLevels( scene, group );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetLodPlan::SetCanDropGeneratedLevels( bool canDrop )
{GUCEF_TRACE;

    m_canDropGenerated = canDrop;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetLodPlan::GetGeneratedStartLevel( void ) const
{GUCEF_TRACE;

    return m_canDropGenerated ? m_facts.GetMinLod( m_settings.profile ) : 0;
}

/*-------------------------------------------------------------------------*/

CAssetLodPlan::TGeneration
CAssetLodPlan::GetGeneration( UInt32 mesh                                                      ,
                              const CORE::CString& meshName                                    ,
                              bool hasAuthoredLevels                                           ,
                              UInt32 vertices                                                  ,
                              UInt32 triangles                                                 ,
                              CLodTable::TLevelVector& levels                                  ,
                              CORE::CString& method                                            ,
                              ASSETCONVERTER::CAssetLodGroup::TGeneratedVector& generated      ) const
{GUCEF_TRACE;

    levels.clear();
    method.Clear();
    generated.clear();
    if ( hasAuthoredLevels )
        return GENERATION_NONE;

    if ( m_settings.lodPolicy.Equals( "generate", false ) )
    {
        // the table of the pack, or the default; the reduction of the LOD settings of the asset takes the place of the default table
        CLodTable::ReadReductionTable( m_settings.lodSettings, levels, method );
        if ( m_facts.IsPresent() && GUCEF_NULL == m_settings.lodSettings.FindChild( "levels" ) )
        {
            CORE::CString::StringVector notes;
            const UInt32 firstLod = m_canDropGenerated ? 1 : m_facts.GetMinLod( m_settings.profile ) + 1;
            CLodTable::TLevelVector factLevels;
            if ( m_facts.BuildReductionTable( m_settings.profile, firstLod, vertices, triangles, factLevels, notes ) > 0 )
            {
                levels = factLevels;
                for ( size_t n=0; n<notes.size(); ++n )
                    m_report.AddApproximation( m_reportSource, meshName, notes[ n ] );
                if ( firstLod > 1 )
                    m_report.AddApproximation( m_reportSource, meshName, "MinLod " + CORE::UInt32ToString( firstLod - 1 ) + " of the LOD settings: the mesh has no source levels to leave out, so it keeps its full detail and the generated levels of the LODs up to the MinLod are not made" );
            }
        }
        return GENERATION_TABLE;
    }

    if ( !m_auto || IsSecondaryMesh( mesh ) )
        return GENERATION_NONE;
    GUCEF::map< UInt32, ASSETCONVERTER::CAssetLodGroup >::const_iterator group = m_generatingGroups.find( mesh );
    if ( group != m_generatingGroups.end() )
        generated = (*group).second.generated;
    if ( generated.empty() )
    {
        // no levels at all: a mesh with continuous detail in the source, or one that is heavy enough, gets a chain
        const UInt32 minTriangles = m_settings.settings.GetAttributeValueOrChildValueByName( "autoLodMinTriangles" ).AsUInt32( 2000 );
        const bool nanite = group != m_generatingGroups.end() && (*group).second.nanite;
        if ( !nanite && triangles <= minTriangles )
            return GENERATION_NONE;
        CLodTable::NaniteChain( triangles, 8.0f, 500, 6, generated );
    }
    return generated.empty() ? GENERATION_NONE : GENERATION_SETTINGS;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
