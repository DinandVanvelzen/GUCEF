/*
 *  assetpluginUNREAL_TestApp: Tests of the IK rig and retargeter readers and converter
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

#include "AssetConverterLib.h"
#include "gucefANIMATION_CIkRigDefinition.h"
#include "gucefANIMATION_CRetargeterDefinition.h"

#include "assetpluginUNREAL_UnrealVersions.h"
#include "assetpluginUNREAL_CUnrealCustomVersion.h"
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#include "assetpluginUNREAL_CUnrealIkRigReader.h"
#include "assetpluginUNREAL_CUnrealRetargeterReader.h"
#include "assetpluginUNREAL_CUnrealRigConverter.h"
#include "assetpluginUNREAL_CUnrealSkeletonReader.h"
#include "assetpluginUNREAL_CUnrealSkeletonRigFacts.h"

#include "TestUnrealSupport.h"
#include "TestUnrealWriter.h"

#include "TestUnrealRigs.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

static CTestType T( const char* name ) { return CTestType( name ); }
static CTestType T( const char* name, const CTestType& a ) { return CTestType( name, a ); }
static CTestType T( const char* name, const CTestType& a, const CTestType& b ) { return CTestType( name, a, b ); }

static bool
Near( Float64 a, Float64 b )
{
    return fabs( a - b ) < 1e-3;
}

/** The items of the report of the given kind whose message holds the text; an empty text matches every item */
static UInt32
CountReportItems( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
{GUCEF_TRACE;

    UInt32 count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && ( text.IsNULLOrEmpty() || entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 ) )
                ++count;
    return count;
}

/** The notes of a reader that hold the text */
static UInt32
CountNotes( const CORE::CString::StringVector& notes, const CORE::CString& text )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<notes.size(); ++i )
        if ( notes[ i ].HasSubstr( text ) >= 0 )
            ++count;
    return count;
}

/** Logs the line of a failed check of a document and gives false */
static bool
CheckFailed( UInt32 line )
{GUCEF_TRACE;

    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Rig document check failed at line " << line );
    return false;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      WRITERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A package with the imports the rig assets need */
class SRigPackage
{
    public:

    CTestPackageWriter writer;
    Int32 scriptPackage;

    SRigPackage( Int32 legacy, Int32 ue4, Int32 ue5 )
        : writer( legacy, ue4, ue5 )
        , scriptPackage( 0 )
    {
        scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/IKRig" );
    }

    Int32 Class( const char* name ) { return writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, name ); }
    Int32 Struct( const char* name ) { return writer.AddImport( "/Script/CoreUObject", "ScriptStruct", scriptPackage, name ); }
    bool IsWide( void ) const { return writer.ue5 >= UE5_LARGE_WORLD_COORDINATES; }
};

static void
WName( SRigPackage& pkg, CTestPropertyWriter& p, const char* name, const char* value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "NameProperty" ) );
    pkg.writer.names.WriteName( p.Out(), value );
    p.End( o );
}

static void
WFloat( CTestPropertyWriter& p, const char* name, double value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "FloatProperty" ) );
    p.Out().F32( (Float32) value );
    p.End( o );
}

static void
WInt( CTestPropertyWriter& p, const char* name, Int32 value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "IntProperty" ) );
    p.Out().I32( value );
    p.End( o );
}

static void
WBool( CTestPropertyWriter& p, const char* name, bool value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "BoolProperty" ), value );
    p.End( o );
}

static void
WObject( CTestPropertyWriter& p, const char* name, Int32 packageIndex )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ObjectProperty" ) );
    p.Out().I32( packageIndex );
    p.End( o );
}

static void
WEnum( SRigPackage& pkg, CTestPropertyWriter& p, const char* name, const char* enumName, const char* value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ByteProperty", T( enumName ) ) );
    pkg.writer.names.WriteName( p.Out(), value );
    p.End( o );
}

static void
WNameArray( SRigPackage& pkg, CTestPropertyWriter& p, const char* name, const char* const* values, UInt32 count )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ArrayProperty", T( "NameProperty" ) ) );
    p.Out().I32( (Int32) count );
    for ( UInt32 i=0; i<count; ++i )
        pkg.writer.names.WriteName( p.Out(), values[ i ] );
    p.End( o );
}

static void
WIntArray( CTestPropertyWriter& p, const char* name, const Int32* values, UInt32 count )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ArrayProperty", T( "IntProperty" ) ) );
    p.Out().I32( (Int32) count );
    for ( UInt32 i=0; i<count; ++i )
        p.Out().I32( values[ i ] );
    p.End( o );
}

static void
WObjectArray( CTestPropertyWriter& p, const char* name, const Int32* values, UInt32 count )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ArrayProperty", T( "ObjectProperty" ) ) );
    p.Out().I32( (Int32) count );
    for ( UInt32 i=0; i<count; ++i )
        p.Out().I32( values[ i ] );
    p.End( o );
}

/** A soft object path in the form of the package version */
static void
WSoftObject( SRigPackage& pkg, CTestPropertyWriter& p, const char* name, const char* packageName, const char* assetName )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "SoftObjectProperty" ) );
    CTestByteWriter& b = p.Out();
    CUnrealSoftObjectPath path;
    path.packageName = packageName;
    path.assetName = assetName;
    if ( pkg.writer.ue5 >= UE5_ADD_SOFTOBJECTPATH_LIST )
    {
        pkg.writer.softPaths.push_back( path );
        b.I32( (Int32) pkg.writer.softPaths.size() - 1 );
    }
    else
    {
        pkg.writer.names.WriteName( b, path.packageName );
        pkg.writer.names.WriteName( b, path.assetName );
        b.Str( path.subPath );
    }
    p.End( o );
}

/** A vector struct in its binary form */
static void
WVector( SRigPackage& pkg, CTestPropertyWriter& p, const char* name, double x, double y, double z )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "Vector" ), false, 0, p.IsNewLayout() );
    CTestByteWriter& b = p.Out();
    const double values[ 3 ] = { x, y, z };
    for ( UInt32 c=0; c<3; ++c )
    {
        if ( pkg.IsWide() ) b.F64( values[ c ] );
        else b.F32( (Float32) values[ c ] );
    }
    p.End( o );
}

/** An array of tagged structs: Begin, then per element the properties and None(), then End */
class SRigStructArray
{
    public:

    CTestPropertyWriter::SOpen outer;
    CTestPropertyWriter::SOpen inner;
};

static SRigStructArray
BeginStructArray( CTestPropertyWriter& p, const char* name, const char* structName, UInt32 count )
{
    SRigStructArray a;
    a.outer = p.Begin( name, T( "ArrayProperty", StructType( structName ) ) );
    p.Out().I32( (Int32) count );
    if ( !p.IsNewLayout() )
        a.inner = p.BeginInnerStructTag( name, structName );
    return a;
}

static void
EndStructArray( CTestPropertyWriter& p, const SRigStructArray& a )
{
    if ( !p.IsNewLayout() )
        p.End( a.inner );
    p.End( a.outer );
}

/** A transform as the readers expect it: translation in model space, identity rotation and scale */
class SRigTransform
{
    public:

    double translation[ 3 ];
};

static void
WriteTaggedMember( CTestPropertyWriter& p, CTestByteWriter& b, bool wide, const char* member, const char* structName, const double* values, UInt32 count )
{
    CTestPropertyWriter::SOpen o = p.Begin( member, StructType( structName ), false, 0, p.IsNewLayout() );
    for ( UInt32 c=0; c<count; ++c )
    {
        if ( wide ) b.F64( values[ c ] );
        else b.F32( (Float32) values[ c ] );
    }
    p.End( o );
}

/** An array of transforms: the binary form, or the tagged members that the editor packages of UE 5.0 and 5.1 hold */
static void
WTransformArray( SRigPackage& pkg, CTestPropertyWriter& p, const char* name, bool tagged, const GUCEF::vector< SRigTransform >& transforms )
{
    CTestByteWriter& b = p.Out();
    const bool wide = pkg.IsWide();
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ArrayProperty", StructType( "Transform" ) ), false, 0, p.IsNewLayout() && !tagged );
    b.I32( (Int32) transforms.size() );
    CTestPropertyWriter::SOpen inner;
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( name, "Transform" );
    for ( size_t t=0; t<transforms.size(); ++t )
    {
        const double rotation[ 4 ] = { 0.0, 0.0, 0.0, 1.0 };
        const double scale[ 3 ] = { 1.0, 1.0, 1.0 };
        if ( tagged )
        {
            WriteTaggedMember( p, b, wide, "Rotation", "Quat", rotation, 4 );
            WriteTaggedMember( p, b, wide, "Translation", "Vector", transforms[ t ].translation, 3 );
            WriteTaggedMember( p, b, wide, "Scale3D", "Vector", scale, 3 );
            p.None();
            continue;
        }
        const double* groups[ 3 ] = { rotation, transforms[ t ].translation, scale };
        const UInt32 counts[ 3 ] = { 4, 3, 3 };
        for ( UInt32 g=0; g<3; ++g )
            for ( UInt32 c=0; c<counts[ g ]; ++c )
            {
                if ( wide ) b.F64( groups[ g ][ c ] );
                else b.F32( (Float32) groups[ g ][ c ] );
            }
    }
    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( o );
}

/** The instanced struct values: the version byte of the older packages, the script struct, the size and the tagged properties */
class SRigInstanced
{
    public:

    size_t sizeAt;
    size_t start;
};

static SRigInstanced
BeginInstanced( CTestByteWriter& b, Int32 structImport )
{
    SRigInstanced s;
    b.I32( structImport );
    s.sizeAt = b.Size();
    b.I32( 0 );
    s.start = b.Size();
    return s;
}

static void
EndInstanced( CTestPropertyWriter& p, const SRigInstanced& s )
{
    p.None();
    p.Out().Patch32( s.sizeAt, (Int32) ( p.Out().Size() - s.start ) );
}

