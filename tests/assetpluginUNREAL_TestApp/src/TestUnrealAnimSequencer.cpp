/*
 *  assetpluginUNREAL_TestApp: Tests of the AnimationSequencerDataModel reader of UE 5.2 and later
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

#include "AssetConverterLib.h"

#include "assetpluginUNREAL_UnrealVersions.h"
#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#include "assetpluginUNREAL_CUnrealAnimSequenceReader.h"
#include "assetpluginUNREAL_CUnrealAnimSequenceConverter.h"
#include "assetpluginUNREAL_CUnrealAnimSequencerModelReader.h"

#include "TestUnrealSupport.h"
#include "TestUnrealWriter.h"

#include "TestUnrealAnimSequencer.h"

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

static const char* const SkeletonPackageName = "/Game/Sequencer/SK_Rig";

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
            else body.F32( (float) pose[ c ] );
        }
    }
    body.I32( 0 );
    writer.AddExport( skeletonClass, 0, "SK_Rig", body );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

struct SKeySpec
{
    Int32 frame;
    double value;
};

/** The binary form of a float channel (the layout that serialises channels completely) with linear keys and ticks of 24000 per second */
static void
WriteChannel( CTestByteWriter& b, const SKeySpec* keys, UInt32 count, double defaultValue, bool hasDefault )
{
    b.U8( 4 );
    b.U8( 4 );
    b.I32( 4 );
    b.I32( (Int32) count );
    for ( UInt32 i=0; i<count; ++i )
        b.I32( keys[ i ].frame );
    b.I32( 28 );
    b.I32( (Int32) count );
    for ( UInt32 i=0; i<count; ++i )
    {
        b.F32( (float) keys[ i ].value );
        b.F32( 0.0f );
        b.F32( 0.0f );
        b.F32( 0.0f );
        b.F32( 0.0f );
        b.U8( 0 );
        b.Zero( 3 );
        b.U8( 0 );
        b.U8( 0 );
        b.Zero( 2 );
    }
    b.F32( (float) defaultValue );
    b.Bool32( hasDefault );
    b.I32( 24000 );
    b.I32( 1 );
}

/*-------------------------------------------------------------------------*/

static const SKeySpec PelvisZ[ 2 ] = { { 0, 90.0 }, { 24000, 100.0 } };

/** What the test package contains */
struct SRigOptions
{
    const char* executeMode;    /**< the value of FKRigExecuteMode, NULL: the property is absent */
    bool scalar;                /**< a scalar control "Blink" with two keys */
    bool sequenceCurve;         /**< a float curve "Smile" on the sequence itself */
    bool frameRate;             /**< the frame rate 2/1 on the model */
    bool lowerCaseSuffix;       /**< the control names end in _control */

    SRigOptions( void ) : executeMode( "EControlRigFKRigExecuteMode::Direct" ), scalar( false ), sequenceCurve( false ), frameRate( true ), lowerCaseSuffix( false ) {}
};

/**
 *  The package of an AnimSequence of UE 5.2 and later: export 0 the data model, 1 the movie scene, 2 the control rig track, 3 its
 *  section with the controls Pelvis_CONTROL (translation Z keys 90 at tick 0 and 100 at tick 24000) and Spine_CONTROL (rotation yaw
 *  constant 90), 4 the AnimSequence.
 */
