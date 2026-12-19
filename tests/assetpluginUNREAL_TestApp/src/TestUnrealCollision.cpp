/*
 *  assetpluginUNREAL_TestApp: Tests of the BodySetup reader and the collision converter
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUPREADER_H
#include "assetpluginUNREAL_CUnrealBodySetupReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUPREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUPREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALREADER_H
#include "assetpluginUNREAL_CUnrealPhysicalMaterialReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALCONVERTER_H
#include "assetpluginUNREAL_CUnrealPhysicalMaterialConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPHYSICALMATERIALCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H
#include "assetpluginUNREAL_CUnrealCollisionConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#include "TestUnrealSupport.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#include "TestUnrealWriter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H ? */

#include "TestUnrealCollision.h"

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

/** A resolver that knows no package, for the meshes whose collision names no physical material */
static const CUnrealObjectPathResolver resolver0 = CUnrealObjectPathResolver();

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

static CTestType
T( const char* name, const CTestType& a, const CTestType& b )
{
    return CTestType( name, a, b );
}

/*-------------------------------------------------------------------------*/

static UInt32
CountReportItems( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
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

static void
WriteVec( CTestByteWriter& b, bool wide, double x, double y, double z )
{
    if ( wide ) { b.F64( x ); b.F64( y ); b.F64( z ); }
    else { b.F32( (Float32) x ); b.F32( (Float32) y ); b.F32( (Float32) z ); }
}

/*-------------------------------------------------------------------------*/

static void
WriteVectorProperty( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b, const char* name, double x, double y, double z )
{
    const bool wide = package.ue5 >= UE5_LARGE_WORLD_COORDINATES;
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "Vector" ), false, 0, p.IsNewLayout() );
    WriteVec( b, wide, x, y, z );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

static void
WriteFloatProperty( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, float value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "FloatProperty" ) );
    b.F32( value );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

/** The orientation of an element: the Rotator (yaw only) of the newer releases, the Quat of the older ones */
static void
WriteOrientation( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b, bool quatForm, double yawDegrees )
{
    const bool wide = package.ue5 >= UE5_LARGE_WORLD_COORDINATES;
    if ( quatForm )
    {
        const double z = sin( yawDegrees * 3.14159265358979323846 / 360.0 );
        const double w = cos( yawDegrees * 3.14159265358979323846 / 360.0 );
        CTestPropertyWriter::SOpen o = p.Begin( "Orientation", StructType( "Quat" ), false, 0, p.IsNewLayout() );
        if ( wide ) { b.F64( 0 ); b.F64( 0 ); b.F64( z ); b.F64( w ); }
        else { b.F32( 0 ); b.F32( 0 ); b.F32( (Float32) z ); b.F32( (Float32) w ); }
        p.End( o );
    }
    else
    {
        CTestPropertyWriter::SOpen o = p.Begin( "Rotation", StructType( "Rotator" ), false, 0, p.IsNewLayout() );
        WriteVec( b, wide, 0, yawDegrees, 0 );
        p.End( o );
    }
}

/*-------------------------------------------------------------------------*/

/** Starts the array of struct elements: the property tag, the count and in the classic layout the tag of the elements */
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

/** The AggGeom of the standard test body: a box, a sphere, a sphyl and a convex cube of side 2 */
static void
WriteStandardAggGeom( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b, bool quatForm )
{
    CTestPropertyWriter::SOpen agg = p.Begin( "AggGeom", StructType( "KAggregateGeom" ) );

    SElementArray array = BeginElements( p, b, "SphereElems", "KSphereElem", 1 );
    WriteVectorProperty( package, p, b, "Center", 0, 0, 30 );
    WriteFloatProperty( p, b, "Radius", 15.0f );
    p.None();
    EndElements( p, array );

    array = BeginElements( p, b, "BoxElems", "KBoxElem", 1 );
    WriteVectorProperty( package, p, b, "Center", 10, 0, 5 );
    WriteOrientation( package, p, b, quatForm, 90.0 );
    WriteFloatProperty( p, b, "X", 20.0f );
    WriteFloatProperty( p, b, "Y", 40.0f );
    WriteFloatProperty( p, b, "Z", 60.0f );
    p.None();
    EndElements( p, array );

    array = BeginElements( p, b, "SphylElems", "KSphylElem", 1 );
    WriteVectorProperty( package, p, b, "Center", 0, 0, 0 );
    WriteFloatProperty( p, b, "Radius", 5.0f );
    WriteFloatProperty( p, b, "Length", 30.0f );
    p.None();
    EndElements( p, array );

    array = BeginElements( p, b, "ConvexElems", "KConvexElem", 1 );
    {
        const bool wide = package.ue5 >= UE5_LARGE_WORLD_COORDINATES;
        CTestPropertyWriter::SOpen points = p.Begin( "VertexData", T( "ArrayProperty", StructType( "Vector" ) ), false, 0, p.IsNewLayout() );
        b.I32( 8 );
        CTestPropertyWriter::SOpen inner;
        if ( !p.IsNewLayout() ) inner = p.BeginInnerStructTag( "VertexData", "Vector" );
        for ( UInt32 c=0; c<8; ++c )
            WriteVec( b, wide, ( c & 1 ) ? 1.0 : -1.0, ( c & 2 ) ? 1.0 : -1.0, ( c & 4 ) ? 1.0 : -1.0 );
        if ( !p.IsNewLayout() ) p.End( inner );
        p.End( points );
    }
    p.None();
    EndElements( p, array );

    p.None();
    p.End( agg );
}

