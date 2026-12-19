/*
 *  assetpluginUSD_TestApp: Test application for the USD plugin of the asset converter (assetpluginUSD)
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

#include <string.h>
#include <stdlib.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "assetpluginUSD_CUsdCrateReader.h"
#include "assetpluginUSD_CUsdLayerFile.h"

#include "TestUsdSupport.h"
#include "TestUsdEncoders.h"
#include "TestUsdCrateWriter.h"
#include "TestUsdCrate.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::USD;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------*/

namespace {

/** The versions written and read back: the ones that change the layout of the file */
const UInt8 g_versionMinor[] = { 0, 1, 2, 4, 5, 6, 7, 8, 9, 10, 11, 12, 14, 15 };
const UInt8 g_versionPatch[] = { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

const size_t g_versionCount = sizeof( g_versionMinor ) / sizeof( g_versionMinor[ 0 ] );

}

/*-------------------------------------------------------------------------*/

static CUsdValue
MakeVector( CUsdValue::EScalarType type, UInt32 dimension, bool isArray )
{
    CUsdValue value;
    value.SetNumeric( type, CUsdValue::SHAPE_VECTOR, dimension, isArray );
    return value;
}

/*-------------------------------------------------------------------------*/

static CUsdValue
MakeQuaternion( CUsdValue::EScalarType type, Float64 w, Float64 x, Float64 y, Float64 z )
{
    CUsdValue value;
    value.SetNumeric( type, CUsdValue::SHAPE_QUATERNION, 4, false );
    value.AppendReal( w ); value.AppendReal( x ); value.AppendReal( y ); value.AppendReal( z );
    return value;
}

/*-------------------------------------------------------------------------*/

static CUsdValue
MakeMatrix( UInt32 dimension, Float64 diagonal, Float64 translation, bool isArray, UInt32 count )
{
    CUsdValue value;
    value.SetNumeric( CUsdValue::SCALAR_DOUBLE, CUsdValue::SHAPE_MATRIX, dimension, isArray );
    for ( UInt32 n=0; n<count; ++n )
        for ( UInt32 r=0; r<dimension; ++r )
            for ( UInt32 c=0; c<dimension; ++c )
                value.AppendReal( r == c ? diagonal : ( c == dimension - 1 && r == 0 ? translation : 0.0 ) );
    return value;
}

/*-------------------------------------------------------------------------*/

static CUsdValue
MakePathItem( const char* path )
{
    CUsdValue item;
    item.SetString( CUsdValue::KIND_PATH, path );
    return item;
}

/*-------------------------------------------------------------------------*/

static CUsdValue
MakeEnumeration( CUsdValue::EKind kind, Int32 value )
{
    CUsdValue enumeration;
    enumeration.SetEnumeration( kind, value );
    return enumeration;
}

/*-------------------------------------------------------------------------*/

/** Fields of attributes that hold values of many types and shapes */
static void
AddNumericAttributes( CUsdLayer& layer, UInt32 minor )
{
    const char* prim = "/World/Mesh";
    UsdAddAttribute( layer, prim, "flag", "bool", UsdBool( true ) );
    UsdAddAttribute( layer, prim, "flagOff", "bool", UsdBool( false ) );
    UsdAddAttribute( layer, prim, "byte", "uchar", UsdInt( CUsdValue::SCALAR_UCHAR, 200 ) );
    UsdAddAttribute( layer, prim, "int", "int", UsdInt( CUsdValue::SCALAR_INT, -5 ) );
    UsdAddAttribute( layer, prim, "uint", "uint", UsdInt( CUsdValue::SCALAR_UINT, 4000000000LL ) );
    UsdAddAttribute( layer, prim, "int64Small", "int64", UsdInt( CUsdValue::SCALAR_INT64, -7 ) );
    UsdAddAttribute( layer, prim, "int64Large", "int64", UsdInt( CUsdValue::SCALAR_INT64, -5000000000LL ) );
    UsdAddAttribute( layer, prim, "uint64Small", "uint64", UsdInt( CUsdValue::SCALAR_UINT64, 5 ) );
    UsdAddAttribute( layer, prim, "uint64Large", "uint64", UsdInt( CUsdValue::SCALAR_UINT64, 0x7FFFFFFFFFFFFFF0LL ) );
    UsdAddAttribute( layer, prim, "half", "half", UsdReal( CUsdValue::SCALAR_HALF, 0.5 ) );
    UsdAddAttribute( layer, prim, "float", "float", UsdReal( CUsdValue::SCALAR_FLOAT, 0.25 ) );
    UsdAddAttribute( layer, prim, "floatLarge", "float", UsdReal( CUsdValue::SCALAR_FLOAT, 67108864.0 ) );
    UsdAddAttribute( layer, prim, "doubleExact", "double", UsdReal( CUsdValue::SCALAR_DOUBLE, 0.125 ) );
    UsdAddAttribute( layer, prim, "doubleWide", "double", UsdReal( CUsdValue::SCALAR_DOUBLE, 1.0000000001 ) );
    UsdAddAttribute( layer, prim, "doubleHuge", "double", UsdReal( CUsdValue::SCALAR_DOUBLE, -1.5e300 ) );
    if ( minor >= 9 )
        UsdAddAttribute( layer, prim, "time", "timecode", UsdReal( CUsdValue::SCALAR_TIMECODE, 24.5 ) );

    UsdAddAttribute( layer, prim, "float2", "float2", UsdVector( CUsdValue::SCALAR_FLOAT, 2, 1.5, 2 ) );
    UsdAddAttribute( layer, prim, "float3Whole", "float3", UsdVector( CUsdValue::SCALAR_FLOAT, 3, 1, 2, 3 ) );
    UsdAddAttribute( layer, prim, "float3Real", "float3", UsdVector( CUsdValue::SCALAR_FLOAT, 3, 0.5, 0.25, 2 ) );
    UsdAddAttribute( layer, prim, "float4", "float4", UsdVector( CUsdValue::SCALAR_FLOAT, 4, 1, 2, 3, 4.5 ) );
    UsdAddAttribute( layer, prim, "double3", "double3", UsdVector( CUsdValue::SCALAR_DOUBLE, 3, 1, -2, 3 ) );
    UsdAddAttribute( layer, prim, "double2", "double2", UsdVector( CUsdValue::SCALAR_DOUBLE, 2, 1.0000000001, 2 ) );
    UsdAddAttribute( layer, prim, "half3", "half3", UsdVector( CUsdValue::SCALAR_HALF, 3, 0.5, 1.5, 2 ) );
    UsdAddAttribute( layer, prim, "int3", "int3", UsdVector( CUsdValue::SCALAR_INT, 3, 1, -2, 3 ) );
    UsdAddAttribute( layer, prim, "int4", "int4", UsdVector( CUsdValue::SCALAR_INT, 4, 1000, 2, 3, 4 ) );

    UsdAddAttribute( layer, prim, "quatf", "quatf", MakeQuaternion( CUsdValue::SCALAR_FLOAT, 1, 0, 0, 0 ) );
    UsdAddAttribute( layer, prim, "quatd", "quatd", MakeQuaternion( CUsdValue::SCALAR_DOUBLE, 0.5, 0.25, -0.5, 0.75 ) );
    UsdAddAttribute( layer, prim, "quath", "quath", MakeQuaternion( CUsdValue::SCALAR_HALF, 0.5, 0.5, 0.5, 0.5 ) );

    UsdAddAttribute( layer, prim, "matrix2", "matrix2d", MakeMatrix( 2, 1, 0, false, 1 ) );
    UsdAddAttribute( layer, prim, "matrix3", "matrix3d", MakeMatrix( 3, 2, 0, false, 1 ) );
    UsdAddAttribute( layer, prim, "matrix4Identity", "matrix4d", MakeMatrix( 4, 1, 0, false, 1 ) );
    UsdAddAttribute( layer, prim, "matrix4Moved", "matrix4d", MakeMatrix( 4, 1, 5.5, false, 1 ) );
    UsdAddAttribute( layer, prim, "matrix4Array", "matrix4d[]", MakeMatrix( 4, 1, 2.5, true, 3 ) );
}

/*-------------------------------------------------------------------------*/

static void
AddArrayAttributes( CUsdLayer& layer )
{
    const char* prim = "/World/Mesh";
    UsdAddAttribute( layer, prim, "intsSmall", "int[]", UsdNumberArray( CUsdValue::SCALAR_INT, 3, 7, -3 ) );
    UsdAddAttribute( layer, prim, "intsEmpty", "int[]", UsdNumberArray( CUsdValue::SCALAR_INT, 0, 0, 0 ) );
    UsdAddAttribute( layer, prim, "ints", "int[]", UsdNumberArray( CUsdValue::SCALAR_INT, 200, -50, 3 ) );
    UsdAddAttribute( layer, prim, "uints", "uint[]", UsdNumberArray( CUsdValue::SCALAR_UINT, 150, 1000, 17 ) );
    UsdAddAttribute( layer, prim, "int64s", "int64[]", UsdNumberArray( CUsdValue::SCALAR_INT64, 120, -5000000000LL, 100000007 ) );
    UsdAddAttribute( layer, prim, "uint64s", "uint64[]", UsdNumberArray( CUsdValue::SCALAR_UINT64, 120, 5000000000LL, 3000000011LL ) );
    UsdAddAttribute( layer, prim, "bytes", "uchar[]", UsdNumberArray( CUsdValue::SCALAR_UCHAR, 40, 0, 5 ) );
    UsdAddAttribute( layer, prim, "bools", "bool[]", UsdNumberArray( CUsdValue::SCALAR_BOOL, 17, 0, 1 ) );
    // floats: whole numbers (the integer form), few distinct values (the table form) and anything else (raw)
    UsdAddAttribute( layer, prim, "floatsWhole", "float[]", UsdNumberArray( CUsdValue::SCALAR_FLOAT, 100, -20, 3 ) );
    CUsdValue table;
    table.SetNumeric( CUsdValue::SCALAR_FLOAT, CUsdValue::SHAPE_SCALAR, 1, true );
    for ( UInt32 i=0; i<100; ++i )
        table.AppendReal( 0.5 + 0.25 * ( i % 5 ) );
    UsdAddAttribute( layer, prim, "floatsTable", "float[]", table );
    UsdAddAttribute( layer, prim, "floatsRaw", "float[]", UsdNumberArray( CUsdValue::SCALAR_FLOAT, 100, 0.5, 0.125 ) );
    UsdAddAttribute( layer, prim, "doublesWhole", "double[]", UsdNumberArray( CUsdValue::SCALAR_DOUBLE, 64, 1000, -7 ) );
    UsdAddAttribute( layer, prim, "doublesRaw", "double[]", UsdNumberArray( CUsdValue::SCALAR_DOUBLE, 64, 0.1, 0.7 ) );
    UsdAddAttribute( layer, prim, "halfs", "half[]", UsdNumberArray( CUsdValue::SCALAR_HALF, 50, 0.5, 0.25 ) );
    UsdAddAttribute( layer, prim, "halfsWhole", "half[]", UsdNumberArray( CUsdValue::SCALAR_HALF, 50, 1, 2 ) );

    CUsdValue points = MakeVector( CUsdValue::SCALAR_FLOAT, 3, true );
    for ( UInt32 i=0; i<60; ++i )
    {
        points.AppendReal( i * 0.5 );
        points.AppendReal( 100 - i * 0.25 );
        points.AppendReal( i % 7 );
    }
    UsdAddAttribute( layer, prim, "points", "float3[]", points );
    CUsdValue indexes = MakeVector( CUsdValue::SCALAR_INT, 2, true );
    for ( UInt32 i=0; i<20; ++i )
    {
        indexes.AppendInt( i );
        indexes.AppendInt( 100 - i );
    }
    UsdAddAttribute( layer, prim, "pairs", "int2[]", indexes );
    CUsdValue doubles2 = MakeVector( CUsdValue::SCALAR_DOUBLE, 2, true );
    doubles2.AppendReal( 0.1 ); doubles2.AppendReal( 0.2 ); doubles2.AppendReal( 1e100 ); doubles2.AppendReal( 3 );
    UsdAddAttribute( layer, prim, "doubles2", "double2[]", doubles2 );
    CUsdValue quats;
    quats.SetNumeric( CUsdValue::SCALAR_FLOAT, CUsdValue::SHAPE_QUATERNION, 4, true );
    for ( UInt32 i=0; i<3; ++i )
    {
        quats.AppendReal( 1 ); quats.AppendReal( 0.5 * i ); quats.AppendReal( 0.25 ); quats.AppendReal( -1 );
    }
    UsdAddAttribute( layer, prim, "orients", "quatf[]", quats );

    CUsdValue tokens;
    tokens.SetStringArray( CUsdValue::KIND_TOKEN );
    tokens.AppendString( "alpha" ); tokens.AppendString( "beta" ); tokens.AppendString( "alpha" );
    UsdAddAttribute( layer, prim, "tokens", "token[]", tokens );
    CUsdValue strings;
    strings.SetStringArray( CUsdValue::KIND_STRING );
    strings.AppendString( "one" ); strings.AppendString( "tw\xC3\xB6" ); strings.AppendString( "" );
    UsdAddAttribute( layer, prim, "strings", "string[]", strings );
    CUsdValue assets;
    assets.SetStringArray( CUsdValue::KIND_ASSET_PATH );
    assets.AppendString( "./tex/a.png" );
    UsdAddAttribute( layer, prim, "assets", "asset[]", assets );
}

/*-------------------------------------------------------------------------*/

static CUsdValue
MakeDictionary( void )
{
    CUsdValue nested;
    nested.SetDictionary();
    nested.AddEntry( "deep", UsdReal( CUsdValue::SCALAR_DOUBLE, 0.5 ) );
    nested.AddEntry( "flag", UsdBool( true ) );

    CUsdValue dictionary;
    dictionary.SetDictionary();
    dictionary.AddEntry( "array", UsdNumberArray( CUsdValue::SCALAR_INT, 20, 0, 2 ) );
    dictionary.AddEntry( "asset", UsdAsset( "./x.png" ) );
    dictionary.AddEntry( "count", UsdInt( CUsdValue::SCALAR_INT, 12 ) );
    dictionary.AddEntry( "nested", nested );
    dictionary.AddEntry( "text", UsdString( "hello" ) );
    dictionary.AddEntry( "token", UsdToken( "tok" ) );
    dictionary.AddEntry( "vector", UsdVector( CUsdValue::SCALAR_FLOAT, 3, 1, 0.5, 2 ) );
    return dictionary;
}

/*-------------------------------------------------------------------------*/

/** A layer with every kind of value the crate holds for a version: the structure of a scene, the metadata and the composition arcs */
static void
BuildRichLayer( CUsdLayer& layer, UInt32 minor )
{
    UsdStartLayer( layer );
    CUsdSpec& root = layer.GetOrAddSpec( CUsdPath::AbsoluteRoot(), CUsdSpec::SPECTYPE_PSEUDO_ROOT );
    root.SetField( "defaultPrim", UsdToken( "World" ) );
    root.SetField( "documentation", UsdString( "A test layer" ) );
    root.SetField( "startTimeCode", UsdReal( CUsdValue::SCALAR_DOUBLE, 1 ) );
    root.SetField( "endTimeCode", UsdReal( CUsdValue::SCALAR_DOUBLE, 48 ) );
    root.SetField( "customLayerData", MakeDictionary() );
    CUsdValue subLayers;
    subLayers.SetList( CUsdValue::KIND_STRING );
    subLayers.AddListItem( UsdString( "./base.usda" ) );
    subLayers.AddListItem( UsdString( "./extra.usdc" ) );
    root.SetField( "subLayers", subLayers );
    CUsdValue subLayerOffsets;
    subLayerOffsets.SetList( CUsdValue::KIND_LAYER_OFFSET );
    CUsdValue offset;
    offset.SetLayerOffset( 0, 1 );
    subLayerOffsets.AddListItem( offset );
    offset.SetLayerOffset( 10, 0.5 );
    subLayerOffsets.AddListItem( offset );
    root.SetField( "subLayerOffsets", subLayerOffsets );
    if ( minor >= 11 )
    {
        CUsdValue relocates;
        relocates.SetRelocates();
        relocates.AddRelocate( "/World/Old", "/World/New" );
        relocates.AddRelocate( "/World/Gone", "" );
        root.SetField( "layerRelocates", relocates );
    }

    UsdAddPrim( layer, "/World", 0, "Xform" );
    UsdAddPrim( layer, "/World/Mesh", 0, "Mesh" );
    UsdAddPrim( layer, "/World/Over", 1, "" );
    UsdAddPrim( layer, "/Class", 2, "" );
    UsdAddPrim( layer, "/World/Pr\xC3\xA9" "fab", 0, "Scope" );

    CUsdSpec& world = layer.GetOrAddSpec( CUsdPath( "/World" ), CUsdSpec::SPECTYPE_PRIM );
    world.SetField( "kind", UsdToken( "component" ) );
    world.SetField( "customData", MakeDictionary() );
    world.SetField( "assetInfo", MakeDictionary() );
    world.SetField( "permission", MakeEnumeration( CUsdValue::KIND_PERMISSION, 0 ) );
    CUsdValue selections;
    selections.SetVariantSelections();
    selections.AddEntry( "look", UsdString( "red" ) );
    selections.AddEntry( "size", UsdString( "large" ) );
    world.SetField( "variantSelection", selections );
    CUsdValue variantSetNames;
    variantSetNames.SetListOp( CUsdValue::KIND_STRING, true );
    variantSetNames.AddListOpItem( CUsdValue::LISTOP_EXPLICIT, UsdString( "look" ) );
    variantSetNames.AddListOpItem( CUsdValue::LISTOP_EXPLICIT, UsdString( "size" ) );
    world.SetField( "variantSetNames", variantSetNames );

    // below 0.2.0 a list operation has no prepended and appended items: the added items take their place
    const CUsdValue::EListOpSection prepended = minor >= 2 ? CUsdValue::LISTOP_PREPENDED : CUsdValue::LISTOP_ADDED;
    const CUsdValue::EListOpSection appended = minor >= 2 ? CUsdValue::LISTOP_APPENDED : CUsdValue::LISTOP_ADDED;
    // composition arcs as data: references with layer offsets and custom data, inherits, specializes
    CUsdValue references;
    references.SetListOp( CUsdValue::KIND_REFERENCE, false );
    CUsdValue reference;
    reference.SetReference( CUsdValue::KIND_REFERENCE, "./other.usd", "/Other", 0, 1 );
    reference.SetCustomData( CUsdValue() );
    CUsdValue emptyCustomData;
    emptyCustomData.SetDictionary();
    reference.SetCustomData( emptyCustomData );
    references.AddListOpItem( prepended, reference );
    CUsdValue referenceWithOffset;
    referenceWithOffset.SetReference( CUsdValue::KIND_REFERENCE, "./second.usd", "", 12.5, 2 );
    referenceWithOffset.SetCustomData( MakeDictionary() );
    references.AddListOpItem( appended, referenceWithOffset );
    CUsdValue internalReference;
    internalReference.SetReference( CUsdValue::KIND_REFERENCE, "", "/Class", 0, 1 );
    internalReference.SetCustomData( emptyCustomData );
    references.AddListOpItem( appended, internalReference );
    world.SetField( "references", references );

    CUsdValue inherits;
    inherits.SetListOp( CUsdValue::KIND_PATH, true );
    inherits.AddListOpItem( CUsdValue::LISTOP_EXPLICIT, MakePathItem( "/Class" ) );
    world.SetField( "inheritPaths", inherits );
    CUsdValue specializes;
    specializes.SetListOp( CUsdValue::KIND_PATH, false );
    specializes.AddListOpItem( CUsdValue::LISTOP_DELETED, MakePathItem( "/Gone" ) );
    specializes.AddListOpItem( CUsdValue::LISTOP_ADDED, MakePathItem( "/Added" ) );
    world.SetField( "specializes", specializes );
    CUsdValue apiSchemas;
    apiSchemas.SetListOp( CUsdValue::KIND_TOKEN, false );
    apiSchemas.AddListOpItem( prepended, UsdToken( "MaterialBindingAPI" ) );
    apiSchemas.AddListOpItem( CUsdValue::LISTOP_ORDERED, UsdToken( "SkelBindingAPI" ) );
    world.SetField( "apiSchemas", apiSchemas );
    if ( minor >= 8 )
    {
        CUsdValue payloads;
        payloads.SetListOp( CUsdValue::KIND_PAYLOAD, false );
        CUsdValue payload;
        payload.SetReference( CUsdValue::KIND_PAYLOAD, "./heavy.usdc", "/Heavy", 3, 0.5 );
        payloads.AddListOpItem( appended, payload );
        world.SetField( "payload", payloads );
    }
    world.SetField( "primOrder", UsdTokenList( "Over", "Mesh" ) );
    CUsdValue intListOp;
    intListOp.SetListOp( CUsdValue::KIND_NUMERIC, true );
    {
        CUsdValue item = UsdInt( CUsdValue::SCALAR_INT, -3 );
        intListOp.AddListOpItem( CUsdValue::LISTOP_EXPLICIT, item );
        item = UsdInt( CUsdValue::SCALAR_INT, 8 );
        intListOp.AddListOpItem( CUsdValue::LISTOP_EXPLICIT, item );
    }
    world.SetField( "intListOp", intListOp );

    CUsdSpec& mesh = layer.GetOrAddSpec( CUsdPath( "/World/Mesh" ), CUsdSpec::SPECTYPE_PRIM );
    CUsdValue doubleList;
    doubleList.SetList( CUsdValue::KIND_NUMERIC );
    doubleList.AddListItem( UsdReal( CUsdValue::SCALAR_DOUBLE, 0.5 ) );
    doubleList.AddListItem( UsdReal( CUsdValue::SCALAR_DOUBLE, 1.5 ) );
    mesh.SetField( "doubleList", doubleList );
    mesh.SetField( "instanceable", UsdBool( true ) );

    AddNumericAttributes( layer, minor );
    AddArrayAttributes( layer );

    // strings, tokens and assets
    UsdAddAttribute( layer, "/World/Mesh", "text", "string", UsdString( "hello w\xC3\xB6rld" ) );
    UsdAddAttribute( layer, "/World/Mesh", "emptyText", "string", UsdString( "" ) );
    UsdAddAttribute( layer, "/World/Mesh", "tok", "token", UsdToken( "catmullClark" ) );
    UsdAddAttribute( layer, "/World/Mesh", "asset", "asset", UsdAsset( "./textures/diffuse.png" ) );
    UsdAddAttribute( layer, "/World/Mesh", "blocked", "double", [] { CUsdValue block; block.SetBlock(); return block; }() );
    if ( minor >= 10 )
    {
        CUsdValue expression;
        expression.SetString( CUsdValue::KIND_PATH_EXPRESSION, "/World/*" );
        UsdAddAttribute( layer, "/World/Mesh", "expression", "pathExpression", expression );
    }

    // attribute metadata, time samples and connections
    CUsdSpec& size = layer.GetOrAddSpec( CUsdPath( "/World/Mesh.doubleExact" ), CUsdSpec::SPECTYPE_ATTRIBUTE );
    size.SetField( "variability", MakeEnumeration( CUsdValue::KIND_VARIABILITY, 1 ) );
    size.SetField( "custom", UsdBool( true ) );
    size.SetField( "documentation", UsdString( "The exact one" ) );
    size.SetField( "customData", MakeDictionary() );
    UsdAddAttribute( layer, "/World/Mesh", "animated", "double", UsdReal( CUsdValue::SCALAR_DOUBLE, 0 ) );
    CUsdValue samples;
    samples.SetTimeSamples();
    for ( UInt32 i=0; i<5; ++i )
        samples.AddTimeSample( 1.0 + i * 0.5, UsdReal( CUsdValue::SCALAR_DOUBLE, i * 1.25 ) );
    layer.GetOrAddSpec( CUsdPath( "/World/Mesh.animated" ), CUsdSpec::SPECTYPE_ATTRIBUTE ).SetField( "timeSamples", samples );
    UsdAddAttribute( layer, "/World/Mesh", "positions", "float3[]", MakeVector( CUsdValue::SCALAR_FLOAT, 3, true ) );
    CUsdValue vectorSamples;
    vectorSamples.SetTimeSamples();
    CUsdValue positionA = MakeVector( CUsdValue::SCALAR_FLOAT, 3, true );
    positionA.AppendReal( 1 ); positionA.AppendReal( 2 ); positionA.AppendReal( 3 );
    CUsdValue positionB = MakeVector( CUsdValue::SCALAR_FLOAT, 3, true );
    for ( UInt32 i=0; i<6; ++i )
        positionB.AppendReal( i * 0.5 );
    vectorSamples.AddTimeSample( 1, positionA );
    vectorSamples.AddTimeSample( 2, positionB );
    CUsdValue blockSample;
    blockSample.SetBlock();
    vectorSamples.AddTimeSample( 3, blockSample );
    layer.GetOrAddSpec( CUsdPath( "/World/Mesh.positions" ), CUsdSpec::SPECTYPE_ATTRIBUTE ).SetField( "timeSamples", vectorSamples );

    UsdAddAttribute( layer, "/World/Over", "linked", "float", UsdReal( CUsdValue::SCALAR_FLOAT, 1 ) );
    CUsdValue connections;
    connections.SetListOp( CUsdValue::KIND_PATH, false );
    connections.AddListOpItem( prepended, MakePathItem( "/World/Mesh.float" ) );
    layer.GetOrAddSpec( CUsdPath( "/World/Over.linked" ), CUsdSpec::SPECTYPE_ATTRIBUTE ).SetField( "connectionPaths", connections );
    layer.GetOrAddSpec( CUsdPath( "/World/Over.linked[/World/Mesh.float]" ), CUsdSpec::SPECTYPE_CONNECTION );

    // a relationship with its target
    layer.GetOrAddSpec( CUsdPath( "/World/Over.rel" ), CUsdSpec::SPECTYPE_RELATIONSHIP ).SetField( "variability", MakeEnumeration( CUsdValue::KIND_VARIABILITY, 1 ) );
    CUsdValue targets;
    targets.SetListOp( CUsdValue::KIND_PATH, false );
    targets.AddListOpItem( appended, MakePathItem( "/World/Mesh" ) );
    layer.GetOrAddSpec( CUsdPath( "/World/Over.rel" ), CUsdSpec::SPECTYPE_RELATIONSHIP ).SetField( "targetPaths", targets );
    layer.GetOrAddSpec( CUsdPath( "/World/Over.rel[/World/Mesh]" ), CUsdSpec::SPECTYPE_RELATIONSHIP_TARGET );
    {
        CUsdValue properties = UsdTokenList( "rel", "linked" );
        layer.GetOrAddSpec( CUsdPath( "/World/Over" ), CUsdSpec::SPECTYPE_PRIM ).SetField( "properties", properties );
    }

    // variants
    layer.GetOrAddSpec( CUsdPath( "/World{look=}" ), CUsdSpec::SPECTYPE_VARIANT_SET ).SetField( "variantChildren", UsdTokenList( "red", "blue" ) );
    layer.GetOrAddSpec( CUsdPath( "/World{look=red}" ), CUsdSpec::SPECTYPE_VARIANT ).SetField( "primChildren", UsdTokenList( "Inside" ) );
    layer.GetOrAddSpec( CUsdPath( "/World{look=red}Inside" ), CUsdSpec::SPECTYPE_PRIM ).SetField( "typeName", UsdToken( "Sphere" ) );
    layer.GetOrAddSpec( CUsdPath( "/World{look=blue}" ), CUsdSpec::SPECTYPE_VARIANT );
    layer.GetOrAddSpec( CUsdPath( "/World" ), CUsdSpec::SPECTYPE_PRIM ).SetField( "variantSetChildren", UsdTokenList( "look" ) );

    if ( minor >= 12 )
    {
        GUCEF::vector< UInt8 > blob;
        for ( UInt32 i=0; i<37; ++i )
            blob.push_back( (UInt8) ( i * 7 + 3 ) );
        CUsdValue spline;
        spline.SetSpline( blob );
        spline.AddSplineCustomData( 1.5, MakeDictionary() );
        UsdAddAttribute( layer, "/World/Mesh", "curve", "double", UsdReal( CUsdValue::SCALAR_DOUBLE, 0 ) );
        layer.GetOrAddSpec( CUsdPath( "/World/Mesh.curve" ), CUsdSpec::SPECTYPE_ATTRIBUTE ).SetField( "spline", spline );
    }
    if ( minor >= 14 )
    {
        CUsdValue edit;
        edit.SetArrayEdit( UsdNumberArray( CUsdValue::SCALAR_INT, 4, 10, 10 ), UsdNumberArray( CUsdValue::SCALAR_INT, 2, 0, 3 ) );
        UsdAddAttribute( layer, "/World/Mesh", "edited", "int[]", edit );
    }
}

/*-------------------------------------------------------------------------*/

static bool
WriteAndRead( CTestCrateWriter& writer, const CUsdLayer& layer, CUsdLayer& result, TByteVector& bytes, CORE::CString& error )
{
    if ( !writer.Write( layer, bytes, error ) )
        return false;
    CORE::CDynamicBuffer buffer;
    FillBuffer( buffer, bytes );
    CUsdCrateReader reader;
    return reader.Read( buffer, result, error );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
VersionName( UInt8 minor, UInt8 patch )
{
    return "0." + CORE::UInt32ToString( minor ) + "." + CORE::UInt32ToString( patch );
}

/*-------------------------------------------------------------------------*/

/** Writes the rich layer in a version with the given writer settings and tells whether the reader gives it back */
static bool
RoundTrip( UInt8 versionMinor, UInt8 versionPatch, bool inlining, bool compressedArrays, UInt32 chunkSize, bool literalOnly, CORE::CString& difference )
{
    CUsdLayer layer;
    BuildRichLayer( layer, versionMinor );
    CTestCrateWriter writer;
    writer.SetVersion( versionMinor, versionPatch );
    writer.SetInlining( inlining );
    writer.SetCompressedArrays( compressedArrays );
    writer.SetChunkSize( chunkSize );
    writer.SetLiteralOnlyBlocks( literalOnly );
    CUsdLayer result;
    TByteVector bytes;
    CORE::CString error;
    if ( !WriteAndRead( writer, layer, result, bytes, error ) )
    {
        difference = "the layer was not written and read: " + error;
        return false;
    }
    UInt8 major = 9, minor = 9, patch = 9;
    result.GetCrateVersion( major, minor, patch );
    if ( !result.IsCrate() || 0 != major || versionMinor != minor || versionPatch != patch )
    {
        difference = "the version of the layer is wrong";
        return false;
    }
    return layer.IsEquivalentTo( result, difference ) && result.IsEquivalentTo( layer, difference );
}

/*-------------------------------------------------------------------------*/

static void
PatchU64Bytes( TByteVector& bytes, size_t at, UInt64 value )
{
    for ( UInt32 b=0; b<8; ++b )
        bytes[ at + b ] = (UInt8) ( value >> ( 8 * b ) );
}

/*-------------------------------------------------------------------------*/

static UInt64
ReadU64Bytes( const TByteVector& bytes, size_t at )
{
    UInt64 value = 0;
    for ( UInt32 b=0; b<8; ++b )
        value |= (UInt64) bytes[ at + b ] << ( 8 * b );
    return value;
}

/*-------------------------------------------------------------------------*/

/** The position of the table of contents entry of a section, or 0 */
static size_t
FindTocEntry( const TByteVector& bytes, const char* name )
{
    const UInt64 toc = ReadU64Bytes( bytes, 16 );
    if ( toc + 8 > bytes.size() )
        return 0;
    const UInt64 count = ReadU64Bytes( bytes, (size_t) toc );
    for ( UInt64 i=0; i<count; ++i )
    {
        const size_t entry = (size_t) ( toc + 8 + i * 32 );
        if ( entry + 32 <= bytes.size() && 0 == strncmp( (const char*) &bytes[ entry ], name, 16 ) )
            return entry;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

static bool
ReadsCrate( const TByteVector& bytes, CORE::CString& error )
{
    CORE::CDynamicBuffer buffer;
    FillBuffer( buffer, bytes );
    CUsdCrateReader reader;
    CUsdLayer layer;
    return reader.Read( buffer, layer, error );
}

/*-------------------------------------------------------------------------*/

void
PerformUsdCrateTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUSD.Crate" );

    GUCEF_TESTFW_TESTCASE( "Crate: a layer with every kind of value is written and read back in every crate version from 0.0.1 to 0.15.0" )
    try
    {
        ASSERT_TRUE( IsLz4CodecLoaded() );
        for ( size_t v=0; v<g_versionCount; ++v )
        {
            CORE::CString difference;
            const bool same = RoundTrip( g_versionMinor[ v ], g_versionPatch[ v ], true, true, 0, false, difference );
            if ( !same )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "assetpluginUSD tests: crate version " << VersionName( g_versionMinor[ v ], g_versionPatch[ v ] ) << ": " << difference );
            }
            ASSERT_TRUE( same );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Crate: the values come back the same when nothing is inlined in the representation" )
    try
    {
        for ( size_t v=0; v<g_versionCount; ++v )
        {
            CORE::CString difference;
            const bool same = RoundTrip( g_versionMinor[ v ], g_versionPatch[ v ], false, true, 0, false, difference );
            if ( !same )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "assetpluginUSD tests: crate version " << VersionName( g_versionMinor[ v ], g_versionPatch[ v ] ) << " without inlining: " << difference );
            }
            ASSERT_TRUE( same );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Crate: numeric arrays written without the compressed forms read back in the versions that have them" )
    try
    {
        for ( size_t v=0; v<g_versionCount; ++v )
        {
            CORE::CString difference;
            ASSERT_TRUE( RoundTrip( g_versionMinor[ v ], g_versionPatch[ v ], true, false, 0, false, difference ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Crate: compressed data in chunks and in blocks of literals reads back" )
    try
    {
        const UInt8 compressedMinors[] = { 4, 6, 8, 15 };
        for ( size_t v=0; v<sizeof( compressedMinors ) / sizeof( compressedMinors[ 0 ] ); ++v )
        {
            CORE::CString difference;
            ASSERT_TRUE( RoundTrip( compressedMinors[ v ], 0, true, true, 64, false, difference ) );
            ASSERT_TRUE( RoundTrip( compressedMinors[ v ], 0, true, true, 0, true, difference ) );
            ASSERT_TRUE( RoundTrip( compressedMinors[ v ], 0, true, true, 17, true, difference ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Crate: the integer codes of the compressed paths, specs and arrays include all four" )
    try
    {
        CUsdLayer layer;
        BuildRichLayer( layer, 15 );
        CTestCrateWriter writer;
        writer.SetVersion( 15, 0 );
        TByteVector bytes;
        CORE::CString error;
        ASSERT_TRUE( writer.Write( layer, bytes, error ) );
        ASSERT_TRUE( 0xF == writer.GetIntegerCodesUsed() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Crate: the values of a layer are those that were written, not only equal to themselves" )
    try
    {
        CUsdLayer layer;
        BuildRichLayer( layer, 15 );
        CTestCrateWriter writer;
        writer.SetVersion( 15, 0 );
        CUsdLayer result;
        TByteVector bytes;
        CORE::CString error;
        ASSERT_TRUE( WriteAndRead( writer, layer, result, bytes, error ) );

        CUsdValue value;
        ASSERT_TRUE( result.GetField( CUsdPath( "/World/Mesh.ints" ), "default", value ) );
        ASSERT_TRUE( CUsdValue::SCALAR_INT == value.GetScalarType() && value.IsArray() && 200 == value.GetElementCount() && -50 == value.GetInt( 0 ) && -50 + 3 * 199 == value.GetInt( 199 ) );
        ASSERT_TRUE( result.GetField( CUsdPath( "/World/Mesh.int64Large" ), "default", value ) && -5000000000LL == value.GetInt( 0 ) );
        ASSERT_TRUE( result.GetField( CUsdPath( "/World/Mesh.half" ), "default", value ) && CUsdValue::SCALAR_HALF == value.GetScalarType() && 0.5 == value.GetReal( 0 ) );
        ASSERT_TRUE( result.GetField( CUsdPath( "/World/Mesh.float3Real" ), "default", value ) && 3 == value.GetNumberCount() && 0.25 == value.GetReal( 1 ) );
        ASSERT_TRUE( result.GetField( CUsdPath( "/World/Mesh.quatd" ), "default", value ) && CUsdValue::SHAPE_QUATERNION == value.GetShape() );
        ASSERT_TRUE( 0.5 == value.GetReal( 0 ) && 0.25 == value.GetReal( 1 ) && -0.5 == value.GetReal( 2 ) && 0.75 == value.GetReal( 3 ) );
        ASSERT_TRUE( result.GetField( CUsdPath( "/World/Mesh.text" ), "default", value ) && "hello w\xC3\xB6rld" == value.GetString() );
        ASSERT_TRUE( result.GetField( CUsdPath( "/World/Mesh.blocked" ), "default", value ) && CUsdValue::KIND_BLOCK == value.GetKind() );
        ASSERT_TRUE( result.GetField( CUsdPath( "/World/Mesh.animated" ), "timeSamples", value ) && 5 == value.GetTimeSampleCount() && 3.0 == value.GetTimeSampleTime( 4 ) && 5.0 == value.GetTimeSampleValue( 4 ).GetReal( 0 ) );
        ASSERT_TRUE( result.GetField( CUsdPath( "/World" ), "references", value ) && CUsdValue::KIND_LIST_OP == value.GetKind() );
        ASSERT_TRUE( 1 == value.GetListOpItemCount( CUsdValue::LISTOP_PREPENDED ) && 2 == value.GetListOpItemCount( CUsdValue::LISTOP_APPENDED ) );
        ASSERT_TRUE( "./second.usd" == value.GetListOpItem( CUsdValue::LISTOP_APPENDED, 0 ).GetAssetPath() && 12.5 == value.GetListOpItem( CUsdValue::LISTOP_APPENDED, 0 ).GetLayerOffsetOffset() );
        ASSERT_TRUE( result.GetField( CUsdPath( "/World" ), "payload", value ) && "./heavy.usdc" == value.GetListOpItem( CUsdValue::LISTOP_APPENDED, 0 ).GetAssetPath() );
        ASSERT_TRUE( result.GetField( CUsdPath( "/" ), "subLayers", value ) && 2 == value.GetListItemCount() && "./extra.usdc" == value.GetListItem( 1 ).GetString() );
        ASSERT_TRUE( result.GetField( CUsdPath( "/" ), "layerRelocates", value ) && 2 == value.GetRelocateCount() && "/World/New" == value.GetRelocateTarget( 0 ) );
        ASSERT_TRUE( result.GetField( CUsdPath( "/World" ), "variantSelection", value ) && 2 == value.GetEntryCount() && "large" == value.FindEntry( "size" )->GetString() );
        ASSERT_TRUE( result.GetField( CUsdPath( "/World/Mesh.curve" ), "spline", value ) && CUsdValue::KIND_SPLINE == value.GetKind() );
        GUCEF::vector< UInt8 > blob;
        value.GetSplineBlob( blob );
        ASSERT_TRUE( 37 == blob.size() && 3 == blob[ 0 ] && 10 == blob[ 1 ] );
        ASSERT_TRUE( result.GetField( CUsdPath( "/World/Mesh.edited" ), "default", value ) && CUsdValue::KIND_ARRAY_EDIT == value.GetKind() && 4 == value.GetArrayEditValues().GetElementCount() );

        CORE::CString::StringVector children;
        result.GetChildren( CUsdPath( "/World" ), children );
        ASSERT_TRUE( 3 == children.size() && "Mesh" == children[ 0 ] && "Pr\xC3\xA9" "fab" == children[ 2 ] );
        ASSERT_TRUE( result.HasSpec( CUsdPath( "/World{look=red}Inside" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Crate: features a version does not have are refused by the writer, so the versions differ where they must" )
    try
    {
        CUsdLayer layer;
        BuildRichLayer( layer, 15 );
        CTestCrateWriter writer;
        writer.SetVersion( 6, 0 );
        TByteVector bytes;
        CORE::CString error;
        ASSERT_FALSE( writer.Write( layer, bytes, error ) );
        ASSERT_FALSE( error.IsNULLOrEmpty() );
        writer.SetVersion( 3, 0 );
        BuildRichLayer( layer, 2 );
        ASSERT_FALSE( writer.Write( layer, bytes, error ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Crate: without the lz4-block codec the compressed versions are refused with a message that names it, the uncompressed versions are read" )
    try
    {
        CUsdLayer layer;
        BuildRichLayer( layer, 8 );
        CTestCrateWriter writer;
        writer.SetVersion( 8, 0 );
        TByteVector compressed;
        CORE::CString error;
        ASSERT_TRUE( writer.Write( layer, compressed, error ) );
        CUsdLayer oldLayer;
        BuildRichLayer( oldLayer, 1 );
        writer.SetVersion( 1, 0 );
        TByteVector uncompressed;
        ASSERT_TRUE( writer.Write( oldLayer, uncompressed, error ) );

        ASSERT_TRUE( UnloadLz4Codec() );
        {
            CORE::CDynamicBuffer buffer;
            FillBuffer( buffer, compressed );
            CUsdCrateReader reader;
            CUsdLayer result;
            ASSERT_FALSE( reader.Read( buffer, result, error ) );
            ASSERT_TRUE( reader.IsCodecMissing() && error.HasSubstr( "lz4" ) >= 0 );
            ASSERT_TRUE( 0 == result.GetSpecCount() );

            FillBuffer( buffer, uncompressed );
            CUsdCrateReader oldReader;
            ASSERT_TRUE( oldReader.Read( buffer, result, error ) && !oldReader.IsCodecMissing() );
            CORE::CString difference;
            ASSERT_TRUE( oldLayer.IsEquivalentTo( result, difference ) );
        }
        ASSERT_TRUE( LoadLz4Codec() );
        {
            CORE::CDynamicBuffer buffer;
            FillBuffer( buffer, compressed );
            CUsdCrateReader reader;
            CUsdLayer result;
            ASSERT_TRUE( reader.Read( buffer, result, error ) && !reader.IsCodecMissing() );
            CORE::CString difference;
            ASSERT_TRUE( layer.IsEquivalentTo( result, difference ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
        LoadLz4Codec();
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Crate: the file loader detects a crate by its identifier and reads it" )
    try
    {
        CUsdLayer layer;
        BuildRichLayer( layer, 8 );
        CTestCrateWriter writer;
        writer.SetVersion( 8, 0 );
        TByteVector bytes;
        CORE::CString error;
        ASSERT_TRUE( writer.Write( layer, bytes, error ) );
        ASSERT_TRUE( CUsdCrateReader::IsCrate( &bytes[ 0 ], bytes.size() ) );
        ASSERT_FALSE( CUsdCrateReader::IsCrate( &bytes[ 0 ], 7 ) );
        ASSERT_TRUE( CUsdLayerFile::FORMAT_CRATE == CUsdLayerFile::Detect( &bytes[ 0 ], bytes.size() ) );

        CORE::CDynamicBuffer buffer;
        FillBuffer( buffer, bytes );
        CUsdLayer viaLoader;
        ASSERT_TRUE( CUsdLayerFile::Read( buffer, viaLoader, error ) );
        CORE::CString difference;
        ASSERT_TRUE( layer.IsEquivalentTo( viaLoader, difference ) );

        // from a file on disk
        ASSERT_TRUE( WriteWorkFile( "crate/layer.usdc", bytes ) );
        CUsdLayer fromDisk;
        ASSERT_TRUE( CUsdLayerFile::ReadFile( WorkDiskPath( "crate/layer.usdc" ), fromDisk, error ) );
        ASSERT_TRUE( layer.IsEquivalentTo( fromDisk, difference ) );
        ASSERT_FALSE( CUsdLayerFile::ReadFile( WorkDiskPath( "crate/missing.usdc" ), fromDisk, error ) );
        ASSERT_FALSE( error.IsNULLOrEmpty() );
        DeleteWorkFile( "crate/layer.usdc" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Crate: data that is not a usable crate file is refused with a message" )
    try
    {
        CUsdLayer layer;
        BuildRichLayer( layer, 8 );
        CTestCrateWriter writer;
        writer.SetVersion( 8, 0 );
        TByteVector good;
        CORE::CString error;
        ASSERT_TRUE( writer.Write( layer, good, error ) );
        ASSERT_TRUE( ReadsCrate( good, error ) );

        // empty, too short for the bootstrap, a wrong identifier
        TByteVector bytes;
        ASSERT_FALSE( ReadsCrate( bytes, error ) );
        ASSERT_FALSE( error.IsNULLOrEmpty() );
        bytes.assign( good.begin(), good.begin() + 87 );
        ASSERT_FALSE( ReadsCrate( bytes, error ) );
        bytes = good;
        bytes[ 0 ] = 'Q';
        ASSERT_FALSE( ReadsCrate( bytes, error ) );

        // versions: 0.3.0 was never used, newer than known, another major
        bytes = good;
        bytes[ 9 ] = 3; bytes[ 10 ] = 0;
        ASSERT_FALSE( ReadsCrate( bytes, error ) );
        bytes = good;
        bytes[ 9 ] = 16;
        ASSERT_FALSE( ReadsCrate( bytes, error ) );
        bytes = good;
        bytes[ 8 ] = 1;
        ASSERT_FALSE( ReadsCrate( bytes, error ) );

        // the table of contents outside the file
        bytes = good;
        PatchU64Bytes( bytes, 16, good.size() + 1000 );
        ASSERT_FALSE( ReadsCrate( bytes, error ) );
        bytes = good;
        PatchU64Bytes( bytes, 16, 0xFFFFFFFFFFFFFFF0ull );
        ASSERT_FALSE( ReadsCrate( bytes, error ) );
        bytes = good;
        PatchU64Bytes( bytes, 16, 4 );
        ASSERT_FALSE( ReadsCrate( bytes, error ) );

        // a table with an absurd number of sections
        bytes = good;
        PatchU64Bytes( bytes, (size_t) ReadU64Bytes( good, 16 ), 0xFFFFFFFFFFull );
        ASSERT_FALSE( ReadsCrate( bytes, error ) );

        // sections outside the file, one by one
        const char* sections[] = { "TOKENS", "STRINGS", "FIELDS", "FIELDSETS", "PATHS", "SPECS" };
        for ( size_t s=0; s<sizeof( sections ) / sizeof( sections[ 0 ] ); ++s )
        {
            const size_t entry = FindTocEntry( good, sections[ s ] );
            ASSERT_TRUE( 0 != entry );
            bytes = good;
            PatchU64Bytes( bytes, entry + 24, 0xFFFFFFFFFFFFFF00ull );          // size
            ASSERT_FALSE( ReadsCrate( bytes, error ) );
            bytes = good;
            PatchU64Bytes( bytes, entry + 24, good.size() );                    // size: beyond the end
            ASSERT_FALSE( ReadsCrate( bytes, error ) );
            bytes = good;
            PatchU64Bytes( bytes, entry + 16, good.size() + 8 );                // start: after the end
            ASSERT_FALSE( ReadsCrate( bytes, error ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Crate: a file cut short anywhere is refused without reading outside the data" )
    try
    {
        CUsdLayer layer;
        BuildRichLayer( layer, 8 );
        const UInt8 versionMinors[] = { 1, 8, 15 };
        for ( size_t v=0; v<sizeof( versionMinors ) / sizeof( versionMinors[ 0 ] ); ++v )
        {
            CUsdLayer versionLayer;
            BuildRichLayer( versionLayer, versionMinors[ v ] );
            CTestCrateWriter writer;
            writer.SetVersion( versionMinors[ v ], 0 );
            TByteVector good;
            CORE::CString error;
            ASSERT_TRUE( writer.Write( versionLayer, good, error ) );
            const size_t step = good.size() > 6000 ? 5 : 1;
            bool anyAccepted = false;
            for ( size_t cut=0; cut<good.size(); cut+=step )
            {
                TByteVector prefix( good.begin(), good.begin() + cut );
                anyAccepted = anyAccepted || ReadsCrate( prefix, error );
            }
            ASSERT_FALSE( anyAccepted );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Crate: damaged bytes never make the reader read outside the file (every byte changed in turn)" )
    try
    {
        const UInt8 versionMinors[] = { 1, 8, 15 };
        UInt32 reads = 0;
        UInt32 refused = 0;
        for ( size_t v=0; v<sizeof( versionMinors ) / sizeof( versionMinors[ 0 ] ); ++v )
        {
            CUsdLayer layer;
            // a smaller layer keeps the number of reads low
            UsdStartLayer( layer );
            UsdAddPrim( layer, "/A", 0, "Xform" );
            UsdAddPrim( layer, "/A/B", 0, "Mesh" );
            UsdAddAttribute( layer, "/A/B", "values", "float[]", UsdNumberArray( CUsdValue::SCALAR_FLOAT, 40, 0.5, 0.5 ) );
            UsdAddAttribute( layer, "/A/B", "ints", "int[]", UsdNumberArray( CUsdValue::SCALAR_INT, 40, 3, 7 ) );
            UsdAddAttribute( layer, "/A/B", "p", "float3", UsdVector( CUsdValue::SCALAR_FLOAT, 3, 1.5, 2, 3 ) );
            UsdAddAttribute( layer, "/A/B", "name", "string", UsdString( "text" ) );
            CUsdValue samples;
            samples.SetTimeSamples();
            samples.AddTimeSample( 1, UsdReal( CUsdValue::SCALAR_DOUBLE, 1.5 ) );
            samples.AddTimeSample( 2, UsdReal( CUsdValue::SCALAR_DOUBLE, 2.5 ) );
            layer.GetOrAddSpec( CUsdPath( "/A/B.values" ), CUsdSpec::SPECTYPE_ATTRIBUTE ).SetField( "timeSamples", samples );
            CTestCrateWriter writer;
            writer.SetVersion( versionMinors[ v ], 0 );
            TByteVector good;
            CORE::CString error;
            ASSERT_TRUE( writer.Write( layer, good, error ) );
            for ( size_t at=0; at<good.size(); ++at )
            {
                const UInt8 changes[] = { 0xFF, 0x01 };
                for ( size_t c=0; c<2; ++c )
                {
                    TByteVector bytes = good;
                    bytes[ at ] ^= changes[ c ];
                    ++reads;
                    if ( !ReadsCrate( bytes, error ) )
                        ++refused;
                }
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "assetpluginUSD tests: " << CORE::UInt32ToString( reads ) << " damaged files read, " << CORE::UInt32ToString( refused ) << " refused" );
        ASSERT_TRUE( reads > 1000 && refused > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
