/*
 *  assetpluginUNREAL_TestApp: Tests of the Cascade reader and the distributions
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

#include <math.h>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDISTRIBUTION_H
#include "assetpluginUNREAL_CUnrealDistribution.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDISTRIBUTION_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDISTRIBUTION_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADEREADER_H
#include "assetpluginUNREAL_CUnrealCascadeReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADEREADER_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#include "TestUnrealWriter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H ? */

#include "TestUnrealCascade.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------*/

static bool
Near( Float64 a, Float64 b, Float64 tolerance )
{
    return fabs( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

static CTestType
T( const char* name )
{
    return CTestType( name );
}

static CTestType
T( const char* name, const CTestType& a )
{
    return CTestType( name, a );
}

/*-------------------------------------------------------------------------*/

static void
WriteFloatProperty( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, double value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "FloatProperty" ) );
    b.F32( (Float32) value );
    p.End( o );
}

static void
WriteByteProperty( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, UInt8 value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ByteProperty" ) );
    b.U8( value );
    p.End( o );
}

static void
WriteBoolProperty( CTestPropertyWriter& p, const char* name, bool value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "BoolProperty" ), value );
    p.End( o );
}

static void
WriteIntProperty( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "IntProperty" ) );
    b.I32( value );
    p.End( o );
}

static void
WriteObjectProperty( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 reference )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ObjectProperty" ) );
    b.I32( reference );
    p.End( o );
}

static void
WriteObjectArray( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 a, Int32 c = 0, Int32 d = 0, Int32 e = 0 )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ArrayProperty", T( "ObjectProperty" ) ) );
    const Int32 values[ 4 ] = { a, c, d, e };
    Int32 count = 1;
    if ( c > 0 ) count = 2;
    if ( d > 0 ) count = 3;
    if ( e > 0 ) count = 4;
    b.I32( count );
    for ( Int32 i=0; i<count; ++i )
        b.I32( values[ i ] );
    p.End( o );
}

static void
WriteNameProperty( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const char* value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "NameProperty" ) );
    b.U32( package.names.Index( value ) );
    b.I32( 0 );
    p.End( o );
}

static void
WriteEnumProperty( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const char* enumName, const char* value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ByteProperty", T( enumName ) ) );
    package.names.WriteName( b, value );
    p.End( o );
}

static void
WriteVec( CTestByteWriter& b, bool wide, double x, double y, double z )
{
    if ( wide ) { b.F64( x ); b.F64( y ); b.F64( z ); }
    else { b.F32( (Float32) x ); b.F32( (Float32) y ); b.F32( (Float32) z ); }
}

static void
WriteVectorProperty( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b, const char* name, double x, double y, double z )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "Vector" ), false, 0, p.IsNewLayout() );
    WriteVec( b, package.ue5 >= UE5_LARGE_WORLD_COORDINATES, x, y, z );
    p.End( o );
}

static void
WriteVector2DProperty( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b, const char* name, double x, double y )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "Vector2D" ), false, 0, p.IsNewLayout() );
    if ( package.ue5 >= UE5_LARGE_WORLD_COORDINATES ) { b.F64( x ); b.F64( y ); }
    else { b.F32( (Float32) x ); b.F32( (Float32) y ); }
    p.End( o );
}

/*-------------------------------------------------------------------------*/

struct SElementArray
{
    CTestPropertyWriter::SOpen outer;
    CTestPropertyWriter::SOpen inner;
    bool classic;
};

static SElementArray
BeginElements( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const char* structName, UInt32 count )
{
    SElementArray array;
    array.classic = !p.IsNewLayout();
    array.outer = p.Begin( name, T( "ArrayProperty", StructType( structName ) ) );
    b.I32( (Int32) count );
    if ( array.classic )
        array.inner = p.BeginInnerStructTag( name, structName );
    return array;
}

static void
EndElements( CTestPropertyWriter& p, SElementArray& array )
{
    if ( array.classic )
        p.End( array.inner );
    p.End( array.outer );
}

/*-------------------------------------------------------------------------*/

enum EPointLayout
{
    POINT_FLOAT = 0,
    POINT_VECTOR2D,
    POINT_VECTOR,
    POINT_TWOVECTORS
};

struct SPointSpec
{
    double time;
    double out[ 6 ];
    double arrive[ 6 ];
    double leave[ 6 ];
    const char* mode;
};

static SPointSpec
MakePoint( double time, double value, double arrive, double leave, const char* mode )
{
    SPointSpec point;
    point.time = time;
    point.mode = mode;
    for ( int c=0; c<6; ++c )
    {
        point.out[ c ] = value;
        point.arrive[ c ] = arrive;
        point.leave[ c ] = leave;
    }
    return point;
}

