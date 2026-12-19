/*
 *  assetcookerOGRENEXT_TestApp: Test application for the OgreNext cooker of the asset converter (assetcookerOGRENEXT)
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "OgreMesh2.h"
#include "OgreSubMesh2.h"
#include "Vao/OgreIndexBufferPacked.h"
#include "Vao/OgreVertexArrayObject.h"
#include "Vao/OgreVertexBufferPacked.h"

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#include "pluginglueOGRENEXT_COgreNextLineLockScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#include "assetcookerOGRENEXT_COgreNextCookEnvironment.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H
#include "assetcookerOGRENEXT_CMeshCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CMESHCOOKER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H
#include "assetcookerOGRENEXT_CSkeletonCooker.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_CSKELETONCOOKER_H ? */

#include "TestCookerScenes.h"
#include "TestOgreNextCookSupport.h"
#include "TestOgreNextMeshes.h"
#include "TestOgreNextReadMesh.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER::OGRENEXT;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef GUCEF::vector< UInt32 > TNodes;

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
NamesOfMaterials( const CAssetScene& scene )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    for ( size_t m=0; m<scene.materials.size(); ++m )
        names.push_back( "pack/" + scene.materials[ m ].name );
    return names;
}

/*-------------------------------------------------------------------------*/

/** Whether the values from 'first' are those expected */
bool
HasValues( const GUCEF::vector< Float32 >& values, size_t first, Float32 a, Float32 b )
{GUCEF_TRACE;

    return values.size() > first + 1 && IsNearValue( values[ first ], a ) && IsNearValue( values[ first + 1 ], b );
}

} // namespace

/*-------------------------------------------------------------------------*/

