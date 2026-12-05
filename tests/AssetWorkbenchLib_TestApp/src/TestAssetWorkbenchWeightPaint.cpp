/*
 *  AssetWorkbenchLib_TestApp: Test application for the asset workbench library (AssetWorkbenchLib)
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

#include "gucef_test_framework.h"
#include "dvcppstringutils.h"
#include "gucefMT_dvmtoswrap.h"
#include "AssetConverterLib_CRigEditDocument.h"
#include "AssetConverterLib_CRigEditWeightSet.h"
#include "AssetWorkbenchLib_CRigEditHistory.h"
#include "AssetWorkbenchLib_CRigEditOperations.h"
#include "AssetWorkbenchLib_CWeightPaintBuffer.h"
#include "AssetWorkbenchLib_CWeightPaintSurface.h"
#include "AssetWorkbenchLib_SWeightBrushSettings.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchWeightPaint.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CWeightPaintSurface::TPoint TPoint;

/* the test tube: radius 0.25 along +Y from 0 to 3, 24 sides, 30 rings 0.1 apart, rigid weights Bone0 below 1, Bone1 below 2, Bone2 above */
const UInt32 TubeSides = 24;

UInt32
TubeVertex( UInt32 ring, UInt32 side )
{
    return ring * TubeSides + side;
}

/** The sum of the weights of every vertex is one and the strongest come first */
bool
AreNormalised( const CWeightPaintBuffer& buffer )
{
    for ( UInt32 v=0; v<buffer.GetVertexCount(); ++v )
    {
        Float32 sum = 0.0f;
        for ( UInt32 k=0; k<CWeightPaintBuffer::Influences; ++k )
        {
            sum += buffer.GetWeights( v )[ k ];
            if ( k > 0 && buffer.GetWeights( v )[ k ] > buffer.GetWeights( v )[ k - 1 ] + 1e-6f )
                return false;
        }
        if ( fabsf( sum - 1.0f ) > 1e-4f )
            return false;
    }
    return true;
}

/** One stroke of one dab at a point */
UInt32
Dab( CWeightPaintSurface& surface, CWeightPaintBuffer& buffer, const SWeightBrushSettings& settings, UInt32 joint, Int32 fallback, const TPoint& at )
{
    CWeightPaintSurface::SHit hit;
    if ( !surface.FindNearest( at, hit ) )
        return 0;
    buffer.BeginStroke( settings, joint, fallback );
    surface.Query( hit, settings.radius, settings.alongSurface );
    return buffer.Dab( surface, settings.radius );
}

/** Commits the stroke that ended as the paint tool does */
bool
CommitStroke( CRigEditHistory& history, ASSETCONVERTER::CAssetScene& scene, const CWeightPaintSurface& surface, CWeightPaintBuffer& buffer, CORE::CString& message )
{
    CWeightPaintBuffer::TWeightSetVector sets;
    if ( !buffer.MakeWeightSets( scene, surface, sets, message ) )
        return false;
    CRigEditHistory::TOperationVector operations;
    CRigEditHistory::TWeightSetPtrVector pointers;
    for ( size_t i=0; i<sets.size(); ++i )
    {
        CORE::CDataNode operation( GUCEF_DATATYPE_OBJECT );
        operation.SetAttribute( "op", ASSETCONVERTER::CRigEditDocument::OpPaintWeights );
        operations.push_back( operation );
        pointers.push_back( &sets[ i ] );
    }
    return history.CommitGroup( operations, pointers, scene, message ) && buffer.Reload( scene, surface, message );
}

/** The weight of a joint at a vertex of the only submesh of the scene */
Float32
SceneWeight( const ASSETCONVERTER::CAssetScene& scene, UInt32 vertex, UInt32 joint )
{
    const ASSETCONVERTER::CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
    Float32 weight = 0.0f;
    for ( UInt32 k=0; k<subMesh.influencesPerVertex; ++k )
        if ( subMesh.joints[ (size_t) vertex * subMesh.influencesPerVertex + k ] == joint )
            weight += subMesh.weights[ (size_t) vertex * subMesh.influencesPerVertex + k ];
    return weight;
}