static SRigStructArray
BeginInstancedArray( CTestPropertyWriter& p, const char* name, UInt32 count )
{
    SRigStructArray a;
    a.outer = p.Begin( name, T( "ArrayProperty", StructType( "InstancedStruct" ) ), false, 0, p.IsNewLayout() );
    p.Out().I32( (Int32) count );
    if ( !p.IsNewLayout() )
        a.inner = p.BeginInnerStructTag( name, "InstancedStruct" );
    return a;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IK RIG PACKAGES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 RigBoneCount = 5;
static const char* const RigBoneNames[ RigBoneCount ] = { "root", "pelvis", "spine", "thigh_l", "foot_l" };
static const Int32 RigBoneParents[ RigBoneCount ] = { -1, 0, 1, 1, 3 };

/** The forms of the IK rig the tests write */
class SIkRigForm
{
    public:

    bool tagged;            /**< the reference pose transforms are tagged properties */
    bool solverStack;       /**< the solvers are instanced structs of 5.6 (SolverStack) instead of the objects of 5.1 to 5.5 */
    bool noBones;           /**< the skeleton lists no bones */
    bool missingParent;     /**< one parent index too few */
    bool unknownGoal;       /**< the leg chain names a goal that the rig does not have */
};

static void
WriteRigSkeleton( SRigPackage& pkg, CTestPropertyWriter& p, const SIkRigForm& form )
{
    CTestPropertyWriter::SOpen o = p.Begin( "Skeleton", StructType( "IKRigSkeleton" ) );
    const UInt32 count = form.noBones ? 0 : RigBoneCount;
    WNameArray( pkg, p, "BoneNames", RigBoneNames, count );
    WIntArray( p, "ParentIndices", RigBoneParents, form.missingParent && count > 0 ? count - 1 : count );
    GUCEF::vector< SRigTransform > pose;
    static const double positions[ RigBoneCount ][ 3 ] = { { 0, 0, 0 }, { 0, 0, 90 }, { 0, 0, 100 }, { 10, 0, 85 }, { 10, 0, 5 } };
    for ( UInt32 b=0; b<count; ++b )
    {
        SRigTransform t;
        t.translation[ 0 ] = positions[ b ][ 0 ]; t.translation[ 1 ] = positions[ b ][ 1 ]; t.translation[ 2 ] = positions[ b ][ 2 ];
        pose.push_back( t );
    }
    WTransformArray( pkg, p, "RefPoseGlobal", form.tagged, pose );
    p.None();
    p.End( o );
}

static void
WriteRigDefinition( SRigPackage& pkg, CTestPropertyWriter& p, const SIkRigForm& form )
{
    CTestPropertyWriter::SOpen o = p.Begin( "RetargetDefinition", StructType( "RetargetDefinition" ) );
    WName( pkg, p, "RootBone", "pelvis" );
    SRigStructArray chains = BeginStructArray( p, "BoneChains", "BoneChain", 2 );
    WName( pkg, p, "ChainName", "Spine" ); WName( pkg, p, "StartBone", "spine" ); WName( pkg, p, "EndBone", "spine" ); p.None();
    WName( pkg, p, "ChainName", "LeftLeg" ); WName( pkg, p, "StartBone", "thigh_l" ); WName( pkg, p, "EndBone", "foot_l" );
    WName( pkg, p, "IKGoalName", form.unknownGoal ? "NoSuchGoal" : "LeftFoot" ); p.None();
    EndStructArray( p, chains );
    p.None();
    p.End( o );
}

/** The package of the IK rig "IK_Test": the rig is export 0, the goal 1; the object form adds the solver 2, its effector 3 and the bone settings 4 */
static void
BuildIkRigPackage( Int32 legacy, Int32 ue4, Int32 ue5, const SIkRigForm& form, GUCEF::vector< UInt8 >& bytes )
{
    SRigPackage pkg( legacy, ue4, ue5 );
    CTestPackageWriter& writer = pkg.writer;
    writer.packageName = "/Game/Rigs/IK_Test";
    if ( form.solverStack )
        writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::InstancedStructCustomVersion(), 1 ) );
    const Int32 rigClass = pkg.Class( "IKRigDefinition" );
    const Int32 goalClass = pkg.Class( "IKRigEffectorGoal" );
    const Int32 solverClass = pkg.Class( "IKRigPBIKSolver" );
    const Int32 effectorClass = pkg.Class( "IKRigFBIKEffector" );
    const Int32 boneClass = pkg.Class( "IKRigFBIKBoneSettings" );
    const Int32 stackStruct = pkg.Struct( "IKRigFullBodyIKSolver" );
    const Int32 otherStruct = pkg.Struct( "IKRigOtherSolver" );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    WriteRigSkeleton( pkg, p, form );
    static const Int32 goals[ 1 ] = { 2 };
    WObjectArray( p, "Goals", goals, 1 );
    if ( !form.solverStack )
    {
        static const Int32 solvers[ 1 ] = { 3 };
        WObjectArray( p, "Solvers", solvers, 1 );
    }
    else
    {
        SRigStructArray stack = BeginInstancedArray( p, "SolverStack", 2 );
        SRigInstanced s = BeginInstanced( body, stackStruct );
        WBool( p, "bIsEnabled", true );
        CTestPropertyWriter::SOpen settings = p.Begin( "Settings", StructType( "FBIKSolverSettings" ) );
        WName( pkg, p, "RootBone", "pelvis" );
        WInt( p, "Iterations", 12 );
        WEnum( pkg, p, "RootBehavior", "EPBIKRootBehavior", "EPBIKRootBehavior::Free" );
        p.None();
        p.End( settings );
        SRigStructArray goalSettings = BeginStructArray( p, "AllGoalSettings", "FBIKGoalSettings", 1 );
        WName( pkg, p, "Goal", "LeftFoot" ); WName( pkg, p, "BoneName", "foot_l" ); WInt( p, "ChainDepth", 3 ); WFloat( p, "StrengthAlpha", 0.5 ); p.None();
        EndStructArray( p, goalSettings );
        SRigStructArray boneSettings = BeginStructArray( p, "AllBoneSettings", "FBIKBoneSettings", 1 );
        WName( pkg, p, "Bone", "spine" ); WEnum( pkg, p, "X", "EPBIKLimitType", "EPBIKLimitType::Locked" ); WFloat( p, "RotationStiffness", 0.25 ); p.None();
        EndStructArray( p, boneSettings );
        EndInstanced( p, s );
        s = BeginInstanced( body, otherStruct );
        EndInstanced( p, s );
        if ( !p.IsNewLayout() )
            p.End( stack.inner );
        p.End( stack.outer );
    }
    WriteRigDefinition( pkg, p, form );
    p.None();
    writer.AddExport( rigClass, 0, "IK_Test", body );

    // the goal
    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter g( body, writer.names, writer.ue4, writer.ue5 );
        WName( pkg, g, "GoalName", "LeftFoot" );
        WName( pkg, g, "BoneName", "foot_l" );
        g.None();
    }
    writer.AddExport( goalClass, 0, "IKRigEffectorGoal_0", body );

    if ( !form.solverStack )
    {
        // the solver with its effector and bone settings
        body = CTestByteWriter();
        writer.BeginBody( body );
        {
            CTestPropertyWriter s( body, writer.names, writer.ue4, writer.ue5 );
            WName( pkg, s, "RootBone", "pelvis" );
            WInt( s, "Iterations", 15 );
            WFloat( s, "MassMultiplier", 2.0 );
            WBool( s, "bAllowStretch", true );
            WBool( s, "bIsEnabled", false );
            WEnum( pkg, s, "RootBehavior", "EPBIKRootBehavior", "EPBIKRootBehavior::Free" );
            static const Int32 effectors[ 1 ] = { 4 };
            static const Int32 bones[ 1 ] = { 5 };
            WObjectArray( s, "Effectors", effectors, 1 );
            WObjectArray( s, "BoneSettings", bones, 1 );
            s.None();
        }
        writer.AddExport( solverClass, 0, "IKRigPBIKSolver_0", body );

        body = CTestByteWriter();
        writer.BeginBody( body );
        {
            CTestPropertyWriter e( body, writer.names, writer.ue4, writer.ue5 );
            WName( pkg, e, "GoalName", "LeftFoot" );
            WName( pkg, e, "BoneName", "foot_l" );
            WInt( e, "ChainDepth", 2 );
            WFloat( e, "StrengthAlpha", 0.5 );
            WFloat( e, "PullChainAlpha", 0.75 );
            e.None();
        }
        writer.AddExport( effectorClass, 0, "IKRigFBIKEffector_0", body );

        body = CTestByteWriter();
        writer.BeginBody( body );
        {
            CTestPropertyWriter s( body, writer.names, writer.ue4, writer.ue5 );
            WName( pkg, s, "Bone", "spine" );
            WFloat( s, "RotationStiffness", 0.25 );
            WEnum( pkg, s, "X", "EPBIKLimitType", "EPBIKLimitType::Limited" );
            WFloat( s, "MinX", -10.0 );
            WFloat( s, "MaxX", 20.0 );
            s.None();
        }
        writer.AddExport( boneClass, 0, "IKRigFBIKBoneSettings_0", body );
    }
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** Reads the IK rig of the package and puts the document in its typed form */
static bool
ReadIkRig( const GUCEF::vector< UInt8 >& bytes, CUnrealIkRigReader& reader, CAssetRigDocument& document, ANIMATION::CIkRigDefinition& rig )
{GUCEF_TRACE;

    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "rig" ) )
        return CheckFailed( __LINE__ );
    if ( !reader.Read( package, 0, document ) )
        return CheckFailed( __LINE__ );
    return CAssetRigDocument::KindIkRig == document.kind && rig.Deserialize( document.document, CORE::CDataNodeSerializableSettings() );
}