static void
BuildSequencerPackage( const SRigOptions& options, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1012 );
    writer.packageName = "/Game/Sequencer/A_Rig";
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::SequencerObjectVersion(), 14 ) );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 sequenceClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "AnimSequence" );
    const Int32 modelClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "AnimationSequencerDataModel" );
    const Int32 sceneClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieScene" );
    const Int32 trackClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneControlRigParameterTrack" );
    const Int32 sectionClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneControlRigParameterSection" );
    const Int32 skeletonPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, SkeletonPackageName );
    const Int32 skeletonObject = writer.AddImport( "/Script/Engine", "Skeleton", skeletonPackage, "SK_Rig" );

    // export 0: the model
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "MovieScene", T( "ObjectProperty" ) ); body.I32( 2 ); p.End( o );
        if ( options.frameRate )
        {
            o = p.Begin( "FrameRate", StructType( "FrameRate" ) );
            CTestPropertyWriter::SOpen a = p.Begin( "Numerator", T( "IntProperty" ) ); body.I32( 2 ); p.End( a );
            a = p.Begin( "Denominator", T( "IntProperty" ) ); body.I32( 1 ); p.End( a );
            p.None();
            p.End( o );
        }
        p.None();
        writer.AddExport( modelClass, 5, "AnimationSequencerDataModel_0", body );
    }
    // export 1: the movie scene
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "MasterTracks", T( "ArrayProperty", T( "ObjectProperty" ) ) );
        body.I32( 1 );
        body.I32( 3 );
        p.End( o );
        p.None();
        writer.AddExport( sceneClass, 1, "MovieScene_0", body );
    }
    // export 2: the control rig track
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "Sections", T( "ArrayProperty", T( "ObjectProperty" ) ) );
        body.I32( 1 );
        body.I32( 4 );
        p.End( o );
        p.None();
        writer.AddExport( trackClass, 2, "MovieSceneControlRigParameterTrack_0", body );
    }
    // export 3: the section
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o;
        if ( GUCEF_NULL != options.executeMode )
        {
            o = p.Begin( "FKRigExecuteMode", T( "ByteProperty", T( "EControlRigFKRigExecuteMode" ) ) );
            writer.names.WriteName( body, options.executeMode );
            p.End( o );
        }
        o = p.Begin( "TransformParameterNamesAndCurves", T( "ArrayProperty", StructType( "TransformParameterNameAndCurves" ) ) );
        body.I32( 2 );
        CTestPropertyWriter::SOpen inner;
        if ( !p.IsNewLayout() )
            inner = p.BeginInnerStructTag( "TransformParameterNamesAndCurves", "TransformParameterNameAndCurves" );
        for ( UInt32 c=0; c<2; ++c )
        {
            CTestPropertyWriter::SOpen a = p.Begin( "ParameterName", T( "NameProperty" ) );
            if ( 0 == c ) writer.names.WriteName( body, options.lowerCaseSuffix ? "Pelvis_control" : "Pelvis_CONTROL" );
            else writer.names.WriteName( body, options.lowerCaseSuffix ? "Spine_control" : "Spine_CONTROL" );
            p.End( a );
            if ( 0 == c )
            {
                a = p.Begin( "Translation", StructType( "MovieSceneFloatChannel" ), false, 2, true );
                WriteChannel( body, PelvisZ, 2, 0.0, false );
                p.End( a );
            }
            else
            {
                a = p.Begin( "Rotation", StructType( "MovieSceneFloatChannel" ), false, 2, true );
                WriteChannel( body, GUCEF_NULL, 0, 90.0, true );
                p.End( a );
            }
            p.None();
        }
        if ( !p.IsNewLayout() )
            p.End( inner );
        p.End( o );
        if ( options.scalar )
        {
            static const SKeySpec blink[ 2 ] = { { 0, 0.0 }, { 12000, 1.0 } };
            o = p.Begin( "ScalarParameterNamesAndCurves", T( "ArrayProperty", StructType( "ScalarParameterNameAndCurve" ) ) );
            body.I32( 1 );
            if ( !p.IsNewLayout() )
                inner = p.BeginInnerStructTag( "ScalarParameterNamesAndCurves", "ScalarParameterNameAndCurve" );
            CTestPropertyWriter::SOpen a = p.Begin( "ParameterName", T( "NameProperty" ) ); writer.names.WriteName( body, "Blink" ); p.End( a );
            a = p.Begin( "ParameterCurve", StructType( "MovieSceneFloatChannel" ), false, 0, true );
            WriteChannel( body, blink, 2, 0.0, false );
            p.End( a );
            p.None();
            if ( !p.IsNewLayout() )
                p.End( inner );
            p.End( o );
        }
        p.None();
        writer.AddExport( sectionClass, 3, "MovieSceneControlRigParameterSection_0", body );
    }
    // export 4: the sequence
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "Skeleton", T( "ObjectProperty" ) ); body.I32( skeletonObject ); p.End( o );
        o = p.Begin( "DataModelInterface", T( "ObjectProperty" ) ); body.I32( 1 ); p.End( o );
        if ( options.sequenceCurve )
        {
            o = p.Begin( "RawCurveData", StructType( "RawCurveTracks" ) );
            CTestPropertyWriter::SOpen a = p.Begin( "FloatCurves", T( "ArrayProperty", StructType( "FloatCurve" ) ) );
            body.I32( 1 );
            CTestPropertyWriter::SOpen inner;
            if ( !p.IsNewLayout() )
                inner = p.BeginInnerStructTag( "FloatCurves", "FloatCurve" );
            CTestPropertyWriter::SOpen n = p.Begin( "Name", T( "NameProperty" ) ); writer.names.WriteName( body, "Smile" ); p.End( n );
            p.None();
            if ( !p.IsNewLayout() )
                p.End( inner );
            p.End( a );
            p.None();
            p.End( o );
        }
        p.None();
        writer.AddExport( sequenceClass, 0, "A_Rig", body );
    }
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