static void
WritePointValue( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b, EPointLayout layout, const char* name, const double v[ 6 ] )
{
    switch ( layout )
    {
        case POINT_FLOAT: WriteFloatProperty( p, b, name, v[ 0 ] ); break;
        case POINT_VECTOR2D: WriteVector2DProperty( package, p, b, name, v[ 0 ], v[ 1 ] ); break;
        case POINT_VECTOR: WriteVectorProperty( package, p, b, name, v[ 0 ], v[ 1 ], v[ 2 ] ); break;
        default:
        {
            CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "TwoVectors" ) );
            WriteVectorProperty( package, p, b, "v1", v[ 0 ], v[ 1 ], v[ 2 ] );
            WriteVectorProperty( package, p, b, "v2", v[ 3 ], v[ 4 ], v[ 5 ] );
            p.None();
            p.End( o );
            break;
        }
    }
}

/** The property ConstantCurve of a distribution: an interpolation curve of the layout with the points */
static void
WriteConstantCurve( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b, EPointLayout layout, const SPointSpec* points, UInt32 count )
{
    static const char* const curveNames[] = { "InterpCurveFloat", "InterpCurveVector2D", "InterpCurveVector", "InterpCurveTwoVectors" };
    static const char* const pointNames[] = { "InterpCurvePointFloat", "InterpCurvePointVector2D", "InterpCurvePointVector", "InterpCurvePointTwoVectors" };
    CTestPropertyWriter::SOpen curve = p.Begin( "ConstantCurve", StructType( curveNames[ layout ] ) );
    SElementArray array = BeginElements( p, b, "Points", pointNames[ layout ], count );
    for ( UInt32 i=0; i<count; ++i )
    {
        WriteFloatProperty( p, b, "InVal", points[ i ].time );
        WritePointValue( package, p, b, layout, "OutVal", points[ i ].out );
        WritePointValue( package, p, b, layout, "ArriveTangent", points[ i ].arrive );
        WritePointValue( package, p, b, layout, "LeaveTangent", points[ i ].leave );
        WriteEnumProperty( package, p, b, "InterpMode", "EInterpCurveMode", points[ i ].mode );
        p.None();
    }
    EndElements( p, array );
    p.None();
    p.End( curve );
}

/*-------------------------------------------------------------------------*/

typedef void ( *TBodyWriter )( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b );

/** The distribution at export 0 (when distributionBody is set) and an owner at export 1 with the property Value, a raw distribution that refers to it */
static void
BuildDistributionPackage( Int32 legacy, Int32 ue4, Int32 ue5, const char* distributionClass, const char* rawStruct, TBodyWriter distributionBody, TBodyWriter rawBody, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( legacy, ue4, ue5 );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 distributionImport = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, distributionClass );
    const Int32 ownerImport = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleLifetime" );

    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        if ( GUCEF_NULL != distributionBody )
            distributionBody( writer, p, body );
        p.None();
        writer.AddExport( distributionImport, 0, "Distribution_0", body );
    }
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen raw = p.Begin( "Value", StructType( rawStruct ) );
        if ( GUCEF_NULL != distributionBody )
            WriteObjectProperty( p, body, "Distribution", 1 );
        if ( GUCEF_NULL != rawBody )
            rawBody( writer, p, body );
        p.None();
        p.End( raw );
        p.None();
        writer.AddExport( ownerImport, 0, "Lifetime_0", body );
    }
    writer.Build( bytes );
}

static bool
OpenBytes( CUnrealPackage& package, const GUCEF::vector< UInt8 >& bytes, const char* name )
{
    return !bytes.empty() && package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), name );
}

/*-------------------------------------------------------------------------*/

struct SForm
{
    Int32 legacy;
    Int32 ue4;
    Int32 ue5;
};

static const SForm Forms[] = { { -7, 517, 0 }, { -9, 522, 1012 } };
static const UInt32 FormCount = 2;

/** Reads the float distribution of a fixture package; the result of ReadFloat is returned */
static bool
ReadFloatFixture( const SForm& form, const char* distributionClass, TBodyWriter distributionBody, TBodyWriter rawBody, CAssetParticleCurve& curve, CORE::CString& note )
{
    GUCEF::vector< UInt8 > bytes;
    BuildDistributionPackage( form.legacy, form.ue4, form.ue5, distributionClass, "RawDistributionFloat", distributionBody, rawBody, bytes );
    CUnrealPackage package;
    if ( !OpenBytes( package, bytes, "distribution" ) )
        return false;
    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* node = cache.Get( package, 1 );
    if ( GUCEF_NULL == node )
        return false;
    return CUnrealDistribution::ReadFloat( package, cache, CUnrealObjectProperties( *node ), "Value", curve, note );
}

