/*
 *  assetpluginUNREAL_TestApp: Tests of the Cascade converter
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADEREADER_H
#include "assetpluginUNREAL_CUnrealCascadeReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADECONVERTER_H
#include "assetpluginUNREAL_CUnrealCascadeConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCASCADECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#include "TestUnrealWriter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H ? */

#include "TestUnrealCascadeConverter.h"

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
WriteIntProperty( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "IntProperty" ) );
    b.I32( value );
    p.End( o );
}

static void
WriteBoolProperty( CTestPropertyWriter& p, const char* name, bool value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "BoolProperty" ), value );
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
WriteObjectArray( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const Int32* values, Int32 count )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ArrayProperty", T( "ObjectProperty" ) ) );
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

/** A raw distribution property that refers to the distribution export 'reference' */
static void
WriteRaw( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const char* rawStruct, Int32 reference )
{
    CTestPropertyWriter::SOpen raw = p.Begin( name, StructType( rawStruct ) );
    WriteObjectProperty( p, b, "Distribution", reference );
    p.None();
    p.End( raw );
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

/*-------------------------------------------------------------------------*/

/** The ConstantCurve of a vector distribution of two points: (1,0,0) at 0 and (0,0,1) at 1, linear */
static void
WriteColourCurve( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b )
{
    CTestPropertyWriter::SOpen curve = p.Begin( "ConstantCurve", StructType( "InterpCurveVector" ) );
    CTestPropertyWriter::SOpen points = p.Begin( "Points", T( "ArrayProperty", StructType( "InterpCurvePointVector" ) ) );
    b.I32( 2 );
    CTestPropertyWriter::SOpen inner;
    const bool classic = !p.IsNewLayout();
    if ( classic )
        inner = p.BeginInnerStructTag( "Points", "InterpCurvePointVector" );
    for ( UInt32 i=0; i<2; ++i )
    {
        WriteFloatProperty( p, b, "InVal", (double) i );
        WriteVectorProperty( package, p, b, "OutVal", 0 == i ? 1.0 : 0.0, 0.0, 0 == i ? 0.0 : 1.0 );
        WriteVectorProperty( package, p, b, "ArriveTangent", 0, 0, 0 );
        WriteVectorProperty( package, p, b, "LeaveTangent", 0, 0, 0 );
        WriteEnumProperty( package, p, b, "InterpMode", "EInterpCurveMode", "CIM_Linear" );
        p.None();
    }
    if ( classic )
        p.End( inner );
    p.End( points );
    p.None();
    p.End( curve );
}

/** The fixture: one emitter 'Sparks' with the modules of the brief and of the other mappings, a second emitter that is disabled */
static void
BuildSystemPackage( const SForm& form, bool secondEmitterOnly, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( form.legacy, form.ue4, form.ue5 );
    const bool wide = form.ue5 >= UE5_LARGE_WORLD_COORDINATES;
    (void) wide;
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 floatConstant = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "DistributionFloatConstant" );
    const Int32 floatUniform = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "DistributionFloatUniform" );
    const Int32 vectorConstant = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "DistributionVectorConstant" );
    const Int32 vectorCurve = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "DistributionVectorConstantCurve" );
    const Int32 lifetimeClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleLifetime" );
    const Int32 sizeClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleSize" );
    const Int32 colorClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleColorOverLife" );
    const Int32 rotationClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleRotation" );
    const Int32 velocityClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleVelocity" );
    const Int32 sphereClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleLocationPrimitiveSphere" );
    const Int32 accelerationClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleAccelerationConstant" );
    const Int32 lightClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleLight" );
    const Int32 dynamicClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleParameterDynamic" );
    const Int32 gpuClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleTypeDataGpu" );
    const Int32 requiredClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleRequired" );
    const Int32 spawnClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleSpawn" );
    const Int32 levelClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleLODLevel" );
    const Int32 emitterClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleSpriteEmitter" );
    const Int32 systemClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleSystem" );
    const Int32 materialPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/FX/M_Spark" );
    const Int32 materialImport = writer.AddImport( "/Script/Engine", "Material", materialPackage, "M_Spark" );

    // exports 0..3 and 9..11: the distributions
    #define BEGIN_BODY CTestByteWriter body; writer.BeginBody( body ); CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    { BEGIN_BODY WriteFloatProperty( p, body, "Constant", 20.0 ); p.None(); writer.AddExport( floatConstant, 0, "DistributionFloatConstant_Rate", body ); }
    { BEGIN_BODY WriteFloatProperty( p, body, "Min", 1.0 ); WriteFloatProperty( p, body, "Max", 2.0 ); p.None(); writer.AddExport( floatUniform, 0, "DistributionFloatUniform_Life", body ); }
    { BEGIN_BODY WriteVectorProperty( writer, p, body, "Constant", 10, 10, 10 ); p.None(); writer.AddExport( vectorConstant, 0, "DistributionVectorConstant_Size", body ); }
    { BEGIN_BODY WriteColourCurve( writer, p, body ); p.None(); writer.AddExport( vectorCurve, 0, "DistributionVectorConstantCurve_Colour", body ); }
    // exports 4..8: Lifetime, Size, ColorOverLife, Required, Spawn
    { BEGIN_BODY WriteBoolProperty( p, "bSpawnModule", true ); WriteRaw( p, body, "Lifetime", "RawDistributionFloat", 2 ); p.None(); writer.AddExport( lifetimeClass, 0, "ParticleModuleLifetime_0", body ); }
    { BEGIN_BODY WriteBoolProperty( p, "bSpawnModule", true ); WriteRaw( p, body, "StartSize", "RawDistributionVector", 3 ); p.None(); writer.AddExport( sizeClass, 0, "ParticleModuleSize_0", body ); }
    { BEGIN_BODY WriteBoolProperty( p, "bUpdateModule", true ); WriteRaw( p, body, "ColorOverLife", "RawDistributionVector", 4 ); p.None(); writer.AddExport( colorClass, 0, "ParticleModuleColorOverLife_0", body ); }
    {
        BEGIN_BODY
        WriteObjectProperty( p, body, "Material", materialImport );
        WriteFloatProperty( p, body, "EmitterDuration", 2.0 );
        WriteIntProperty( p, body, "EmitterLoops", 0 );
        WriteBoolProperty( p, "bUseLocalSpace", true );
        WriteEnumProperty( writer, p, body, "ScreenAlignment", "EParticleScreenAlignment", "PSA_Square" );
        p.None();
        writer.AddExport( requiredClass, 0, "ParticleModuleRequired_0", body );
    }
    {
        BEGIN_BODY
        WriteRaw( p, body, "Rate", "RawDistributionFloat", 1 );
        {
            CTestPropertyWriter::SOpen list = p.Begin( "BurstList", T( "ArrayProperty", StructType( "ParticleBurst" ) ) );
            body.I32( 1 );
            CTestPropertyWriter::SOpen inner;
            const bool classic = !p.IsNewLayout();
            if ( classic )
                inner = p.BeginInnerStructTag( "BurstList", "ParticleBurst" );
            WriteIntProperty( p, body, "Count", 5 );
            WriteIntProperty( p, body, "CountLow", -1 );
            WriteFloatProperty( p, body, "Time", 0.5 );
            p.None();
            if ( classic )
                p.End( inner );
            p.End( list );
        }
        p.None();
        writer.AddExport( spawnClass, 0, "ParticleModuleSpawn_0", body );
    }
    // exports 9..11: more distributions: rotation 0.25 turns, velocity (0,0,100), radius 50
    { BEGIN_BODY WriteFloatProperty( p, body, "Constant", 0.25 ); p.None(); writer.AddExport( floatConstant, 0, "DistributionFloatConstant_Rotation", body ); }
    { BEGIN_BODY WriteVectorProperty( writer, p, body, "Constant", 0, 0, 100 ); p.None(); writer.AddExport( vectorConstant, 0, "DistributionVectorConstant_Velocity", body ); }
    { BEGIN_BODY WriteFloatProperty( p, body, "Constant", 50.0 ); p.None(); writer.AddExport( floatConstant, 0, "DistributionFloatConstant_Radius", body ); }
    // exports 12..18: the other modules
    { BEGIN_BODY WriteBoolProperty( p, "bSpawnModule", true ); WriteRaw( p, body, "StartRotation", "RawDistributionFloat", 10 ); p.None(); writer.AddExport( rotationClass, 0, "ParticleModuleRotation_0", body ); }
    { BEGIN_BODY WriteBoolProperty( p, "bSpawnModule", true ); WriteRaw( p, body, "StartVelocity", "RawDistributionVector", 11 ); p.None(); writer.AddExport( velocityClass, 0, "ParticleModuleVelocity_0", body ); }
    { BEGIN_BODY WriteBoolProperty( p, "bSpawnModule", true ); WriteRaw( p, body, "StartRadius", "RawDistributionFloat", 12 ); WriteBoolProperty( p, "bSurfaceOnly", true ); p.None(); writer.AddExport( sphereClass, 0, "ParticleModuleLocationPrimitiveSphere_0", body ); }
    { BEGIN_BODY WriteBoolProperty( p, "bUpdateModule", true ); WriteVectorProperty( writer, p, body, "Acceleration", 0, 0, -980 ); p.None(); writer.AddExport( accelerationClass, 0, "ParticleModuleAccelerationConstant_0", body ); }
    { BEGIN_BODY WriteBoolProperty( p, "bUpdateModule", true ); p.None(); writer.AddExport( lightClass, 0, "ParticleModuleLight_0", body ); }
    { BEGIN_BODY WriteBoolProperty( p, "bUpdateModule", true ); p.None(); writer.AddExport( dynamicClass, 0, "ParticleModuleParameterDynamic_0", body ); }
    { BEGIN_BODY p.None(); writer.AddExport( gpuClass, 0, "ParticleModuleTypeDataGpu_0", body ); }
    // export 19: a disabled rotation module that would turn the particles by 50 turns
    { BEGIN_BODY WriteBoolProperty( p, "bEnabled", false ); WriteBoolProperty( p, "bSpawnModule", true ); WriteRaw( p, body, "StartRotation", "RawDistributionFloat", 12 ); p.None(); writer.AddExport( rotationClass, 0, "ParticleModuleRotation_1", body ); }
    // export 20: level 0 of the first emitter (the required module is export 7, the spawn module 8, the type data 18)
    {
        BEGIN_BODY
        WriteIntProperty( p, body, "Level", 0 );
        WriteObjectProperty( p, body, "RequiredModule", 8 );
        WriteObjectProperty( p, body, "SpawnModule", 9 );
        WriteObjectProperty( p, body, "TypeDataModule", 19 );
        const Int32 modules[ 10 ] = { 5, 6, 7, 13, 14, 15, 16, 17, 18, 20 };
        WriteObjectArray( p, body, "Modules", modules, 10 );
        p.None();
        writer.AddExport( levelClass, 0, "ParticleLODLevel_0", body );
    }
    // export 21: the first emitter
    {
        BEGIN_BODY
        WriteNameProperty( writer, p, body, "EmitterName", "Sparks" );
        const Int32 levels[ 1 ] = { 21 };
        WriteObjectArray( p, body, "LODLevels", levels, 1 );
        p.None();
        writer.AddExport( emitterClass, 0, "ParticleSpriteEmitter_0", body );
    }
    // exports 22, 23: the second emitter with its level 0 disabled
    {
        BEGIN_BODY
        WriteIntProperty( p, body, "Level", 0 );
        WriteBoolProperty( p, "bEnabled", false );
        WriteObjectProperty( p, body, "RequiredModule", 8 );
        WriteObjectProperty( p, body, "SpawnModule", 9 );
        p.None();
        writer.AddExport( levelClass, 0, "ParticleLODLevel_1", body );
    }
    {
        BEGIN_BODY
        WriteNameProperty( writer, p, body, "EmitterName", "Smoke" );
        const Int32 levels[ 1 ] = { 23 };
        WriteObjectArray( p, body, "LODLevels", levels, 1 );
        p.None();
        writer.AddExport( emitterClass, 0, "ParticleSpriteEmitter_1", body );
    }
    // export 24: the system
    {
        BEGIN_BODY
        if ( secondEmitterOnly )
        {
            const Int32 emitters[ 1 ] = { 24 };
            WriteObjectArray( p, body, "Emitters", emitters, 1 );
        }
        else
        {
            const Int32 emitters[ 2 ] = { 22, 24 };
            WriteObjectArray( p, body, "Emitters", emitters, 2 );
        }
        p.None();
        writer.AddExport( systemClass, 0, "PS_Test", body );
    }
    #undef BEGIN_BODY
    writer.Build( bytes );
}

