/*
 *  assetpluginUNREAL_TestApp: Tests of the PoseAsset reader and converter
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

#include "assetpluginUNREAL_UnrealVersions.h"
#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#include "assetpluginUNREAL_CUnrealPoseAssetReader.h"
#include "assetpluginUNREAL_CUnrealPoseAssetConverter.h"

#include "TestUnrealSupport.h"
#include "TestUnrealWriter.h"

#include "TestUnrealPoseAsset.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

static CTestType T( const char* name ) { return CTestType( name ); }
static CTestType T( const char* name, const CTestType& a ) { return CTestType( name, a ); }

static const char* const SkeletonPackageName = "/Game/Pose/SK_Test";

static bool
Near( Float64 a, Float64 b )
{
    return fabs( a - b ) < 1e-3;
}

/*-------------------------------------------------------------------------*/

/** The package of a skeleton with the bones root, pelvis (child of root, 90 up) and spine (child of pelvis, 10 up) */
static void
BuildSkeletonPackage( Int32 legacy, Int32 ue4, Int32 ue5, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( legacy, ue4, ue5 );
    writer.packageName = SkeletonPackageName;
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 skeletonClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Skeleton" );
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    p.None();
    body.Bool32( false );

    static const char* const boneNames[ 3 ] = { "root", "pelvis", "spine" };
    static const Int32 parents[ 3 ] = { -1, 0, 1 };
    static const double heights[ 3 ] = { 0.0, 90.0, 10.0 };
    body.I32( 3 );
    for ( UInt32 b=0; b<3; ++b )
    {
        writer.names.WriteName( body, boneNames[ b ] );
        body.I32( parents[ b ] );
        if ( 0 == ( writer.packageFlags & 0x80000000 ) )
            body.Str( boneNames[ b ] );
    }
    body.I32( 3 );
    const bool doubles = writer.ue5 >= UE5_LARGE_WORLD_COORDINATES;
    for ( UInt32 b=0; b<3; ++b )
    {
        const double pose[ 10 ] = { 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, heights[ b ], 1.0, 1.0, 1.0 };
        for ( UInt32 c=0; c<10; ++c )
        {
            if ( doubles ) body.F64( pose[ c ] );
            else body.F32( (Float32) pose[ c ] );
        }
    }
    body.I32( 0 );
    writer.AddExport( skeletonClass, 0, "SK_Test", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** A transform as the test poses write it: rotation (x, y, z, w), translation, scale */
struct STestTransform
{
    double rotation[ 4 ];
    double translation[ 3 ];
    double scale[ 3 ];
};

static STestTransform
Transform( double qz, double qw, double tz, double scale )
{
    STestTransform t;
    t.rotation[ 0 ] = 0; t.rotation[ 1 ] = 0; t.rotation[ 2 ] = qz; t.rotation[ 3 ] = qw;
    t.translation[ 0 ] = 0; t.translation[ 1 ] = 0; t.translation[ 2 ] = tz;
    t.scale[ 0 ] = t.scale[ 1 ] = t.scale[ 2 ] = scale;
    return t;
}

/** Writes the quaternion, vector or scale of a tagged transform: the struct is in its binary form inside the tag of its member */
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

static void
WriteTransformArray( CTestPropertyWriter& p, CTestByteWriter& b, bool wide, bool tagged, const char* name, const GUCEF::vector< STestTransform >& transforms )
{
    // a transform is binary when the array is as long as its elements say; the editor packages of UE 5.0 and 5.1 store the members as tagged properties
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ArrayProperty", StructType( "Transform" ) ), false, 0, p.IsNewLayout() && !tagged );
    b.I32( (Int32) transforms.size() );
    CTestPropertyWriter::SOpen inner;
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( name, "Transform" );
    for ( size_t t=0; t<transforms.size(); ++t )
    {
        if ( tagged )
        {
            WriteTaggedMember( p, b, wide, "Rotation", "Quat", transforms[ t ].rotation, 4 );
            WriteTaggedMember( p, b, wide, "Translation", "Vector", transforms[ t ].translation, 3 );
            WriteTaggedMember( p, b, wide, "Scale3D", "Vector", transforms[ t ].scale, 3 );
            p.None();
            continue;
        }
        const double* values[ 3 ] = { transforms[ t ].rotation, transforms[ t ].translation, transforms[ t ].scale };
        const UInt32 counts[ 3 ] = { 4, 3, 3 };
        for ( UInt32 g=0; g<3; ++g )
            for ( UInt32 c=0; c<counts[ g ]; ++c )
            {
                if ( wide ) b.F64( values[ g ][ c ] );
                else b.F32( (Float32) values[ g ][ c ] );
            }
    }
    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( o );
}

/** The forms of the pose asset the tests write */
struct SPoseForm
{
    bool smartNames;            /**< PoseNames (a struct with DisplayName) instead of PoseFNames */
    bool sourcePoses;           /**< SourceLocalSpacePose with every track; else LocalSpacePose (per track, or per influence for additive) */
    bool additive;              /**< bAdditivePose with the influence table: the second pose holds the delta of the spine only */
    bool taggedTransforms;      /**< the transforms are tagged properties instead of the binary form */
};

/** The package of the pose asset "PA_Test": tracks pelvis and spine, poses base_pose and bend; the export of the asset is 0 */
static void
BuildPosePackage( Int32 legacy, Int32 ue4, Int32 ue5, const SPoseForm& form, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( legacy, ue4, ue5 );
    writer.packageName = "/Game/Pose/PA_Test";
    const bool wide = writer.ue5 >= UE5_LARGE_WORLD_COORDINATES;
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 poseClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "PoseAsset" );
    const Int32 skeletonPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, SkeletonPackageName );
    const Int32 skeletonObject = writer.AddImport( "/Script/Engine", "Skeleton", skeletonPackage, "SK_Test" );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "Skeleton", T( "ObjectProperty" ) ); body.I32( skeletonObject ); p.End( o );
    if ( form.additive )
    {
        o = p.Begin( "bAdditivePose", T( "BoolProperty" ), true );
        p.End( o );
    }

    o = p.Begin( "PoseContainer", StructType( "PoseDataContainer" ) );
    CTestPropertyWriter::SOpen inner;
    if ( form.smartNames )
    {
        // a smart name is stored in its binary form: the display name
        CTestPropertyWriter::SOpen a = p.Begin( "PoseNames", T( "ArrayProperty", StructType( "SmartName" ) ), false, 0, p.IsNewLayout() );
        body.I32( 2 );
        if ( !p.IsNewLayout() )
            inner = p.BeginInnerStructTag( "PoseNames", "SmartName" );
        writer.names.WriteName( body, "base_pose" );
        writer.names.WriteName( body, "bend" );
        if ( !p.IsNewLayout() )
            p.End( inner );
        p.End( a );
    }
    else
    {
        CTestPropertyWriter::SOpen a = p.Begin( "PoseFNames", T( "ArrayProperty", T( "NameProperty" ) ) );
        body.I32( 2 );
        writer.names.WriteName( body, "base_pose" );
        writer.names.WriteName( body, "bend" );
        p.End( a );
    }
    CTestPropertyWriter::SOpen a = p.Begin( "Tracks", T( "ArrayProperty", T( "NameProperty" ) ) );
    body.I32( 2 );
    writer.names.WriteName( body, "pelvis" );
    writer.names.WriteName( body, "spine" );
    p.End( a );

    if ( form.additive )
    {
        // pose 0 holds the full base pose ( pelvis, spine ), pose 1 the delta of the spine
        a = p.Begin( "TrackPoseInfluenceIndices", T( "ArrayProperty", StructType( "PoseAssetInfluences" ) ) );
        body.I32( 2 );
        if ( !p.IsNewLayout() )
            inner = p.BeginInnerStructTag( "TrackPoseInfluenceIndices", "PoseAssetInfluences" );
        static const Int32 entries[ 2 ][ 2 ][ 2 ] = { { { 0, 0 }, { -1, -1 } }, { { 0, 1 }, { 1, 0 } } };
        for ( UInt32 t=0; t<2; ++t )
        {
            CTestPropertyWriter::SOpen list = p.Begin( "Influences", T( "ArrayProperty", StructType( "PoseAssetInfluence" ) ) );
            const Int32 count = 0 == t ? 1 : 2;
            body.I32( count );
            CTestPropertyWriter::SOpen innerList;
            if ( !p.IsNewLayout() )
                innerList = p.BeginInnerStructTag( "Influences", "PoseAssetInfluence" );
            for ( Int32 e=0; e<count; ++e )
            {
                CTestPropertyWriter::SOpen v = p.Begin( "PoseIndex", T( "IntProperty" ) ); body.I32( entries[ t ][ e ][ 0 ] ); p.End( v );
                v = p.Begin( "BoneTransformIndex", T( "IntProperty" ) ); body.I32( entries[ t ][ e ][ 1 ] ); p.End( v );
                p.None();
            }
            if ( !p.IsNewLayout() )
                p.End( innerList );
            p.End( list );
            p.None();
        }
        if ( !p.IsNewLayout() )
            p.End( inner );
        p.End( a );
    }

    a = p.Begin( "Poses", T( "ArrayProperty", StructType( "PoseData" ) ) );
    body.I32( 2 );
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( "Poses", "PoseData" );
    for ( UInt32 pose=0; pose<2; ++pose )
    {
        GUCEF::vector< STestTransform > transforms;
        if ( form.additive )
        {
            if ( 0 == pose )
            {
                transforms.push_back( Transform( 0.0, 1.0, 90.0, 1.0 ) );
                transforms.push_back( Transform( 0.0, 1.0, 10.0, 1.0 ) );
            }
            else
                transforms.push_back( Transform( 0.70711, 0.70711, 0.0, 0.0 ) );
        }
        else
        {
            transforms.push_back( Transform( 0.0, 1.0, 90.0, 1.0 ) );
            transforms.push_back( 0 == pose ? Transform( 0.0, 1.0, 10.0, 1.0 ) : Transform( 0.70711, 0.70711, 10.0, 1.0 ) );
        }
        WriteTransformArray( p, body, wide, form.taggedTransforms, form.sourcePoses ? "SourceLocalSpacePose" : "LocalSpacePose", transforms );
        p.None();
    }
    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( a );
    p.None();
    p.End( o );
    p.None();
    writer.AddExport( poseClass, 0, "PA_Test", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

static Int32
FindNode( const CAssetScene& scene, const CORE::CString& name )
{
    for ( size_t n=0; n<scene.nodes.size(); ++n )
        if ( scene.nodes[ n ].name == name )
            return (Int32) n;
    return -1;
}

static const CAssetAnimationChannel*
FindChannel( const CAssetAnimation& animation, UInt32 node, TAnimationPath path )
{
    for ( size_t c=0; c<animation.channels.size(); ++c )
        if ( animation.channels[ c ].targetNode == node && animation.channels[ c ].path == path )
            return &animation.channels[ c ];
    return GUCEF_NULL;
}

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

/** Converts the pose package with the skeleton package reachable through the resolver */
static bool
ConvertPosePackage( const GUCEF::vector< UInt8 >& bytes, Int32 legacy, Int32 ue4, Int32 ue5, CAssetScene& scene, CConversionReport& report )
{
    GUCEF::vector< UInt8 > skeleton;
    BuildSkeletonPackage( legacy, ue4, ue5, skeleton );
    if ( !WriteWorkFile( "pose/SK_Test.uasset", skeleton ) )
        return false;
    CUnrealObjectPathResolver resolver;
    resolver.AddPackage( SkeletonPackageName, WorkVfsPath( "pose/SK_Test.uasset" ) );
    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "pose" ) )
        return false;
    return CUnrealPoseAssetConverter::AddToScene( package, 0, resolver, scene, report );
}