/*-------------------------------------------------------------------------*/

/** A package with a StaticMesh export and, below it, a BodySetup export holding the standard collision */
static void
BuildStaticMeshPackage( Int32 legacy, Int32 ue4, Int32 ue5, bool quatForm, bool complexAsSimple, bool withBodySetup, GUCEF::vector< UInt8 >& bytes, const char* physMaterialPackage = GUCEF_NULL, const char* physMaterialObject = GUCEF_NULL )
{
    CTestPackageWriter writer( legacy, ue4, ue5 );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 meshClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "StaticMesh" );
    const Int32 bodyClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "BodySetup" );
    Int32 physMaterialImport = 0;
    if ( GUCEF_NULL != physMaterialPackage )
    {
        const Int32 materialPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, physMaterialPackage );
        physMaterialImport = writer.AddImport( "/Script/Engine", "PhysicalMaterial", materialPackage, physMaterialObject );
    }

    CTestByteWriter meshBody;
    writer.BeginBody( meshBody );
    CTestPropertyWriter meshProps( meshBody, writer.names, writer.ue4, writer.ue5 );
    meshProps.None();
    writer.AddExport( meshClass, 0, "SM_Test", meshBody );

    if ( withBodySetup )
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter props( body, writer.names, writer.ue4, writer.ue5 );
        if ( 0 != physMaterialImport )
        {
            CTestPropertyWriter::SOpen o = props.Begin( "PhysMaterial", T( "ObjectProperty" ) );
            body.I32( physMaterialImport );
            props.End( o );
        }
        if ( complexAsSimple )
        {
            CTestPropertyWriter::SOpen o = props.Begin( "CollisionTraceFlag", T( "EnumProperty", T( "ECollisionTraceFlag" ), T( "ByteProperty" ) ) );
            writer.names.WriteName( body, "CTF_UseComplexAsSimple" );
            props.End( o );
            CTestPropertyWriter::SOpen agg = props.Begin( "AggGeom", StructType( "KAggregateGeom" ) );
            SElementArray array = BeginElements( props, body, "SphereElems", "KSphereElem", 1 );
            WriteFloatProperty( props, body, "Radius", 3.0f );
            props.None();
            EndElements( props, array );
            props.None();
            props.End( agg );
        }
        else
            WriteStandardAggGeom( writer, props, body, quatForm );
        props.None();
        writer.AddExport( bodyClass, 1, "BodySetup_0", body );
    }
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

static bool
OpenBytes( CUnrealPackage& package, const GUCEF::vector< UInt8 >& bytes, const char* name )
{
    return !bytes.empty() && package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), name );
}

/*-------------------------------------------------------------------------*/