static const UInt32 SystemExport = 24;

/*-------------------------------------------------------------------------*/

struct SResult
{
    CAssetScene scene;
    CConversionReport report;
    bool read;
    bool converted;
    UInt32 rootNode;

    SResult( void ) : read( false ), converted( false ), rootNode( 0 ) {}
};

static bool
Convert( const SForm& form, bool secondEmitterOnly, SResult& result )
{
    GUCEF::vector< UInt8 > bytes;
    BuildSystemPackage( form, secondEmitterOnly, bytes );
    CUnrealPackage package;
    if ( bytes.empty() || !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "system" ) )
        return false;
    CUnrealCascadeReader reader;
    CUnrealCascade cascade;
    result.read = reader.Read( package, SystemExport, cascade );
    if ( !result.read )
        return false;
    CUnrealObjectPathResolver resolver;
    result.report.SelectAsset( "PS_Test" );
    result.converted = CUnrealCascadeConverter::AddToScene( package, cascade, resolver, result.scene, result.report, result.rootNode );
    return true;
}

/** The fixture of a mesh emitter: ParticleModuleTypeDataMesh with the engine cube (a mesh no pack holds), the yaw 90 pre-rotation, camera facing with the Z up lock, and a mesh rotation module of (0.5, 0.25, 0) turns */
static void
BuildMeshPackage( const SForm& form, const char* meshPath, bool lockedAlignment, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( form.legacy, form.ue4, form.ue5 );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 floatConstant = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "DistributionFloatConstant" );
    const Int32 vectorConstant = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "DistributionVectorConstant" );
    const Int32 meshTypeClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleTypeDataMesh" );
    const Int32 meshRotationClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleMeshRotation" );
    const Int32 requiredClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleRequired" );
    const Int32 spawnClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleModuleSpawn" );
    const Int32 levelClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleLODLevel" );
    const Int32 emitterClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleSpriteEmitter" );
    const Int32 systemClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ParticleSystem" );
    const Int32 meshPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, meshPath );
    const CORE::CString meshName = CORE::CString( meshPath ).SubstrFromRange( (UInt32) CORE::CString( meshPath ).HasChar( '/', false ) + 1, (UInt32) CORE::CString( meshPath ).Length() );
    const Int32 meshImport = writer.AddImport( "/Script/Engine", "StaticMesh", meshPackage, meshName.C_String() );

    #define BEGIN_BODY CTestByteWriter body; writer.BeginBody( body ); CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    // export 0: the required module
    { BEGIN_BODY WriteFloatProperty( p, body, "EmitterDuration", 2.0 ); WriteIntProperty( p, body, "EmitterLoops", 0 ); p.None(); writer.AddExport( requiredClass, 0, "ParticleModuleRequired_0", body ); }
    // export 1: the rate
    { BEGIN_BODY WriteFloatProperty( p, body, "Constant", 10.0 ); p.None(); writer.AddExport( floatConstant, 0, "DistributionFloatConstant_Rate", body ); }
    // export 2: the spawn module
    { BEGIN_BODY WriteRaw( p, body, "Rate", "RawDistributionFloat", 2 ); p.None(); writer.AddExport( spawnClass, 0, "ParticleModuleSpawn_0", body ); }
    // export 3: the type data
    {
        BEGIN_BODY
        WriteObjectProperty( p, body, "Mesh", meshImport );
        WriteFloatProperty( p, body, "Yaw", 90.0 );
        WriteBoolProperty( p, "bCameraFacing", true );
        WriteEnumProperty( writer, p, body, "CameraFacingOption", "EMeshCameraFacingOptions", "XAxisFacing_ZUp" );
        if ( lockedAlignment )
            WriteEnumProperty( writer, p, body, "MeshAlignment", "EMeshScreenAlignment", "PSMA_MeshFaceCameraWithLockedAxis" );
        p.None();
        writer.AddExport( meshTypeClass, 0, "ParticleModuleTypeDataMesh_0", body );
    }
    // export 4: the turns of the mesh rotation; export 5: the module
    { BEGIN_BODY WriteVectorProperty( writer, p, body, "Constant", 0.5, 0.25, 0 ); p.None(); writer.AddExport( vectorConstant, 0, "DistributionVectorConstant_Rotation", body ); }
    { BEGIN_BODY WriteBoolProperty( p, "bSpawnModule", true ); WriteRaw( p, body, "StartRotation", "RawDistributionVector", 5 ); p.None(); writer.AddExport( meshRotationClass, 0, "ParticleModuleMeshRotation_0", body ); }
    // export 6: level 0; export 7: the emitter; export 8: the system
    {
        BEGIN_BODY
        WriteIntProperty( p, body, "Level", 0 );
        WriteObjectProperty( p, body, "RequiredModule", 1 );
        WriteObjectProperty( p, body, "SpawnModule", 3 );
        WriteObjectProperty( p, body, "TypeDataModule", 4 );
        const Int32 modules[ 1 ] = { 6 };
        WriteObjectArray( p, body, "Modules", modules, 1 );
        p.None();
        writer.AddExport( levelClass, 0, "ParticleLODLevel_0", body );
    }
    {
        BEGIN_BODY
        WriteNameProperty( writer, p, body, "EmitterName", "Debris" );
        const Int32 levels[ 1 ] = { 7 };
        WriteObjectArray( p, body, "LODLevels", levels, 1 );
        p.None();
        writer.AddExport( emitterClass, 0, "ParticleSpriteEmitter_0", body );
    }
    {
        BEGIN_BODY
        const Int32 emitters[ 1 ] = { 8 };
        WriteObjectArray( p, body, "Emitters", emitters, 1 );
        p.None();
        writer.AddExport( systemClass, 0, "PS_Mesh", body );
    }
    #undef BEGIN_BODY
    writer.Build( bytes );
}