bool
SameWeights( const ASSETCONVERTER::CAssetScene& a, const ASSETCONVERTER::CAssetScene& b )
{
    for ( UInt32 v=0; v<a.meshes[ 0 ].subMeshes[ 0 ].GetVertexCount(); ++v )
        for ( UInt32 j=0; j<3; ++j )
            if ( fabsf( SceneWeight( a, v, j ) - SceneWeight( b, v, j ) ) > 1e-4f )
                return false;
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestBrushAndSurface( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Weight paint: the brush settings (falloff, names, ranges) and the surface: welded, picked, the dab area along the surface does not cross to the other side of a thin part as the straight distance does, a posed surface is picked where it is seen" )
    try
    {
        SWeightBrushSettings settings;
        ASSERT_TRUE( SWeightBrushSettings::MODE_ADD == settings.mode && settings.alongSurface );
        ASSERT_TRUE( 1.0f == settings.GetFalloffAt( 0.0f, 2.0f ) && fabsf( settings.GetFalloffAt( 1.0f, 2.0f ) - 0.5f ) < 1e-6f && 0.0f == settings.GetFalloffAt( 2.0f, 2.0f ) );
        settings.falloff = SWeightBrushSettings::FALLOFF_LINEAR;
        ASSERT_TRUE( fabsf( settings.GetFalloffAt( 0.5f, 2.0f ) - 0.75f ) < 1e-6f );
        settings.falloff = SWeightBrushSettings::FALLOFF_CONSTANT;
        ASSERT_TRUE( 1.0f == settings.GetFalloffAt( 1.9f, 2.0f ) && 0.0f == settings.GetFalloffAt( 2.1f, 2.0f ) );
        SWeightBrushSettings::EMode mode = SWeightBrushSettings::MODE_ADD;
        ASSERT_TRUE( SWeightBrushSettings::ParseMode( "Smooth", mode ) && SWeightBrushSettings::MODE_SMOOTH == mode );
        ASSERT_FALSE( SWeightBrushSettings::ParseMode( "paint", mode ) );
        settings.strength = 7.0f;
        settings.value = -1.0f;
        settings.radius = -3.0f;
        settings.Clamp();
        ASSERT_TRUE( 1.0f == settings.strength && 0.0f == settings.value && 0.0f == settings.radius );

        ASSETCONVERTER::CAssetScene scene;
        BuildTestTubeScene( scene, true );
        CWeightPaintSurface surface;
        CORE::CString problem;
        ASSERT_TRUE( surface.Capture( scene, 0, problem ) && surface.Build( problem ) && surface.IsBuilt() );
        ASSERT_TRUE( 24 * 31 + 2 == surface.GetVertexCount() && surface.GetWeldCount() == surface.GetVertexCount() && surface.IsPaintable( 0 ) );
        ASSERT_TRUE( surface.GetSize() > 3.0f && surface.GetSize() < 3.1f );
        ASSERT_FALSE( surface.Capture( scene, 5, problem ) );
        ASSERT_TRUE( surface.Capture( scene, 0, problem ) && surface.Build( problem ) );

        CWeightPaintSurface::SHit hit;
        CWeightPaintSurface::TRay ray( TPoint( 2.0f, 1.5f, 0.0f ), CWeightPaintSurface::TRay::TDirection( CWeightPaintSurface::TVector( -1.0f, 0.0f, 0.0f ) ) );
        ASSERT_TRUE( surface.Pick( ray, hit ) && fabsf( hit.point.x - 0.25f ) < 0.01f && hit.normal.x > 0.9f );

        // a radius of 0.6 reaches straight through the tube (0.5 across), along the surface it does not (0.78 around)
        UInt32 count = surface.Query( hit, 0.6f, true );
        bool farSide = false;
        for ( UInt32 i=0; i<count; ++i )
        {
            const TPoint& p = surface.GetPosition( surface.GetQueryWeld( i ) );
            farSide = farSide || ( p.x < -0.2f && fabsf( p.y - 1.5f ) < 0.05f );
            ASSERT_TRUE( surface.GetQueryDistance( i ) < 0.6f );
        }
        ASSERT_TRUE( count > 20 && !farSide );
        count = surface.Query( hit, 0.6f, false );
        for ( UInt32 i=0; i<count; ++i )
        {
            const TPoint& p = surface.GetPosition( surface.GetQueryWeld( i ) );
            farSide = farSide || ( p.x < -0.2f && fabsf( p.y - 1.5f ) < 0.05f );
        }
        ASSERT_TRUE( farSide );
        // a second query along the surface after one elsewhere reaches only its own area
        CWeightPaintSurface::SHit top;
        ASSERT_TRUE( surface.FindNearest( TPoint( 0.25f, 2.9f, 0.0f ), top ) );
        count = surface.Query( top, 0.3f, true );
        for ( UInt32 i=0; i<count; ++i )
            ASSERT_TRUE( surface.GetPosition( surface.GetQueryWeld( i ) ).y > 2.5f );
        ASSERT_TRUE( count > 4 );

        // posed: the whole surface 5 to the side is picked there, and back in its rest pose where it was
        for ( UInt32 w=0; w<surface.GetWeldCount(); ++w )
            surface.SetPosition( w, surface.GetRestPosition( w ) + CWeightPaintSurface::TVector( 0.0f, 0.0f, 5.0f ) );
        surface.Refit();
        ASSERT_TRUE( surface.IsPosed() && surface.Pick( ray, hit ) == false );
        surface.ResetPositions();
        ASSERT_TRUE( !surface.IsPosed() && surface.Pick( ray, hit ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestStrokes( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Weight paint: add, subtract, smooth and set change the painted bone and renormalise the others (at most four, sum one); the strongest dab of a stroke counts; a cancel puts the weights back; a stroke is one paintWeights step that applies to the same weights and undoes" )
    try
    {
        ASSETCONVERTER::CAssetScene base;
        BuildTestTubeScene( base, true );
        ASSETCONVERTER::CAssetScene scene;
        CRigEditHistory history;
        ASSETCONVERTER::CRigEditDocument document;
        document.SetBase( base, "sha", 0 );
        CORE::CString message;
        ASSERT_TRUE( history.Reset( base, document, scene, message ) );
        CWeightPaintSurface surface;
        ASSERT_TRUE( surface.Capture( scene, 0, message ) && surface.Build( message ) );
        CWeightPaintBuffer buffer;
        ASSERT_TRUE( buffer.Load( scene, 0, surface, message ) && 3 == buffer.GetJointCount() && AreNormalised( buffer ) );

        // add Bone1 below the joint at 1: the vertex under the middle of the brush gets the strength, the far ones nothing
        const UInt32 under = TubeVertex( 8, 0 );    // y 0.8, on +X
        const UInt32 away = TubeVertex( 2, 0 );
        SWeightBrushSettings settings;
        settings.radius = 0.25f;
        settings.strength = 0.5f;
        ASSERT_TRUE( 0.0f == buffer.GetWeight( under, 1 ) );
        ASSERT_TRUE( Dab( surface, buffer, settings, 1, 0, TPoint( 0.25f, 0.8f, 0.0f ) ) > 0 );
        ASSERT_TRUE( fabsf( buffer.GetWeight( under, 1 ) - 0.5f ) < 1e-5f && fabsf( buffer.GetWeight( under, 0 ) - 0.5f ) < 1e-5f && 0.0f == buffer.GetWeight( away, 1 ) );
        ASSERT_TRUE( AreNormalised( buffer ) );
        // a second dab of the same stroke does not add up
        CWeightPaintSurface::SHit hit;
        ASSERT_TRUE( surface.FindNearest( TPoint( 0.25f, 0.8f, 0.0f ), hit ) );
        surface.Query( hit, settings.radius, true );
        ASSERT_TRUE( 0 == buffer.Dab( surface, settings.radius ) && fabsf( buffer.GetWeight( under, 1 ) - 0.5f ) < 1e-5f );
        // a cancel puts the weights back
        buffer.CancelStroke();
        ASSERT_TRUE( 0.0f == buffer.GetWeight( under, 1 ) && 1.0f == buffer.GetWeight( under, 0 ) && buffer.GetChangedCount() > 0 && !buffer.IsStroking() );

        // committed: the scene has the weights of the buffer; the next stroke adds to them
        ASSERT_TRUE( Dab( surface, buffer, settings, 1, 0, TPoint( 0.25f, 0.8f, 0.0f ) ) > 0 && buffer.EndStroke() );
        ASSERT_TRUE( CommitStroke( history, scene, surface, buffer, message ) );
        ASSERT_TRUE( 1 == history.GetCursor() && fabsf( SceneWeight( scene, under, 1 ) - 0.5f ) < 1e-4f && 0.0f == SceneWeight( scene, away, 1 ) );
        ASSERT_TRUE( Dab( surface, buffer, settings, 1, 0, TPoint( 0.25f, 0.8f, 0.0f ) ) > 0 && buffer.EndStroke() && CommitStroke( history, scene, surface, buffer, message ) );
        ASSERT_TRUE( fabsf( SceneWeight( scene, under, 1 ) - 1.0f ) < 1e-4f && 0.0f == SceneWeight( scene, under, 0 ) );

        // subtract from a vertex that has only this bone: what it loses goes to the parent
        settings.mode = SWeightBrushSettings::MODE_SUBTRACT;
        settings.strength = 0.25f;
        ASSERT_TRUE( Dab( surface, buffer, settings, 1, 0, TPoint( 0.25f, 0.8f, 0.0f ) ) > 0 && buffer.EndStroke() && CommitStroke( history, scene, surface, buffer, message ) );
        ASSERT_TRUE( fabsf( SceneWeight( scene, under, 1 ) - 0.75f ) < 1e-4f && fabsf( SceneWeight( scene, under, 0 ) - 0.25f ) < 1e-4f );

        // set to a value
        settings.mode = SWeightBrushSettings::MODE_SET;
        settings.strength = 1.0f;
        settings.value = 0.2f;
        ASSERT_TRUE( Dab( surface, buffer, settings, 2, 1, TPoint( 0.25f, 0.8f, 0.0f ) ) > 0 && buffer.EndStroke() && CommitStroke( history, scene, surface, buffer, message ) );
        ASSERT_TRUE( fabsf( SceneWeight( scene, under, 2 ) - 0.2f ) < 1e-4f && fabsf( SceneWeight( scene, under, 1 ) - 0.6f ) < 1e-4f && fabsf( SceneWeight( scene, under, 0 ) - 0.2f ) < 1e-4f );

        // smooth at the rigid step at y = 2: the weights move towards each other
        const UInt32 below = TubeVertex( 19, 6 ), above = TubeVertex( 20, 6 );
        ASSERT_TRUE( 1.0f == SceneWeight( scene, below, 1 ) && 1.0f == SceneWeight( scene, above, 2 ) );
        settings.mode = SWeightBrushSettings::MODE_SMOOTH;
        settings.radius = 0.4f;
        settings.strength = 1.0f;
        ASSERT_TRUE( Dab( surface, buffer, settings, 1, 0, TPoint( 0.0f, 1.95f, 0.25f ) ) > 0 && AreNormalised( buffer ) && buffer.EndStroke() && CommitStroke( history, scene, surface, buffer, message ) );
        ASSERT_TRUE( SceneWeight( scene, below, 2 ) > 0.05f && SceneWeight( scene, above, 1 ) > 0.05f );

        // the document applies to a fresh base to the same weights; undo takes the strokes back one by one
        history.GetDocument( document );
        CRigEditHistory again;
        ASSETCONVERTER::CAssetScene reloaded;
        ASSERT_TRUE( again.Reset( base, document, reloaded, message ) && SameWeights( reloaded, scene ) );
        ASSERT_TRUE( history.Undo( scene ) && 0.0f == SceneWeight( scene, above, 1 ) );
        ASSERT_TRUE( history.Undo( scene ) && 0.0f == SceneWeight( scene, under, 2 ) && fabsf( SceneWeight( scene, under, 1 ) - 0.75f ) < 1e-4f );
        ASSERT_TRUE( history.Redo( scene ) && fabsf( SceneWeight( scene, under, 2 ) - 0.2f ) < 1e-4f );

        // five influences: the weakest that is not painted goes
        ASSETCONVERTER::CAssetScene many;
        BuildTestTubeScene( many, true );
        ASSETCONVERTER::CAssetSubMesh& subMesh = many.meshes[ 0 ].subMeshes[ 0 ];
        for ( UInt32 j=3; j<6; ++j )
        {
            many.skins[ 0 ].joints.push_back( many.AddNode( "Extra" + CORE::UInt32ToString( j ), 1 ) );
            many.skins[ 0 ].inverseBindMatrices.push_back( many.skins[ 0 ].inverseBindMatrices[ 0 ] );
        }
        const UInt32 vertices = subMesh.GetVertexCount();
        subMesh.influencesPerVertex = 4;
        subMesh.joints.assign( vertices * 4, 0 );
        subMesh.weights.assign( vertices * 4, 0.0f );
        for ( UInt32 v=0; v<vertices; ++v )
        {
            const UInt32 joints[ 4 ] = { 0, 3, 4, 5 };
            const Float32 weights[ 4 ] = { 0.4f, 0.3f, 0.2f, 0.1f };
            for ( UInt32 k=0; k<4; ++k )
            {
                subMesh.joints[ v * 4 + k ] = joints[ k ];
                subMesh.weights[ v * 4 + k ] = weights[ k ];
            }
        }
        CWeightPaintBuffer four;
        ASSERT_TRUE( four.Load( many, 0, surface, message ) );
        settings.mode = SWeightBrushSettings::MODE_ADD;
        settings.radius = 0.2f;
        settings.strength = 0.5f;
        ASSERT_TRUE( Dab( surface, four, settings, 1, -1, TPoint( 0.25f, 0.8f, 0.0f ) ) > 0 );
        ASSERT_TRUE( AreNormalised( four ) && fabsf( four.GetWeight( under, 1 ) - 0.5f / 0.95f ) < 1e-4f && 0.0f == four.GetWeight( under, 5 ) && four.GetWeight( under, 4 ) > 0.0f );
        four.CancelStroke();

        // an unskinned mesh cannot be painted
        ASSETCONVERTER::CAssetScene unskinned;
        BuildTestTubeScene( unskinned, false );
        CWeightPaintBuffer none;
        ASSERT_FALSE( none.Load( unskinned, 0, surface, message ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestCompaction( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Weight paint: merging on save turns weight operations that follow one another into one setWeights per submesh with the final values; the compacted document applies to the same scene; operations apart by a bone operation stay apart" )
    try
    {
        ASSETCONVERTER::CAssetScene base;
        BuildTestTubeScene( base, true );
        ASSETCONVERTER::CAssetScene scene;
        CRigEditHistory history;
        ASSETCONVERTER::CRigEditDocument document;
        document.SetBase( base, "sha", 0 );
        CORE::CString message;
        ASSERT_TRUE( history.Reset( base, document, scene, message ) );
        CWeightPaintSurface surface;
        ASSERT_TRUE( surface.Capture( scene, 0, message ) && surface.Build( message ) );
        CWeightPaintBuffer buffer;
        ASSERT_TRUE( buffer.Load( scene, 0, surface, message ) );
        SWeightBrushSettings settings;
        settings.radius = 0.3f;
        settings.strength = 0.4f;
        for ( UInt32 i=0; i<4; ++i )
            ASSERT_TRUE( Dab( surface, buffer, settings, 1, 0, TPoint( 0.25f, 0.6f + 0.1f * (Float32) i, 0.0f ) ) > 0 && buffer.EndStroke() && CommitStroke( history, scene, surface, buffer, message ) );
        ASSERT_TRUE( history.Commit( CRigEditOperations::MakeRenameBone( "Bone2", "Tip" ), scene, message ) );
        ASSERT_TRUE( buffer.Load( scene, 0, surface, message ) );
        for ( UInt32 i=0; i<2; ++i )
            ASSERT_TRUE( Dab( surface, buffer, settings, 2, 1, TPoint( 0.25f, 1.9f + 0.1f * (Float32) i, 0.0f ) ) > 0 && buffer.EndStroke() && CommitStroke( history, scene, surface, buffer, message ) );
        ASSERT_TRUE( 7 == history.GetCursor() );

        history.GetDocument( document );
        ASSETCONVERTER::CRigEditDocument compacted = document;
        UInt32 merged = 0;
        ASSERT_TRUE( CRigEditHistory::Compact( compacted, merged, message ) );
        ASSERT_TRUE( 4 == merged && 3 == compacted.GetOperationCount() );
        ASSERT_TRUE( ASSETCONVERTER::CRigEditDocument::OpSetWeights == compacted.GetOperation( 0 )->GetAttributeValueOrChildValueByName( "op" ).AsString() );
        ASSERT_TRUE( ASSETCONVERTER::CRigEditDocument::OpRenameBone == compacted.GetOperation( 1 )->GetAttributeValueOrChildValueByName( "op" ).AsString() );
        ASSERT_TRUE( ASSETCONVERTER::CRigEditDocument::OpSetWeights == compacted.GetOperation( 2 )->GetAttributeValueOrChildValueByName( "op" ).AsString() );
        ASSETCONVERTER::CRigEditWeightSet set;
        ASSERT_TRUE( compacted.GetWeightSet( compacted.GetOperation( 0 )->GetAttributeValueOrChildValueByName( "result" ).AsString(), set, message ) );
        ASSERT_TRUE( set.HasPositions() && set.GetVertexCount() > 10 && set.positions.size() == set.vertices.size() * 3 );
        CRigEditHistory again;
        ASSETCONVERTER::CAssetScene reloaded;
        ASSERT_TRUE( again.Reset( base, compacted, reloaded, message ) && 3 == again.GetCursor() );
        ASSERT_TRUE( reloaded.FindNode( "Tip" ) >= 0 && SameWeights( reloaded, scene ) );
        // compacted once more: nothing to merge, nothing changes
        ASSERT_TRUE( CRigEditHistory::Compact( compacted, merged, message ) && 0 == merged && 3 == compacted.GetOperationCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestLargeMesh( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Weight paint (measurement): a skinned tube of 1.4 million triangles: preparing the surface, dabs, a stroke commit and an undo, timed" )
    try
    {
        if ( GUCEF::TESTFW::GetEnvVar( "GUCEF_TEST_PERF" ).empty() )
            GUCEF_TESTFW_SKIP( "set GUCEF_TEST_PERF=1 for the measurement on a large mesh" );
        const UInt32 sides = 600, rings = 1180;
        ASSETCONVERTER::CAssetScene base;
        BuildTestTubeScene( base, true );
        ASSETCONVERTER::CAssetSubMesh subMesh;
        for ( UInt32 r=0; r<=rings; ++r )
        {
            const Float32 y = 3.0f * (Float32) r / (Float32) rings;
            for ( UInt32 s=0; s<sides; ++s )
            {
                const Float32 a = 6.2831853f * (Float32) s / (Float32) sides;
                subMesh.positions.push_back( 0.25f * cosf( a ) );
                subMesh.positions.push_back( y );
                subMesh.positions.push_back( 0.25f * sinf( a ) );
                subMesh.joints.push_back( y < 1.0f ? 0 : ( y < 2.0f ? 1 : 2 ) );
                subMesh.weights.push_back( 1.0f );
            }
        }
        subMesh.influencesPerVertex = 1;
        for ( UInt32 r=0; r<rings; ++r )
        {
            for ( UInt32 s=0; s<sides; ++s )
            {
                const UInt32 a = r * sides + s, b = r * sides + ( s + 1 ) % sides, c = a + sides, d = b + sides;
                subMesh.indices.push_back( a ); subMesh.indices.push_back( c ); subMesh.indices.push_back( b );
                subMesh.indices.push_back( b ); subMesh.indices.push_back( c ); subMesh.indices.push_back( d );
            }
        }
        base.meshes[ 0 ].subMeshes[ 0 ] = subMesh;
        ASSETCONVERTER::CRigEditDocument document;
        document.SetBase( base, "sha", 0 );
        ASSETCONVERTER::CAssetScene scene;
        CRigEditHistory history;
        CORE::CString message;
        UInt64 start = MT::PrecisionTickCount();
        ASSERT_TRUE( history.Reset( base, document, scene, message ) );
        const Float64 resetMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start );
        CWeightPaintSurface surface;
        start = MT::PrecisionTickCount();
        ASSERT_TRUE( surface.Capture( scene, 0, message ) );
        const Float64 captureMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start );
        start = MT::PrecisionTickCount();
        ASSERT_TRUE( surface.Build( message ) );
        const Float64 buildMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start );
        CWeightPaintBuffer buffer;
        start = MT::PrecisionTickCount();
        ASSERT_TRUE( buffer.Load( scene, 0, surface, message ) );
        const Float64 loadMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start );
        SWeightBrushSettings settings;
        settings.radius = surface.GetSize() * 0.04f;
        settings.strength = 0.5f;
        CWeightPaintSurface::SHit hit;
        ASSERT_TRUE( surface.FindNearest( TPoint( 0.25f, 1.0f, 0.0f ), hit ) );
        buffer.BeginStroke( settings, 1, 0 );
        Float64 longest = 0.0, total = 0.0;
        UInt32 area = 0;
        const UInt32 dabs = 20;
        for ( UInt32 i=0; i<dabs; ++i )
        {
            ASSERT_TRUE( surface.FindNearest( TPoint( 0.25f, 0.8f + 0.02f * (Float32) i, 0.0f ), hit ) );
            start = MT::PrecisionTickCount();
            area = surface.Query( hit, settings.radius, true );
            buffer.Dab( surface, settings.radius );
            const Float64 took = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start );
            total += took;
            longest = took > longest ? took : longest;
        }
        ASSERT_TRUE( buffer.EndStroke() );
        start = MT::PrecisionTickCount();
        CWeightPaintBuffer::TWeightSetVector sets;
        ASSERT_TRUE( buffer.MakeWeightSets( scene, surface, sets, message ) && 1 == sets.size() );
        const Float64 setsMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start );
        const UInt32 painted = sets[ 0 ].GetVertexCount();
        start = MT::PrecisionTickCount();
        ASSERT_TRUE( CommitStroke( history, scene, surface, buffer, message ) );
        const Float64 commitMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start );
        start = MT::PrecisionTickCount();
        ASSERT_TRUE( buffer.Reload( scene, surface, message ) );
        const Float64 reloadMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start );
        start = MT::PrecisionTickCount();
        CORE::CString hash = ASSETCONVERTER::CRigEditDocument::ComputePositionHash( scene.meshes[ 0 ].subMeshes[ 0 ] );
        const Float64 hashMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start );
        start = MT::PrecisionTickCount();
        ASSERT_TRUE( history.Undo( scene ) );
        const Float64 undoMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start );
        GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "Weight paint large mesh: " << surface.GetVertexCount() << " vertices, " << surface.GetTriangleCount() << " triangles; history reset " << resetMs
                   << " ms, capture " << captureMs << " ms, surface build " << buildMs << " ms, weights load " << loadMs << " ms; dab of radius " << settings.radius << " over " << area
                   << " vertices: mean " << total / dabs << " ms, longest " << longest << " ms; stroke of " << painted << " vertices: weight sets " << setsMs
                   << " ms, commit (sets, apply, reload) " << commitMs << " ms, of which reload " << reloadMs << " ms and a position hash of the applier " << hashMs << " ms; undo " << undoMs << " ms" );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchWeightPaintTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.WeightPaint" );

    TestBrushAndSurface();
    TestStrokes();
    TestCompaction();
    TestLargeMesh();
}

/*-------------------------------------------------------------------------*/
