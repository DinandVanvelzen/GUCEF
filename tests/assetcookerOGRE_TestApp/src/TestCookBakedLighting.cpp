/*
 *  assetcookerOGRE_TestApp: Tests of the cook of the baked lighting of a scene: the .gupbake and .gupprobes files, the pages, the cubes of reflection probes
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

#ifndef GUCEF_MATH_PACKINGFUNCTIONS_H
#include "gucefMATH_PackingFunctions.h"
#define GUCEF_MATH_PACKINGFUNCTIONS_H
#endif /* GUCEF_MATH_PACKINGFUNCTIONS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include <math.h>
#include <string.h>

#include "AssetConverterLib.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#include "gucefIMAGE_CDdsFile.h"
#include "gucefMATH_CFloat16.h"
#include "CDynamicBufferAccess.h"
#include "gucefVFS_CVFS.h"
#include "gucefVFS_CVfsGlobal.h"
#include "assetcookerOGRECOMMON_CBakedLightingCook.h"
#include "assetcookerOGRECOMMON_CReflectionCubeCook.h"
#include "gucefMATERIAL_CBakedLightingDefinition.h"
#include "gucefMATERIAL_CBakedLightingData.h"
#include "assetpluginUNITY_CUnityBakedLightingConverter.h"
#include "assetpluginUNITY_CUnityLightingData.h"
#include "assetpluginUNITY_CUnityLightProbes.h"

#include "TestCookerSupport.h"
#include "TestCookBakedLighting.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef MATERIAL::CBakedLightingDefinition TDefinition;
typedef MATERIAL::CBakedLightingData TData;

const CORE::CString FolderOfScene = "pack/Fx/Level/";

void
PutLe32( GUCEF::vector< UInt8 >& out, UInt32 v )
{
    for ( UInt32 i=0; i<4; ++i )
        out.push_back( (UInt8) ( ( v >> ( 8 * i ) ) & 0xff ) );
}

void
PutText( GUCEF::vector< UInt8 >& out, const char* text )
{
    for ( const char* c = text; *c != '\0'; ++c )
        out.push_back( (UInt8) *c );
    out.push_back( 0 );
}

void
PutAttribute( GUCEF::vector< UInt8 >& out, const char* name, const char* type, const GUCEF::vector< UInt8 >& value )
{
    PutText( out, name );
    PutText( out, type );
    PutLe32( out, (UInt32) value.size() );
    out.insert( out.end(), value.begin(), value.end() );
}

bool
StoreBytes( const CORE::CString& vfsPath, const GUCEF::vector< UInt8 >& bytes )
{
    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( (UInt32) bytes.size(), &bytes[ 0 ] );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.CreateDir( CORE::StripFilename( vfsPath ) );
    return vfs.StoreAsFile( vfsPath, buffer, 0, true );
}

/** An OpenEXR file without compression, one scanline per block, with the channels B, G, R of 32 bit floats; 'rgb' has 3 floats per pixel */
bool
WriteTestExr( const CORE::CString& vfsPath, UInt32 width, UInt32 height, const Float32* rgb )
{
    GUCEF::vector< UInt8 > file;
    const UInt8 magic[ 8 ] = { 0x76, 0x2f, 0x31, 0x01, 2, 0, 0, 0 };
    file.insert( file.end(), magic, magic + 8 );
    GUCEF::vector< UInt8 > channels;
    const char* const names[ 3 ] = { "B", "G", "R" };
    for ( UInt32 c=0; c<3; ++c )
    {
        PutText( channels, names[ c ] );
        PutLe32( channels, 2 );
        PutLe32( channels, 0 );
        PutLe32( channels, 1 );
        PutLe32( channels, 1 );
    }
    channels.push_back( 0 );
    PutAttribute( file, "channels", "chlist", channels );
    GUCEF::vector< UInt8 > value( 1, 0 );
    PutAttribute( file, "compression", "compression", value );
    GUCEF::vector< UInt8 > box;
    PutLe32( box, 0 ); PutLe32( box, 0 ); PutLe32( box, width - 1 ); PutLe32( box, height - 1 );
    PutAttribute( file, "dataWindow", "box2i", box );
    PutAttribute( file, "displayWindow", "box2i", box );
    PutAttribute( file, "lineOrder", "lineOrder", value );
    GUCEF::vector< UInt8 > one;
    const Float32 oneValue = 1.0f;
    UInt32 oneBits = 0;
    memcpy( &oneBits, &oneValue, 4 );
    PutLe32( one, oneBits );
    PutAttribute( file, "pixelAspectRatio", "float", one );
    GUCEF::vector< UInt8 > centre;
    PutLe32( centre, 0 ); PutLe32( centre, 0 );
    PutAttribute( file, "screenWindowCenter", "v2f", centre );
    PutAttribute( file, "screenWindowWidth", "float", one );
    file.push_back( 0 );
    const UInt32 lineBytes = 8 + width * 3 * 4;
    const UInt64 tableStart = file.size();
    UInt64 offset = tableStart + 8ULL * height;
    for ( UInt32 y=0; y<height; ++y )
    {
        PutLe32( file, (UInt32) ( offset & 0xffffffffULL ) );
        PutLe32( file, (UInt32) ( offset >> 32 ) );
        offset += lineBytes;
    }
    for ( UInt32 y=0; y<height; ++y )
    {
        PutLe32( file, y );
        PutLe32( file, width * 3 * 4 );
        for ( UInt32 c=0; c<3; ++c )
            for ( UInt32 x=0; x<width; ++x )
            {
                UInt32 bits = 0;
                memcpy( &bits, &rgb[ ( y * width + x ) * 3 + ( 2 - c ) ], 4 );
                PutLe32( file, bits );
            }
    }
    return StoreBytes( vfsPath, file );
}

/** The six faces of 4 x 4 texels side by side: the red channel of a texel is its number, face * 16 + y * 4 + x */
bool
WriteTestStrip( const CORE::CString& vfsPath, bool horizontal )
{
    const UInt32 size = 4;
    const UInt32 width = horizontal ? 6 * size : size;
    const UInt32 height = horizontal ? size : 6 * size;
    GUCEF::vector< Float32 > rgb( (size_t) width * height * 3 );
    for ( UInt32 f=0; f<6; ++f )
        for ( UInt32 y=0; y<size; ++y )
            for ( UInt32 x=0; x<size; ++x )
            {
                const UInt32 px = horizontal ? f * size + x : x;
                const UInt32 py = horizontal ? y : f * size + y;
                Float32* texel = &rgb[ ( (size_t) py * width + px ) * 3 ];
                texel[ 0 ] = (Float32) ( f * 16 + y * 4 + x );
                texel[ 1 ] = 0.5f;
                texel[ 2 ] = 0.25f;
            }
    return WriteTestExr( vfsPath, width, height, &rgb[ 0 ] );
}