static bool
CheckStandardColliders( const CAssetScene& scene, UInt32 node )
{
    const CAssetNode::TColliderVector& colliders = scene.nodes[ node ].colliders;
    if ( 4 != colliders.size() )
        return false;
    bool ok = true;

    // the order of the aggregate: spheres, boxes, sphyls, convex
    const CAssetCollider& sphere = colliders[ 0 ];
    ok = ok && COLLIDERSHAPE_SPHERE == sphere.shape && Near( sphere.radius, 15.0, 1e-4 ) && Near( sphere.transform.position.z, 30.0, 1e-4 );
    const CAssetCollider& box = colliders[ 1 ];
    ok = ok && COLLIDERSHAPE_BOX == box.shape && Near( box.halfExtents[ 0 ], 10.0, 1e-4 ) && Near( box.halfExtents[ 1 ], 20.0, 1e-4 ) && Near( box.halfExtents[ 2 ], 30.0, 1e-4 );
    ok = ok && Near( box.transform.position.x, 10.0, 1e-4 ) && Near( box.transform.position.y, 0.0, 1e-4 ) && Near( box.transform.position.z, 5.0, 1e-4 );
    ok = ok && Near( box.transform.rotation.x, 0.0, 1e-4 ) && Near( box.transform.rotation.y, 0.0, 1e-4 ) && Near( box.transform.rotation.z, 0.70711, 1e-4 ) && Near( box.transform.rotation.w, 0.70711, 1e-4 );
    const CAssetCollider& capsule = colliders[ 2 ];
    ok = ok && COLLIDERSHAPE_CAPSULE == capsule.shape && Near( capsule.radius, 5.0, 1e-4 ) && Near( capsule.height, 40.0, 1e-4 );

    // the element axis is Z, the capsule of the intermediate runs along Y: a quarter turn about X
    ok = ok && Near( capsule.transform.rotation.x, 0.70711, 1e-4 ) && Near( capsule.transform.rotation.w, 0.70711, 1e-4 );
    const CAssetCollider& convex = colliders[ 3 ];
    ok = ok && COLLIDERSHAPE_CONVEX == convex.shape && convex.meshIndex >= 0 && (size_t) convex.meshIndex < scene.meshes.size();
    if ( ok )
    {
        const CAssetMesh& mesh = scene.meshes[ (size_t) convex.meshIndex ];
        ok = ok && 1 == mesh.subMeshes.size() && 8 == mesh.GetVertexCount() && 12 == mesh.GetTriangleCount();
        ok = ok && mesh.name.HasSubstr( "_UCX_" ) >= 0;
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

static void
WriteNameValue( CTestPackageWriter& package, CTestByteWriter& b, const char* name )
{
    b.U32( package.names.Index( name ) );
    b.I32( 0 );
}

static void
WriteNameProperty( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b, const char* property, const char* value )
{
    CTestPropertyWriter::SOpen o = p.Begin( property, T( "NameProperty" ) );
    WriteNameValue( package, b, value );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

/** The physics asset package: two bodies (pelvis with a sphere, Spine_01 with a box), one constraint and a collision disable table */
static void
BuildPhysicsAssetPackage( bool legacyConstraint, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1012 );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 assetClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "PhysicsAsset" );
    const Int32 bodyClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SkeletalBodySetup" );
    const Int32 constraintClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "PhysicsConstraintTemplate" );

    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "SkeletalBodySetups", T( "ArrayProperty", T( "ObjectProperty" ) ) );
        body.I32( 2 ); body.I32( 2 ); body.I32( 3 );
        p.End( o );
        o = p.Begin( "ConstraintSetup", T( "ArrayProperty", T( "ObjectProperty" ) ) );
        body.I32( 1 ); body.I32( 4 );
        p.End( o );
        p.None();

        // the collision disable table: one pair of body indices
        body.I32( 1 ); body.I32( 0 ); body.I32( 1 ); body.Bool32( false );
        writer.AddExport( assetClass, 0, "PA_Test", body );
    }
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteNameProperty( writer, p, body, "BoneName", "pelvis" );
        CTestPropertyWriter::SOpen agg = p.Begin( "AggGeom", StructType( "KAggregateGeom" ) );
        SElementArray array = BeginElements( p, body, "SphereElems", "KSphereElem", 1 );
        WriteVectorProperty( writer, p, body, "Center", 0, 0, 10 );
        WriteFloatProperty( p, body, "Radius", 12.0f );
        p.None();
        EndElements( p, array );
        p.None();
        p.End( agg );
        p.None();
        writer.AddExport( bodyClass, 1, "SkeletalBodySetup_0", body );
    }
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen n = p.Begin( "BoneName", T( "NameProperty" ) );
        WriteNameValue( writer, body, "Spine_01" );
        p.End( n );
        CTestPropertyWriter::SOpen agg = p.Begin( "AggGeom", StructType( "KAggregateGeom" ) );
        SElementArray array = BeginElements( p, body, "BoxElems", "KBoxElem", 1 );
        WriteVectorProperty( writer, p, body, "Center", 0, 0, 0 );
        WriteFloatProperty( p, body, "X", 10.0f );
        WriteFloatProperty( p, body, "Y", 10.0f );
        WriteFloatProperty( p, body, "Z", 20.0f );
        p.None();
        EndElements( p, array );
        p.None();
        p.End( agg );
        p.None();
        writer.AddExport( bodyClass, 1, "SkeletalBodySetup_1", body );
    }
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen instance = p.Begin( "DefaultInstance", StructType( "ConstraintInstance" ) );
        CTestPropertyWriter::SOpen n = p.Begin( "JointName", T( "NameProperty" ) );
        WriteNameValue( writer, body, "spine_joint" );
        p.End( n );
        n = p.Begin( "ConstraintBone1", T( "NameProperty" ) );
        WriteNameValue( writer, body, "Spine_01" );
        p.End( n );
        n = p.Begin( "ConstraintBone2", T( "NameProperty" ) );
        WriteNameValue( writer, body, "pelvis" );
        p.End( n );
        WriteVectorProperty( writer, p, body, "Pos2", 1, 2, 3 );
        if ( legacyConstraint )
        {
            WriteFloatProperty( p, body, "Swing1LimitAngle", 45.0f );
            WriteFloatProperty( p, body, "Swing2LimitAngle", 30.0f );
            WriteFloatProperty( p, body, "TwistLimitAngle", 15.0f );
        }
        else
        {
            CTestPropertyWriter::SOpen profile = p.Begin( "ProfileInstance", StructType( "ConstraintProfileProperties" ) );
            CTestPropertyWriter::SOpen cone = p.Begin( "ConeLimit", StructType( "ConeConstraint" ) );
            CTestPropertyWriter::SOpen motion = p.Begin( "Swing1Motion", T( "EnumProperty", T( "EAngularConstraintMotion" ), T( "ByteProperty" ) ) );
            WriteNameValue( writer, body, "ACM_Limited" );
            p.End( motion );
            WriteFloatProperty( p, body, "Swing1LimitDegrees", 45.0f );
            WriteFloatProperty( p, body, "Swing2LimitDegrees", 30.0f );
            p.None();
            p.End( cone );
            CTestPropertyWriter::SOpen twist = p.Begin( "TwistLimit", StructType( "TwistConstraint" ) );
            WriteFloatProperty( p, body, "TwistLimitDegrees", 15.0f );
            p.None();
            p.End( twist );
            p.None();
            p.End( profile );
        }
        p.None();
        p.End( instance );
        p.None();
        writer.AddExport( constraintClass, 1, "PhysicsConstraintTemplate_0", body );
    }
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** A skeletal mesh package whose PhysicsAsset property refers to the package /Game/Collision/PA_Test */
static void
BuildSkeletalMeshPackage( bool withReference, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1012 );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 meshClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SkeletalMesh" );
    const Int32 assetPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Collision/PA_Test" );
    const Int32 assetObject = writer.AddImport( "/Script/Engine", "PhysicsAsset", assetPackage, "PA_Test" );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    if ( withReference )
    {
        CTestPropertyWriter::SOpen o = p.Begin( "PhysicsAsset", T( "ObjectProperty" ) );
        body.I32( assetObject );
        p.End( o );
    }
    p.None();
    writer.AddExport( meshClass, 0, "SK_Test", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** A package with a PhysicalMaterial export: no properties (the defaults of the class), or every property that the reader knows */
static void
BuildPhysicalMaterialPackage( bool withProperties, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1012 );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 materialClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "PhysicalMaterial" );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    if ( withProperties )
    {
        WriteFloatProperty( p, body, "Friction", 0.2f );
        WriteFloatProperty( p, body, "StaticFriction", 0.5f );
        WriteFloatProperty( p, body, "Restitution", 0.6f );
        WriteFloatProperty( p, body, "Density", 2.5f );
        CTestPropertyWriter::SOpen o = p.Begin( "bOverrideFrictionCombineMode", T( "BoolProperty" ), true );
        p.End( o );
        o = p.Begin( "FrictionCombineMode", T( "EnumProperty", T( "EFrictionCombineMode" ), T( "ByteProperty" ) ) );
        writer.names.WriteName( body, "EFrictionCombineMode::Min" );
        p.End( o );
        // the restitution combine mode counts only with its override flag, which is not set
        o = p.Begin( "RestitutionCombineMode", T( "EnumProperty", T( "EFrictionCombineMode" ), T( "ByteProperty" ) ) );
        writer.names.WriteName( body, "EFrictionCombineMode::Max" );
        p.End( o );
        o = p.Begin( "SurfaceType", T( "EnumProperty", T( "EPhysicalSurface" ), T( "ByteProperty" ) ) );
        writer.names.WriteName( body, "EPhysicalSurface::SurfaceType3" );
        p.End( o );
        WriteFloatProperty( p, body, "RaiseMassToPower", 0.5f );
    }
    p.None();
    writer.AddExport( materialClass, 0, "PM_Test", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealCollisionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Collision" );

    GUCEF_TESTFW_TESTCASE( "Collision: a UE5 static mesh body setup gives a box, a sphere, a capsule and a convex mesh on the mesh node" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildStaticMeshPackage( -9, 522, 1012, false, false, true, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( OpenBytes( package, bytes, "collision" ) );
        CAssetScene scene;
        CConversionReport report;
        const UInt32 node = scene.AddNode( "SM_Test" );
        ASSERT_TRUE( 4 == CUnrealCollisionConverter::AddStaticMeshColliders( package, 0, node, resolver0, scene, report ) );
        ASSERT_TRUE( CheckStandardColliders( scene, node ) );
        ASSERT_TRUE( 1 == scene.meshes.size() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "4 colliders (1 boxes, 1 spheres, 1 capsules, 1 convex, 0 trimesh)" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_WARNING, "" ) );

        // the convex element has no index data: the hull is computed and reported
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "without index data" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Collision: a UE4 body setup with the Orientation quaternion gives the same colliders" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildStaticMeshPackage( -7, 517, 0, true, false, true, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( OpenBytes( package, bytes, "collision4" ) );
        CAssetScene scene;
        CConversionReport report;
        const UInt32 node = scene.AddNode( "SM_Test" );
        ASSERT_TRUE( 4 == CUnrealCollisionConverter::AddStaticMeshColliders( package, 0, node, resolver0, scene, report ) );
        ASSERT_TRUE( CheckStandardColliders( scene, node ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Collision: CTF_UseComplexAsSimple adds a trimesh collider on the first level of detail, a mesh without body setup adds nothing" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildStaticMeshPackage( -9, 522, 1012, false, true, true, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( OpenBytes( package, bytes, "collisioncomplex" ) );
        CAssetScene scene;
        CConversionReport report;
        scene.meshes.push_back( CAssetMesh() );
        const UInt32 holder = scene.AddNode( "SM_Test" );
        const UInt32 lod0 = scene.AddNode( "SM_Test_LOD0", (Int32) holder );
        scene.nodes[ lod0 ].mesh = 0;
        ASSERT_TRUE( 2 == CUnrealCollisionConverter::AddStaticMeshColliders( package, 0, holder, resolver0, scene, report ) );
        ASSERT_TRUE( 2 == scene.nodes[ holder ].colliders.size() );
        ASSERT_TRUE( COLLIDERSHAPE_SPHERE == scene.nodes[ holder ].colliders[ 0 ].shape );
        ASSERT_TRUE( COLLIDERSHAPE_TRIMESH == scene.nodes[ holder ].colliders[ 1 ].shape && 0 == scene.nodes[ holder ].colliders[ 1 ].meshIndex );
        ASSERT_TRUE( 1 == scene.meshes.size() );

        GUCEF::vector< UInt8 > plain;
        BuildStaticMeshPackage( -9, 522, 1012, false, false, false, plain );
        CUnrealPackage plainPackage;
        ASSERT_TRUE( OpenBytes( plainPackage, plain, "collisionnone" ) );
        CAssetScene emptyScene;
        CConversionReport emptyReport;
        const UInt32 emptyNode = emptyScene.AddNode( "SM_Test" );
        ASSERT_TRUE( 0 == CUnrealCollisionConverter::AddStaticMeshColliders( plainPackage, 0, emptyNode, resolver0, emptyScene, emptyReport ) );
        ASSERT_TRUE( emptyScene.nodes[ emptyNode ].colliders.empty() );
        ASSERT_TRUE( emptyReport.GetEntries().empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Collision: the reader keeps the elements in the axes of Unreal, the box with its full lengths halved" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildStaticMeshPackage( -9, 522, 1012, false, false, true, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( OpenBytes( package, bytes, "collisionreader" ) );
        CUnrealBodySetupReader reader;
        CUnrealBodySetup body;
        ASSERT_TRUE( reader.Read( package, 1, body ) );
        ASSERT_TRUE( 4 == body.shapes.size() );
        ASSERT_TRUE( CUnrealBodySetup::SHAPE_SPHERE == body.shapes[ 0 ].kind && Near( body.shapes[ 0 ].radius, 15.0, 1e-6 ) );
        ASSERT_TRUE( CUnrealBodySetup::SHAPE_BOX == body.shapes[ 1 ].kind && Near( body.shapes[ 1 ].halfExtents[ 2 ], 30.0, 1e-6 ) );
        ASSERT_TRUE( Near( body.shapes[ 1 ].quat[ 2 ], 0.70711, 1e-4 ) );
        ASSERT_TRUE( CUnrealBodySetup::SHAPE_CAPSULE == body.shapes[ 2 ].kind && Near( body.shapes[ 2 ].length, 30.0, 1e-6 ) );
        ASSERT_TRUE( CUnrealBodySetup::SHAPE_CONVEX == body.shapes[ 3 ].kind && 24 == body.shapes[ 3 ].vertices.size() && body.shapes[ 3 ].indices.empty() );
        ASSERT_FALSE( reader.Read( package, 99, body ) );
        ASSERT_FALSE( reader.GetError().IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Collision: vertex data and index data of more than 256 elements are read from their packed blocks, double precision for UE5" )
    try
    {
        for ( UInt32 form=0; form<2; ++form )
        {
            const bool ue5 = 1 == form;
            CTestPackageWriter writer( ue5 ? -9 : -7, ue5 ? 522 : 517, ue5 ? 1012 : 0 );
            const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
            const Int32 bodyClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "BodySetup" );
            CTestByteWriter body;
            writer.BeginBody( body );
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            CTestPropertyWriter::SOpen agg = p.Begin( "AggGeom", StructType( "KAggregateGeom" ) );
            SElementArray array = BeginElements( p, body, "ConvexElems", "KConvexElem", 1 );
            {
                const bool wide = writer.ue5 >= UE5_LARGE_WORLD_COORDINATES;
                CTestPropertyWriter::SOpen points = p.Begin( "VertexData", T( "ArrayProperty", StructType( "Vector" ) ), false, 0, p.IsNewLayout() );
                body.I32( 300 );
                CTestPropertyWriter::SOpen inner;
                if ( !p.IsNewLayout() ) inner = p.BeginInnerStructTag( "VertexData", "Vector" );
                for ( UInt32 v=0; v<300; ++v )
                    WriteVec( body, wide, v, 2.0 * v, 0.5 );
                if ( !p.IsNewLayout() ) p.End( inner );
                p.End( points );
                CTestPropertyWriter::SOpen indices = p.Begin( "IndexData", T( "ArrayProperty", T( "IntProperty" ) ) );
                body.I32( 300 );
                for ( UInt32 v=0; v<300; ++v )
                    body.I32( (Int32) ( 299 - v ) );
                p.End( indices );
            }
            p.None();
            EndElements( p, array );
            p.None();
            p.End( agg );
            p.None();
            writer.AddExport( bodyClass, 0, "BodySetup_0", body );
            GUCEF::vector< UInt8 > bytes;
            writer.Build( bytes );
            CUnrealPackage package;
            ASSERT_TRUE( OpenBytes( package, bytes, "collisionpacked" ) );
            CUnrealBodySetupReader reader;
            CUnrealBodySetup setup;
            ASSERT_TRUE( reader.Read( package, 0, setup ) );
            ASSERT_TRUE( 1 == setup.shapes.size() );
            const CUnrealBodySetup::SShape& convex = setup.shapes[ 0 ];
            ASSERT_TRUE( 900 == convex.vertices.size() && 300 == convex.indices.size() );
            ASSERT_TRUE( Near( convex.vertices[ 3 * 123 ], 123.0, 1e-6 ) && Near( convex.vertices[ 3 * 123 + 1 ], 246.0, 1e-6 ) && Near( convex.vertices[ 3 * 123 + 2 ], 0.5, 1e-6 ) );
            ASSERT_TRUE( 299 == convex.indices[ 0 ] && 0 == convex.indices[ 299 ] );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Collision: AddShape leaves out disabled elements, makes query only elements triggers and applies the transform of a convex element" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        const UInt32 node = scene.AddNode( "Body" );

        CUnrealBodySetup::SShape sphere;
        sphere.kind = CUnrealBodySetup::SHAPE_SPHERE;
        sphere.radius = 4.0;
        sphere.collisionEnabled = 0;
        ASSERT_TRUE( -1 == CUnrealCollisionConverter::AddShape( sphere, "Body", node, scene, report ) );
        sphere.collisionEnabled = 1;
        ASSERT_TRUE( 0 == CUnrealCollisionConverter::AddShape( sphere, "Body", node, scene, report ) );
        ASSERT_TRUE( scene.nodes[ node ].colliders[ 0 ].trigger );
        sphere.collisionEnabled = 3;
        ASSERT_TRUE( 1 == CUnrealCollisionConverter::AddShape( sphere, "Body", node, scene, report ) );
        ASSERT_FALSE( scene.nodes[ node ].colliders[ 1 ].trigger );

        CUnrealBodySetup::SShape tapered;
        tapered.kind = CUnrealBodySetup::SHAPE_TAPEREDCAPSULE;
        tapered.radius = 3.0;
        tapered.radius1 = 5.0;
        tapered.length = 10.0;
        ASSERT_TRUE( 2 == CUnrealCollisionConverter::AddShape( tapered, "Body", node, scene, report ) );
        ASSERT_TRUE( Near( scene.nodes[ node ].colliders[ 2 ].radius, 5.0, 1e-5 ) && Near( scene.nodes[ node ].colliders[ 2 ].height, 20.0, 1e-5 ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "tapered capsule" ) );

        // a tetrahedron with its triangles, scaled by 2, turned a quarter about Z and moved by (0, 0, 100)
        CUnrealBodySetup::SShape convex;
        convex.kind = CUnrealBodySetup::SHAPE_CONVEX;
        const Float64 corners[ 4 ][ 3 ] = { { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 }, { 0, 0, 0 } };
        for ( UInt32 c=0; c<4; ++c )
            for ( UInt32 a=0; a<3; ++a )
                convex.vertices.push_back( corners[ c ][ a ] );
        const UInt32 triangles[ 12 ] = { 0, 1, 2, 0, 3, 1, 1, 3, 2, 0, 2, 3 };
        for ( UInt32 i=0; i<12; ++i )
            convex.indices.push_back( triangles[ i ] );
        convex.convexScale[ 0 ] = 2.0; convex.convexScale[ 1 ] = 2.0; convex.convexScale[ 2 ] = 2.0;
        convex.convexQuat[ 2 ] = 0.70710678118654752; convex.convexQuat[ 3 ] = 0.70710678118654752;
        convex.convexTranslation[ 2 ] = 100.0;
        ASSERT_TRUE( 3 == CUnrealCollisionConverter::AddShape( convex, "Body", node, scene, report ) );
        const CAssetCollider& collider = scene.nodes[ node ].colliders[ 3 ];
        ASSERT_TRUE( COLLIDERSHAPE_CONVEX == collider.shape && 0 == collider.meshIndex && 1 == scene.meshes.size() );
        const CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
        ASSERT_TRUE( 4 == subMesh.GetVertexCount() && 12 == subMesh.indices.size() );

        // the vertex (1, 0, 0) becomes (0, 2, 100)
        ASSERT_TRUE( Near( subMesh.positions[ 0 ], 0.0, 1e-4 ) && Near( subMesh.positions[ 1 ], 2.0, 1e-4 ) && Near( subMesh.positions[ 2 ], 100.0, 1e-4 ) );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_WARNING, "" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Collision: a physics asset puts the body shapes on the bone nodes by name without regard to case and the constraint in the extras of the child bone" )
    try
    {
        for ( UInt32 form=0; form<2; ++form )
        {
            const bool legacyConstraint = 1 == form;
            GUCEF::vector< UInt8 > assetBytes;
            BuildPhysicsAssetPackage( legacyConstraint, assetBytes );
            ASSERT_TRUE( WriteWorkFile( "collision/PA_Test.uasset", assetBytes ) );
            CUnrealObjectPathResolver resolver;
            resolver.AddPackage( "/Game/Collision/PA_Test", WorkVfsPath( "collision/PA_Test.uasset" ) );

            GUCEF::vector< UInt8 > meshBytes;
            BuildSkeletalMeshPackage( true, meshBytes );
            CUnrealPackage meshPackage;
            ASSERT_TRUE( OpenBytes( meshPackage, meshBytes, "collisionskeletal" ) );

            CAssetScene scene;
            CConversionReport report;
            const UInt32 root = scene.AddNode( "SK_Test" );
            const UInt32 pelvis = scene.AddNode( "Pelvis", (Int32) root );
            const UInt32 spine = scene.AddNode( "spine_01", (Int32) pelvis );
            ASSERT_TRUE( 2 == CUnrealCollisionConverter::AddPhysicsAssetColliders( meshPackage, 0, resolver, root, scene, report ) );
            ASSERT_TRUE( 1 == scene.nodes[ pelvis ].colliders.size() && COLLIDERSHAPE_SPHERE == scene.nodes[ pelvis ].colliders[ 0 ].shape );
            ASSERT_TRUE( Near( scene.nodes[ pelvis ].colliders[ 0 ].radius, 12.0, 1e-5 ) && Near( scene.nodes[ pelvis ].colliders[ 0 ].transform.position.z, 10.0, 1e-5 ) );
            ASSERT_TRUE( 1 == scene.nodes[ spine ].colliders.size() && COLLIDERSHAPE_BOX == scene.nodes[ spine ].colliders[ 0 ].shape );
            ASSERT_TRUE( Near( scene.nodes[ spine ].colliders[ 0 ].halfExtents[ 2 ], 10.0, 1e-5 ) );
            ASSERT_TRUE( scene.nodes[ root ].colliders.empty() );

            const CORE::CDataNode* joint = scene.nodes[ spine ].extras.FindChild( "physicsConstraint" );
            ASSERT_TRUE( GUCEF_NULL != joint );
            ASSERT_TRUE( "pelvis" == joint->GetAttributeValue( "parentBone" ).AsString() );
            ASSERT_TRUE( "Spine_01" == joint->GetAttributeValue( "childBone" ).AsString() );
            const CORE::CDataNode* limits = joint->FindChild( "limits" );
            ASSERT_TRUE( GUCEF_NULL != limits );
            ASSERT_TRUE( Near( limits->GetAttributeValue( "swing1Degrees" ).AsFloat64(), 45.0, 1e-5 ) );
            ASSERT_TRUE( Near( limits->GetAttributeValue( "swing2Degrees" ).AsFloat64(), 30.0, 1e-5 ) );
            ASSERT_TRUE( Near( limits->GetAttributeValue( "twistDegrees" ).AsFloat64(), 15.0, 1e-5 ) );
            const CORE::CDataNode* frames = joint->FindChild( "frames" );
            ASSERT_TRUE( GUCEF_NULL != frames && GUCEF_NULL != frames->FindChild( "Pos2" ) && Near( frames->FindChild( "Pos2" )->GetAttributeValue( "z" ).AsFloat64(), 3.0, 1e-5 ) );
            if ( !legacyConstraint )
            {
                const CORE::CDataNode* motions = joint->FindChild( "motions" );
                ASSERT_TRUE( GUCEF_NULL != motions && "ACM_Limited" == motions->GetAttributeValue( "swing1" ).AsString() );
            }

            const CORE::CDataNode* table = scene.nodes[ root ].extras.FindChild( "physicsCollisionDisabled" );
            ASSERT_TRUE( GUCEF_NULL != table && 1 == table->GetNrOfDirectChildNodes() );
            ASSERT_TRUE( "pelvis" == table->GetFirstChild()->GetAttributeValue( "boneA" ).AsString() );
            ASSERT_TRUE( "Spine_01" == table->GetFirstChild()->GetAttributeValue( "boneB" ).AsString() );

            ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "2 colliders (1 boxes, 1 spheres, 0 capsules, 0 convex, 0 trimesh) on 2 bones from the physics asset; 1 constraints kept in the node extras, no joint type in the intermediate" ) );
            ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_WARNING, "" ) );
            DeleteWorkFile( "collision/PA_Test.uasset" );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Collision: a physics asset that is not in the pack and a mesh without physics asset are reported or ignored without colliders" )
    try
    {
        CUnrealObjectPathResolver resolver;
        GUCEF::vector< UInt8 > meshBytes;
        BuildSkeletalMeshPackage( true, meshBytes );
        CUnrealPackage meshPackage;
        ASSERT_TRUE( OpenBytes( meshPackage, meshBytes, "collisionmissing" ) );
        CAssetScene scene;
        CConversionReport report;
        const UInt32 root = scene.AddNode( "SK_Test" );
        ASSERT_TRUE( 0 == CUnrealCollisionConverter::AddPhysicsAssetColliders( meshPackage, 0, resolver, root, scene, report ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_WARNING, "not in the pack" ) );

        GUCEF::vector< UInt8 > plainBytes;
        BuildSkeletalMeshPackage( false, plainBytes );
        CUnrealPackage plainPackage;
        ASSERT_TRUE( OpenBytes( plainPackage, plainBytes, "collisionnoasset" ) );
        CConversionReport quiet;
        ASSERT_TRUE( 0 == CUnrealCollisionConverter::AddPhysicsAssetColliders( plainPackage, 0, resolver, root, scene, quiet ) );
        ASSERT_TRUE( quiet.GetEntries().empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Physical material: the defaults of the class, and every property the reader knows (static friction 0 means the friction, g/cm3 to kg/m3, combine modes only with their override flag)" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildPhysicalMaterialPackage( false, bytes );
        CUnrealPackage plain;
        ASSERT_TRUE( OpenBytes( plain, bytes, "physmatdefault" ) );
        CUnrealPhysicalMaterialReader reader;
        CAssetPhysicalMaterial material;
        ASSERT_TRUE( reader.Read( plain, 0, material ) );
        ASSERT_TRUE( "PM_Test" == material.name && "unreal" == material.source );
        ASSERT_TRUE( Near( material.dynamicFriction, 0.7, 1e-6 ) && Near( material.staticFriction, 0.7, 1e-6 ) && Near( material.restitution, 0.3, 1e-6 ) && Near( material.density, 1000.0, 1e-3 ) );
        ASSERT_TRUE( "average" == material.frictionCombine && "average" == material.restitutionCombine && material.surfaceType.IsNULLOrEmpty() && reader.GetNotes().empty() );

        BuildPhysicalMaterialPackage( true, bytes );
        CUnrealPackage full;
        ASSERT_TRUE( OpenBytes( full, bytes, "physmatfull" ) );
        ASSERT_TRUE( reader.Read( full, 0, material ) );
        ASSERT_TRUE( Near( material.dynamicFriction, 0.2, 1e-6 ) && Near( material.staticFriction, 0.5, 1e-6 ) && Near( material.restitution, 0.6, 1e-6 ) && Near( material.density, 2500.0, 1e-3 ) );
        ASSERT_TRUE( "minimum" == material.frictionCombine && "average" == material.restitutionCombine && "SurfaceType3" == material.surfaceType );
        ASSERT_TRUE( 1 == reader.GetNotes().size() && reader.GetNotes()[ 0 ].HasSubstr( "RaiseMassToPower" ) >= 0 );
        CORE::CString problem;
        ASSERT_TRUE( material.IsValid( problem ) );
        ASSERT_FALSE( reader.Read( full, 5, material ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Physical material: a PhysicalMaterial package becomes a physicalMaterial data object whose payload is the gupphysmat document" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildPhysicalMaterialPackage( true, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( OpenBytes( package, bytes, "physmatobject" ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( CUnrealPhysicalMaterialConverter::AddToScene( package, 0, "Content/Collision/PM_Test.uasset", scene, report ) );
        ASSERT_TRUE( 1 == scene.dataObjects.size() && scene.physicalMaterials.empty() );
        const CAssetDataObject& object = scene.dataObjects[ 0 ];
        ASSERT_TRUE( "PM_Test" == object.name && CAssetDataObject::KindPhysicalMaterial == object.kind && "PhysicalMaterial" == object.className );
        ASSERT_TRUE( "gupphysmat" == object.payload.GetAttributeValueOrChildValueByName( "format" ).AsString() );
        CAssetPhysicalMaterial back;
        ASSERT_TRUE( back.Deserialize( object.payload ) && "SurfaceType3" == back.surfaceType && Near( back.density, 2500.0, 1e-3 ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "Physical material: friction" ) && 0 == CountReportItems( report, REPORTITEM_ERROR, "ysical material" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Physical material: the body setup of a mesh names its material, the colliders carry the index, two meshes with the same material share one entry" )
    try
    {
        GUCEF::vector< UInt8 > materialBytes;
        BuildPhysicalMaterialPackage( true, materialBytes );
        ASSERT_TRUE( WriteWorkFile( "collision/PM_Test.uasset", materialBytes ) );
        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( "/Game/Collision/PM_Test", WorkVfsPath( "collision/PM_Test.uasset" ) );

        GUCEF::vector< UInt8 > bytes;
        BuildStaticMeshPackage( -9, 522, 1012, false, true, true, bytes, "/Game/Collision/PM_Test", "PM_Test" );
        CUnrealPackage package;
        ASSERT_TRUE( OpenBytes( package, bytes, "collisionphysmat" ) );
        CAssetScene scene;
        CConversionReport report;
        scene.meshes.push_back( CAssetMesh() );
        const UInt32 first = scene.AddNode( "SM_A" );
        const UInt32 firstLod = scene.AddNode( "SM_A_LOD0", (Int32) first );
        scene.nodes[ firstLod ].mesh = 0;
        const UInt32 second = scene.AddNode( "SM_B" );
        ASSERT_TRUE( 2 == CUnrealCollisionConverter::AddStaticMeshColliders( package, 0, first, resolver, scene, report ) );
        ASSERT_TRUE( 1 == CUnrealCollisionConverter::AddStaticMeshColliders( package, 0, second, resolver, scene, report ) );

        // the sphere and the complex trimesh of the first mesh, the sphere of the second, one material
        ASSERT_TRUE( 1 == scene.physicalMaterials.size() && "PM_Test" == scene.physicalMaterials[ 0 ].name && "SurfaceType3" == scene.physicalMaterials[ 0 ].surfaceType );
        ASSERT_TRUE( 2 == scene.nodes[ first ].colliders.size() && 0 == scene.nodes[ first ].colliders[ 0 ].physicalMaterial && 0 == scene.nodes[ first ].colliders[ 1 ].physicalMaterial );
        ASSERT_TRUE( !scene.nodes[ second ].colliders.empty() && 0 == scene.nodes[ second ].colliders[ 0 ].physicalMaterial );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_WARNING, "ysical material" ) && 0 == CountReportItems( report, REPORTITEM_ERROR, "ysical material" ) );

        // a body without a material names none: the default material of the physics engine
        GUCEF::vector< UInt8 > noMaterial;
        BuildStaticMeshPackage( -9, 522, 1012, false, false, true, noMaterial );
        CUnrealPackage plainPackage;
        ASSERT_TRUE( OpenBytes( plainPackage, noMaterial, "collisionnophysmat" ) );
        CAssetScene plainScene;
        CConversionReport plainReport;
        const UInt32 plainNode = plainScene.AddNode( "SM_C" );
        ASSERT_TRUE( 4 == CUnrealCollisionConverter::AddStaticMeshColliders( plainPackage, 0, plainNode, resolver, plainScene, plainReport ) );
        ASSERT_TRUE( plainScene.physicalMaterials.empty() && -1 == plainScene.nodes[ plainNode ].colliders[ 0 ].physicalMaterial );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Physical material: the engine default physical material is declared once with the values of its class defaults, a material that is not in the pack gives -1 and a warning" )
    try
    {
        CUnrealObjectPathResolver resolver;
        CAssetScene scene;
        CConversionReport report;
        const Int32 first = CUnrealPhysicalMaterialReader::AddReferenced( "/Engine/EngineMaterials/DefaultPhysicalMaterial.DefaultPhysicalMaterial", resolver, scene, report );
        const Int32 again = CUnrealPhysicalMaterialReader::AddReferenced( "/Engine/EngineMaterials/DefaultPhysicalMaterial.DefaultPhysicalMaterial", resolver, scene, report );
        ASSERT_TRUE( 0 == first && 0 == again && 1 == scene.physicalMaterials.size() );
        ASSERT_TRUE( "DefaultPhysicalMaterial" == scene.physicalMaterials[ 0 ].name && scene.physicalMaterials[ 0 ].HasSameValues( CAssetPhysicalMaterial() ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "engine default physical material" ) && 0 == CountReportItems( report, REPORTITEM_WARNING, "ysical material" ) );

        ASSERT_TRUE( -1 == CUnrealPhysicalMaterialReader::AddReferenced( "/Game/Collision/PM_Missing.PM_Missing", resolver, scene, report ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_WARNING, "not in the pack" ) && 1 == scene.physicalMaterials.size() );
        ASSERT_TRUE( -1 == CUnrealPhysicalMaterialReader::AddReferenced( CORE::CString::Empty, resolver, scene, report ) && -1 == CUnrealPhysicalMaterialReader::AddReferenced( "None", resolver, scene, report ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_WARNING, "ysical material" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
