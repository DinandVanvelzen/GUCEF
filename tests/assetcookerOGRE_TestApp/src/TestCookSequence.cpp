/*
 *  assetcookerOGRE_TestApp: Tests of the cook of cameras and level sequences into <camera> elements and .gupseq files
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

#include <stdlib.h>

#include "AssetConverterLib.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CCanonicalJson.h"
#include "assetcookerOGRECOMMON_CSequenceCook.h"
#include "assetcookerOGRE_CDotSceneWriter.h"
#include "gucefSFX_CLevelSequenceDefinition.h"

#include "TestCookerSupport.h"
#include "TestCookSequence.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER::OGRE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef SFX::CLevelSequenceDefinition TDefinition;

const CORE::CString LevelFolder = "pack/Fx/Level/";

/** The number after the marker in the text (up to the next quote) */
bool
NumberAfter( const CORE::CString& text, const CORE::CString& marker, Float32& value )
{
    const Int32 at = text.HasSubstr( marker );
    if ( at < 0 )
        return false;
    const CORE::CString rest = text.SubstrFromRange( (UInt32) at + marker.Length(), text.Length() );
    value = (Float32) strtod( rest.C_String(), GUCEF_NULL );
    return true;
}

/*-------------------------------------------------------------------------*/

void
AddKey( CAssetSequence::TKeyVector& keys, Float32 time, Float32 value, Float32 inTangent, Float32 outTangent, UInt8 interpolation )
{
    CAssetSequence::SKey key;
    key.time = time;
    key.value = value;
    key.inTangent = inTangent;
    key.outTangent = outTangent;
    key.interpolation = interpolation;
    keys.push_back( key );
}

/*-------------------------------------------------------------------------*/

/**
 *  A level with the camera node "Cam" (a 90 degree horizontal field of view, near clip 0.1, no far clip), the nodes "Prop" and
 *  "Actor" and the template node "Hidden" (below a root that stays out of the scene file). 'withSequences' adds the animation "SeqAnim"
 *  of the sequence "Intro" next to the animation "Idle" that no sequence uses, and the sequences "Intro" and "Inner".
 */