static void
TestSkinnedMesh( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mesh: a skinned mesh is read back with its submeshes, materials, vertex streams, bounds and bone maps" )
    try
    {
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        CAssetScene scene;
        BuildCharacterScene( scene, "work/mesh" );
        CConversionReport report;
        report.SelectAsset( "rig" );
        const CMaterialPlanTable plans( scene, report );
        CSkeletonCooker skeleton( scene, report );
        ASSERT_TRUE( skeleton.Build( 0, "rig/Rig.skeleton" ) );
        CMeshCooker cooker( environment, scene, plans, report );
        ASSERT_TRUE( cooker.Build( 0, "rig/Body.mesh", NamesOfMaterials( scene ), "pack/default", skeleton.GetSkeleton(), TNodes( 1, 7 ) ) );
        ASSERT_TRUE( cooker.Save( "work/mesh/Body.mesh" ) );
        cooker.Destroy();
        ASSERT_TRUE( !cooker.GetMesh() );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_INFO, "tangents of submesh 1" ) );

        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        const CTestOgreNextReadMesh read( environment, "work/mesh/Body.mesh" );
        ASSERT_TRUE( read.Get() && 2 == read.Get()->getNumSubMeshes() );
        if ( read.Get() && 2 == read.Get()->getNumSubMeshes() )
        {
            ASSERT_TRUE( "rig/Rig.skeleton" == read.Get()->getSkeletonName() );
            ASSERT_TRUE( "pack/Skin" == read.Get()->getSubMesh( 0 )->getMaterialName() && "pack/Armour" == read.Get()->getSubMesh( 1 )->getMaterialName() );
            ASSERT_TRUE( 8 == read.GetVertexCount( 0 ) && 3 == read.GetVertexCount( 1 ) );
            ASSERT_TRUE( 12 == read.GetVao( 0 )->getIndexBuffer()->getNumElements() && Ogre::IndexBufferPacked::IT_16BIT == read.GetVao( 0 )->getIndexBuffer()->getIndexType() );
            ASSERT_TRUE( read.Get()->getAabb().mCenter.positionEquals( Ogre::Vector3::ZERO ) && read.Get()->getAabb().mHalfSize.positionEquals( Ogre::Vector3( 1.0f, 1.0f, 0.0f ) ) );
            ASSERT_TRUE( IsNearValue( read.Get()->getBoundingSphereRadius(), 1.41421356f ) );
            // the shadow pass has the buffers of the normal pass
            ASSERT_TRUE( 1 == read.Get()->getSubMesh( 0 )->mVao[ Ogre::VpShadow ].size() );

            // the armour has a normal map: tangents along the texture coordinate, right-handed; and masks, but no colours
            const GUCEF::vector< Float32 > tangents = read.GetFloats( 1, Ogre::VES_TANGENT );
            ASSERT_TRUE( 12 == tangents.size() );
            if ( 12 == tangents.size() )
                ASSERT_TRUE( IsNearValue( tangents[ 0 ], 1.0f ) && IsNearValue( tangents[ 1 ], 0.0f ) && IsNearValue( tangents[ 3 ], 1.0f ) );
            ASSERT_FALSE( read.HasElement( 0, Ogre::VES_TANGENT ) || read.HasElement( 0, Ogre::VES_SPECULAR ) || read.HasElement( 1, Ogre::VES_DIFFUSE ) );
            GUCEF::vector< UInt8 > masks;
            Ogre::VertexElementType type = Ogre::VET_FLOAT1;
            ASSERT_TRUE( read.GetElement( 1, Ogre::VES_SPECULAR, 0, type, masks ) && Ogre::VET_UBYTE4_NORM == type && 12 == masks.size() );
            if ( 12 == masks.size() )
                ASSERT_TRUE( 0 == masks[ 0 ] && 128 == masks[ 4 ] && 255 == masks[ 8 ] && 64 == masks[ 1 ] && 0 == masks[ 2 ] && 255 == masks[ 3 ] );

            // the influences: bones 0 to 3 for the first submesh
            GUCEF::vector< UInt8 > bones;
            const GUCEF::vector< Float32 > weights = read.GetFloats( 0, Ogre::VES_BLEND_WEIGHTS );
            ASSERT_TRUE( read.GetElement( 0, Ogre::VES_BLEND_INDICES, 0, type, bones ) && bones.size() == 32 && weights.size() == 32 );
            const Ogre::SubMesh::IndexMap& map = read.Get()->getSubMesh( 0 )->mBlendIndexToBoneIndexMap;
            ASSERT_TRUE( 4 == map.size() );
            bool complete = 32 == weights.size();
            for ( size_t v=0; v<8 && complete; ++v )
                complete = IsNearValue( weights[ v*4 ] + weights[ v*4+1 ] + weights[ v*4+2 ] + weights[ v*4+3 ], 1.0f );
            ASSERT_TRUE( complete );
            if ( 32 == bones.size() && 32 == weights.size() && 4 == map.size() )
                ASSERT_TRUE( IsNearValue( weights[ 0 ], 0.3f ) && 0 == map[ bones[ 0 ] ] && IsNearValue( weights[ 16 ], 1.0f ) && 2 == map[ bones[ 16 ] ] );
        }
        // a vertex of the armour has one bone; the places of the other three indices hold 0
        GUCEF::vector< UInt8 > armourBones;
        Ogre::VertexElementType armourType = Ogre::VET_FLOAT1;
        ASSERT_TRUE( read.GetElement( 1, Ogre::VES_BLEND_INDICES, 0, armourType, armourBones ) && 12 == armourBones.size() );
        for ( size_t i=0; i<armourBones.size(); ++i )
            ASSERT_TRUE( 0 == armourBones[ i ] );
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestManyBones( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mesh: a submesh with more bones than a submesh of the file can have is split, and meshes with skeletons of one name do not mix them up" )
    try
    {
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        CConversionReport report;
        report.SelectAsset( "chain" );
        static const UInt32 boneCounts[] = { 400, 12 };
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            const UInt32 boneCount = boneCounts[ pass ];
            CAssetScene scene;
            BuildManyBonesScene( scene, boneCount );
            const CMaterialPlanTable plans( scene, report );
            CSkeletonCooker skeleton( scene, report );
            ASSERT_TRUE( skeleton.Build( 0, "chain/Chain.skeleton" ) );
            CMeshCooker cooker( environment, scene, plans, report );
            const CORE::CString path = "work/mesh/Ribbon" + CORE::UInt32ToString( boneCount ) + ".mesh";
            ASSERT_TRUE( cooker.Build( 0, "chain/Ribbon.mesh", NamesOfMaterials( scene ), "pack/default", skeleton.GetSkeleton(), TNodes() ) && cooker.Save( path ) );
            ASSERT_TRUE( ReportHasItem( report, REPORTITEM_INFO, "split by bone subsets into 2 submeshes" ) );

            PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
            const CTestOgreNextReadMesh read( environment, path );
            ASSERT_TRUE( read.Get() && read.Get()->getNumSubMeshes() == ( 0 == pass ? 2u : 1u ) );
            if ( !read.Get() )
                continue;
            UInt32 indices = 0;
            bool right = true;
            for ( UInt32 s=0; s<read.Get()->getNumSubMeshes(); ++s )
            {
                indices += (UInt32) read.GetVao( s )->getIndexBuffer()->getNumElements();
                const Ogre::SubMesh::IndexMap& map = read.Get()->getSubMesh( s )->mBlendIndexToBoneIndexMap;
                right = right && !map.empty() && map.size() <= 255 && "pack/default" == read.Get()->getSubMesh( s )->getMaterialName();

                // the strongest influence of a vertex is the bone of its quad
                const GUCEF::vector< Float32 > positions = read.GetFloats( s, Ogre::VES_POSITION );
                GUCEF::vector< UInt8 > bones;
                Ogre::VertexElementType type = Ogre::VET_FLOAT1;
                right = read.GetElement( s, Ogre::VES_BLEND_INDICES, 0, type, bones ) && Ogre::VET_UBYTE4 == type && right;
                for ( size_t v=0; v*4<bones.size() && right; ++v )
                    right = bones[ v*4 ] < map.size() && map[ bones[ v*4 ] ] == (UInt32) ( positions[ v*3 ] * 10.0f + 0.5f );
            }
            ASSERT_TRUE( right );
            ASSERT_TRUE( indices == boneCount * 6 );
        }
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestTextureCoordinates( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mesh: the transforms of the textures are in the texture coordinates, a set of its own for each that differs, and an unlit mesh keeps those of the source" )
    try
    {
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        CAssetScene scene;
        BuildMaterialScene( scene, "work/mesh" );
        // Bumpy reads the same set twice, once as it is and once with a transform
        scene.materials[ 3 ].baseColorTexture = CAssetTextureReference( 0 );
        scene.materials[ 3 ].normalTexture.hasTransform = true;
        scene.materials[ 3 ].normalTexture.tiling[ 0 ] = 3.0f;
        scene.materials[ 3 ].normalTexture.tiling[ 1 ] = 5.0f;
        // Glow is not lit
        scene.materials[ 4 ].unlit = true;
        scene.materials[ 4 ].baseColorTexture = scene.materials[ 0 ].baseColorTexture;
        CConversionReport report;
        report.SelectAsset( "board" );
        const CMaterialPlanTable plans( scene, report );
        CMeshCooker cooker( environment, scene, plans, report );
        ASSERT_TRUE( cooker.Build( 0, "board/Board.mesh", NamesOfMaterials( scene ), "pack/default", PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr(), TNodes() ) );
        ASSERT_TRUE( cooker.Save( "work/mesh/Board.mesh" ) );

        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        const CTestOgreNextReadMesh read( environment, "work/mesh/Board.mesh" );
        ASSERT_TRUE( read.Get() && 10 == read.Get()->getNumSubMeshes() );
        if ( read.Get() && 10 == read.Get()->getNumSubMeshes() )
        {
            // the first vertex has (0, 1), the second (1, 1) and the third (1, 0) in both sets
            const GUCEF::vector< Float32 > first = read.GetFloats( 0, Ogre::VES_TEXTURE_COORDINATES, 0 );
            const GUCEF::vector< Float32 > second = read.GetFloats( 0, Ogre::VES_TEXTURE_COORDINATES, 1 );
            ASSERT_TRUE( HasValues( first, 0, 0.0f, 1.0f ) && HasValues( first, 4, 1.0f, 0.0f ) );
            ASSERT_TRUE( HasValues( second, 0, 0.25f, 4.5f ) && HasValues( second, 4, 2.25f, 0.5f ) );

            const GUCEF::vector< Float32 > own = read.GetFloats( 3, Ogre::VES_TEXTURE_COORDINATES, plans.GetPlan( 3 ).GetUvSet( CMaterialPlan::TEXTURESLOT_COLOUR ) );
            const GUCEF::vector< Float32 > tiled = read.GetFloats( 3, Ogre::VES_TEXTURE_COORDINATES, plans.GetPlan( 3 ).GetUvSet( CMaterialPlan::TEXTURESLOT_NORMAL ) );
            ASSERT_TRUE( HasValues( own, 2, 1.0f, 1.0f ) && HasValues( tiled, 2, 3.0f, 5.0f ) );
            ASSERT_TRUE( read.HasElement( 3, Ogre::VES_TANGENT ) && !read.HasElement( 2, Ogre::VES_TANGENT ) );

            ASSERT_TRUE( CMaterialPlan::DATABLOCK_UNLIT == plans.GetPlan( 4 ).GetDatablock() );
            ASSERT_TRUE( HasValues( read.GetFloats( 4, Ogre::VES_TEXTURE_COORDINATES, 1 ), 0, 0.0f, 1.0f ) );
            ASSERT_TRUE( read.Get()->getSkeletonName().empty() );
        }
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMissingStreams( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mesh: a lit mesh without normals gets those of its faces, a texture without coordinates gets coordinates, and submeshes that cannot be written are reported" )
    try
    {
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        CAssetScene scene;
        BuildLodScene( scene );
        CAssetTexture texture;
        texture.name = "colour";
        texture.sources.push_back( "work/mesh/colour.png" );
        scene.textures.push_back( texture );
        scene.materials[ 0 ].baseColorTexture = CAssetTextureReference( 0 );
        CAssetMesh& mesh = scene.meshes[ 2 ];
        mesh.subMeshes[ 0 ].normals.clear();
        mesh.subMeshes[ 0 ].uvSets[ 0 ].clear();
        CAssetSubMesh broken( mesh.subMeshes[ 0 ] );
        broken.materialIndex = -1;
        broken.indices[ 0 ] = 1000;
        mesh.subMeshes.push_back( broken );
        CConversionReport report;
        report.SelectAsset( "crate" );
        const CMaterialPlanTable plans( scene, report );
        CMeshCooker cooker( environment, scene, plans, report );
        const PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr none;
        ASSERT_TRUE( cooker.Build( 2, "crate/Low.mesh", NamesOfMaterials( scene ), "pack/default", none, TNodes() ) && cooker.Save( "work/mesh/Low.mesh" ) );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_INFO, "no normals in the source" ) );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_WARNING, "no texture coordinates" ) );
        ASSERT_TRUE( ReportHasItem( report, REPORTITEM_SKIPPED, "an index beyond its vertices" ) );
        {
            PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
            const CTestOgreNextReadMesh read( environment, "work/mesh/Low.mesh" );
            ASSERT_TRUE( read.Get() && 1 == read.Get()->getNumSubMeshes() );
            const GUCEF::vector< Float32 > normals = read.GetFloats( 0, Ogre::VES_NORMAL );
            ASSERT_TRUE( normals.size() >= 9 && normals[ 1 ] > 0.9f );
            ASSERT_TRUE( HasValues( read.GetFloats( 0, Ogre::VES_TEXTURE_COORDINATES ), 0, 0.0f, 0.0f ) );
        }

        // nothing left to write, and a mesh that is not there
        ASSERT_TRUE( 0 == CountReportedErrors( report ) );
        mesh.subMeshes.erase( mesh.subMeshes.begin() );
        ASSERT_FALSE( cooker.Build( 2, "crate/Low.mesh", NamesOfMaterials( scene ), "pack/default", none, TNodes() ) );
        ASSERT_TRUE( 1 == CountReportedErrors( report ) && !cooker.GetMesh() );
        ASSERT_FALSE( cooker.Build( 99, "crate/None.mesh", NamesOfMaterials( scene ), "pack/default", none, TNodes() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestWideIndices( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mesh: the indices have 32 bits when the vertices need them" )
    try
    {
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        CAssetScene scene;
        CAssetMesh mesh;
        mesh.name = "Many";
        mesh.subMeshes.push_back( CAssetSubMesh() );
        CAssetSubMesh& subMesh = mesh.subMeshes[ 0 ];
        static const UInt32 vertexCount = 65538;
        for ( UInt32 v=0; v<vertexCount; ++v )
        {
            subMesh.positions.push_back( (Float32) ( v % 3 ) );
            subMesh.positions.push_back( (Float32) ( v % 2 ) );
            subMesh.positions.push_back( (Float32) v );
            subMesh.normals.push_back( 0.0f );
            subMesh.normals.push_back( 1.0f );
            subMesh.normals.push_back( 0.0f );
            subMesh.indices.push_back( v );
        }
        scene.meshes.push_back( mesh );
        CConversionReport report;
        report.SelectAsset( "many" );
        const CMaterialPlanTable plans( scene, report );
        CMeshCooker cooker( environment, scene, plans, report );
        ASSERT_TRUE( cooker.Build( 0, "many/Many.mesh", CORE::CString::StringVector(), "pack/default", PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr(), TNodes() ) && cooker.Save( "work/mesh/Many.mesh" ) );
        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        const CTestOgreNextReadMesh read( environment, "work/mesh/Many.mesh" );
        ASSERT_TRUE( read.Get() && Ogre::IndexBufferPacked::IT_32BIT == read.GetVao( 0 )->getIndexBuffer()->getIndexType() && vertexCount == read.GetVertexCount( 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestHiddenFaces( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mesh: the triangles of a hidden face set are a submesh with a name and a material of their own" )
    try
    {
        COgreNextCookEnvironment environment;
        CORE::CString problem;
        ASSERT_TRUE( environment.Prepare( problem ) );
        CAssetScene scene;
        BuildCharacterScene( scene, "work/mesh" );
        CAssetHiddenFaceSet coat;
        coat.name = "Coat";
        coat.active = true;
        scene.hiddenFaceSets.push_back( coat );
        scene.meshes[ 0 ].subMeshes[ 1 ].hiddenBy = CAssetHiddenFaceSet::BitOf( 0 );
        CConversionReport report;
        report.SelectAsset( "rig" );
        const CMaterialPlanTable plans( scene, report );
        CMeshCooker cooker( environment, scene, plans, report );
        ASSERT_TRUE( cooker.Build( 0, "rig/Hidden.mesh", NamesOfMaterials( scene ), "pack/default", PLUGINGLUE::OGRENEXTCOMMON::TOgreV1SkeletonPtr(), TNodes() ) && cooker.Save( "work/mesh/Hidden.mesh" ) );

        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        const CTestOgreNextReadMesh read( environment, "work/mesh/Hidden.mesh" );
        ASSERT_TRUE( read.Get() && 3 == read.Get()->getNumSubMeshes() );
        if ( read.Get() && 3 == read.Get()->getNumSubMeshes() )
        {
            ASSERT_TRUE( 1 == read.Get()->getSubMeshNameMap().size() );
            UInt32 hidden = 0;
            for ( UInt32 i=0; i<3; ++i )
                if ( 1 == read.Get()->getSubMeshNameMap().count( ( "hiddenBy=Coat#" + CORE::UInt32ToString( i ) ).STL_String() ) &&
                     "pack/Skin/hiddenBy=Coat" == read.Get()->getSubMesh( i )->getMaterialName() )
                    ++hidden;
            ASSERT_TRUE( 1 == hidden );
            // not skinned without a skeleton
            ASSERT_FALSE( read.HasElement( 0, Ogre::VES_BLEND_INDICES ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformOgreNextMeshTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRENEXT.Meshes" );
    TestSkinnedMesh();
    TestManyBones();
    TestTextureCoordinates();
    TestMissingStreams();
    TestWideIndices();
    TestHiddenFaces();
}

/*-------------------------------------------------------------------------*/
