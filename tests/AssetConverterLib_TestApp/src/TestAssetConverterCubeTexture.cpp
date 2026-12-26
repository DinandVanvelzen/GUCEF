/*
 *  AssetConverterLib_TestApp: Tests of the cube texture of the intermediate model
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

#ifndef ASSETCONVERTERLIB_CASSETNORMALISER_H
#include "AssetConverterLib_CAssetNormaliser.h"
#define ASSETCONVERTERLIB_CASSETNORMALISER_H
#endif /* ASSETCONVERTERLIB_CASSETNORMALISER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#include "TestAssetConverterSupport.h"
#include "TestAssetConverterCubeTexture.h"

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

CAssetTexture
MakeCube( const char* name )
{
    CAssetTexture cube;
    cube.m_name = name;
    cube.m_shape = TEXTURESHAPE_CUBE;
    cube.m_faceSize = 64;
    cube.m_usage = TEXTUREUSAGE_HDR;
    for ( UInt32 f=0; f<CAssetTexture::CubeFaceCount; ++f )
        cube.m_faceFiles.push_back( CORE::CString( "textures/" ) + name + "_" + CAssetTexture::GetFaceName( f ) + ".png" );
    return cube;
}

/** The unit-free conversion of an axis vector of the source system, column-major permutation applied */
void
Convert( const MATH::CCoordinateSystem& source, const MATH::CCoordinateSystem& target, const Int32 ( &axis )[ 3 ], Int32 ( &result )[ 3 ] )
{
    Int32 p[ 9 ];
    source.GetConversionPermutation( target, p );
    for ( UInt32 r=0; r<3; ++r )
        result[ r ] = p[ r ] * axis[ 0 ] + p[ 3 + r ] * axis[ 1 ] + p[ 6 + r ] * axis[ 2 ];
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetConverterCubeTextureTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.CubeTexture" );

    GUCEF_TESTFW_TESTCASE( "CubeTexture: shape names and defaults" )
    try
    {
        CAssetTexture plain;
        ASSERT_TRUE( TEXTURESHAPE_2D == plain.m_shape && plain.m_faceFiles.empty() && 0 == plain.m_faceSize && !plain.IsCube() );
        ASSERT_TRUE( ToString( TEXTURESHAPE_2D ) == "2d" && ToString( TEXTURESHAPE_CUBE ) == "cube" );
        TTextureShape shape = TEXTURESHAPE_2D;
        ASSERT_TRUE( FromString( "cube", shape ) && TEXTURESHAPE_CUBE == shape );
        ASSERT_FALSE( FromString( "volume", shape ) );
        ASSERT_TRUE( 0 == strcmp( "right", CAssetTexture::GetFaceName( 0 ) ) && 0 == strcmp( "backward", CAssetTexture::GetFaceName( 5 ) ) && 0 == strcmp( "", CAssetTexture::GetFaceName( 6 ) ) );
        ASSERT_TRUE( MakeCube( "sky" ).IsCube() );
        CAssetTexture incomplete = MakeCube( "sky" );
        incomplete.m_faceFiles.pop_back();
        ASSERT_FALSE( incomplete.IsCube() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CubeTexture: serialisation round trip" )
    try
    {
        const CAssetTexture cube = MakeCube( "sky" );
        CORE::CDataNode node( "texture", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( cube.Serialize( node ) );
        CAssetTexture back;
        ASSERT_TRUE( back.Deserialize( node ) );
        ASSERT_TRUE( TEXTURESHAPE_CUBE == back.m_shape && 64 == back.m_faceSize && back.m_faceFiles == cube.m_faceFiles && back.IsCube() && TEXTUREUSAGE_HDR == back.m_usage );

        // a picture writes neither shape nor faces
        CAssetTexture plain;
        plain.m_name = "plain";
        plain.m_sources.push_back( "a.png" );
        CORE::CDataNode plainNode( "texture", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( plain.Serialize( plainNode ) );
        ASSERT_TRUE( GUCEF_NULL == plainNode.GetAttribute( "shape" ) && GUCEF_NULL == plainNode.FindChild( "faces" ) );
        CAssetTexture plainBack;
        ASSERT_TRUE( plainBack.Deserialize( plainNode ) && TEXTURESHAPE_2D == plainBack.m_shape && plainBack.m_faceFiles.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CubeTexture: the faces are named by the axes of the scene, so the normaliser permutes nothing" )
    try
    {
        // Unreal: +Y right, +Z up, +X forward. The target (GucefDefault): +X right, +Y up, -Z forward.
        // By hand: the permutation maps the Unreal axis vectors of right (0,1,0), up (0,0,1) and forward (1,0,0) to the target
        // vectors of right (1,0,0), up (0,1,0) and forward (0,0,-1): every physical direction keeps its name, so the face 'right'
        // of the source is the face 'right' of the result and no file moves.
        const MATH::CCoordinateSystem unreal = MATH::CCoordinateSystem::Unreal();
        const MATH::CCoordinateSystem target = MATH::CCoordinateSystem::GucefDefault();
        const Int32 right[ 3 ] = { 0, 1, 0 }, up[ 3 ] = { 0, 0, 1 }, forward[ 3 ] = { 1, 0, 0 };
        Int32 converted[ 3 ];
        Convert( unreal, target, right, converted );
        ASSERT_TRUE( 1 == converted[ 0 ] && 0 == converted[ 1 ] && 0 == converted[ 2 ] );
        Convert( unreal, target, up, converted );
        ASSERT_TRUE( 0 == converted[ 0 ] && 1 == converted[ 1 ] && 0 == converted[ 2 ] );
        Convert( unreal, target, forward, converted );
        ASSERT_TRUE( 0 == converted[ 0 ] && 0 == converted[ 1 ] && -1 == converted[ 2 ] );
        ASSERT_TRUE( unreal.ConversionFlipsWinding( target ) );     // the handedness changes: faces still keep their names

        CAssetScene scene;
        scene.m_coordinateSystem = unreal;
        scene.m_textures.push_back( MakeCube( "sky" ) );
        const CORE::CString::StringVector before = scene.m_textures[ 0 ].m_faceFiles;
        CConversionReport report;
        report.SelectAsset( "cube.stub" );
        ASSERT_TRUE( CAssetNormaliser::Normalise( scene, report ) );
        ASSERT_TRUE( scene.m_textures[ 0 ].IsCube() && scene.m_textures[ 0 ].m_faceFiles == before && 64 == scene.m_textures[ 0 ].m_faceSize );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CubeTexture: unused pictures are removed, a cube is kept" )
    try
    {
        CAssetScene scene;
        CAssetTexture picture;
        picture.m_name = "unused";
        picture.m_sources.push_back( "unused.png" );
        scene.m_textures.push_back( picture );
        scene.m_textures.push_back( MakeCube( "sky" ) );
        ASSERT_TRUE( 1 == scene.RemoveUnusedTextures() );
        ASSERT_TRUE( 1 == scene.m_textures.size() && scene.m_textures[ 0 ].IsCube() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