static bool
ReadVectorFixture( const SForm& form, const char* distributionClass, TBodyWriter distributionBody, TBodyWriter rawBody, CAssetParticleCurve curves[ 3 ], CORE::CString& note )
{
    GUCEF::vector< UInt8 > bytes;
    BuildDistributionPackage( form.legacy, form.ue4, form.ue5, distributionClass, "RawDistributionVector", distributionBody, rawBody, bytes );
    CUnrealPackage package;
    if ( !OpenBytes( package, bytes, "distribution" ) )
        return false;
    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* node = cache.Get( package, 1 );
    if ( GUCEF_NULL == node )
        return false;
    return CUnrealDistribution::ReadVector( package, cache, CUnrealObjectProperties( *node ), "Value", curves, note );
}

/*-------------------------------------------------------------------------*/

static void
BodyFloatConstant( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b )
{
    WriteFloatProperty( p, b, "Constant", 2.5 );
}

static void
BodyFloatUniform( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b )
{
    WriteFloatProperty( p, b, "Min", 1.0 );
    WriteFloatProperty( p, b, "Max", 3.0 );
}

static void
BodyFloatLinearCurve( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b )
{
    SPointSpec points[ 2 ] = { MakePoint( 0.0, 0.0, 0.0, 0.0, "CIM_Linear" ), MakePoint( 1.0, 10.0, 0.0, 0.0, "CIM_Linear" ) };
    WriteConstantCurve( package, p, b, POINT_FLOAT, points, 2 );
}

static void
BodyFloatStepCurve( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b )
{
    SPointSpec points[ 2 ] = { MakePoint( 0.0, 1.0, 0.0, 0.0, "CIM_Constant" ), MakePoint( 1.0, 5.0, 0.0, 0.0, "CIM_Constant" ) };
    WriteConstantCurve( package, p, b, POINT_FLOAT, points, 2 );
}

static void
BodyFloatAutoCurve( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b )
{
    SPointSpec points[ 2 ] = { MakePoint( 0.0, 0.0, 10.0, 10.0, "CIM_CurveAuto" ), MakePoint( 1.0, 10.0, 10.0, 10.0, "CIM_CurveAuto" ) };
    WriteConstantCurve( package, p, b, POINT_FLOAT, points, 2 );
}

static void
BodyFloatUniformCurve( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b )
{
    SPointSpec points[ 2 ] = { MakePoint( 0.0, 0.0, 0.0, 0.0, "CIM_Linear" ), MakePoint( 1.0, 0.0, 0.0, 0.0, "CIM_Linear" ) };
    points[ 0 ].out[ 0 ] = 1.0; points[ 0 ].out[ 1 ] = 2.0;
    points[ 1 ].out[ 0 ] = 3.0; points[ 1 ].out[ 1 ] = 6.0;
    WriteConstantCurve( package, p, b, POINT_VECTOR2D, points, 2 );
}

static void
BodyFloatParameter( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b )
{
    WriteNameProperty( package, p, b, "ParameterName", "Intensity" );
    WriteFloatProperty( p, b, "Constant", 7.0 );
}

static void
BodyVectorUniform( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b )
{
    WriteVectorProperty( package, p, b, "Max", 4, 5, 6 );
    WriteVectorProperty( package, p, b, "Min", 1, 2, 3 );
}

static void
BodyVectorConstant( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b )
{
    WriteVectorProperty( package, p, b, "Constant", 1, 2, 3 );
}

static void
BodyVectorLockedConstant( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b )
{
    WriteVectorProperty( package, p, b, "Constant", 4, 2, 3 );
    WriteBoolProperty( p, "bLockAxes", true );
    WriteEnumProperty( package, p, b, "LockedAxes", "EDistributionVectorLockFlags", "EDVLF_XYZ" );
}

static void
BodyVectorCurve( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b )
{
    SPointSpec points[ 2 ] = { MakePoint( 0.0, 0.0, 0.0, 0.0, "CIM_Linear" ), MakePoint( 1.0, 0.0, 0.0, 0.0, "CIM_Linear" ) };
    points[ 0 ].out[ 0 ] = 0.0; points[ 0 ].out[ 1 ] = 1.0; points[ 0 ].out[ 2 ] = 2.0;
    points[ 1 ].out[ 0 ] = 10.0; points[ 1 ].out[ 1 ] = 1.0; points[ 1 ].out[ 2 ] = 4.0;
    WriteConstantCurve( package, p, b, POINT_VECTOR, points, 2 );
}

static void
BodyVectorUniformCurve( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b )
{
    SPointSpec points[ 2 ] = { MakePoint( 0.0, 0.0, 0.0, 0.0, "CIM_Linear" ), MakePoint( 1.0, 0.0, 0.0, 0.0, "CIM_Linear" ) };
    for ( int c=0; c<3; ++c )
    {
        points[ 0 ].out[ c ] = c; points[ 0 ].out[ 3 + c ] = c + 10;
        points[ 1 ].out[ c ] = c + 20; points[ 1 ].out[ 3 + c ] = c + 30;
    }
    WriteConstantCurve( package, p, b, POINT_TWOVECTORS, points, 2 );
}

