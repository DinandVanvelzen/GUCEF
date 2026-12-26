/*
 *  AssetConverterLib tests: the bake of the surface of a mesh onto another one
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

#include <algorithm>
#include <math.h>
#include <stdlib.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#include "AssetConverterLib_CMaterialSurfaceSampler.h"
#define ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#endif /* ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H ? */

#ifndef ASSETCONVERTERLIB_CMESHPREPARATION_H
#include "AssetConverterLib_CMeshPreparation.h"
#define ASSETCONVERTERLIB_CMESHPREPARATION_H
#endif /* ASSETCONVERTERLIB_CMESHPREPARATION_H ? */

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H
#include "AssetConverterLib_CMeshSimplifySettings.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#include "AssetConverterLib_CSimplifyMeshesPostProcessor.h"
#define ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERBAKER_H
#include "AssetConverterLib_CSurfaceTransferBaker.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERBAKER_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERMETHODSELECTOR_H
#include "AssetConverterLib_CSurfaceTransferMethodSelector.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERMETHODSELECTOR_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERMETHODSELECTOR_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#include "AssetConverterLib_CSurfaceTransferSettings.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#include "AssetConverterLib_CTransferSurfacePostProcessor.h"
#define ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H ? */

#include "TestAssetConverterSupport.h"
#include "TestSurfaceTransferBake.h"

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

typedef MATH::TFloat32Vector3D TVector3;

void
AddVertex( CAssetSubMesh& subMesh, const TVector3& p, const TVector3& n, Float32 u, Float32 v )
{GUCEF_TRACE;

    const Float32 values[ 6 ] = { p.x, p.y, p.z, n.x, n.y, n.z };
    subMesh.m_positions.insert( subMesh.m_positions.end(), values, values + 3 );
    subMesh.m_normals.insert( subMesh.m_normals.end(), values + 3, values + 6 );
    subMesh.m_uvSets[ 0 ].push_back( u );
    subMesh.m_uvSets[ 0 ].push_back( v );
}

/** A ball around the origin with smooth normals */
void
AddBall( CAssetMesh& mesh, UInt32 columns, UInt32 rows )
{GUCEF_TRACE;

    CAssetSubMesh subMesh;
    for ( UInt32 r=0; r<=rows; ++r )
        for ( UInt32 c=0; c<=columns; ++c )
        {
            const Float32 down = 3.14159265f * (Float32) r / (Float32) rows;
            const Float32 turn = 6.28318531f * (Float32) c / (Float32) columns;
            const TVector3 n( sinf( down ) * sinf( turn ), cosf( down ), sinf( down ) * cosf( turn ) );
            AddVertex( subMesh, n, n, (Float32) c / (Float32) columns, (Float32) r / (Float32) rows );
        }
    for ( UInt32 r=0; r<rows; ++r )
        for ( UInt32 c=0; c<columns; ++c )
        {
            const UInt32 a = r * ( columns + 1 ) + c;
            const UInt32 corners[ 6 ] = { a, a + columns + 1, a + columns + 2, a, a + columns + 2, a + 1 };
            for ( UInt32 t=0; t<2; ++t )
                if ( !( 0 == r && 1 == t ) && !( rows - 1 == r && 0 == t ) )
                    subMesh.m_indices.insert( subMesh.m_indices.end(), corners + t*3, corners + t*3 + 3 );
        }
    subMesh.m_materialIndex = 0;
    mesh.subMeshes.push_back( subMesh );
}