/** The faces of a strip made by WriteTestStrip(), as the cook cuts them */
void
MakeNumberedFaces( OGRECOMMON::CReflectionCubeCook::TFloatVector faces[ 6 ] )
{
    for ( UInt32 f=0; f<6; ++f )
    {
        faces[ f ].resize( 4 * 4 * 4 );
        for ( UInt32 t=0; t<16; ++t )
        {
            faces[ f ][ t * 4 ] = (Float32) ( f * 16 + t );
            faces[ f ][ t * 4 + 1 ] = 0.5f;
            faces[ f ][ t * 4 + 2 ] = 0.25f;
            faces[ f ][ t * 4 + 3 ] = 1.0f;
        }
    }
}

/** The number of the texel of the cube whose direction is the closest to 'direction' (the cube is 4 x 4 texels per face), by searching all texels */
UInt32
NearestTexelNumber( const Float32 direction[ 3 ] )
{
    const Float64 length = sqrt( (Float64) direction[ 0 ] * direction[ 0 ] + (Float64) direction[ 1 ] * direction[ 1 ] + (Float64) direction[ 2 ] * direction[ 2 ] );
    UInt32 best = 0;
    Float64 bestDot = -2.0;
    for ( UInt32 f=0; f<6; ++f )
        for ( UInt32 y=0; y<4; ++y )
            for ( UInt32 x=0; x<4; ++x )
            {
                Float32 d[ 3 ];
                IMAGE::CCubemapPrefilter::GetTexelDirection( f, x, y, 4, d );
                const Float64 dl = sqrt( (Float64) d[ 0 ] * d[ 0 ] + (Float64) d[ 1 ] * d[ 1 ] + (Float64) d[ 2 ] * d[ 2 ] );
                const Float64 dot = ( (Float64) d[ 0 ] * direction[ 0 ] + (Float64) d[ 1 ] * direction[ 1 ] + (Float64) d[ 2 ] * direction[ 2 ] ) / ( dl * length );
                if ( dot > bestDot )
                {
                    bestDot = dot;
                    best = f * 16 + y * 4 + x;
                }
            }
    return best;
}

/** Whether every texel of the scene cube is the texel of the source cube that the direction through the basis picks, found by a search of all texels */
bool
ReorientMatchesSearch( const OGRECOMMON::CReflectionCubeCook::TFloatVector scene[ 6 ], const Float32 basis[ 9 ] )
{
    for ( UInt32 f=0; f<6; ++f )
        for ( UInt32 y=0; y<4; ++y )
            for ( UInt32 x=0; x<4; ++x )
            {
                Float32 d[ 3 ];
                IMAGE::CCubemapPrefilter::GetTexelDirection( f, x, y, 4, d );
                // d_source = transpose( basis ) d_scene
                Float32 source[ 3 ];
                for ( UInt32 c=0; c<3; ++c )
                    source[ c ] = basis[ c ] * d[ 0 ] + basis[ 3 + c ] * d[ 1 ] + basis[ 6 + c ] * d[ 2 ];
                if ( (UInt32) scene[ f ][ ( y * 4 + x ) * 4 ] != NearestTexelNumber( source ) )
                    return false;
            }
    return true;
}

Float32
HalfOf( const IMAGE::CDdsFile& dds, UInt32 face, UInt32 level, UInt32 texel, UInt32 channel )
{
    const UInt16* texels = reinterpret_cast< const UInt16* >( dds.GetLevelData( face, level ) );
    return GUCEF_NULL == texels ? -1.0f : MATH::CFloat16::FromBits( texels[ texel * 4 + channel ] ).ToFloat32();
}

bool
LoadDdsBytes( const CORE::CDynamicBuffer& bytes, IMAGE::CDdsFile& dds )
{
    CORE::CDynamicBuffer copy( bytes );
    CORE::CDynamicBufferAccess access( &copy, false );
    return dds.Load( access );
}

bool
LoadDdsFile( const CORE::CString& vfsPath, IMAGE::CDdsFile& dds )
{
    CORE::CDynamicBuffer bytes;
    return VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, vfsPath, "rb" ) && LoadDdsBytes( bytes, dds );
}

/** The scene of the cook cases: Level with the nodes Wall, Floor, Rug, Lamp, Sun and Probe; Lamp and Sun have a light */
void
BuildBakeScene( CAssetScene& scene )
{
    const UInt32 root = scene.AddNode( "Level" );
    scene.AddNode( "Wall", (Int32) root );
    scene.AddNode( "Floor", (Int32) root );
    scene.AddNode( "Rug", (Int32) root );
    const UInt32 lamp = scene.AddNode( "Lamp", (Int32) root );
    const UInt32 sun = scene.AddNode( "Sun", (Int32) root );
    scene.AddNode( "Probe", (Int32) root );
    CAssetLight lampLight;
    lampLight.name = "Lamp";
    lampLight.type = LIGHTTYPE_POINT;
    lampLight.range = 10.0f;
    lampLight.bakeMode = CAssetLight::BAKEMODE_MIXED;
    lampLight.shadowChannel = 0;
    scene.lights.push_back( lampLight );
    scene.nodes[ lamp ].light = 0;
    CAssetLight sunLight;
    sunLight.name = "Sun";
    sunLight.type = LIGHTTYPE_DIRECTIONAL;
    sunLight.bakeMode = CAssetLight::BAKEMODE_BAKED;
    scene.lights.push_back( sunLight );
    scene.nodes[ sun ].light = 1;
}

void
AddTetrahedraField( CAssetBakedLighting& baked, const char* axes )
{
    CAssetLightProbeField field;
    field.kind = CAssetLightProbeField::KIND_TETRAHEDRA;
    field.sourceAxes = axes;
    const Float32 positions[ 12 ] = { 0, 0, 0,  1, 0, 0,  0, 1, 0,  0, 0, 1 };
    for ( UInt32 i=0; i<12; ++i )
        field.positions.push_back( positions[ i ] );
    for ( UInt32 i=0; i<4 * 27; ++i )
        field.sh.push_back( 0.01f * (Float32) i );
    const Int32 cell[ 8 ] = { 0, 1, 2, 3, -1, -1, -1, -1 };
    for ( UInt32 i=0; i<8; ++i )
        field.tetrahedra.push_back( cell[ i ] );
    for ( UInt32 i=0; i<12; ++i )
        field.tetraMatrices.push_back( 0.5f * (Float32) i );
    baked.probeFields.push_back( field );
}

bool
CookBake( const CORE::CString& caseFolder, CAssetScene& scene, CConversionReport& report )
{
    CCookSettings settings;
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, caseFolder, "Fx/Level.tscn", asset ) )
        return false;
    settings.assets.push_back( asset );
    return CookIntermediate( caseFolder, settings, report );
}

