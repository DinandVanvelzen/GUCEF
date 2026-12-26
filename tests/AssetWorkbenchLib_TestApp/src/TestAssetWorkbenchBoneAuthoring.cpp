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
#include "AssetConverterLib_CRigEditDocument.h"
#include "AssetConverterLib_CRigEditWeightSet.h"
#include "AssetConverterLib_CSceneMath.h"
#include "AssetWorkbenchLib_CRigEditHistory.h"
#include "AssetWorkbenchLib_CRigEditOperations.h"
#include "AssetWorkbenchLib_CRigSurfaceProbe.h"
#include "AssetWorkbenchLib_CSourceModelReader.h"
#include "AssetWorkbenchLib_SChainOptions.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchBoneAuthoring.h"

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

typedef CRigSurfaceProbe::TPoint TPoint;
typedef CRigSurfaceProbe::TVector TVector;
typedef CRigSurfaceProbe::TFitter TFitter;
typedef CRigSurfaceProbe::TRay TRay;

/** The direct children of a node (GetNrOfChildNodes() counts all below it) */
UInt32
ChildCount( const CORE::CDataNode* node )
{
    UInt32 count = 0;
    for ( const CORE::CDataNode* child = GUCEF_NULL != node ? node->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != child; child = child->GetNext() )
        ++count;
    return count;
}

bool
Near( Float64 a, Float64 b, Float64 tolerance )
{
    return fabs( a - b ) <= tolerance;
}

/** The bind position of a bone of the scene; NaN-free zero for an unknown bone */
TPoint
JointAt( const ASSETCONVERTER::CAssetScene& scene, const char* name )
{
    CRigEditOperations::TMatrix bind;
    if ( !CRigEditOperations::GetBindWorld( scene, name, bind ) )
        return TPoint( 1e9, 1e9, 1e9 );
    return TPoint( bind( 0, 3 ), bind( 1, 3 ), bind( 2, 3 ) );
}

/** The joint of the skin a vertex of the tube has its largest weight on, by name */
CORE::CString
StrongestBoneOf( const ASSETCONVERTER::CAssetScene& scene, UInt32 vertex )
{
    const ASSETCONVERTER::CAssetSubMesh& subMesh = scene.m_meshes[ 0 ].subMeshes[ 0 ];
    if ( !subMesh.IsSkinned() || scene.m_skins.empty() )
        return CORE::CString::Empty;
    const UInt32 influences = subMesh.m_influencesPerVertex;
    Float32 best = -1.0f;
    UInt32 joint = 0;
    for ( UInt32 k=0; k<influences; ++k )
    {
        if ( subMesh.m_weights[ (size_t) vertex * influences + k ] > best )
        {
            best = subMesh.m_weights[ (size_t) vertex * influences + k ];
            joint = subMesh.m_joints[ (size_t) vertex * influences + k ];
        }
    }
    return scene.m_nodes[ scene.m_skins[ 0 ].joints[ joint ] ].name;
}

/** A chain of two joints straight up from 'y' */
CORE::CDataNode
ChainUp( const CORE::CString& attach, Float32 y )
{
    CORE::CString::StringVector names;
    names.push_back( "Tail_01" );
    names.push_back( "Tail_02" );
    CRigEditOperations::TMatrixVector binds;
    binds.push_back( CRigEditOperations::MakeBind( TPoint( 0.0, y, 0.0 ), TVector( 0.0, 1.0, 0.0 ), TVector( 0.0, 0.0, 1.0 ) ) );
    binds.push_back( CRigEditOperations::MakeBind( TPoint( 0.0, y + 0.6, 0.0 ), TVector( 0.0, 1.0, 0.0 ), TVector( 0.0, 0.0, 1.0 ) ) );
    const Float64 tip[ 3 ] = { 0.0, 3.0, 0.0 };
    return CRigEditOperations::MakeAddChain( attach, names, binds, CRigEditOperations::ChainRole, tip, 2, "even" );
}

