/*
 *  assetcookerOGRE_TestApp: Test application for the Ogre 1.x cooker of the asset converter (assetcookerOGRE)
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
#include <string.h>
#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#include "Ogre.h"

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "assetcookerOGRE_CMeshCooker.h"
#include "pluginglueOGRE_CSkinningLayout.h"
#include "pluginglueOGRE_CSkinningPaletteTexture.h"
#include "pluginglueOGRE_CGucefSkinningSubRenderState.h"

#include "TestCookerSupport.h"
#include "TestCookerScenes.h"
#include "TestCookerSkinning.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER::OGRE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef PLUGINGLUE::OGRE::CSkinningLayout TLayout;
typedef PLUGINGLUE::OGRE::CSkinningPaletteTexture TPalette;
typedef PLUGINGLUE::OGRE::CGucefSkinningSubRenderState TState;
typedef GUCEF::map< UInt32, Float32 > TInfluenceMap;

const UInt32 GridVertices = 16;     // 4 x 4

/** The joint and the (unnormalised) weight of influence k of vertex v */
UInt32
JointOf( UInt32 v, UInt32 k, UInt32 bones )
{
    return ( v * 3 + k * 5 ) % bones;
}

Float32
WeightOf( UInt32 v, UInt32 k )
{
    return 1.0f + (Float32) ( ( v * 13 + k * 7 ) % 9 );
}

void
Add3( CAssetSubMesh::TFloatVector& values, Float32 a, Float32 b, Float32 c )
{
    values.push_back( a ); values.push_back( b ); values.push_back( c );
}

/** A scene: a skeleton of 'bones' joints in a chain and a node Body with the mesh SkinMesh, a grid of 4 x 4 vertices of 'influences' weighted joints each */
void
BuildSkinScene( CAssetScene& scene, UInt32 influences, UInt32 bones, UInt32 uvSets, bool withMorph )
{
    CAssetMaterial material;
    material.name = "Cloth";
    scene.materials.push_back( material );
    const UInt32 root = scene.AddNode( "Root" );
    CAssetSkin skin;
    skin.name = "Rig";
    Int32 parent = (Int32) root;
    for ( UInt32 b=0; b<bones; ++b )
    {
        const UInt32 joint = scene.AddNode( "J" + CORE::UInt32ToString( b ), parent );
        scene.nodes[ joint ].transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.1f, 0.0f, 0.0f );
        skin.joints.push_back( joint );
        MATH::TFloat32Matrix4D inverse;
        inverse.SetTranslation( MATH::TFloat32Matrix4D::TVector3( -0.1f * (Float32) ( b + 1 ), 0.0f, 0.0f ) );
        skin.inverseBindMatrices.push_back( inverse );
        parent = (Int32) joint;
    }
    skin.skeletonRoot = bones > 0 ? (Int32) skin.joints[ 0 ] : -1;
    scene.skins.push_back( skin );

    CAssetMesh mesh;
    mesh.name = "SkinMesh";
    CAssetSubMesh subMesh;
    subMesh.materialIndex = 0;
    subMesh.influencesPerVertex = influences;
    for ( UInt32 y=0; y<4; ++y )
    {
        for ( UInt32 x=0; x<4; ++x )
        {
            const UInt32 v = y * 4 + x;
            Add3( subMesh.positions, 0.5f * (Float32) x - 0.75f, 0.5f * (Float32) y - 0.75f, 0.1f * (Float32) ( v % 3 ) );
            Add3( subMesh.normals, 0.0f, 0.0f, 1.0f );
            for ( UInt32 u=0; u<uvSets; ++u )
            {
                subMesh.uvSets[ u ].push_back( (Float32) x / 3.0f );
                subMesh.uvSets[ u ].push_back( (Float32) y / 3.0f );
            }
            for ( UInt32 k=0; k<influences; ++k )
            {
                subMesh.joints.push_back( JointOf( v, k, bones ) );
                subMesh.weights.push_back( WeightOf( v, k ) );
            }
        }
    }
    for ( UInt32 y=0; y<3; ++y )
    {
        for ( UInt32 x=0; x<3; ++x )
        {
            const UInt32 a = y * 4 + x;
            const UInt32 indices[ 6 ] = { a, a + 1, a + 5, a, a + 5, a + 4 };
            subMesh.indices.insert( subMesh.indices.end(), indices, indices + 6 );
        }
    }
    if ( withMorph )
    {
        CAssetMorphTarget target;
        target.name = "Puff";
        for ( UInt32 v=0; v<GridVertices; ++v )
        {
            Add3( target.positionDeltas, 0.0f, 0.0f, 0.1f );
            Add3( target.normalDeltas, 0.0f, 0.0f, 0.0f );
        }
        subMesh.morphTargets.push_back( target );
    }
    mesh.subMeshes.push_back( subMesh );
    scene.meshes.push_back( mesh );
    const UInt32 body = scene.AddNode( "Body", (Int32) root );
    scene.nodes[ body ].mesh = 0;
    scene.nodes[ body ].skin = 0;
}

