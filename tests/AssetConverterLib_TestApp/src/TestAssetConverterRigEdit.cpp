/*
 *  AssetConverterLib_TestApp: Test application for the asset converter library (AssetConverterLib)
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

#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef ASSETCONVERTERLIB_CBONENAMEMIRROR_H
#include "AssetConverterLib_CBoneNameMirror.h"
#define ASSETCONVERTERLIB_CBONENAMEMIRROR_H
#endif /* ASSETCONVERTERLIB_CBONENAMEMIRROR_H ? */

#ifndef ASSETCONVERTERLIB_CRIGMIRRORPLANE_H
#include "AssetConverterLib_CRigMirrorPlane.h"
#define ASSETCONVERTERLIB_CRIGMIRRORPLANE_H
#endif /* ASSETCONVERTERLIB_CRIGMIRRORPLANE_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetConverterRigEdit.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

MATH::TFloat32Matrix4D
Translation( Float32 x, Float32 y, Float32 z )
{
    return MATH::TFloat32Transform3D( MATH::TFloat32Transform3D::TPositionVector( x, y, z ), MATH::TFloat32Quaternion(), MATH::TFloat32Transform3D::TVector::One() ).ToMatrix();
}

void
AddRing( CAssetSubMesh& subMesh, Float32 x, Float32 y, Float32 z, bool alongY, UInt32 jointA, Float32 weightA, UInt32 jointB, Float32 weightB )
{
    const Float32 offsets[ 4 ][ 2 ] = { { 0.1f, 0.0f }, { -0.1f, 0.0f }, { 0.0f, 0.1f }, { 0.0f, -0.1f } };
    for ( UInt32 i=0; i<4; ++i )
    {
        subMesh.m_positions.push_back( x + offsets[ i ][ 0 ] );
        subMesh.m_positions.push_back( alongY ? y : y + offsets[ i ][ 1 ] );
        subMesh.m_positions.push_back( alongY ? z + offsets[ i ][ 1 ] : z );
        subMesh.m_joints.push_back( jointA );
        subMesh.m_weights.push_back( weightA );
        subMesh.m_joints.push_back( jointB );
        subMesh.m_weights.push_back( weightB );
    }
}

/**
 *  Two skinned tubes from the origin: one up along +Y (rings at y 0.25, 0.75, 1.25, 1.75: vertices 0-15) over
 *  Hips (0,0,0) - Spine (0,1,0) - Head (0,2,0), one back along -Z (rings at z -0.25 .. -1.75: vertices 16-31) over
 *  Hips - TailA (0,0,-1) - TailB (0,0,-2). Joints 0-4: Hips, Spine, Head, TailA, TailB. Two influences per vertex.
 */
void
BuildTwoTubeScene( CAssetScene& scene )
{
    scene = CAssetScene();
    scene.m_name = "tubes";
    const UInt32 body = scene.AddNode( "Body", -1 );
    const UInt32 hips = scene.AddNode( "Hips", -1 );
    const UInt32 spine = scene.AddNode( "Spine", (Int32) hips );
    const UInt32 head = scene.AddNode( "Head", (Int32) spine );
    const UInt32 tailA = scene.AddNode( "TailA", (Int32) hips );
    const UInt32 tailB = scene.AddNode( "TailB", (Int32) tailA );
    scene.m_nodes[ spine ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 1.0f, 0.0f );
    scene.m_nodes[ head ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 1.0f, 0.0f );
    scene.m_nodes[ tailA ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.0f, -1.0f );
    scene.m_nodes[ tailB ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.0f, -1.0f );

    CAssetSkin skin;
    skin.name = "Skeleton";
    skin.skeletonRoot = (Int32) hips;
    const UInt32 joints[ 5 ] = { hips, spine, head, tailA, tailB };
    for ( UInt32 j=0; j<5; ++j )
    {
        skin.joints.push_back( joints[ j ] );
        const MATH::TFloat32Vector3D t = scene.GetWorldMatrix( joints[ j ] ).GetTranslation();
        skin.inverseBindMatrices.push_back( Translation( -t.x, -t.y, -t.z ) );
    }
    scene.m_skins.push_back( skin );

    CAssetSubMesh subMesh;
    subMesh.m_influencesPerVertex = 2;
    AddRing( subMesh, 0.0f, 0.25f, 0.0f, true, 0, 1.0f, 0, 0.0f );
    AddRing( subMesh, 0.0f, 0.75f, 0.0f, true, 0, 1.0f, 0, 0.0f );
    AddRing( subMesh, 0.0f, 1.25f, 0.0f, true, 1, 1.0f, 0, 0.0f );
    AddRing( subMesh, 0.0f, 1.75f, 0.0f, true, 1, 0.5f, 2, 0.5f );
    AddRing( subMesh, 0.0f, 0.0f, -0.25f, false, 0, 1.0f, 0, 0.0f );
    AddRing( subMesh, 0.0f, 0.0f, -0.75f, false, 0, 0.5f, 3, 0.5f );
    AddRing( subMesh, 0.0f, 0.0f, -1.25f, false, 3, 1.0f, 0, 0.0f );
    AddRing( subMesh, 0.0f, 0.0f, -1.75f, false, 4, 1.0f, 0, 0.0f );
    CAssetMesh mesh;
    mesh.name = "Body";
    mesh.subMeshes.push_back( subMesh );
    scene.m_meshes.push_back( mesh );
    scene.m_nodes[ body ].mesh = 0;
    scene.m_nodes[ body ].skin = 0;
}

const CAssetSubMesh&
SubMesh( const CAssetScene& scene )
{
    return scene.m_meshes[ 0 ].subMeshes[ 0 ];
}

/** The weight of vertex v on the joint whose node has the name */
Float32
WeightOn( const CAssetScene& scene, UInt32 v, const char* name )
{
    const CAssetSubMesh& subMesh = SubMesh( scene );
    const CAssetSkin& skin = scene.m_skins[ 0 ];
    Float32 sum = 0.0f;
    for ( UInt32 k=0; k<subMesh.m_influencesPerVertex; ++k )
    {
        const size_t i = (size_t) v * subMesh.m_influencesPerVertex + k;
        if ( subMesh.m_weights[ i ] > 0.0f && subMesh.m_joints[ i ] < skin.joints.size() && scene.m_nodes[ skin.joints[ subMesh.m_joints[ i ] ] ].name == name )
            sum += subMesh.m_weights[ i ];
    }
    return sum;
}

/** Every joint index of the submesh is a joint of the skin and every vertex weighs 1 */
bool
SkinIsSound( const CAssetScene& scene )
{
    const CAssetSubMesh& subMesh = SubMesh( scene );
    const UInt32 influences = subMesh.m_influencesPerVertex;
    if ( subMesh.m_joints.size() != subMesh.m_weights.size() || subMesh.m_joints.size() != (size_t) subMesh.GetVertexCount() * influences )
        return false;
    if ( scene.m_skins[ 0 ].joints.size() != scene.m_skins[ 0 ].inverseBindMatrices.size() )
        return false;
    for ( UInt32 v=0; v<subMesh.GetVertexCount(); ++v )
    {
        Float32 sum = 0.0f;
        for ( UInt32 k=0; k<influences; ++k )
        {
            const size_t i = (size_t) v * influences + k;
            if ( subMesh.m_joints[ i ] >= scene.m_skins[ 0 ].joints.size() )
                return false;
            sum += subMesh.m_weights[ i ];
        }
        if ( !Near( 1.0f, sum, 1e-5f ) )
            return false;
    }
    return true;
}

MATH::TFloat32Vector3D
WorldOf( const CAssetScene& scene, const char* name )
{
    return scene.GetWorldMatrix( (UInt32) scene.FindNode( name ) ).GetTranslation();
}

bool
NearVector( const MATH::TFloat32Vector3D& v, Float32 x, Float32 y, Float32 z )
{
    return Near( v.x, x ) && Near( v.y, y ) && Near( v.z, z );
}

/** The bind of the joint (inverse of its inverse bind matrix) is where its node is */
bool
BindAgreesWithNode( const CAssetScene& scene, const char* name )
{
    const Int32 node = scene.FindNode( name );
    const CAssetSkin& skin = scene.m_skins[ 0 ];
    for ( size_t j=0; j<skin.joints.size(); ++j )
    {
        if ( (Int32) skin.joints[ j ] != node )
            continue;
        const MATH::TFloat32Matrix4D bind = skin.inverseBindMatrices[ j ].Inverse();
        const MATH::TFloat32Matrix4D world = scene.GetWorldMatrix( (UInt32) node );
        for ( UInt32 e=0; e<16; ++e )
            if ( !Near( bind.GetData()[ e ], world.GetData()[ e ] ) )
                return false;
        return true;
    }
    return false;
}

void
SetBind( CORE::CDataNode& op, Float32 x, Float32 y, Float32 z )
{
    MATH::TFloat32Transform3D transform;
    transform.position = MATH::TFloat32Transform3D::TPositionVector( x, y, z );
    CRigEditDocument::WriteTransform( transform, *op.AddChild( "bindWorld", GUCEF_DATATYPE_OBJECT ) );
}

void
AddChainJoint( CORE::CDataNode& op, const char* name, Float32 x, Float32 y, Float32 z )
{
    CORE::CDataNode* joints = op.FindOrAddChild( "joints", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* joint = joints->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    joint->SetAttribute( "name", name );
    SetBind( *joint, x, y, z );
}

/** Applies the document to the scene; the applier for its outcomes */
bool
ApplyDocument( const CRigEditDocument& document, CAssetScene& scene, CConversionReport& report, CRigEditApplier& applier, const CORE::CString& sha = CORE::CString::Empty )
{
    return applier.Apply( document, scene, report, sha );
}

bool
SameScenes( const CAssetScene& a, const CAssetScene& b )
{
    if ( a.m_nodes.size() != b.m_nodes.size() || a.m_skins.size() != b.m_skins.size() || a.m_rootNodes != b.m_rootNodes )
        return false;
    for ( size_t n=0; n<a.m_nodes.size(); ++n )
    {
        if ( a.m_nodes[ n ].name != b.m_nodes[ n ].name || a.m_nodes[ n ].parent != b.m_nodes[ n ].parent || a.m_nodes[ n ].children != b.m_nodes[ n ].children ||
             a.m_nodes[ n ].mesh != b.m_nodes[ n ].mesh || a.m_nodes[ n ].skin != b.m_nodes[ n ].skin )
            return false;
        if ( 0 != memcmp( a.m_nodes[ n ].transform.ToMatrix().GetData(), b.m_nodes[ n ].transform.ToMatrix().GetData(), 16 * sizeof( Float32 ) ) )
            return false;
    }
    for ( size_t s=0; s<a.m_skins.size(); ++s )
    {
        if ( a.m_skins[ s ].joints != b.m_skins[ s ].joints || a.m_skins[ s ].inverseBindMatrices.size() != b.m_skins[ s ].inverseBindMatrices.size() )
            return false;
        for ( size_t m=0; m<a.m_skins[ s ].inverseBindMatrices.size(); ++m )
            if ( 0 != memcmp( a.m_skins[ s ].inverseBindMatrices[ m ].GetData(), b.m_skins[ s ].inverseBindMatrices[ m ].GetData(), 16 * sizeof( Float32 ) ) )
                return false;
    }
    const CAssetSubMesh& x = SubMesh( a );
    const CAssetSubMesh& y = SubMesh( b );
    return x.m_influencesPerVertex == y.m_influencesPerVertex && x.m_joints == y.m_joints && x.m_weights.size() == y.m_weights.size() &&
           ( x.m_weights.empty() || 0 == memcmp( &x.m_weights[ 0 ], &y.m_weights[ 0 ], x.m_weights.size() * sizeof( Float32 ) ) );
}

/** The activity of the asset in the last run of the pipeline */
const CImportActivityEntry*
FindRunActivity( const CAssetPipeline& pipeline, const CORE::CString& assetPath )
{
    const CImportActivityLog::TEntryVector& entries = pipeline.GetLastRun().entries;
    for ( size_t i=0; i<entries.size(); ++i )
        if ( entries[ i ].assetPath == assetPath )
            return &entries[ i ];
    return GUCEF_NULL;
}

bool
RunManifest( const CORE::CString& manifestPath, CAssetPipeline& pipeline )
{
    CAssetPackManifest manifest;
    if ( !manifest.Load( manifestPath ) )
        return false;
    CConversionReport report;
    return pipeline.RunPack( manifest, CAssetPipelineOptions(), report );
}

/** Writes a text file at a VFS path below "work/" */
bool
WriteVfsText( const CORE::CString& vfsPath, const CORE::CString& text )
{
    if ( 0 != vfsPath.HasSubstr( "work/", true ) )
        return false;
    return WriteWorkFile( vfsPath.CutChars( 5, true ), text );
}

bool
RunManifestWithOptions( const CORE::CString& manifestPath, const CAssetPipelineOptions& options, CAssetPipeline& pipeline )
{
    CAssetPackManifest manifest;
    if ( !manifest.Load( manifestPath ) )
        return false;
    CConversionReport report;
    return pipeline.RunPack( manifest, options, report );
}

/** The placements of the authored inputs as the store gives them to the converter */
void
GetStorePlacements( CORE::CString::StringVector& placements )
{
    placements.clear();
    placements.push_back( "{stem}.rigedit.json" );
    placements.push_back( "{stem}.rigmap.json" );
    placements.push_back( "{stem}.authored-clips/{name}.gucanim" );
    placements.push_back( "{stem}.authored-clips/{name}.clip.json" );
    placements.push_back( "{stem}.material-params.json" );
    placements.push_back( "{stem}.replace/{name}.png" );
    placements.push_back( "{stem}.replace/{name}.ktx2" );
    placements.push_back( "{stem}.replace/{name}.glb" );
    placements.push_back( "{stem}.import.json" );
}

bool
WasImportedFor( const CAssetPipeline& pipeline, const CORE::CString& assetPath, TActivityReason reason )
{
    const CImportActivityEntry* activity = FindRunActivity( pipeline, assetPath );
    return GUCEF_NULL != activity && ACTIVITYACTION_IMPORTED == activity->action && reason == activity->reason;
}

bool
WasCached( const CAssetPipeline& pipeline, const CORE::CString& assetPath )
{
    const CImportActivityEntry* activity = FindRunActivity( pipeline, assetPath );
    return GUCEF_NULL != activity && ACTIVITYACTION_CACHED == activity->action;
}

bool
HasPlugin( const CAssetCacheEntry& entry, const CORE::CString& key )
{
    return entry.m_plugins.end() != entry.m_plugins.find( key );
}

/** The rig edit document of the pipeline tests: a spine on a new root and a two-bone tail chain, and one operation that is skipped */
void
BuildPipelineDocument( CRigEditDocument& document, bool withSkipped )
{
    document.Clear();
    document.SetAsset( "props/rock.stub" );
    CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpAddBone );
    op->SetAttribute( "name", "Spine" );
    op->SetAttribute( "role", "body.spine" );
    SetBind( *op, 0.0f, 0.5f, 0.0f );
    op = document.AddOperation( CRigEditDocument::OpAddChain );
    op->SetAttribute( "attach", "Spine" );
    op->SetAttribute( "role", "serpent.chain" );
    AddChainJoint( *op, "Tail_01", 0.0f, 0.5f, -0.5f );
    AddChainJoint( *op, "Tail_02", 0.0f, 0.5f, -1.0f );
    if ( withSkipped )
    {
        op = document.AddOperation( CRigEditDocument::OpDeleteBone );
        op->SetAttribute( "bone", "NoSuchBone" );
    }
}