/** The parts of the IK rig that both solver forms give */
static bool
CheckIkRigCommon( const CAssetRigDocument& document, const ANIMATION::CIkRigDefinition& rig )
{GUCEF_TRACE;

    if ( "IK_Test" != document.name || RigBoneCount != rig.bones.size() )
        return CheckFailed( __LINE__ );
    for ( UInt32 b=0; b<RigBoneCount; ++b )
        if ( RigBoneNames[ b ] != rig.bones[ b ].name || RigBoneParents[ b ] != rig.bones[ b ].parent )
            return CheckFailed( __LINE__ );
    if ( !Near( rig.bones[ 1 ].refGlobal.position.z, 90.0 ) || !Near( rig.bones[ 4 ].refGlobal.position.x, 10.0 ) || !Near( rig.bones[ 4 ].refGlobal.position.z, 5.0 ) )
        return CheckFailed( __LINE__ );
    if ( !Near( rig.bones[ 3 ].refGlobal.rotation.w, 1.0 ) || !Near( rig.bones[ 3 ].refGlobal.scale.y, 1.0 ) )
        return CheckFailed( __LINE__ );
    if ( 1 != rig.goals.size() || "LeftFoot" != rig.goals[ 0 ].name || "foot_l" != rig.goals[ 0 ].bone )
        return CheckFailed( __LINE__ );
    if ( "pelvis" != rig.retargetRoot || 2 != rig.chains.size() )
        return CheckFailed( __LINE__ );
    const ANIMATION::CIkRigDefinition::SChain* leg = rig.FindChain( "LeftLeg" );
    const ANIMATION::CIkRigDefinition::SChain* spine = rig.FindChain( "Spine" );
    if ( GUCEF_NULL == leg || GUCEF_NULL == spine )
        return CheckFailed( __LINE__ );
    return "thigh_l" == leg->start && "foot_l" == leg->end && "LeftFoot" == leg->goal && "spine" == spine->start && spine->goal.IsNULLOrEmpty();
}

static Float64
Number( const CORE::CDataNode* node, const char* attribute )
{
    return GUCEF_NULL == node ? -1.0e30 : (Float64) node->GetAttributeValue( attribute ).AsFloat32();
}

static const CORE::CDataNode*
NthChild( const CORE::CDataNode* parent, UInt32 index )
{
    if ( GUCEF_NULL == parent )
        return GUCEF_NULL;
    const CORE::CDataNode* node = parent->GetFirstChild();
    while ( GUCEF_NULL != node && index > 0 )
    {
        node = node->GetNext();
        --index;
    }
    return node;
}

/*-------------------------------------------------------------------------*/

/** The solver of the object form: PBIK with an effector and the bone settings of the spine */
static bool
CheckObjectSolver( const ANIMATION::CIkRigDefinition& rig )
{GUCEF_TRACE;

    if ( 1 != rig.solvers.size() )
        return CheckFailed( __LINE__ );
    const CORE::CDataNode& solver = rig.solvers[ 0 ];
    if ( ANIMATION::CIkRigDefinition::FullBodyIkSolverType != solver.GetAttributeValue( "type" ).AsString() || ANIMATION::CIkRigDefinition::IsSolverEnabled( solver ) )
        return CheckFailed( __LINE__ );
    if ( "pelvis" != solver.GetAttributeValue( "rootBone" ).AsString() || 15 != solver.GetAttributeValue( "iterations" ).AsInt32() || !Near( 2.0, Number( &solver, "massMultiplier" ) ) )
        return CheckFailed( __LINE__ );
    if ( !solver.GetAttributeValue( "allowStretch" ).AsBool() || "free" != solver.GetAttributeValue( "rootBehavior" ).AsString() )
        return CheckFailed( __LINE__ );
    const CORE::CDataNode* goals = solver.FindChild( "goals" );
    const CORE::CDataNode* goal = NthChild( goals, 0 );
    if ( GUCEF_NULL == goals || 1 != goals->GetNrOfDirectChildNodes() || GUCEF_NULL == goal )
        return CheckFailed( __LINE__ );
    if ( "LeftFoot" != goal->GetAttributeValue( "goal" ).AsString() || "foot_l" != goal->GetAttributeValue( "bone" ).AsString() || 2 != goal->GetAttributeValue( "chainDepth" ).AsInt32() )
        return CheckFailed( __LINE__ );
    if ( !Near( 0.5, Number( goal, "strengthAlpha" ) ) || !Near( 0.75, Number( goal, "pullChainAlpha" ) ) )
        return CheckFailed( __LINE__ );
    const CORE::CDataNode* bone = NthChild( solver.FindChild( "bones" ), 0 );
    if ( GUCEF_NULL == bone || "spine" != bone->GetAttributeValue( "bone" ).AsString() || "limited" != bone->GetAttributeValue( "x" ).AsString() )
        return CheckFailed( __LINE__ );
    return Near( 0.25, Number( bone, "rotationStiffness" ) ) && Near( -10.0, Number( bone, "minX" ) ) && Near( 20.0, Number( bone, "maxX" ) ) && "free" == bone->GetAttributeValue( "y" ).AsString();
}

/*-------------------------------------------------------------------------*/

/** The solver stack of 5.6: the full body IK solver and an unknown solver that is kept without settings */
static bool
CheckStackSolvers( const ANIMATION::CIkRigDefinition& rig )
{GUCEF_TRACE;

    if ( 2 != rig.solvers.size() )
        return CheckFailed( __LINE__ );
    const CORE::CDataNode& solver = rig.solvers[ 0 ];
    if ( ANIMATION::CIkRigDefinition::FullBodyIkSolverType != solver.GetAttributeValue( "type" ).AsString() || !ANIMATION::CIkRigDefinition::IsSolverEnabled( solver ) )
        return CheckFailed( __LINE__ );
    if ( "pelvis" != solver.GetAttributeValue( "rootBone" ).AsString() || 12 != solver.GetAttributeValue( "iterations" ).AsInt32() || "free" != solver.GetAttributeValue( "rootBehavior" ).AsString() )
        return CheckFailed( __LINE__ );
    const CORE::CDataNode* goal = NthChild( solver.FindChild( "goals" ), 0 );
    const CORE::CDataNode* bone = NthChild( solver.FindChild( "bones" ), 0 );
    if ( GUCEF_NULL == goal || GUCEF_NULL == bone )
        return CheckFailed( __LINE__ );
    if ( "LeftFoot" != goal->GetAttributeValue( "goal" ).AsString() || 3 != goal->GetAttributeValue( "chainDepth" ).AsInt32() || !Near( 0.5, Number( goal, "strengthAlpha" ) ) )
        return CheckFailed( __LINE__ );
    if ( "spine" != bone->GetAttributeValue( "bone" ).AsString() || "locked" != bone->GetAttributeValue( "x" ).AsString() )
        return CheckFailed( __LINE__ );
    return "IKRigOtherSolver" == rig.solvers[ 1 ].GetAttributeValue( "type" ).AsString();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      RETARGETER PACKAGES                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const SourceRigPackage = "/Game/Rigs/IK_Source";
static const char* const TargetRigPackage = "/Game/Rigs/IK_Target";

/** The forms of the retargeter the tests write: 1 (UE 5.0), 2 (5.1 to 5.3), 3 (5.4 and 5.5) and 4 (5.6) */
class SRetargeterForm
{
    public:

    UInt32 form;
    bool duplicateOpName;       /**< form 4: two operations with the same name */
};

static void
WriteRigAssets( SRigPackage& pkg, CTestPropertyWriter& p )
{
    WSoftObject( pkg, p, "SourceIKRigAsset", SourceRigPackage, "IK_Source" );
    WSoftObject( pkg, p, "TargetIKRigAsset", TargetRigPackage, "IK_Target" );
}

/** The retarget poses: the default pose of the target with a root offset and a rotation offset of one bone */
static void
WritePoses( SRigPackage& pkg, CTestPropertyWriter& p, const char* poses, const char* current )
{
    CTestByteWriter& b = p.Out();
    CTestPropertyWriter::SOpen o = p.Begin( poses, T( "MapProperty", T( "NameProperty" ), StructType( "IKRetargetPose" ) ) );
    b.I32( 0 );
    b.I32( 1 );
    pkg.writer.names.WriteName( b, "Default Pose" );
    WVector( pkg, p, "RootTranslationOffset", 0.0, 0.0, 5.0 );
    CTestPropertyWriter::SOpen offsets = p.Begin( "BoneRotationOffsets", T( "MapProperty", T( "NameProperty" ), StructType( "Quat" ) ), false, 0, p.IsNewLayout() );
    b.I32( 0 );
    b.I32( 1 );
    pkg.writer.names.WriteName( b, "thigh_l" );
    const double quat[ 4 ] = { 0.0, 0.0, 0.70711, 0.70711 };
    for ( UInt32 c=0; c<4; ++c )
    {
        if ( pkg.IsWide() ) b.F64( quat[ c ] );
        else b.F32( (Float32) quat[ c ] );
    }
    p.End( offsets );
    p.None();
    p.End( o );
    WName( pkg, p, current, "Default Pose" );
}

/** The chain object of the releases with grouped settings: the leg chain has IK, speed planting and no FK, the spine has FK and a pole vector matching */
static void
WriteGroupedChain( SRigPackage& pkg, CTestPropertyWriter& p, UInt32 kind )
{
    if ( 0 == kind )
        WName( pkg, p, "SourceChain", "Spine" );
    if ( 1 == kind )
        WName( pkg, p, "SourceChain", "Leg_L" );
    WName( pkg, p, "TargetChain", 0 == kind ? "Spine" : ( 1 == kind ? "LeftLeg" : "Extra" ) );
    CTestPropertyWriter::SOpen settings = p.Begin( "Settings", StructType( "TargetChainSettings" ) );
    CTestPropertyWriter::SOpen fk = p.Begin( "FK", StructType( "TargetChainFKSettings" ) );
    WBool( p, "EnableFK", 1 != kind );
    WEnum( pkg, p, "RotationMode", "ERetargetRotationMode", "ERetargetRotationMode::None" );
    WFloat( p, "RotationAlpha", 0.5 );
    WEnum( pkg, p, "TranslationMode", "ERetargetTranslationMode", "ERetargetTranslationMode::GloballyScaled" );
    WFloat( p, "TranslationAlpha", 0.25 );
    if ( 0 == kind )
        WFloat( p, "PoleVectorMatching", 0.5 );
    p.None();
    p.End( fk );
    CTestPropertyWriter::SOpen ik = p.Begin( "IK", StructType( "TargetChainIKSettings" ) );
    WBool( p, "EnableIK", 1 == kind );
    WFloat( p, "BlendToSource", 0.25 );
    WBool( p, "bAffectedByIKWarping", 1 != kind );
    p.None();
    p.End( ik );
    CTestPropertyWriter::SOpen speed = p.Begin( "SpeedPlanting", StructType( "TargetChainSpeedPlantingSettings" ) );
    WBool( p, "EnableSpeedPlanting", 1 == kind );
    WName( pkg, p, "SpeedCurveName", "Speed" );
    WFloat( p, "SpeedThreshold", 20.0 );
    WFloat( p, "UnplantStiffness", 100.0 );
    WFloat( p, "UnplantCriticalDamping", 0.5 );
    p.None();
    p.End( speed );
    p.None();
    p.End( settings );
    p.None();
}

/** The chain object of 5.0: one flat object */
static void
WriteFlatChain( SRigPackage& pkg, CTestPropertyWriter& p, UInt32 kind )
{
    WName( pkg, p, "SourceChain", 0 == kind ? "Spine" : "Leg_L" );
    WName( pkg, p, "TargetChain", 0 == kind ? "Spine" : "LeftLeg" );
    WBool( p, "CopyPoseUsingFK", 0 == kind );
    WEnum( pkg, p, "RotationMode", "ERetargetRotationMode", "ERetargetRotationMode::OneToOne" );
    WFloat( p, "RotationAlpha", 0.5 );
    WBool( p, "DriveIKGoal", 1 == kind );
    WBool( p, "bUseSpeedCurveToPlantIK", 1 == kind );
    WFloat( p, "VelocityThreshold", 30.0 );
    p.None();
}

static void
WriteRootAndGlobalSettings( SRigPackage& pkg, CTestPackageWriter& writer, Int32 rootClass, Int32 globalClass )
{
    CTestByteWriter body;
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen pelvis = p.Begin( "SourcePelvisBone", StructType( "BoneReference" ) );
        WName( pkg, p, "BoneName", "pelvis" );
        p.None();
        p.End( pelvis );
        WFloat( p, "RotationAlpha", 0.5 );
        WFloat( p, "ScaleVertical", 2.0 );
        p.None();
    }
    writer.AddExport( rootClass, 0, "IKRetargetRootSettings_0", body );

    body = CTestByteWriter();
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WBool( p, "bEnableRoot", false );
        WBool( p, "bEnableFK", true );
        WBool( p, "bEnableIK", true );
        WBool( p, "bWarping", true );
        WEnum( pkg, p, "DirectionSource", "EWarpingDirectionSource", "EWarpingDirectionSource::Chain" );
        WName( pkg, p, "DirectionChain", "Spine" );
        WEnum( pkg, p, "ForwardDirection", "EBasicAxis", "EBasicAxis::NegY" );
        WFloat( p, "WarpForwards", 0.5 );
        p.None();
    }
    writer.AddExport( globalClass, 0, "IKRetargetGlobalSettings_0", body );
}