/** A square of 1 x 1 at a height, that looks up or down, with its texture coordinates in a part of the texture */
CAssetSubMesh
MakeSquare( Float32 height, bool looksUp, Float32 left, Float32 right )
{GUCEF_TRACE;

    CAssetSubMesh subMesh;
    const TVector3 n( 0.0f, looksUp ? 1.0f : -1.0f, 0.0f );
    for ( UInt32 c=0; c<4; ++c )
    {
        const Float32 x = 1 == c || 2 == c ? 1.0f : 0.0f, z = c >= 2 ? 1.0f : 0.0f;
        AddVertex( subMesh, TVector3( x, height, z ), n, left + ( right - left ) * x, z );
    }
    static const UInt32 up[ 6 ] = { 0, 2, 1, 0, 3, 2 }, down[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    subMesh.m_indices.assign( looksUp ? up : down, ( looksUp ? up : down ) + 6 );
    return subMesh;
}

CMaterialSurfaceSampler::CSurface
MakeSurface( Float32 r, Float32 g, Float32 b )
{GUCEF_TRACE;

    CMaterialSurfaceSampler::CSurface surface;
    surface.baseColourFactor[ 0 ] = r;
    surface.baseColourFactor[ 1 ] = g;
    surface.baseColourFactor[ 2 ] = b;
    surface.metalnessFactor = 0.0f;
    return surface;
}

/** Settings that leave the colours as they are */
CSurfaceTransferSettings
WithoutTuning( const CSurfaceTransferSettings& settings = CSurfaceTransferSettings() )
{GUCEF_TRACE;

    CSurfaceTransferSettings plain( settings );
    plain.m_colourOcclusion = plain.m_heightGradient = plain.m_curvature = 0.0f;
    return plain;
}

bool
Bake( const CMaterialSurfaceSampler& source, CAssetMesh& target, UInt32 side, const CSurfaceTransferSettings& settings, CSurfaceTransferBaker::CResult& result,
      const CSurfaceTransferBaker::TInt32Vector& jointParents = CSurfaceTransferBaker::TInt32Vector(), UInt32 threadCount = 0 )
{GUCEF_TRACE;

    for ( size_t s=0; s<target.subMeshes.size(); ++s )
        if ( target.subMeshes[ s ].m_tangents.empty() )
            CMeshPreparation::GenerateTangents( target.subMeshes[ s ], 0 );
    CSurfaceTransferBaker::CInput input;
    input.source = &source;
    input.target = &target;
    input.side = side;
    input.jointParents = jointParents;
    input.threadCount = threadCount;
    CORE::CString problem;
    const bool isBaked = CSurfaceTransferBaker::Bake( input, WithoutTuning( settings ), result, problem );
    if ( !isBaked )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SurfaceTransferBakeTests: " << problem );
    return isBaked;
}

const UInt8*
TexelAt( const IMAGE::CPixelMap& picture, Float32 u, Float32 v )
{GUCEF_TRACE;

    const UInt32 x = (UInt32) ( u * (Float32) picture.GetWidthInPixels() ), y = (UInt32) ( v * (Float32) picture.GetHeightInPixels() );
    return Texels( picture ) + ( (size_t) y * picture.GetWidthInPixels() + x ) * picture.GetNumberOfChannelsPerPixel();
}

/** Mostly the channel, in a texel of the colour or in the colour without a texture */
bool
IsChannel( const CSurfaceTransferBaker::CResult& result, Float32 u, Float32 v, UInt32 channel )
{GUCEF_TRACE;

    if ( result.colour.IsNULL() )
        return result.colourFactor[ channel ] > 0.95f && result.colourFactor[ ( channel + 1 ) % 3 ] < 0.05f && result.colourFactor[ ( channel + 2 ) % 3 ] < 0.05f;
    const UInt8* const texel = TexelAt( *result.colour, u, v );
    return texel[ channel ] > 250 && texel[ ( channel + 1 ) % 3 ] < 5 && texel[ ( channel + 2 ) % 3 ] < 5;
}

/** The value of a channel between the texels, as a graphics card reads it */
Float32
ReadBetween( const IMAGE::CPixelMap& picture, Float32 u, Float32 v, UInt32 channel )
{GUCEF_TRACE;

    const Float32 x = u * (Float32) picture.GetWidthInPixels() - 0.5f, y = v * (Float32) picture.GetHeightInPixels() - 0.5f;
    const Int32 x0 = (Int32) floorf( x ), y0 = (Int32) floorf( y );
    Float32 sum = 0.0f;
    for ( Int32 i=0; i<4; ++i )
    {
        const Int32 cx = std::max( 0, std::min( (Int32) picture.GetWidthInPixels() - 1, x0 + i % 2 ) ), cy = std::max( 0, std::min( (Int32) picture.GetHeightInPixels() - 1, y0 + i / 2 ) );
        const Float32 weight = ( 0 == i % 2 ? 1.0f - ( x - (Float32) x0 ) : x - (Float32) x0 ) * ( 0 == i / 2 ? 1.0f - ( y - (Float32) y0 ) : y - (Float32) y0 );
        sum += weight * (Float32) Texels( picture )[ ( (size_t) cy * picture.GetWidthInPixels() + (size_t) cx ) * picture.GetNumberOfChannelsPerPixel() + channel ];
    }
    return sum / 255.0f;
}

/** The largest angle in degrees between the normals that a pixel shader makes of the texture and those of a ball, or of a level square */
Float32
GetWorstAngle( const CAssetMesh& target, const IMAGE::CPixelMap& normals, bool isNormalised, bool isFlat = false )
{GUCEF_TRACE;

    Float32 worst = 0.0f;
    const CAssetSubMesh& subMesh = target.subMeshes[ 0 ];
    for ( size_t i=0; i+2<subMesh.m_indices.size(); i+=3 )
        for ( UInt32 place=0; place<4; ++place )
        {
            static const Float32 shares[ 4 ][ 3 ] = { { 0.34f, 0.33f, 0.33f }, { 0.7f, 0.15f, 0.15f }, { 0.15f, 0.7f, 0.15f }, { 0.15f, 0.15f, 0.7f } };
            TVector3 p( 0.0f, 0.0f, 0.0f ), n( p ), t( p );
            Float32 u = 0.0f, v = 0.0f, w = 1.0f;
            for ( UInt32 c=0; c<3; ++c )
            {
                const size_t corner = subMesh.m_indices[ i+c ];
                const Float32 share = shares[ place ][ c ];
                p += TVector3( subMesh.m_positions[ corner*3 ], subMesh.m_positions[ corner*3+1 ], subMesh.m_positions[ corner*3+2 ] ) * share;
                n += TVector3( subMesh.m_normals[ corner*3 ], subMesh.m_normals[ corner*3+1 ], subMesh.m_normals[ corner*3+2 ] ) * share;
                t += TVector3( subMesh.m_tangents[ corner*4 ], subMesh.m_tangents[ corner*4+1 ], subMesh.m_tangents[ corner*4+2 ] ) * share;
                w = subMesh.m_tangents[ corner*4+3 ];
                u += subMesh.m_uvSets[ 0 ][ corner*2 ] * share;
                v += subMesh.m_uvSets[ 0 ][ corner*2+1 ] * share;
            }
            if ( isNormalised )
            {
                n.TryNormalize( n, 1.0e-6f );
                t.TryNormalize( t, 1.0e-6f );
            }
            TVector3 b = n.Cross( t );
            if ( isNormalised )
                b.TryNormalize( b, 1.0e-6f );
            b *= w;
            TVector3 shown = t * ( 2.0f * ReadBetween( normals, u, v, 0 ) - 1.0f ) + b * ( 2.0f * ReadBetween( normals, u, v, 1 ) - 1.0f ) + n * ( 2.0f * ReadBetween( normals, u, v, 2 ) - 1.0f );
            TVector3 expected;
            if ( isFlat )
                p = TVector3( 0.0f, 1.0f, 0.0f );
            if ( !shown.TryNormalize( shown, 1.0e-6f ) || !p.TryNormalize( expected, 1.0e-6f ) )
                return 180.0f;
            worst = std::max( worst, acosf( std::min( 1.0f, shown.Dot( expected ) ) ) * 57.29578f );
        }
    return worst;
}

bool
IsSame( const IMAGE::TPixelMapPtr& a, const IMAGE::TPixelMapPtr& b )
{GUCEF_TRACE;

    if ( a.IsNULL() || b.IsNULL() )
        return a.IsNULL() == b.IsNULL();
    const size_t size = (size_t) a->GetPixelCount() * a->GetNumberOfChannelsPerPixel();
    if ( size != (size_t) b->GetPixelCount() * b->GetNumberOfChannelsPerPixel() )
        return false;
    for ( size_t i=0; i<size; ++i )
        if ( Texels( *a )[ i ] != Texels( *b )[ i ] )
            return false;
    return true;
}

/** A picture whose red grows to the right and whose green grows downwards */
IMAGE::TPixelMapPtr
MakeRamp( UInt32 side, UInt8 blue )
{GUCEF_TRACE;

    GUCEF::vector< UInt8 > texels;
    for ( UInt32 y=0; y<side; ++y )
        for ( UInt32 x=0; x<side; ++x )
        {
            texels.push_back( (UInt8) ( 60 + x * 130 / ( side - 1 ) ) );
            texels.push_back( (UInt8) ( 60 + y * 130 / ( side - 1 ) ) );
            texels.push_back( blue );
        }
    return IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( &texels[ 0 ], side, side, IMAGE::PSF_RGB, DATATYPE_UINT8 ) );
}