/** The matrix of bone b as rows of a 3x4 matrix: turned about z, scaled, moved */
void
MakeRows( UInt32 b, Float32 rows[ 12 ] )
{
    const Float32 a = 0.5f * sinf( 0.9f * (Float32) b + 0.3f );
    const Float32 s = 1.0f + 0.05f * (Float32) ( b % 3 );
    rows[ 0 ] = s * cosf( a ); rows[ 1 ] = -s * sinf( a ); rows[ 2 ] = 0.0f; rows[ 3 ] = 0.3f * sinf( 1.3f * (Float32) b );
    rows[ 4 ] = s * sinf( a ); rows[ 5 ] = s * cosf( a );  rows[ 6 ] = 0.0f; rows[ 7 ] = 0.3f * cosf( 0.7f * (Float32) b );
    rows[ 8 ] = 0.0f;          rows[ 9 ] = 0.0f;           rows[ 10 ] = s;   rows[ 11 ] = 0.1f * (Float32) ( b % 4 );
}

/**
 *  The influences of a vertex of a cooked submesh, as the shader reads them: group 0 from the blend elements, the groups after it from the texture
 *  coordinate sets 'sets' (indices, weights); false when an element is missing or of another type
 */
bool
ReadInfluences( Ogre::SubMesh* subMesh, const TLayout::TSetVector& sets, UInt32 groups, UInt32 vertex, TInfluenceMap& influences )
{
    influences.clear();
    Ogre::VertexData* data = subMesh->vertexData;
    // every buffer of the submesh once: the elements may share one
    typedef GUCEF::map< unsigned short, const UInt8* > TBaseMap;
    TBaseMap bases;
    const Ogre::VertexBufferBinding::VertexBufferBindingMap& bindings = data->vertexBufferBinding->getBindings();
    for ( Ogre::VertexBufferBinding::VertexBufferBindingMap::const_iterator b = bindings.begin(); b != bindings.end(); ++b )
        bases[ b->first ] = static_cast< const UInt8* >( b->second->lock( Ogre::HardwareBuffer::HBL_READ_ONLY ) );

    bool ok = true;
    for ( UInt32 g=0; g<groups && ok; ++g )
    {
        const Ogre::VertexElementSemantic indexSemantic = 0 == g ? Ogre::VES_BLEND_INDICES : Ogre::VES_TEXTURE_COORDINATES;
        const Ogre::VertexElementSemantic weightSemantic = 0 == g ? Ogre::VES_BLEND_WEIGHTS : Ogre::VES_TEXTURE_COORDINATES;
        const unsigned short indexSet = 0 == g ? 0 : (unsigned short) sets[ 2 * ( g - 1 ) ];
        const unsigned short weightSet = 0 == g ? 0 : (unsigned short) sets[ 2 * ( g - 1 ) + 1 ];
        const Ogre::VertexElement* indexElement = data->vertexDeclaration->findElementBySemantic( indexSemantic, indexSet );
        const Ogre::VertexElement* weightElement = data->vertexDeclaration->findElementBySemantic( weightSemantic, weightSet );
        if ( GUCEF_NULL == indexElement || GUCEF_NULL == weightElement || Ogre::VET_USHORT4 != indexElement->getType() || Ogre::VET_FLOAT4 != weightElement->getType() )
        {
            ok = false;
            break;
        }
        UInt16 handles[ 4 ];
        Float32 weights[ 4 ];
        memcpy( handles, bases[ indexElement->getSource() ] + (size_t) vertex * bindings.find( indexElement->getSource() )->second->getVertexSize() + indexElement->getOffset(), sizeof( handles ) );
        memcpy( weights, bases[ weightElement->getSource() ] + (size_t) vertex * bindings.find( weightElement->getSource() )->second->getVertexSize() + weightElement->getOffset(), sizeof( weights ) );
        for ( UInt32 k=0; k<4; ++k )
            if ( weights[ k ] > 0.0f )
                influences[ handles[ k ] ] += weights[ k ];
    }
    for ( Ogre::VertexBufferBinding::VertexBufferBindingMap::const_iterator b = bindings.begin(); b != bindings.end(); ++b )
        b->second->unlock();
    return ok;
}