static void
WriteChainExport( SRigPackage& pkg, Int32 chainClass, UInt32 kind, bool flat )
{
    CTestByteWriter body;
    pkg.writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, pkg.writer.names, pkg.writer.ue4, pkg.writer.ue5 );
        if ( flat )
            WriteFlatChain( pkg, p, kind );
        else
            WriteGroupedChain( pkg, p, kind );
    }
    pkg.writer.AddExport( chainClass, 0, "IKRetargetChainSettings_" + CORE::UInt32ToString( kind ), body );
}

/** One element of the operations of 5.6: the chain mapping struct with the rigs and a pair */
static void
WriteChainMapping( SRigPackage& pkg, CTestPropertyWriter& p )
{
    CTestPropertyWriter::SOpen mapping = p.Begin( "ChainMapping", StructType( "RetargetChainMapping" ) );
    WSoftObject( pkg, p, "SourceIKRig", SourceRigPackage, "IK_Source" );
    WSoftObject( pkg, p, "TargetIKRig", TargetRigPackage, "IK_Target" );
    SRigStructArray map = BeginStructArray( p, "ChainMap", "RetargetChainPair", 2 );
    WName( pkg, p, "SourceChainName", "Spine" ); WName( pkg, p, "TargetChainName", "Spine" ); p.None();
    WName( pkg, p, "SourceChainName", "Leg_L" ); WName( pkg, p, "TargetChainName", "LeftLeg" ); p.None();
    EndStructArray( p, map );
    p.None();
    p.End( mapping );
}

/** The package of the retargeter "RTG_Test": the retargeter is export 0 */
static void
BuildRetargeterPackage( Int32 legacy, Int32 ue4, Int32 ue5, const SRetargeterForm& form, GUCEF::vector< UInt8 >& bytes )
{
    SRigPackage pkg( legacy, ue4, ue5 );
    CTestPackageWriter& writer = pkg.writer;
    writer.packageName = "/Game/Rigs/RTG_Test";
    if ( 4 == form.form )
        writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::InstancedStructCustomVersion(), 1 ) );
    const Int32 retargeterClass = pkg.Class( "IKRetargeter" );
    const Int32 rootClass = pkg.Class( "IKRetargetRootSettings" );
    const Int32 globalClass = pkg.Class( "IKRetargetGlobalSettings" );
    const Int32 chainClass = pkg.Class( "IKRetargetChainSettings" );
    const Int32 stackClass = pkg.Class( "IKRetargetOpStack" );
    const Int32 pinClass = pkg.Class( "IKRetargetPinBoneOp" );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    if ( 4 != form.form )
        WriteRigAssets( pkg, p );
    if ( 1 == form.form )
    {
        static const Int32 chains[ 2 ] = { 2, 3 };
        WObjectArray( p, "ChainSettings", chains, 2 );
        WritePoses( pkg, p, "RetargetPoses", "CurrentRetargetPose" );
    }
    else
    if ( 2 == form.form || 3 == form.form )
    {
        WObject( p, "RootSettings", 2 );
        WObject( p, "GlobalSettings", 3 );
        static const Int32 chains[ 3 ] = { 4, 5, 6 };
        WObjectArray( p, "ChainSettings", chains, 3 );
        WritePoses( pkg, p, "TargetRetargetPoses", "CurrentTargetRetargetPose" );
        if ( 3 == form.form )
            WObject( p, "OpStack", 7 );
    }
    else
    {
        SRigStructArray ops = BeginInstancedArray( p, "RetargetOps", 4 );

        SRigInstanced s = BeginInstanced( body, pkg.Struct( "IKRetargetFKChainsOp" ) );
        WBool( p, "bIsEnabled", true );
        WName( pkg, p, "Name", "Retarget FK Chains" );
        CTestPropertyWriter::SOpen settings = p.Begin( "Settings", StructType( "IKRetargetFKChainsOpSettings" ) );
        SRigStructArray chains = BeginStructArray( p, "ChainsToRetarget", "RetargetFKChainSettings", 2 );
        WName( pkg, p, "TargetChainName", "Spine" ); WBool( p, "EnableFK", true ); WFloat( p, "RotationAlpha", 0.5 ); p.None();
        WName( pkg, p, "TargetChainName", "LeftLeg" ); WBool( p, "EnableFK", false ); p.None();
        EndStructArray( p, chains );
        p.None();
        p.End( settings );
        WriteChainMapping( pkg, p );
        EndInstanced( p, s );

        s = BeginInstanced( body, pkg.Struct( "IKRetargetIKChainsOp" ) );
        WBool( p, "bIsEnabled", true );
        WName( pkg, p, "Name", "Retarget IK Goals" );
        WName( pkg, p, "ParentOpName", "Run IK Rig" );
        settings = p.Begin( "Settings", StructType( "IKRetargetIKChainsOpSettings" ) );
        chains = BeginStructArray( p, "ChainsToRetarget", "RetargetIKChainSettings", 1 );
        WName( pkg, p, "TargetChainName", "LeftLeg" ); WBool( p, "EnableIK", true ); WFloat( p, "BlendToSource", 0.25 ); p.None();
        EndStructArray( p, chains );
        p.None();
        p.End( settings );
        EndInstanced( p, s );

        s = BeginInstanced( body, pkg.Struct( "IKRetargetRunIKRigOp" ) );
        WBool( p, "bIsEnabled", true );
        WName( pkg, p, "Name", "Run IK Rig" );
        settings = p.Begin( "Settings", StructType( "IKRetargetRunIKRigOpSettings" ) );
        static const char* const excluded[ 1 ] = { "LeftFoot" };
        WNameArray( pkg, p, "ExcludedGoals", excluded, 1 );
        p.None();
        p.End( settings );
        EndInstanced( p, s );

        s = BeginInstanced( body, pkg.Struct( "IKRetargetCustomOp" ) );
        WBool( p, "bIsEnabled", false );
        WName( pkg, p, "Name", form.duplicateOpName ? "Run IK Rig" : "Custom Op" );
        EndInstanced( p, s );

        if ( !p.IsNewLayout() )
            p.End( ops.inner );
        p.End( ops.outer );
    }
    p.None();
    writer.AddExport( retargeterClass, 0, "RTG_Test", body );

    if ( 1 == form.form )
    {
        WriteChainExport( pkg, chainClass, 0, true );
        WriteChainExport( pkg, chainClass, 1, true );
    }
    else
    if ( 2 == form.form || 3 == form.form )
    {
        WriteRootAndGlobalSettings( pkg, writer, rootClass, globalClass );
        WriteChainExport( pkg, chainClass, 0, false );
        WriteChainExport( pkg, chainClass, 1, false );
        WriteChainExport( pkg, chainClass, 2, false );
        if ( 3 == form.form )
        {
            // the operation stack with one pin bones operation
            body = CTestByteWriter();
            writer.BeginBody( body );
            {
                CTestPropertyWriter s( body, writer.names, writer.ue4, writer.ue5 );
                static const Int32 stackOps[ 1 ] = { 8 };
                WObjectArray( s, "RetargetOps", stackOps, 1 );
                s.None();
            }
            writer.AddExport( stackClass, 0, "IKRetargetOpStack_0", body );

            body = CTestByteWriter();
            writer.BeginBody( body );
            {
                CTestPropertyWriter s( body, writer.names, writer.ue4, writer.ue5 );
                WBool( s, "bIsEnabled", true );
                WEnum( pkg, s, "PinTo", "EPinBoneType", "EPinBoneType::Source" );
                WBool( s, "bMaintainOffset", true );
                SRigStructArray pins = BeginStructArray( s, "BonesToPin", "PinBoneData", 1 );
                WName( pkg, s, "BoneToPin", "foot_l" ); WName( pkg, s, "BoneToPinTo", "foot_l" ); s.None();
                EndStructArray( s, pins );
                s.None();
            }
            writer.AddExport( pinClass, 0, "IKRetargetPinBoneOp_0", body );
        }
    }
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

