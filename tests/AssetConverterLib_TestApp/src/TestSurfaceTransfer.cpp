/*
 *  AssetConverterLib_TestApp: the settings and the source meshes of the transfer of a surface, and the size a texture needs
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#include "AssetConverterLib_CSurfaceTransferSettings.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H ? */

#include "TestSurfaceTransfer.h"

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

/** A triangle of a material, whose first vertex follows the joints 0, 1 and 2 */
CAssetMesh
MakeMesh( const CORE::CString& name, Int32 material )
{GUCEF_TRACE;

    static const Float32 positions[ 9 ] = { 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f };
    static const Float32 weights[ 9 ] = { 0.5f, 0.25f, 0.25f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };
    CAssetSubMesh subMesh;
    subMesh.m_positions.assign( positions, positions + 9 );
    subMesh.m_weights.assign( weights, weights + 9 );
    subMesh.m_influencesPerVertex = 3;
    for ( UInt32 v=0; v<3; ++v )
    {
        subMesh.m_indices.push_back( v );
        for ( UInt32 k=0; k<3; ++k )
            subMesh.m_joints.push_back( k );
    }
    subMesh.m_materialIndex = material;
    CAssetMesh mesh;
    mesh.name = name;
    mesh.subMeshes.push_back( subMesh );
    return mesh;
}

/** Three meshes with a source each, the mesh m with the material m */
void
MakeScene( CAssetScene& scene )
{GUCEF_TRACE;

    for ( UInt32 m=0; m<3; ++m )
    {
        CAssetMaterial material;
        material.m_name = "material" + CORE::UInt32ToString( m );
        scene.m_materials.push_back( material );
        const CORE::CString name = "mesh" + CORE::UInt32ToString( m );
        scene.m_meshes.push_back( MakeMesh( name, (Int32) m ) );
        ASSERT_TRUE( scene.m_surfaceTransferSource.AddMesh( m, MakeMesh( name + " source", (Int32) m ) ) );
        const UInt32 node = scene.AddNode( name );
        scene.m_nodes[ node ].mesh = (Int32) m;
    }
}

Int32
GetSourceMaterial( const CAssetScene& scene, UInt32 mesh )
{GUCEF_TRACE;

    const CAssetMesh* source = scene.m_surfaceTransferSource.FindMesh( mesh );
    return GUCEF_NULL != source ? source->subMeshes[ 0 ].m_materialIndex : -2;
}

bool
IsClose( Float32 a, Float32 b )
{GUCEF_TRACE;

    return fabsf( a - b ) <= 1.0e-6f;
}

} // namespace

/*-------------------------------------------------------------------------*/