/** The lookup table of three entries: 0, 5, 10 over a time scale of 2 */
static void
RawTable( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b )
{
    CTestPropertyWriter::SOpen table = p.Begin( "Table", StructType( "DistributionLookupTable" ) );
    WriteByteProperty( p, b, "Op", 0 );
    WriteByteProperty( p, b, "EntryCount", 3 );
    WriteByteProperty( p, b, "EntryStride", 1 );
    WriteFloatProperty( p, b, "TimeScale", 2.0 );
    CTestPropertyWriter::SOpen values = p.Begin( "Values", T( "ArrayProperty", T( "FloatProperty" ) ) );
    b.I32( 3 ); b.F32( 0.0f ); b.F32( 5.0f ); b.F32( 10.0f );
    p.End( values );
    p.None();
    p.End( table );
}

/** The lookup table of two entries of a lower and an upper value (op random, stride 2, sub stride 1) */
static void
RawRandomTable( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b )
{
    CTestPropertyWriter::SOpen table = p.Begin( "Table", StructType( "DistributionLookupTable" ) );
    WriteByteProperty( p, b, "Op", 1 );
    WriteByteProperty( p, b, "EntryCount", 2 );
    WriteByteProperty( p, b, "EntryStride", 2 );
    WriteByteProperty( p, b, "SubEntryStride", 1 );
    WriteFloatProperty( p, b, "TimeScale", 1.0 );
    CTestPropertyWriter::SOpen values = p.Begin( "Values", T( "ArrayProperty", T( "FloatProperty" ) ) );
    b.I32( 4 ); b.F32( 1.0f ); b.F32( 2.0f ); b.F32( 3.0f ); b.F32( 4.0f );
    p.End( values );
    p.None();
    p.End( table );
}

/** A table of 300 floats: more than the elements that are read one by one */
static void
RawLongTable( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b )
{
    CTestPropertyWriter::SOpen table = p.Begin( "Table", StructType( "DistributionLookupTable" ) );
    WriteByteProperty( p, b, "EntryCount", 255 );
    WriteByteProperty( p, b, "EntryStride", 1 );
    WriteFloatProperty( p, b, "TimeScale", 254.0 );
    CTestPropertyWriter::SOpen values = p.Begin( "Values", T( "ArrayProperty", T( "FloatProperty" ) ) );
    b.I32( 300 );
    for ( UInt32 v=0; v<300; ++v )
        b.F32( (Float32) v );
    p.End( values );
    p.None();
    p.End( table );
}

/*-------------------------------------------------------------------------*/

static bool
HasNote( const CORE::CString& note, const char* text )
{
    return note.HasSubstr( text ) >= 0;
}

/*-------------------------------------------------------------------------*/