static bool
ReadRetargeter( const GUCEF::vector< UInt8 >& bytes, CUnrealRetargeterReader& reader, CAssetRigDocument& document, ANIMATION::CRetargeterDefinition& retargeter )
{GUCEF_TRACE;

    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "retargeter" ) )
        return CheckFailed( __LINE__ );
    if ( !reader.Read( package, 0, document ) )
        return CheckFailed( __LINE__ );
    return CAssetRigDocument::KindRetargeter == document.kind && retargeter.Deserialize( document.document, CORE::CDataNodeSerializableSettings() );
}

static const ANIMATION::CRetargeterDefinition::SOp*
FindOpOfType( const ANIMATION::CRetargeterDefinition& retargeter, const char* type )
{
    for ( size_t i=0; i<retargeter.ops.size(); ++i )
        if ( retargeter.ops[ i ].type == type )
            return &retargeter.ops[ i ];
    return GUCEF_NULL;
}

/** The chain entry of an operation by the name of its target chain */
static const CORE::CDataNode*
FindChainEntry( const ANIMATION::CRetargeterDefinition::SOp* op, const char* targetChain )
{
    if ( GUCEF_NULL == op )
        return GUCEF_NULL;
    const CORE::CDataNode* chains = op->settings.FindChild( "chains" );
    if ( GUCEF_NULL == chains )
        return GUCEF_NULL;
    for ( const CORE::CDataNode* chain = chains->GetFirstChild(); GUCEF_NULL != chain; chain = chain->GetNext() )
        if ( targetChain == chain->GetAttributeValue( "targetChain" ).AsString() )
            return chain;
    return GUCEF_NULL;
}

static UInt32
ChainEntryCount( const ANIMATION::CRetargeterDefinition::SOp* op )
{
    const CORE::CDataNode* chains = GUCEF_NULL == op ? GUCEF_NULL : op->settings.FindChild( "chains" );
    return GUCEF_NULL == chains ? 0 : (UInt32) chains->GetNrOfDirectChildNodes();
}

/** The rigs of the retargeter as the soft paths of the package give them */
static bool
CheckRigPaths( const CAssetRigDocument& document, const ANIMATION::CRetargeterDefinition& retargeter, const char* form )
{GUCEF_TRACE;

    if ( "/Game/Rigs/IK_Source.IK_Source" != retargeter.sourceIkRig || "/Game/Rigs/IK_Target.IK_Target" != retargeter.targetIkRig )
        return CheckFailed( __LINE__ );
    if ( "IK_Source" != document.document.GetAttributeValue( "sourceIkRigObject" ).AsString() || "IK_Target" != document.document.GetAttributeValue( "targetIkRigObject" ).AsString() )
        return CheckFailed( __LINE__ );
    return form == document.document.GetAttributeValue( "unrealForm" ).AsString() && "RTG_Test" == document.name ? true : CheckFailed( __LINE__ );
}

/** The grouped forms 2 and 3: the chain objects, root and global settings and the pose */
static bool
CheckGroupedRetargeter( const CAssetRigDocument& document, const ANIMATION::CRetargeterDefinition& retargeter, const char* form )
{GUCEF_TRACE;

    if ( !CheckRigPaths( document, retargeter, form ) )
        return CheckFailed( __LINE__ );

    // the pose: the root offset and the rotation offset of one bone
    if ( "Default Pose" != retargeter.targetPose.name || !Near( 5.0, retargeter.targetPose.rootTranslationOffset.z ) || 1 != retargeter.targetPose.boneRotationOffsets.size() )
        return CheckFailed( __LINE__ );
    const GUCEF::map< CORE::CString, MATH::TFloat32Quaternion >::const_iterator offset = retargeter.targetPose.boneRotationOffsets.find( "thigh_l" );
    if ( retargeter.targetPose.boneRotationOffsets.end() == offset || !Near( 0.70711, (*offset).second.z ) || !Near( 0.70711, (*offset).second.w ) )
        return CheckFailed( __LINE__ );

    // two mapped chains, the third has no source
    if ( 2 != retargeter.chainMap.size() || "Leg_L" != retargeter.chainMap[ 1 ].source || "LeftLeg" != retargeter.chainMap[ 1 ].target )
        return CheckFailed( __LINE__ );

    const ANIMATION::CRetargeterDefinition::SOp* pelvis = FindOpOfType( retargeter, ANIMATION::CRetargeterDefinition::TypePelvisMotion );
    const ANIMATION::CRetargeterDefinition::SOp* fk = FindOpOfType( retargeter, ANIMATION::CRetargeterDefinition::TypeFkChains );
    const ANIMATION::CRetargeterDefinition::SOp* ik = FindOpOfType( retargeter, ANIMATION::CRetargeterDefinition::TypeIkChains );
    const ANIMATION::CRetargeterDefinition::SOp* stride = FindOpOfType( retargeter, ANIMATION::CRetargeterDefinition::TypeStrideWarping );
    const ANIMATION::CRetargeterDefinition::SOp* speed = FindOpOfType( retargeter, ANIMATION::CRetargeterDefinition::TypeSpeedPlanting );
    const ANIMATION::CRetargeterDefinition::SOp* pole = FindOpOfType( retargeter, ANIMATION::CRetargeterDefinition::TypeAlignPoleVector );
    if ( GUCEF_NULL == pelvis || GUCEF_NULL == fk || GUCEF_NULL == ik || GUCEF_NULL == stride || GUCEF_NULL == speed || GUCEF_NULL == pole )
        return CheckFailed( __LINE__ );

    // the global settings: the root is off, the warping is on
    if ( pelvis->enabled || !fk->enabled || !ik->enabled || !stride->enabled || "Run IK Rig" != ik->parent )
        return CheckFailed( __LINE__ );
    if ( "pelvis" != pelvis->settings.GetAttributeValue( "sourcePelvisBone" ).AsString() || !Near( 0.5, Number( &pelvis->settings, "rotationAlpha" ) ) || !Near( 2.0, Number( &pelvis->settings, "scaleVertical" ) ) )
        return CheckFailed( __LINE__ );
    if ( "chain" != stride->settings.GetAttributeValue( "directionSource" ).AsString() || "-y" != stride->settings.GetAttributeValue( "forwardDirection" ).AsString() ||
         "Spine" != stride->settings.GetAttributeValue( "directionChain" ).AsString() || !Near( 0.5, Number( &stride->settings, "warpForwards" ) ) )
        return CheckFailed( __LINE__ );

    // the FK chains carry the three target chains, the first with its modes
    const CORE::CDataNode* spineFk = FindChainEntry( fk, "Spine" );
    const CORE::CDataNode* legFk = FindChainEntry( fk, "LeftLeg" );
    if ( 3 != ChainEntryCount( fk ) || GUCEF_NULL == spineFk || GUCEF_NULL == legFk )
        return CheckFailed( __LINE__ );
    if ( !spineFk->GetAttributeValue( "enableFK" ).AsBool() || legFk->GetAttributeValue( "enableFK" ).AsBool() || "none" != spineFk->GetAttributeValue( "rotationMode" ).AsString() ||
         "globallyScaled" != spineFk->GetAttributeValue( "translationMode" ).AsString() || !Near( 0.5, Number( spineFk, "rotationAlpha" ) ) || !Near( 0.25, Number( spineFk, "translationAlpha" ) ) )
        return CheckFailed( __LINE__ );
    const CORE::CDataNode* legIk = FindChainEntry( ik, "LeftLeg" );
    if ( GUCEF_NULL == legIk || !legIk->GetAttributeValue( "enableIK" ).AsBool() || !Near( 0.25, Number( legIk, "blendToSource" ) ) )
        return CheckFailed( __LINE__ );

    // the stride warping flag of the leg chain, the speed planting of the leg chain, the pole vector matching of the spine
    const CORE::CDataNode* legStride = FindChainEntry( stride, "LeftLeg" );
    if ( GUCEF_NULL == legStride || legStride->GetAttributeValue( "enabled" ).AsBool() )
        return CheckFailed( __LINE__ );
    if ( !speed->enabled || 1 != ChainEntryCount( speed ) || GUCEF_NULL == FindChainEntry( speed, "LeftLeg" ) || "Speed" != FindChainEntry( speed, "LeftLeg" )->GetAttributeValue( "speedCurveName" ).AsString() )
        return CheckFailed( __LINE__ );
    if ( !Near( 20.0, Number( &speed->settings, "speedThreshold" ) ) || !Near( 100.0, Number( &speed->settings, "stiffness" ) ) || !Near( 0.5, Number( &speed->settings, "criticalDamping" ) ) )
        return CheckFailed( __LINE__ );
    const CORE::CDataNode* spinePole = FindChainEntry( pole, "Spine" );
    return pole->enabled && 1 == ChainEntryCount( pole ) && GUCEF_NULL != spinePole && Near( 0.5, Number( spinePole, "alignAlpha" ) ) ? true : CheckFailed( __LINE__ );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      SKELETON RIG FACTS                                                 //
//                                                                         //
//-------------------------------------------------------------------------*/

/** One retarget source of the test skeleton: the name and the height of the pelvis in that pose */
class SRigSkeletonSource
{
    public:

    const char* name;
    double pelvisHeight;
};

/**
 *  The package of a skeleton with the bones root, pelvis, spine whose bone tree gives the translation retargeting modes
 *  animation, skeleton and animationScaled and that holds the retarget sources. 'meshSlot' is the number of bytes of the
 *  reference mesh slot after each source (4 or 12).
 */
static void
BuildSkeletonRigPackage( Int32 legacy, Int32 ue4, Int32 ue5, const SRigSkeletonSource* sources, UInt32 sourceCount, UInt32 meshSlot, GUCEF::vector< UInt8 >& bytes )
{
    SRigPackage pkg( legacy, ue4, ue5 );
    CTestPackageWriter& writer = pkg.writer;
    writer.packageName = "/Game/Rig/SK_Rig";
    const Int32 skeletonClass = writer.AddImport( "/Script/CoreUObject", "Class", pkg.scriptPackage, "Skeleton" );
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );

    static const char* const boneNames[ 3 ] = { "root", "pelvis", "spine" };
    static const Int32 parents[ 3 ] = { -1, 0, 1 };
    static const char* const modes[ 3 ] = { "EBoneTranslationRetargetingMode::Animation", "EBoneTranslationRetargetingMode::Skeleton", "EBoneTranslationRetargetingMode::AnimationScaled" };
    SRigStructArray tree = BeginStructArray( p, "BoneTree", "BoneNode", 3 );
    for ( UInt32 b=0; b<3; ++b )
    {
        WName( pkg, p, "Name", boneNames[ b ] );
        WInt( p, "ParentIndex", parents[ b ] );
        WEnum( pkg, p, "TranslationRetargetingMode", "EBoneTranslationRetargetingMode", modes[ b ] );
        p.None();
    }
    EndStructArray( p, tree );
    p.None();

    body.Bool32( false );
    body.I32( 3 );
    for ( UInt32 b=0; b<3; ++b )
    {
        writer.names.WriteName( body, boneNames[ b ] );
        body.I32( parents[ b ] );
        if ( 0 == ( writer.packageFlags & 0x80000000 ) )
            body.Str( boneNames[ b ] );
    }
    body.I32( 3 );
    const bool wide = pkg.IsWide();
    for ( UInt32 b=0; b<3; ++b )
    {
        const double pose[ 10 ] = { 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 10.0 * b, 1.0, 1.0, 1.0 };
        for ( UInt32 c=0; c<10; ++c )
        {
            if ( wide ) body.F64( pose[ c ] ); else body.F32( (Float32) pose[ c ] );
        }
    }
    body.I32( 0 );

    body.I32( (Int32) sourceCount );
    for ( UInt32 s=0; s<sourceCount; ++s )
    {
        writer.names.WriteName( body, sources[ s ].name );
        writer.names.WriteName( body, "None" );
        body.I32( 3 );
        for ( UInt32 b=0; b<3; ++b )
        {
            const double height = 1 == b ? sources[ s ].pelvisHeight : 10.0 * b;
            const double pose[ 10 ] = { 0.0, 0.0, 0.7071068, 0.7071068, 0.0, 0.0, height, 1.0, 1.0, 1.0 };
            for ( UInt32 c=0; c<10; ++c )
            {
                if ( wide ) body.F64( pose[ c ] ); else body.F32( (Float32) pose[ c ] );
            }
        }
        if ( 0 == ( writer.packageFlags & 0x80000000 ) )
            for ( UInt32 w=0; w<meshSlot; ++w )
                body.U8( 0 );
    }
    writer.AddExport( skeletonClass, 0, "SK_Rig", body );
    writer.Build( bytes );
}