/** Two materials with a texture each, in a work folder */
bool
AddMaterials( CAssetScene& scene, const CORE::CString& folder )
{GUCEF_TRACE;

    for ( UInt32 m=0; m<2; ++m )
    {
        CAssetTexture texture;
        texture.m_name = "ramp" + CORE::UInt32ToString( m );
        texture.m_sources.push_back( folder + "/ramp" + CORE::UInt32ToString( m ) + ".png" );
        if ( !CTextureBaker::SavePng( texture.m_sources[ 0 ], *MakeRamp( 64, 0 == m ? 40 : 200 ) ) )
            return false;
        scene.m_textures.push_back( texture );
        CAssetMaterial material;
        material.m_name = "material" + CORE::UInt32ToString( m );
        material.m_baseColorTexture = CAssetTextureReference( (Int32) m );
        material.m_metallicFactor = 0.0f;
        material.m_roughnessFactor = 0.6f;
        scene.m_materials.push_back( material );
    }
    return true;
}

/** The largest difference of the colours at the same places of two meshes with the same triangles */
Float32
GetColourDifference( const CMaterialSurfaceSampler& a, const CMaterialSurfaceSampler& b )
{GUCEF_TRACE;

    Float32 worst = 0.0f;
    for ( UInt32 s=0; s<(UInt32) a.GetMesh()->subMeshes.size(); ++s )
        for ( UInt32 t=0; t<a.GetMesh()->subMeshes[ s ].GetTriangleCount(); ++t )
        {
            CMaterialSurfaceSampler::CHit hit;
            hit.subMesh = s;
            hit.triangle = t;
            hit.u = 0.3f;
            hit.v = 0.3f;
            Float32 one[ 4 ], other[ 4 ];
            if ( !a.SampleColour( hit, one ) || !b.SampleColour( hit, other ) )
                return 1.0f;
            for ( UInt32 c=0; c<3; ++c )
                worst = std::max( worst, fabsf( one[ c ] - other[ c ] ) );
        }
    return worst;
}

/** A square of 'size' metres with 'cells' squares per side and waves of a height; its normals are those of the waves, or straight up */
CAssetMesh
MakeWaves( UInt32 cells, Float32 height, bool hasSmoothNormals, Float32 repeats )
{GUCEF_TRACE;

    CAssetSubMesh subMesh;
    const Float32 waves = 6.0f * 6.28318531f;
    for ( UInt32 z=0; z<=cells; ++z )
        for ( UInt32 x=0; x<=cells; ++x )
        {
            const Float32 u = (Float32) x / (Float32) cells, v = (Float32) z / (Float32) cells;
            TVector3 n( hasSmoothNormals ? -height * waves * cosf( waves * u ) : 0.0f, 1.0f, 0.0f );
            n.TryNormalize( n, 1.0e-6f );
            AddVertex( subMesh, TVector3( u, height * sinf( waves * u ), v ), n, u * repeats, v * repeats );
        }
    for ( UInt32 z=0; z<cells; ++z )
        for ( UInt32 x=0; x<cells; ++x )
        {
            const UInt32 a = z * ( cells + 1 ) + x;
            const UInt32 corners[ 6 ] = { a, a + cells + 1, a + cells + 2, a, a + cells + 2, a + 1 };
            subMesh.m_indices.insert( subMesh.m_indices.end(), corners, corners + 6 );
        }
    subMesh.m_materialIndex = 0;
    CAssetMesh mesh;
    mesh.name = "Waves";
    mesh.subMeshes.push_back( subMesh );
    return mesh;
}

/** What a report says, as one text */
CORE::CString
GetReportText( const CConversionReport& report )
{GUCEF_TRACE;

    CORE::CDataNode node( "report", GUCEF_DATATYPE_OBJECT );
    report.Serialize( node );
    return CCanonicalJson::ToJson( node );
}

/** Transfers the surface of a scene with one mesh and settings that leave the method open; the method that was taken, by the report */
bool
TakesMethod( CAssetScene& scene, const CORE::CString& name, const char* method, const char* reason )
{GUCEF_TRACE;

    CConversionReport report;
    report.SelectAsset( name );
    CSurfaceTransferSettings settings;
    settings.m_textureSize = 64;
    settings.m_compares = false;
    CTransferSurfacePostProcessor::TransferScene( scene, settings, "work/transferauto/" + name, name, report );
    const CORE::CString text = GetReportText( report ) + CCanonicalJson::ToJson( scene.m_extras );
    const bool isTaken = ( text.HasSubstr( CORE::CString( "method " ) + method + "," ) >= 0 || text.HasSubstr( CORE::CString( "\"method\":\"" ) + method + "\"" ) >= 0 ) && text.HasSubstr( reason ) >= 0;
    if ( !isTaken )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SurfaceTransferBakeTests: " << name << " did not take " << method << ": " << text );
    return isTaken;
}

} // namespace

/*-------------------------------------------------------------------------*/

