/*
 *  assetpluginUNREAL_TestApp: Tests of the AnimSequence reader and converter of UE 4 raw tracks and the UE 5.0 and 5.1 AnimDataModel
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
#include "assetpluginUNREAL_CUnrealAnimSequenceReader.h"
#include "assetpluginUNREAL_CUnrealAnimSequenceConverter.h"

#include "TestUnrealSupport.h"
#include "TestUnrealWriter.h"

#include "TestUnrealAnimSequence.h"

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

static const char* const SkeletonPackageName = "/Game/Anim/SK_Test";

/*-------------------------------------------------------------------------*/

static bool
Near( Float32 a, Float32 b )
{
    return fabs( a - b ) < 1e-4f;
}

/*-------------------------------------------------------------------------*/

/** The package of a skeleton with the bones root, pelvis (child of root) and spine (child of pelvis) */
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

static void
WriteBulk( CTestByteWriter& b, UInt32 components, const Float32* values, UInt32 keys )
{
    b.I32( (Int32) components * 4 );
    b.I32( (Int32) keys );
    for ( UInt32 i=0; i<keys*components; ++i )
        b.F32( values[ i ] );
}

/** The keys of the test animation: pelvis moves up in three keys, the spine turns about Z in three keys */
static const Float32 PelvisPositions[ 9 ] = { 0, 0, 90, 0, 0, 95, 0, 0, 100 };
static const Float32 PelvisRotations[ 4 ] = { 0, 0, 0, 1 };
static const Float32 UnitScale[ 3 ] = { 1, 1, 1 };
static const Float32 SpinePositions[ 3 ] = { 0, 0, 10 };
static const Float32 SpineRotations[ 12 ] = { 0, 0, 0, 1,  0, 0, 0.3826834f, 0.9238795f,  0, 0, 0.7071068f, 0.7071068f };

static void
WriteTestTracks( CTestByteWriter& b )
{
    WriteBulk( b, 3, PelvisPositions, 3 );
    WriteBulk( b, 4, PelvisRotations, 1 );
    WriteBulk( b, 3, UnitScale, 1 );
}

static void
WriteTestSpine( CTestByteWriter& b )
{
    WriteBulk( b, 3, SpinePositions, 1 );
    WriteBulk( b, 4, SpineRotations, 3 );
    WriteBulk( b, 3, UnitScale, 1 );
}

/*-------------------------------------------------------------------------*/

/**
 *  The package of an AnimSequence of the test animation. dataModel false: the UE 4 layout with the raw tracks after the properties;
 *  true: the UE 5.0 and 5.1 layout with an AnimDataModel export. The export index of the sequence is 0 for UE 4 and 1 for the model form.
 */