/** Reads the skeleton of a package built by BuildSkeletonRigPackage */
static bool
ReadSkeletonRig( const GUCEF::vector< UInt8 >& bytes, CUnrealSkeletonReader& reader, CUnrealReferenceSkeleton& skeleton )
{GUCEF_TRACE;

    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "skeleton" ) )
        return false;
    return reader.Read( package, 0, skeleton );
}

/** The checks of the skeleton facts every layout gives the same: the modes and two sources whose pelvis sits at 55 and 66 */
static bool
CheckSkeletonRig( const CUnrealSkeletonReader& reader, const CUnrealReferenceSkeleton& skeleton )
{GUCEF_TRACE;

    if ( 3 != skeleton.GetBones().size() || 3 != reader.GetTranslationModes().size() )
        return CheckFailed( __LINE__ );
    // the default mode of a bone gives an empty token
    if ( !reader.GetTranslationModes()[ 0 ].IsNULLOrEmpty() || "skeleton" != reader.GetTranslationModes()[ 1 ] || "animationScaled" != reader.GetTranslationModes()[ 2 ] )
        return CheckFailed( __LINE__ );
    const CUnrealSkeletonReader::TRetargetSourceVector& sources = reader.GetRetargetSources();
    if ( 2 != sources.size() || "SrcA" != sources[ 0 ].name || "SrcB" != sources[ 1 ].name )
        return CheckFailed( __LINE__ );
    if ( 30 != sources[ 0 ].pose.size() || 30 != sources[ 1 ].pose.size() )
        return CheckFailed( __LINE__ );
    // bone 1: rotation z at 2 and translation z at 6 of its ten numbers
    if ( !Near( sources[ 0 ].pose[ 10 + 6 ], 55.0 ) || !Near( sources[ 1 ].pose[ 10 + 6 ], 66.0 ) || !Near( sources[ 0 ].pose[ 10 + 2 ], 0.7071068 ) )
        return CheckFailed( __LINE__ );
    return reader.GetNotes().empty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealRigTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Rigs" );

    GUCEF_TESTFW_TESTCASE( "Rigs: the IK rig of UE 5.1 with solver objects and tagged reference pose transforms becomes the ikrig document" )
    try
    {
        SIkRigForm form = { true, false, false, false, false };
        GUCEF::vector< UInt8 > bytes;
        BuildIkRigPackage( -8, 522, 1008, form, bytes );
        CUnrealIkRigReader reader;
        CAssetRigDocument document;
        ANIMATION::CIkRigDefinition rig;
        ASSERT_TRUE( ReadIkRig( bytes, reader, document, rig ) );
        ASSERT_TRUE( CheckIkRigCommon( document, rig ) );
        ASSERT_TRUE( CheckObjectSolver( rig ) );
        ASSERT_TRUE( reader.GetNotes().empty() );
        CORE::CString problem;
        ASSERT_TRUE( rig.Validate( problem ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs: the IK rig of UE 5.3 with solver objects and binary transforms gives the same document" )
    try
    {
        SIkRigForm form = { false, false, false, false, false };
        GUCEF::vector< UInt8 > bytes;
        BuildIkRigPackage( -8, 522, 1012, form, bytes );
        CUnrealIkRigReader reader;
        CAssetRigDocument document;
        ANIMATION::CIkRigDefinition rig;
        ASSERT_TRUE( ReadIkRig( bytes, reader, document, rig ) );
        ASSERT_TRUE( CheckIkRigCommon( document, rig ) );
        ASSERT_TRUE( CheckObjectSolver( rig ) );
        ASSERT_TRUE( reader.GetNotes().empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs: the IK rig of UE 5.6 with the solver stack of instanced structs keeps an unknown solver without settings" )
    try
    {
        SIkRigForm form = { false, true, false, false, false };
        GUCEF::vector< UInt8 > bytes;
        BuildIkRigPackage( -9, 522, 1017, form, bytes );
        CUnrealIkRigReader reader;
        CAssetRigDocument document;
        ANIMATION::CIkRigDefinition rig;
        ASSERT_TRUE( ReadIkRig( bytes, reader, document, rig ) );
        ASSERT_TRUE( CheckIkRigCommon( document, rig ) );
        ASSERT_TRUE( CheckStackSolvers( rig ) );
        ASSERT_TRUE( 1 == CountNotes( reader.GetNotes(), "IKRigOtherSolver" ) && 1 == reader.GetNotes().size() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs: the IK rig reader fails for a rig without bones, with a parent count that does not match and for a missing export" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        {
            SIkRigForm form = { false, false, true, false, false };
            BuildIkRigPackage( -8, 522, 1012, form, bytes );
            CUnrealIkRigReader reader;
            CAssetRigDocument document;
            ANIMATION::CIkRigDefinition rig;
            ASSERT_FALSE( ReadIkRig( bytes, reader, document, rig ) );
            ASSERT_TRUE( reader.GetError().HasSubstr( "no bones" ) >= 0 && document.kind.IsNULLOrEmpty() );
        }
        {
            SIkRigForm form = { false, false, false, true, false };
            BuildIkRigPackage( -8, 522, 1012, form, bytes );
            CUnrealIkRigReader reader;
            CAssetRigDocument document;
            ANIMATION::CIkRigDefinition rig;
            ASSERT_FALSE( ReadIkRig( bytes, reader, document, rig ) );
            ASSERT_TRUE( reader.GetError().HasSubstr( "5 bone names and 4 parent indices" ) >= 0 );
        }
        {
            SIkRigForm form = { false, false, false, false, false };
            BuildIkRigPackage( -8, 522, 1012, form, bytes );
            CUnrealPackage package;
            ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "rig" ) );
            CUnrealIkRigReader reader;
            CAssetRigDocument document;
            ASSERT_FALSE( reader.Read( package, 99, document ) );
            ASSERT_TRUE( reader.GetError().HasSubstr( "99 does not exist" ) >= 0 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs: a chain that names a goal the rig does not have loses the goal and the reader notes it" )
    try
    {
        SIkRigForm form = { false, false, false, false, true };
        GUCEF::vector< UInt8 > bytes;
        BuildIkRigPackage( -8, 522, 1012, form, bytes );
        CUnrealIkRigReader reader;
        CAssetRigDocument document;
        ANIMATION::CIkRigDefinition rig;
        ASSERT_TRUE( ReadIkRig( bytes, reader, document, rig ) );
        const ANIMATION::CIkRigDefinition::SChain* leg = rig.FindChain( "LeftLeg" );
        ASSERT_TRUE( GUCEF_NULL != leg && leg->goal.IsNULLOrEmpty() );
        ASSERT_TRUE( 1 == CountNotes( reader.GetNotes(), "NoSuchGoal" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs: the retargeter of UE 5.0 with flat chain objects gives the FK, IK and speed planting operations" )
    try
    {
        SRetargeterForm form = { 1, false };
        GUCEF::vector< UInt8 > bytes;
        BuildRetargeterPackage( -8, 522, 1008, form, bytes );
        CUnrealRetargeterReader reader;
        CAssetRigDocument document;
        ANIMATION::CRetargeterDefinition retargeter;
        ASSERT_TRUE( ReadRetargeter( bytes, reader, document, retargeter ) );
        ASSERT_TRUE( CheckRigPaths( document, retargeter, "F1" ) );
        ASSERT_TRUE( 7 == retargeter.ops.size() && 2 == retargeter.chainMap.size() );
        const ANIMATION::CRetargeterDefinition::SOp* fk = FindOpOfType( retargeter, ANIMATION::CRetargeterDefinition::TypeFkChains );
        const ANIMATION::CRetargeterDefinition::SOp* ik = FindOpOfType( retargeter, ANIMATION::CRetargeterDefinition::TypeIkChains );
        const ANIMATION::CRetargeterDefinition::SOp* speed = FindOpOfType( retargeter, ANIMATION::CRetargeterDefinition::TypeSpeedPlanting );
        ASSERT_TRUE( GUCEF_NULL != fk && GUCEF_NULL != ik && GUCEF_NULL != speed );
        const CORE::CDataNode* spine = FindChainEntry( fk, "Spine" );
        const CORE::CDataNode* leg = FindChainEntry( fk, "LeftLeg" );
        ASSERT_TRUE( GUCEF_NULL != spine && GUCEF_NULL != leg );
        ASSERT_TRUE( spine->GetAttributeValue( "enableFK" ).AsBool() && !leg->GetAttributeValue( "enableFK" ).AsBool() && "oneToOne" == spine->GetAttributeValue( "rotationMode" ).AsString() );
        ASSERT_TRUE( GUCEF_NULL != FindChainEntry( ik, "LeftLeg" ) && FindChainEntry( ik, "LeftLeg" )->GetAttributeValue( "enableIK" ).AsBool() && !FindChainEntry( ik, "Spine" )->GetAttributeValue( "enableIK" ).AsBool() );
        ASSERT_TRUE( speed->enabled && 1 == ChainEntryCount( speed ) && Near( 30.0, Number( &speed->settings, "speedThreshold" ) ) );
        ASSERT_TRUE( "Default Pose" == retargeter.targetPose.name && Near( 5.0, retargeter.targetPose.rootTranslationOffset.z ) && 1 == retargeter.targetPose.boneRotationOffsets.size() );
        ASSERT_TRUE( reader.GetNotes().empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs: the retargeter of UE 5.1 to 5.3 with grouped chain settings gives the operation list of the newest form; unmapped chains are noted once" )
    try
    {
        SRetargeterForm form = { 2, false };
        GUCEF::vector< UInt8 > bytes;
        BuildRetargeterPackage( -8, 522, 1008, form, bytes );
        CUnrealRetargeterReader reader;
        CAssetRigDocument document;
        ANIMATION::CRetargeterDefinition retargeter;
        ASSERT_TRUE( ReadRetargeter( bytes, reader, document, retargeter ) );
        ASSERT_TRUE( 7 == retargeter.ops.size() );
        ASSERT_TRUE( CheckGroupedRetargeter( document, retargeter, "F2" ) );
        ASSERT_TRUE( 1 == reader.GetNotes().size() && 1 == CountNotes( reader.GetNotes(), "(1): Extra" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs: the retargeter of UE 5.4 and 5.5 adds the pin bones operation of its operation stack" )
    try
    {
        SRetargeterForm form = { 3, false };
        GUCEF::vector< UInt8 > bytes;
        BuildRetargeterPackage( -8, 522, 1012, form, bytes );
        CUnrealRetargeterReader reader;
        CAssetRigDocument document;
        ANIMATION::CRetargeterDefinition retargeter;
        ASSERT_TRUE( ReadRetargeter( bytes, reader, document, retargeter ) );
        ASSERT_TRUE( 8 == retargeter.ops.size() );
        ASSERT_TRUE( CheckGroupedRetargeter( document, retargeter, "F3" ) );
        const ANIMATION::CRetargeterDefinition::SOp* pin = FindOpOfType( retargeter, ANIMATION::CRetargeterDefinition::TypePinBones );
        ASSERT_TRUE( GUCEF_NULL != pin && pin->enabled && "IKRetargetPinBoneOp_0" == pin->name );
        ASSERT_TRUE( "source" == pin->settings.GetAttributeValue( "pinTo" ).AsString() && pin->settings.GetAttributeValue( "maintainOffset" ).AsBool() );
        const CORE::CDataNode* bone = NthChild( pin->settings.FindChild( "bones" ), 0 );
        ASSERT_TRUE( GUCEF_NULL != bone && "foot_l" == bone->GetAttributeValue( "bone" ).AsString() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs: the retargeter of UE 5.6 with instanced struct operations takes the rigs and the chain map from its first chain mapping" )
    try
    {
        SRetargeterForm form = { 4, false };
        GUCEF::vector< UInt8 > bytes;
        BuildRetargeterPackage( -9, 522, 1017, form, bytes );
        CUnrealRetargeterReader reader;
        CAssetRigDocument document;
        ANIMATION::CRetargeterDefinition retargeter;
        ASSERT_TRUE( ReadRetargeter( bytes, reader, document, retargeter ) );
        ASSERT_TRUE( CheckRigPaths( document, retargeter, "F4" ) );
        ASSERT_TRUE( 4 == retargeter.ops.size() && 2 == retargeter.chainMap.size() );
        ASSERT_TRUE( "Retarget FK Chains" == retargeter.ops[ 0 ].name && ANIMATION::CRetargeterDefinition::TypeFkChains == retargeter.ops[ 0 ].type );
        const CORE::CDataNode* spine = FindChainEntry( &retargeter.ops[ 0 ], "Spine" );
        const CORE::CDataNode* leg = FindChainEntry( &retargeter.ops[ 0 ], "LeftLeg" );
        ASSERT_TRUE( GUCEF_NULL != spine && GUCEF_NULL != leg && spine->GetAttributeValue( "enableFK" ).AsBool() && !leg->GetAttributeValue( "enableFK" ).AsBool() && Near( 0.5, Number( spine, "rotationAlpha" ) ) );
        const ANIMATION::CRetargeterDefinition::SOp* ik = retargeter.FindOp( "Retarget IK Goals" );
        ASSERT_TRUE( GUCEF_NULL != ik && "Run IK Rig" == ik->parent && ANIMATION::CRetargeterDefinition::TypeIkChains == ik->type );
        ASSERT_TRUE( GUCEF_NULL != FindChainEntry( ik, "LeftLeg" ) && Near( 0.25, Number( FindChainEntry( ik, "LeftLeg" ), "blendToSource" ) ) );
        const ANIMATION::CRetargeterDefinition::SOp* run = retargeter.FindOp( "Run IK Rig" );
        ASSERT_TRUE( GUCEF_NULL != run && ANIMATION::CRetargeterDefinition::TypeRunIkRig == run->type );
        const CORE::CDataNode* excluded = NthChild( run->settings.FindChild( "excludedGoals" ), 0 );
        ASSERT_TRUE( GUCEF_NULL != excluded && "LeftFoot" == excluded->GetValue().AsString() );
        const ANIMATION::CRetargeterDefinition::SOp* custom = retargeter.FindOp( "Custom Op" );
        ASSERT_TRUE( GUCEF_NULL != custom && "IKRetargetCustomOp" == custom->type && !custom->enabled );
        ASSERT_TRUE( 1 == CountNotes( reader.GetNotes(), "IKRetargetCustomOp" ) && 1 == reader.GetNotes().size() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs: the retargeter reader fails for two operations with one name and for a missing export, without leaving a document" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        SRetargeterForm form = { 4, true };
        BuildRetargeterPackage( -9, 522, 1017, form, bytes );
        CUnrealRetargeterReader reader;
        CAssetRigDocument document;
        ANIMATION::CRetargeterDefinition retargeter;
        ASSERT_FALSE( ReadRetargeter( bytes, reader, document, retargeter ) );
        ASSERT_TRUE( reader.GetError().HasSubstr( "used twice" ) >= 0 && document.kind.IsNULLOrEmpty() );

        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "retargeter" ) );
        ASSERT_FALSE( reader.Read( package, 7, document ) );
        ASSERT_TRUE( reader.GetError().HasSubstr( "7 does not exist" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs: the converter resolves the rigs of a retargeter to the paths of the pack and reports both documents" )
    try
    {
        GUCEF::vector< UInt8 > rigBytes;
        SIkRigForm rigForm = { false, false, false, false, false };
        BuildIkRigPackage( -8, 522, 1012, rigForm, rigBytes );
        GUCEF::vector< UInt8 > retargeterBytes;
        SRetargeterForm form = { 2, false };
        BuildRetargeterPackage( -8, 522, 1008, form, retargeterBytes );

        CUnrealIkRigReader rigReader;
        CAssetRigDocument rigDocument;
        ANIMATION::CIkRigDefinition rig;
        ASSERT_TRUE( ReadIkRig( rigBytes, rigReader, rigDocument, rig ) );
        CUnrealRetargeterReader reader;
        CAssetRigDocument document;
        ANIMATION::CRetargeterDefinition retargeter;
        ASSERT_TRUE( ReadRetargeter( retargeterBytes, reader, document, retargeter ) );

        CUnrealObjectPathResolver resolver;
        resolver.AddPackage( SourceRigPackage, "/pack/Rigs/IK_Source.uasset" );
        resolver.AddPackage( TargetRigPackage, "/pack/Rigs/IK_Target.uasset" );
        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "Content/Rigs/RTG_Test.uasset" );
        ASSERT_TRUE( CUnrealRigConverter::AddToScene( rigDocument, resolver, scene, report ) );
        ASSERT_TRUE( CUnrealRigConverter::AddToScene( document, resolver, scene, report ) );
        ASSERT_TRUE( 2 == scene.rigDocuments.size() );
        ASSERT_TRUE( CAssetRigDocument::KindIkRig == scene.rigDocuments[ 0 ].kind && CAssetRigDocument::KindRetargeter == scene.rigDocuments[ 1 ].kind );
        const CAssetRigDocument& added = scene.rigDocuments[ 1 ];
        ASSERT_TRUE( "/pack/Rigs/IK_Source.uasset" == added.document.GetAttributeValue( "sourceIkRig" ).AsString() && "/pack/Rigs/IK_Target.uasset" == added.document.GetAttributeValue( "targetIkRig" ).AsString() );
        ASSERT_TRUE( "IK_Source" == added.document.GetAttributeValue( "sourceIkRigObject" ).AsString() && "IK_Target" == added.document.GetAttributeValue( "targetIkRigObject" ).AsString() );
        ASSERT_TRUE( 2 == added.references.size() && "/pack/Rigs/IK_Source.uasset" == added.references[ 0 ] );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "IK rig: 5 bones, 2 chains, 1 goals" ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "Retargeter: F2 form, 7 ops, 2 chains mapped" ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) && 0 == report.GetItemCount( REPORTITEM_SKIPPED ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs: rigs that are not in the pack keep their object path and lose the object member; same-name documents get a numeral" )
    try
    {
        GUCEF::vector< UInt8 > retargeterBytes;
        SRetargeterForm form = { 2, false };
        BuildRetargeterPackage( -8, 522, 1008, form, retargeterBytes );
        CUnrealRetargeterReader reader;
        CAssetRigDocument document;
        ANIMATION::CRetargeterDefinition retargeter;
        ASSERT_TRUE( ReadRetargeter( retargeterBytes, reader, document, retargeter ) );

        CUnrealObjectPathResolver resolver;
        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "Content/Rigs/RTG_Test.uasset" );
        ASSERT_TRUE( CUnrealRigConverter::AddToScene( document, resolver, scene, report ) );
        ASSERT_TRUE( CUnrealRigConverter::AddToScene( document, resolver, scene, report ) );
        ASSERT_TRUE( 2 == scene.rigDocuments.size() && "RTG_Test" == scene.rigDocuments[ 0 ].name && "RTG_Test_2" == scene.rigDocuments[ 1 ].name );
        const CAssetRigDocument& added = scene.rigDocuments[ 0 ];
        ASSERT_TRUE( "/Game/Rigs/IK_Source.IK_Source" == added.document.GetAttributeValue( "sourceIkRig" ).AsString() && !added.document.GetAttribute( "sourceIkRigObject" ) && !added.document.GetAttribute( "targetIkRigObject" ) );
        ASSERT_TRUE( added.references.empty() );
        ASSERT_TRUE( 4 == CountReportItems( report, REPORTITEM_INFO, "is not in the pack" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs: the converter skips a document of an unknown kind and adds nothing to the scene" )
    try
    {
        CUnrealObjectPathResolver resolver;
        CAssetRigDocument document;
        document.kind = "nothing";
        document.name = "Odd";
        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "Content/Odd.uasset" );
        ASSERT_FALSE( CUnrealRigConverter::AddToScene( document, resolver, scene, report ) );
        ASSERT_TRUE( scene.rigDocuments.empty() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "the document kind is not known" ) && 0 == CountReportItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs: a skeleton of UE 4.27 gives the translation retargeting modes of the bone tree and the retarget sources" )
    try
    {
        static const SRigSkeletonSource sources[ 2 ] = { { "SrcA", 55.0 }, { "SrcB", 66.0 } };
        GUCEF::vector< UInt8 > bytes;
        BuildSkeletonRigPackage( -7, 522, 0, sources, 2, 4, bytes );
        CUnrealSkeletonReader reader;
        CUnrealReferenceSkeleton skeleton;
        ASSERT_TRUE( ReadSkeletonRig( bytes, reader, skeleton ) );
        ASSERT_TRUE( CheckSkeletonRig( reader, skeleton ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs: a skeleton of UE 5.0 with the twelve byte reference mesh slot reads both retarget sources" )
    try
    {
        static const SRigSkeletonSource sources[ 2 ] = { { "SrcA", 55.0 }, { "SrcB", 66.0 } };
        GUCEF::vector< UInt8 > bytes;
        BuildSkeletonRigPackage( -8, 522, 1004, sources, 2, 12, bytes );
        CUnrealSkeletonReader reader;
        CUnrealReferenceSkeleton skeleton;
        ASSERT_TRUE( ReadSkeletonRig( bytes, reader, skeleton ) );
        ASSERT_TRUE( CheckSkeletonRig( reader, skeleton ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs: a skeleton of UE 5.3 with doubles and the four byte mesh slot reads both retarget sources" )
    try
    {
        static const SRigSkeletonSource sources[ 2 ] = { { "SrcA", 55.0 }, { "SrcB", 66.0 } };
        GUCEF::vector< UInt8 > bytes;
        BuildSkeletonRigPackage( -8, 522, 1012, sources, 2, 4, bytes );
        CUnrealSkeletonReader reader;
        CUnrealReferenceSkeleton skeleton;
        ASSERT_TRUE( ReadSkeletonRig( bytes, reader, skeleton ) );
        ASSERT_TRUE( CheckSkeletonRig( reader, skeleton ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs: a skeleton without retarget sources gives the modes and no sources" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildSkeletonRigPackage( -7, 522, 0, GUCEF_NULL, 0, 4, bytes );
        CUnrealSkeletonReader reader;
        CUnrealReferenceSkeleton skeleton;
        ASSERT_TRUE( ReadSkeletonRig( bytes, reader, skeleton ) );
        ASSERT_TRUE( reader.GetRetargetSources().empty() && "skeleton" == reader.GetTranslationModes()[ 1 ] && reader.GetNotes().empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Rigs: the skeleton facts become translationRetarget members and retargetSources arrays of the scene rig" )
    try
    {
        static const SRigSkeletonSource sources[ 2 ] = { { "SrcA", 55.0 }, { "SrcB", 66.0 } };
        GUCEF::vector< UInt8 > bytes;
        BuildSkeletonRigPackage( -7, 522, 0, sources, 2, 4, bytes );
        CUnrealSkeletonReader reader;
        CUnrealReferenceSkeleton skeleton;
        ASSERT_TRUE( ReadSkeletonRig( bytes, reader, skeleton ) );
        CAssetScene scene;
        CConversionReport report;
        report.SelectAsset( "Content/SK_Rig.uasset" );
        ASSERT_TRUE( 4 == CUnrealSkeletonRigFacts::AddToScene( reader, skeleton, "SK_Rig", scene, report ) );
        const CORE::CDataNode* modes = scene.rig.FindChild( "translationRetarget" );
        ASSERT_TRUE( GUCEF_NULL != modes && 2 == modes->GetAttCount() );
        ASSERT_TRUE( "skeleton" == modes->GetAttributeValue( "pelvis" ).AsString() && "animationScaled" == modes->GetAttributeValue( "spine" ).AsString() );
        ASSERT_TRUE( CUnrealSkeletonRigFacts::HasRetargetSource( scene, "SrcA" ) && CUnrealSkeletonRigFacts::HasRetargetSource( scene, "SrcB" ) && !CUnrealSkeletonRigFacts::HasRetargetSource( scene, "SrcC" ) );
        const CORE::CDataNode* list = scene.rig.FindChild( "retargetSources" )->FindChild( "SrcB" );
        ASSERT_TRUE( GUCEF_NULL != list && 3 == list->GetNrOfDirectChildNodes() );
        const CORE::CDataNode* pelvis = list->GetFirstChild()->GetNext();
        ASSERT_TRUE( "pelvis" == pelvis->GetAttributeValue( "bone" ).AsString() );
        ASSERT_TRUE( 3 == pelvis->FindChild( "translation" )->GetNrOfDirectChildNodes() && 4 == pelvis->FindChild( "rotation" )->GetNrOfDirectChildNodes() );
        ASSERT_TRUE( Near( pelvis->FindChild( "translation" )->GetFirstChild()->GetNext()->GetNext()->GetValue().AsFloat32(), 66.0 ) );

        // a source of an existing name and a pose of the wrong size are refused
        GUCEF::vector< Float64 > pose( 30, 0.0 );
        ASSERT_FALSE( CUnrealSkeletonRigFacts::AddRetargetSource( "SrcA", pose, skeleton, scene ) );
        ASSERT_FALSE( CUnrealSkeletonRigFacts::AddRetargetSource( "SrcD", GUCEF::vector< Float64 >( 7, 0.0 ), skeleton, scene ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