/** The arguments of a line 'gucef_skinning name value name "value"...' of the script given to the state */
bool
ParseSkinningLine( const CORE::CString& script, const CORE::CString& materialName, TState& state )
{
    const CORE::CString::StringVector lines = script.ParseElements( '\n', false );
    bool inMaterial = false;
    for ( size_t l=0; l<lines.size(); ++l )
    {
        if ( lines[ l ].HasSubstr( "material \"" + materialName + "\"" ) >= 0 )
            inMaterial = true;
        else
        if ( lines[ l ].HasSubstr( "material \"" ) >= 0 )
            inMaterial = false;
        const Int32 at = lines[ l ].HasSubstr( "gucef_skinning " );
        if ( !inMaterial || at < 0 )
            continue;
        // tokens split at spaces, a quoted token is one
        GUCEF::vector< CORE::CString > tokens;
        const char* text = lines[ l ].C_String() + at + 15;
        CORE::CString current;
        bool quoted = false;
        for ( const char* c=text; '\0' != *c; ++c )
        {
            if ( '"' == *c )
                quoted = !quoted;
            else
            if ( ' ' == *c && !quoted )
            {
                if ( !current.IsNULLOrEmpty() )
                    tokens.push_back( current );
                current.Clear();
            }
            else
                current += *c;
        }
        if ( !current.IsNULLOrEmpty() )
            tokens.push_back( current );
        if ( 0 != tokens.size() % 2 )
            return false;
        for ( size_t t=0; t+1<tokens.size(); t+=2 )
            if ( !state.setParameter( tokens[ t ].STL_String(), tokens[ t + 1 ].STL_String() ) )
                return false;
        return true;
    }
    return false;
}
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookerSkinningTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Skinning plan: up to four influences stay with Ogre; more take the GUCEF skinning in every submesh, with the sets after the UV sets, the names of the material variant and the script line" )
    try
    {
        CAssetScene scene;
        BuildSkinScene( scene, 4, 24, 1, false );
        CAssetMesh merged;
        CMeshPreparation::MergeSubMeshesByMaterial( scene.meshes[ 0 ], merged );
        CMeshCooker::TSkinningPlanVector plans;
        CORE::CString problem;
        ASSERT_TRUE( CMeshCooker::PlanSkinning( scene, merged, 24, plans, problem ) && 1 == plans.size() && 0 == plans[ 0 ].influences );

        // six entries per vertex, of which four have a weight: still Ogre
        scene.meshes[ 0 ].subMeshes[ 0 ].influencesPerVertex = 6;
        scene.meshes[ 0 ].subMeshes[ 0 ].joints.assign( 6 * GridVertices, 0 );
        scene.meshes[ 0 ].subMeshes[ 0 ].weights.assign( 6 * GridVertices, 0.0f );
        for ( UInt32 v=0; v<GridVertices; ++v )
            for ( UInt32 k=0; k<4; ++k )
            {
                scene.meshes[ 0 ].subMeshes[ 0 ].joints[ v * 6 + k ] = k;
                scene.meshes[ 0 ].subMeshes[ 0 ].weights[ v * 6 + k ] = 0.25f;
            }
        CMeshPreparation::MergeSubMeshesByMaterial( scene.meshes[ 0 ], merged );
        ASSERT_TRUE( CMeshCooker::PlanSkinning( scene, merged, 24, plans, problem ) && 0 == plans[ 0 ].influences );

        CAssetScene wide;
        BuildSkinScene( wide, 11, 24, 2, false );
        wide.meshes[ 0 ].subMeshes[ 0 ].tangents.assign( 4 * GridVertices, 0.0f );
        CMeshPreparation::MergeSubMeshesByMaterial( wide.meshes[ 0 ], merged );
        ASSERT_TRUE( CMeshCooker::PlanSkinning( wide, merged, 24, plans, problem ) && 1 == plans.size() );
        ASSERT_TRUE( 11 == plans[ 0 ].influences && plans[ 0 ].normals && plans[ 0 ].tangents );
        // 11 influences are three groups: four texture coordinate sets after the UV sets 0 and 1, never the tangent set
        ASSERT_TRUE( 4 == plans[ 0 ].sets.size() && 2 == plans[ 0 ].sets[ 0 ] && 3 == plans[ 0 ].sets[ 1 ] && 4 == plans[ 0 ].sets[ 2 ] && 5 == plans[ 0 ].sets[ 3 ] );
        ASSERT_TRUE( "Cloth/skinned=11x2nt" == CMeshCooker::GetSkinnedMaterialName( "Cloth", plans[ 0 ], 2 ) );
        ASSERT_TRUE( "gucef_skinning influences 11 sets \"2 3 4 5\" normals true tangents true" == CMeshCooker::GetSkinningScript( plans[ 0 ] ) );

        // a skeleton or a joint beyond the palette is refused by name
        ASSERT_FALSE( CMeshCooker::PlanSkinning( wide, merged, 1025, plans, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "the skeleton has 1025 bones: the skinning palette holds at most 1024 per skeleton" ) >= 0 );
        merged.subMeshes[ 0 ].joints[ 0 ] = 1500;
        ASSERT_FALSE( CMeshCooker::PlanSkinning( wide, merged, 24, plans, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "has a weight on joint 1500" ) >= 0 );
        merged.subMeshes[ 0 ].joints[ 0 ] = JointOf( 0, 0, 24 );

        // the one mesh with a submesh that has no weights: refused, Ogre and the GUCEF skinning cannot skin one mesh together
        CAssetSubMesh plain = merged.subMeshes[ 0 ];
        plain.influencesPerVertex = 0;
        plain.joints.clear();
        plain.weights.clear();
        plain.materialIndex = -1;
        merged.subMeshes.push_back( plain );
        ASSERT_FALSE( CMeshCooker::PlanSkinning( wide, merged, 24, plans, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "submesh 1 has no skin weights" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Skinning by the GPU: the profile decides on it, on the bones of a submesh and on the influences of a vertex; the materials are variants with a hardware_skinning line" )
    try
    {
        CAssetScene scene;
        BuildSkinScene( scene, 4, 24, 1, false );
        CCookProfile profile;
        CAssetMesh prepared;
        CMeshCooker::TSkinningPlanVector plans;
        CConversionReport report;
        // the bones are rounded up, up to the limit of the profile
        ASSERT_TRUE( CMeshCooker::PrepareSubMeshes( scene, 0, 24, profile, prepared, plans, &report ) && 1 == plans.size() );
        ASSERT_TRUE( 0 == plans[ 0 ].influences && 32 == plans[ 0 ].bones && 4 == plans[ 0 ].weights && !plans[ 0 ].tangents );
        ASSERT_TRUE( "Cloth/hwskin=32x4" == CMeshCooker::GetSkinnedMaterialName( "Cloth", plans[ 0 ], 1 ) && "hardware_skinning 32 4 linear" == CMeshCooker::GetSkinningScript( plans[ 0 ] ) );
        profile.maxBonesPerSubMesh = 25;
        ASSERT_TRUE( CMeshCooker::PrepareSubMeshes( scene, 0, 24, profile, prepared, plans, &report ) && 25 == plans[ 0 ].bones );
        // fewer bones than the submesh uses: split, each part within the limit
        profile.maxBonesPerSubMesh = 16;
        ASSERT_TRUE( CMeshCooker::PrepareSubMeshes( scene, 0, 24, profile, prepared, plans, &report ) && 1 < plans.size() && plans.size() == prepared.subMeshes.size() );
        for ( size_t s=0; s<plans.size(); ++s )
            ASSERT_TRUE( 0 < plans[ s ].bones && 16 >= plans[ s ].bones );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "use more than 16 bones" ) );
        // the off switch, and a mesh without a skin: no variant
        profile.hardwareSkinning = false;
        ASSERT_TRUE( CMeshCooker::PrepareSubMeshes( scene, 0, 24, profile, prepared, plans, GUCEF_NULL ) && 0 == plans[ 0 ].bones );
        ASSERT_TRUE( "Cloth" == CMeshCooker::GetSkinnedMaterialName( "Cloth", plans[ 0 ], 1 ) && CMeshCooker::GetSkinningScript( plans[ 0 ] ).IsNULLOrEmpty() );
        ASSERT_TRUE( CMeshCooker::PrepareSubMeshes( scene, 0, 0, CCookProfile(), prepared, plans, GUCEF_NULL ) && 0 == plans[ 0 ].bones );

        // 11 influences: all of them on the desktop, 8 and 4 when the profile keeps that many
        CAssetScene wide;
        BuildSkinScene( wide, 11, 24, 1, false );
        ASSERT_TRUE( CMeshCooker::PrepareSubMeshes( wide, 0, 24, CCookProfile(), prepared, plans, GUCEF_NULL ) && 11 == plans[ 0 ].influences && 0 == plans[ 0 ].bones );
        CCookProfile narrow;
        narrow.maxInfluences = 8;
        ASSERT_TRUE( CMeshCooker::PrepareSubMeshes( wide, 0, 24, narrow, prepared, plans, GUCEF_NULL ) && 8 == plans[ 0 ].influences );
        CConversionReport reduced;
        ASSERT_TRUE( CMeshCooker::PrepareSubMeshes( wide, 0, 24, CCookProfile( "mobile" ), prepared, plans, &reduced ) && 0 == plans[ 0 ].influences && 4 == plans[ 0 ].weights );
        ASSERT_TRUE( ReportHas( reduced, REPORTITEM_APPROXIMATION, "influences; reduced to the strongest 4" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    const UInt32 counts[ 3 ] = { 8, 12, 16 };
    for ( UInt32 c=0; c<3; ++c )
    {
        const UInt32 influences = counts[ c ];
        const CORE::CString title = "Skinning: a mesh with " + CORE::UInt32ToString( influences ) + " influences per vertex is cooked with every influence as a global bone handle, normalised, none dropped, and its material has the gucef_skinning line the runtime classes read back";
        GUCEF_TESTFW_TESTCASE( title.C_String() )
        try
        {
            const UInt32 bones = 24;
            const CORE::CString folder = "skinning" + CORE::UInt32ToString( influences );
            const Ogre::String group = "CookerSkinning" + CORE::UInt32ToString( influences ).STL_String();
            MakeWorkFolder( folder );
            CAssetScene scene;
            BuildSkinScene( scene, influences, bones, 1, false );
            CCookSettings settings;
            // the vertices are compared with those of the source by their number
            settings.profile.optimiseIndices = false;
            CCookSettings::SAsset asset;
            ASSERT_TRUE( MakeIntermediate( scene, folder, "Props/Skin.fbx", asset ) );
            settings.assets.push_back( asset );
            CConversionReport report;
            ASSERT_TRUE( CookIntermediate( folder, settings, report ) );
            ASSERT_FALSE( report.HasFailures() );
            ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "skinned with " + CORE::UInt32ToString( influences ) + " influences per vertex" ) );
            ASSERT_FALSE( ReportHas( report, REPORTITEM_APPROXIMATION, "reduced to the strongest 4" ) );
            ASSERT_TRUE( UseOgreGroup( group, GetProfileDir( folder ) ) );

            Ogre::MeshPtr mesh = Ogre::MeshManager::getSingleton().load( "pack/Props/Skin/SkinMesh.mesh", group );
            ASSERT_TRUE( (bool) mesh && 1 == mesh->getNumSubMeshes() && mesh->hasSkeleton() );
            if ( mesh && 1 == mesh->getNumSubMeshes() )
            {
                ASSERT_TRUE( bones == mesh->getSkeleton()->getNumBones() );
                Ogre::SubMesh* subMesh = mesh->getSubMesh( 0 );
                // no bone assignments: Ogre does not skin this mesh
                ASSERT_TRUE( subMesh->getBoneAssignments().empty() && GridVertices == subMesh->vertexData->vertexCount );

                // the material variant and the line of its script
                const CORE::CString materialName = subMesh->getMaterialName();
                ASSERT_TRUE( materialName.HasSubstr( "/skinned=" + CORE::UInt32ToString( influences ) + "x1n" ) >= 0 );
                const CORE::CString script = ReadVfsText( GetProfileDir( folder ) + "/pack/Props/Skin/Skin.material" );
                TState state;
                ASSERT_TRUE( ParseSkinningLine( script, materialName, state ) );
                CORE::CString problem;
                ASSERT_TRUE( state.IsValid( problem ) );
                ASSERT_TRUE( influences == state.GetInfluences() && state.GetSkinNormals() && !state.GetSkinTangents() );
                TLayout::TSetVector expected;
                ASSERT_TRUE( TLayout::ChooseExtraSets( 1, influences, expected, problem ) && expected == state.GetSets() );

                // every vertex: the influences the shader reads are those of the source, normalised
                const UInt32 groups = TLayout::GetGroupCount( influences );
                // no other texture coordinate set than 0 and those of the groups
                for ( unsigned short set=1; set<8; ++set )
                {
                    bool used = false;
                    for ( size_t i=0; i<state.GetSets().size(); ++i )
                        used = used || state.GetSets()[ i ] == set;
                    ASSERT_TRUE( used == ( GUCEF_NULL != subMesh->vertexData->vertexDeclaration->findElementBySemantic( Ogre::VES_TEXTURE_COORDINATES, set ) ) );
                }
                UInt32 wrong = 0;
                TPalette palette( 64 );
                UInt32 base = 0;
                ASSERT_TRUE( palette.Allocate( bones, base ) );
                for ( UInt32 b=0; b<bones; ++b )
                {
                    Float32 rows[ 12 ];
                    MakeRows( b, rows );
                    ASSERT_TRUE( palette.SetMatrix( base, b, rows ) );
                }
                const CAssetSubMesh& source = scene.meshes[ 0 ].subMeshes[ 0 ];
                Float32 farthest = 0.0f;
                for ( UInt32 v=0; v<GridVertices; ++v )
                {
                    TInfluenceMap read;
                    if ( !ReadInfluences( subMesh, state.GetSets(), groups, v, read ) )
                    {
                        ++wrong;
                        continue;
                    }
                    Float32 total = 0.0f;
                    for ( UInt32 k=0; k<influences; ++k )
                        total += WeightOf( v, k );
                    Float32 sum = 0.0f;
                    if ( read.size() != influences )
                        ++wrong;
                    for ( UInt32 k=0; k<influences; ++k )
                    {
                        const TInfluenceMap::const_iterator found = read.find( JointOf( v, k, bones ) );
                        if ( found == read.end() || fabsf( found->second - WeightOf( v, k ) / total ) > 1.0e-6f )
                            ++wrong;
                    }
                    for ( TInfluenceMap::const_iterator i = read.begin(); i != read.end(); ++i )
                        sum += i->second;
                    if ( fabsf( sum - 1.0f ) > 1.0e-5f )
                        ++wrong;

                    // the skinned position with what was read, and with the source: the palette is the shared truth
                    Float32 fromMesh[ 3 ] = { 0, 0, 0 }, fromSource[ 3 ] = { 0, 0, 0 };
                    const Float32* p = &source.positions[ v * 3 ];
                    for ( TInfluenceMap::const_iterator i = read.begin(); i != read.end(); ++i )
                    {
                        Float32 rows[ 12 ];
                        palette.GetMatrix( base + i->first, rows );
                        for ( UInt32 r=0; r<3; ++r )
                            fromMesh[ r ] += i->second * ( rows[ 4 * r ] * p[ 0 ] + rows[ 4 * r + 1 ] * p[ 1 ] + rows[ 4 * r + 2 ] * p[ 2 ] + rows[ 4 * r + 3 ] );
                    }
                    for ( UInt32 k=0; k<influences; ++k )
                    {
                        Float32 rows[ 12 ];
                        palette.GetMatrix( base + JointOf( v, k, bones ), rows );
                        for ( UInt32 r=0; r<3; ++r )
                            fromSource[ r ] += WeightOf( v, k ) / total * ( rows[ 4 * r ] * p[ 0 ] + rows[ 4 * r + 1 ] * p[ 1 ] + rows[ 4 * r + 2 ] * p[ 2 ] + rows[ 4 * r + 3 ] );
                    }
                    for ( UInt32 r=0; r<3; ++r )
                        farthest = std::max( farthest, fabsf( fromMesh[ r ] - fromSource[ r ] ) );
                }
                ASSERT_TRUE( 0 == wrong );
                ASSERT_TRUE( farthest < 1.0e-5f );
            }
            mesh.reset();
            DropOgreGroup( group );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Skinning cook test: " << e.getDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }

    struct SRefusal
    {
        const char* folder;
        UInt32 influences;
        UInt32 bones;
        UInt32 uvSets;
        bool morph;
        const char* message;
        const char* consequence;
    };
    // the skeleton of 1025 bones is refused by Ogre itself (1024 per skeleton): the mesh is then not cooked without its skin
    const SRefusal refusals[ 4 ] =
    {
        { "skinning17", 17, 24, 1, false, "has 17 influences: the GUCEF skinning takes at most 16", "the skinning is refused" },
        { "skinning1025", 6, 1025, 1, false, "Exceeded the maximum number of bones per skeleton", "the mesh is skinned and its skeleton was not cooked" },
        { "skinningsets", 16, 24, 2, false, "has 2 UV set(s) and 16 influences per vertex", "the skinning is refused" },
        { "skinningmorph", 6, 24, 1, true, "has morph targets and more than 4 influences per vertex in its mesh", "the skinning is refused" }
    };
    for ( UInt32 i=0; i<4; ++i )
    {
        const SRefusal refusal = refusals[ i ];
        const CORE::CString title = CORE::CString( "Skinning: refused by name, nothing cooked: " ) + refusal.message;
        GUCEF_TESTFW_TESTCASE( title.C_String() )
        try
        {
            MakeWorkFolder( refusal.folder );
            CAssetScene scene;
            BuildSkinScene( scene, refusal.influences, refusal.bones, refusal.uvSets, refusal.morph );
            CCookSettings settings;
            CCookSettings::SAsset asset;
            ASSERT_TRUE( MakeIntermediate( scene, refusal.folder, "Props/Skin.fbx", asset ) );
            settings.assets.push_back( asset );
            CConversionReport report;
            const bool cooked = CookIntermediate( refusal.folder, settings, report );
            ASSERT_TRUE( !cooked || report.HasFailures() );
            ASSERT_TRUE( ReportHas( report, REPORTITEM_ERROR, refusal.message ) );
            ASSERT_TRUE( ReportHas( report, REPORTITEM_ERROR, refusal.consequence ) );
            ASSERT_FALSE( VfsFileExists( GetProfileDir( refusal.folder ) + "/pack/Props/Skin/SkinMesh.mesh" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        GUCEF_TESTFW_TESTCASE_END
    }
}

/*-------------------------------------------------------------------------*/