static void
BuildAnimPackage( Int32 legacy, Int32 ue4, Int32 ue5, bool dataModel, bool step, bool noSkeleton, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( legacy, ue4, ue5 );
    writer.packageName = "/Game/Anim/A_Test";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 sequenceClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "AnimSequence" );
    const Int32 modelClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "AnimDataModel" );
    const Int32 skeletonPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, SkeletonPackageName );
    const Int32 skeletonObject = writer.AddImport( "/Script/Engine", "Skeleton", skeletonPackage, "SK_Test" );

    if ( dataModel )
    {
        // export 1: the model, its outer is the sequence (export 2)
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "BoneAnimationTracks", T( "ArrayProperty", StructType( "BoneAnimationTrack" ) ) );
        body.I32( 2 );
        CTestPropertyWriter::SOpen inner;
        if ( !p.IsNewLayout() )
            inner = p.BeginInnerStructTag( "BoneAnimationTracks", "BoneAnimationTrack" );
        for ( UInt32 t=0; t<2; ++t )
        {
            CTestPropertyWriter::SOpen a = p.Begin( "InternalTrackData", StructType( "RawAnimSequenceTrack" ), false, 0, true );
            if ( 0 == t ) WriteTestTracks( body ); else WriteTestSpine( body );
            p.End( a );
            a = p.Begin( "BoneTreeIndex", T( "IntProperty" ) ); body.I32( 0 == t ? 1 : 2 ); p.End( a );
            a = p.Begin( "Name", T( "NameProperty" ) ); writer.names.WriteName( body, 0 == t ? "pelvis" : "spine" ); p.End( a );
            p.None();
        }
        if ( !p.IsNewLayout() )
            p.End( inner );
        p.End( o );
        o = p.Begin( "PlayLength", T( "FloatProperty" ) ); body.F32( 1.0f ); p.End( o );
        o = p.Begin( "FrameRate", StructType( "FrameRate" ) );
        CTestPropertyWriter::SOpen a = p.Begin( "Numerator", T( "IntProperty" ) ); body.I32( 2 ); p.End( a );
        a = p.Begin( "Denominator", T( "IntProperty" ) ); body.I32( 1 ); p.End( a );
        p.None();
        p.End( o );
        o = p.Begin( "NumberOfFrames", T( "IntProperty" ) ); body.I32( 2 ); p.End( o );
        o = p.Begin( "NumberOfKeys", T( "IntProperty" ) ); body.I32( 3 ); p.End( o );
        p.None();
        writer.AddExport( modelClass, 2, "AnimDataModel_0", body );
    }

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o;
    if ( !noSkeleton )
    {
        o = p.Begin( "Skeleton", T( "ObjectProperty" ) ); body.I32( skeletonObject ); p.End( o );
    }
    if ( !dataModel )
    {
        o = p.Begin( "SequenceLength", T( "FloatProperty" ) ); body.F32( 1.0f ); p.End( o );
        o = p.Begin( "NumFrames", T( "IntProperty" ) ); body.I32( 3 ); p.End( o );
        o = p.Begin( "AnimationTrackNames", T( "ArrayProperty", T( "NameProperty" ) ) );
        body.I32( 2 );
        writer.names.WriteName( body, "pelvis" );
        writer.names.WriteName( body, "spine" );
        p.End( o );
        o = p.Begin( "TrackToSkeletonMapTable", T( "ArrayProperty", StructType( "TrackToSkeletonMap" ) ) );
        body.I32( 2 );
        CTestPropertyWriter::SOpen inner;
        if ( !p.IsNewLayout() )
            inner = p.BeginInnerStructTag( "TrackToSkeletonMapTable", "TrackToSkeletonMap" );
        for ( UInt32 t=0; t<2; ++t )
        {
            CTestPropertyWriter::SOpen a = p.Begin( "BoneTreeIndex", T( "IntProperty" ) ); body.I32( 0 == t ? 1 : 2 ); p.End( a );
            p.None();
        }
        if ( !p.IsNewLayout() )
            p.End( inner );
        p.End( o );
    }
    else
    {
        o = p.Begin( "DataModel", T( "ObjectProperty" ) ); body.I32( 1 ); p.End( o );
    }
    o = p.Begin( "Interpolation", T( "ByteProperty", T( "EAnimInterpolationType" ) ) );
    writer.names.WriteName( body, step ? "EAnimInterpolationType::Step" : "EAnimInterpolationType::Linear" );
    p.End( o );
    o = p.Begin( "bLoop", T( "BoolProperty" ), true );
    p.None();
    if ( !dataModel )
    {
        // the native data: guid flag, strip flags, the raw tracks and the source raw tracks (none)
        body.Bool32( false );
        body.U8( 0 ); body.U8( 0 );
        body.I32( 2 );
        WriteTestTracks( body );
        WriteTestSpine( body );
        body.I32( 0 );
    }
    writer.AddExport( sequenceClass, 0, "A_Test", body );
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

