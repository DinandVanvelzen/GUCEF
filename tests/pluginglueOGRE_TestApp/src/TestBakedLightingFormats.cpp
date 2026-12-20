/*
 *  pluginglueOGRE_TestApp: Tests of the baked lighting files, the light probe sampler and the reflection probe selector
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_MATH_PACKINGFUNCTIONS_H
#include "gucefMATH_PackingFunctions.h"
#define GUCEF_MATH_PACKINGFUNCTIONS_H
#endif /* GUCEF_MATH_PACKINGFUNCTIONS_H ? */

#ifndef GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H
#include "gucefMATERIAL_CBakedLightingDefinition.h"
#define GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H
#endif /* GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H ? */

#ifndef GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H
#include "gucefMATERIAL_CBakedLightingData.h"
#define GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H
#endif /* GUCEF_MATERIAL_CBAKEDLIGHTINGDATA_H ? */

#ifndef GUCEF_MATERIAL_CLIGHTPROBESAMPLER_H
#include "gucefMATERIAL_CLightProbeSampler.h"
#define GUCEF_MATERIAL_CLIGHTPROBESAMPLER_H
#endif /* GUCEF_MATERIAL_CLIGHTPROBESAMPLER_H ? */

#ifndef GUCEF_MATERIAL_CREFLECTIONPROBESELECTOR_H
#include "gucefMATERIAL_CReflectionProbeSelector.h"
#define GUCEF_MATERIAL_CREFLECTIONPROBESELECTOR_H
#endif /* GUCEF_MATERIAL_CREFLECTIONPROBESELECTOR_H ? */

#include "TestSupport.h"
#include "TestBakedLightingFormats.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef MATERIAL::CBakedLightingDefinition TDefinition;
typedef MATERIAL::CBakedLightingData TData;
typedef MATERIAL::CLightProbeSampler TSampler;
typedef MATERIAL::CReflectionProbeSelector TSelector;

bool
Near( Float64 a, Float64 b, Float64 tolerance = 1e-5 )
{
    return fabs( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

bool
LoadJsonCodec( void )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    CORE::CDStoreCodecRegistry& registry = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry();
    if ( registry.TryLookup( "json", codec, false ) && !codec.IsNULL() )
        return true;
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true ) )
        pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "test", true );
    return registry.TryLookup( "json", codec, false ) && !codec.IsNULL();
}

/*-------------------------------------------------------------------------*/

/** A definition with every member set to something other than its default */
TDefinition
MakeDefinition( void )
{GUCEF_TRACE;

    TDefinition d;
    d.source = "unreal";
    d.sourceAxes = "unreal";
    const Float32 basis[ 9 ] = { 0.0f, 1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  -1.0f, 0.0f, 0.0f };
    for ( UInt32 i=0; i<9; ++i )
        d.sourceBasis[ i ] = basis[ i ];
    d.probesFile = "Levels/Hall.gupprobes";
    d.reflectionIntensity = 0.75f;
    d.directionalSpecular = 0.5f;

    TDefinition::CPage hq;
    hq.encoding = TDefinition::LIGHTMAPENCODING_UNREAL_HQ;
    hq.texture = "Levels/Hall_Lightmap0.png";
    hq.skyOcclusion = "Levels/Hall_SkyOcclusion0.png";
    hq.aoMask = "Levels/Hall_AoMask0.png";
    hq.width = 512;
    hq.height = 1024;
    d.pages.push_back( hq );
    TDefinition::CPage shadow;
    shadow.encoding = TDefinition::LIGHTMAPENCODING_SHADOW_DISTANCE_FIELD;
    shadow.texture = "Levels/Hall_Shadow0.png";
    shadow.width = 256;
    shadow.height = 256;
    d.pages.push_back( shadow );
    TDefinition::CPage directional;
    directional.encoding = TDefinition::LIGHTMAPENCODING_LINEAR_DIRECTIONAL;
    directional.texture = "Levels/Hall_Light1.dds";
    directional.direction = "Levels/Hall_Dir1.png";
    directional.directionScale = 2.0f;
    directional.width = 128;
    directional.height = 64;
    d.pages.push_back( directional );

    TDefinition::CBinding node;
    node.node = "Wall_3";
    node.lod = 1;
    node.uvSet = 2;
    node.page = 0;
    for ( UInt32 i=0; i<4; ++i )
    {
        node.scaleBias[ i ] = 0.25f * ( i + 1 );
        node.shadowScaleBias[ i ] = 0.125f * ( i + 1 );
        node.invPenumbra[ i ] = 2.0f + i;
        for ( UInt32 j=0; j<4; ++j )
        {
            node.coefficientScale[ i ][ j ] = 1.0f + 0.5f * i + 0.125f * j;
            node.coefficientAdd[ i ][ j ] = -0.25f * i + 0.0625f * j;
        }
    }
    node.shadowPage = 1;
    node.channelLights[ 0 ] = "Lamp";
    node.channelLights[ 2 ] = "Sun";
    d.bindings.push_back( node );
    TDefinition::CBinding batch;
    batch.batch = "Rocks";
    batch.page = 2;
    batch.instanceBiasesOffset = 4096;
    batch.instanceBiasesLength = 64;
    d.bindings.push_back( batch );
    TDefinition::CBinding probesOnly;
    probesOnly.node = "Statue";
    probesOnly.usesProbes = true;
    d.bindings.push_back( probesOnly );

    TDefinition::CReflectionProbe box;
    box.node = "Probe_Box";
    box.shape = TDefinition::REFLECTIONSHAPE_BOX;
    box.box[ 0 ] = 4.0f; box.box[ 1 ] = 3.0f; box.box[ 2 ] = 5.0f;
    box.offset[ 0 ] = 0.5f; box.offset[ 1 ] = -0.25f; box.offset[ 2 ] = 1.0f;
    box.blend = 0.5f;
    box.boxProjection = true;
    box.captureOffset[ 1 ] = 0.75f;
    box.intensity = 1.5f;
    box.averageBrightness = 0.3f;
    box.priority = 3;
    box.cube = "Levels/Hall_Probe0.dds";
    box.mips = TDefinition::MIPCONVENTION_UNITY;
    d.reflectionProbes.push_back( box );
    TDefinition::CReflectionProbe sphere;
    sphere.node = "Probe_Sphere";
    sphere.radius = 8.0f;
    sphere.cube = "Levels/Hall_Probe1.dds";
    sphere.mips = TDefinition::MIPCONVENTION_UNREAL;
    d.reflectionProbes.push_back( sphere );

    TDefinition::CProbeField field;
    field.kind = TDefinition::PROBEFIELDKIND_BRICKS;
    field.offset = 8;
    field.length = 1000;
    d.probeFields.push_back( field );

    TDefinition::CLight lamp;
    lamp.node = "Lamp";
    lamp.bakeMode = TDefinition::BAKEMODE_MIXED;
    lamp.shadowChannel = 0;
    d.lights.push_back( lamp );
    TDefinition::CLight fill;
    fill.node = "Fill";
    fill.bakeMode = TDefinition::BAKEMODE_BAKED;
    d.lights.push_back( fill );
    return d;
}