bool
SameBasis( const Float32 a[ 9 ], const Float32 b[ 9 ] )
{
    for ( UInt32 i=0; i<9; ++i )
        if ( a[ i ] != b[ i ] )
            return false;
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookBakedLightingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.BakedLighting" );

    GUCEF_TESTFW_TESTCASE( "Reflection cube: the layout of a strip is found by its size, the faces are cut out of it in order and a 2:1 or other picture is no strip" )
    try
    {
        UInt32 size = 0;
        ASSERT_TRUE( OGRECOMMON::CReflectionCubeCook::LAYOUT_STRIP_HORIZONTAL == OGRECOMMON::CReflectionCubeCook::GetLayout( 768, 128, size ) && 128 == size );
        ASSERT_TRUE( OGRECOMMON::CReflectionCubeCook::LAYOUT_STRIP_VERTICAL == OGRECOMMON::CReflectionCubeCook::GetLayout( 128, 768, size ) && 128 == size );
        ASSERT_TRUE( OGRECOMMON::CReflectionCubeCook::LAYOUT_UNKNOWN == OGRECOMMON::CReflectionCubeCook::GetLayout( 256, 128, size ) && 0 == size );
        ASSERT_TRUE( OGRECOMMON::CReflectionCubeCook::LAYOUT_UNKNOWN == OGRECOMMON::CReflectionCubeCook::GetLayout( 0, 0, size ) );
        ASSERT_TRUE( OGRECOMMON::CReflectionCubeCook::LAYOUT_UNKNOWN == OGRECOMMON::CReflectionCubeCook::GetLayout( 770, 128, size ) );

        MakeWorkFolder( "bake_strip" );
        ASSERT_TRUE( WriteTestStrip( "/work/bake_strip/horizontal.exr", true ) );
        ASSERT_TRUE( WriteTestStrip( "/work/bake_strip/vertical.exr", false ) );
        for ( UInt32 v=0; v<2; ++v )
        {
            UInt32 width = 0, height = 0;
            OGRECOMMON::CReflectionCubeCook::TFloatVector rgba;
            CORE::CString problem;
            ASSERT_TRUE( CTextureCooker::LoadFloatPicture( 0 == v ? "/work/bake_strip/horizontal.exr" : "/work/bake_strip/vertical.exr", width, height, rgba, problem ) );
            const OGRECOMMON::CReflectionCubeCook::ELayout layout = OGRECOMMON::CReflectionCubeCook::GetLayout( width, height, size );
            ASSERT_TRUE( ( 0 == v ? OGRECOMMON::CReflectionCubeCook::LAYOUT_STRIP_HORIZONTAL : OGRECOMMON::CReflectionCubeCook::LAYOUT_STRIP_VERTICAL ) == layout );
            OGRECOMMON::CReflectionCubeCook::TFloatVector faces[ 6 ];
            ASSERT_TRUE( OGRECOMMON::CReflectionCubeCook::ExtractFaces( rgba, width, height, layout, faces ) );
            for ( UInt32 f=0; f<6; ++f )
                for ( UInt32 t=0; t<16; ++t )
                    ASSERT_TRUE( (Float32) ( f * 16 + t ) == faces[ f ][ t * 4 ] && 0.5f == faces[ f ][ t * 4 + 1 ] && 1.0f == faces[ f ][ t * 4 + 3 ] );
            // the wrong layout for the picture is refused
            ASSERT_FALSE( OGRECOMMON::CReflectionCubeCook::ExtractFaces( rgba, width, height, 0 == v ? OGRECOMMON::CReflectionCubeCook::LAYOUT_STRIP_VERTICAL : OGRECOMMON::CReflectionCubeCook::LAYOUT_STRIP_HORIZONTAL, faces ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Reflection cube: reorienting to the scene frame picks, for every texel, the texel the direction points at; only a signed permutation of the axes is accepted" )
    try
    {
        const Float32 identity[ 9 ] = { 1, 0, 0,  0, 1, 0,  0, 0, 1 };
        Float32 unity[ 9 ], unreal[ 9 ];
        ASSERT_TRUE( OGRECOMMON::CBakedLightingCook::GetAxesBasis( "unity", unity ) && OGRECOMMON::CBakedLightingCook::GetAxesBasis( "unreal", unreal ) );
        const Float32 unityExpected[ 9 ] = { 1, 0, 0,  0, 1, 0,  0, 0, -1 };
        const Float32 unrealExpected[ 9 ] = { 0, 1, 0,  0, 0, 1,  -1, 0, 0 };
        ASSERT_TRUE( SameBasis( unity, unityExpected ) && SameBasis( unreal, unrealExpected ) );
        Float32 scene[ 9 ];
        ASSERT_TRUE( OGRECOMMON::CBakedLightingCook::GetAxesBasis( "scene", scene ) && SameBasis( scene, identity ) );
        ASSERT_FALSE( OGRECOMMON::CBakedLightingCook::GetAxesBasis( "godot", scene ) );

        OGRECOMMON::CReflectionCubeCook::TFloatVector source[ 6 ], result[ 6 ];
        MakeNumberedFaces( source );
        ASSERT_TRUE( OGRECOMMON::CReflectionCubeCook::Reorient( source, 4, identity, result ) );
        for ( UInt32 f=0; f<6; ++f )
            ASSERT_TRUE( source[ f ] == result[ f ] );

        // the left handed axes of Unity: the mirror along z
        ASSERT_TRUE( OGRECOMMON::CReflectionCubeCook::Reorient( source, 4, unity, result ) );
        ASSERT_TRUE( ReorientMatchesSearch( result, unity ) );
        ASSERT_TRUE( (Float32) ( 0 * 16 + 1 * 4 + 3 ) == result[ 0 ][ ( 1 * 4 + 0 ) * 4 ] );       // scene +X, texel ( 0, 1 ): Unity +X mirrored horizontally
        ASSERT_TRUE( (Float32) ( 5 * 16 + 2 * 4 + 1 ) == result[ 4 ][ ( 2 * 4 + 2 ) * 4 ] );       // scene +Z comes from Unity -Z, mirrored horizontally
        ASSERT_TRUE( (Float32) ( 2 * 16 + 3 * 4 + 1 ) == result[ 2 ][ ( 0 * 4 + 1 ) * 4 ] );       // scene +Y, texel ( 1, 0 ): Unity +Y flipped vertically

        // the axes of Unreal and a quarter turn about y
        ASSERT_TRUE( OGRECOMMON::CReflectionCubeCook::Reorient( source, 4, unreal, result ) );
        ASSERT_TRUE( ReorientMatchesSearch( result, unreal ) );
        const Float32 turn[ 9 ] = { 0, 0, 1,  0, 1, 0,  -1, 0, 0 };
        ASSERT_TRUE( OGRECOMMON::CReflectionCubeCook::Reorient( source, 4, turn, result ) );
        ASSERT_TRUE( ReorientMatchesSearch( result, turn ) );

        // anything that is not a signed permutation would resample the picture
        const Float32 scaled[ 9 ] = { 2, 0, 0,  0, 1, 0,  0, 0, 1 };
        const Float32 shear[ 9 ] = { 1, 1, 0,  0, 1, 0,  0, 0, 1 };
        const Float32 diagonal[ 9 ] = { 0.70710678f, 0.70710678f, 0,  -0.70710678f, 0.70710678f, 0,  0, 0, 1 };
        ASSERT_FALSE( OGRECOMMON::CReflectionCubeCook::IsSignedPermutation( scaled ) || OGRECOMMON::CReflectionCubeCook::IsSignedPermutation( shear ) || OGRECOMMON::CReflectionCubeCook::IsSignedPermutation( diagonal ) );
        ASSERT_FALSE( OGRECOMMON::CReflectionCubeCook::Reorient( source, 4, diagonal, result ) );
        const Float32 twice[ 9 ] = { 1, 0, 0,  1, 0, 0,  0, 1, 0 };
        ASSERT_FALSE( OGRECOMMON::CReflectionCubeCook::IsSignedPermutation( twice ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Reflection cube: the strip becomes a DDS cube of half floats with the prefiltered mip chain, the faces in the frame of the scene; other layouts and bases are refused by name" )
    try
    {
        MakeWorkFolder( "bake_cube" );
        ASSERT_TRUE( WriteTestStrip( "/work/bake_cube/strip.exr", true ) );
        Float32 unity[ 9 ];
        ASSERT_TRUE( OGRECOMMON::CBakedLightingCook::GetAxesBasis( "unity", unity ) );
        CORE::CDynamicBuffer bytes;
        UInt32 size = 0, mips = 0, limited = 0;
        CORE::CString problem;
        ASSERT_TRUE( OGRECOMMON::CReflectionCubeCook::Cook( "/work/bake_cube/strip.exr", unity, IMAGE::CCubemapPrefilter::CONVENTION_UNITY, CCookProfile(), bytes, size, mips, limited, problem ) );
        ASSERT_TRUE( 4 == size && 3 == mips && 0 == limited );
        IMAGE::CDdsFile dds;
        ASSERT_TRUE( LoadDdsBytes( bytes, dds ) );
        ASSERT_TRUE( dds.IsCube() && IMAGE::CDdsFile::FORMAT_RGBA16F == dds.GetFormat() && 4 == dds.GetWidth() && 3 == dds.GetMipCount() );
        // level 0 is the picture in the frame of the scene (the numbers are exact in a half float)
        ASSERT_TRUE( (Float32) ( 0 * 16 + 1 * 4 + 3 ) == HalfOf( dds, 0, 0, 1 * 4 + 0, 0 ) );
        ASSERT_TRUE( (Float32) ( 5 * 16 + 2 * 4 + 1 ) == HalfOf( dds, 4, 0, 2 * 4 + 2, 0 ) );
        ASSERT_TRUE( 0.5f == HalfOf( dds, 3, 0, 5, 1 ) && 1.0f == HalfOf( dds, 3, 0, 5, 3 ) );
        // the other mips are the filtered radiance: finite, between the smallest and the largest texel
        for ( UInt32 level=1; level<3; ++level )
            for ( UInt32 face=0; face<6; ++face )
            {
                const Float32 v = HalfOf( dds, face, level, 0, 0 );
                ASSERT_TRUE( v >= 0.0f && v <= 95.5f );
            }

        // a vertical strip gives the same cube
        ASSERT_TRUE( WriteTestStrip( "/work/bake_cube/vertical.exr", false ) );
        CORE::CDynamicBuffer verticalBytes;
        ASSERT_TRUE( OGRECOMMON::CReflectionCubeCook::Cook( "/work/bake_cube/vertical.exr", unity, IMAGE::CCubemapPrefilter::CONVENTION_UNITY, CCookProfile(), verticalBytes, size, mips, limited, problem ) );
        ASSERT_TRUE( verticalBytes.GetDataSize() == bytes.GetDataSize() && 0 == memcmp( verticalBytes.GetConstBufferPtr(), bytes.GetConstBufferPtr(), bytes.GetDataSize() ) );

        // the mobile presets take light in half the size; the numbers up to 64 are exact in red
        CORE::CDynamicBuffer packedBytes;
        ASSERT_TRUE( OGRECOMMON::CReflectionCubeCook::Cook( "/work/bake_cube/strip.exr", unity, IMAGE::CCubemapPrefilter::CONVENTION_UNITY, CCookProfile( "mobile" ), packedBytes, size, mips, limited, problem ) );
        IMAGE::CDdsFile packed;
        ASSERT_TRUE( LoadDdsBytes( packedBytes, packed ) );
        ASSERT_TRUE( packed.IsCube() && IMAGE::CDdsFile::FORMAT_R11G11B10F == packed.GetFormat() && 4 == packed.GetWidth() && 3 == packed.GetMipCount() );
        if ( IMAGE::CDdsFile::FORMAT_R11G11B10F == packed.GetFormat() )
        {
            Float32 light[ 3 ];
            MATH::UnpackR11G11B10Float< Float32 >( reinterpret_cast< const UInt32* >( packed.GetLevelData( 0, 0 ) )[ 1 * 4 + 0 ], light );
            ASSERT_TRUE( (Float32) ( 0 * 16 + 1 * 4 + 3 ) == light[ 0 ] );
            MATH::UnpackR11G11B10Float< Float32 >( reinterpret_cast< const UInt32* >( packed.GetLevelData( 3, 0 ) )[ 5 ], light );
            ASSERT_TRUE( 0.5f == light[ 1 ] );
        }
        // values below 0 and alpha stay in half floats
        GUCEF::vector< Float32 > texels( 8, 1.0f );
        ASSERT_TRUE( "R11G11B10F" == CTextureCooker::GetLightFormat( CCookProfile( "web" ), texels, 2, 1 ) && "RGBA16F" == CTextureCooker::GetLightFormat( CCookProfile( "desktop-legacy" ), texels, 2, 1 ) );
        texels[ 7 ] = 0.5f;
        ASSERT_TRUE( "RGBA16F" == CTextureCooker::GetLightFormat( CCookProfile( "web" ), texels, 2, 1 ) );
        texels[ 7 ] = 1.0f;
        texels[ 4 ] = -0.25f;
        ASSERT_TRUE( "RGBA16F" == CTextureCooker::GetLightFormat( CCookProfile( "web" ), texels, 2, 1 ) );

        // a lat-long picture (2:1) is refused by name: it would be resampled
        const Float32 rgb[ 8 * 4 * 3 ] = { 0 };
        ASSERT_TRUE( WriteTestExr( "/work/bake_cube/latlong.exr", 8, 4, rgb ) );
        CORE::CDynamicBuffer refused;
        ASSERT_FALSE( OGRECOMMON::CReflectionCubeCook::Cook( "/work/bake_cube/latlong.exr", unity, IMAGE::CCubemapPrefilter::CONVENTION_UNITY, CCookProfile(), refused, size, mips, limited, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "no strip of six faces" ) >= 0 );
        const Float32 diagonal[ 9 ] = { 0.70710678f, 0.70710678f, 0,  -0.70710678f, 0.70710678f, 0,  0, 0, 1 };
        ASSERT_FALSE( OGRECOMMON::CReflectionCubeCook::Cook( "/work/bake_cube/strip.exr", diagonal, IMAGE::CCubemapPrefilter::CONVENTION_UNITY, CCookProfile(), refused, size, mips, limited, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "signed permutation" ) >= 0 );
        ASSERT_FALSE( OGRECOMMON::CReflectionCubeCook::Cook( "/work/bake_cube/missing.exr", unity, IMAGE::CCubemapPrefilter::CONVENTION_UNITY, CCookProfile(), refused, size, mips, limited, problem ) );
        IMAGE::CCubemapPrefilter::TConvention convention;
        ASSERT_TRUE( OGRECOMMON::CReflectionCubeCook::GetConvention( "Unity", convention ) && IMAGE::CCubemapPrefilter::CONVENTION_UNITY == convention );
        ASSERT_FALSE( OGRECOMMON::CReflectionCubeCook::GetConvention( "godot", convention ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Baked lighting cook: the light probe fields of tetrahedra, samples and grids map with the encoding and basis of their axes; bricks and inconsistent arrays are refused by name" )
    try
    {
        CAssetBakedLighting baked;
        AddTetrahedraField( baked, "unity" );
        TData::CProbeField out;
        CORE::CString problem;
        ASSERT_TRUE( OGRECOMMON::CBakedLightingCook::MapProbeField( baked.probeFields[ 0 ], "unity", out, problem ) );
        Float32 unity[ 9 ];
        ASSERT_TRUE( OGRECOMMON::CBakedLightingCook::GetAxesBasis( "unity", unity ) );
        ASSERT_TRUE( TData::BLOCKKIND_TETRAHEDRA == out.kind && TData::SHENCODING_IRRADIANCE_POLYNOMIAL == out.shEncoding && SameBasis( unity, out.basis ) );
        ASSERT_TRUE( 12 == out.positions.size() && 108 == out.sh.size() && 8 == out.cells.size() );

        CAssetLightProbeField samples;
        samples.kind = CAssetLightProbeField::KIND_SAMPLES;
        samples.positions.push_back( 1.0f ); samples.positions.push_back( 2.0f ); samples.positions.push_back( 3.0f );
        for ( UInt32 i=0; i<27; ++i )
            samples.sh.push_back( 1.0f );
        samples.sampleRadii.push_back( 5.0f );
        ASSERT_TRUE( OGRECOMMON::CBakedLightingCook::MapProbeField( samples, "unreal", out, problem ) );
        ASSERT_TRUE( TData::BLOCKKIND_SAMPLES == out.kind && TData::SHENCODING_UNREAL == out.shEncoding && 1 == out.radii.size() );

        CAssetLightProbeField grid;
        grid.kind = CAssetLightProbeField::KIND_GRID;
        grid.gridDims[ 0 ] = 2; grid.gridDims[ 1 ] = 1; grid.gridDims[ 2 ] = 1;
        grid.boundsMin[ 0 ] = -1.0f; grid.boundsMin[ 1 ] = -1.0f; grid.boundsMin[ 2 ] = -1.0f;
        grid.boundsMax[ 0 ] = 1.0f; grid.boundsMax[ 1 ] = 1.0f; grid.boundsMax[ 2 ] = 1.0f;
        for ( UInt32 i=0; i<6; ++i )
            grid.positions.push_back( (Float32) i );
        for ( UInt32 i=0; i<54; ++i )
            grid.sh.push_back( 0.5f );
        ASSERT_TRUE( OGRECOMMON::CBakedLightingCook::MapProbeField( grid, "scene", out, problem ) );
        ASSERT_TRUE( TData::BLOCKKIND_GRID == out.kind && TData::SHENCODING_RADIANCE == out.shEncoding && 2 == out.gridDims[ 0 ] && 1.0f == out.boundsMax[ 0 ] );

        CAssetLightProbeField bricks;
        bricks.kind = CAssetLightProbeField::KIND_BRICKS;
        bricks.bricksFile = "baked/level.vlm";
        ASSERT_FALSE( OGRECOMMON::CBakedLightingCook::MapProbeField( bricks, "unreal", out, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "no reader" ) >= 0 );
        ASSERT_FALSE( OGRECOMMON::CBakedLightingCook::MapProbeField( samples, "godot", out, problem ) );
        samples.sh.pop_back();
        ASSERT_FALSE( OGRECOMMON::CBakedLightingCook::MapProbeField( samples, "unreal", out, problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Baked lighting cook: pages, bindings, lights, probes and reflection probes of a scene become a .gupbake and a .gupprobes that the runtime classes load; what cannot be converted is left out with a report" )
    try
    {
        const CORE::CString folder = MakeWorkFolder( "bake_full" );
        ASSERT_TRUE( !folder.IsNULLOrEmpty() );
        // the lightmap 4 x 2 texels with values beyond 1, its direction map, a shadow mask of 2 x 2 and the cube strips of two probes
        const Float32 light[ 4 * 2 * 3 ] = { 1, 1, 1,  2, 2, 2,  4, 4, 4,  8, 8, 8,  0.5f, 0.5f, 0.5f,  0.25f, 0.25f, 0.25f,  16, 16, 16,  32, 32, 32 };
        ASSERT_TRUE( WriteTestExr( "/work/bake_full/src/Lightmap-0_comp_light.exr", 4, 2, light ) );
        ASSERT_TRUE( WriteTestPng( "/work/bake_full/src/Lightmap-0_comp_dir.png", 4, 2, 128, 128, 255, 255 ) );
        ASSERT_TRUE( WriteTestPng( "/work/bake_full/src/Lightmap-0_comp_shadowmask.png", 2, 2, 255, 0, 0, 0 ) );
        ASSERT_TRUE( WriteTestPng( "/work/bake_full/src/Lightmap-0_sky.png", 4, 2, 50, 100, 200, 150 ) );
        ASSERT_TRUE( WriteTestPng( "/work/bake_full/src/Lightmap-0_mask.png", 4, 2, 90, 255, 255, 255 ) );
        ASSERT_TRUE( WriteTestStrip( "/work/bake_full/src/ReflectionProbe-0.exr", true ) );
        const Float32 latlong[ 8 * 4 * 3 ] = { 0 };
        ASSERT_TRUE( WriteTestExr( "/work/bake_full/src/ReflectionProbe-1.exr", 8, 4, latlong ) );

        CAssetScene scene;
        BuildBakeScene( scene );
        CAssetBakedLighting& baked = scene.bakedLighting;
        baked.source = "unity";
        baked.reflectionIntensity = 0.75f;
        CAssetLightmapPage page;
        page.encoding = CAssetLightmapPage::ENCODING_LINEAR_DIRECTIONAL;
        page.file = "work/bake_full/src/Lightmap-0_comp_light.exr";
        page.directionFile = "work/bake_full/src/Lightmap-0_comp_dir.png";
        page.skyOcclusionFile = "work/bake_full/src/Lightmap-0_sky.png";
        page.aoMaskFile = "work/bake_full/src/Lightmap-0_mask.png";
        baked.pages.push_back( page );
        CAssetLightmapPage mask;
        mask.encoding = CAssetLightmapPage::ENCODING_SHADOWMASK;
        mask.file = "work/bake_full/src/Lightmap-0_comp_shadowmask.png";
        baked.pages.push_back( mask );
        CAssetLightmapPage missing;
        missing.encoding = CAssetLightmapPage::ENCODING_LINEAR;
        missing.file = "work/bake_full/src/Lightmap-9_comp_light.exr";
        baked.pages.push_back( missing );

        CAssetLightmapBinding wall;
        wall.node = 1;
        wall.page = 0;
        wall.uvSet = 1;
        wall.scaleBias[ 0 ] = 0.5f; wall.scaleBias[ 1 ] = 0.25f; wall.scaleBias[ 2 ] = 0.125f; wall.scaleBias[ 3 ] = 0.25f;
        wall.shadowPage = 1;
        wall.shadowScaleBias[ 0 ] = 1.0f; wall.shadowScaleBias[ 1 ] = 1.0f;
        wall.shadowChannelLight[ 0 ] = 0;
        wall.invPenumbraSize[ 0 ] = 3.0f;
        baked.bindings.push_back( wall );
        CAssetLightmapBinding floor;
        floor.node = 2;
        floor.page = 2;
        baked.bindings.push_back( floor );
        CAssetLightmapBinding rug;
        rug.node = 3;
        rug.page = -1;
        rug.usesProbes = true;
        baked.bindings.push_back( rug );
        AddTetrahedraField( baked, "unity" );
        CAssetLightProbeField bricks;
        bricks.kind = CAssetLightProbeField::KIND_BRICKS;
        bricks.sourceAxes = "unity";
        bricks.bricksFile = "baked/level.vlm";
        baked.probeFields.push_back( bricks );

        CAssetReflectionProbe probe;
        probe.node = 6;
        probe.shape = CAssetReflectionProbe::SHAPE_BOX;
        probe.boxExtents[ 0 ] = 4.0f; probe.boxExtents[ 1 ] = 3.0f; probe.boxExtents[ 2 ] = 5.0f;
        probe.boxOffset[ 1 ] = 0.5f;
        probe.blendDistance = 0.5f;
        probe.boxProjection = true;
        probe.intensity = 1.5f;
        probe.priority = 2;
        probe.mips = CAssetReflectionProbe::MIPS_UNITY;
        probe.cubeFile = "work/bake_full/src/ReflectionProbe-0.exr";
        baked.reflectionProbes.push_back( probe );
        CAssetReflectionProbe latLong( probe );
        latLong.cubeFile = "work/bake_full/src/ReflectionProbe-1.exr";
        baked.reflectionProbes.push_back( latLong );
        CAssetReflectionProbe prefiltered( probe );
        prefiltered.prefiltered = true;
        baked.reflectionProbes.push_back( prefiltered );

        CConversionReport report;
        ASSERT_TRUE( CookBake( "bake_full", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString profileDir = GetProfileDir( "bake_full" );
        const CORE::CString bakeFile = profileDir + "/" + FolderOfScene + "Level.gupbake.json";
        ASSERT_TRUE( VfsFileExists( bakeFile ) && VfsFileExists( profileDir + "/" + FolderOfScene + "Level.gupprobes" ) );
        ASSERT_TRUE( ReportHasFile( report, bakeFile ) && ReportHasFile( report, profileDir + "/" + FolderOfScene + "Level.gupprobes" ) );
        const CORE::CString sceneText = ReadVfsText( profileDir + "/" + FolderOfScene + "Level.scene" );
        ASSERT_TRUE( sceneText.HasSubstr( "<property type=\"str\" name=\"sceneBakedLighting\" data=\"" + FolderOfScene + "Level.gupbake.json\" />" ) >= 0 );

        // the runtime class reads the file the cook wrote
        TDefinition definition;
        CORE::CString problem;
        ASSERT_TRUE( TDefinition::Load( bakeFile, definition, problem ) );
        ASSERT_TRUE( CORE::CString( "unity" ) == definition.source && CORE::CString( "unity" ) == definition.sourceAxes && 0.75f == definition.reflectionIntensity );
        Float32 unity[ 9 ];
        ASSERT_TRUE( OGRECOMMON::CBakedLightingCook::GetAxesBasis( "unity", unity ) && SameBasis( unity, definition.sourceBasis ) );

        // the pages: the lightmap and the direction map, the shadow mask, and not the page whose file is missing
        ASSERT_TRUE( 2 == definition.pages.size() );
        ASSERT_TRUE( TDefinition::LIGHTMAPENCODING_LINEAR_DIRECTIONAL == definition.pages[ 0 ].encoding && CORE::CString( "pack/Lightmap-0_comp_light_exr.dds" ) == definition.pages[ 0 ].texture );
        ASSERT_TRUE( 4 == definition.pages[ 0 ].width && 2 == definition.pages[ 0 ].height && CORE::CString( "pack/Lightmap-0_comp_dir.png" ) == definition.pages[ 0 ].direction );
        ASSERT_TRUE( TDefinition::LIGHTMAPENCODING_SHADOWMASK == definition.pages[ 1 ].encoding && 2 == definition.pages[ 1 ].width && 2 == definition.pages[ 1 ].height );
        ASSERT_TRUE( 1.0f == definition.pages[ 0 ].directionScale && 1.0f == definition.directionalSpecular );
        ASSERT_TRUE( CORE::CString( "pack/Lightmap-0_sky.png" ) == definition.pages[ 0 ].skyOcclusion && VfsFileExists( profileDir + "/" + definition.pages[ 0 ].skyOcclusion ) );
        ASSERT_TRUE( CORE::CString( "pack/Lightmap-0_mask.png" ) == definition.pages[ 0 ].aoMask && VfsFileExists( profileDir + "/" + definition.pages[ 0 ].aoMask ) );
        IMAGE::CDdsFile pageDds;
        ASSERT_TRUE( LoadDdsFile( profileDir + "/" + definition.pages[ 0 ].texture, pageDds ) );
        ASSERT_TRUE( 4 == pageDds.GetWidth() && 2 == pageDds.GetHeight() && 32.0f == HalfOf( pageDds, 0, 0, 7, 0 ) && 8.0f == HalfOf( pageDds, 0, 0, 3, 1 ) );
        ASSERT_TRUE( VfsFileExists( profileDir + "/" + definition.pages[ 1 ].texture ) && VfsFileExists( profileDir + "/" + definition.pages[ 0 ].direction ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "the page and the bindings that sample it are left out" ) );

        // the bindings: Wall with its page and shadow mask channel, the rug that only uses the probes; the floor is left out with its missing page
        ASSERT_TRUE( 2 == definition.bindings.size() );
        const TDefinition::CBinding& wallBinding = definition.bindings[ 0 ];
        ASSERT_TRUE( CORE::CString( "Wall" ) == wallBinding.node && 0 == wallBinding.page && 1 == wallBinding.uvSet && 1 == wallBinding.shadowPage );
        ASSERT_TRUE( 0.5f == wallBinding.scaleBias[ 0 ] && 0.25f == wallBinding.scaleBias[ 1 ] && 0.125f == wallBinding.scaleBias[ 2 ] && 0.25f == wallBinding.scaleBias[ 3 ] );
        ASSERT_TRUE( CORE::CString( "Lamp" ) == wallBinding.channelLights[ 0 ] && wallBinding.channelLights[ 1 ].IsNULLOrEmpty() && 3.0f == wallBinding.invPenumbra[ 0 ] );
        ASSERT_TRUE( CORE::CString( "Rug" ) == definition.bindings[ 1 ].node && definition.bindings[ 1 ].usesProbes && -1 == definition.bindings[ 1 ].page );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "the lightmap page of the binding is not there" ) );

        // the lights by the names of their nodes
        ASSERT_TRUE( 2 == definition.lights.size() );
        const TDefinition::CLight* lamp = definition.FindLight( "Lamp" );
        const TDefinition::CLight* sun = definition.FindLight( "Sun" );
        ASSERT_TRUE( GUCEF_NULL != lamp && TDefinition::BAKEMODE_MIXED == lamp->bakeMode && 0 == lamp->shadowChannel );
        ASSERT_TRUE( GUCEF_NULL != sun && TDefinition::BAKEMODE_BAKED == sun->bakeMode && -1 == sun->shadowChannel );

        // the probes file: the tetrahedra with the encoding of Unity; the field of bricks is refused by name
        ASSERT_TRUE( 1 == definition.probeFields.size() && TDefinition::PROBEFIELDKIND_TETRAHEDRA == definition.probeFields[ 0 ].kind );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_SKIPPED, "has no reader" ) );
        TData data;
        ASSERT_TRUE( data.LoadFile( profileDir + "/" + definition.probesFile, problem ) );
        ASSERT_TRUE( 1 == data.fields.size() && 0 == data.FindFieldAt( definition.probeFields[ 0 ].offset ) );
        ASSERT_TRUE( TData::SHENCODING_IRRADIANCE_POLYNOMIAL == data.fields[ 0 ].shEncoding && SameBasis( unity, data.fields[ 0 ].basis ) );
        ASSERT_TRUE( 4 == data.fields[ 0 ].positions.size() / 3 && 108 == data.fields[ 0 ].sh.size() && 0.01f * 107.0f == data.fields[ 0 ].sh[ 107 ] );

        // the reflection probes: the box probe with its cube; the lat-long and the prefiltered cube are refused by name
        ASSERT_TRUE( 1 == definition.reflectionProbes.size() );
        const TDefinition::CReflectionProbe& cube = definition.reflectionProbes[ 0 ];
        ASSERT_TRUE( CORE::CString( "Probe" ) == cube.node && TDefinition::REFLECTIONSHAPE_BOX == cube.shape && cube.boxProjection && TDefinition::MIPCONVENTION_UNITY == cube.mips );
        ASSERT_TRUE( 4.0f == cube.box[ 0 ] && 3.0f == cube.box[ 1 ] && 5.0f == cube.box[ 2 ] && 0.5f == cube.offset[ 1 ] && 0.5f == cube.blend && 1.5f == cube.intensity && 2 == cube.priority );
        IMAGE::CDdsFile cubeDds;
        ASSERT_TRUE( LoadDdsFile( profileDir + "/" + cube.cube, cubeDds ) );
        ASSERT_TRUE( cubeDds.IsCube() && IMAGE::CDdsFile::FORMAT_RGBA16F == cubeDds.GetFormat() && 4 == cubeDds.GetWidth() && 3 == cubeDds.GetMipCount() );
        ASSERT_TRUE( (Float32) ( 0 * 16 + 1 * 4 + 3 ) == HalfOf( cubeDds, 0, 0, 1 * 4 + 0, 0 ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_SKIPPED, "no strip of six faces" ) && ReportHas( report, REPORTITEM_SKIPPED, "holds the prefiltered mips already" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Baked lighting cook: a missing direction map makes the page a plain linear page, with an approximation in the report; a HDR lightmap is cooked like an EXR" )
    try
    {
        MakeWorkFolder( "bake_direction" );
        const Float32 light[ 2 * 2 * 3 ] = { 1, 1, 1,  2, 2, 2,  3, 3, 3,  4, 4, 4 };
        ASSERT_TRUE( WriteTestExr( "/work/bake_direction/src/Lightmap-0.exr", 2, 2, light ) );
        CAssetScene scene;
        BuildBakeScene( scene );
        CAssetBakedLighting& baked = scene.bakedLighting;
        baked.source = "unity";
        CAssetLightmapPage page;
        page.encoding = CAssetLightmapPage::ENCODING_LINEAR_DIRECTIONAL;
        page.file = "work/bake_direction/src/Lightmap-0.exr";
        page.directionFile = "work/bake_direction/src/Lightmap-0_dir.png";
        baked.pages.push_back( page );
        CAssetLightmapBinding wall;
        wall.node = 1;
        wall.page = 0;
        baked.bindings.push_back( wall );
        CConversionReport report;
        ASSERT_TRUE( CookBake( "bake_direction", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        TDefinition definition;
        CORE::CString problem;
        ASSERT_TRUE( TDefinition::Load( GetProfileDir( "bake_direction" ) + "/" + FolderOfScene + "Level.gupbake.json", definition, problem ) );
        ASSERT_TRUE( 1 == definition.pages.size() && TDefinition::LIGHTMAPENCODING_LINEAR == definition.pages[ 0 ].encoding && definition.pages[ 0 ].direction.IsNULLOrEmpty() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "lit without direction" ) );
        // nothing needs a probes file
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "bake_direction" ) + "/" + FolderOfScene + "Level.gupprobes" ) );
        ASSERT_TRUE( definition.probesFile.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Baked lighting cook: a source with unknown axes is refused by name and writes nothing; a scene without baked lighting gets no file and no scene property" )
    try
    {
        MakeWorkFolder( "bake_refused" );
        CAssetScene scene;
        BuildBakeScene( scene );
        scene.bakedLighting.source = "godot";
        CAssetLightmapBinding wall;
        wall.node = 1;
        wall.usesProbes = true;
        scene.bakedLighting.bindings.push_back( wall );
        CConversionReport report;
        ASSERT_TRUE( CookBake( "bake_refused", scene, report ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_SKIPPED, "axes of its lightmap directions and probe coefficients are not known" ) );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "bake_refused" ) + "/" + FolderOfScene + "Level.gupbake.json" ) );
        ASSERT_FALSE( ReadVfsText( GetProfileDir( "bake_refused" ) + "/" + FolderOfScene + "Level.scene" ).HasSubstr( "sceneBakedLighting" ) >= 0 );

        MakeWorkFolder( "bake_none" );
        CAssetScene plain;
        BuildBakeScene( plain );
        CConversionReport plainReport;
        ASSERT_TRUE( CookBake( "bake_none", plain, plainReport ) );
        ASSERT_FALSE( ReadVfsText( GetProfileDir( "bake_none" ) + "/" + FolderOfScene + "Level.scene" ).HasSubstr( "sceneBakedLighting" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Baked lighting cook: the baked lighting that the Unity converter makes from lighting data is cooked, loaded by the runtime classes, and a baked probe cube of the pack comes along" )
    try
    {
        using namespace GUCEF::ASSETPLUGIN::UNITY;
        MakeWorkFolder( "bake_unity" );
        const Float32 light[ 4 * 2 * 3 ] = { 1, 1, 1,  2, 2, 2,  4, 4, 4,  8, 8, 8,  0.5f, 0.5f, 0.5f,  0.25f, 0.25f, 0.25f,  16, 16, 16,  32, 32, 32 };
        ASSERT_TRUE( WriteTestExr( "/work/bake_unity/src/Lightmap-0_comp_light.exr", 4, 2, light ) );
        ASSERT_TRUE( WriteTestStrip( "/work/bake_unity/src/ReflectionProbe-0.exr", true ) );

        // lighting data as the reader makes it: one lightmap, a lightmapped renderer, a mixed light on the channel 0 and a baked light, probes of one cell
        CAssetScene scene;
        BuildBakeScene( scene );
        CUnityLightingData lighting;
        lighting.lightmaps.push_back( CUnityLightingData::SLightmap() );
        CUnityLightingData::SRenderer renderer;
        renderer.targetObject = 1001;
        renderer.lightmapIndex = 0;
        renderer.lightmapST[ 0 ] = 0.5f; renderer.lightmapST[ 1 ] = 0.25f; renderer.lightmapST[ 2 ] = 0.125f; renderer.lightmapST[ 3 ] = 0.5f;
        lighting.renderers.push_back( renderer );
        CUnityLightingData::SLight mixed;
        mixed.targetObject = 2001;
        mixed.lightmapBakeType = 1;
        mixed.occlusionMaskChannel = 0;
        lighting.lights.push_back( mixed );
        CUnityLightingData::SLight baked;
        baked.targetObject = 2002;
        baked.lightmapBakeType = 2;
        lighting.lights.push_back( baked );
        CUnityLightProbes probes;
        const Float32 positions[ 12 ] = { 0, 0, 0,  1, 0, 0,  0, 1, 0,  0, 0, 1 };
        for ( UInt32 i=0; i<12; ++i )
            probes.positions.push_back( positions[ i ] );
        for ( UInt32 i=0; i<4 * 27; ++i )
            probes.coefficients.push_back( 0.01f * (Float32) i );
        const Int32 cell[ 8 ] = { 0, 1, 2, 3, -1, -1, -1, -1 };
        for ( UInt32 i=0; i<8; ++i )
            probes.tetrahedra.push_back( cell[ i ] );
        for ( UInt32 i=0; i<12; ++i )
            probes.tetraMatrices.push_back( 0.25f * (Float32) i );
        CUnityBakedLightingConverter::TObjectNodeMap objectNodes;
        objectNodes[ 1001 ] = 1;
        objectNodes[ 2001 ] = 4;
        objectNodes[ 2002 ] = 5;
        CORE::CString::StringVector lightmapFiles, directionFiles, maskFiles, notes;
        lightmapFiles.push_back( "work/bake_unity/src/Lightmap-0_comp_light.exr" );
        directionFiles.push_back( "" );
        maskFiles.push_back( "" );
        ASSERT_TRUE( CUnityBakedLightingConverter::AddScene( lighting, probes, objectNodes, lightmapFiles, directionFiles, maskFiles, CORE::CString::StringVector(), scene, notes ) );
        ASSERT_TRUE( notes.empty() );

        // the baked probe of the lighting data: the importer names the cube EXR of the pack, the node of the component and its volume
        CAssetReflectionProbe probe;
        probe.node = 6;
        probe.influenceRadius = 6.0f;
        probe.mips = CAssetReflectionProbe::MIPS_UNITY;
        probe.cubeFile = "work/bake_unity/src/ReflectionProbe-0.exr";
        scene.bakedLighting.reflectionProbes.push_back( probe );

        CConversionReport report;
        ASSERT_TRUE( CookBake( "bake_unity", scene, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString profileDir = GetProfileDir( "bake_unity" );
        TDefinition definition;
        CORE::CString problem;
        ASSERT_TRUE( TDefinition::Load( profileDir + "/" + FolderOfScene + "Level.gupbake.json", definition, problem ) );
        ASSERT_TRUE( 1 == definition.pages.size() && TDefinition::LIGHTMAPENCODING_LINEAR == definition.pages[ 0 ].encoding && 4 == definition.pages[ 0 ].width && 2 == definition.pages[ 0 ].height );
        ASSERT_TRUE( 1 == definition.bindings.size() && CORE::CString( "Wall" ) == definition.bindings[ 0 ].node && 1 == definition.bindings[ 0 ].uvSet );
        // the v flip of the scale and offset of Unity: 1 - 0.25 - 0.5
        ASSERT_TRUE( 0.5f == definition.bindings[ 0 ].scaleBias[ 0 ] && 0.25f == definition.bindings[ 0 ].scaleBias[ 1 ] && 0.125f == definition.bindings[ 0 ].scaleBias[ 2 ] && 0.25f == definition.bindings[ 0 ].scaleBias[ 3 ] );
        const TDefinition::CLight* lamp = definition.FindLight( "Lamp" );
        const TDefinition::CLight* sun = definition.FindLight( "Sun" );
        ASSERT_TRUE( GUCEF_NULL != lamp && TDefinition::BAKEMODE_MIXED == lamp->bakeMode && 0 == lamp->shadowChannel );
        ASSERT_TRUE( GUCEF_NULL != sun && TDefinition::BAKEMODE_BAKED == sun->bakeMode );
        ASSERT_TRUE( 1 == definition.probeFields.size() );
        TData data;
        ASSERT_TRUE( data.LoadFile( profileDir + "/" + definition.probesFile, problem ) );
        Float32 unity[ 9 ];
        ASSERT_TRUE( OGRECOMMON::CBakedLightingCook::GetAxesBasis( "unity", unity ) );
        ASSERT_TRUE( TData::BLOCKKIND_TETRAHEDRA == data.fields[ 0 ].kind && TData::SHENCODING_IRRADIANCE_POLYNOMIAL == data.fields[ 0 ].shEncoding && SameBasis( unity, data.fields[ 0 ].basis ) );
        ASSERT_TRUE( 1 == definition.reflectionProbes.size() && CORE::CString( "Probe" ) == definition.reflectionProbes[ 0 ].node && TDefinition::REFLECTIONSHAPE_SPHERE == definition.reflectionProbes[ 0 ].shape );
        IMAGE::CDdsFile cubeDds;
        ASSERT_TRUE( LoadDdsFile( profileDir + "/" + definition.reflectionProbes[ 0 ].cube, cubeDds ) && cubeDds.IsCube() && 3 == cubeDds.GetMipCount() );
        ASSERT_TRUE( (Float32) ( 5 * 16 + 2 * 4 + 1 ) == HalfOf( cubeDds, 4, 0, 2 * 4 + 2, 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