/** Adds a mesh of 'triangles' triangles of their own vertices at the origin to a new node of the scene at the height; all influences are on the joint */
UInt32
AddTriangles( ASSETCONVERTER::CAssetScene& scene, const char* name, Int32 parent, Float32 height, UInt32 triangles, Int32 materialIndex, Int32 skin, UInt32 joint )
{
    ASSETCONVERTER::CAssetSubMesh subMesh;
    const Float32 corners[ 9 ] = { 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f };
    for ( UInt32 v=0; v<triangles*3; ++v )
    {
        subMesh.m_positions.insert( subMesh.m_positions.end(), corners + ( v % 3 ) * 3, corners + ( v % 3 ) * 3 + 3 );
        subMesh.m_indices.push_back( v );
        if ( skin >= 0 )
        {
            subMesh.m_joints.push_back( joint );
            subMesh.m_weights.push_back( 1.0f );
        }
    }
    subMesh.m_influencesPerVertex = skin >= 0 ? 1 : 0;
    subMesh.m_materialIndex = materialIndex;
    ASSETCONVERTER::CAssetMesh mesh;
    mesh.name = name;
    mesh.subMeshes.push_back( subMesh );
    scene.m_meshes.push_back( mesh );
    const UInt32 node = scene.AddNode( name, parent );
    scene.m_nodes[ node ].transform.position.y = height;
    scene.m_nodes[ node ].mesh = (Int32) scene.m_meshes.size() - 1;
    scene.m_nodes[ node ].skin = skin;
    return node;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestSurfaceProbe( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Bone authoring: the surface probe picks the tube, places a joint in the middle of its volume, finds the outward normal of the nearest point and fits a chain along the centre line" )
    try
    {
        ASSETCONVERTER::CAssetScene scene;
        BuildTestTubeScene( scene, true );
        CRigSurfaceProbe probe;
        CORE::CString problem;
        ASSERT_FALSE( probe.IsBuilt() );
        ASSERT_TRUE( probe.Build( scene, problem ) && probe.IsBuilt() );
        // the tube welds into one closed surface: 24 x 31 ring vertices and the two centres
        ASSERT_TRUE( 24 * 31 + 2 == probe.GetWeldedVertexCount() && 24 * 30 * 2 + 48 == probe.GetTriangleCount() );
        ASSERT_TRUE( probe.GetSize() > 3.0 && probe.GetSize() < 3.1 );

        // a ray from the side hits the wall, the normal faces the ray
        TRay ray;
        ASSERT_TRUE( TRay::TryFromPoints( TPoint( 2.0, 1.5, 0.0 ), TPoint( 0.0, 1.5, 0.0 ), ray ) );
        TPoint point;
        TVector normal;
        ASSERT_TRUE( probe.Pick( ray, point, normal ) );
        ASSERT_TRUE( Near( point.x, 0.25, 0.01 ) && Near( point.y, 1.5, 1e-6 ) && normal.x > 0.99 );
        ASSERT_FALSE( TRay::TryFromPoints( TPoint( 2.0, 5.0, 0.0 ), TPoint( 0.0, 5.0, 0.0 ), ray ) && probe.Pick( ray, point, normal ) );

        // the joint under the click lies on the axis, the local radius is the tube's
        TPoint joint;
        Float64 radius = 0.0;
        ASSERT_TRUE( probe.Pick( TRay( TPoint( 0.0, 1.2, 2.0 ), TFitter::TDirection( TVector( 0.0, 0.0, -1.0 ) ) ), point, normal ) );
        ASSERT_TRUE( probe.PlaceJoint( point, normal, TPoint( 0.0, 0.0, 0.0 ), joint, radius ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Probe test: click " << point.x << ", " << point.y << ", " << point.z << " normal " << normal.x << ", " << normal.y << ", " << normal.z
            << "; joint " << joint.x << ", " << joint.y << ", " << joint.z << " radius " << radius );
        // the facets of the 24-sided tube tilt the chord a little: within a fifth of the radius of the axis
        ASSERT_TRUE( Near( joint.x, 0.0, 0.05 ) && Near( joint.y, 1.2, 0.01 ) && Near( joint.z, 0.0, 0.05 ) && Near( radius, 0.25, 0.02 ) );
        ASSERT_TRUE( probe.IsInside( joint ) && !probe.IsInside( TPoint( 1.0, 1.0, 1.0 ) ) );

        // the point of the surface nearest to one outside it, with the normal out of the tube; also from inside
        ASSERT_TRUE( probe.GetNearestSurfacePoint( TPoint( 0.0, 2.2, 0.6 ), point, normal ) );
        ASSERT_TRUE( Near( point.z, 0.25, 0.01 ) && Near( point.y, 2.2, 1e-6 ) && normal.z > 0.95 );
        ASSERT_TRUE( probe.GetNearestSurfacePoint( TPoint( 0.0, 2.9, 0.0 ), point, normal ) );
        ASSERT_TRUE( Near( point.y, 3.0, 1e-6 ) && normal.y > 0.99 );

        // the chain from the joint at 1 to the top: N + 1 joints on the axis, the last at the tip, the frames along +Y
        TFitter::SParameters parameters;
        parameters.attachJoint = TPoint( 0.0, 1.0, 0.0 );
        parameters.tip = TPoint( 0.0, 3.0, 0.0 );
        parameters.boneCount = 4;
        parameters.spacing = TFitter::SPACING_EVEN;
        TFitter::SResult fit;
        ASSERT_TRUE( TFitter::FITSTATUS_OK == probe.FitChain( parameters, fit ) && 5 == fit.joints.size() );
        for ( size_t i=1; i<fit.joints.size(); ++i )
        {
            ASSERT_TRUE( Near( fit.joints[ i ].x, 0.0, 0.03 ) && Near( fit.joints[ i ].z, 0.0, 0.03 ) );
            ASSERT_TRUE( fit.joints[ i ].y > fit.joints[ i - 1 ].y );
        }
        ASSERT_TRUE( Near( fit.joints.back().y, 3.0, 0.02 ) && Near( fit.length, 2.0, 0.05 ) );
        CRigEditOperations::TMatrixVector binds;
        CRigEditOperations::GetChainBinds( fit, binds );
        ASSERT_TRUE( 4 == binds.size() );
        for ( size_t i=0; i+1<binds.size(); ++i )
            ASSERT_TRUE( binds[ i ]( 1, 1 ) > 0.99f && Near( binds[ i ]( 1, 3 ), fit.joints[ i + 1 ].y, 1e-4 ) );

        // a probe of a scene without triangles is not made
        ASSETCONVERTER::CAssetScene empty;
        BuildTestRigScene( empty );
        CRigSurfaceProbe none;
        ASSERT_FALSE( none.Build( empty, problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() && !none.IsBuilt() );
        TFitter::SResult unfitted;
        ASSERT_TRUE( TFitter::FITSTATUS_NOT_PREPARED == none.FitChain( parameters, unfitted ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestOperations( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Bone authoring: the operations of the bone tools, their names, the joints below a joint, the meshes automatic weights solve, and the chain options" )
    try
    {
        ASSETCONVERTER::CAssetScene scene;
        BuildTestTubeScene( scene, true );
        CORE::CString::StringVector names;
        CRigEditOperations::GetDescendantJoints( scene, "Bone0", names );
        ASSERT_TRUE( 2 == names.size() && "Bone1" == names[ 0 ] && "Bone2" == names[ 1 ] );
        CRigEditOperations::GetChildJoints( scene, "Bone0", names );
        ASSERT_TRUE( 1 == names.size() && "Bone1" == names[ 0 ] );
        CRigEditOperations::GetDescendantJoints( scene, "Bone2", names );
        ASSERT_TRUE( names.empty() );
        ASSERT_TRUE( 0 == CRigEditOperations::FindSkinOf( scene, scene.FindNode( "Bone1" ) ) && -1 == CRigEditOperations::FindSkinOf( scene, scene.FindNode( "TubeMesh" ) ) );
        ASSERT_TRUE( "Bone1_2" == CRigEditOperations::MakeUniqueName( scene, "Bone1" ) && "Spine" == CRigEditOperations::MakeUniqueName( scene, "Spine" ) );

        // chain names start at _01; a taken prefix gets a number
        CRigEditOperations::MakeChainNames( scene, "Bone", 3, names );
        ASSERT_TRUE( 3 == names.size() && "Bone_01" == names[ 0 ] && "Bone_03" == names[ 2 ] );
        CRigEditOperations::MakeChainNames( scene, "Tail", 12, names );
        ASSERT_TRUE( "Tail_09" == names[ 8 ] && "Tail_10" == names[ 9 ] );
        ASSETCONVERTER::CAssetScene taken = scene;
        taken.AddNode( "Tail_02", -1 );
        CRigEditOperations::MakeChainNames( taken, "Tail", 3, names );
        ASSERT_TRUE( "Tail2_01" == names[ 0 ] );

        // the binds: the bind of a joint is the inverse of its inverse bind matrix
        CRigEditOperations::TMatrix bind;
        ASSERT_TRUE( CRigEditOperations::GetBindWorld( scene, "Bone2", bind ) && Near( bind( 1, 3 ), 2.0, 1e-5 ) );
        ASSERT_FALSE( CRigEditOperations::GetBindWorld( scene, "NoSuchBone", bind ) );
        bind = CRigEditOperations::MakeBind( TPoint( 1.0, 2.0, 3.0 ), TVector( 0.0, 0.0, 2.0 ), TVector( 0.0, 0.0, 1.0 ) );
        ASSERT_TRUE( Near( bind( 2, 1 ), 1.0, 1e-6 ) && Near( bind( 0, 3 ), 1.0, 1e-6 ) && Near( bind( 2, 3 ), 3.0, 1e-6 ) );
        ASSERT_TRUE( Near( bind( 0, 2 ) * bind( 0, 1 ) + bind( 1, 2 ) * bind( 1, 1 ) + bind( 2, 2 ) * bind( 2, 1 ), 0.0, 1e-6 ) );

        // the operations as the document reads them
        CORE::CDataNode op = CRigEditOperations::MakeInsertBone( "Bone1", 0.5f, "Bone1_split", "Bone2" );
        ASSERT_TRUE( ASSETCONVERTER::CRigEditDocument::OpInsertBone == op.GetAttributeValue( "op" ).AsString() && "Bone2" == op.GetAttributeValue( "child" ).AsString() );
        op = CRigEditOperations::MakeDeleteBone( "Bone2", CORE::CString::Empty, CORE::CString::Empty );
        ASSERT_TRUE( "parent" == op.GetAttributeValue( "weightsTo" ).AsString() );
        op = CRigEditOperations::MakeMirrorBones( names, true );
        ASSERT_TRUE( "x=0" == op.GetAttributeValue( "plane" ).AsString() && GUCEF_NULL != op.FindChild( "bones" ) && 3 == ChildCount( op.FindChild( "bones" ) ) );
        op = ChainUp( "Bone1", 2.0f );
        ASSERT_TRUE( 2 == ChildCount( op.FindChild( "joints" ) ) && 3 == ChildCount( op.FindChild( "tip" ) ) && 2 == op.GetAttributeValue( "count" ).AsUInt32( 0 ) );

        // the submeshes automatic weights work on: those of the skin, and those no skin skins yet
        GUCEF::vector< UInt32 > meshes, subMeshes;
        CRigEditOperations::GetWeightedSubMeshes( scene, 0, meshes, subMeshes );
        ASSERT_TRUE( 1 == meshes.size() && 0 == meshes[ 0 ] && 0 == subMeshes[ 0 ] );
        ASSETCONVERTER::CAssetScene unrigged;
        BuildTestTubeScene( unrigged, false );
        CRigEditOperations::GetWeightedSubMeshes( unrigged, 0, meshes, subMeshes );
        ASSERT_TRUE( 1 == meshes.size() );

        // the chain options keep their range
        SChainOptions options;
        ASSERT_TRUE( 10 == options.boneCount && options.tapered && !options.replaceDescendants && options.autoWeights && "Tail" == options.name );
        options.boneCount = 1;
        options.name.Clear();
        options.Clamp();
        ASSERT_TRUE( 2 == options.boneCount && "Tail" == options.name );
        options.boneCount = 500;
        options.Clamp();
        ASSERT_TRUE( 64 == options.boneCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestHistoryGroups( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Bone authoring: a step of several operations (replace a chain: deleteBone to the nearest new bone, then addChain) applies with one applier and undoes and redoes whole; weight sets are kept under the id of their operation and only those of applied operations are saved" )
    try
    {
        ASSETCONVERTER::CAssetScene base;
        BuildTestTubeScene( base, true );
        ASSETCONVERTER::CRigEditDocument document;
        document.SetAsset( "tube.gltf" );
        document.SetBase( base, "", 0 );
        CRigEditHistory history;
        ASSETCONVERTER::CAssetScene scene;
        CORE::CString problem;
        ASSERT_TRUE( history.Reset( base, document, scene, problem ) );
        // the vertex at the top of the tube is weighted to Bone2
        const UInt32 top = 24 * 31 + 1;
        ASSERT_TRUE( "Bone2" == StrongestBoneOf( scene, top ) );

        // replace Bone2 by a chain from Bone1: the weights of Bone2 go to the nearest new bone
        CRigEditHistory::TOperationVector operations;
        operations.push_back( CRigEditOperations::MakeDeleteBone( "Bone2", "nearestNew", CORE::CString::Empty ) );
        operations.push_back( ChainUp( "Bone1", 2.0f ) );
        CORE::CString message;
        ASSERT_TRUE( history.CommitGroup( operations, CRigEditHistory::TWeightSetPtrVector(), scene, message ) );
        ASSERT_TRUE( 2 == history.GetCursor() && scene.FindNode( "Bone2" ) < 0 && scene.FindNode( "Tail_02" ) >= 0 );
        ASSERT_TRUE( Near( JointAt( scene, "Tail_02" ).y, 2.6, 1e-4 ) );
        const CORE::CString nearest = StrongestBoneOf( scene, top );
        ASSERT_TRUE( 0 == nearest.HasSubstr( "Tail_" ) );
        const CORE::CString group = history.GetOperation( 0 )->GetAttributeValue( "group" ).AsString();
        ASSERT_TRUE( "1" == group && group == history.GetOperation( 1 )->GetAttributeValue( "group" ).AsString() );

        // one undo takes the step back, one redo brings it again
        ASSERT_TRUE( history.Undo( scene ) && 0 == history.GetCursor() && scene.FindNode( "Bone2" ) >= 0 && scene.FindNode( "Tail_01" ) < 0 );
        ASSERT_TRUE( "Bone2" == StrongestBoneOf( scene, top ) );
        ASSERT_TRUE( history.Redo( scene ) && 2 == history.GetCursor() && nearest == StrongestBoneOf( scene, top ) );

        // a step that the applier skips in part is not kept at all
        operations.clear();
        operations.push_back( CRigEditOperations::MakeRenameBone( "Tail_01", "Neck" ) );
        operations.push_back( CRigEditOperations::MakeDeleteBone( "NoSuchBone", "parent", CORE::CString::Empty ) );
        ASSERT_FALSE( history.CommitGroup( operations, CRigEditHistory::TWeightSetPtrVector(), scene, message ) );
        ASSERT_TRUE( !message.IsNULLOrEmpty() && 2 == history.GetOperationCount() && scene.FindNode( "Tail_01" ) >= 0 && scene.FindNode( "Neck" ) < 0 );

        // a weight set goes with its operation: the top vertex on Tail_01
        ASSETCONVERTER::CRigEditWeightSet set;
        set.mesh = 0;
        set.subMesh = 0;
        set.influences = 1;
        set.vertices.push_back( top );
        set.joints.push_back( 0 );
        set.weights.push_back( 1.0f );
        set.boneTable.push_back( "Tail_01" );
        CORE::CString::StringVector targets;
        targets.push_back( "Tail_01" );
        operations.clear();
        operations.push_back( CRigEditOperations::MakeAutoWeights( 0, 0, targets, "Bone1", ASSETCONVERTER::SSkinWeightProblem::SParameters() ) );
        CRigEditHistory::TWeightSetPtrVector sets;
        sets.push_back( &set );
        ASSERT_TRUE( history.CommitGroup( operations, sets, scene, message ) );
        ASSERT_TRUE( 3 == history.GetCursor() && "w3" == history.GetOperation( 2 )->GetAttributeValue( "result" ).AsString() );
        ASSERT_TRUE( "Tail_01" == StrongestBoneOf( scene, top ) );
        history.GetDocument( document );
        ASSETCONVERTER::CRigEditWeightSet read;
        ASSERT_TRUE( document.GetWeightSet( "w3", read, problem ) && 1 == read.GetVertexCount() );

        // undone and replaced by another operation: its set is not in the document any more
        ASSERT_TRUE( history.Undo( scene ) && nearest == StrongestBoneOf( scene, top ) );
        ASSERT_TRUE( history.Commit( CRigEditOperations::MakeRenameBone( "Tail_02", "TailEnd" ), scene, message ) );
        history.GetDocument( document );
        ASSERT_FALSE( document.GetWeightSet( "w3", read, problem ) );
        ASSERT_TRUE( 3 == document.GetOperationCount() );

        // the document of the steps applies to a fresh base as one run of the converter: the same scene
        CRigEditHistory again;
        ASSETCONVERTER::CAssetScene reloaded;
        ASSERT_TRUE( again.Reset( base, document, reloaded, problem ) && 3 == again.GetCursor() );
        ASSERT_TRUE( reloaded.FindNode( "TailEnd" ) >= 0 && reloaded.FindNode( "Bone2" ) < 0 );
        ASSERT_TRUE( ( "Tail_02" == nearest ? CORE::CString( "TailEnd" ) : nearest ) == StrongestBoneOf( reloaded, top ) );

        // groups across the checkpoint interval: an undo always lands before a whole group
        for ( UInt32 i=0; i<14; ++i )
            ASSERT_TRUE( again.Commit( CRigEditOperations::MakeRenameBone( 0 == i % 2 ? "Tail_01" : "Spine", 0 == i % 2 ? "Spine" : "Tail_01" ), reloaded, message ) );
        ASSERT_TRUE( 17 == again.GetCursor() );
        operations.clear();
        operations.push_back( CRigEditOperations::MakeRenameBone( "Tail_01", "A" ) );
        operations.push_back( CRigEditOperations::MakeRenameBone( "A", "B" ) );
        operations.push_back( CRigEditOperations::MakeRenameBone( "B", "C" ) );
        ASSERT_TRUE( again.CommitGroup( operations, CRigEditHistory::TWeightSetPtrVector(), reloaded, message ) && 20 == again.GetCursor() );
        ASSERT_TRUE( again.Commit( CRigEditOperations::MakeRenameBone( "C", "D" ), reloaded, message ) && 21 == again.GetCursor() );
        ASSERT_TRUE( again.Undo( reloaded ) && 20 == again.GetCursor() && reloaded.FindNode( "C" ) >= 0 );
        ASSERT_TRUE( again.Undo( reloaded ) && 17 == again.GetCursor() && reloaded.FindNode( "Tail_01" ) >= 0 && reloaded.FindNode( "A" ) < 0 );
        ASSERT_TRUE( again.Redo( reloaded ) && 20 == again.GetCursor() && reloaded.FindNode( "C" ) >= 0 );
        // read again: the ranges of the reset never split the group
        again.GetDocument( document );
        CRigEditHistory third;
        ASSERT_TRUE( third.Reset( base, document, reloaded, problem ) && 20 == third.GetCursor() && reloaded.FindNode( "C" ) >= 0 );
        ASSERT_TRUE( third.Undo( reloaded ) && 17 == third.GetCursor() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestModelAsOneMesh( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "A scene as one mesh: static meshes are merged per material at their places, the skin with the most vertices moves the mesh, what another skin or a joint moves follows the joints of that skin, and there is a mesh per level of detail" )
    try
    {
        ASSETCONVERTER::CAssetScene still;
        AddTriangles( still, "A", -1, 0.0f, 1, 0, -1, 0 );
        AddTriangles( still, "B", -1, 5.0f, 2, 0, -1, 0 );
        AddTriangles( still, "C", -1, 7.0f, 1, 1, -1, 0 );
        CSourceModelReader::MakeOneMesh( still );
        ASSERT_TRUE( 1 == still.m_meshes.size() && 2 == still.m_meshes[ 0 ].subMeshes.size() );
        ASSERT_TRUE( 9 == still.m_meshes[ 0 ].subMeshes[ 0 ].GetVertexCount() && 3 == still.m_meshes[ 0 ].subMeshes[ 1 ].GetVertexCount() );
        ASSERT_TRUE( Near( still.m_meshes[ 0 ].subMeshes[ 0 ].m_positions[ 1 ], 0.0, 1e-5 ) && Near( still.m_meshes[ 0 ].subMeshes[ 0 ].m_positions[ 10 ], 5.0, 1e-5 ) );
        ASSERT_TRUE( 3 == still.m_meshes[ 0 ].subMeshes[ 0 ].m_indices[ 3 ] && Near( still.m_meshes[ 0 ].subMeshes[ 1 ].m_positions[ 1 ], 7.0, 1e-5 ) );
        const Int32 stillNode = still.FindNode( "Model" );
        ASSERT_TRUE( stillNode >= 0 && 0 == still.m_nodes[ stillNode ].mesh && still.m_nodes[ stillNode ].skin < 0 );

        // an arm at height 1 on a root; the second skin has the same joints the other way round
        ASSETCONVERTER::CAssetScene rigged;
        const UInt32 root = rigged.AddNode( "Root", -1 );
        const UInt32 arm = rigged.AddNode( "Arm", (Int32) root );
        rigged.m_nodes[ arm ].transform.position.y = 1.0f;
        for ( UInt32 s=0; s<2; ++s )
        {
            ASSETCONVERTER::CAssetSkin skin;
            skin.joints.push_back( 0 == s ? root : arm );
            skin.joints.push_back( 0 == s ? arm : root );
            for ( size_t j=0; j<skin.joints.size(); ++j )
                skin.inverseBindMatrices.push_back( ASSETCONVERTER::CSceneMath::Inverse( ASSETCONVERTER::CSceneMath::GetWorld( rigged, (Int32) skin.joints[ j ] ) ) );
            rigged.m_skins.push_back( skin );
        }
        AddTriangles( rigged, "Gloves", -1, 0.0f, 1, 1, 1, 0 );
        AddTriangles( rigged, "Body", -1, 0.0f, 3, 0, 0, 1 );
        const UInt32 hat = AddTriangles( rigged, "Hat", (Int32) arm, 2.0f, 1, 2, -1, 0 );
        const UInt32 farHat = AddTriangles( rigged, "HatFar", (Int32) arm, 2.0f, 5, 2, -1, 0 );
        ASSETCONVERTER::CAssetLodGroup levels;
        levels.m_name = "Hat";
        levels.AddLevel( hat, 0.5f );
        levels.AddLevel( farHat, 0.1f );
        rigged.m_lodGroups.push_back( levels );
        rigged.m_nodes[ hat ].lodGroup = 0;
        CSourceModelReader::MakeOneMesh( rigged );
        ASSERT_TRUE( 2 == rigged.m_meshes.size() && 3 == rigged.m_meshes[ 0 ].subMeshes.size() && 1 == rigged.m_lodGroups.size() && 2 == rigged.m_lodGroups[ 0 ].m_levels.size() );
        ASSERT_TRUE( Near( rigged.m_lodGroups[ 0 ].m_levels[ 1 ].screenRelativeHeight, 0.1, 1e-5 ) && 1 == rigged.m_nodes[ rigged.m_lodGroups[ 0 ].m_levels[ 1 ].node ].mesh );
        // what is in no group is in each level
        ASSERT_TRUE( 3 == rigged.m_meshes[ 1 ].subMeshes.size() && 9 == rigged.m_meshes[ 1 ].subMeshes[ 1 ].GetVertexCount() && 15 == rigged.m_meshes[ 1 ].subMeshes[ 2 ].GetVertexCount() );
        const Int32 node = rigged.FindNode( "Model" );
        ASSERT_TRUE( node >= 0 && 0 == rigged.m_nodes[ node ].skin );
        const ASSETCONVERTER::CAssetSubMesh& gloves = rigged.m_meshes[ 0 ].subMeshes[ 0 ];
        const ASSETCONVERTER::CAssetSubMesh& body = rigged.m_meshes[ 0 ].subMeshes[ 1 ];
        const ASSETCONVERTER::CAssetSubMesh& hatPart = rigged.m_meshes[ 0 ].subMeshes[ 2 ];
        // the arm is the first joint of the skin of the gloves and the second one of the skin of the mesh
        ASSERT_TRUE( gloves.IsSkinned() && 3 == gloves.GetVertexCount() && 1 == gloves.m_joints[ 0 ] && Near( gloves.m_positions[ 1 ], 0.0, 1e-5 ) );
        ASSERT_TRUE( 9 == body.GetVertexCount() && 1 == body.m_joints[ 0 ] );
        ASSERT_TRUE( hatPart.IsSkinned() && 3 == hatPart.GetVertexCount() && 1 == hatPart.m_joints[ 0 ] && Near( hatPart.m_weights[ 0 ], 1.0, 1e-5 ) && Near( hatPart.m_positions[ 1 ], 3.0, 1e-5 ) );
        size_t shown = 0;
        for ( size_t n=0; n<rigged.m_nodes.size(); ++n )
            shown += rigged.m_nodes[ n ].mesh >= 0 ? 1 : 0;
        ASSERT_TRUE( 2 == shown );

        ASSETCONVERTER::CAssetScene empty;
        CSourceModelReader::MakeOneMesh( empty );
        ASSERT_TRUE( empty.m_meshes.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchBoneAuthoringTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.BoneAuthoring" );

    TestSurfaceProbe();
    TestOperations();
    TestHistoryGroups();
    TestModelAsOneMesh();
}

/*-------------------------------------------------------------------------*/