/** Why a conversion of the pack would import the asset (its plan); ACTIVITYREASON_UNCHANGED when it would not */
TActivityReason
PlannedReason( const CORE::CString& manifestPath, const CORE::CString& assetPath )
{
    CAssetPackManifest manifest;
    CAssetPackPlan plan;
    CAssetPipeline pipeline;
    if ( !manifest.Load( manifestPath ) || !pipeline.PlanPack( manifest, CAssetPipelineOptions(), plan ) )
        return ACTIVITYREASON_COUNT;
    const CAssetPlanEntry* entry = plan.FindEntry( assetPath );
    if ( GUCEF_NULL == entry )
        return ACTIVITYREASON_COUNT;
    return PLANACTION_IMPORT == entry->action ? entry->reason : ACTIVITYREASON_UNCHANGED;
}

bool
HasLossyItemOf( const CORE::CDataNode& sidecar, const char* source )
{
    const CORE::CDataNode* lossy = sidecar.FindChild( "lossySteps" );
    if ( GUCEF_NULL == lossy )
        return false;
    for ( const CORE::CDataNode* item = lossy->GetFirstChild(); GUCEF_NULL != item; item = item->GetNext() )
        if ( item->GetAttributeValueOrChildValueByName( "source" ).AsString() == source )
            return true;
    return false;
}

bool
HasText( const CORE::CString::StringVector& list, const CORE::CString& text )
{
    for ( size_t i=0; i<list.size(); ++i )
        if ( list[ i ] == text )
            return true;
    return false;
}

UInt32
CountOutcomes( const CRigEditApplier& applier, const char* outcome )
{
    UInt32 count = 0;
    for ( const CORE::CDataNode* entry = applier.GetOutcomes().GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        if ( entry->GetAttributeValueOrChildValueByName( "outcome" ).AsString() == outcome )
            ++count;
    return count;
}

/**
 *  A strip of quads from x = -1.2 to 1.2 at y 0.9 / 1.1 (columns 0-6, vertex = column * 2 + row) over Hips (0,0,0) -
 *  Spine (0,1,0) and a left arm only: Arm_L (0.3,1,0), its length along its local Y, twisted, and Hand_L (0.9,1,0).
 *  Weights: columns 0-2 Spine; 3 (x = 0) Spine and Arm_L half; 4 Arm_L 0.75; 5 Arm_L and Hand_L half; 6 Hand_L.
 */
void
BuildArmScene( CAssetScene& scene )
{
    scene = CAssetScene();
    scene.m_name = "arms";
    const UInt32 body = scene.AddNode( "Body", -1 );
    const UInt32 hips = scene.AddNode( "Hips", -1 );
    const UInt32 spine = scene.AddNode( "Spine", (Int32) hips );
    const UInt32 arm = scene.AddNode( "Arm_L", (Int32) spine );
    const UInt32 hand = scene.AddNode( "Hand_L", (Int32) arm );
    scene.m_nodes[ spine ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 1.0f, 0.0f );
    scene.m_nodes[ arm ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.3f, 0.0f, 0.0f );
    // -90 degrees about Z (local Y to +X), then 30 degrees about the own Y
    scene.m_nodes[ arm ].transform.rotation = MATH::TFloat32Quaternion::FromXYZW( 0.18301270f, 0.18301270f, -0.68301270f, 0.68301270f );
    scene.m_nodes[ hand ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.6f, 0.0f );
    scene.m_nodes[ hand ].transform.rotation = MATH::TFloat32Quaternion::FromXYZW( 0.25881905f, 0.0f, 0.0f, 0.96592583f );

    CAssetSkin skin;
    skin.name = "Skeleton";
    skin.skeletonRoot = (Int32) hips;
    const UInt32 joints[ 4 ] = { hips, spine, arm, hand };
    for ( UInt32 j=0; j<4; ++j )
    {
        skin.joints.push_back( joints[ j ] );
        skin.inverseBindMatrices.push_back( scene.GetWorldMatrix( joints[ j ] ).Inverse() );
    }
    scene.m_skins.push_back( skin );

    const UInt32 jointA[ 7 ] = { 1, 1, 1, 1, 2, 2, 3 };
    const UInt32 jointB[ 7 ] = { 0, 0, 0, 2, 1, 3, 0 };
    const Float32 weightA[ 7 ] = { 1.0f, 1.0f, 1.0f, 0.5f, 0.75f, 0.5f, 1.0f };
    CAssetSubMesh subMesh;
    subMesh.m_influencesPerVertex = 2;
    for ( UInt32 c=0; c<7; ++c )
    {
        for ( UInt32 r=0; r<2; ++r )
        {
            subMesh.m_positions.push_back( -1.2f + 0.4f * (Float32) c );
            subMesh.m_positions.push_back( 0.9f + 0.2f * (Float32) r );
            subMesh.m_positions.push_back( 0.0f );
            subMesh.m_joints.push_back( jointA[ c ] );
            subMesh.m_weights.push_back( weightA[ c ] );
            subMesh.m_joints.push_back( jointB[ c ] );
            subMesh.m_weights.push_back( 1.0f - weightA[ c ] );
        }
    }
    for ( UInt32 c=0; c<6; ++c )
    {
        const UInt32 v = c * 2;
        const UInt32 corners[ 6 ] = { v, v+2, v+1, v+1, v+2, v+3 };
        for ( UInt32 i=0; i<6; ++i )
            subMesh.m_indices.push_back( corners[ i ] );
    }
    CAssetMesh mesh;
    mesh.name = "Body";
    mesh.subMeshes.push_back( subMesh );
    scene.m_meshes.push_back( mesh );
    scene.m_nodes[ body ].mesh = 0;
    scene.m_nodes[ body ].skin = 0;
}

CORE::CDataNode*
AddMirror( CRigEditDocument& document, const char* first, const char* second = GUCEF_NULL )
{
    CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpMirrorBones );
    CORE::CDataNode* bones = op->AddChild( "bones", GUCEF_DATATYPE_ARRAY );
    bones->AddValueAsChild( CORE::CVariant( CORE::CString( first ) ) );
    if ( GUCEF_NULL != second )
        bones->AddValueAsChild( CORE::CVariant( CORE::CString( second ) ) );
    return op;
}

MATH::TFloat32Matrix4D
BindOf( const CAssetScene& scene, const char* name )
{
    const Int32 node = scene.FindNode( name );
    const CAssetSkin& skin = scene.m_skins[ 0 ];
    for ( size_t j=0; j<skin.joints.size(); ++j )
        if ( (Int32) skin.joints[ j ] == node )
            return skin.inverseBindMatrices[ j ].Inverse();
    return MATH::TFloat32Matrix4D::Identity();
}

/** The bind of 'mirrored' is M B F of the bind of 'source' for the plane x = 0 and the flip axis, and it does not mirror */
bool
IsMirrorBind( const CAssetScene& scene, const char* source, const char* mirrored, UInt32 flipAxis )
{
    const MATH::TFloat32Matrix4D a = BindOf( scene, source );
    const MATH::TFloat32Matrix4D b = BindOf( scene, mirrored );
    for ( UInt32 r=0; r<3; ++r )
    {
        for ( UInt32 c=0; c<4; ++c )
        {
            Float32 expected = a( r, c );
            if ( 0 == r )
                expected = -expected;
            if ( c == flipAxis )
                expected = -expected;
            if ( !Near( expected, b( r, c ), 1e-5f ) )
                return false;
        }
    }
    const Float32 determinant = b( 0, 0 ) * ( b( 1, 1 ) * b( 2, 2 ) - b( 1, 2 ) * b( 2, 1 ) )
                              - b( 0, 1 ) * ( b( 1, 0 ) * b( 2, 2 ) - b( 1, 2 ) * b( 2, 0 ) )
                              + b( 0, 2 ) * ( b( 1, 0 ) * b( 2, 1 ) - b( 1, 1 ) * b( 2, 0 ) );
    const Int32 node = scene.FindNode( mirrored );
    const MATH::TFloat32Transform3D::TVector& s = scene.m_nodes[ node ].transform.scale;
    return Near( 1.0f, determinant, 1e-5f ) && s.x > 0.0f && s.y > 0.0f && s.z > 0.0f;
}

bool
SwapsTo( const char* name, TBoneNameRule rule, const char* expected )
{
    CORE::CString mirrored;
    CORE::CString back;
    if ( !CBoneNameMirror::Mirror( name, rule, mirrored ) || mirrored != expected || !CBoneNameMirror::Mirror( mirrored, rule, back ) )
        return false;
    return back == name;
}

bool
Unswapped( const char* name, TBoneNameRule rule = BONENAMERULE_AUTO )
{
    CORE::CString mirrored( "untouched" );
    return !CBoneNameMirror::Mirror( name, rule, mirrored ) && "untouched" == mirrored;
}