void
BuildSequenceScene( CAssetScene& scene, bool withSequences )
{
    const UInt32 root = scene.AddNode( "Level" );
    const UInt32 cam = scene.AddNode( "Cam", (Int32) root );
    const UInt32 prop = scene.AddNode( "Prop", (Int32) root );
    const UInt32 actor = scene.AddNode( "Actor", (Int32) root );
    const UInt32 templates = scene.AddNode( "Templates" );
    const UInt32 hidden = scene.AddNode( "Hidden", (Int32) templates );
    scene.nodes[ templates ].extras.SetAttribute( "gucefTemplates", true );

    CAssetCamera camera;
    camera.name = "MainCam";
    camera.horizontalFov = 1.5707964f;
    camera.nearClip = 0.1f;
    camera.farClip = 0.0f;
    camera.focalLength = 35.0f;
    camera.aperture = 2.8f;
    scene.cameras.push_back( camera );
    scene.nodes[ cam ].camera = 0;

    if ( !withSequences )
        return;

    CAssetAnimation seqAnim;
    seqAnim.name = "SeqAnim";
    CAssetAnimationChannel move;
    move.targetNode = prop;
    move.path = ANIMATIONPATH_TRANSLATION;
    move.times.push_back( 0.0f ); move.times.push_back( 2.0f );
    move.values.push_back( 0.0f ); move.values.push_back( 0.0f ); move.values.push_back( 0.0f );
    move.values.push_back( 0.0f ); move.values.push_back( 4.0f ); move.values.push_back( 0.0f );
    seqAnim.channels.push_back( move );
    scene.animations.push_back( seqAnim );
    CAssetAnimation idle;
    idle.name = "Idle";
    CAssetAnimationChannel bob;
    bob.targetNode = prop;
    bob.path = ANIMATIONPATH_TRANSLATION;
    bob.times.push_back( 0.0f ); bob.times.push_back( 1.0f );
    bob.values.push_back( 0.0f ); bob.values.push_back( 0.0f ); bob.values.push_back( 0.0f );
    bob.values.push_back( 0.0f ); bob.values.push_back( 1.0f ); bob.values.push_back( 0.0f );
    idle.channels.push_back( bob );
    scene.animations.push_back( idle );

    CAssetSequence intro;
    intro.name = "Intro";
    intro.node = (Int32) actor;
    intro.animation = 0;
    intro.start = 0.0f;
    intro.end = 4.0f;
    intro.frameRate = 30.0f;
    intro.autoPlay = true;
    intro.loopCount = 2;
    intro.playRate = 1.5f;
    intro.startTime = 0.5f;
    intro.randomStartTime = false;
    intro.restoreState = true;
    intro.disableCameraCuts = false;
    intro.pauseAtEnd = true;
    CAssetSequence::SCameraCut firstCut;
    firstCut.time = 0.0f;
    firstCut.cameraNode = (Int32) cam;
    intro.cameraCuts.push_back( firstCut );
    CAssetSequence::SCameraCut secondCut;
    secondCut.time = 2.0f;
    secondCut.cameraNode = (Int32) cam;
    intro.cameraCuts.push_back( secondCut );
    CAssetSequence::SPropertyTrack fov;
    fov.node = (Int32) cam;
    fov.property = "horizontalFov";
    AddKey( fov.keys, 0.0f, 1.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_LINEAR );
    AddKey( fov.keys, 2.0f, 1.5f, 0.25f, -0.25f, CAssetSequence::INTERPOLATION_CUBIC );
    intro.properties.push_back( fov );
    CAssetSequence::SPropertyTrack visible;
    visible.node = (Int32) prop;
    visible.property = "visible";
    AddKey( visible.keys, 0.0f, 0.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_STEP );
    AddKey( visible.keys, 1.0f, 1.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_STEP );
    intro.properties.push_back( visible );
    CAssetSequence::SPropertyTrack lost;
    lost.node = (Int32) hidden;
    lost.property = "visible";
    AddKey( lost.keys, 0.0f, 1.0f, 0.0f, 0.0f, CAssetSequence::INTERPOLATION_STEP );
    intro.properties.push_back( lost );
    CAssetSequence::SEvent event;
    event.time = 1.0f;
    event.endTime = 1.5f;
    event.name = "Boom";
    event.node = (Int32) prop;
    event.forwards = true;
    event.backwards = false;
    event.payload.SetAttribute( "strength", (Int32) 3 );
    intro.events.push_back( event );
    CAssetSequence::SAudio audio;
    audio.start = 0.5f;
    audio.end = 1.5f;
    audio.audioEffect = -1;
    intro.audio.push_back( audio );
    CAssetSequence::SClip clip;
    clip.start = 0.0f;
    clip.end = 2.0f;
    clip.offset = 0.25f;
    clip.playRate = 1.0f;
    clip.reverse = true;
    clip.node = (Int32) prop;
    clip.clip = "Walk";
    intro.clips.push_back( clip );
    CAssetSequence::SSubSequence sub;
    sub.start = 2.0f;
    sub.end = 3.0f;
    sub.offset = 0.5f;
    sub.timeScale = 2.0f;
    sub.sequence = 1;
    intro.subSequences.push_back( sub );
    scene.sequences.push_back( intro );

    CAssetSequence inner;
    inner.name = "Inner";
    inner.start = 0.0f;
    inner.end = 1.0f;
    scene.sequences.push_back( inner );
}

/*-------------------------------------------------------------------------*/

bool
CookSequenceScene( const CORE::CString& caseFolder, bool withSequences, CConversionReport& report, const CORE::CString& codec = CORE::CString::Empty )
{
    MakeWorkFolder( caseFolder );
    CAssetScene scene;
    BuildSequenceScene( scene, withSequences );
    CCookSettings settings;
    if ( !codec.IsNULLOrEmpty() )
        settings.settings.SetAttribute( "dataCodec", codec );
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, caseFolder, "Fx/Level.tscn", asset ) )
        return false;
    settings.assets.push_back( asset );
    return CookIntermediate( caseFolder, settings, report );
}

/*-------------------------------------------------------------------------*/

bool
Same( Float32 a, Float32 b )
{
    return Near( a, b, 1.0e-6f );
}

/*-------------------------------------------------------------------------*/