void
PerformSurfaceTransferTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.SurfaceTransfer" );

    GUCEF_TESTFW_TESTCASE( "SurfaceTransferSettings: the defaults, and the names of the methods" )
    try
    {
        const CSurfaceTransferSettings settings;
        ASSERT_TRUE( CSurfaceTransferSettings::METHOD_AUTO == settings.m_method );
        ASSERT_TRUE( 0 == settings.m_textureSize && 4 == settings.m_samplesPerSide );
        ASSERT_TRUE( settings.HasMap( CSurfaceTransferSettings::MAP_COLOUR ) && settings.HasMap( CSurfaceTransferSettings::MAP_EMISSION ) );
        static const char* const names[] = { "auto", "leave", "keep", "rebake", "pack", "newLayout" };
        for ( UInt32 m=0; m<6; ++m )
        {
            CSurfaceTransferSettings::TMethod method = CSurfaceTransferSettings::METHOD_AUTO;
            ASSERT_TRUE( CSurfaceTransferSettings::StringToMethod( names[ m ], method ) );
            ASSERT_TRUE( m == (UInt32) method );
            ASSERT_TRUE( CSurfaceTransferSettings::MethodToString( method ) == names[ m ] );
        }
        CSurfaceTransferSettings::TMethod method = CSurfaceTransferSettings::METHOD_PACK;
        ASSERT_FALSE( CSurfaceTransferSettings::StringToMethod( "other", method ) );
        ASSERT_TRUE( CSurfaceTransferSettings::METHOD_PACK == method );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceTransferSource: the first source of a mesh stays, a copy of the scene has its own" )
    try
    {
        CAssetScene scene;
        ASSERT_TRUE( scene.m_surfaceTransferSource.IsEmpty() );
        MakeScene( scene );
        ASSERT_FALSE( scene.m_surfaceTransferSource.AddMesh( 1, MakeMesh( "reduced", 0 ) ) );
        ASSERT_TRUE( scene.m_surfaceTransferSource.FindMesh( 1 )->name == "mesh1 source" );
        ASSERT_TRUE( GUCEF_NULL == scene.m_surfaceTransferSource.FindMesh( 3 ) );
        const CAssetScene copy( scene );
        scene.m_surfaceTransferSource.Clear();
        ASSERT_TRUE( scene.m_surfaceTransferSource.IsEmpty() );
        ASSERT_TRUE( 3 == copy.m_surfaceTransferSource.GetCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceTransferSource: the sources follow the meshes that a scene removes" )
    try
    {
        CAssetScene scene;
        MakeScene( scene );
        CAssetScene::TUInt32Set removed;
        removed.insert( 0 );
        ASSERT_TRUE( 1 == scene.RemoveMeshes( removed ) );
        ASSERT_TRUE( 2 == scene.m_surfaceTransferSource.GetCount() );
        ASSERT_TRUE( scene.m_surfaceTransferSource.FindMesh( 0 )->name == "mesh1 source" );
        ASSERT_TRUE( scene.m_surfaceTransferSource.FindMesh( 1 )->name == "mesh2 source" );
        ASSERT_TRUE( scene.m_meshes[ 1 ].name == "mesh2" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceTransferSource: the sources follow the materials that a scene replaces and removes" )
    try
    {
        CAssetScene scene;
        MakeScene( scene );
        scene.ReplaceMaterial( 0, 2 );
        ASSERT_TRUE( 2 == GetSourceMaterial( scene, 0 ) );
        CAssetScene::TUInt32Set removed;
        removed.insert( 1 );
        ASSERT_TRUE( 1 == scene.RemoveMaterials( removed ) );
        ASSERT_TRUE( 1 == GetSourceMaterial( scene, 0 ) );
        ASSERT_TRUE( -1 == GetSourceMaterial( scene, 1 ) );
        ASSERT_TRUE( 1 == GetSourceMaterial( scene, 2 ) );
        for ( UInt32 m=0; m<3; ++m )
            ASSERT_TRUE( scene.m_meshes[ m ].subMeshes[ 0 ].m_materialIndex == GetSourceMaterial( scene, m ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceTransferSource: the influences of a source follow the joints of the skin" )
    try
    {
        CAssetScene scene;
        MakeScene( scene );
        CAssetSkin skin;
        for ( UInt32 j=0; j<3; ++j )
            skin.joints.push_back( scene.AddNode( "joint" + CORE::UInt32ToString( j ) ) );
        CAssetScene::TUInt32Set removed;
        removed.insert( skin.joints[ 1 ] );
        scene.m_skins.push_back( skin );
        scene.m_nodes[ 0 ].skin = 0;
        ASSERT_TRUE( 1 == scene.RemoveNodes( removed ) );

        const CAssetSubMesh& source = scene.m_surfaceTransferSource.FindMesh( 0 )->subMeshes[ 0 ];
        ASSERT_TRUE( 0 == source.m_joints[ 0 ] && 0 == source.m_joints[ 1 ] && 1 == source.m_joints[ 2 ] );
        ASSERT_TRUE( IsClose( source.m_weights[ 0 ], 2.0f / 3.0f ) && IsClose( source.m_weights[ 1 ], 0.0f ) && IsClose( source.m_weights[ 2 ], 1.0f / 3.0f ) );
        ASSERT_TRUE( source.m_joints == scene.m_meshes[ 0 ].subMeshes[ 0 ].m_joints );
        ASSERT_TRUE( source.m_weights == scene.m_meshes[ 0 ].subMeshes[ 0 ].m_weights );
        // a mesh without the skin keeps its influences
        ASSERT_TRUE( 2 == scene.m_surfaceTransferSource.FindMesh( 1 )->subMeshes[ 0 ].m_joints[ 2 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AssetTexture: the size it needs is kept, and is not written when nothing is known" )
    try
    {
        CAssetTexture texture;
        ASSERT_TRUE( 0 == texture.m_maxSize );
        CORE::CDataNode without( "texture", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( texture.Serialize( without ) );
        ASSERT_FALSE( without.GetAttributeValueOrChildValueByName( "maxSize" ).IsInitialized() );
        texture.m_maxSize = 512;
        CORE::CDataNode with( "texture", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( texture.Serialize( with ) );
        CAssetTexture read;
        ASSERT_TRUE( read.Deserialize( with ) && 512 == read.m_maxSize );
        ASSERT_TRUE( read.Deserialize( without ) && 0 == read.m_maxSize );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