/** The particle system fixture: two emitters, the second one with its level 0 disabled */
static void
BuildSystemPackage( const SForm& form, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( form.legacy, form.ue4, form.ue5 );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 lifetimeClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleLifetime" );
    const Int32 sizeClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleSize" );
    const Int32 colorClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleColorOverLife" );
    const Int32 requiredClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleRequired" );
    const Int32 spawnClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleSpawn" );
    const Int32 levelClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleLODLevel" );
    const Int32 emitterClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleSpriteEmitter" );
    const Int32 systemClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleSystem" );

    // export 0: Lifetime (spawn module)
    {
        CTestByteWriter body; writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteBoolProperty( p, "bSpawnModule", true );
        p.None();
        writer.AddExport( lifetimeClass, 0, "ParticleModuleLifetime_0", body );
    }
    // export 1: Size (spawn module)
    {
        CTestByteWriter body; writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteBoolProperty( p, "bSpawnModule", true );
        p.None();
        writer.AddExport( sizeClass, 0, "ParticleModuleSize_0", body );
    }
    // export 2: ColorOverLife (update module, disabled)
    {
        CTestByteWriter body; writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteBoolProperty( p, "bEnabled", false );
        WriteBoolProperty( p, "bUpdateModule", true );
        p.None();
        writer.AddExport( colorClass, 0, "ParticleModuleColorOverLife_0", body );
    }
    // export 3: Required, export 4: Spawn
    {
        CTestByteWriter body; writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        p.None();
        writer.AddExport( requiredClass, 0, "ParticleModuleRequired_0", body );
    }
    {
        CTestByteWriter body; writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        p.None();
        writer.AddExport( spawnClass, 0, "ParticleModuleSpawn_0", body );
    }
    // export 5: level 0 of the first emitter; the spawn module is also in the list of modules, as the engine lists it
    {
        CTestByteWriter body; writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteIntProperty( p, body, "Level", 0 );
        WriteObjectProperty( p, body, "RequiredModule", 4 );
        WriteObjectProperty( p, body, "SpawnModule", 5 );
        WriteObjectArray( p, body, "Modules", 5, 1, 2, 3 );
        p.None();
        writer.AddExport( levelClass, 0, "ParticleLODLevel_0", body );
    }
    // export 6: the first emitter
    {
        CTestByteWriter body; writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteNameProperty( writer, p, body, "EmitterName", "Sparks" );
        WriteObjectArray( p, body, "LODLevels", 6 );
        p.None();
        writer.AddExport( emitterClass, 0, "ParticleSpriteEmitter_0", body );
    }
    // export 7: level 0 of the second emitter, disabled
    {
        CTestByteWriter body; writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteIntProperty( p, body, "Level", 0 );
        WriteBoolProperty( p, "bEnabled", false );
        WriteObjectProperty( p, body, "RequiredModule", 4 );
        WriteObjectProperty( p, body, "SpawnModule", 5 );
        p.None();
        writer.AddExport( levelClass, 0, "ParticleLODLevel_1", body );
    }
    // export 8: the second emitter
    {
        CTestByteWriter body; writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteNameProperty( writer, p, body, "EmitterName", "Smoke" );
        WriteObjectArray( p, body, "LODLevels", 8 );
        p.None();
        writer.AddExport( emitterClass, 0, "ParticleSpriteEmitter_1", body );
    }
    // export 9: the system
    {
        CTestByteWriter body; writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteObjectArray( p, body, "Emitters", 7, 9 );
        WriteFloatProperty( p, body, "WarmupTime", 1.5 );
        WriteFloatProperty( p, body, "UpdateTime_FPS", 30.0 );
        WriteFloatProperty( p, body, "Delay", 0.25 );
        WriteBoolProperty( p, "bUseFixedRelativeBoundingBox", true );
        {
            const bool wide = writer.ue5 >= UE5_LARGE_WORLD_COORDINATES;
            CTestPropertyWriter::SOpen box = p.Begin( "FixedRelativeBoundingBox", StructType( "Box" ), false, 0, p.IsNewLayout() );
            WriteVec( body, wide, -1, -2, -3 );
            WriteVec( body, wide, 4, 5, 6 );
            body.U8( 1 );
            p.End( box );
        }
        p.None();
        writer.AddExport( systemClass, 0, "PS_Test", body );
    }
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealCascadeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Cascade" );

    GUCEF_TESTFW_TESTCASE( "Cascade: a constant float distribution is a constant" )
    try
    {
        for ( UInt32 f=0; f<FormCount; ++f )
        {
            CAssetParticleCurve curve;
            CORE::CString note;
            ASSERT_TRUE( ReadFloatFixture( Forms[ f ], "DistributionFloatConstant", BodyFloatConstant, GUCEF_NULL, curve, note ) );
            ASSERT_TRUE( PARTICLEVALUE_CONSTANT == curve.mode && Near( curve.minimum, 2.5, 1e-6 ) );
            ASSERT_TRUE( note.IsNULLOrEmpty() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cascade: a uniform float distribution is random between its two values" )
    try
    {
        for ( UInt32 f=0; f<FormCount; ++f )
        {
            CAssetParticleCurve curve;
            CORE::CString note;
            ASSERT_TRUE( ReadFloatFixture( Forms[ f ], "DistributionFloatUniform", BodyFloatUniform, GUCEF_NULL, curve, note ) );
            ASSERT_TRUE( PARTICLEVALUE_RANDOMBETWEENCONSTANTS == curve.mode );
            ASSERT_TRUE( Near( curve.minimum, 1.0, 1e-6 ) && Near( curve.maximum, 3.0, 1e-6 ) );
            ASSERT_TRUE( Near( curve.Evaluate( 0.0f, 0.0f ), 1.0, 1e-6 ) && Near( curve.Evaluate( 0.0f, 1.0f ), 3.0, 1e-6 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cascade: a linear constant curve gives the keys with the slope of the segment" )
    try
    {
        for ( UInt32 f=0; f<FormCount; ++f )
        {
            CAssetParticleCurve curve;
            CORE::CString note;
            ASSERT_TRUE( ReadFloatFixture( Forms[ f ], "DistributionFloatConstantCurve", BodyFloatLinearCurve, GUCEF_NULL, curve, note ) );
            ASSERT_TRUE( PARTICLEVALUE_CURVE == curve.mode && 2 == curve.curveMax.size() );
            ASSERT_TRUE( Near( curve.curveMax[ 0 ].time, 0.0, 1e-6 ) && Near( curve.curveMax[ 0 ].value, 0.0, 1e-6 ) );
            ASSERT_TRUE( Near( curve.curveMax[ 1 ].time, 1.0, 1e-6 ) && Near( curve.curveMax[ 1 ].value, 10.0, 1e-6 ) );
            ASSERT_TRUE( Near( curve.curveMax[ 0 ].outTangent, 10.0, 1e-5 ) && Near( curve.curveMax[ 1 ].inTangent, 10.0, 1e-5 ) );
            ASSERT_TRUE( Near( curve.Evaluate( 0.5f, 0.0f ), 5.0, 1e-4 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cascade: the constant interpolation mode is a step" )
    try
    {
        CAssetParticleCurve curve;
        CORE::CString note;
        ASSERT_TRUE( ReadFloatFixture( Forms[ 1 ], "DistributionFloatConstantCurve", BodyFloatStepCurve, GUCEF_NULL, curve, note ) );
        ASSERT_TRUE( PARTICLEVALUE_CURVE == curve.mode && 2 == curve.curveMax.size() );
        ASSERT_TRUE( curve.curveMax[ 0 ].outTangent > 1.0e30f );
        ASSERT_TRUE( Near( curve.Evaluate( 0.5f, 0.0f ), 1.0, 1e-4 ) );
        ASSERT_TRUE( Near( curve.Evaluate( 1.0f, 0.0f ), 5.0, 1e-4 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cascade: the tangents of an automatic key are the stored tangents" )
    try
    {
        CAssetParticleCurve curve;
        CORE::CString note;
        ASSERT_TRUE( ReadFloatFixture( Forms[ 1 ], "DistributionFloatConstantCurve", BodyFloatAutoCurve, GUCEF_NULL, curve, note ) );
        ASSERT_TRUE( 2 == curve.curveMax.size() );
        ASSERT_TRUE( Near( curve.curveMax[ 0 ].outTangent, 10.0, 1e-6 ) && Near( curve.curveMax[ 1 ].inTangent, 10.0, 1e-6 ) );
        ASSERT_TRUE( Near( curve.curveMax[ 0 ].inTangent, 10.0, 1e-6 ) && Near( curve.curveMax[ 1 ].outTangent, 10.0, 1e-6 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cascade: a uniform curve is random between a lower and an upper curve" )
    try
    {
        for ( UInt32 f=0; f<FormCount; ++f )
        {
            CAssetParticleCurve curve;
            CORE::CString note;
            ASSERT_TRUE( ReadFloatFixture( Forms[ f ], "DistributionFloatUniformCurve", BodyFloatUniformCurve, GUCEF_NULL, curve, note ) );
            ASSERT_TRUE( PARTICLEVALUE_RANDOMBETWEENCURVES == curve.mode );
            ASSERT_TRUE( Near( curve.Evaluate( 0.0f, 0.0f ), 1.0, 1e-4 ) && Near( curve.Evaluate( 0.0f, 1.0f ), 2.0, 1e-4 ) );
            ASSERT_TRUE( Near( curve.Evaluate( 1.0f, 0.0f ), 3.0, 1e-4 ) && Near( curve.Evaluate( 1.0f, 1.0f ), 6.0, 1e-4 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cascade: a particle parameter distribution gives its default value and a note" )
    try
    {
        CAssetParticleCurve curve;
        CORE::CString note;
        ASSERT_TRUE( ReadFloatFixture( Forms[ 1 ], "DistributionFloatParticleParameter", BodyFloatParameter, GUCEF_NULL, curve, note ) );
        ASSERT_TRUE( PARTICLEVALUE_CONSTANT == curve.mode && Near( curve.minimum, 7.0, 1e-6 ) );
        ASSERT_TRUE( HasNote( note, "Intensity" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cascade: a uniform vector is three random between curves" )
    try
    {
        for ( UInt32 f=0; f<FormCount; ++f )
        {
            CAssetParticleCurve curves[ 3 ];
            CORE::CString note;
            ASSERT_TRUE( ReadVectorFixture( Forms[ f ], "DistributionVectorUniform", BodyVectorUniform, GUCEF_NULL, curves, note ) );
            for ( UInt32 c=0; c<3; ++c )
            {
                ASSERT_TRUE( PARTICLEVALUE_RANDOMBETWEENCONSTANTS == curves[ c ].mode );
                ASSERT_TRUE( Near( curves[ c ].minimum, 1.0 + c, 1e-6 ) && Near( curves[ c ].maximum, 4.0 + c, 1e-6 ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cascade: a constant vector gives a constant per axis, locked axes follow the first" )
    try
    {
        for ( UInt32 f=0; f<FormCount; ++f )
        {
            CAssetParticleCurve curves[ 3 ];
            CORE::CString note;
            ASSERT_TRUE( ReadVectorFixture( Forms[ f ], "DistributionVectorConstant", BodyVectorConstant, GUCEF_NULL, curves, note ) );
            ASSERT_TRUE( Near( curves[ 0 ].minimum, 1.0, 1e-6 ) && Near( curves[ 1 ].minimum, 2.0, 1e-6 ) && Near( curves[ 2 ].minimum, 3.0, 1e-6 ) );
            ASSERT_TRUE( ReadVectorFixture( Forms[ f ], "DistributionVectorConstant", BodyVectorLockedConstant, GUCEF_NULL, curves, note ) );
            ASSERT_TRUE( Near( curves[ 0 ].minimum, 4.0, 1e-6 ) && Near( curves[ 1 ].minimum, 4.0, 1e-6 ) && Near( curves[ 2 ].minimum, 4.0, 1e-6 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cascade: vector curves give a curve per axis, an axis that does not change is a constant" )
    try
    {
        for ( UInt32 f=0; f<FormCount; ++f )
        {
            CAssetParticleCurve curves[ 3 ];
            CORE::CString note;
            ASSERT_TRUE( ReadVectorFixture( Forms[ f ], "DistributionVectorConstantCurve", BodyVectorCurve, GUCEF_NULL, curves, note ) );
            ASSERT_TRUE( PARTICLEVALUE_CURVE == curves[ 0 ].mode && Near( curves[ 0 ].Evaluate( 0.5f, 0.0f ), 5.0, 1e-4 ) );
            ASSERT_TRUE( PARTICLEVALUE_CURVE == curves[ 2 ].mode && Near( curves[ 2 ].Evaluate( 0.5f, 0.0f ), 3.0, 1e-4 ) );
            ASSERT_TRUE( Near( curves[ 1 ].Evaluate( 0.5f, 0.0f ), 1.0, 1e-4 ) );
            ASSERT_TRUE( ReadVectorFixture( Forms[ f ], "DistributionVectorUniformCurve", BodyVectorUniformCurve, GUCEF_NULL, curves, note ) );
            ASSERT_TRUE( PARTICLEVALUE_RANDOMBETWEENCURVES == curves[ 1 ].mode );
            ASSERT_TRUE( Near( curves[ 1 ].Evaluate( 0.0f, 0.0f ), 1.0, 1e-4 ) && Near( curves[ 1 ].Evaluate( 0.0f, 1.0f ), 11.0, 1e-4 ) );
            ASSERT_TRUE( Near( curves[ 2 ].Evaluate( 1.0f, 0.0f ), 22.0, 1e-4 ) && Near( curves[ 2 ].Evaluate( 1.0f, 1.0f ), 32.0, 1e-4 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cascade: without a distribution object the table gives the curve and a note" )
    try
    {
        for ( UInt32 f=0; f<FormCount; ++f )
        {
            CAssetParticleCurve curve;
            CORE::CString note;
            ASSERT_TRUE( ReadFloatFixture( Forms[ f ], "DistributionFloatConstant", GUCEF_NULL, RawTable, curve, note ) );
            ASSERT_TRUE( PARTICLEVALUE_CURVE == curve.mode && 3 == curve.curveMax.size() );
            ASSERT_TRUE( Near( curve.curveMax[ 0 ].time, 0.0, 1e-6 ) && Near( curve.curveMax[ 1 ].time, 0.5, 1e-6 ) && Near( curve.curveMax[ 2 ].time, 1.0, 1e-6 ) );
            ASSERT_TRUE( Near( curve.curveMax[ 0 ].value, 0.0, 1e-6 ) && Near( curve.curveMax[ 1 ].value, 5.0, 1e-6 ) && Near( curve.curveMax[ 2 ].value, 10.0, 1e-6 ) );
            ASSERT_TRUE( Near( curve.Evaluate( 0.25f, 0.0f ), 2.5, 1e-4 ) );
            ASSERT_TRUE( HasNote( note, "lookup table" ) );

            ASSERT_TRUE( ReadFloatFixture( Forms[ f ], "DistributionFloatConstant", GUCEF_NULL, RawRandomTable, curve, note ) );
            ASSERT_TRUE( PARTICLEVALUE_RANDOMBETWEENCURVES == curve.mode );
            ASSERT_TRUE( Near( curve.Evaluate( 0.0f, 0.0f ), 1.0, 1e-4 ) && Near( curve.Evaluate( 0.0f, 1.0f ), 2.0, 1e-4 ) );
            ASSERT_TRUE( Near( curve.Evaluate( 1.0f, 0.0f ), 3.0, 1e-4 ) && Near( curve.Evaluate( 1.0f, 1.0f ), 4.0, 1e-4 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cascade: a table of more than 256 values is read from its packed block" )
    try
    {
        for ( UInt32 f=0; f<FormCount; ++f )
        {
            CAssetParticleCurve curve;
            CORE::CString note;
            ASSERT_TRUE( ReadFloatFixture( Forms[ f ], "DistributionFloatConstant", GUCEF_NULL, RawLongTable, curve, note ) );
            ASSERT_TRUE( PARTICLEVALUE_CURVE == curve.mode && 255 == curve.curveMax.size() );
            ASSERT_TRUE( Near( curve.curveMax[ 254 ].value, 254.0, 1e-4 ) && Near( curve.curveMax[ 254 ].time, 1.0, 1e-5 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cascade: a property that is not written gives false without a note, a distribution of the wrong kind gives a note" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildDistributionPackage( -9, 522, 1012, "DistributionFloatConstant", "RawDistributionFloat", BodyFloatConstant, GUCEF_NULL, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( OpenBytes( package, bytes, "distribution" ) );
        CUnrealExportPropertyCache cache;
        const CORE::CDataNode* node = cache.Get( package, 1 );
        ASSERT_TRUE( GUCEF_NULL != node );
        const CUnrealObjectProperties owner( *node );
        CAssetParticleCurve curve( 9.0f );
        CAssetParticleCurve curves[ 3 ];
        CORE::CString note( "stale" );
        ASSERT_FALSE( CUnrealDistribution::ReadFloat( package, cache, owner, "Missing", curve, note ) );
        ASSERT_TRUE( note.IsNULLOrEmpty() && Near( curve.minimum, 9.0, 1e-6 ) );
        ASSERT_FALSE( CUnrealDistribution::ReadVector( package, cache, owner, "Value", curves, note ) );
        ASSERT_TRUE( HasNote( note, "not a vector distribution" ) );
        ASSERT_TRUE( CUnrealDistribution::ReadFloat( package, cache, owner, "Value", curve, note ) );
        ASSERT_TRUE( Near( curve.minimum, 2.5, 1e-6 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cascade: a particle system gives its emitters with the modules of level 0" )
    try
    {
        for ( UInt32 f=0; f<FormCount; ++f )
        {
            GUCEF::vector< UInt8 > bytes;
            BuildSystemPackage( Forms[ f ], bytes );
            CUnrealPackage package;
            ASSERT_TRUE( OpenBytes( package, bytes, "system" ) );

            CUnrealCascadeReader reader;
            CUnrealCascade cascade;
            ASSERT_TRUE( reader.Read( package, 9, cascade ) );
            ASSERT_TRUE( cascade.name == "PS_Test" );
            ASSERT_TRUE( Near( cascade.warmupTime, 1.5, 1e-6 ) && Near( cascade.updateFps, 30.0, 1e-6 ) && Near( cascade.delay, 0.25, 1e-6 ) );
            ASSERT_TRUE( cascade.hasFixedBounds );
            ASSERT_TRUE( Near( cascade.fixedBoundsMin[ 0 ], -1.0, 1e-6 ) && Near( cascade.fixedBoundsMin[ 2 ], -3.0, 1e-6 ) );
            ASSERT_TRUE( Near( cascade.fixedBoundsMax[ 0 ], 4.0, 1e-6 ) && Near( cascade.fixedBoundsMax[ 2 ], 6.0, 1e-6 ) );
            ASSERT_TRUE( 2 == cascade.emitters.size() );

            const CUnrealCascade::SEmitter& sparks = cascade.emitters[ 0 ];
            ASSERT_TRUE( sparks.name == "Sparks" && 6 == sparks.exportIndex && sparks.enabled );
            ASSERT_TRUE( 3 == sparks.requiredExport && 4 == sparks.spawnExport && -1 == sparks.typeDataExport && sparks.typeDataClass.IsNULLOrEmpty() );
            ASSERT_TRUE( 3 == sparks.modules.size() );
            ASSERT_TRUE( sparks.modules[ 0 ].className == "ParticleModuleLifetime" && 0 == sparks.modules[ 0 ].exportIndex );
            ASSERT_TRUE( sparks.modules[ 0 ].enabled && sparks.modules[ 0 ].spawn && !sparks.modules[ 0 ].update );
            ASSERT_TRUE( sparks.modules[ 1 ].className == "ParticleModuleSize" && sparks.modules[ 1 ].enabled && sparks.modules[ 1 ].spawn );
            ASSERT_TRUE( sparks.modules[ 2 ].className == "ParticleModuleColorOverLife" );
            ASSERT_TRUE( !sparks.modules[ 2 ].enabled && !sparks.modules[ 2 ].spawn && sparks.modules[ 2 ].update );

            // the disabled level of the second emitter is reported and disables the emitter
            const CUnrealCascade::SEmitter& smoke = cascade.emitters[ 1 ];
            ASSERT_TRUE( smoke.name == "Smoke" && !smoke.enabled );
            bool reported = false;
            for ( size_t n=0; n<reader.GetNotes().size(); ++n )
                if ( HasNote( reader.GetNotes()[ n ], "is disabled" ) && HasNote( reader.GetNotes()[ n ], "Smoke" ) )
                    reported = true;
            ASSERT_TRUE( reported );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Cascade: an export that is not a particle system, or not there, is refused with an error" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildSystemPackage( Forms[ 1 ], bytes );
        CUnrealPackage package;
        ASSERT_TRUE( OpenBytes( package, bytes, "system" ) );
        CUnrealCascadeReader reader;
        CUnrealCascade cascade;
        ASSERT_FALSE( reader.Read( package, 0, cascade ) );
        ASSERT_TRUE( HasNote( reader.GetError(), "ParticleSystem" ) );
        ASSERT_FALSE( reader.Read( package, 99, cascade ) );
        ASSERT_FALSE( reader.GetError().IsNULLOrEmpty() );
        ASSERT_TRUE( cascade.emitters.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