bool
SameKeys( const TDefinition::TKeyVector& keys, const CAssetSequence::TKeyVector& expected )
{
    if ( keys.size() != expected.size() )
        return false;
    for ( size_t k=0; k<keys.size(); ++k )
        if ( !Same( keys[ k ].time, expected[ k ].time ) || !Same( keys[ k ].value, expected[ k ].value ) || !Same( keys[ k ].inTangent, expected[ k ].inTangent ) ||
             !Same( keys[ k ].outTangent, expected[ k ].outTangent ) || keys[ k ].interpolation != expected[ k ].interpolation )
            return false;
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookSequenceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.Sequence" );

    GUCEF_TESTFW_TESTCASE( "Sequence: the sequence cook of a scene without sequences writes no file and succeeds" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSETCOOKER::OGRECOMMON::COutputNames names( "res", CORE::CString::Empty, "Content/Test.uasset", GUCEF_NULL );
        ASSETCOOKER::OGRECOMMON::CSequenceCook cook( scene, names, "res", report, "ogre" );
        ASSERT_TRUE( cook.GetFiles().empty() );
        CDotSceneWriter writer( scene, report );
        ASSERT_TRUE( cook.Cook( "Test", writer, GUCEF_NULL, GUCEF_NULL ) );
        ASSERT_TRUE( cook.GetFiles().empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sequence: a camera of 90 degrees horizontal is a <camera> with the vertical field of view for 16:9, the clipping distances and the horizontal field of view in the user data" )
    try
    {
        CConversionReport report;
        ASSERT_TRUE( CookSequenceScene( "seqcamera", false, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString folder = GetProfileDir( "seqcamera" ) + "/" + LevelFolder;
        const CORE::CString text = ReadVfsText( folder + "Level.scene" );
        ASSERT_TRUE( text.HasSubstr( "<camera name=\"Cam\" projectionType=\"perspective\" aspectRatio=\"1.777778\" fov=\"" ) >= 0 );
        Float32 fov = 0.0f;
        ASSERT_TRUE( NumberAfter( text, "fov=\"", fov ) && Near( fov, 1.02478f, 1.0e-4f ) );
        ASSERT_TRUE( text.HasSubstr( "<clipping near=\"" + CCanonicalJson::FormatFloat32( 0.1f ) + "\" far=\"" + CCanonicalJson::FormatFloat32( 100000.0f ) + "\" />" ) >= 0 );
        Float32 horizontal = 0.0f;
        ASSERT_TRUE( NumberAfter( text, "name=\"horizontalFov\" data=\"", horizontal ) && Near( horizontal, 1.5707964f, 1.0e-6f ) );
        ASSERT_TRUE( text.HasSubstr( "name=\"constrainAspectRatio\" data=\"false\"" ) >= 0 && text.HasSubstr( "name=\"focalLength\" data=\"35\"" ) >= 0 && text.HasSubstr( "name=\"aperture\" data=\"2.8\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "name=\"cameraName\" data=\"MainCam\"" ) >= 0 );

        // no sequences: no file, no scene property, the animations of the scene are not prefixed
        ASSERT_FALSE( VfsFileExists( folder + "Level.Intro.gupseq.json" ) );
        ASSERT_FALSE( text.HasSubstr( "name=\"sequences\"" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sequence: two sequences are .gupseq.json files that SFX::CLevelSequenceDefinition loads with equal values, the transform channels are animations named with the stem" )
    try
    {
        CConversionReport report;
        ASSERT_TRUE( CookSequenceScene( "seqcook", true, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString folder = GetProfileDir( "seqcook" ) + "/" + LevelFolder;
        const CORE::CString introFile = folder + "Level.Intro.gupseq.json";
        const CORE::CString innerFile = folder + "Level.Inner.gupseq.json";
        ASSERT_TRUE( VfsFileExists( introFile ) && ReportHasFile( report, introFile ) && VfsFileExists( innerFile ) );

        CAssetScene expectedScene;
        BuildSequenceScene( expectedScene, true );
        const CAssetSequence& expected = expectedScene.sequences[ 0 ];
        TDefinition intro;
        CORE::CString problem;
        ASSERT_TRUE( TDefinition::Load( introFile, intro, problem ) );
        ASSERT_TRUE( "Intro" == intro.name && Same( intro.start, 0.0f ) && Same( intro.end, 4.0f ) && Same( intro.frameRate, 30.0f ) );
        ASSERT_TRUE( intro.autoPlay && 2 == intro.loopCount && Same( intro.playRate, 1.5f ) && Same( intro.startTime, 0.5f ) );
        ASSERT_TRUE( !intro.randomStartTime && intro.restoreState && !intro.disableCameraCuts && intro.pauseAtEnd );

        // the transform channels: the animation state of the node the animation moves, with the stem in front
        ASSERT_TRUE( 1 == intro.animations.size() && "Level/SeqAnim/Prop" == intro.animations[ 0 ] );
        const CORE::CString text = ReadVfsText( folder + "Level.scene" );
        ASSERT_TRUE( text.HasSubstr( "<animation name=\"Level/SeqAnim/Prop\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "<animation name=\"Idle/Prop\"" ) >= 0 );

        // two cuts to the camera node by the name the scene file gives it
        ASSERT_TRUE( 2 == intro.cameraCuts.size() );
        if ( 2 == intro.cameraCuts.size() )
        {
            ASSERT_TRUE( Same( intro.cameraCuts[ 0 ].time, 0.0f ) && Same( intro.cameraCuts[ 1 ].time, 2.0f ) );
            ASSERT_TRUE( "Cam" == intro.cameraCuts[ 0 ].camera && "Cam" == intro.cameraCuts[ 1 ].camera );
        }
        ASSERT_TRUE( text.HasSubstr( "<camera name=\"Cam\"" ) >= 0 );

        // the property tracks as they are, the one of the node outside of the scene file is left out
        ASSERT_TRUE( 2 == intro.properties.size() );
        if ( 2 == intro.properties.size() )
        {
            ASSERT_TRUE( "Cam" == intro.properties[ 0 ].node && "horizontalFov" == intro.properties[ 0 ].property && SameKeys( intro.properties[ 0 ].keys, expected.properties[ 0 ].keys ) );
            ASSERT_TRUE( "Prop" == intro.properties[ 1 ].node && "visible" == intro.properties[ 1 ].property && SameKeys( intro.properties[ 1 ].keys, expected.properties[ 1 ].keys ) );
        }
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "the property track visible names a node that is not in the scene file" ) );

        // the event with its payload and node
        ASSERT_TRUE( 1 == intro.events.size() );
        if ( 1 == intro.events.size() )
        {
            ASSERT_TRUE( "Boom" == intro.events[ 0 ].name && "Prop" == intro.events[ 0 ].node && Same( intro.events[ 0 ].time, 1.0f ) && Same( intro.events[ 0 ].endTime, 1.5f ) );
            ASSERT_TRUE( intro.events[ 0 ].forwards && !intro.events[ 0 ].backwards && 3 == intro.events[ 0 ].payload.GetAttributeValue( "strength" ).AsInt32( 0 ) );
        }

        // the audio section without a cooked effect is left out; the clip and the sub sequence by file
        ASSERT_TRUE( intro.audio.empty() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "has no cooked audio effect" ) );
        ASSERT_TRUE( 1 == intro.clips.size() );
        if ( 1 == intro.clips.size() )
            ASSERT_TRUE( "Prop" == intro.clips[ 0 ].node && "Walk" == intro.clips[ 0 ].clip && intro.clips[ 0 ].reverse && Same( intro.clips[ 0 ].offset, 0.25f ) && Same( intro.clips[ 0 ].end, 2.0f ) );
        ASSERT_TRUE( 1 == intro.subSequences.size() );
        if ( 1 == intro.subSequences.size() )
        {
            ASSERT_TRUE( ( "pack/Fx/Level/Level.Inner.gupseq.json" ) == intro.subSequences[ 0 ].file );
            ASSERT_TRUE( Same( intro.subSequences[ 0 ].start, 2.0f ) && Same( intro.subSequences[ 0 ].offset, 0.5f ) && Same( intro.subSequences[ 0 ].timeScale, 2.0f ) );
        }

        TDefinition inner;
        ASSERT_TRUE( TDefinition::Load( innerFile, inner, problem ) );
        ASSERT_TRUE( "Inner" == inner.name && Same( inner.end, 1.0f ) && inner.IsEmpty() );

        // the scene names the files, the node of the actor names its sequence
        ASSERT_TRUE( text.HasSubstr( "name=\"sequences\" data=\"pack/Fx/Level/Level.Intro.gupseq.json;pack/Fx/Level/Level.Inner.gupseq.json\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "name=\"sequence\" data=\"pack/Fx/Level/Level.Intro.gupseq.json\"" ) >= 0 );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "2 sequence file(s)" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Sequence: the codec is the last extension: a binary data node codec gives .gupseq.dnc files that read back, a codec that is not registered is an error" )
    try
    {
        CConversionReport report;
        ASSERT_TRUE( CookSequenceScene( "seqdnc", true, report, "dnc" ) );
        const CORE::CString folder = GetProfileDir( "seqdnc" ) + "/" + LevelFolder;
        ASSERT_FALSE( VfsFileExists( folder + "Level.Intro.gupseq.json" ) );
        TDefinition intro;
        CORE::CString problem;
        ASSERT_TRUE( VfsFileExists( folder + "Level.Intro.gupseq.dnc" ) && TDefinition::Load( folder + "Level.Intro.gupseq.dnc", intro, problem ) );
        ASSERT_TRUE( "Intro" == intro.name && 2 == intro.cameraCuts.size() && 2 == intro.properties.size() && 1 == intro.events.size() );
        ASSERT_TRUE( 1 == intro.subSequences.size() && "pack/Fx/Level/Level.Inner.gupseq.dnc" == intro.subSequences[ 0 ].file );
        ASSERT_TRUE( ReadVfsText( folder + "Level.scene" ).HasSubstr( "Level.Intro.gupseq.dnc;pack/Fx/Level/Level.Inner.gupseq.dnc" ) >= 0 );

        CConversionReport refused;
        CookSequenceScene( "seqnocodec", true, refused, "nosuchcodec" );
        ASSERT_TRUE( refused.HasFailures() );
        ASSERT_TRUE( ReportHas( refused, REPORTITEM_ERROR, "\"nosuchcodec\" of the setting dataCodec is not registered" ) );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "seqnocodec" ) + "/" + LevelFolder + "Level.Intro.gupseq.nosuchcodec" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