/** The clip of the test pose asset: three bone nodes, two keys per channel at 0 and 1 s, the spine turned in the second pose */
static bool
CheckPoseClip( const CAssetScene& scene )
{
    if ( 3 != scene.nodes.size() || 1 != scene.animations.size() )
        return false;
    const CAssetAnimation& animation = scene.animations[ 0 ];
    const Int32 pelvis = FindNode( scene, "pelvis" );
    const Int32 spine = FindNode( scene, "spine" );
    if ( pelvis < 0 || spine < 0 || "PA_Test" != animation.name || !animation.sampled || !Near( animation.frameRate, 1.0 ) || !Near( animation.lastFrame, 1.0 ) || animation.loop )
        return false;
    const CAssetAnimationChannel* spineRotation = FindChannel( animation, (UInt32) spine, ANIMATIONPATH_ROTATION );
    const CAssetAnimationChannel* spinePosition = FindChannel( animation, (UInt32) spine, ANIMATIONPATH_TRANSLATION );
    const CAssetAnimationChannel* pelvisPosition = FindChannel( animation, (UInt32) pelvis, ANIMATIONPATH_TRANSLATION );
    const CAssetAnimationChannel* pelvisScale = FindChannel( animation, (UInt32) pelvis, ANIMATIONPATH_SCALE );
    if ( GUCEF_NULL == spineRotation || GUCEF_NULL == spinePosition || GUCEF_NULL == pelvisPosition || GUCEF_NULL == pelvisScale )
        return false;
    if ( 2 != spineRotation->times.size() || 8 != spineRotation->values.size() || 2 != pelvisPosition->times.size() || 6 != pelvisPosition->values.size() )
        return false;
    if ( !Near( spineRotation->times[ 0 ], 0.0 ) || !Near( spineRotation->times[ 1 ], 1.0 ) || ANIMATIONINTERPOLATION_LINEAR != spineRotation->interpolation )
        return false;
    // the base pose: identity rotation; the bend: the quarter turn about Z
    if ( !Near( spineRotation->values[ 2 ], 0.0 ) || !Near( spineRotation->values[ 3 ], 1.0 ) || !Near( spineRotation->values[ 6 ], 0.70711 ) || !Near( spineRotation->values[ 7 ], 0.70711 ) )
        return false;
    for ( UInt32 k=0; k<2; ++k )
        if ( !Near( pelvisPosition->values[ k * 3 + 2 ], 90.0 ) || !Near( spinePosition->values[ k * 3 + 2 ], 10.0 ) || !Near( pelvisScale->values[ k * 3 ], 1.0 ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealPoseAssetTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.PoseAsset" );

    GUCEF_TESTFW_TESTCASE( "PoseAsset: the reader takes the SmartName pose names, tracks and source poses of the UE 5.0 form" )
    try
    {
        SPoseForm form = { true, true, false, false };
        GUCEF::vector< UInt8 > bytes;
        BuildPosePackage( -8, 522, 1008, form, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "pose" ) );
        CUnrealPoseAssetReader reader;
        CUnrealPoseAsset asset;
        ASSERT_TRUE( reader.Read( package, 0, asset ) );
        ASSERT_TRUE( "PA_Test" == asset.name && "/Game/Pose/SK_Test.SK_Test" == asset.skeletonPath && !asset.additive && !asset.poseTracksAreDelta );
        ASSERT_TRUE( 2 == asset.poseNames.size() && "base_pose" == asset.poseNames[ 0 ] && "bend" == asset.poseNames[ 1 ] );
        ASSERT_TRUE( 2 == asset.trackNames.size() && "pelvis" == asset.trackNames[ 0 ] && "spine" == asset.trackNames[ 1 ] );
        ASSERT_TRUE( 2 == asset.poses.size() && 2 == asset.poses[ 1 ].tracks.size() && asset.poses[ 1 ].tracks[ 1 ].present );
        ASSERT_TRUE( Near( 0.70711, asset.poses[ 1 ].tracks[ 1 ].rotation[ 2 ] ) && Near( 10.0, asset.poses[ 1 ].tracks[ 1 ].translation[ 2 ] ) && Near( 1.0, asset.poses[ 0 ].tracks[ 0 ].scale[ 0 ] ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PoseAsset: the SmartName form with source poses becomes the skeleton nodes and one clip of two one-frame poses" )
    try
    {
        SPoseForm form = { true, true, false, false };
        GUCEF::vector< UInt8 > bytes;
        BuildPosePackage( -8, 522, 1008, form, bytes );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertPosePackage( bytes, -8, 522, 1008, scene, report ) );
        ASSERT_TRUE( CheckPoseClip( scene ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) && 0 == report.GetItemCount( REPORTITEM_SKIPPED ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "2 poses of 2 bones" ) && 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "pose driver" ) );
        const CORE::CDataNode* names = scene.extras.FindChild( "poseAssets" ) ? scene.extras.FindChild( "poseAssets" )->FindChild( "PA_Test" ) : GUCEF_NULL;
        ASSERT_TRUE( GUCEF_NULL != names && 2 == names->GetNrOfDirectChildNodes() && "bend" == names->GetFirstChild()->GetNext()->GetValue().AsString() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PoseAsset: transforms stored as tagged properties, as the editor packages of UE 5.0 and 5.1 hold them, are read as such" )
    try
    {
        SPoseForm form = { true, true, false, true };
        GUCEF::vector< UInt8 > bytes;
        BuildPosePackage( -8, 522, 1008, form, bytes );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertPosePackage( bytes, -8, 522, 1008, scene, report ) );
        ASSERT_TRUE( CheckPoseClip( scene ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_SKIPPED ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PoseAsset: the PoseFNames form of UE 5.3 and later gives the same clip" )
    try
    {
        SPoseForm form = { false, true, false, false };
        GUCEF::vector< UInt8 > bytes;
        BuildPosePackage( -8, 522, 1017, form, bytes );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertPosePackage( bytes, -8, 522, 1017, scene, report ) );
        ASSERT_TRUE( CheckPoseClip( scene ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_SKIPPED ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PoseAsset: the UE 4 form with one local pose per track gives the same clip" )
    try
    {
        SPoseForm form = { true, false, false, false };
        GUCEF::vector< UInt8 > bytes;
        BuildPosePackage( -7, 517, 0, form, bytes );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertPosePackage( bytes, -7, 517, 0, scene, report ) );
        ASSERT_TRUE( CheckPoseClip( scene ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_SKIPPED ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PoseAsset: an additive 5.x asset without source poses is composed with its base pose and reported as full poses" )
    try
    {
        SPoseForm form = { false, false, true, false };
        GUCEF::vector< UInt8 > bytes;
        BuildPosePackage( -8, 522, 1017, form, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "pose" ) );
        CUnrealPoseAssetReader reader;
        CUnrealPoseAsset asset;
        ASSERT_TRUE( reader.Read( package, 0, asset ) );
        ASSERT_TRUE( asset.additive && asset.poseTracksAreDelta && 0 == asset.basePose );
        ASSERT_TRUE( asset.poses[ 1 ].tracks[ 1 ].present && !asset.poses[ 1 ].tracks[ 0 ].present );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertPosePackage( bytes, -8, 522, 1017, scene, report ) );
        ASSERT_TRUE( CheckPoseClip( scene ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "additive pose asset converted as full poses" ) && 0 == report.GetItemCount( REPORTITEM_ERROR ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "PoseAsset: an asset with a skeleton that is not in the pack is skipped with the reason" )
    try
    {
        SPoseForm form = { false, true, false, false };
        GUCEF::vector< UInt8 > bytes;
        BuildPosePackage( -8, 522, 1017, form, bytes );
        CUnrealObjectPathResolver resolver;
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "pose" ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_FALSE( CUnrealPoseAssetConverter::AddToScene( package, 0, resolver, scene, report ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_SKIPPED, "is not in the pack" ) && scene.animations.empty() && 0 == report.GetItemCount( REPORTITEM_ERROR ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