CORE::CString
MessageOf( const CRigEditApplier& applier, UInt32 id )
{
    for ( const CORE::CDataNode* entry = applier.GetOutcomes().GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        if ( entry->GetAttributeValueOrChildValueByName( "id" ).AsUInt32( 0 ) == id )
            return entry->GetAttributeValueOrChildValueByName( "message" ).AsString();
    return CORE::CString::Empty;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetConverterRigEditTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.RigEdit" );

    GUCEF_TESTFW_TESTCASE( "RemoveNodes: the joint indices of skinned submeshes follow the joints that remain, influences of a removed joint go and the vertex is normalised" )
    try
    {
        CAssetScene scene;
        BuildTwoTubeScene( scene );
        CAssetScene::TUInt32Set removed;
        removed.insert( (UInt32) scene.FindNode( "Head" ) );
        ASSERT_TRUE( 1 == scene.RemoveNodes( removed ) );
        ASSERT_TRUE( 4 == scene.m_skins[ 0 ].joints.size() );
        ASSERT_TRUE( SkinIsSound( scene ) );
        // TailA and TailB moved from joint 3 and 4 to 2 and 3: their vertices still name them
        ASSERT_TRUE( Near( 1.0f, WeightOn( scene, 24, "TailA" ) ) && Near( 1.0f, WeightOn( scene, 28, "TailB" ) ) );
        ASSERT_TRUE( Near( 0.5f, WeightOn( scene, 20, "TailA" ) ) && Near( 0.5f, WeightOn( scene, 20, "Hips" ) ) );
        // the top ring had half of its weight on Head: all of it is on Spine now
        ASSERT_TRUE( Near( 1.0f, WeightOn( scene, 12, "Spine" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Document: a saved document reads back the same through the VFS, unknown attributes of known operations are kept" )
    try
    {
        MakeWorkFolder( "rigedit" );
        CAssetScene scene;
        BuildTwoTubeScene( scene );
        CRigEditDocument document;
        document.SetAsset( "Species/Tubes.zip/tubes.glb" );
        document.SetBase( scene, "abc123", 0 );
        CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpAddBone );
        op->SetAttribute( "name", "Horn" );
        op->SetAttribute( "parent", "Head" );
        op->SetAttribute( "futureFlag", "kept" );
        op->AddChild( "futureBlock", GUCEF_DATATYPE_OBJECT )->SetAttribute( "x", (UInt32) 7 );
        SetBind( *op, 0.0f, 2.5f, 0.0f );
        ASSERT_TRUE( 1 == op->GetAttributeValueOrChildValueByName( "id" ).AsUInt32() );
        op = document.AddOperation( CRigEditDocument::OpSetWeights );
        op->SetAttribute( "result", "w2" );
        ASSERT_TRUE( 2 == op->GetAttributeValueOrChildValueByName( "id" ).AsUInt32() );
        CRigEditWeightSet set;
        set.influences = 1;
        set.vertices.push_back( 3 );
        set.joints.push_back( 0 );
        set.weights.push_back( 1.0f );
        set.boneTable.push_back( "Horn" );
        document.SetWeightSet( "w2", set );

        ASSERT_TRUE( document.Save( "work/rigedit/tubes.rigedit.json" ) );
        CRigEditDocument loaded;
        CORE::CString problem;
        ASSERT_TRUE( loaded.Load( "work/rigedit/tubes.rigedit.json", problem ) );
        ASSERT_TRUE( CCanonicalJson::ToJson( document.GetTree() ) == CCanonicalJson::ToJson( loaded.GetTree() ) );
        ASSERT_TRUE( 1 == loaded.GetVersion() && 2 == loaded.GetOperationCount() && "Species/Tubes.zip/tubes.glb" == loaded.GetAsset() );
        const CORE::CDataNode* first = loaded.GetOperation( 0 );
        ASSERT_TRUE( GUCEF_NULL != first && "kept" == first->GetAttributeValueOrChildValueByName( "futureFlag" ).AsString() );
        ASSERT_TRUE( GUCEF_NULL != first->FindChild( "futureBlock" ) && 7 == first->FindChild( "futureBlock" )->GetAttributeValueOrChildValueByName( "x" ).AsUInt32() );
        MATH::TFloat32Transform3D transform;
        ASSERT_TRUE( CRigEditDocument::ReadTransform( *first->FindChild( "bindWorld" ), transform ) && Near( 2.5f, transform.position.y ) );
        const CORE::CDataNode* base = loaded.GetBase();
        ASSERT_TRUE( GUCEF_NULL != base && "Skeleton" == base->GetAttributeValueOrChildValueByName( "skin" ).AsString() && 5 == base->GetAttributeValueOrChildValueByName( "jointCount" ).AsUInt32() );
        CRigEditWeightSet back;
        ASSERT_TRUE( loaded.GetWeightSet( "w2", back, problem ) && 1 == back.boneTable.size() && "Horn" == back.boneTable[ 0 ] && 3 == back.vertices[ 0 ] );
        ASSERT_FALSE( loaded.GetWeightSet( "w9", back, problem ) );

        ASSERT_TRUE( "intermediate/a/b/model.rigedit.json" == CRigEditDocument::GetDocumentPath( "intermediate/a/b/model.gltf" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Document: version 0 is upgraded, a newer version, another format and an unknown operation are refused" )
    try
    {
        CORE::CDataNode tree;
        ASSERT_TRUE( CCanonicalJson::Parse( "{ \"asset\": \"x.glb\", \"operations\": [ { \"op\": \"renameBone\", \"from\": \"A\", \"to\": \"B\" }, { \"id\": 5, \"op\": \"setRole\", \"bone\": \"B\", \"role\": \"r\" }, { \"op\": \"setRole\", \"bone\": \"B\", \"role\": \"s\" } ] }", tree ) );
        CRigEditDocument document;
        CORE::CString problem;
        ASSERT_TRUE( document.SetTree( tree, problem ) );
        ASSERT_TRUE( 1 == document.GetVersion() && CRigEditDocument::FormatName == document.GetTree().GetAttributeValueOrChildValueByName( "format" ).AsString() );
        ASSERT_TRUE( GUCEF_NULL != document.GetTree().FindChild( "space" ) );
        ASSERT_TRUE( 6 == document.GetOperation( 0 )->GetAttributeValueOrChildValueByName( "id" ).AsUInt32() );
        ASSERT_TRUE( 5 == document.GetOperation( 1 )->GetAttributeValueOrChildValueByName( "id" ).AsUInt32() );
        ASSERT_TRUE( 7 == document.GetOperation( 2 )->GetAttributeValueOrChildValueByName( "id" ).AsUInt32() );

        CORE::CDataNode newer;
        ASSERT_TRUE( CCanonicalJson::Parse( "{ \"format\": \"gucef.rigedit\", \"version\": 2, \"operations\": [] }", newer ) );
        ASSERT_FALSE( document.SetTree( newer, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "newer" ) >= 0 );
        ASSERT_TRUE( 3 == document.GetOperationCount() );   // unchanged

        CORE::CDataNode other;
        ASSERT_TRUE( CCanonicalJson::Parse( "{ \"format\": \"something.else\", \"version\": 1 }", other ) );
        ASSERT_FALSE( document.SetTree( other, problem ) );

        CORE::CDataNode unknown;
        ASSERT_TRUE( CCanonicalJson::Parse( "{ \"format\": \"gucef.rigedit\", \"version\": 1, \"operations\": [ { \"id\": 1, \"op\": \"explodeBone\" } ] }", unknown ) );
        ASSERT_FALSE( document.SetTree( unknown, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "explodeBone" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Document: base64 weight sets are byte-exact both ways, broken sets are refused" )
    try
    {
        CRigEditWeightSet set;
        set.mesh = 2;
        set.subMesh = 1;
        set.influences = 3;
        set.vertices.push_back( 0 );
        set.vertices.push_back( 4294967295u );
        const Float32 weights[ 6 ] = { 0.1f, 1.0f / 3.0f, 1e-38f, -0.0f, 123456.789f, 0.5f };
        const UInt16 joints[ 6 ] = { 0, 1, 2, 2, 1, 0 };
        for ( UInt32 i=0; i<6; ++i )
        {
            set.weights.push_back( weights[ i ] );
            set.joints.push_back( joints[ i ] );
        }
        set.boneTable.push_back( "A" );
        set.boneTable.push_back( "B" );
        set.boneTable.push_back( "C" );
        CRigEditDocument document;
        document.SetWeightSet( "w1", set );
        CORE::CDataNode reparsed;
        ASSERT_TRUE( CCanonicalJson::Parse( CCanonicalJson::ToJson( document.GetTree() ), reparsed ) );
        CRigEditDocument loaded;
        CORE::CString problem;
        ASSERT_TRUE( loaded.SetTree( reparsed, problem ) );
        CRigEditWeightSet back;
        ASSERT_TRUE( loaded.GetWeightSet( "w1", back, problem ) );
        ASSERT_TRUE( 2 == back.mesh && 1 == back.subMesh && 3 == back.influences && back.vertices == set.vertices && back.joints == set.joints && back.boneTable == set.boneTable );
        ASSERT_TRUE( 6 == back.weights.size() && 0 == memcmp( &back.weights[ 0 ], &set.weights[ 0 ], 6 * sizeof( Float32 ) ) );

        // the little-endian bytes themselves: 0x0201 is 01 02
        CRigEditWeightSet::TUInt16Vector small;
        small.push_back( 0x0201 );
        small.push_back( 0xFFFF );
        ASSERT_TRUE( CORE::Base64Encode( "\x01\x02\xFF\xFF", 4 ) == CRigEditWeightSet::EncodeUInt16( small ) );
        CRigEditWeightSet::TUInt16Vector decoded;
        ASSERT_TRUE( CRigEditWeightSet::DecodeUInt16( CRigEditWeightSet::EncodeUInt16( small ), decoded ) && decoded == small );

        // a joint index outside the bone table, a wrong array size, an unknown encoding
        CRigEditWeightSet broken = set;
        broken.joints[ 0 ] = 3;
        ASSERT_FALSE( broken.IsValid( problem ) );
        broken = set;
        broken.weights.pop_back();
        ASSERT_FALSE( broken.IsValid( problem ) );
        CORE::CDataNode node;
        set.Serialize( node );
        node.SetAttribute( "encoding", "json" );
        ASSERT_FALSE( back.Deserialize( node, problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Applier: addBone and addChain append joints whose bind and node agree, roles are collected, an existing name is a conflict" )
    try
    {
        CAssetScene scene;
        BuildTwoTubeScene( scene );
        CRigEditDocument document;
        CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpAddBone );
        op->SetAttribute( "name", "Horn" );
        op->SetAttribute( "parent", "Head" );
        op->SetAttribute( "role", "head.horn" );
        SetBind( *op, 0.0f, 2.5f, 0.0f );
        op = document.AddOperation( CRigEditDocument::OpAddChain );
        op->SetAttribute( "attach", "TailB" );
        op->SetAttribute( "role", "serpent.chain" );
        AddChainJoint( *op, "Tail_01", 0.0f, 0.0f, -2.5f );
        AddChainJoint( *op, "Tail_02", 0.0f, 0.0f, -3.0f );
        AddChainJoint( *op, "Tail_03", 0.0f, 0.0f, -3.5f );
        op = document.AddOperation( CRigEditDocument::OpAddBone );
        op->SetAttribute( "name", "Spine" );
        op->SetAttribute( "parent", "Hips" );
        SetBind( *op, 5.0f, 5.0f, 5.0f );
        op = document.AddOperation( CRigEditDocument::OpAddChain );
        op->SetAttribute( "attach", "Hips" );
        AddChainJoint( *op, "Fresh", 1.0f, 0.0f, 0.0f );
        AddChainJoint( *op, "TailA", 2.0f, 0.0f, 0.0f );

        CConversionReport report;
        CRigEditApplier applier;
        ASSERT_TRUE( ApplyDocument( document, scene, report, applier ) );
        ASSERT_TRUE( 2 == applier.GetAppliedCount() && 2 == applier.GetSkippedCount() && 2 == report.GetItemCount( REPORTITEM_SKIPPED ) );
        ASSERT_TRUE( 9 == scene.m_skins[ 0 ].joints.size() && 10 == scene.m_nodes.size() && scene.FindNode( "Fresh" ) < 0 );
        // existing joints keep their indices
        ASSERT_TRUE( (UInt32) scene.FindNode( "TailB" ) == scene.m_skins[ 0 ].joints[ 4 ] && (UInt32) scene.FindNode( "Horn" ) == scene.m_skins[ 0 ].joints[ 5 ] );
        ASSERT_TRUE( scene.m_nodes[ scene.FindNode( "Horn" ) ].parent == scene.FindNode( "Head" ) );
        ASSERT_TRUE( Near( 0.5f, scene.m_nodes[ scene.FindNode( "Horn" ) ].transform.position.y ) );
        ASSERT_TRUE( NearVector( WorldOf( scene, "Horn" ), 0.0f, 2.5f, 0.0f ) && NearVector( WorldOf( scene, "Tail_03" ), 0.0f, 0.0f, -3.5f ) );
        ASSERT_TRUE( scene.m_nodes[ scene.FindNode( "Tail_02" ) ].parent == scene.FindNode( "Tail_01" ) && scene.m_nodes[ scene.FindNode( "Tail_01" ) ].parent == scene.FindNode( "TailB" ) );
        ASSERT_TRUE( BindAgreesWithNode( scene, "Horn" ) && BindAgreesWithNode( scene, "Tail_03" ) );
        ASSERT_TRUE( NearVector( WorldOf( scene, "Spine" ), 0.0f, 1.0f, 0.0f ) );     // the conflict left it as it was
        ASSERT_TRUE( "head.horn" == applier.GetRoles().GetAttributeValue( "Horn" ).AsString() && "serpent.chain" == applier.GetRoles().GetAttributeValue( "Tail_02" ).AsString() );
        ASSERT_TRUE( SkinIsSound( scene ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Applier: insertBone splits the bone, the child keeps its world, vertices past the split go to the new bone" )
    try
    {
        CAssetScene scene;
        BuildTwoTubeScene( scene );
        CRigEditDocument document;
        CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpInsertBone );
        op->SetAttribute( "bone", "TailA" );
        op->SetAttribute( "at", 0.5f );
        op->SetAttribute( "name", "TailMid" );
        CConversionReport report;
        CRigEditApplier applier;
        ASSERT_TRUE( ApplyDocument( document, scene, report, applier ) && 1 == applier.GetAppliedCount() );
        ASSERT_TRUE( NearVector( WorldOf( scene, "TailMid" ), 0.0f, 0.0f, -1.5f ) && NearVector( WorldOf( scene, "TailB" ), 0.0f, 0.0f, -2.0f ) );
        ASSERT_TRUE( scene.m_nodes[ scene.FindNode( "TailB" ) ].parent == scene.FindNode( "TailMid" ) && scene.m_nodes[ scene.FindNode( "TailMid" ) ].parent == scene.FindNode( "TailA" ) );
        ASSERT_TRUE( BindAgreesWithNode( scene, "TailMid" ) && BindAgreesWithNode( scene, "TailB" ) );
        // the ring at z -1.25 lies before the split (t 0.25), the TailB ring is not TailA's
        ASSERT_TRUE( Near( 1.0f, WeightOn( scene, 24, "TailA" ) ) && Near( 1.0f, WeightOn( scene, 28, "TailB" ) ) );

        // a ring of TailA past the split moves with its weight unchanged
        BuildTwoTubeScene( scene );
        CAssetSubMesh& subMesh = scene.m_meshes[ 0 ].subMeshes[ 0 ];
        for ( UInt32 v=28; v<32; ++v )
            subMesh.m_joints[ v * 2 ] = 3;
        CRigEditApplier second;
        ASSERT_TRUE( ApplyDocument( document, scene, report, second ) );
        ASSERT_TRUE( Near( 1.0f, WeightOn( scene, 28, "TailMid" ) ) && Near( 1.0f, WeightOn( scene, 24, "TailA" ) ) );
        ASSERT_TRUE( Near( 0.5f, WeightOn( scene, 20, "TailA" ) ) && SkinIsSound( scene ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Applier: deleteBone re-parents the children with their world, moves the weights, and the skin indices follow" )
    try
    {
        // to the parent
        CAssetScene scene;
        BuildTwoTubeScene( scene );
        CRigEditDocument document;
        CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpDeleteBone );
        op->SetAttribute( "bone", "Spine" );
        op->SetAttribute( "weightsTo", "parent" );
        CConversionReport report;
        CRigEditApplier applier;
        ASSERT_TRUE( ApplyDocument( document, scene, report, applier ) && 1 == applier.GetAppliedCount() );
        ASSERT_TRUE( scene.FindNode( "Spine" ) < 0 && 4 == scene.m_skins[ 0 ].joints.size() );
        ASSERT_TRUE( scene.m_nodes[ scene.FindNode( "Head" ) ].parent == scene.FindNode( "Hips" ) && NearVector( WorldOf( scene, "Head" ), 0.0f, 2.0f, 0.0f ) );
        ASSERT_TRUE( Near( 1.0f, WeightOn( scene, 8, "Hips" ) ) && Near( 0.5f, WeightOn( scene, 12, "Hips" ) ) && Near( 0.5f, WeightOn( scene, 12, "Head" ) ) );
        ASSERT_TRUE( Near( 1.0f, WeightOn( scene, 28, "TailB" ) ) && SkinIsSound( scene ) && BindAgreesWithNode( scene, "Head" ) );

        // to an explicit bone
        BuildTwoTubeScene( scene );
        CRigEditDocument explicitDocument;
        op = explicitDocument.AddOperation( CRigEditDocument::OpDeleteBone );
        op->SetAttribute( "bone", "TailA" );
        op->SetAttribute( "weightsTo", "explicit" );
        op->SetAttribute( "target", "TailB" );
        CRigEditApplier second;
        ASSERT_TRUE( ApplyDocument( explicitDocument, scene, report, second ) && 1 == second.GetAppliedCount() );
        ASSERT_TRUE( Near( 1.0f, WeightOn( scene, 24, "TailB" ) ) && Near( 0.5f, WeightOn( scene, 20, "TailB" ) ) && Near( 0.5f, WeightOn( scene, 20, "Hips" ) ) );
        ASSERT_TRUE( scene.m_nodes[ scene.FindNode( "TailB" ) ].parent == scene.FindNode( "Hips" ) && NearVector( WorldOf( scene, "TailB" ), 0.0f, 0.0f, -2.0f ) && SkinIsSound( scene ) );

        // to the nearest bone
        BuildTwoTubeScene( scene );
        CRigEditDocument nearestDocument;
        op = nearestDocument.AddOperation( CRigEditDocument::OpDeleteBone );
        op->SetAttribute( "bone", "Head" );
        op->SetAttribute( "weightsTo", "nearest" );
        CRigEditApplier third;
        ASSERT_TRUE( ApplyDocument( nearestDocument, scene, report, third ) );
        ASSERT_TRUE( Near( 1.0f, WeightOn( scene, 12, "Spine" ) ) && SkinIsSound( scene ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Applier: deleteBone with nearestNew places the weights on the nearest bone the document adds later" )
    try
    {
        CAssetScene scene;
        BuildTwoTubeScene( scene );
        CRigEditDocument document;
        CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpDeleteBone );
        op->SetAttribute( "bone", "TailB" );
        op->SetAttribute( "weightsTo", "nearestNew" );
        op = document.AddOperation( CRigEditDocument::OpAddChain );
        op->SetAttribute( "attach", "TailA" );
        AddChainJoint( *op, "Tail_01", 0.0f, 0.0f, -1.6f );
        AddChainJoint( *op, "Tail_02", 0.0f, 0.0f, -3.0f );
        CConversionReport report;
        CRigEditApplier applier;
        ASSERT_TRUE( ApplyDocument( document, scene, report, applier ) && 2 == applier.GetAppliedCount() );
        ASSERT_TRUE( Near( 1.0f, WeightOn( scene, 28, "Tail_01" ) ) && SkinIsSound( scene ) );

        // without new bones they go to the parent of the deleted bone, as an approximation
        BuildTwoTubeScene( scene );
        CRigEditDocument alone;
        op = alone.AddOperation( CRigEditDocument::OpDeleteBone );
        op->SetAttribute( "bone", "TailB" );
        op->SetAttribute( "weightsTo", "nearestNew" );
        CConversionReport report2;
        CRigEditApplier second;
        ASSERT_TRUE( ApplyDocument( alone, scene, report2, second ) );
        ASSERT_TRUE( Near( 1.0f, WeightOn( scene, 28, "TailA" ) ) && SkinIsSound( scene ) && 1 == report2.GetItemCount( REPORTITEM_APPROXIMATION ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Applier: renameBone keeps names unique, reparentBone keeps the world and refuses cycles, setRole is collected" )
    try
    {
        CAssetScene scene;
        BuildTwoTubeScene( scene );
        CRigEditDocument document;
        CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpSetRole );
        op->SetAttribute( "bone", "Spine" );
        op->SetAttribute( "role", "spine.base" );
        op = document.AddOperation( CRigEditDocument::OpRenameBone );
        op->SetAttribute( "from", "Spine" );
        op->SetAttribute( "to", "Chest" );
        op = document.AddOperation( CRigEditDocument::OpRenameBone );
        op->SetAttribute( "from", "Head" );
        op->SetAttribute( "to", "TailA" );
        op = document.AddOperation( CRigEditDocument::OpReparentBone );
        op->SetAttribute( "name", "TailB" );
        op->SetAttribute( "parent", "Chest" );
        op = document.AddOperation( CRigEditDocument::OpReparentBone );
        op->SetAttribute( "name", "Hips" );
        op->SetAttribute( "parent", "Head" );
        op = document.AddOperation( CRigEditDocument::OpMirrorBones );
        CConversionReport report;
        CRigEditApplier applier;
        ASSERT_TRUE( ApplyDocument( document, scene, report, applier ) );
        ASSERT_TRUE( 3 == applier.GetAppliedCount() && 3 == applier.GetSkippedCount() && 3 == CountOutcomes( applier, "skipped" ) );
        ASSERT_TRUE( scene.FindNode( "Spine" ) < 0 && scene.FindNode( "Chest" ) >= 0 && scene.FindNode( "Head" ) >= 0 );
        ASSERT_TRUE( "spine.base" == applier.GetRoles().GetAttributeValue( "Chest" ).AsString() && applier.GetRoles().GetAttributeValue( "Spine" ).IsNULLOrEmpty() );
        ASSERT_TRUE( scene.m_nodes[ scene.FindNode( "TailB" ) ].parent == scene.FindNode( "Chest" ) && NearVector( WorldOf( scene, "TailB" ), 0.0f, 0.0f, -2.0f ) );
        ASSERT_TRUE( Near( -2.0f, scene.m_nodes[ scene.FindNode( "TailB" ) ].transform.position.z ) && Near( -1.0f, scene.m_nodes[ scene.FindNode( "TailB" ) ].transform.position.y ) );
        ASSERT_TRUE( scene.m_nodes[ scene.FindNode( "Hips" ) ].parent < 0 && BindAgreesWithNode( scene, "TailB" ) && SkinIsSound( scene ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Applier: setBind writes the inverse bind matrix and the node transform so they agree; children keep or follow" )
    try
    {
        CAssetScene scene;
        BuildTwoTubeScene( scene );
        CRigEditDocument document;
        CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpSetBind );
        op->SetAttribute( "bone", "Spine" );
        op->SetAttribute( "children", "keep" );
        SetBind( *op, 0.0f, 1.2f, 0.0f );
        CConversionReport report;
        CRigEditApplier applier;
        ASSERT_TRUE( ApplyDocument( document, scene, report, applier ) && 1 == applier.GetAppliedCount() );
        ASSERT_TRUE( Near( -1.2f, scene.m_skins[ 0 ].inverseBindMatrices[ 1 ]( 1, 3 ) ) && Near( 1.2f, scene.m_nodes[ scene.FindNode( "Spine" ) ].transform.position.y ) );
        ASSERT_TRUE( BindAgreesWithNode( scene, "Spine" ) && BindAgreesWithNode( scene, "Head" ) );
        ASSERT_TRUE( NearVector( WorldOf( scene, "Head" ), 0.0f, 2.0f, 0.0f ) && Near( 0.8f, scene.m_nodes[ scene.FindNode( "Head" ) ].transform.position.y ) );
        ASSERT_TRUE( Near( 0.5f, WeightOn( scene, 12, "Spine" ) ) );    // weights unchanged

        BuildTwoTubeScene( scene );
        CRigEditDocument follow;
        op = follow.AddOperation( CRigEditDocument::OpSetBind );
        op->SetAttribute( "bone", "Spine" );
        op->SetAttribute( "children", "follow" );
        SetBind( *op, 0.5f, 1.0f, 0.0f );
        CRigEditApplier second;
        ASSERT_TRUE( ApplyDocument( follow, scene, report, second ) && 1 == second.GetAppliedCount() );
        ASSERT_TRUE( NearVector( WorldOf( scene, "Head" ), 0.5f, 2.0f, 0.0f ) && Near( -0.5f, scene.m_skins[ 0 ].inverseBindMatrices[ 2 ]( 0, 3 ) ) );
        ASSERT_TRUE( BindAgreesWithNode( scene, "Spine" ) && BindAgreesWithNode( scene, "Head" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Applier: weight sets replace the listed vertices by bone name, widen the influences and are normalised" )
    try
    {
        CAssetScene scene;
        BuildTwoTubeScene( scene );
        CRigEditDocument document;
        CRigEditWeightSet set;
        set.influences = 3;
        set.boneTable.push_back( "Head" );
        set.boneTable.push_back( "Spine" );
        set.boneTable.push_back( "Nope" );
        set.vertices.push_back( 0 );
        set.vertices.push_back( 1 );
        const UInt16 joints[ 6 ] = { 0, 1, 2, 1, 1, 0 };
        const Float32 weights[ 6 ] = { 2.0f, 2.0f, 1.0f, 3.0f, 1.0f, 0.0f };
        for ( UInt32 i=0; i<6; ++i )
        {
            set.joints.push_back( joints[ i ] );
            set.weights.push_back( weights[ i ] );
        }
        document.SetWeightSet( "w1", set );
        document.AddOperation( CRigEditDocument::OpAutoWeights )->SetAttribute( "result", "w1" );
        document.AddOperation( CRigEditDocument::OpPaintWeights )->SetAttribute( "result", "w404" );
        CConversionReport report;
        CRigEditApplier applier;
        ASSERT_TRUE( ApplyDocument( document, scene, report, applier ) );
        ASSERT_TRUE( 1 == applier.GetDegradedCount() && 1 == applier.GetSkippedCount() && 1 == report.GetItemCount( REPORTITEM_APPROXIMATION ) );
        ASSERT_TRUE( 3 == SubMesh( scene ).m_influencesPerVertex && SkinIsSound( scene ) );
        ASSERT_TRUE( Near( 0.5f, WeightOn( scene, 0, "Head" ) ) && Near( 0.5f, WeightOn( scene, 0, "Spine" ) ) && Near( 0.0f, WeightOn( scene, 0, "Hips" ) ) );
        ASSERT_TRUE( Near( 1.0f, WeightOn( scene, 1, "Spine" ) ) );
        ASSERT_TRUE( Near( 1.0f, WeightOn( scene, 2, "Hips" ) ) && Near( 0.5f, WeightOn( scene, 20, "TailA" ) ) );   // not listed: as it was
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Applier: a scene without a skin gets a skin, a root node and a root joint; unlisted vertices go to the root joint" )
    try
    {
        CAssetScene scene;
        BuildTwoTubeScene( scene );
        scene.m_skins.clear();
        CAssetScene::TUInt32Set joints;
        joints.insert( (UInt32) scene.FindNode( "Hips" ) );
        scene.RemoveNodes( joints );
        CAssetSubMesh& subMesh = scene.m_meshes[ 0 ].subMeshes[ 0 ];
        subMesh.m_joints.clear();
        subMesh.m_weights.clear();
        subMesh.m_influencesPerVertex = 0;
        scene.m_nodes[ 0 ].skin = -1;
        ASSERT_TRUE( 1 == scene.m_nodes.size() && !subMesh.IsSkinned() );

        CRigEditDocument document;
        CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpAddBone );
        op->SetAttribute( "name", "Spine" );
        SetBind( *op, 0.0f, 1.0f, 0.0f );
        CRigEditWeightSet set;
        set.influences = 1;
        set.boneTable.push_back( "Spine" );
        set.vertices.push_back( 9 );
        set.joints.push_back( 0 );
        set.weights.push_back( 1.0f );
        document.SetWeightSet( "w2", set );
        document.AddOperation( CRigEditDocument::OpSetWeights )->SetAttribute( "result", "w2" );
        CConversionReport report;
        CRigEditApplier applier;
        ASSERT_TRUE( ApplyDocument( document, scene, report, applier ) && 2 == applier.GetAppliedCount() );
        ASSERT_TRUE( 1 == scene.m_skins.size() && "Armature" == scene.m_skins[ 0 ].name && 2 == scene.m_skins[ 0 ].joints.size() );
        ASSERT_TRUE( "Root" == scene.m_nodes[ scene.m_skins[ 0 ].joints[ 0 ] ].name && scene.m_nodes[ scene.FindNode( "Root" ) ].parent == scene.FindNode( "Armature" ) );
        ASSERT_TRUE( scene.m_nodes[ scene.FindNode( "Spine" ) ].parent == scene.FindNode( "Root" ) && 0 == scene.m_nodes[ 0 ].skin );
        ASSERT_TRUE( Near( 1.0f, WeightOn( scene, 9, "Spine" ) ) && Near( 1.0f, WeightOn( scene, 3, "Root" ) ) && SkinIsSound( scene ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Applier: the same document on two fresh imports gives identical scenes" )
    try
    {
        CRigEditDocument document;
        CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpAddChain );
        op->SetAttribute( "attach", "TailB" );
        AddChainJoint( *op, "Tail_01", 0.0f, 0.1f, -2.5f );
        AddChainJoint( *op, "Tail_02", 0.0f, 0.2f, -3.0f );
        op = document.AddOperation( CRigEditDocument::OpInsertBone );
        op->SetAttribute( "bone", "Spine" );
        op->SetAttribute( "at", 0.4f );
        op->SetAttribute( "name", "SpineMid" );
        op = document.AddOperation( CRigEditDocument::OpDeleteBone );
        op->SetAttribute( "bone", "TailA" );
        op->SetAttribute( "weightsTo", "nearest" );
        op = document.AddOperation( CRigEditDocument::OpSetBind );
        op->SetAttribute( "bone", "Head" );
        SetBind( *op, 0.1f, 2.2f, 0.0f );
        CRigEditWeightSet set;
        set.influences = 2;
        set.boneTable.push_back( "Tail_01" );
        set.boneTable.push_back( "TailB" );
        set.vertices.push_back( 30 );
        set.joints.push_back( 0 );
        set.joints.push_back( 1 );
        set.weights.push_back( 0.3f );
        set.weights.push_back( 0.7f );
        document.SetWeightSet( "w5", set );
        document.AddOperation( CRigEditDocument::OpSetWeights )->SetAttribute( "result", "w5" );

        CAssetScene first;
        CAssetScene second;
        BuildTwoTubeScene( first );
        BuildTwoTubeScene( second );
        CConversionReport report;
        CRigEditApplier applier;
        ASSERT_TRUE( ApplyDocument( document, first, report, applier ) && 5 == applier.GetAppliedCount() );
        ASSERT_TRUE( ApplyDocument( document, second, report, applier ) && 5 == applier.GetAppliedCount() );
        ASSERT_TRUE( SameScenes( first, second ) && SkinIsSound( first ) );
        ASSERT_TRUE( Near( 0.3f, WeightOn( first, 30, "Tail_01" ) ) && Near( 0.7f, WeightOn( first, 30, "TailB" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Applier: source drift: equal topology is reported, a changed submesh skips its weight sets while bone operations apply" )
    try
    {
        CAssetScene scene;
        BuildTwoTubeScene( scene );
        CRigEditDocument document;
        document.SetBase( scene, "sha-a", 0 );
        CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpAddBone );
        op->SetAttribute( "name", "Horn" );
        op->SetAttribute( "parent", "Head" );
        SetBind( *op, 0.0f, 2.5f, 0.0f );
        CRigEditWeightSet set;
        set.influences = 1;
        set.boneTable.push_back( "Horn" );
        set.vertices.push_back( 12 );
        set.joints.push_back( 0 );
        set.weights.push_back( 1.0f );
        document.SetWeightSet( "w1", set );
        document.AddOperation( CRigEditDocument::OpSetWeights )->SetAttribute( "result", "w1" );
        op = document.AddOperation( CRigEditDocument::OpRenameBone );
        op->SetAttribute( "from", "Gone" );
        op->SetAttribute( "to", "Here" );

        // the same topology, another source: applies, reported as information
        CConversionReport report;
        CRigEditApplier applier;
        ASSERT_TRUE( ApplyDocument( document, scene, report, applier, "sha-b" ) );
        ASSERT_TRUE( 2 == applier.GetAppliedCount() && 1 == applier.GetSkippedCount() && !applier.IsSubMeshDrifted( 0, 0 ) );
        ASSERT_TRUE( report.GetItemCount( REPORTITEM_INFO ) >= 1 && Near( 1.0f, WeightOn( scene, 12, "Horn" ) ) );

        // a moved vertex: the weight set is skipped, the bone is added
        BuildTwoTubeScene( scene );
        scene.m_meshes[ 0 ].subMeshes[ 0 ].m_positions[ 0 ] += 0.25f;
        CConversionReport report2;
        CRigEditApplier second;
        ASSERT_TRUE( ApplyDocument( document, scene, report2, second, "sha-b" ) );
        ASSERT_TRUE( second.IsSubMeshDrifted( 0, 0 ) && 1 == second.GetAppliedCount() && 2 == second.GetSkippedCount() );
        ASSERT_TRUE( scene.FindNode( "Horn" ) >= 0 && Near( 0.5f, WeightOn( scene, 12, "Head" ) ) && report2.GetItemCount( REPORTITEM_WARNING ) >= 1 );

        // fewer joints than the base: a warning, the operations on bones that are there still apply
        BuildTwoTubeScene( scene );
        CAssetScene::TUInt32Set removed;
        removed.insert( (UInt32) scene.FindNode( "TailB" ) );
        scene.RemoveNodes( removed );
        CConversionReport report3;
        CRigEditApplier third;
        ASSERT_TRUE( ApplyDocument( document, scene, report3, third, "sha-a" ) );
        ASSERT_TRUE( 2 == third.GetAppliedCount() && report3.GetItemCount( REPORTITEM_WARNING ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Applier: source drift: a weight set with positions is transferred by closest point onto the changed submesh and reported as degraded" )
    try
    {
        CAssetScene scene;
        BuildTwoTubeScene( scene );
        CRigEditDocument document;
        document.SetBase( scene, "sha-a", 0 );
        CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpAddBone );
        op->SetAttribute( "name", "Horn" );
        op->SetAttribute( "parent", "Head" );
        SetBind( *op, 0.0f, 2.5f, 0.0f );
        // the top ring (vertices 12-15) fully on the new bone, with the positions of the vertices
        CRigEditWeightSet set;
        set.influences = 1;
        set.boneTable.push_back( "Horn" );
        for ( UInt32 v=12; v<16; ++v )
        {
            set.vertices.push_back( v );
            set.joints.push_back( 0 );
            set.weights.push_back( 1.0f );
        }
        ASSERT_TRUE( set.CapturePositions( SubMesh( scene ) ) && set.HasPositions() );
        document.SetWeightSet( "w1", set );
        document.AddOperation( CRigEditDocument::OpSetWeights )->SetAttribute( "result", "w1" );

        // the positions survive the document round trip
        CRigEditWeightSet reread;
        CORE::CString problem;
        ASSERT_TRUE( document.GetWeightSet( "w1", reread, problem ) && reread.positions == set.positions );

        // the source changed: the vertex order is reversed and one vertex far from the set moved
        BuildTwoTubeScene( scene );
        CAssetSubMesh& subMesh = scene.m_meshes[ 0 ].subMeshes[ 0 ];
        const CAssetSubMesh original = subMesh;
        const UInt32 count = original.GetVertexCount();
        for ( UInt32 v=0; v<count; ++v )
        {
            const UInt32 from = count - 1 - v;
            for ( UInt32 i=0; i<3; ++i )
                subMesh.m_positions[ v * 3 + i ] = original.m_positions[ from * 3 + i ];
            for ( UInt32 k=0; k<2; ++k )
            {
                subMesh.m_joints[ v * 2 + k ] = original.m_joints[ from * 2 + k ];
                subMesh.m_weights[ v * 2 + k ] = original.m_weights[ from * 2 + k ];
            }
        }
        subMesh.m_positions[ ( count - 1 ) * 3 ] += 0.05f;
        CConversionReport report;
        CRigEditApplier applier;
        ASSERT_TRUE( ApplyDocument( document, scene, report, applier, "sha-b" ) );
        ASSERT_TRUE( applier.IsSubMeshDrifted( 0, 0 ) && 1 == applier.GetAppliedCount() && 1 == applier.GetDegradedCount() && 0 == applier.GetSkippedCount() );
        ASSERT_TRUE( report.GetItemCount( REPORTITEM_APPROXIMATION ) >= 1 );
        // the old vertices 12-15 are now 19-16: on the new bone; the other vertices keep their weights
        for ( UInt32 v=0; v<count; ++v )
        {
            const UInt32 old = count - 1 - v;
            if ( old >= 12 && old < 16 )
                ASSERT_TRUE( Near( 1.0f, WeightOn( scene, v, "Horn" ) ) );
            else
                ASSERT_TRUE( 0.0f == WeightOn( scene, v, "Horn" ) );
        }
        ASSERT_TRUE( Near( 1.0f, WeightOn( scene, count - 1 - 28, "TailB" ) ) );

        // a set without positions on a changed submesh is still skipped
        set.positions.clear();
        document.SetWeightSet( "w1", set );
        BuildTwoTubeScene( scene );
        scene.m_meshes[ 0 ].subMeshes[ 0 ].m_positions[ 0 ] += 0.25f;
        CConversionReport report2;
        CRigEditApplier second;
        ASSERT_TRUE( ApplyDocument( document, scene, report2, second, "sha-b" ) );
        ASSERT_TRUE( 1 == second.GetAppliedCount() && 1 == second.GetSkippedCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Applier: duplicate names are reported and addressed as name#n in depth-first order" )
    try
    {
        CAssetScene scene;
        BuildTwoTubeScene( scene );
        scene.m_nodes[ scene.FindNode( "TailA" ) ].name = "Seg";
        scene.m_nodes[ scene.FindNode( "TailB" ) ].name = "Seg";
        CRigEditDocument document;
        CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpRenameBone );
        op->SetAttribute( "from", "Seg" );
        op->SetAttribute( "to", "Ambiguous" );
        op = document.AddOperation( CRigEditDocument::OpRenameBone );
        op->SetAttribute( "from", "Seg#1" );
        op->SetAttribute( "to", "Tip" );
        CConversionReport report;
        CRigEditApplier applier;
        ASSERT_TRUE( ApplyDocument( document, scene, report, applier ) );
        ASSERT_TRUE( 1 == applier.GetAppliedCount() && 1 == applier.GetSkippedCount() && report.GetItemCount( REPORTITEM_WARNING ) >= 1 );
        ASSERT_TRUE( scene.FindNode( "Tip" ) == (Int32) scene.m_skins[ 0 ].joints[ 4 ] && scene.FindNode( "Ambiguous" ) < 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Post-processor: a rig edit document converts its asset again (dependency, key with RigEdit), its roles, outcomes and skipped operations reach the sidecar, and the other assets and an unchanged document stay cached" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString manifest = WriteStandardPack( "rigpp", CORE::CString::Empty );
        const CORE::CString intermediate = "work/rigpp/intermediate";
        const CORE::CString documentPath = CRigEditPostProcessor::GetDocumentPath( intermediate, "props/rock.stub" );
        ASSERT_TRUE( "work/rigpp/intermediate/props/rock.rigedit.json" == documentPath );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

        // no document: the post-processor is not active and stays out of the key
        CAssetPipeline first;
        ASSERT_TRUE( RunManifest( manifest, first ) );
        CAssetCacheEntry entry;
        ASSERT_TRUE( entry.Load( CAssetCacheEntry::GetEntryPath( intermediate, "props/rock.stub" ) ) );
        ASSERT_TRUE( !HasPlugin( entry, "postProcessor:RigEdit" ) && entry.m_dependencies.end() == entry.m_dependencies.find( documentPath ) );
        CPackIndexReader reader;
        CPackIndexDocument indexBefore;
        ASSERT_TRUE( CPackIndexReader::RESULT_OK == reader.Read( intermediate, indexBefore ) );
        const CPackIndexResource* record = indexBefore.FindResourceByPath( "props/rock.stub" );
        ASSERT_TRUE( GUCEF_NULL != record && !HasText( record->tags, CRigEditPostProcessor::IndexTag ) );

        // a document appears: the plan and the run convert this asset alone, for a changed dependency
        CRigEditDocument document;
        BuildPipelineDocument( document, true );
        ASSERT_TRUE( document.Save( documentPath ) );
        CAssetPackManifest loaded;
        ASSERT_TRUE( loaded.Load( manifest ) );
        CAssetPackPlan plan;
        CAssetPipeline planner;
        ASSERT_TRUE( planner.PlanPack( loaded, CAssetPipelineOptions(), plan ) );
        const CAssetPlanEntry* planned = plan.FindEntry( "props/rock.stub" );
        ASSERT_TRUE( GUCEF_NULL != planned && PLANACTION_IMPORT == planned->action && ACTIVITYREASON_DEPENDENCY_CHANGED == planned->reason );
        CAssetPipeline second;
        ASSERT_TRUE( RunManifest( manifest, second ) );
        ASSERT_TRUE( WasImportedFor( second, "props/rock.stub", ACTIVITYREASON_DEPENDENCY_CHANGED ) && WasCached( second, "props/crate.stub" ) );

        // the cache entry: the document is a dependency and RigEdit is part of the key of this asset only
        ASSERT_TRUE( entry.Load( CAssetCacheEntry::GetEntryPath( intermediate, "props/rock.stub" ) ) );
        ASSERT_TRUE( HasPlugin( entry, "postProcessor:RigEdit" ) && 1 == entry.m_plugins[ "postProcessor:RigEdit" ] );
        ASSERT_TRUE( entry.m_dependencies.end() != entry.m_dependencies.find( documentPath ) && CContentHash::HashFile( documentPath ) == entry.m_dependencies[ documentPath ] );
        CAssetCacheEntry crate;
        ASSERT_TRUE( crate.Load( CAssetCacheEntry::GetEntryPath( intermediate, "props/crate.stub" ) ) && !HasPlugin( crate, "postProcessor:RigEdit" ) );

        // the sidecar: roles, the outcome of every operation, the skipped one among the lossy steps, the bones in the summary
        CORE::CDataNode sidecar;
        ASSERT_TRUE( CCanonicalJson::Load( CConversionSidecar::GetPath( intermediate, "props/rock.stub" ), sidecar ) );
        const CORE::CDataNode* rig = sidecar.FindChild( "rig" );
        ASSERT_TRUE( GUCEF_NULL != rig );
        if ( GUCEF_NULL != rig )
        {
            const CORE::CDataNode* roles = rig->FindChild( "roles" );
            ASSERT_TRUE( GUCEF_NULL != roles && "body.spine" == roles->GetAttributeValueOrChildValueByName( "Spine" ).AsString() &&
                         "serpent.chain" == roles->GetAttributeValueOrChildValueByName( "Tail_02" ).AsString() );
            const CORE::CDataNode* edits = rig->FindChild( "edits" );
            ASSERT_TRUE( GUCEF_NULL != edits && "props/rock.rigedit.json" == edits->GetAttributeValueOrChildValueByName( "document" ).AsString() );
            ASSERT_TRUE( GUCEF_NULL != edits && 2 == edits->GetAttributeValueOrChildValueByName( "applied" ).AsUInt32() && 1 == edits->GetAttributeValueOrChildValueByName( "skipped" ).AsUInt32() );
            const CORE::CDataNode* operations = GUCEF_NULL != edits ? edits->FindChild( "operations" ) : GUCEF_NULL;
            ASSERT_TRUE( GUCEF_NULL != operations && 3 == operations->GetNrOfDirectChildNodes() );
        }
        ASSERT_TRUE( HasLossyItemOf( sidecar, "RigEdit" ) );
        const CORE::CDataNode* summary = sidecar.FindChild( "summary" );
        ASSERT_TRUE( GUCEF_NULL != summary && 4 == summary->GetAttributeValueOrChildValueByName( "bones" ).AsUInt32() );
        CORE::CDataNode crateSidecar;
        ASSERT_TRUE( CCanonicalJson::Load( CConversionSidecar::GetPath( intermediate, "props/crate.stub" ), crateSidecar ) && GUCEF_NULL == crateSidecar.FindChild( "rig" ) );

        // the pack index: the document is metadata of the asset, the record has the tag, the key changed, the bones are counted
        CPackIndexDocument indexAfter;
        ASSERT_TRUE( CPackIndexReader::RESULT_OK == reader.Read( intermediate, indexAfter ) );
        record = indexAfter.FindResourceByPath( "props/rock.stub" );
        ASSERT_TRUE( GUCEF_NULL != record && HasText( record->metadataFiles, "props/rock.rigedit.json" ) && HasText( record->tags, CRigEditPostProcessor::IndexTag ) );
        UInt64 bones = 0;
        ASSERT_TRUE( GUCEF_NULL != record && record->GetStat( "bones", bones ) && 4 == bones );
        ASSERT_TRUE( indexAfter.producer.indexKey != indexBefore.producer.indexKey );
        const CPackIndexResource* crateRecord = indexAfter.FindResourceByPath( "props/crate.stub" );
        ASSERT_TRUE( GUCEF_NULL != crateRecord && !HasText( crateRecord->tags, CRigEditPostProcessor::IndexTag ) );

        // nothing changed: everything is cached
        CAssetPipeline third;
        ASSERT_TRUE( RunManifest( manifest, third ) );
        ASSERT_TRUE( WasCached( third, "props/rock.stub" ) && WasCached( third, "props/crate.stub" ) );

        // the document changes: this asset again
        BuildPipelineDocument( document, false );
        ASSERT_TRUE( document.Save( documentPath ) );
        CAssetPipeline fourth;
        ASSERT_TRUE( RunManifest( manifest, fourth ) );
        ASSERT_TRUE( WasImportedFor( fourth, "props/rock.stub", ACTIVITYREASON_DEPENDENCY_CHANGED ) && WasCached( fourth, "props/crate.stub" ) );
        ASSERT_TRUE( CCanonicalJson::Load( CConversionSidecar::GetPath( intermediate, "props/rock.stub" ), sidecar ) && !HasLossyItemOf( sidecar, "RigEdit" ) );

        // the document goes: this asset again, without the rig edits, RigEdit out of its key, the index record without them
        ASSERT_TRUE( vfs.DeleteFile( documentPath, true ) );
        CAssetPipeline fifth;
        ASSERT_TRUE( RunManifest( manifest, fifth ) );
        ASSERT_TRUE( WasImportedFor( fifth, "props/rock.stub", ACTIVITYREASON_DEPENDENCY_CHANGED ) && WasCached( fifth, "props/crate.stub" ) );
        ASSERT_TRUE( entry.Load( CAssetCacheEntry::GetEntryPath( intermediate, "props/rock.stub" ) ) && !HasPlugin( entry, "postProcessor:RigEdit" ) );
        ASSERT_TRUE( CCanonicalJson::Load( CConversionSidecar::GetPath( intermediate, "props/rock.stub" ), sidecar ) && GUCEF_NULL == sidecar.FindChild( "rig" ) );
        CPackIndexDocument indexGone;
        ASSERT_TRUE( CPackIndexReader::RESULT_OK == reader.Read( intermediate, indexGone ) );
        record = indexGone.FindResourceByPath( "props/rock.stub" );
        ASSERT_TRUE( GUCEF_NULL != record && !HasText( record->metadataFiles, "props/rock.rigedit.json" ) && !HasText( record->tags, CRigEditPostProcessor::IndexTag ) );
        ASSERT_TRUE( indexGone.producer.indexKey == indexBefore.producer.indexKey );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Authored inputs: the placements name the files of an asset and of the intermediate; temporary files, derived clips and other names are not authored inputs" )
    try
    {
        CORE::CString::StringVector placements;
        GetStorePlacements( placements );
        ASSERT_TRUE( CAuthoredInputFiles::IsAuthoredInput( "a/b/model.rigedit.json", placements ) && CAuthoredInputFiles::IsAuthoredInput( "model.import.json", placements ) );
        ASSERT_TRUE( CAuthoredInputFiles::IsAuthoredInput( "a/model.authored-clips/walk.gucanim", placements ) && CAuthoredInputFiles::IsAuthoredInput( "a/model.replace/albedo.png", placements ) );
        ASSERT_TRUE( !CAuthoredInputFiles::IsAuthoredInput( "a/model.clips/walk.gucanim", placements ) && !CAuthoredInputFiles::IsAuthoredInput( "a/model.replace/albedo.bmp", placements ) );
        ASSERT_TRUE( !CAuthoredInputFiles::IsAuthoredInput( "a/.model.rigedit.json.tmp-123", placements ) && !CAuthoredInputFiles::IsAuthoredInput( "a/model.rigmap.proposed.json", placements ) );
        ASSERT_TRUE( !CAuthoredInputFiles::IsAuthoredInput( "model.authored-clips", placements ) && !CAuthoredInputFiles::IsAuthoredInput( "a/model.gltf", placements ) );

        const CORE::CString folder = "work/authoredlist/intermediate";
        ASSERT_TRUE( WriteVfsText( folder + "/props/rock.rigedit.json", "{}" ) && WriteVfsText( folder + "/props/rock.authored-clips/walk.gucanim", "clip" ) );
        ASSERT_TRUE( WriteVfsText( folder + "/props/rock.replace/albedo.png", "png" ) && WriteVfsText( folder + "/props/rock[1].import.json", "{}" ) );
        ASSERT_TRUE( WriteVfsText( folder + "/props/rockery.rigedit.json", "{}" ) && WriteVfsText( folder + "/props/rock.clips/derived.gucanim", "derived" ) );
        CORE::CString::StringVector found;
        CAuthoredInputFiles::ListOfAsset( folder, "props/rock.stub", placements, found );
        ASSERT_TRUE( 3 == found.size() );
        ASSERT_TRUE( 3 == found.size() && folder + "/props/rock.authored-clips/walk.gucanim" == found[ 0 ] && folder + "/props/rock.replace/albedo.png" == found[ 1 ] && folder + "/props/rock.rigedit.json" == found[ 2 ] );
        CAuthoredInputFiles::ListOfAsset( folder, "props/rock[1].stub", placements, found );
        ASSERT_TRUE( 1 == found.size() );
        CAuthoredInputFiles::ListAll( folder, placements, found );
        ASSERT_TRUE( 5 == found.size() );

        // the hash of the index key: the rig edit documents alone give the hash they gave before; another authored file changes it
        const CORE::CString rigOnly = "work/authoredhash/intermediate";
        ASSERT_TRUE( WriteVfsText( rigOnly + "/props/rock.rigedit.json", "{}" ) && WriteVfsText( rigOnly + "/props/rock.rigmap.json", "{ \"map\": 1 }" ) );
        const CORE::CString before = CRigEditPostProcessor::HashDocuments( rigOnly );
        ASSERT_TRUE( !before.IsNULLOrEmpty() && before == CRigEditPostProcessor::HashDocuments( rigOnly, placements ) );
        ASSERT_TRUE( WriteVfsText( rigOnly + "/props/rock.material-params.json", "{}" ) );
        ASSERT_TRUE( before == CRigEditPostProcessor::HashDocuments( rigOnly ) && before != CRigEditPostProcessor::HashDocuments( rigOnly, placements ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Authored inputs: with the placements of the store the real converter applies a rig edit document, and each authored file of an asset converts that asset again; the pack index key follows the authored files" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString manifest = WriteStandardPack( "rigauthored", CORE::CString::Empty );
        const CORE::CString intermediate = "work/rigauthored/intermediate";
        CAssetPipelineOptions options;
        GetStorePlacements( options.authoredInputPlacements );
        CAssetPipeline first;
        ASSERT_TRUE( RunManifestWithOptions( manifest, options, first ) );
        CPackIndexReader reader;
        CPackIndexDocument indexBefore;
        ASSERT_TRUE( CPackIndexReader::RESULT_OK == reader.Read( intermediate, indexBefore ) );

        // the rig edit document is applied by the converter as before
        CRigEditDocument document;
        BuildPipelineDocument( document, false );
        ASSERT_TRUE( document.Save( CRigEditPostProcessor::GetDocumentPath( intermediate, "props/rock.stub" ) ) );
        CAssetPipeline second;
        ASSERT_TRUE( RunManifestWithOptions( manifest, options, second ) );
        ASSERT_TRUE( WasImportedFor( second, "props/rock.stub", ACTIVITYREASON_DEPENDENCY_CHANGED ) && WasCached( second, "props/crate.stub" ) );
        CORE::CDataNode sidecar;
        ASSERT_TRUE( CCanonicalJson::Load( CConversionSidecar::GetPath( intermediate, "props/rock.stub" ), sidecar ) );
        const CORE::CDataNode* rig = sidecar.FindChild( "rig" );
        const CORE::CDataNode* edits = GUCEF_NULL != rig ? rig->FindChild( "edits" ) : GUCEF_NULL;
        ASSERT_TRUE( GUCEF_NULL != edits && 2 == edits->GetAttributeValueOrChildValueByName( "applied" ).AsUInt32() );

        // an authored clip of the crate: the crate again, the rock stays; it is a dependency of the crate
        const CORE::CString clip = intermediate + "/props/crate.authored-clips/walk.gucanim";
        ASSERT_TRUE( WriteVfsText( clip, "clip 1" ) );
        CAssetPipeline third;
        ASSERT_TRUE( RunManifestWithOptions( manifest, options, third ) );
        ASSERT_TRUE( WasImportedFor( third, "props/crate.stub", ACTIVITYREASON_DEPENDENCY_CHANGED ) && WasCached( third, "props/rock.stub" ) );
        CAssetCacheEntry entry;
        ASSERT_TRUE( entry.Load( CAssetCacheEntry::GetEntryPath( intermediate, "props/crate.stub" ) ) && entry.m_dependencies.end() != entry.m_dependencies.find( clip ) );
        CPackIndexDocument indexAfter;
        ASSERT_TRUE( CPackIndexReader::RESULT_OK == reader.Read( intermediate, indexAfter ) && indexAfter.producer.indexKey != indexBefore.producer.indexKey );
        CAssetPipeline fourth;
        ASSERT_TRUE( RunManifestWithOptions( manifest, options, fourth ) );
        ASSERT_TRUE( WasCached( fourth, "props/crate.stub" ) && WasCached( fourth, "props/rock.stub" ) );

        // changed and taken away: the crate again each time
        ASSERT_TRUE( WriteVfsText( clip, "clip 2" ) );
        CAssetPipeline fifth;
        ASSERT_TRUE( RunManifestWithOptions( manifest, options, fifth ) );
        ASSERT_TRUE( WasImportedFor( fifth, "props/crate.stub", ACTIVITYREASON_DEPENDENCY_CHANGED ) && WasCached( fifth, "props/rock.stub" ) );
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( clip, false ) );
        CAssetPipeline sixth;
        ASSERT_TRUE( RunManifestWithOptions( manifest, options, sixth ) );
        ASSERT_TRUE( WasImportedFor( sixth, "props/crate.stub", ACTIVITYREASON_DEPENDENCY_CHANGED ) && WasCached( sixth, "props/rock.stub" ) );

        // a run that names no placements (the command line) has the default ones: the authored files take effect there too
        CAssetCacheEntry beforeParams;
        ASSERT_TRUE( beforeParams.Load( CAssetCacheEntry::GetEntryPath( intermediate, "props/crate.stub" ) ) );
        ASSERT_TRUE( WriteVfsText( intermediate + "/props/crate.material-params.json", "{ \"materials\": [] }" ) );
        CORE::CString detail;
        bool sourceVerified = false;
        ASSERT_TRUE( ACTIVITYREASON_DEPENDENCY_CHANGED == CAssetPipeline::CheckStoredEntry( beforeParams, CORE::CString::Empty, CORE::CString::Empty, detail, sourceVerified ) );
        CAssetPipeline seventh;
        ASSERT_TRUE( RunManifest( manifest, seventh ) );
        ASSERT_TRUE( WasImportedFor( seventh, "props/crate.stub", ACTIVITYREASON_DEPENDENCY_CHANGED ) && WasCached( seventh, "props/rock.stub" ) );
        CPackIndexDocument indexDefault;
        ASSERT_TRUE( CPackIndexReader::RESULT_OK == reader.Read( intermediate, indexDefault ) && indexDefault.producer.indexKey != indexBefore.producer.indexKey );
        CAssetPipeline eighth;
        ASSERT_TRUE( RunManifest( manifest, eighth ) );
        ASSERT_TRUE( WasCached( eighth, "props/crate.stub" ) && WasCached( eighth, "props/rock.stub" ) );
        CAssetCacheEntry withParams;
        ASSERT_TRUE( withParams.Load( CAssetCacheEntry::GetEntryPath( intermediate, "props/crate.stub" ) ) );
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( intermediate + "/props/crate.material-params.json", false ) );
        ASSERT_TRUE( ACTIVITYREASON_DEPENDENCY_CHANGED == CAssetPipeline::CheckStoredEntry( withParams, CORE::CString::Empty, CORE::CString::Empty, detail, sourceVerified ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Stored entry check: the rig edit document of an asset is judged as a conversion judges it: a document that was added, changed or removed makes the entry stale, the other assets stand" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        const CORE::CString manifest = WriteStandardPack( "rigstale", CORE::CString::Empty );
        const CORE::CString intermediate = "work/rigstale/intermediate";
        const CORE::CString documentPath = CRigEditPostProcessor::GetDocumentPath( intermediate, "props/rock.stub" );
        const CORE::CString rockSource = "work/rigstale/src/props/rock.stub";
        const CORE::CString crateSource = "work/rigstale/src/props/crate.stub";
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CAssetPipeline first;
        ASSERT_TRUE( RunManifest( manifest, first ) );
        CAssetCacheEntry rock;
        CAssetCacheEntry crate;
        ASSERT_TRUE( rock.Load( CAssetCacheEntry::GetEntryPath( intermediate, "props/rock.stub" ) ) );
        ASSERT_TRUE( crate.Load( CAssetCacheEntry::GetEntryPath( intermediate, "props/crate.stub" ) ) );
        CORE::CString detail;
        bool verified = false;
        ASSERT_TRUE( ACTIVITYREASON_UNCHANGED == CAssetPipeline::CheckStoredEntry( rock, rockSource, CORE::CString::Empty, detail, verified ) && verified );

        // a document that was added
        CRigEditDocument document;
        BuildPipelineDocument( document, true );
        ASSERT_TRUE( document.Save( documentPath ) );
        ASSERT_TRUE( ACTIVITYREASON_DEPENDENCY_CHANGED == PlannedReason( manifest, "props/rock.stub" ) );
        ASSERT_TRUE( ACTIVITYREASON_DEPENDENCY_CHANGED == CAssetPipeline::CheckStoredEntry( rock, rockSource, CORE::CString::Empty, detail, verified ) );
        ASSERT_TRUE( documentPath == detail );
        ASSERT_TRUE( ACTIVITYREASON_UNCHANGED == CAssetPipeline::CheckStoredEntry( crate, crateSource, CORE::CString::Empty, detail, verified ) );
        CAssetPipeline second;
        ASSERT_TRUE( RunManifest( manifest, second ) );
        ASSERT_TRUE( rock.Load( CAssetCacheEntry::GetEntryPath( intermediate, "props/rock.stub" ) ) );
        ASSERT_TRUE( ACTIVITYREASON_UNCHANGED == CAssetPipeline::CheckStoredEntry( rock, rockSource, CORE::CString::Empty, detail, verified ) );

        // a document that was changed
        BuildPipelineDocument( document, false );
        ASSERT_TRUE( document.Save( documentPath ) );
        ASSERT_TRUE( ACTIVITYREASON_DEPENDENCY_CHANGED == PlannedReason( manifest, "props/rock.stub" ) );
        ASSERT_TRUE( ACTIVITYREASON_DEPENDENCY_CHANGED == CAssetPipeline::CheckStoredEntry( rock, rockSource, CORE::CString::Empty, detail, verified ) );
        ASSERT_TRUE( documentPath == detail );
        CAssetPipeline third;
        ASSERT_TRUE( RunManifest( manifest, third ) );
        ASSERT_TRUE( rock.Load( CAssetCacheEntry::GetEntryPath( intermediate, "props/rock.stub" ) ) );
        ASSERT_TRUE( ACTIVITYREASON_UNCHANGED == CAssetPipeline::CheckStoredEntry( rock, rockSource, CORE::CString::Empty, detail, verified ) );

        // a document that was removed
        ASSERT_TRUE( vfs.DeleteFile( documentPath, true ) );
        ASSERT_TRUE( ACTIVITYREASON_DEPENDENCY_CHANGED == PlannedReason( manifest, "props/rock.stub" ) );
        ASSERT_TRUE( ACTIVITYREASON_DEPENDENCY_CHANGED == CAssetPipeline::CheckStoredEntry( rock, rockSource, CORE::CString::Empty, detail, verified ) );
        ASSERT_TRUE( documentPath == detail );

        // an intermediate that was made in one folder and put in place in another (a staging folder): the document that
        // counts is the one of the folder the entry is read from
        ASSERT_TRUE( document.Save( documentPath ) );
        CAssetPipeline fourth;
        ASSERT_TRUE( RunManifest( manifest, fourth ) );
        const CORE::CString moved = "work/rigstale/moved";
        const char* files[] = { ".cache/props/rock.stub.cache.json", "props/rock.conversion.json", "props/rock.rigedit.json",
                                ".cache/props/crate.stub.cache.json", "props/crate.conversion.json" };
        vfs.CreateDir( moved + "/.cache/props" );
        vfs.CreateDir( moved + "/props" );
        for ( UInt32 i=0; i<5; ++i )
        {
            ASSERT_TRUE( vfs.CopyFile( intermediate + "/" + files[ i ], moved + "/" + files[ i ], true ) );
            ASSERT_TRUE( vfs.DeleteFile( intermediate + "/" + files[ i ], true ) );
        }
        ASSERT_TRUE( rock.Load( CAssetCacheEntry::GetEntryPath( moved, "props/rock.stub" ) ) );
        ASSERT_TRUE( crate.Load( CAssetCacheEntry::GetEntryPath( moved, "props/crate.stub" ) ) );
        ASSERT_TRUE( ACTIVITYREASON_UNCHANGED == CAssetPipeline::CheckStoredEntry( rock, rockSource, CORE::CString::Empty, detail, verified ) );
        ASSERT_TRUE( ACTIVITYREASON_UNCHANGED == CAssetPipeline::CheckStoredEntry( crate, crateSource, CORE::CString::Empty, detail, verified ) );
        const CORE::CString movedDocument = CRigEditPostProcessor::GetDocumentPath( moved, "props/rock.stub" );
        BuildPipelineDocument( document, true );
        ASSERT_TRUE( document.Save( movedDocument ) );
        ASSERT_TRUE( ACTIVITYREASON_DEPENDENCY_CHANGED == CAssetPipeline::CheckStoredEntry( rock, rockSource, CORE::CString::Empty, detail, verified ) );
        ASSERT_TRUE( vfs.DeleteFile( movedDocument, true ) );
        ASSERT_TRUE( ACTIVITYREASON_DEPENDENCY_CHANGED == CAssetPipeline::CheckStoredEntry( rock, rockSource, CORE::CString::Empty, detail, verified ) );
        const CORE::CString movedCrateDocument = CRigEditPostProcessor::GetDocumentPath( moved, "props/crate.stub" );
        ASSERT_TRUE( document.Save( movedCrateDocument ) );
        ASSERT_TRUE( ACTIVITYREASON_DEPENDENCY_CHANGED == CAssetPipeline::CheckStoredEntry( crate, crateSource, CORE::CString::Empty, detail, verified ) );
        ASSERT_TRUE( movedCrateDocument == detail );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Post-processor: RigEdit runs first, right after the normalisation, also when the stack names it later; a document that cannot be read converts the asset without edits and says so" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        // the stack names RigEdit after PruneEmptyNodes: were it run there, the empty node the new bone hangs from would be gone
        const CORE::CString manifest = WriteStandardPack( "rigorder", "\"postProcessors\": { \"stub\": [ \"PruneEmptyNodes\", \"RigEdit\" ] }" );
        WriteWorkFile( "rigorder/src/props/rock.stub", "{ \"nodes\": [ { \"name\": \"Rock\", \"mesh\": true, \"size\": 2 }, { \"name\": \"Holder\" } ] }" );
        const CORE::CString intermediate = "work/rigorder/intermediate";
        CRigEditDocument document;
        CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpAddBone );
        op->SetAttribute( "name", "Held" );
        op->SetAttribute( "parent", "Holder" );
        SetBind( *op, 0.0f, 1.0f, 0.0f );
        ASSERT_TRUE( document.Save( CRigEditPostProcessor::GetDocumentPath( intermediate, "props/rock.stub" ) ) );
        CAssetPipeline pipeline;
        ASSERT_TRUE( RunManifest( manifest, pipeline ) );
        CORE::CDataNode sidecar;
        ASSERT_TRUE( CCanonicalJson::Load( CConversionSidecar::GetPath( intermediate, "props/rock.stub" ), sidecar ) );
        const CORE::CDataNode* edits = GUCEF_NULL != sidecar.FindChild( "rig" ) ? sidecar.FindChild( "rig" )->FindChild( "edits" ) : GUCEF_NULL;
        ASSERT_TRUE( GUCEF_NULL != edits && 1 == edits->GetAttributeValueOrChildValueByName( "applied" ).AsUInt32() && 0 == edits->GetAttributeValueOrChildValueByName( "skipped" ).AsUInt32() );

        // a document of a newer version: the asset converts without edits, the skip is reported and in the sidecar
        CORE::CDataNode newer( document.GetTree() );
        newer.SetAttribute( "version", CRigEditDocument::CurrentVersion + 1 );
        ASSERT_TRUE( CCanonicalJson::Store( CRigEditPostProcessor::GetDocumentPath( intermediate, "props/crate.stub" ), newer ) );
        CAssetPipeline again;
        ASSERT_TRUE( RunManifest( manifest, again ) );
        ASSERT_TRUE( WasImportedFor( again, "props/crate.stub", ACTIVITYREASON_DEPENDENCY_CHANGED ) && WasCached( again, "props/rock.stub" ) );
        ASSERT_TRUE( CCanonicalJson::Load( CConversionSidecar::GetPath( intermediate, "props/crate.stub" ), sidecar ) );
        edits = GUCEF_NULL != sidecar.FindChild( "rig" ) ? sidecar.FindChild( "rig" )->FindChild( "edits" ) : GUCEF_NULL;
        ASSERT_TRUE( GUCEF_NULL != edits && !edits->GetAttributeValueOrChildValueByName( "problem" ).AsString().IsNULLOrEmpty() );
        ASSERT_TRUE( HasLossyItemOf( sidecar, "RigEdit" ) );
        const CORE::CDataNode* summary = sidecar.FindChild( "summary" );
        ASSERT_TRUE( GUCEF_NULL != summary && 0 == summary->GetAttributeValueOrChildValueByName( "bones" ).AsUInt32() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mirror: bone names swap their side by the common conventions and back, other names are left alone" )
    try
    {
        ASSERT_TRUE( SwapsTo( "Arm_L", BONENAMERULE_AUTO, "Arm_R" ) && SwapsTo( "r_hand_01", BONENAMERULE_AUTO, "l_hand_01" ) );
        ASSERT_TRUE( SwapsTo( "hand.L.001", BONENAMERULE_AUTO, "hand.R.001" ) && SwapsTo( "Bip01 R Thigh", BONENAMERULE_AUTO, "Bip01 L Thigh" ) );
        ASSERT_TRUE( SwapsTo( "mixamorig:LeftHandThumb1", BONENAMERULE_AUTO, "mixamorig:RightHandThumb1" ) && SwapsTo( "upper_arm_right", BONENAMERULE_AUTO, "upper_arm_left" ) );
        ASSERT_TRUE( SwapsTo( "LEFT_FOOT", BONENAMERULE_AUTO, "RIGHT_FOOT" ) && SwapsTo( "leftLeg", BONENAMERULE_AUTO, "rightLeg" ) && SwapsTo( "ArmRight", BONENAMERULE_AUTO, "ArmLeft" ) );
        ASSERT_TRUE( SwapsTo( "LArm", BONENAMERULE_AUTO, "RArm" ) && SwapsTo( "HandR", BONENAMERULE_AUTO, "HandL" ) );
        ASSERT_TRUE( SwapsTo( "Fl\xc3\xbcgel_L", BONENAMERULE_AUTO, "Fl\xc3\xbcgel_R" ) );
        ASSERT_TRUE( Unswapped( "Spine" ) && Unswapped( "Upright" ) && Unswapped( "Bright_01" ) && Unswapped( "Leftover" ) && Unswapped( "LOD1" ) && Unswapped( "L" ) && Unswapped( "Tail_01" ) );
        ASSERT_TRUE( Unswapped( "LeftToRight" ) && Unswapped( "L_to_R" ) );         // both sides: ambiguous
        ASSERT_TRUE( SwapsTo( "LeftArm_r", BONENAMERULE_UNDERSCORE, "LeftArm_l" ) && SwapsTo( "LeftArm_r", BONENAMERULE_WORD, "RightArm_r" ) );
        ASSERT_TRUE( Unswapped( "hand.L", BONENAMERULE_UNDERSCORE ) && Unswapped( "hand_L", BONENAMERULE_DOT ) && Unswapped( "LeftArm", BONENAMERULE_LETTER ) );
        ASSERT_TRUE( SwapsTo( "hand.L", BONENAMERULE_DOT, "hand.R" ) && SwapsTo( "R-Hand", BONENAMERULE_LETTER, "L-Hand" ) );
        TBoneNameRule rule = BONENAMERULE_AUTO;
        ASSERT_TRUE( CBoneNameMirror::ParseRule( "_l/_r", rule ) && BONENAMERULE_UNDERSCORE == rule && CBoneNameMirror::ParseRule( CORE::CString::Empty, rule ) && BONENAMERULE_AUTO == rule );
        ASSERT_FALSE( CBoneNameMirror::ParseRule( "sideways", rule ) );
        ASSERT_TRUE( "Horn_mirror" == CBoneNameMirror::GetFallbackName( "Horn" ) );
        CRigMirrorPlane plane;
        ASSERT_TRUE( 0 == plane.axis && Near( 0.0f, plane.offset ) && plane.Parse( "z=-0.5" ) && 2 == plane.axis && Near( -0.5f, plane.offset ) && plane.Parse( "y" ) && 1 == plane.axis );
        ASSERT_FALSE( plane.Parse( "w" ) || plane.Parse( "x=" ) || plane.Parse( "x=abc" ) || plane.Parse( "x:1" ) );
        ASSERT_TRUE( 1 == plane.axis );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mirror: bones get proper rotations and no negative scales, weights go to the other side by position, the plane is made symmetric" )
    try
    {
        CAssetScene scene;
        BuildArmScene( scene );
        CRigEditDocument document;
        CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpSetRole );
        op->SetAttribute( "bone", "Arm_L" );
        op->SetAttribute( "role", "arm.left" );
        AddMirror( document, "Hand_L", "Arm_L" );      // any order: parents go first
        CConversionReport report;
        CRigEditApplier applier;
        ASSERT_TRUE( ApplyDocument( document, scene, report, applier ) );
        ASSERT_TRUE( 2 == applier.GetAppliedCount() && 0 == applier.GetSkippedCount() && 0 == applier.GetDegradedCount() );
        ASSERT_TRUE( 6 == scene.m_skins[ 0 ].joints.size() && scene.m_nodes[ scene.FindNode( "Arm_R" ) ].parent == scene.FindNode( "Spine" ) );
        ASSERT_TRUE( scene.m_nodes[ scene.FindNode( "Hand_R" ) ].parent == scene.FindNode( "Arm_R" ) );
        ASSERT_TRUE( IsMirrorBind( scene, "Arm_L", "Arm_R", 0 ) && IsMirrorBind( scene, "Hand_L", "Hand_R", 0 ) );
        ASSERT_TRUE( BindAgreesWithNode( scene, "Arm_R" ) && BindAgreesWithNode( scene, "Hand_R" ) );
        ASSERT_TRUE( NearVector( WorldOf( scene, "Arm_R" ), -0.3f, 1.0f, 0.0f ) && NearVector( WorldOf( scene, "Hand_R" ), -0.9f, 1.0f, 0.0f ) );
        ASSERT_TRUE( BindOf( scene, "Arm_R" )( 0, 1 ) < -0.9f );        // the length axis points at the hand
        ASSERT_TRUE( Near( 0.6f, scene.m_nodes[ scene.FindNode( "Hand_R" ) ].transform.position.y ) );
        ASSERT_TRUE( "arm.right" == applier.GetRoles().GetAttributeValue( "Arm_R" ).AsString() );

        ASSERT_TRUE( SkinIsSound( scene ) );
        for ( UInt32 row=0; row<2; ++row )
        {
            ASSERT_TRUE( Near( 1.0f, WeightOn( scene, 0 + row, "Hand_R" ) ) );
            ASSERT_TRUE( Near( 0.5f, WeightOn( scene, 2 + row, "Arm_R" ) ) && Near( 0.5f, WeightOn( scene, 2 + row, "Hand_R" ) ) );
            ASSERT_TRUE( Near( 0.75f, WeightOn( scene, 4 + row, "Arm_R" ) ) && Near( 0.25f, WeightOn( scene, 4 + row, "Spine" ) ) );
            ASSERT_TRUE( Near( 0.5f, WeightOn( scene, 6 + row, "Spine" ) ) && Near( 0.25f, WeightOn( scene, 6 + row, "Arm_L" ) ) && Near( 0.25f, WeightOn( scene, 6 + row, "Arm_R" ) ) );
            // the source side as it was
            ASSERT_TRUE( Near( 0.75f, WeightOn( scene, 8 + row, "Arm_L" ) ) && Near( 0.5f, WeightOn( scene, 10 + row, "Hand_L" ) ) && Near( 1.0f, WeightOn( scene, 12 + row, "Hand_L" ) ) );
        }

        // applying the operation again adds nothing and changes nothing
        CAssetScene once;
        BuildArmScene( once );
        CRigEditDocument single;
        AddMirror( single, "Arm_L", "Hand_L" );
        CRigEditApplier second;
        ASSERT_TRUE( ApplyDocument( single, once, report, second ) );
        CAssetScene twice;
        BuildArmScene( twice );
        CRigEditDocument repeated;
        AddMirror( repeated, "Arm_L", "Hand_L" );
        AddMirror( repeated, "Arm_L", "Hand_L" );
        CRigEditApplier third;
        ASSERT_TRUE( ApplyDocument( repeated, twice, report, third ) && 2 == third.GetAppliedCount() && 0 == third.GetDegradedCount() );
        ASSERT_TRUE( once.m_nodes.size() == twice.m_nodes.size() && once.m_skins[ 0 ].joints == twice.m_skins[ 0 ].joints );
        ASSERT_TRUE( SubMesh( once ).m_joints.size() == SubMesh( twice ).m_joints.size() );
        for ( UInt32 v=0; v<14; ++v )
        {
            const char* const names[ 6 ] = { "Hips", "Spine", "Arm_L", "Hand_L", "Arm_R", "Hand_R" };
            for ( UInt32 n=0; n<6; ++n )
                ASSERT_TRUE( Near( WeightOn( once, v, names[ n ] ), WeightOn( twice, v, names[ n ] ), 1e-6f ) );
        }

        // the saved document on two fresh imports gives identical scenes
        MakeWorkFolder( "rigmirror" );
        ASSERT_TRUE( single.Save( "work/rigmirror/arms.rigedit.json" ) );
        CRigEditDocument loaded;
        CORE::CString problem;
        ASSERT_TRUE( loaded.Load( "work/rigmirror/arms.rigedit.json", problem ) );
        CAssetScene fresh;
        BuildArmScene( fresh );
        CRigEditApplier fourth;
        ASSERT_TRUE( ApplyDocument( loaded, fresh, report, fourth ) && 1 == fourth.GetAppliedCount() );
        ASSERT_TRUE( SameScenes( once, fresh ) );

        // and back: from the right side the left one comes out as it was
        CRigEditDocument back;
        AddMirror( back, "Arm_R", "Hand_R" );
        CRigEditApplier fifth;
        ASSERT_TRUE( ApplyDocument( back, fresh, report, fifth ) && 1 == fifth.GetAppliedCount() && 0 == fifth.GetDegradedCount() );
        ASSERT_TRUE( 6 == fresh.m_skins[ 0 ].joints.size() && Near( 0.75f, WeightOn( fresh, 8, "Arm_L" ) ) && Near( 0.75f, WeightOn( fresh, 4, "Arm_R" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mirror: vertices without a mirror are counted and left alone; existing counterparts keep or take the bind; another flip axis keeps the rotation proper" )
    try
    {
        CAssetScene scene;
        BuildArmScene( scene );
        scene.m_meshes[ 0 ].subMeshes[ 0 ].m_positions[ 1 * 3 + 1 ] = 1.1f;                 // vertex 1 onto vertex 0: no change of shape there
        scene.m_meshes[ 0 ].subMeshes[ 0 ].m_positions[ 13 * 3 + 2 ] = 0.5f;                // vertex 13 (Hand_L) away from every mirror image
        scene.m_meshes[ 0 ].subMeshes[ 0 ].m_indices.resize( 30 );                          // without the triangles of the last column
        const UInt32 indices[ 3 ] = { 10, 12, 11 };
        for ( UInt32 i=0; i<3; ++i )
            scene.m_meshes[ 0 ].subMeshes[ 0 ].m_indices.push_back( indices[ i ] );
        CRigEditDocument document;
        AddMirror( document, "Arm_L", "Hand_L" );
        CConversionReport report;
        CRigEditApplier applier;
        ASSERT_TRUE( ApplyDocument( document, scene, report, applier ) && 1 == applier.GetDegradedCount() && 1 == report.GetItemCount( REPORTITEM_APPROXIMATION ) );
        ASSERT_TRUE( MessageOf( applier, 1 ).HasSubstr( "unmatched: 1 weighted vertices" ) >= 0 && SkinIsSound( scene ) );
        ASSERT_TRUE( Near( 1.0f, WeightOn( scene, 0, "Hand_R" ) ) );

        // an existing counterpart somewhere else
        BuildArmScene( scene );
        CRigEditDocument keep;
        CORE::CDataNode* op = keep.AddOperation( CRigEditDocument::OpAddBone );
        op->SetAttribute( "name", "Arm_R" );
        op->SetAttribute( "parent", "Spine" );
        SetBind( *op, -0.5f, 1.2f, 0.0f );
        AddMirror( keep, "Arm_L" );
        CRigEditApplier second;
        ASSERT_TRUE( ApplyDocument( keep, scene, report, second ) && 1 == second.GetAppliedCount() && 1 == second.GetDegradedCount() );
        ASSERT_TRUE( 5 == scene.m_skins[ 0 ].joints.size() && NearVector( WorldOf( scene, "Arm_R" ), -0.5f, 1.2f, 0.0f ) );
        ASSERT_TRUE( Near( 0.75f, WeightOn( scene, 4, "Arm_R" ) ) && SkinIsSound( scene ) );

        BuildArmScene( scene );
        CRigEditDocument update;
        op = update.AddOperation( CRigEditDocument::OpAddBone );
        op->SetAttribute( "name", "Arm_R" );
        op->SetAttribute( "parent", "Spine" );
        SetBind( *op, -0.5f, 1.2f, 0.0f );
        op = update.AddOperation( CRigEditDocument::OpAddBone );
        op->SetAttribute( "name", "Claw" );
        op->SetAttribute( "parent", "Arm_R" );
        SetBind( *op, -0.7f, 1.3f, 0.0f );
        op = AddMirror( update, "Arm_L" );
        op->SetAttribute( "existing", "update" );
        op->SetAttribute( "flipAxis", "z" );
        op->SetAttribute( "weights", false );
        CRigEditApplier third;
        ASSERT_TRUE( ApplyDocument( update, scene, report, third ) && 3 == third.GetAppliedCount() );
        ASSERT_TRUE( IsMirrorBind( scene, "Arm_L", "Arm_R", 2 ) && BindAgreesWithNode( scene, "Arm_R" ) && NearVector( WorldOf( scene, "Claw" ), -0.7f, 1.3f, 0.0f ) );
        ASSERT_TRUE( Near( 1.0f, WeightOn( scene, 4, "Spine" ) ) && Near( 0.0f, WeightOn( scene, 4, "Arm_R" ) ) );      // no weights asked for
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mirror: names without a side get a suffix once, bones of the middle stay shared, unclear requests change nothing" )
    try
    {
        CAssetScene scene;
        BuildArmScene( scene );
        CRigEditDocument document;
        CORE::CDataNode* op = document.AddOperation( CRigEditDocument::OpRenameBone );
        op->SetAttribute( "from", "Arm_L" );
        op->SetAttribute( "to", "Wing" );
        AddMirror( document, "Wing", "Spine" );
        AddMirror( document, "Wing", "Spine" );
        CConversionReport report;
        CRigEditApplier applier;
        ASSERT_TRUE( ApplyDocument( document, scene, report, applier ) && 1 == applier.GetAppliedCount() && 2 == applier.GetDegradedCount() );
        ASSERT_TRUE( MessageOf( applier, 2 ).HasSubstr( "kept their influence: Hand_L" ) >= 0 );     // the hand has no counterpart
        ASSERT_TRUE( 5 == scene.m_skins[ 0 ].joints.size() && scene.FindNode( "Wing_mirror" ) >= 0 && scene.FindNode( "Spine_mirror" ) < 0 );
        ASSERT_TRUE( scene.m_nodes[ scene.FindNode( "Wing_mirror" ) ].parent == scene.FindNode( "Spine" ) );
        ASSERT_TRUE( Near( 0.75f, WeightOn( scene, 4, "Wing_mirror" ) ) && SkinIsSound( scene ) );

        // the middle only, both sides, an unknown bone, both directions at once, a broken plane: nothing happens
        BuildArmScene( scene );
        CRigEditDocument refused;
        AddMirror( refused, "Spine" );
        AddMirror( refused, "Arm_L", "Nope" );
        AddMirror( refused, "Arm_L" )->SetAttribute( "plane", "q=1" );
        AddMirror( refused, "Arm_L" )->SetAttribute( "nameRule", "sideways" );
        refused.AddOperation( CRigEditDocument::OpMirrorBones );
        CRigEditApplier second;
        ASSERT_TRUE( ApplyDocument( refused, scene, report, second ) && 5 == second.GetSkippedCount() && 4 == scene.m_skins[ 0 ].joints.size() );

        CRigEditDocument sides;
        op = sides.AddOperation( CRigEditDocument::OpAddBone );
        op->SetAttribute( "name", "Arm_R" );
        op->SetAttribute( "parent", "Spine" );
        SetBind( *op, -0.3f, 1.0f, 0.0f );
        op = sides.AddOperation( CRigEditDocument::OpAddBone );
        op->SetAttribute( "name", "Fin_R" );
        op->SetAttribute( "parent", "Spine" );
        SetBind( *op, -0.4f, 1.0f, 0.0f );
        AddMirror( sides, "Arm_L", "Arm_R" );
        AddMirror( sides, "Arm_L", "Fin_R" );
        CRigEditApplier third;
        ASSERT_TRUE( ApplyDocument( sides, scene, report, third ) && 2 == third.GetAppliedCount() && 2 == third.GetSkippedCount() );
        ASSERT_TRUE( MessageOf( third, 3 ).HasSubstr( "list one side" ) >= 0 && MessageOf( third, 4 ).HasSubstr( "both sides of the plane" ) >= 0 );
        ASSERT_TRUE( 6 == scene.m_skins[ 0 ].joints.size() );

        // weights held by deleteBone nearestNew are in place before the mirror reads them
        BuildArmScene( scene );
        CRigEditDocument held;
        op = held.AddOperation( CRigEditDocument::OpDeleteBone );
        op->SetAttribute( "bone", "Hand_L" );
        op->SetAttribute( "weightsTo", "nearestNew" );
        op = held.AddOperation( CRigEditDocument::OpAddBone );
        op->SetAttribute( "name", "Paw_L" );
        op->SetAttribute( "parent", "Arm_L" );
        SetBind( *op, 1.0f, 1.0f, 0.0f );
        AddMirror( held, "Arm_L", "Paw_L" );
        CRigEditApplier fourth;
        ASSERT_TRUE( ApplyDocument( held, scene, report, fourth ) && 3 == fourth.GetAppliedCount() );
        ASSERT_TRUE( Near( 1.0f, WeightOn( scene, 12, "Paw_L" ) ) && Near( 1.0f, WeightOn( scene, 0, "Paw_R" ) ) && SkinIsSound( scene ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