static bool
ConvertMesh( const SForm& form, const char* meshPath, bool lockedAlignment, SResult& result )
{
    GUCEF::vector< UInt8 > bytes;
    BuildMeshPackage( form, meshPath, lockedAlignment, bytes );
    CUnrealPackage package;
    if ( bytes.empty() || !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "system" ) )
        return false;
    CUnrealCascadeReader reader;
    CUnrealCascade cascade;
    result.read = reader.Read( package, 8, cascade );
    if ( !result.read )
        return false;
    CUnrealObjectPathResolver resolver;
    result.report.SelectAsset( "PS_Mesh" );
    result.converted = CUnrealCascadeConverter::AddToScene( package, cascade, resolver, result.scene, result.report, result.rootNode );
    return true;
}

static Int32
ChildNamed( const CAssetScene& scene, UInt32 parent, const char* name )
{
    for ( size_t n=0; n<scene.nodes.size(); ++n )
        if ( scene.nodes[ n ].parent == (Int32) parent && scene.nodes[ n ].name == name )
            return (Int32) n;
    return -1;
}

static UInt32
CountItems( const CConversionReport& report, TReportItemKind kind, const char* text )
{
    UInt32 count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 )
                ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealCascadeConverterTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.CascadeConverter" );

    GUCEF_TESTFW_TESTCASE( "CascadeConverter: the emitter becomes a particle system with rate, lifetime, size, colour over life and material" )
    try
    {
        for ( UInt32 f=0; f<FormCount; ++f )
        {
            SResult result;
            ASSERT_TRUE( Convert( Forms[ f ], false, result ) );
            ASSERT_TRUE( result.converted );
            ASSERT_TRUE( "PS_Test" == result.scene.nodes[ result.rootNode ].name );

            // the disabled second emitter gets no node
            const Int32 node = ChildNamed( result.scene, result.rootNode, "Sparks" );
            ASSERT_TRUE( node >= 0 );
            ASSERT_TRUE( ChildNamed( result.scene, result.rootNode, "Smoke" ) < 0 );
            ASSERT_TRUE( result.scene.nodes[ (size_t) node ].particleSystem >= 0 );
            const CAssetParticleSystem& system = result.scene.particleSystems[ (size_t) result.scene.nodes[ (size_t) node ].particleSystem ];

            ASSERT_TRUE( system.name == "Sparks" );
            ASSERT_TRUE( Near( system.rateOverTime.Evaluate( 0.5f, 0.0f ), 20.0, 1e-4 ) );
            ASSERT_TRUE( PARTICLEVALUE_RANDOMBETWEENCONSTANTS == system.startLifetime.mode );
            ASSERT_TRUE( Near( system.startLifetime.minimum, 1.0, 1e-5 ) && Near( system.startLifetime.maximum, 2.0, 1e-5 ) );
            ASSERT_TRUE( Near( system.startSize.Evaluate( 0.0f, 0.0f ), 10.0, 1e-5 ) && !system.startSize3D );
            ASSERT_TRUE( system.looping && Near( system.duration, 2.0, 1e-5 ) );
            ASSERT_TRUE( PARTICLESPACE_LOCAL == system.simulationSpace );
            ASSERT_TRUE( PARTICLERENDER_BILLBOARD == system.renderer.mode );

            // the colour over life: red at the start, blue at the end
            ASSERT_TRUE( system.colourOverLifetimeEnabled && PARTICLECOLOUR_GRADIENT == system.colourOverLifetime.mode );
            Float32 rgba[ 4 ];
            system.colourOverLifetime.gradientMax.Evaluate( 0.0f, rgba );
            ASSERT_TRUE( Near( rgba[ 0 ], 1.0, 1e-4 ) && Near( rgba[ 1 ], 0.0, 1e-4 ) && Near( rgba[ 2 ], 0.0, 1e-4 ) );
            system.colourOverLifetime.gradientMax.Evaluate( 1.0f, rgba );
            ASSERT_TRUE( Near( rgba[ 0 ], 0.0, 1e-4 ) && Near( rgba[ 2 ], 1.0, 1e-4 ) );

            // the material of the emitter is in the scene, as the default material of a material that is not in the pack
            ASSERT_TRUE( system.renderer.material >= 0 && (size_t) system.renderer.material < result.scene.materials.size() );
            ASSERT_TRUE( 1 == result.scene.materials.size() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CascadeConverter: a burst of the spawn module is at its fraction of the duration" )
    try
    {
        for ( UInt32 f=0; f<FormCount; ++f )
        {
            SResult result;
            ASSERT_TRUE( Convert( Forms[ f ], false, result ) );
            const Int32 node = ChildNamed( result.scene, result.rootNode, "Sparks" );
            ASSERT_TRUE( node >= 0 );
            const CAssetParticleSystem& system = result.scene.particleSystems[ (size_t) result.scene.nodes[ (size_t) node ].particleSystem ];
            ASSERT_TRUE( 1 == system.bursts.size() );
            ASSERT_TRUE( Near( system.bursts[ 0 ].time, 1.0, 1e-5 ) );
            ASSERT_TRUE( system.bursts[ 0 ].count.IsConstant() && Near( system.bursts[ 0 ].count.Evaluate( 0.0f, 0.0f ), 5.0, 1e-5 ) );
            ASSERT_TRUE( 1 == system.bursts[ 0 ].cycles );
            // the 20 particles per second and the burst keep at most 20 * 2 + 5 particles alive
            ASSERT_TRUE( system.maxParticles >= 45 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CascadeConverter: rotation in turns, velocity, constant acceleration and the sphere map to the particle system; a disabled module does not" )
    try
    {
        for ( UInt32 f=0; f<FormCount; ++f )
        {
            SResult result;
            ASSERT_TRUE( Convert( Forms[ f ], false, result ) );
            const Int32 node = ChildNamed( result.scene, result.rootNode, "Sparks" );
            ASSERT_TRUE( node >= 0 );
            const CAssetParticleSystem& system = result.scene.particleSystems[ (size_t) result.scene.nodes[ (size_t) node ].particleSystem ];

            // a quarter turn is 90 degrees; the disabled module would have replaced it by 18000
            ASSERT_TRUE( Near( system.startRotation.Evaluate( 0.0f, 0.0f ), 90.0, 1e-3 ) );
            ASSERT_TRUE( Near( system.gravity[ 2 ], -980.0, 1e-2 ) && Near( system.gravity[ 0 ], 0.0, 1e-4 ) );

            // the sphere has no velocity: the start velocity sets the direction and the speed
            ASSERT_TRUE( PARTICLESHAPE_SPHERE == system.shape.type );
            ASSERT_TRUE( Near( system.shape.radius, 50.0, 1e-4 ) && Near( system.shape.radiusThickness, 0.0, 1e-6 ) );
            ASSERT_TRUE( PARTICLEDIRECTION_FIXED == system.shape.directionMode );
            ASSERT_TRUE( Near( system.startSpeed.Evaluate( 0.0f, 0.0f ), 100.0, 1e-3 ) );
            ASSERT_TRUE( Near( system.shape.direction[ 2 ], 1.0, 1e-4 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CascadeConverter: a Light module adds a light system at the emitter, GPU type data and unmapped modules are reported" )
    try
    {
        for ( UInt32 f=0; f<FormCount; ++f )
        {
            SResult result;
            ASSERT_TRUE( Convert( Forms[ f ], false, result ) );
            const Int32 light = ChildNamed( result.scene, result.rootNode, "Sparks_light" );
            ASSERT_TRUE( light >= 0 );
            const CAssetParticleSystem& system = result.scene.particleSystems[ (size_t) result.scene.nodes[ (size_t) light ].particleSystem ];
            ASSERT_TRUE( PARTICLERENDER_LIGHT == system.renderer.mode );
            ASSERT_TRUE( Near( system.renderer.lightRadius, 10.0, 1e-3 ) );
            ASSERT_TRUE( 2 == result.scene.particleSystems.size() );

            ASSERT_TRUE( CountItems( result.report, REPORTITEM_APPROXIMATION, "ParticleModuleParameterDynamic" ) > 0 );
            ASSERT_TRUE( CountItems( result.report, REPORTITEM_APPROXIMATION, "simulates on the GPU" ) > 0 );
            ASSERT_TRUE( CountItems( result.report, REPORTITEM_SKIPPED, "Smoke" ) + CountItems( result.report, REPORTITEM_SKIPPED, "disabled" ) > 0 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CascadeConverter: a system without an emitter that can be drawn converts nothing and reports it" )
    try
    {
        // the only emitter of the system is the one with the disabled level of detail
        SResult result;
        ASSERT_TRUE( Convert( Forms[ 1 ], true, result ) );
        ASSERT_TRUE( !result.converted );
        ASSERT_TRUE( 0 == result.scene.particleSystems.size() );
        ASSERT_TRUE( CountItems( result.report, REPORTITEM_SKIPPED, "no emitter of the particle system can be drawn" ) > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CascadeConverter: a mesh emitter becomes mesh particles: the mesh with its pre-rotation, the camera facing with the axis lock, the rotation in turns; a mesh that cannot be made is reported and the emitter falls back to billboards" )
    try
    {
        for ( UInt32 f=0; f<FormCount; ++f )
        {
            SResult result;
            ASSERT_TRUE( ConvertMesh( Forms[ f ], "/Engine/BasicShapes/Cube", false, result ) );
            ASSERT_TRUE( result.converted && 1 == result.scene.particleSystems.size() );
            if ( 1 != result.scene.particleSystems.size() )
                continue;
            const CAssetParticleSystem& system = result.scene.particleSystems[ 0 ];
            ASSERT_TRUE( PARTICLERENDER_MESH == system.renderer.mode );
            ASSERT_TRUE( 1 == system.meshParticles.meshes.size() && 1 == result.scene.meshes.size() );
            if ( 1 == system.meshParticles.meshes.size() )
            {
                // the mesh is not placed in the scene: it is the mesh of the particles
                ASSERT_TRUE( system.meshParticles.meshes[ 0 ].mesh >= 0 && system.meshParticles.meshes[ 0 ].mesh == system.renderer.mesh );
                // the pre-rotation Yaw of 90 degrees is a quarter turn about Z
                ASSERT_TRUE( Near( 0.70710678f, system.meshParticles.meshes[ 0 ].rotation[ 2 ], 1e-4 ) && Near( 0.70710678f, system.meshParticles.meshes[ 0 ].rotation[ 3 ], 1e-4 ) );
            }
            ASSERT_TRUE( PARTICLEMESHFACING_CAMERAPOSITION == system.meshParticles.facing );
            ASSERT_TRUE( system.meshParticles.lockedAxisEnabled && Near( 1.0f, system.meshParticles.lockedAxis[ 2 ], 1e-4 ) );
            // the mesh rotation module: turns about the mesh axes, in degrees
            ASSERT_TRUE( system.startRotation3D && Near( 180.0f, system.startRotationX.GetAverage(), 1e-4 ) && Near( 90.0f, system.startRotationY.GetAverage(), 1e-4 ) && Near( 0.0f, system.startRotation.GetAverage(), 1e-4 ) );
            // the size of a mesh particle is its scale: 1 is the own size of the mesh, 100 centimetres per unit
            ASSERT_TRUE( system.startSize.GetMaximum() > 0.0f && Near( 1.0f, system.meshParticles.scaleMin[ 0 ], 1e-4 ) );
            ASSERT_TRUE( 0 == CountItems( result.report, REPORTITEM_APPROXIMATION, "drawn as billboards" ) );
            ASSERT_TRUE( CountItems( result.report, REPORTITEM_APPROXIMATION, "/Engine/BasicShapes/Cube" ) > 0 );
        }

        // the same emitter with the alignment that locks an axis
        SResult locked;
        ASSERT_TRUE( ConvertMesh( Forms[ 1 ], "/Engine/BasicShapes/Cube", true, locked ) );
        ASSERT_TRUE( 1 == locked.scene.particleSystems.size() && locked.scene.particleSystems[ 0 ].meshParticles.lockedAxisEnabled );

        // an editor mesh with no documented size is refused by name and the emitter is drawn as billboards
        SResult refused;
        ASSERT_TRUE( ConvertMesh( Forms[ 1 ], "/Engine/EditorMeshes/EditorSphere", false, refused ) );
        ASSERT_TRUE( 1 == refused.scene.particleSystems.size() );
        if ( 1 == refused.scene.particleSystems.size() )
            ASSERT_TRUE( PARTICLERENDER_MESH != refused.scene.particleSystems[ 0 ].renderer.mode );
        ASSERT_TRUE( CountItems( refused.report, REPORTITEM_SKIPPED, "EditorSphere" ) > 0 );
        ASSERT_TRUE( 0 == refused.scene.meshes.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