/*-------------------------------------------------------------------------*/

bool
SameFloats( const Float32* a, const Float32* b, UInt32 count )
{
    for ( UInt32 i=0; i<count; ++i )
        if ( a[ i ] != b[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
Same( const TDefinition& a, const TDefinition& b )
{GUCEF_TRACE;

    if ( a.source != b.source || a.sourceAxes != b.sourceAxes || !SameFloats( a.sourceBasis, b.sourceBasis, 9 ) || a.probesFile != b.probesFile ||
         a.reflectionIntensity != b.reflectionIntensity || a.directionalSpecular != b.directionalSpecular || a.pages.size() != b.pages.size() || a.bindings.size() != b.bindings.size() ||
         a.reflectionProbes.size() != b.reflectionProbes.size() || a.probeFields.size() != b.probeFields.size() || a.lights.size() != b.lights.size() )
        return false;
    for ( size_t i=0; i<a.pages.size(); ++i )
    {
        const TDefinition::CPage& x = a.pages[ i ];
        const TDefinition::CPage& y = b.pages[ i ];
        if ( x.encoding != y.encoding || x.texture != y.texture || x.direction != y.direction || x.directionScale != y.directionScale || x.skyOcclusion != y.skyOcclusion ||
             x.aoMask != y.aoMask || x.width != y.width || x.height != y.height )
            return false;
    }
    for ( size_t i=0; i<a.bindings.size(); ++i )
    {
        const TDefinition::CBinding& x = a.bindings[ i ];
        const TDefinition::CBinding& y = b.bindings[ i ];
        if ( x.node != y.node || x.batch != y.batch || x.lod != y.lod || x.uvSet != y.uvSet || x.page != y.page ||
             !SameFloats( x.scaleBias, y.scaleBias, 4 ) || !SameFloats( &x.coefficientScale[ 0 ][ 0 ], &y.coefficientScale[ 0 ][ 0 ], 16 ) ||
             !SameFloats( &x.coefficientAdd[ 0 ][ 0 ], &y.coefficientAdd[ 0 ][ 0 ], 16 ) || x.shadowPage != y.shadowPage ||
             x.instanceBiasesOffset != y.instanceBiasesOffset || x.instanceBiasesLength != y.instanceBiasesLength || x.usesProbes != y.usesProbes )
            return false;
        if ( x.shadowPage >= 0 )
        {
            if ( !SameFloats( x.shadowScaleBias, y.shadowScaleBias, 4 ) || !SameFloats( x.invPenumbra, y.invPenumbra, 4 ) )
                return false;
            for ( UInt32 c=0; c<4; ++c )
                if ( x.channelLights[ c ] != y.channelLights[ c ] )
                    return false;
        }
    }
    for ( size_t i=0; i<a.reflectionProbes.size(); ++i )
    {
        const TDefinition::CReflectionProbe& x = a.reflectionProbes[ i ];
        const TDefinition::CReflectionProbe& y = b.reflectionProbes[ i ];
        if ( x.node != y.node || x.shape != y.shape || x.radius != y.radius || !SameFloats( x.box, y.box, 3 ) || !SameFloats( x.offset, y.offset, 3 ) ||
             x.blend != y.blend || x.boxProjection != y.boxProjection || !SameFloats( x.captureOffset, y.captureOffset, 3 ) ||
             x.intensity != y.intensity || x.averageBrightness != y.averageBrightness || x.priority != y.priority || x.cube != y.cube || x.mips != y.mips )
            return false;
    }
    for ( size_t i=0; i<a.probeFields.size(); ++i )
        if ( a.probeFields[ i ].kind != b.probeFields[ i ].kind || a.probeFields[ i ].offset != b.probeFields[ i ].offset ||
             a.probeFields[ i ].length != b.probeFields[ i ].length )
            return false;
    for ( size_t i=0; i<a.lights.size(); ++i )
        if ( a.lights[ i ].node != b.lights[ i ].node || a.lights[ i ].bakeMode != b.lights[ i ].bakeMode ||
             a.lights[ i ].shadowChannel != b.lights[ i ].shadowChannel )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** 27 coefficients with only the band 0 coefficient of every channel set to 'value' */
void
SetConstant( Float32* sh, Float32 value )
{
    for ( UInt32 i=0; i<27; ++i )
        sh[ i ] = 0 == i % 9 ? value : 0.0f;
}

/*-------------------------------------------------------------------------*/

/**
 *  A unit tetrahedron P0 (0,0,0), P1 (1,0,0), P2 (0,1,0), P3 (0,0,1) whose probe i has the band 0 coefficient i + 1, as
 *  an inner cell and an outer cell over the face P1 P2 P3 with the hull rays along (1,1,1) / sqrt 3
 */
TData::CProbeField
MakeTetrahedra( void )
{GUCEF_TRACE;

    TData::CProbeField f;
    f.kind = TData::BLOCKKIND_TETRAHEDRA;
    f.shEncoding = TData::SHENCODING_RADIANCE;
    const Float32 positions[ 12 ] = { 0,0,0,  1,0,0,  0,1,0,  0,0,1 };
    f.positions.assign( positions, positions + 12 );
    f.sh.resize( 4 * 27 );
    for ( UInt32 p=0; p<4; ++p )
        SetConstant( &f.sh[ p * 27 ], (Float32) ( p + 1 ) );
    const Int32 cells[ 16 ] = { 0, 1, 2, 3,   1, -1, -1, -1,
                                1, 2, 3, -1,  -1, -1, -1, 0 };
    f.cells.assign( cells, cells + 16 );
    const Float32 r = 1.0f / sqrtf( 3.0f );
    const Float32 rays[ 12 ] = { -r, -r, -r,  r, r, r,  r, r, r,  r, r, r };
    f.hullRays.assign( rays, rays + 12 );
    return f;
}

/*-------------------------------------------------------------------------*/

/** An unsigned 11 bit float of exponent 'e' (bias 15) and mantissa 'm' (6 bits) */
UInt32
UFloat11( UInt32 e, UInt32 m )
{
    return ( e << 6 ) | m;
}

/*-------------------------------------------------------------------------*/

/** The ambient value of atlas texel (x, y, z) of the brick test: 1 + ( x + 4 y + 16 z ) / 64, exact in 11 bit floats */
Float32
BrickAmbient( UInt32 x, UInt32 y, UInt32 z )
{
    return 1.0f + (Float32) ( x + 4 * y + 16 * z ) / 64.0f;
}

/*-------------------------------------------------------------------------*/

/**
 *  A volumetric lightmap of one brick of 4 (5 texels padded) over the bounds 0 ... 4: indirection (0,0,0,1), the red
 *  ambient of texel (x,y,z) BrickAmbient( x, y, z ) for x, y, z below 4, green and blue 1; the first red coefficient
 *  byte 255 at texel (1,1,1), every other coefficient byte 0x80
 */
TData::CProbeField
MakeBricks( void )
{GUCEF_TRACE;

    TData::CProbeField f;
    f.kind = TData::BLOCKKIND_BRICKS;
    f.shEncoding = TData::SHENCODING_UNREAL;
    for ( UInt32 a=0; a<3; ++a )
    {
        f.indirectionDims[ a ] = 1;
        f.brickDataDims[ a ] = 5;
        f.boundsMin[ a ] = 0.0f;
        f.boundsMax[ a ] = 4.0f;
    }
    f.brickSize = 4;
    const UInt8 indirection[ 4 ] = { 0, 0, 0, 1 };
    f.layers[ TData::VOLUMELAYER_INDIRECTION ].CopyFrom( 4, indirection );
    const UInt32 texels = 125;
    CORE::CDynamicBuffer& ambient = f.layers[ TData::VOLUMELAYER_AMBIENT ];
    ambient.SetDataSize( texels * 4 );
    for ( UInt32 z=0; z<5; ++z )
        for ( UInt32 y=0; y<5; ++y )
            for ( UInt32 x=0; x<5; ++x )
            {
                const UInt32 k = x < 4 && y < 4 && z < 4 ? x + 4 * y + 16 * z : 0;
                const UInt32 word = UFloat11( 15, k ) | ( UFloat11( 15, 0 ) << 11 ) | ( ( 15u << 5 ) << 22 );
                UInt8* bytes = static_cast< UInt8* >( ambient.GetBufferPtr() ) + ( x + 5 * ( y + 5 * z ) ) * 4;
                bytes[ 0 ] = (UInt8) ( word & 0xFF );
                bytes[ 1 ] = (UInt8) ( ( word >> 8 ) & 0xFF );
                bytes[ 2 ] = (UInt8) ( ( word >> 16 ) & 0xFF );
                bytes[ 3 ] = (UInt8) ( ( word >> 24 ) & 0xFF );
            }
    for ( UInt32 l=TData::VOLUMELAYER_SH0_RED; l<=TData::VOLUMELAYER_SH1_BLUE; ++l )
    {
        f.layers[ l ].SetDataSize( texels * 4 );
        memset( f.layers[ l ].GetBufferPtr(), 0x80, texels * 4 );
    }
    static_cast< UInt8* >( f.layers[ TData::VOLUMELAYER_SH0_RED ].GetBufferPtr() )[ ( 1 + 5 * ( 1 + 5 * 1 ) ) * 4 ] = 255;
    return f;
}

/*-------------------------------------------------------------------------*/

TData
MakeData( void )
{GUCEF_TRACE;

    TData data;
    data.fields.push_back( MakeTetrahedra() );

    TData::CProbeField samples;
    samples.kind = TData::BLOCKKIND_SAMPLES;
    samples.shEncoding = TData::SHENCODING_UNREAL;
    const Float32 positions[ 6 ] = { 0,0,0,  2,0,0 };
    samples.positions.assign( positions, positions + 6 );
    samples.sh.resize( 54 );
    SetConstant( &samples.sh[ 0 ], 1.0f );
    SetConstant( &samples.sh[ 27 ], 3.0f );
    samples.radii.push_back( 3.0f );
    samples.radii.push_back( 3.0f );
    data.fields.push_back( samples );

    TData::CProbeField grid;
    grid.kind = TData::BLOCKKIND_GRID;
    for ( UInt32 a=0; a<3; ++a )
    {
        grid.gridDims[ a ] = 2;
        grid.boundsMin[ a ] = -1.0f;
        grid.boundsMax[ a ] = 1.0f;
    }
    grid.sh.resize( 8 * 27 );
    for ( UInt32 p=0; p<8; ++p )
        SetConstant( &grid.sh[ p * 27 ], (Float32) p );
    data.fields.push_back( grid );

    data.fields.push_back( MakeBricks() );

    TData::TFloatVector biases;
    for ( UInt32 i=0; i<12; ++i )
        biases.push_back( 0.125f * i );
    data.instanceBiases.push_back( biases );
    return data;
}

/*-------------------------------------------------------------------------*/

bool
SameField( const TData::CProbeField& a, const TData::CProbeField& b )
{GUCEF_TRACE;

    if ( a.kind != b.kind || a.shEncoding != b.shEncoding || !SameFloats( a.basis, b.basis, 9 ) || a.positions != b.positions || a.sh != b.sh ||
         a.cells != b.cells || a.hullRays != b.hullRays || a.radii != b.radii || a.brickSize != b.brickSize ||
         !SameFloats( a.boundsMin, b.boundsMin, 3 ) || !SameFloats( a.boundsMax, b.boundsMax, 3 ) )
        return false;
    for ( UInt32 i=0; i<3; ++i )
        if ( a.gridDims[ i ] != b.gridDims[ i ] || a.indirectionDims[ i ] != b.indirectionDims[ i ] || a.brickDataDims[ i ] != b.brickDataDims[ i ] )
            return false;
    for ( UInt32 l=0; l<TData::VOLUMELAYER_COUNT; ++l )
        if ( a.layers[ l ].GetDataSize() != b.layers[ l ].GetDataSize() ||
             ( a.layers[ l ].GetDataSize() > 0 && 0 != memcmp( a.layers[ l ].GetConstBufferPtr(), b.layers[ l ].GetConstBufferPtr(), a.layers[ l ].GetDataSize() ) ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
SaveToBuffer( const TData& data, CORE::CDynamicBuffer& buffer )
{GUCEF_TRACE;

    CORE::CDynamicBufferAccess access( buffer );
    CORE::CString problem;
    return data.Save( access, problem );
}

/*-------------------------------------------------------------------------*/

bool
LoadFromBytes( const void* bytes, UInt32 size, TData& data, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    if ( size > 0 )
        buffer.CopyFrom( size, bytes );
    CORE::CDynamicBufferAccess access( buffer );
    return data.Load( access, problem );
}

/*-------------------------------------------------------------------------*/

void
TestDefinition( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Baked lighting definition: pages, bindings of a node and a batch, probes, a field and lights survive serialisation and cloning" )
        try
        {
            const TDefinition source = MakeDefinition();
            CORE::CString problem;
            ASSERT_TRUE( source.Validate( problem ) );
            CORE::CDataNode document( "gupbake", GUCEF_DATATYPE_OBJECT );
            const CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( source.Serialize( document, settings ) );
            TDefinition back;
            ASSERT_TRUE( back.Deserialize( document, settings ) );
            ASSERT_TRUE( Same( source, back ) );
            // the coefficients of a page without them are not written
            const CORE::CDataNode* bindings = document.FindChild( "bindings" );
            ASSERT_TRUE( GUCEF_NULL != bindings && GUCEF_NULL != bindings->GetFirstChild() );
            ASSERT_TRUE( GUCEF_NULL != bindings->GetFirstChild()->FindChild( "coefficients" ) );
            ASSERT_TRUE( GUCEF_NULL == bindings->GetFirstChild()->GetNext()->FindChild( "coefficients" ) );

            CORE::CICloneable* clone = source.Clone();
            ASSERT_TRUE( GUCEF_NULL != clone );
            const bool isSame = Same( source, *static_cast< TDefinition* >( clone ) );
            GUCEF_DELETE clone;
            ASSERT_TRUE( isSame );
            ASSERT_TRUE( GUCEF_NULL != source.FindLight( "Lamp" ) && TDefinition::BAKEMODE_MIXED == source.FindLight( "Lamp" )->bakeMode );
            ASSERT_TRUE( GUCEF_NULL == source.FindLight( "Nothing" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Baked lighting definition: another format, a later version, an unknown encoding and invalid entries are refused" )
        try
        {
            const CORE::CDataNodeSerializableSettings settings;
            CORE::CDataNode document( "gupbake", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( MakeDefinition().Serialize( document, settings ) );
            TDefinition back;

            CORE::CDataNode other( document );
            other.SetAttribute( "format", "gupfoliage" );
            ASSERT_FALSE( back.Deserialize( other, settings ) );
            CORE::CDataNode later( document );
            later.SetAttribute( "version", TDefinition::FormatVersion + 1 );
            ASSERT_FALSE( back.Deserialize( later, settings ) );
            CORE::CDataNode encoding( document );
            encoding.FindChild( "pages" )->GetFirstChild()->SetAttribute( "encoding", "unreal_xq" );
            ASSERT_FALSE( back.Deserialize( encoding, settings ) );

            CORE::CString problem;
            TDefinition both = MakeDefinition();
            both.bindings[ 0 ].batch = "Rocks";
            ASSERT_FALSE( both.Validate( problem ) );
            TDefinition page = MakeDefinition();
            page.bindings[ 1 ].page = 3;
            ASSERT_FALSE( page.Validate( problem ) );
            TDefinition skewed = MakeDefinition();
            skewed.sourceBasis[ 0 ] = 2.0f;
            ASSERT_FALSE( skewed.Validate( problem ) );
            TDefinition channel = MakeDefinition();
            channel.lights[ 0 ].shadowChannel = 4;
            ASSERT_FALSE( channel.Validate( problem ) );
            TDefinition probe = MakeDefinition();
            probe.reflectionProbes[ 1 ].radius = 0.0f;
            ASSERT_FALSE( probe.Validate( problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Baked lighting definition: the codec is the last extension; .gupbake.json, .gupbake.dnc and .gupbake files of the VFS load" )
        try
        {
            ASSERT_TRUE( CORE::CString( "json" ) == TDefinition::GetCodecOfFileName( "a/hall.gupbake" ) );
            ASSERT_TRUE( CORE::CString( "json" ) == TDefinition::GetCodecOfFileName( "a/hall.gupbake.json" ) );
            ASSERT_TRUE( CORE::CString( "dnc" ) == TDefinition::GetCodecOfFileName( "a/hall.gupbake.dnc" ) );
            ASSERT_TRUE( CORE::CString( "xml" ) == TDefinition::GetCodecOfFileName( "a/hall.gupbake.xml" ) );

            ASSERT_TRUE( LoadJsonCodec() );
            const CORE::CString dir = MakeCleanTestDir( "bake_vfs" );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( vfs.AddRoot( dir, "ogre_test_bake", true, false, "/bake" ) );

            const TDefinition source = MakeDefinition();
            CORE::CString problem;
            const char* const names[ 3 ] = { "/bake/hall.gupbake.json", "/bake/hall.gupbake.dnc", "/bake/hall.gupbake" };
            for ( UInt32 n=0; n<3; ++n )
            {
                ASSERT_TRUE( TDefinition::Save( names[ n ], source, problem ) );
                TDefinition loaded;
                ASSERT_TRUE( TDefinition::Load( names[ n ], loaded, problem ) );
                ASSERT_TRUE( Same( source, loaded ) );
            }
            // the binary data node file is no JSON
            CORE::CDataNode asJson;
            ASSERT_FALSE( vfs.LoadFile( asJson, "/bake/hall.gupbake.dnc", "json" ) );

            ASSERT_TRUE( WriteTestFile( dir + "/broken.gupbake.json", "this is not json" ) );
            TDefinition loaded;
            ASSERT_FALSE( TDefinition::Load( "/bake/broken.gupbake.json", loaded, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            ASSERT_FALSE( TDefinition::Load( "/bake/missing.gupbake.json", loaded, problem ) );
            vfs.UnmountArchiveByName( "ogre_test_bake" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestData( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Probes file: tetrahedra, samples, a grid, bricks and instance biases are saved with the header GUPP, located and loaded again" )
        try
        {
            const TData source = MakeData();
            CORE::CDynamicBuffer buffer;
            ASSERT_TRUE( SaveToBuffer( source, buffer ) );
            ASSERT_TRUE( 0 == memcmp( buffer.GetConstBufferPtr(), "GUPP", 4 ) );

            TData::TBlockLocationVector fieldBlocks;
            TData::TBlockLocationVector biasBlocks;
            source.GetBlockLocations( fieldBlocks, biasBlocks );
            ASSERT_TRUE( 4 == fieldBlocks.size() && 1 == biasBlocks.size() );
            ASSERT_TRUE( 8 == fieldBlocks[ 0 ].offset );
            ASSERT_TRUE( biasBlocks[ 0 ].offset + biasBlocks[ 0 ].length == buffer.GetDataSize() );
            for ( UInt32 f=1; f<4; ++f )
                ASSERT_TRUE( fieldBlocks[ f ].offset == fieldBlocks[ f - 1 ].offset + fieldBlocks[ f - 1 ].length );

            TData back;
            CORE::CString problem;
            ASSERT_TRUE( LoadFromBytes( buffer.GetConstBufferPtr(), buffer.GetDataSize(), back, problem ) );
            ASSERT_TRUE( 4 == back.fields.size() && 1 == back.instanceBiases.size() );
            for ( UInt32 f=0; f<4; ++f )
            {
                ASSERT_TRUE( SameField( source.fields[ f ], back.fields[ f ] ) );
                ASSERT_TRUE( (Int32) f == back.FindFieldAt( fieldBlocks[ f ].offset ) );
            }
            ASSERT_TRUE( source.instanceBiases[ 0 ] == back.instanceBiases[ 0 ] );
            ASSERT_TRUE( 0 == back.FindInstanceBiasesAt( biasBlocks[ 0 ].offset ) );
            ASSERT_TRUE( -1 == back.FindFieldAt( biasBlocks[ 0 ].offset ) );

            // the same content gives the same bytes
            CORE::CDynamicBuffer again;
            ASSERT_TRUE( SaveToBuffer( back, again ) );
            ASSERT_TRUE( again.GetDataSize() == buffer.GetDataSize() && 0 == memcmp( again.GetConstBufferPtr(), buffer.GetConstBufferPtr(), buffer.GetDataSize() ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Probes file: a cut stream, another magic or version, an oversized count and an invalid field are refused with a text" )
        try
        {
            const TData source = MakeData();
            CORE::CDynamicBuffer buffer;
            ASSERT_TRUE( SaveToBuffer( source, buffer ) );
            const UInt8* bytes = static_cast< const UInt8* >( buffer.GetConstBufferPtr() );
            TData back;
            CORE::CString problem;

            ASSERT_FALSE( LoadFromBytes( bytes, buffer.GetDataSize() - 3, back, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            ASSERT_FALSE( LoadFromBytes( bytes, 4, back, problem ) );

            CORE::CDynamicBuffer magic( buffer );
            static_cast< UInt8* >( magic.GetBufferPtr() )[ 3 ] = 'X';
            ASSERT_FALSE( LoadFromBytes( magic.GetConstBufferPtr(), magic.GetDataSize(), back, problem ) );

            CORE::CDynamicBuffer version( buffer );
            static_cast< UInt8* >( version.GetBufferPtr() )[ 4 ] = 2;
            ASSERT_FALSE( LoadFromBytes( version.GetConstBufferPtr(), version.GetDataSize(), back, problem ) );

            // the probe count of the tetrahedra (after kind, length, encoding and basis) far above what the block holds
            CORE::CDynamicBuffer count( buffer );
            UInt8* countBytes = static_cast< UInt8* >( count.GetBufferPtr() ) + 8 + 8 + 4 + 36;
            countBytes[ 3 ] = 0x40;
            ASSERT_FALSE( LoadFromBytes( count.GetConstBufferPtr(), count.GetDataSize(), back, problem ) );

            TData invalid = MakeData();
            invalid.fields[ 0 ].cells[ 0 ] = 9;
            CORE::CDynamicBuffer unused;
            ASSERT_FALSE( SaveToBuffer( invalid, unused ) );
            TData layer = MakeData();
            layer.fields[ 3 ].layers[ TData::VOLUMELAYER_SH1_BLUE ].SetDataSize( 10 );
            ASSERT_FALSE( SaveToBuffer( layer, unused ) );

            // an empty file of the right header holds nothing
            const UInt8 header[ 8 ] = { 'G', 'U', 'P', 'P', 1, 0, 0, 0 };
            ASSERT_TRUE( LoadFromBytes( header, 8, back, problem ) );
            ASSERT_TRUE( back.fields.empty() && back.instanceBiases.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Probes file: SaveFile and LoadFile write and read a .gupprobes file of the VFS" )
        try
        {
            const CORE::CString dir = MakeCleanTestDir( "probes_vfs" );
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( vfs.AddRoot( dir, "ogre_test_probes", true, false, "/probes" ) );
            const TData source = MakeData();
            CORE::CString problem;
            ASSERT_TRUE( source.SaveFile( "/probes/hall.gupprobes", problem ) );
            TData back;
            ASSERT_TRUE( back.LoadFile( "/probes/hall.gupprobes", problem ) );
            ASSERT_TRUE( 4 == back.fields.size() && SameField( source.fields[ 3 ], back.fields[ 3 ] ) );
            ASSERT_FALSE( back.LoadFile( "/probes/missing.gupprobes", problem ) );
            vfs.UnmountArchiveByName( "ogre_test_probes" );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestSampler( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Light probe sampler: coefficient encodings of Unity and Unreal and the source basis give the radiance of the scene frame" )
        try
        {
            const Float32 identity[ 9 ] = { 1,0,0, 0,1,0, 0,0,1 };
            Float32 sh[ 27 ];
            SetConstant( sh, 0.5f );
            // Unity: the polynomial c0 + c3 x gives E / pi directly
            sh[ 3 ] = 0.25f;
            MATH::CSphericalHarmonicsL2 radiance;
            TSampler::ToSceneRadiance( TData::SHENCODING_IRRADIANCE_POLYNOMIAL, sh, identity, radiance );
            Float32 rgb[ 3 ];
            radiance.EvaluateIrradiance( 1.0f, 0.0f, 0.0f, rgb );
            ASSERT_TRUE( Near( rgb[ 0 ], 0.75 ) && Near( rgb[ 1 ], 0.5 ) );
            radiance.EvaluateIrradiance( 0.0f, 1.0f, 0.0f, rgb );
            ASSERT_TRUE( Near( rgb[ 0 ], 0.5 ) );
            // the same polynomial in a source frame whose x is the z of the scene
            const Float32 xToZ[ 9 ] = { 0,0,1,  0,1,0,  -1,0,0 };
            TSampler::ToSceneRadiance( TData::SHENCODING_IRRADIANCE_POLYNOMIAL, sh, xToZ, radiance );
            radiance.EvaluateIrradiance( 0.0f, 0.0f, -1.0f, rgb );
            ASSERT_TRUE( Near( rgb[ 0 ], 0.75 ) );
            // Unreal: the x function of SHBasisFunction3 is -0.488603 x
            Float32 unreal[ 27 ];
            SetConstant( unreal, 0.0f );
            unreal[ 3 ] = 1.0f;
            TSampler::ToSceneRadiance( TData::SHENCODING_UNREAL, unreal, identity, radiance );
            ASSERT_TRUE( Near( radiance.coefficients[ 3 ], -1.0 ) );
            radiance.EvaluateRadiance( 1.0f, 0.0f, 0.0f, rgb );
            ASSERT_TRUE( Near( rgb[ 0 ], -0.488603 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Light probe sampler: tetrahedra blend 4 probes by barycentric weights, the hull rays extend the outer face, far points take the nearest probe" )
        try
        {
            TSampler sampler;
            CORE::CString problem;
            ASSERT_TRUE( sampler.SetField( MakeTetrahedra(), problem ) );
            Int32 hint = -1;
            Int32 probes[ 4 ];
            Float32 weights[ 4 ];
            // inside: P0 0.4, P1 0.1, P2 0.2, P3 0.3
            const Float32 inside[ 3 ] = { 0.1f, 0.2f, 0.3f };
            ASSERT_TRUE( 4 == sampler.GetWeights( inside, hint, probes, weights ) );
            ASSERT_TRUE( 0 == hint );
            ASSERT_TRUE( 0 == probes[ 0 ] && Near( weights[ 0 ], 0.4 ) && Near( weights[ 1 ], 0.1 ) && Near( weights[ 2 ], 0.2 ) && Near( weights[ 3 ], 0.3 ) );
            MATH::CSphericalHarmonicsL2 radiance;
            ASSERT_TRUE( sampler.Sample( inside, radiance, hint ) );
            ASSERT_TRUE( Near( radiance.coefficients[ 0 ], 0.4 * 1 + 0.1 * 2 + 0.2 * 3 + 0.3 * 4 ) );
            ASSERT_TRUE( Near( radiance.coefficients[ 9 ], radiance.coefficients[ 0 ] ) && Near( radiance.coefficients[ 1 ], 0.0 ) );
            // a vertex gives its probe
            const Float32 vertex[ 3 ] = { 0.0f, 1.0f, 0.0f };
            ASSERT_TRUE( sampler.Sample( vertex, radiance, hint ) );
            ASSERT_TRUE( Near( radiance.coefficients[ 0 ], 3.0 ) );

            // outside the face P1 P2 P3: the triangle pushed along the rays to the plane x + y + z = 1.2 holds (0.6, 0.3, 0.3)
            // at the weights of (0.5333, 0.2333, 0.2333) in the original face; the walk starts in the inner cell
            hint = 0;
            const Float32 outside[ 3 ] = { 0.6f, 0.3f, 0.3f };
            ASSERT_TRUE( 3 == sampler.GetWeights( outside, hint, probes, weights ) );
            ASSERT_TRUE( 1 == hint );
            ASSERT_TRUE( 1 == probes[ 0 ] && 2 == probes[ 1 ] && 3 == probes[ 2 ] );
            ASSERT_TRUE( Near( weights[ 0 ], 1.6 / 3.0 ) && Near( weights[ 1 ], 0.7 / 3.0 ) && Near( weights[ 2 ], 0.7 / 3.0 ) );
            ASSERT_TRUE( sampler.Sample( outside, radiance, hint ) );
            ASSERT_TRUE( Near( radiance.coefficients[ 18 ], ( 1.6 * 2 + 0.7 * 3 + 0.7 * 4 ) / 3.0 ) );
            // the centroid direction far out keeps the face centroid
            const Float32 far[ 3 ] = { 5.0f, 5.0f, 5.0f };
            hint = -1;
            ASSERT_TRUE( 3 == sampler.GetWeights( far, hint, probes, weights ) );
            ASSERT_TRUE( Near( weights[ 0 ], 1.0 / 3.0 ) && Near( weights[ 1 ], 1.0 / 3.0 ) );

            // behind P0 no cell holds the point: the nearest probe
            const Float32 behind[ 3 ] = { -2.0f, -0.1f, -0.1f };
            ASSERT_TRUE( 1 == sampler.GetWeights( behind, hint, probes, weights ) );
            ASSERT_TRUE( 0 == probes[ 0 ] && Near( weights[ 0 ], 1.0 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Light probe sampler: samples weigh by inverse distance within their radius, a grid is trilinear" )
        try
        {
            const TData data = MakeData();
            TSampler samples;
            CORE::CString problem;
            ASSERT_TRUE( samples.SetField( data.fields[ 1 ], problem ) );
            MATH::CSphericalHarmonicsL2 radiance;
            // d 0.5 and 1.5: weights 2 and 2/3 of 8/3
            const Float32 between[ 3 ] = { 0.5f, 0.0f, 0.0f };
            ASSERT_TRUE( samples.Sample( between, radiance ) );
            ASSERT_TRUE( Near( radiance.coefficients[ 0 ], 0.75 * 1.0 + 0.25 * 3.0 ) );
            const Float32 onSample[ 3 ] = { 2.0f, 0.0f, 0.0f };
            ASSERT_TRUE( samples.Sample( onSample, radiance ) );
            ASSERT_TRUE( Near( radiance.coefficients[ 0 ], 3.0 ) );
            // outside every radius: the nearest
            const Float32 away[ 3 ] = { 10.0f, 0.0f, 0.0f };
            ASSERT_TRUE( samples.Sample( away, radiance ) );
            ASSERT_TRUE( Near( radiance.coefficients[ 0 ], 3.0 ) );
            Int32 hint = -1;
            Int32 probes[ 4 ];
            Float32 weights[ 4 ];
            ASSERT_TRUE( 2 == samples.GetWeights( between, hint, probes, weights ) );
            ASSERT_TRUE( 0 == probes[ 0 ] && Near( weights[ 0 ], 0.75 ) && 1 == probes[ 1 ] && Near( weights[ 1 ], 0.25 ) );

            TSampler grid;
            ASSERT_TRUE( grid.SetField( data.fields[ 2 ], problem ) );
            // probe p = x + 2 y + 4 z has the value p
            const Float32 centre[ 3 ] = { 0.0f, 0.0f, 0.0f };
            ASSERT_TRUE( grid.Sample( centre, radiance ) );
            ASSERT_TRUE( Near( radiance.coefficients[ 0 ], 3.5 ) );
            const Float32 corner[ 3 ] = { 1.0f, -1.0f, 1.0f };
            ASSERT_TRUE( grid.Sample( corner, radiance ) );
            ASSERT_TRUE( Near( radiance.coefficients[ 0 ], 5.0 ) );
            const Float32 clamped[ 3 ] = { 9.0f, 0.5f, -9.0f };
            ASSERT_TRUE( grid.Sample( clamped, radiance ) );
            ASSERT_TRUE( Near( radiance.coefficients[ 0 ], 1.0 + 2.0 * 0.75 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Light probe sampler: a volumetric lightmap of one brick gives the stored ambient at the texel centres and filters between them" )
        try
        {
            // the R11G11B10 decode of exact values
            Float32 rgb[ 3 ];
            MATH::UnpackR11G11B10Float< Float32 >( UFloat11( 15, 32 ) | ( UFloat11( 16, 0 ) << 11 ) | ( ( ( 14u << 5 ) | 16u ) << 22 ), rgb );
            ASSERT_TRUE( 1.5f == rgb[ 0 ] && 2.0f == rgb[ 1 ] && 0.75f == rgb[ 2 ] );

            TSampler sampler;
            CORE::CString problem;
            ASSERT_TRUE( sampler.SetField( MakeBricks(), problem ) );
            MATH::CSphericalHarmonicsL2 radiance;
            bool isExact = true;
            for ( UInt32 z=0; z<4; ++z )
                for ( UInt32 y=0; y<4; ++y )
                    for ( UInt32 x=0; x<4; ++x )
                    {
                        const Float32 position[ 3 ] = { (Float32) x, (Float32) y, (Float32) z };
                        ASSERT_TRUE( sampler.Sample( position, radiance ) );
                        isExact = isExact && Near( radiance.coefficients[ 0 ], BrickAmbient( x, y, z ) ) && Near( radiance.coefficients[ 9 ], 1.0 );
                    }
            ASSERT_TRUE( isExact );

            // texel (1,1,1): the first red coefficient byte 255 is the y function, ( 255 / 255 * 2 - 1 ) * ambient * 0.488603 / 0.282095, negated
            const Float32 texel[ 3 ] = { 1.0f, 1.0f, 1.0f };
            ASSERT_TRUE( sampler.Sample( texel, radiance ) );
            ASSERT_TRUE( Near( radiance.coefficients[ 1 ], -BrickAmbient( 1, 1, 1 ) * 0.488603 / 0.282095, 1e-4 ) );
            // the bytes 0x80 decode to ( 128 / 255 * 2 - 1 ) * ambient * denormalisation
            ASSERT_TRUE( Near( radiance.coefficients[ 2 ], ( 128.0 / 255.0 * 2.0 - 1.0 ) * BrickAmbient( 1, 1, 1 ) * 0.488603 / 0.282095, 1e-4 ) );

            // half way between texel (1,1,1) and (2,1,1)
            const Float32 between[ 3 ] = { 1.5f, 1.0f, 1.0f };
            ASSERT_TRUE( sampler.Sample( between, radiance ) );
            ASSERT_TRUE( Near( radiance.coefficients[ 0 ], 0.5 * ( BrickAmbient( 1, 1, 1 ) + BrickAmbient( 2, 1, 1 ) ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestSelector( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Reflection probe selector: Unity order by importance then influence, Unreal order by the smaller radius, weights front to back" )
        try
        {
            // Unity: two boxes over the origin, the second of higher importance
            TSelector unity;
            TSelector::CProbe low;
            low.isBox = true;
            low.halfExtents[ 0 ] = low.halfExtents[ 1 ] = low.halfExtents[ 2 ] = 4.0f;
            low.blend = 2.0f;
            low.priority = 1;
            TSelector::CProbe high( low );
            high.priority = 2;
            high.centre[ 0 ] = 3.0f;
            unity.AddProbe( low );
            unity.AddProbe( high );
            const Float32 origin[ 3 ] = { 0.0f, 0.0f, 0.0f };
            Int32 indices[ 2 ];
            Float32 weights[ 2 ];
            ASSERT_TRUE( 2 == unity.Select( origin, indices, weights ) );
            // the high probe: 1 deep inside its nearest face (x = -1), blend 2 -> 0.5; the low probe 4 deep -> 1
            ASSERT_TRUE( 1 == indices[ 0 ] && 0 == indices[ 1 ] );
            ASSERT_TRUE( Near( weights[ 0 ], 0.5 ) && Near( weights[ 1 ], 0.5 ) );
            // equal importance: the larger influence first
            TSelector equal;
            high.priority = 1;
            equal.AddProbe( high );
            equal.AddProbe( low );
            ASSERT_TRUE( 2 == equal.Select( origin, indices, weights ) );
            ASSERT_TRUE( 1 == indices[ 0 ] && Near( weights[ 0 ], 1.0 ) && Near( weights[ 1 ], 0.0 ) );
            // a rotated box: 90 degrees about y turns its long x extent onto z
            TSelector rotated;
            TSelector::CProbe longBox;
            longBox.isBox = true;
            longBox.halfExtents[ 0 ] = 10.0f; longBox.halfExtents[ 1 ] = 1.0f; longBox.halfExtents[ 2 ] = 1.0f;
            const Float32 yaw[ 9 ] = { 0,0,1,  0,1,0,  -1,0,0 };
            for ( UInt32 i=0; i<9; ++i )
                longBox.rotation[ i ] = yaw[ i ];
            rotated.AddProbe( longBox );
            const Float32 alongZ[ 3 ] = { 0.0f, 0.0f, 5.0f };
            const Float32 alongX[ 3 ] = { 5.0f, 0.0f, 0.0f };
            ASSERT_TRUE( 1 == rotated.Select( alongZ, indices, weights ) && Near( weights[ 0 ], 1.0 ) );
            ASSERT_TRUE( 0 == rotated.Select( alongX, indices, weights ) && -1 == indices[ 0 ] );

            // Unreal: spheres of radius 10 and 5, the smaller first whatever the order they were added in
            TSelector unreal;
            unreal.SetOrder( TSelector::ORDER_UNREAL );
            TSelector::CProbe big;
            big.radius = 10.0f;
            TSelector::CProbe small;
            small.radius = 5.0f;
            unreal.AddProbe( big );
            unreal.AddProbe( small );
            // at 4 of 5: x = saturate( 2.5 * 0.8 - 1.5 ) = 0.5, attenuation 1 - 0.25 * 2 = 0.5; at 4 of 10 the big one is 1
            const Float32 point[ 3 ] = { 0.0f, 4.0f, 0.0f };
            ASSERT_TRUE( 2 == unreal.Select( point, indices, weights ) );
            ASSERT_TRUE( 1 == indices[ 0 ] && 0 == indices[ 1 ] );
            ASSERT_TRUE( Near( weights[ 0 ], 0.5 ) && Near( weights[ 1 ], 0.5 ) );
            ASSERT_TRUE( Near( TSelector::GetInfluence( big, point ), 1.0 ) );
            const Float32 beyond[ 3 ] = { 0.0f, 7.0f, 0.0f };
            ASSERT_TRUE( 1 == unreal.Select( beyond, indices, weights ) && 0 == indices[ 0 ] );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}  /* namespace */

/*-------------------------------------------------------------------------*/

void
PerformBakedLightingFormatTests( void )
{GUCEF_TRACE;

    TestDefinition();
    TestData();
    TestSampler();
    TestSelector();
}

/*-------------------------------------------------------------------------*/