/** The clip of the test animation as the converter must have made it, whichever layout the sequence came from */
static bool
CheckTestClip( const CAssetScene& scene, bool step )
{
    if ( 3 != scene.nodes.size() || 1 != scene.skins.size() || 1 != scene.animations.size() )
        return false;
    const CAssetAnimation& animation = scene.animations[ 0 ];
    const Int32 pelvis = FindNode( scene, "pelvis" );
    const Int32 spine = FindNode( scene, "spine" );
    if ( pelvis < 0 || spine < 0 || "A_Test" != animation.name || !animation.sampled || !Near( animation.frameRate, 2.0f ) || !Near( animation.lastFrame, 2.0f ) || !animation.loop )
        return false;
    const TAnimationInterpolation expected = step ? ANIMATIONINTERPOLATION_STEP : ANIMATIONINTERPOLATION_LINEAR;

    const CAssetAnimationChannel* position = FindChannel( animation, (UInt32) pelvis, ANIMATIONPATH_TRANSLATION );
    if ( GUCEF_NULL == position || expected != position->interpolation || 3 != position->times.size() || 9 != position->values.size() )
        return false;
    if ( !Near( position->times[ 0 ], 0.0f ) || !Near( position->times[ 1 ], 0.5f ) || !Near( position->times[ 2 ], 1.0f ) )
        return false;
    for ( UInt32 v=0; v<9; ++v )
        if ( !Near( position->values[ v ], PelvisPositions[ v ] ) )
            return false;

    // a single key is one key at time 0
    const CAssetAnimationChannel* rotation = FindChannel( animation, (UInt32) pelvis, ANIMATIONPATH_ROTATION );
    const CAssetAnimationChannel* scale = FindChannel( animation, (UInt32) pelvis, ANIMATIONPATH_SCALE );
    if ( GUCEF_NULL == rotation || 1 != rotation->times.size() || !Near( rotation->times[ 0 ], 0.0f ) || 4 != rotation->values.size() || !Near( rotation->values[ 3 ], 1.0f ) )
        return false;
    if ( GUCEF_NULL == scale || 1 != scale->times.size() || 3 != scale->values.size() )
        return false;

    const CAssetAnimationChannel* spinePosition = FindChannel( animation, (UInt32) spine, ANIMATIONPATH_TRANSLATION );
    const CAssetAnimationChannel* spineRotation = FindChannel( animation, (UInt32) spine, ANIMATIONPATH_ROTATION );
    if ( GUCEF_NULL == spinePosition || 1 != spinePosition->times.size() || GUCEF_NULL == spineRotation || 3 != spineRotation->times.size() || 12 != spineRotation->values.size() )
        return false;
    if ( !Near( spineRotation->times[ 1 ], 0.5f ) || !Near( spineRotation->values[ 10 ], 0.7071068f ) || !Near( spineRotation->values[ 11 ], 0.7071068f ) )
        return false;

    // the root has no track: no channel
    if ( GUCEF_NULL != FindChannel( animation, (UInt32) FindNode( scene, "root" ), ANIMATIONPATH_TRANSLATION ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Converts the package into a scene with the skeleton package reachable through the resolver */
static bool
ConvertAnimPackage( const GUCEF::vector< UInt8 >& bytes, UInt32 exportIndex, bool withSkeleton, Int32 legacy, Int32 ue4, Int32 ue5, CAssetScene& scene, CConversionReport& report )
{
    CUnrealObjectPathResolver resolver;
    if ( withSkeleton )
    {
        GUCEF::vector< UInt8 > skeleton;
        BuildSkeletonPackage( legacy, ue4, ue5, skeleton );
        if ( !WriteWorkFile( "anim/SK_Test.uasset", skeleton ) )
            return false;
        resolver.AddPackage( SkeletonPackageName, WorkVfsPath( "anim/SK_Test.uasset" ) );
    }
    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "anim" ) )
        return false;
    return CUnrealAnimSequenceConverter::AddToScene( package, exportIndex, resolver, scene, report );
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealAnimSequenceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.AnimSequence" );

    GUCEF_TESTFW_TESTCASE( "AnimSequence: the reader takes the raw tracks, names and skeleton map of the UE 4 layout" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildAnimPackage( -7, 517, 0, false, false, false, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "anim" ) );
        CUnrealAnimSequenceReader reader;
        CUnrealAnimSequence sequence;
        ASSERT_TRUE( reader.Read( package, 0, sequence ) );
        ASSERT_TRUE( "A_Test" == sequence.name && "/Game/Anim/SK_Test.SK_Test" == sequence.skeletonPath );
        ASSERT_TRUE( 3 == sequence.keyCount && fabs( sequence.duration - 1.0 ) < 1e-6 && sequence.loop && !sequence.stepInterpolation && 0 == sequence.additiveType );
        ASSERT_TRUE( 2 == sequence.tracks.size() );
        ASSERT_TRUE( "pelvis" == sequence.tracks[ 0 ].boneName && 1 == sequence.tracks[ 0 ].boneTreeIndex && "spine" == sequence.tracks[ 1 ].boneName && 2 == sequence.tracks[ 1 ].boneTreeIndex );
        ASSERT_TRUE( 9 == sequence.tracks[ 0 ].positions.size() && 4 == sequence.tracks[ 0 ].rotations.size() && 3 == sequence.tracks[ 0 ].scales.size() );
        ASSERT_TRUE( Near( 95.0f, sequence.tracks[ 0 ].positions[ 5 ] ) && 12 == sequence.tracks[ 1 ].rotations.size() && Near( 0.3826834f, sequence.tracks[ 1 ].rotations[ 6 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimSequence: a UE 4 sequence becomes the skeleton nodes, a skin and a clip with the keys as written" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildAnimPackage( -7, 517, 0, false, false, false, bytes );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertAnimPackage( bytes, 0, true, -7, 517, 0, scene, report ) );
        ASSERT_TRUE( CheckTestClip( scene, false ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) && 0 == report.GetItemCount( REPORTITEM_SKIPPED ) );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "2 bone track(s)" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimSequence: the UE 5.0 AnimDataModel with the same data gives the same clip" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildAnimPackage( -8, 522, 1009, true, false, false, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "anim" ) );
        CUnrealAnimSequenceReader reader;
        CUnrealAnimSequence sequence;
        ASSERT_TRUE( reader.Read( package, 1, sequence ) );
        ASSERT_TRUE( 3 == sequence.keyCount && 2 == sequence.frameRateNumerator && 1 == sequence.frameRateDenominator && fabs( sequence.duration - 1.0 ) < 1e-6 );
        ASSERT_TRUE( 2 == sequence.tracks.size() && "pelvis" == sequence.tracks[ 0 ].boneName && 2 == sequence.tracks[ 1 ].boneTreeIndex );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertAnimPackage( bytes, 1, true, -8, 522, 1009, scene, report ) );
        ASSERT_TRUE( CheckTestClip( scene, false ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimSequence: the AnimDataModel of the complete type name layout (binary track data flagged in the tag) gives the same clip" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildAnimPackage( -9, 522, 1012, true, false, false, bytes );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertAnimPackage( bytes, 1, true, -9, 522, 1012, scene, report ) );
        ASSERT_TRUE( CheckTestClip( scene, false ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimSequence: the step interpolation of the sequence gives step channels" )
    try
    {
        GUCEF::vector< UInt8 > raw;
        BuildAnimPackage( -7, 517, 0, false, true, false, raw );
        CAssetScene rawScene;
        CConversionReport rawReport;
        ASSERT_TRUE( ConvertAnimPackage( raw, 0, true, -7, 517, 0, rawScene, rawReport ) );
        ASSERT_TRUE( CheckTestClip( rawScene, true ) );
        GUCEF::vector< UInt8 > model;
        BuildAnimPackage( -8, 522, 1009, true, true, false, model );
        CAssetScene modelScene;
        CConversionReport modelReport;
        ASSERT_TRUE( ConvertAnimPackage( model, 1, true, -8, 522, 1009, modelScene, modelReport ) );
        ASSERT_TRUE( CheckTestClip( modelScene, true ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimSequence: a skeleton that is not in the pack, or a sequence without one, is skipped without an error" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildAnimPackage( -7, 517, 0, false, false, false, bytes );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_FALSE( ConvertAnimPackage( bytes, 0, false, -7, 517, 0, scene, report ) );
        ASSERT_TRUE( scene.animations.empty() && scene.nodes.empty() );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 1 == CountReportItems( report, REPORTITEM_SKIPPED, "is not in the pack" ) );

        GUCEF::vector< UInt8 > none;
        BuildAnimPackage( -7, 517, 0, false, false, true, none );
        CAssetScene noneScene;
        CConversionReport noneReport;
        ASSERT_FALSE( ConvertAnimPackage( none, 0, true, -7, 517, 0, noneScene, noneReport ) );
        ASSERT_TRUE( 0 == noneReport.GetItemCount( REPORTITEM_ERROR ) && 1 == CountReportItems( noneReport, REPORTITEM_SKIPPED, "names no Skeleton" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