/** Converts the package into a scene with the skeleton package reachable through the resolver */
static bool
ConvertSequencerPackage( const GUCEF::vector< UInt8 >& bytes, CAssetScene& scene, CConversionReport& report )
{
    CUnrealObjectPathResolver resolver;
    GUCEF::vector< UInt8 > skeleton;
    BuildSkeletonPackage( -9, 522, 1012, skeleton );
    if ( !WriteWorkFile( "sequencer/SK_Rig.uasset", skeleton ) )
        return false;
    resolver.AddPackage( SkeletonPackageName, WorkVfsPath( "sequencer/SK_Rig.uasset" ) );
    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "sequencer" ) )
        return false;
    return CUnrealAnimSequenceConverter::AddToScene( package, 4, resolver, scene, report );
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealAnimSequencerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.AnimSequencer" );

    GUCEF_TESTFW_TESTCASE( "AnimSequencer: the model reader samples the controls at the frame rate into tracks per bone" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildSequencerPackage( SRigOptions(), bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "sequencer" ) );
        CUnrealAnimSequence sequence;
        CORE::CString error;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( CUnrealAnimSequencerModelReader::Read( package, 0, sequence, error, notes ) );
        ASSERT_TRUE( 3 == sequence.keyCount && 2 == sequence.frameRateNumerator && 1 == sequence.frameRateDenominator && fabs( sequence.duration - 1.0 ) < 1e-6 );
        ASSERT_TRUE( 2 == sequence.tracks.size() );
        const CUnrealAnimSequence::STrack& pelvis = sequence.tracks[ 0 ];
        const CUnrealAnimSequence::STrack& spine = sequence.tracks[ 1 ];
        ASSERT_TRUE( "Pelvis" == pelvis.boneName && "Spine" == spine.boneName && -1 == pelvis.boneTreeIndex );
        ASSERT_TRUE( 9 == pelvis.positions.size() && pelvis.rotations.empty() && pelvis.scales.empty() );
        ASSERT_TRUE( Near( pelvis.positions[ 2 ], 90.0f ) && Near( pelvis.positions[ 5 ], 95.0f ) && Near( pelvis.positions[ 8 ], 100.0f ) && Near( pelvis.positions[ 4 ], 0.0f ) );
        ASSERT_TRUE( 12 == spine.rotations.size() && spine.positions.empty() && spine.scales.empty() );
        for ( UInt32 k=0; k<3; ++k )
            ASSERT_TRUE( Near( spine.rotations[ k * 4 ], 0.0f ) && Near( spine.rotations[ k * 4 + 1 ], 0.0f ) && Near( spine.rotations[ k * 4 + 2 ], 0.7071068f ) && Near( spine.rotations[ k * 4 + 3 ], 0.7071068f ) );
        ASSERT_TRUE( sequence.curves.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimSequencer: an AnimSequence of UE 5.2 and later becomes the skeleton and a clip with the sampled keys" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildSequencerPackage( SRigOptions(), bytes );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertSequencerPackage( bytes, scene, report ) );
        ASSERT_TRUE( 3 == scene.nodes.size() && 1 == scene.skins.size() && 1 == scene.animations.size() );
        const CAssetAnimation& animation = scene.animations[ 0 ];
        const Int32 pelvis = FindNode( scene, "pelvis" );
        const Int32 spine = FindNode( scene, "spine" );
        ASSERT_TRUE( pelvis >= 0 && spine >= 0 && "A_Rig" == animation.name && animation.sampled && Near( animation.frameRate, 2.0f ) && Near( animation.lastFrame, 2.0f ) );
        const CAssetAnimationChannel* position = FindChannel( animation, (UInt32) pelvis, ANIMATIONPATH_TRANSLATION );
        ASSERT_TRUE( GUCEF_NULL != position && 3 == position->times.size() && 9 == position->values.size() );
        ASSERT_TRUE( Near( position->times[ 0 ], 0.0f ) && Near( position->times[ 1 ], 0.5f ) && Near( position->times[ 2 ], 1.0f ) );
        ASSERT_TRUE( Near( position->values[ 2 ], 90.0f ) && Near( position->values[ 5 ], 95.0f ) && Near( position->values[ 8 ], 100.0f ) );
        const CAssetAnimationChannel* rotation = FindChannel( animation, (UInt32) spine, ANIMATIONPATH_ROTATION );
        ASSERT_TRUE( GUCEF_NULL != rotation && 3 == rotation->times.size() && 12 == rotation->values.size() );
        ASSERT_TRUE( Near( rotation->values[ 10 ], 0.7071068f ) && Near( rotation->values[ 11 ], 0.7071068f ) );
        // a group without keys or default is not written: the bind pose stays
        ASSERT_TRUE( GUCEF_NULL == FindChannel( animation, (UInt32) pelvis, ANIMATIONPATH_ROTATION ) && GUCEF_NULL == FindChannel( animation, (UInt32) spine, ANIMATIONPATH_TRANSLATION ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_SKIPPED ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimSequencer: the suffix of a control is removed in any case and scalar controls become float curves" )
    try
    {
        SRigOptions options;
        options.lowerCaseSuffix = true;
        options.scalar = true;
        GUCEF::vector< UInt8 > bytes;
        BuildSequencerPackage( options, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "sequencer" ) );
        CUnrealAnimSequence sequence;
        CORE::CString error;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( CUnrealAnimSequencerModelReader::Read( package, 0, sequence, error, notes ) );
        ASSERT_TRUE( 2 == sequence.tracks.size() && "Pelvis" == sequence.tracks[ 0 ].boneName && "Spine" == sequence.tracks[ 1 ].boneName );
        ASSERT_TRUE( 1 == sequence.curves.size() && "Blink" == sequence.curves[ 0 ].name && 2 == sequence.curves[ 0 ].times.size() );
        ASSERT_TRUE( Near( sequence.curves[ 0 ].times[ 1 ], 0.5f ) && Near( sequence.curves[ 0 ].values[ 1 ], 1.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimSequencer: a model without a frame rate samples at 30 frames per second and says so" )
    try
    {
        SRigOptions options;
        options.frameRate = false;
        GUCEF::vector< UInt8 > bytes;
        BuildSequencerPackage( options, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "sequencer" ) );
        CUnrealAnimSequence sequence;
        CORE::CString error;
        CORE::CString::StringVector notes;
        ASSERT_TRUE( CUnrealAnimSequencerModelReader::Read( package, 0, sequence, error, notes ) );
        ASSERT_TRUE( 31 == sequence.keyCount && 30 == sequence.frameRateNumerator );
        ASSERT_TRUE( 93 == sequence.tracks[ 0 ].positions.size() && Near( sequence.tracks[ 0 ].positions[ 47 ], 95.0f ) );
        bool noted = false;
        for ( size_t n=0; n<notes.size(); ++n )
            noted = noted || notes[ n ].HasSubstr( "30 frames per second" ) >= 0;
        ASSERT_TRUE( noted );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimSequencer: another execute mode than Direct fails with an error that names it, and the converter skips the sequence" )
    try
    {
        SRigOptions options;
        options.executeMode = "EControlRigFKRigExecuteMode::Additive";
        GUCEF::vector< UInt8 > bytes;
        BuildSequencerPackage( options, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "sequencer" ) );
        CUnrealAnimSequence sequence;
        CORE::CString error;
        CORE::CString::StringVector notes;
        ASSERT_FALSE( CUnrealAnimSequencerModelReader::Read( package, 0, sequence, error, notes ) );
        ASSERT_TRUE( error.HasSubstr( "Additive" ) >= 0 );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_FALSE( ConvertSequencerPackage( bytes, scene, report ) );
        ASSERT_TRUE( scene.animations.empty() && 0 == report.GetItemCount( REPORTITEM_ERROR ) && 1 == report.GetItemCount( REPORTITEM_SKIPPED ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AnimSequencer: a model without a movie scene is refused, and the float curves of the sequence are read" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildSequencerPackage( SRigOptions(), bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "sequencer" ) );
        CUnrealAnimSequence sequence;
        CORE::CString error;
        CORE::CString::StringVector notes;
        // export 1 is the movie scene: it has no movie scene of its own
        ASSERT_FALSE( CUnrealAnimSequencerModelReader::Read( package, 1, sequence, error, notes ) );
        ASSERT_TRUE( !error.IsNULLOrEmpty() );
        ASSERT_FALSE( CUnrealAnimSequencerModelReader::Read( package, 99, sequence, error, notes ) );

        SRigOptions options;
        options.sequenceCurve = true;
        GUCEF::vector< UInt8 > withCurve;
        BuildSequencerPackage( options, withCurve );
        CUnrealPackage curvePackage;
        ASSERT_TRUE( curvePackage.OpenMemory( &withCurve[ 0 ], (UInt32) withCurve.size(), "sequencer" ) );
        CUnrealAnimSequenceReader reader;
        CUnrealAnimSequence full;
        ASSERT_TRUE( reader.Read( curvePackage, 4, full ) );
        ASSERT_TRUE( 2 == full.tracks.size() && 1 == full.curves.size() && "Smile" == full.curves[ 0 ].name );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