void
PerformSurfaceTransferBakeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetConverterLib.SurfaceTransferBake" );

    GUCEF_TESTFW_TESTCASE( "SurfaceTransferSettings: written and read again they are the same, and values that are not allowed are refused" )
    try
    {
        CSurfaceTransferSettings settings;
        settings.m_method = CSurfaceTransferSettings::METHOD_PACK;
        settings.m_textureSize = 512;
        settings.m_maps = CSurfaceTransferSettings::MAP_COLOUR | CSurfaceTransferSettings::MAP_NORMAL;
        settings.m_masks.push_back( "team" );
        settings.m_tangentFrame = CSurfaceTransferSettings::TANGENTFRAME_NORMALISED;
        settings.m_pixelSizeAtNearest = 0.25f;
        settings.m_compares = false;
        settings.m_comparison.distances.assign( 1, 12.0f );
        CORE::CDataNode node( "settings", GUCEF_DATATYPE_OBJECT );
        settings.Serialize( node );
        CSurfaceTransferSettings read;
        CORE::CString problem;
        ASSERT_TRUE( read.Deserialize( node, problem ) );
        CORE::CDataNode again( "settings", GUCEF_DATATYPE_OBJECT );
        read.Serialize( again );
        ASSERT_TRUE( CCanonicalJson::ToJson( node ) == CCanonicalJson::ToJson( again ) );
        ASSERT_TRUE( CSurfaceTransferSettings::METHOD_PACK == read.m_method && 512 == read.m_textureSize && 3 == read.m_maps && 1 == read.m_masks.size() && !read.m_compares );
        ASSERT_TRUE( CSurfaceTransferSettings::TANGENTFRAME_NORMALISED == read.m_tangentFrame && 1 == read.m_comparison.distances.size() && Near( 0.25f, read.m_pixelSizeAtNearest ) );

        static const char* const wrong[] = { "{\"method\":\"best\"}", "{\"textureSize\":500}", "{\"samplesPerSide\":0}", "{\"tangentFrame\":\"other\"}", "{\"maps\":[\"height\"]}",
                                             "{\"maxDistance\":2}", "{\"comparison\":{\"distances\":[0]}}" };
        for ( size_t w=0; w<sizeof( wrong ) / sizeof( wrong[ 0 ] ); ++w )
        {
            CORE::CDataNode document;
            CSurfaceTransferSettings refused;
            problem.Clear();
            ASSERT_TRUE( CCanonicalJson::Parse( wrong[ w ], document ) );
            ASSERT_TRUE( !refused.Deserialize( document, problem ) && !problem.IsNULLOrEmpty() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceTransferBaker: a ball of few triangles shows the normals of a fine one, by the arithmetic of the shader that the frame is for" )
    try
    {
        CAssetMesh source, target;
        AddBall( source, 128, 64 );
        AddBall( target, 10, 6 );
        CMaterialSurfaceSampler sampler;
        ASSERT_TRUE( sampler.SetGeometry( source ) );
        for ( UInt32 frame=0; frame<2; ++frame )
        {
            CSurfaceTransferSettings settings;
            settings.m_maxDistance = 0.1f;
            settings.m_samplesPerSide = 2;
            settings.m_tangentFrame = 0 == frame ? CSurfaceTransferSettings::TANGENTFRAME_INTERPOLATED : CSurfaceTransferSettings::TANGENTFRAME_NORMALISED;
            CSurfaceTransferBaker::CResult result;
            ASSERT_TRUE( Bake( sampler, target, 512, settings, result ) );
            ASSERT_TRUE( !result.normal.IsNULL() );
            const Float32 right = GetWorstAngle( target, *result.normal, 1 == frame );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SurfaceTransferBakeTests: frame " << frame << ": " << right << " degrees, missed " << result.missedPart );
            ASSERT_TRUE( right < 1.0f );
            ASSERT_TRUE( result.missedPart < 0.01f );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceTransferBaker: a large triangle whose normals point far apart looks flat in the shader that the frame is for, and not in the other" )
    try
    {
        CAssetMesh source, target;
        source.subMeshes.push_back( MakeSquare( 0.0f, true, 0.0f, 1.0f ) );
        target.subMeshes.push_back( MakeSquare( 0.0f, true, 0.0f, 1.0f ) );
        CAssetSubMesh& square = target.subMeshes[ 0 ];
        for ( size_t v=0; v<4; ++v )
        {
            TVector3 normal( square.m_positions[ v*3 ] - 0.5f, 0.8f, square.m_positions[ v*3+2 ] - 0.5f );
            normal.TryNormalize( normal, 1.0e-6f );
            square.m_normals[ v*3 ] = normal.x;
            square.m_normals[ v*3+1 ] = normal.y;
            square.m_normals[ v*3+2 ] = normal.z;
        }
        CMaterialSurfaceSampler sampler;
        ASSERT_TRUE( sampler.SetGeometry( source ) );
        for ( UInt32 frame=0; frame<2; ++frame )
        {
            CSurfaceTransferSettings settings;
            settings.m_tangentFrame = 0 == frame ? CSurfaceTransferSettings::TANGENTFRAME_INTERPOLATED : CSurfaceTransferSettings::TANGENTFRAME_NORMALISED;
            CSurfaceTransferBaker::CResult result;
            ASSERT_TRUE( Bake( sampler, target, 256, settings, result ) );
            ASSERT_TRUE( !result.normal.IsNULL() );
            const Float32 right = GetWorstAngle( target, *result.normal, 1 == frame, true ), wrong = GetWorstAngle( target, *result.normal, 0 == frame, true );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SurfaceTransferBakeTests: flat, frame " << frame << ": " << right << " degrees, in the other one " << wrong );
            ASSERT_TRUE( right < 0.6f );
            ASSERT_TRUE( wrong > 1.5f );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceTransferBaker: a mesh onto itself gives its textures" )
    try
    {
        CAssetMesh mesh;
        mesh.subMeshes.push_back( MakeSquare( 0.0f, true, 0.0f, 1.0f ) );
        CMeshPreparation::GenerateTangents( mesh.subMeshes[ 0 ], 0 );
        CMaterialSurfaceSampler sampler;
        const IMAGE::TPixelMapPtr ramp = MakeRamp( 64, 128 ), slope = MakeRamp( 64, 230 );
        CMaterialSurfaceSampler::CSurface surface;
        surface.baseColour.picture = sampler.AddPicture( ramp );
        surface.normal.picture = sampler.AddPicture( slope );
        surface.metallicRoughness.picture = surface.baseColour.picture;
        sampler.AddSurface( surface );
        ASSERT_TRUE( sampler.SetGeometry( mesh ) );
        CSurfaceTransferSettings settings;
        CSurfaceTransferBaker::CResult result;
        ASSERT_TRUE( Bake( sampler, mesh, 64, settings, result ) );
        ASSERT_TRUE( !result.colour.IsNULL() && !result.normal.IsNULL() && !result.surface.IsNULL() && result.emission.IsNULL() );
        ASSERT_TRUE( 0.0f == result.missedPart && 64 * 64 == result.coveredTexels );
        Int32 worst[ 3 ] = { 0, 0, 0 };
        for ( UInt32 y=1; y<63; ++y )
            for ( UInt32 x=1; x<63; ++x )
            {
                const size_t texel = ( (size_t) y * 64 + x ) * 3;
                const UInt8* const from = Texels( *ramp ) + texel;
                const UInt8* const direction = Texels( *slope ) + texel;
                for ( UInt32 c=0; c<3; ++c )
                    worst[ 0 ] = std::max( worst[ 0 ], abs( (Int32) from[ c ] - (Int32) Texels( *result.colour )[ texel + c ] ) );
                TVector3 normal( (Float32) direction[ 0 ] / 127.5f - 1.0f, (Float32) direction[ 1 ] / 127.5f - 1.0f, (Float32) direction[ 2 ] / 127.5f - 1.0f );
                normal.TryNormalize( normal, 1.0e-6f );
                const Float32 wanted[ 3 ] = { normal.x, normal.y, normal.z };
                for ( UInt32 c=0; c<3; ++c )
                    worst[ 1 ] = std::max( worst[ 1 ], abs( (Int32) ( ( wanted[ c ] * 0.5f + 0.5f ) * 255.0f + 0.5f ) - (Int32) Texels( *result.normal )[ texel + c ] ) );
                worst[ 2 ] = std::max( worst[ 2 ], abs( (Int32) from[ 1 ] - (Int32) Texels( *result.surface )[ texel + 1 ] ) );
            }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SurfaceTransferBakeTests: onto itself: colour " << worst[ 0 ] << ", normal " << worst[ 1 ] << ", roughness " << worst[ 2 ] );
        ASSERT_TRUE( worst[ 0 ] <= 2 && worst[ 1 ] <= 2 && worst[ 2 ] <= 2 );
        ASSERT_FALSE( result.hasOcclusion );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceTransferBaker: plates that face each other and the sides of a thin sheet keep their own colours" )
    try
    {
        // the reduced surfaces are farther from their own source than from the other one
        static const Float32 heights[ 2 ][ 4 ] = { { 0.0f, 0.02f, 0.009f, 0.011f }, { 0.0f, -0.003f, 0.001f, -0.001f } };
        for ( UInt32 sheet=0; sheet<2; ++sheet )
        {
            CAssetMesh source, target;
            source.subMeshes.push_back( MakeSquare( heights[ sheet ][ 0 ], true, 0.0f, 0.4f ) );
            source.subMeshes.push_back( MakeSquare( heights[ sheet ][ 1 ], false, 0.6f, 1.0f ) );
            target.subMeshes.push_back( MakeSquare( heights[ sheet ][ 2 ], true, 0.0f, 0.4f ) );
            target.subMeshes.push_back( MakeSquare( heights[ sheet ][ 3 ], false, 0.6f, 1.0f ) );
            CMaterialSurfaceSampler sampler;
            sampler.AddSurface( MakeSurface( 1.0f, 0.0f, 0.0f ) );
            sampler.AddSurface( MakeSurface( 0.0f, 0.0f, 1.0f ) );
            ASSERT_TRUE( sampler.SetGeometry( source ) );
            CSurfaceTransferBaker::CResult result;
            ASSERT_TRUE( Bake( sampler, target, 64, CSurfaceTransferSettings(), result ) );
            for ( UInt32 i=1; i<10; ++i )
            {
                const Float32 v = 0.1f * (Float32) i;
                ASSERT_TRUE( IsChannel( result, 0.05f, v, 0 ) && IsChannel( result, 0.3f, v, 0 ) );
                ASSERT_TRUE( IsChannel( result, 0.65f, v, 2 ) && IsChannel( result, 0.95f, v, 2 ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceTransferBaker: a cut-out lets the ray through to what is behind it, and is transparent where nothing is" )
    try
    {
        // red on the left, cut away on the right
        IMAGE::TPixelMapPtr picture = MakePicture( 32, 32, 255, 0, 0, 255 );
        UInt8* const texels = static_cast< UInt8* >( picture->GetDataPtr() );
        for ( UInt32 i=0; i<32 * 32; ++i )
            if ( i % 32 >= 16 )
                texels[ i*4 + 3 ] = 0;
        for ( UInt32 layers=1; layers<3; ++layers )
        {
            CAssetMesh source, target;
            source.subMeshes.push_back( MakeSquare( 0.01f, true, 0.0f, 1.0f ) );
            if ( 2 == layers )
                source.subMeshes.push_back( MakeSquare( 0.0f, true, 0.0f, 1.0f ) );
            target.subMeshes.push_back( MakeSquare( 0.01f, true, 0.0f, 1.0f ) );
            CMaterialSurfaceSampler sampler;
            CMaterialSurfaceSampler::CSurface holes;
            holes.baseColour.picture = sampler.AddPicture( picture );
            holes.alphaMode = ALPHAMODE_MASK;
            holes.alphaCutoff = 0.5f;
            sampler.AddSurface( holes );
            sampler.AddSurface( MakeSurface( 0.0f, 1.0f, 0.0f ) );
            ASSERT_TRUE( sampler.SetGeometry( source ) );
            CSurfaceTransferBaker::CResult result;
            ASSERT_TRUE( Bake( sampler, target, 32, CSurfaceTransferSettings(), result ) );
            ASSERT_TRUE( !result.colour.IsNULL() && 4 == result.colour->GetNumberOfChannelsPerPixel() );
            ASSERT_TRUE( 0.0f == result.missedPart );
            ASSERT_TRUE( IsChannel( result, 0.25f, 0.5f, 0 ) && 255 == TexelAt( *result.colour, 0.25f, 0.5f )[ 3 ] );
            // without anything behind the hole the texels under it get the colour around it
            ASSERT_TRUE( IsChannel( result, 0.75f, 0.5f, 2 == layers ? 1 : 0 ) );
            ASSERT_TRUE( ( 2 == layers ? 255 : 0 ) == TexelAt( *result.colour, 0.75f, 0.5f )[ 3 ] );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceTransferBaker: an arm that lies on a body takes its own surface by the joints" )
    try
    {
        // the reduced arm is nearer to the body than to the arm it was made from
        CAssetMesh source, target;
        source.subMeshes.push_back( MakeSquare( 0.0f, true, 0.0f, 1.0f ) );
        source.subMeshes.push_back( MakeSquare( 0.01f, true, 0.0f, 1.0f ) );
        target.subMeshes.push_back( MakeSquare( 0.004f, true, 0.0f, 1.0f ) );
        CAssetSubMesh* const parts[ 3 ] = { &source.subMeshes[ 0 ], &source.subMeshes[ 1 ], &target.subMeshes[ 0 ] };
        for ( UInt32 p=0; p<3; ++p )
        {
            parts[ p ]->m_influencesPerVertex = 1;
            parts[ p ]->m_joints.assign( 4, 0 == p ? 0 : 3 );
            parts[ p ]->m_weights.assign( 4, 1.0f );
        }
        CMaterialSurfaceSampler sampler;
        sampler.AddSurface( MakeSurface( 1.0f, 0.0f, 0.0f ) );
        sampler.AddSurface( MakeSurface( 0.0f, 1.0f, 0.0f ) );
        ASSERT_TRUE( sampler.SetGeometry( source ) );
        CSurfaceTransferBaker::CResult result;
        ASSERT_TRUE( Bake( sampler, target, 16, CSurfaceTransferSettings(), result ) );
        ASSERT_TRUE( IsChannel( result, 0.5f, 0.5f, 0 ) );

        // a chain of four joints: the arm is three steps from the body
        CSurfaceTransferBaker::TInt32Vector parents;
        for ( Int32 j=0; j<4; ++j )
            parents.push_back( j - 1 );
        ASSERT_TRUE( Bake( sampler, target, 16, CSurfaceTransferSettings(), result, parents ) );
        ASSERT_TRUE( IsChannel( result, 0.5f, 0.5f, 1 ) && 0.0f == result.missedPart );

        // two steps are near enough
        parents[ 3 ] = 1;
        ASSERT_TRUE( Bake( sampler, target, 16, CSurfaceTransferSettings(), result, parents ) );
        ASSERT_TRUE( IsChannel( result, 0.5f, 0.5f, 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceTransferBaker: a bulge over a flat triangle is hit, and the same input gives the same bytes with one thread and with many" )
    try
    {
        // a pyramid in the middle of the square; the corners of the square are on the surface
        CAssetMesh source, target;
        target.subMeshes.push_back( MakeSquare( 0.0f, true, 0.0f, 1.0f ) );
        source.subMeshes.push_back( MakeSquare( 0.0f, true, 0.0f, 1.0f ) );
        CAssetSubMesh bulge;
        static const Float32 corners[ 5 ][ 3 ] = { { 0.3f, 0.0f, 0.3f }, { 0.7f, 0.0f, 0.3f }, { 0.7f, 0.0f, 0.7f }, { 0.3f, 0.0f, 0.7f }, { 0.5f, 0.02f, 0.5f } };
        for ( UInt32 c=0; c<5; ++c )
            AddVertex( bulge, TVector3( corners[ c ][ 0 ], corners[ c ][ 1 ], corners[ c ][ 2 ] ), TVector3( 0.0f, 1.0f, 0.0f ), 0.0f, 0.0f );
        static const UInt32 sides[ 12 ] = { 0, 4, 1, 1, 4, 2, 2, 4, 3, 3, 4, 0 };
        bulge.m_indices.assign( sides, sides + 12 );
        source.subMeshes.push_back( bulge );
        // of the square around it only the strip behind is there, so nothing else is under the bulge
        static const Float32 low[ 3 ] = { 0.0f, -1.0f, 0.0f }, high[ 3 ] = { 1.0f, 1.0f, 0.3f };
        source.subMeshes[ 0 ].Clip( low, high );
        CMaterialSurfaceSampler sampler;
        sampler.AddSurface( MakeSurface( 1.0f, 0.0f, 0.0f ) );
        sampler.AddSurface( MakeSurface( 0.0f, 1.0f, 0.0f ) );
        ASSERT_TRUE( sampler.SetGeometry( source ) );
        CSurfaceTransferBaker::CResult one, many;
        CSurfaceTransferSettings settings;
        settings.m_maxDistance = 0.05f;
        ASSERT_TRUE( Bake( sampler, target, 64, settings, one, CSurfaceTransferBaker::TInt32Vector(), 1 ) );
        ASSERT_TRUE( Bake( sampler, target, 64, settings, many, CSurfaceTransferBaker::TInt32Vector(), 8 ) );
        ASSERT_TRUE( IsChannel( one, 0.5f, 0.5f, 1 ) && IsChannel( one, 0.5f, 0.4f, 1 ) && IsChannel( one, 0.5f, 0.1f, 0 ) );
        ASSERT_TRUE( one.largestDeviation >= 0.0199f );
        ASSERT_TRUE( IsSame( one.colour, many.colour ) && IsSame( one.normal, many.normal ) && IsSame( one.surface, many.surface ) );
        ASSERT_TRUE( one.missedPart == many.missedPart );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransferSurface: a reduced mesh gets a new layout, one material and textures, and is compared with its source" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        MakeWorkFolder( "transfernew" );
        CAssetScene scene;
        ASSERT_TRUE( AddMaterials( scene, "work/transfernew" ) );
        CAssetTexture relief;
        relief.m_sources.push_back( "work/transfernew/relief.png" );
        relief.m_usage = TEXTUREUSAGE_NORMAL;
        ASSERT_TRUE( CTextureBaker::SavePng( relief.m_sources[ 0 ], *MakeRamp( 64, 230 ) ) );
        scene.m_materials[ 0 ].m_normalTexture = CAssetTextureReference( (Int32) scene.m_textures.size() );
        scene.m_textures.push_back( relief );
        CAssetMesh ball;
        ball.name = "Ball";
        AddBall( ball, 64, 32 );
        // the lower half has the second material
        CAssetSubMesh::TUInt32Vector upper, lower;
        for ( UInt32 t=0; t<ball.subMeshes[ 0 ].GetTriangleCount(); ++t )
            ( t < ball.subMeshes[ 0 ].GetTriangleCount() / 2 ? upper : lower ).push_back( t );
        CAssetSubMesh halves[ 2 ];
        ball.subMeshes[ 0 ].ExtractTriangles( upper, halves[ 0 ] );
        ball.subMeshes[ 0 ].ExtractTriangles( lower, halves[ 1 ] );
        halves[ 1 ].m_materialIndex = 1;
        ball.subMeshes.assign( halves, halves + 2 );
        scene.m_meshes.push_back( ball );
        scene.m_nodes[ scene.AddNode( "Ball" ) ].mesh = 0;
        scene.m_settings.AddChild( "TransferSurface", GUCEF_DATATYPE_OBJECT );

        CConversionReport report;
        CMeshSimplifySettings simplify;
        simplify.m_triangles = 300;
        ASSERT_TRUE( 1 == CSimplifyMeshesPostProcessor::SimplifyScene( scene, simplify, report ) );
        ASSERT_FALSE( scene.m_surfaceTransferSource.IsEmpty() );
        CSurfaceTransferSettings settings;
        settings.m_textureSize = 256;
        ASSERT_TRUE( 1 == CTransferSurfacePostProcessor::TransferScene( scene, settings, "work/transfernew/out", "ball", report ) );

        ASSERT_TRUE( scene.m_surfaceTransferSource.IsEmpty() );
        ASSERT_TRUE( 1 == scene.m_materials.size() && scene.m_materials[ 0 ].m_name == "ball_surface0" );
        ASSERT_TRUE( scene.m_materials[ 0 ].m_baseColorTexture.IsUsed() && scene.m_materials[ 0 ].m_normalTexture.IsUsed() );
        ASSERT_TRUE( Near( 1.0f, scene.m_materials[ 0 ].m_baseColorFactor[ 0 ] ) );
        for ( size_t t=0; t<scene.m_textures.size(); ++t )
            ASSERT_TRUE( 256 == scene.m_textures[ t ].m_maxSize );
        for ( size_t s=0; s<scene.m_meshes[ 0 ].subMeshes.size(); ++s )
        {
            const CAssetSubMesh& subMesh = scene.m_meshes[ 0 ].subMeshes[ s ];
            ASSERT_TRUE( 0 == subMesh.m_materialIndex && subMesh.HasTangents() && subMesh.m_uvSets[ 0 ].size() == (size_t) subMesh.GetVertexCount() * 2 );
            for ( size_t i=0; i<subMesh.m_uvSets[ 0 ].size(); ++i )
                ASSERT_TRUE( subMesh.m_uvSets[ 0 ][ i ] >= 0.0f && subMesh.m_uvSets[ 0 ][ i ] <= 1.0f );
        }
        CORE::CDataNode values;
        ASSERT_TRUE( CCanonicalJson::Load( "work/transfernew/out/surface0_comparison.json", values ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SurfaceTransferBakeTests: difference " << values.GetAttributeValue( "difference" ).AsString() << ", " << CCanonicalJson::ToJson( scene.m_extras ) );
        ASSERT_FALSE( values.GetAttributeValue( "isAboveLimit" ).AsBool( true ) );
        IMAGE::TPixelMapPtr sheet;
        ASSERT_TRUE( CTextureBaker::LoadPicture( "work/transfernew/out/surface0_comparison.png", sheet ) );
        ASSERT_TRUE( GUCEF_NULL != scene.m_extras.FindChild( CTransferSurfacePostProcessor::ExtrasName ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransferSurface: packing two materials keeps the colours of every place" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        MakeWorkFolder( "transferpack" );
        CAssetScene scene;
        ASSERT_TRUE( AddMaterials( scene, "work/transferpack" ) );
        CAssetMesh mesh;
        mesh.name = "Plates";
        for ( UInt32 p=0; p<2; ++p )
        {
            mesh.subMeshes.push_back( MakeSquare( 0.5f * (Float32) p, true, 0.0f, 0.6f ) );
            mesh.subMeshes.back().m_materialIndex = (Int32) p;
        }
        scene.m_meshes.push_back( mesh );
        scene.m_nodes[ scene.AddNode( "Plates" ) ].mesh = 0;
        const CAssetScene before( scene );
        CConversionReport report;
        CSurfaceTransferSettings settings = WithoutTuning();
        settings.m_method = CSurfaceTransferSettings::METHOD_PACK;
        settings.m_textureSize = 256;
        settings.m_maps = CSurfaceTransferSettings::MAP_COLOUR | CSurfaceTransferSettings::MAP_ROUGHNESS;
        // the same mesh as the shape of a collider only has no surface to take over
        const UInt32 shape = (UInt32) scene.m_meshes.size();
        scene.m_meshes.push_back( CAssetMesh( scene.m_meshes[ 0 ] ) );
        CAssetCollider collider;
        collider.meshIndex = (Int32) shape;
        scene.m_nodes[ 0 ].colliders.push_back( collider );
        const size_t shapeSubMeshes = scene.m_meshes[ shape ].subMeshes.size();
        ASSERT_TRUE( 1 == CTransferSurfacePostProcessor::TransferScene( scene, settings, "work/transferpack/out", "plates", report ) );
        ASSERT_TRUE( shapeSubMeshes == scene.m_meshes[ shape ].subMeshes.size() );
        ASSERT_TRUE( 1 == scene.m_materials.size() && 1 == scene.m_textures.size() && Near( 0.6f, scene.m_materials[ 0 ].m_roughnessFactor, 0.003f ) );
        CMaterialSurfaceSampler old, made;
        CORE::CString problem;
        ASSERT_TRUE( old.SetMesh( before, before.m_meshes[ 0 ], report, problem ) && made.SetMesh( scene, scene.m_meshes[ 0 ], report, problem ) );
        const Float32 difference = GetColourDifference( old, made );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SurfaceTransferBakeTests: packed: " << difference );
        ASSERT_TRUE( difference < 0.01f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransferSurface: what a bake cannot carry keeps its textures" )
    try
    {
        for ( UInt32 kind=0; kind<3; ++kind )
        {
            CAssetScene scene;
            CAssetMaterial material;
            material.m_name = "special";
            if ( 0 == kind )
                material.m_alphaMode = ALPHAMODE_BLEND;
            else
                material.m_extensions.AddChild( 1 == kind ? "KHR_materials_clearcoat" : "GUCEF_material_graph", GUCEF_DATATYPE_OBJECT );
            scene.m_materials.push_back( material );
            CAssetMesh mesh;
            mesh.subMeshes.push_back( MakeSquare( 0.0f, true, 0.0f, 1.0f ) );
            mesh.subMeshes[ 0 ].m_materialIndex = 0;
            scene.m_meshes.push_back( mesh );
            scene.m_nodes[ scene.AddNode( "Plate" ) ].mesh = 0;
            CConversionReport report;
            CSurfaceTransferSettings settings;
            settings.m_method = CSurfaceTransferSettings::METHOD_NEWLAYOUT;
            ASSERT_TRUE( 0 == CTransferSurfacePostProcessor::TransferScene( scene, settings, "work/transferleft", "plate", report ) );
            ASSERT_TRUE( 1 == scene.m_materials.size() && scene.m_materials[ 0 ].m_name == "special" && 4 == scene.m_meshes[ 0 ].subMeshes[ 0 ].GetVertexCount() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceTransferMethodSelector: each condition leads to its method, and the reason names what decided" )
    try
    {
        typedef CSurfaceTransferMethodSelector TSelector;
        CORE::CString reason;
        TSelector::CMeasures good;
        ASSERT_TRUE( CSurfaceTransferSettings::METHOD_KEEP == TSelector::Select( good, reason ) );
        TSelector::CMeasures tiling( good );
        tiling.isTiling = tiling.hasOverlaps = true;
        tiling.surface = 200.0f;
        ASSERT_TRUE( CSurfaceTransferSettings::METHOD_LEAVE == TSelector::Select( tiling, reason ) && reason.HasSubstr( "200 square metres" ) >= 0 );
        tiling.surface = 100.0f;
        ASSERT_TRUE( CSurfaceTransferSettings::METHOD_KEEP == TSelector::Select( tiling, reason ) );
        tiling.normalPart = 0.5f;
        ASSERT_TRUE( CSurfaceTransferSettings::METHOD_NEWLAYOUT == TSelector::Select( tiling, reason ) && reason.HasSubstr( "repeats" ) >= 0 );

        TSelector::CMeasures bent( good );
        bent.normalPart = 0.94f;
        ASSERT_TRUE( CSurfaceTransferSettings::METHOD_REBAKE == TSelector::Select( bent, reason ) && reason.HasSubstr( "94 %" ) >= 0 );
        bent.hasOverlaps = true;
        ASSERT_TRUE( CSurfaceTransferSettings::METHOD_NEWLAYOUT == TSelector::Select( bent, reason ) && reason.HasSubstr( "share texels" ) >= 0 );

        TSelector::CMeasures divided( good );
        divided.materials = 3;
        ASSERT_TRUE( CSurfaceTransferSettings::METHOD_PACK == TSelector::Select( divided, reason ) && reason.HasSubstr( "3 materials" ) >= 0 );
        divided.normalPart = 0.5f;
        ASSERT_TRUE( CSurfaceTransferSettings::METHOD_NEWLAYOUT == TSelector::Select( divided, reason ) );

        TSelector::CMeasures lowered( good ), crossed( good ), wasted( good );
        lowered.trianglePart = 0.29f;
        crossed.crossedPart = 0.02f;
        wasted.cover = 0.49f;
        ASSERT_TRUE( CSurfaceTransferSettings::METHOD_NEWLAYOUT == TSelector::Select( lowered, reason ) && reason.HasSubstr( "29 % of the triangles" ) >= 0 );
        ASSERT_TRUE( CSurfaceTransferSettings::METHOD_NEWLAYOUT == TSelector::Select( crossed, reason ) && reason.HasSubstr( "seam" ) >= 0 );
        ASSERT_TRUE( CSurfaceTransferSettings::METHOD_NEWLAYOUT == TSelector::Select( wasted, reason ) && reason.HasSubstr( "49 % of the texture" ) >= 0 );

        TSelector::CMeasures plain( wasted );
        plain.hasTextures = plain.isReduced = false;
        ASSERT_TRUE( CSurfaceTransferSettings::METHOD_KEEP == TSelector::Select( plain, reason ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SurfaceTransferMethodSelector: coordinates that belong to another place, shared texels and the use of the texture are measured" )
    try
    {
        typedef CSurfaceTransferMethodSelector TSelector;
        const GUCEF::vector< UInt32 > sets( 1, 0 );
        const CAssetMesh source = MakeWaves( 48, 0.0f, true, 1.0f );
        CAssetMesh reduced = MakeWaves( 16, 0.0f, true, 1.0f );
        TSelector::CMeasures measures;
        TSelector::Measure( source, sets, reduced, sets, 0.03f, measures );
        ASSERT_TRUE( Near( 1.0f / 9.0f, measures.trianglePart ) && measures.cover > 0.98f && !measures.isTiling && !measures.hasOverlaps );
        ASSERT_TRUE( 0.0f == measures.crossedPart && Near( 1.0f, measures.normalPart ) );

        // the last quarter of the columns takes the texels of the first
        for ( UInt32 v=0; v<reduced.subMeshes[ 0 ].GetVertexCount(); ++v )
            if ( reduced.subMeshes[ 0 ].m_uvSets[ 0 ][ (size_t) v*2 ] > 0.76f )
                reduced.subMeshes[ 0 ].m_uvSets[ 0 ][ (size_t) v*2 ] -= 0.75f;
        TSelector::Measure( source, sets, reduced, sets, 0.03f, measures );
        ASSERT_TRUE( measures.hasOverlaps && measures.crossedPart > 0.2f && measures.crossedPart < 0.32f );

        const CAssetMesh repeated = MakeWaves( 16, 0.0f, true, 3.0f );
        TSelector::Measure( source, sets, repeated, sets, 0.03f, measures );
        ASSERT_TRUE( measures.isTiling && 1.0f == measures.cover );

        CAssetMesh part = MakeWaves( 16, 0.0f, true, 0.5f );
        TSelector::Measure( source, sets, part, sets, 0.03f, measures );
        ASSERT_TRUE( Near( 0.25f, measures.cover, 0.01f ) );

        const CAssetMesh level = MakeWaves( 48, 0.0f, false, 1.0f ), waves = MakeWaves( 48, 0.02f, true, 1.0f );
        TSelector::Measure( waves, sets, level, sets, 0.03f, measures );
        ASSERT_TRUE( measures.normalPart < 0.3f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "TransferSurface: with the method left open an article for each method takes it" )
    GUCEF_TESTFW_SKIP_BELOW_CPP( 201402L, "it needs imgpluginFreeImage, which is built with C++14 or later" );
    try
    {
        MakeWorkFolder( "transferauto" );
        CAssetScene materials;
        ASSERT_TRUE( AddMaterials( materials, "work/transferauto" ) );

        // a floor of 20 by 20 metres whose texture repeats
        CAssetScene floor( materials );
        floor.m_meshes.push_back( MakeWaves( 4, 0.0f, true, 10.0f ) );
        CAssetNode& node = floor.m_nodes[ floor.AddNode( "Floor" ) ];
        node.mesh = 0;
        node.transform.scale = TVector3( 20.0f, 20.0f, 20.0f );
        ASSERT_TRUE( TakesMethod( floor, "floor", "leave", "400 square metres" ) );
        ASSERT_TRUE( 2 == floor.m_materials.size() && 10.0f == floor.m_meshes[ 0 ].subMeshes[ 0 ].m_uvSets[ 0 ][ 8 ] );

        // a ball that keeps most of its triangles
        CAssetScene ball( materials );
        CAssetMesh fine;
        fine.name = "Ball";
        AddBall( fine, 64, 32 );
        ball.m_meshes.push_back( fine );
        ball.m_nodes[ ball.AddNode( "Ball" ) ].mesh = 0;
        ball.m_settings.AddChild( "TransferSurface", GUCEF_DATATYPE_OBJECT );
        CAssetScene less( ball );
        CConversionReport report;
        CMeshSimplifySettings simplify;
        simplify.m_ratio = 0.6f;
        ASSERT_TRUE( 1 == CSimplifyMeshesPostProcessor::SimplifyScene( ball, simplify, report ) );
        ASSERT_TRUE( TakesMethod( ball, "ball", "keep", "still good" ) );
        ASSERT_TRUE( 0 == ball.m_meshes[ 0 ].subMeshes[ 0 ].m_materialIndex && ball.m_materials[ 0 ].m_name == "material0" && ball.m_surfaceTransferSource.IsEmpty() );

        // the same with a tenth of them
        simplify.m_ratio = 0.1f;
        ASSERT_TRUE( 1 == CSimplifyMeshesPostProcessor::SimplifyScene( less, simplify, report ) );
        ASSERT_TRUE( TakesMethod( less, "less", "newLayout", "the vertices moved" ) );

        // waves of which the normals are gone
        CAssetScene waves( materials );
        waves.m_meshes.push_back( MakeWaves( 32, 0.0f, false, 1.0f ) );
        waves.m_nodes[ waves.AddNode( "Waves" ) ].mesh = 0;
        ASSERT_TRUE( waves.m_surfaceTransferSource.AddMesh( 0, MakeWaves( 48, 0.02f, true, 1.0f ) ) );
        const CAssetSubMesh::TFloatVector uvs( waves.m_meshes[ 0 ].subMeshes[ 0 ].m_uvSets[ 0 ] );
        ASSERT_TRUE( TakesMethod( waves, "waves", "rebake", "the normals fit on" ) );
        ASSERT_TRUE( uvs == waves.m_meshes[ 0 ].subMeshes[ 0 ].m_uvSets[ 0 ] && 1 == waves.m_materials.size() && waves.m_materials[ 0 ].m_normalTexture.IsUsed() );

        // two plates with a material each
        CAssetScene plates( materials );
        CAssetMesh pair;
        pair.name = "Plates";
        for ( UInt32 p=0; p<2; ++p )
        {
            pair.subMeshes.push_back( MakeSquare( 0.5f * (Float32) p, true, 0.0f, 1.0f ) );
            pair.subMeshes.back().m_materialIndex = (Int32) p;
        }
        plates.m_meshes.push_back( pair );
        plates.m_nodes[ plates.AddNode( "Plates" ) ].mesh = 0;
        ASSERT_TRUE( TakesMethod( plates, "plates", "pack", "2 materials" ) );
        ASSERT_TRUE( 1 == plates.m_materials.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
