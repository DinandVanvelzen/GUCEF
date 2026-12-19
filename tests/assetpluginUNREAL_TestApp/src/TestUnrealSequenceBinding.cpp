/*
 *  assetpluginUNREAL_TestApp: Tests of the level sequence binder (placeholder of the sub work package WS22i)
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

#include "AssetConverterLib.h"
#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#include "assetpluginUNREAL_CUnrealLevelSequenceBinder.h"
#include "assetpluginUNREAL_CUnrealLevelSequenceConverter.h"
#include "assetpluginUNREAL_CUnrealCameraConverter.h"
#include "assetpluginUNREAL_CUnrealObjectProperties.h"

#include "TestUnrealSequenceBinding.h"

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The node at a path of child names below the node, made when it is absent */
static CORE::CDataNode*
At( CORE::CDataNode& root, const CORE::CString& path )
{
    CORE::CDataNode* node = &root;
    const CORE::CString::StringVector parts = path.ParseElements( '/', false );
    for ( size_t i=0; i<parts.size(); ++i )
        node = node->FindOrAddChild( parts[ i ] );
    return node;
}

static void
SetValue( CORE::CDataNode& root, const CORE::CString& path, const CORE::CVariant& value )
{
    At( root, path )->SetValue( value );
}

static UInt32
CountItems( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
{
    UInt32 count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 )
                ++count;
    return count;
}

static bool
Near( Float64 a, Float64 b, Float64 tolerance = 1e-3 )
{
    return a - b <= tolerance && b - a <= tolerance;
}

static CUnrealMovieScene::SBinding
Possessable( const char* guid, const char* name, const char* reference, const char* parentGuid = "" )
{
    CUnrealMovieScene::SBinding binding;
    binding.guid = guid;
    binding.name = name;
    binding.kind = CUnrealMovieScene::BINDING_POSSESSABLE;
    binding.parentGuid = parentGuid;
    if ( 0 != reference[ 0 ] )
    {
        binding.possessedPath = reference;
        binding.references.push_back( reference );
    }
    return binding;
}

/** A transform section with a linear translation X channel: 0 at tick 0 and 100 at tick 24000 */
static CUnrealMovieScene::STrack
TranslationTrack( void )
{
    CUnrealMovieScene::STrack track;
    track.className = "MovieScene3DTransformTrack";
    CUnrealMovieScene::SSection section;
    section.rangeStart = 0;
    section.rangeEnd = 24000;
    section.rangeStartOpen = section.rangeEndOpen = false;
    CUnrealMovieSceneChannel channel;
    CUnrealMovieSceneChannel::SKey key;
    key.interpMode = 0;
    channel.tickNumerator = 24000;
    channel.tickDenominator = 1;
    key.value = 0.0;
    channel.times.push_back( 0 );
    channel.values.push_back( key );
    key.value = 100.0;
    channel.times.push_back( 24000 );
    channel.values.push_back( key );
    section.channels[ "Translation.0" ] = channel;
    track.sections.push_back( section );
    return track;
}

static CUnrealMovieScene::STrack
FocalLengthTrack( void )
{
    CUnrealMovieScene::STrack track;
    track.className = "MovieSceneFloatTrack";
    track.propertyName = "CurrentFocalLength";
    CUnrealMovieScene::SSection section;
    section.rangeStart = 0;
    section.rangeEnd = 24000;
    section.rangeStartOpen = section.rangeEndOpen = false;
    CUnrealMovieSceneChannel channel;
    channel.tickNumerator = 24000;
    channel.tickDenominator = 1;
    channel.defaultValue = 35.0;
    channel.hasDefaultValue = true;
    section.channels[ "CurrentFocalLength" ] = channel;
    track.sections.push_back( section );
    return track;
}

/** The scene of a level: a level node, the actor "Cam_1" below it with a component node "CameraComponent" that holds a camera */
static void
BuildLevelScene( CAssetScene& scene, CUnrealLevelSequenceBinder& binder, UInt32& actorNode, UInt32& componentNode, UInt32& sequenceActor )
{
    const UInt32 level = scene.AddNode( "Main" );
    actorNode = scene.AddNode( "Cam_1", (Int32) level );
    componentNode = scene.AddNode( "CameraComponent", (Int32) actorNode );
    sequenceActor = scene.AddNode( "SequenceActor", (Int32) level );
    CORE::CDataNode props( "properties" );
    SetValue( props, "CurrentFocalLength", CORE::CVariant( 35.0 ) );
    SetValue( props, "Filmback/SensorWidth", CORE::CVariant( 36.0 ) );
    SetValue( props, "Filmback/SensorHeight", CORE::CVariant( 20.25 ) );
    CUnrealCameraConverter::AddCamera( CUnrealObjectProperties( props ), "CineCameraComponent", true, 522, componentNode, scene );
    binder.SetScene( &scene );
    binder.AddWorld( "/Game/Maps/Main" );
    binder.AddActor( "/Game/Maps/Main", "Cam_1", actorNode );
    binder.AddComponent( actorNode, "CameraComponent", componentNode );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealSequenceBindingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.SequenceBinding" );

    GUCEF_TESTFW_TESTCASE( "SequenceBinding: the binder resolves object paths, components and overrides" )
    try
    {
        CAssetScene scene;
        const UInt32 level = scene.AddNode( "Main" );
        const UInt32 actor = scene.AddNode( "Cam_1", (Int32) level );
        const UInt32 variable = scene.AddNode( "Boom_GEN_VARIABLE", (Int32) actor );
        const UInt32 second = scene.AddNode( "Cam_1", (Int32) level );
        const UInt32 other = scene.AddNode( "Rig", (Int32) level );
        CUnrealLevelSequenceBinder binder;
        binder.SetScene( &scene );
        binder.AddWorld( "/Game/Maps/Main" );
        binder.AddActor( "/Game/Maps/Main", "Cam_1", actor );
        binder.AddActor( "/Game/Maps/Main", "Cam_1", second );
        binder.AddActor( "/Game/Maps/Sub", "Rig", other );
        binder.AddComponent( actor, "CameraComponent", 77 );
        CIUnrealSequenceBinder& iface = binder;

        GUCEF::vector< UInt32 > nodes;
        ASSERT_TRUE( iface.BindActor( "/Game/Maps/Main.Main:PersistentLevel.Cam_1", nodes ) );
        ASSERT_TRUE( 2 == nodes.size() && actor == nodes[ 0 ] && second == nodes[ 1 ] );
        nodes.clear();
        ASSERT_TRUE( iface.BindActor( "/Game/Maps/UEDPIE_0_Main.UEDPIE_0_Main:PersistentLevel.Cam_1", nodes ) );
        ASSERT_TRUE( 2 == nodes.size() );
        nodes.clear();
        ASSERT_TRUE( iface.BindActor( "PersistentLevel.Cam_1", nodes ) && 2 == nodes.size() );
        nodes.clear();
        ASSERT_TRUE( iface.BindActor( "/Game/Maps/Sub.Sub:PersistentLevel.Rig", nodes ) && 1 == nodes.size() && other == nodes[ 0 ] );
        nodes.clear();
        ASSERT_FALSE( iface.BindActor( "/Game/Maps/Missing.Missing:PersistentLevel.Cam_1", nodes ) );
        ASSERT_FALSE( iface.BindActor( "/Game/Maps/Main.Main:PersistentLevel.Nobody", nodes ) );
        ASSERT_TRUE( nodes.empty() );

        UInt32 node = 0;
        ASSERT_TRUE( iface.BindComponent( actor, "CameraComponent", node ) && 77 == node );
        ASSERT_TRUE( iface.BindComponent( actor, "Boom", node ) && variable == node );
        ASSERT_FALSE( iface.BindComponent( actor, "Nothing", node ) );

        // the overrides of a LevelSequenceActor: replace the default target by the Rig
        CUnrealPackage package;
        CORE::CDataNode overrides( "properties" );
        SetValue( overrides, "BindingOverrides/BindingData/0/ObjectBindingId/Guid", CORE::CVariant( CORE::CString( "G1" ) ) );
        SetValue( overrides, "BindingOverrides/BindingData/0/Object", CORE::CVariant( CORE::CString( "PersistentLevel.Rig" ) ) );
        SetValue( overrides, "BindingOverrides/BindingData/0/bOverridesDefault", CORE::CVariant( true ) );
        ASSERT_TRUE( 1 == binder.ReadBindingOverrides( overrides, package ) );
        bool replaces = false;
        ASSERT_TRUE( iface.BindOverride( "G1", nodes, replaces ) && replaces && 1 == nodes.size() && other == nodes[ 0 ] );
        ASSERT_FALSE( iface.BindOverride( "G2", nodes, replaces ) );

        // the playback settings
        CAssetSequence sequence;
        CORE::CDataNode actorProperties( "properties" );
        ASSERT_FALSE( CUnrealLevelSequenceBinder::ReadPlaybackSettings( actorProperties, sequence ) );
        SetValue( actorProperties, "PlaybackSettings/bAutoPlay", CORE::CVariant( true ) );
        SetValue( actorProperties, "PlaybackSettings/LoopCount/Value", CORE::CVariant( (Int32) -1 ) );
        SetValue( actorProperties, "PlaybackSettings/PlayRate", CORE::CVariant( 2.0 ) );
        SetValue( actorProperties, "PlaybackSettings/bPauseAtEnd", CORE::CVariant( true ) );
        ASSERT_TRUE( CUnrealLevelSequenceBinder::ReadPlaybackSettings( actorProperties, sequence ) );
        ASSERT_TRUE( sequence.autoPlay && -1 == sequence.loopCount && Near( sequence.playRate, 2.0 ) && sequence.pauseAtEnd );
        ASSERT_FALSE( sequence.restoreState );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SequenceBinding: a cine camera without film back takes its sensor from the stored field of view, else from the default of the package version" )
    try
    {
        Float64 width = 0.0, height = 0.0;
        CUnrealCameraConverter::GetDefaultFilmback( false, 517, width, height );
        ASSERT_TRUE( Near( width, 36.0 ) && Near( height, 20.25 ) );
        CUnrealCameraConverter::GetDefaultFilmback( false, 518, width, height );
        ASSERT_TRUE( Near( width, 23.76 ) && Near( height, 13.365 ) );
        CUnrealCameraConverter::GetDefaultFilmback( true, 522, width, height );
        ASSERT_TRUE( Near( width, 23.76 ) && Near( height, 13.365 ) );
        CUnrealCameraConverter::GetDefaultFilmback( false, 510, width, height );
        ASSERT_TRUE( Near( width, 24.89 ) && Near( height, 18.67 ) );

        // 50 mm and a horizontal field of view of 39.597752 degrees state a sensor of 36 mm wide, whatever the version default says
        CAssetScene scene;
        const UInt32 node = scene.AddNode( "CameraComponent" );
        CORE::CDataNode props( "properties" );
        SetValue( props, "CurrentFocalLength", CORE::CVariant( 50.0 ) );
        SetValue( props, "CurrentHorizontalFOV", CORE::CVariant( 39.597752 ) );
        SetValue( props, "AspectRatio", CORE::CVariant( 1.777778 ) );
        CUnrealCameraConverter::AddCamera( CUnrealObjectProperties( props ), "CineCameraComponent", true, 522, node, scene );
        ASSERT_TRUE( 1 == scene.cameras.size() );
        ASSERT_TRUE( Near( scene.cameras[ 0 ].sensorWidth, 36.0, 0.01 ) && Near( scene.cameras[ 0 ].sensorHeight, 20.25, 0.01 ) );
        // without a stored field of view the default of the version applies
        CAssetScene second;
        const UInt32 other = second.AddNode( "CameraComponent" );
        CORE::CDataNode bare( "properties" );
        CUnrealCameraConverter::AddCamera( CUnrealObjectProperties( bare ), "CineCameraComponent", false, 517, other, second );
        ASSERT_TRUE( Near( second.cameras[ 0 ].sensorWidth, 36.0, 0.01 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SequenceBinding: a possessable camera with its component gets channels, property tracks and a cut" )
    try
    {
        CAssetScene scene;
        CUnrealLevelSequenceBinder binder;
        UInt32 actorNode = 0, componentNode = 0, sequenceActor = 0;
        BuildLevelScene( scene, binder, actorNode, componentNode, sequenceActor );
        const Int32 cameraNode = scene.nodes[ componentNode ].children.empty() ? -1 : (Int32) scene.nodes[ componentNode ].children[ 0 ];
        ASSERT_TRUE( cameraNode >= 0 && scene.nodes[ (size_t) cameraNode ].camera >= 0 );
        ASSERT_TRUE( "CameraComponent.camera" == scene.nodes[ (size_t) cameraNode ].name );
        const CAssetCamera& made = scene.cameras[ (size_t) scene.nodes[ (size_t) cameraNode ].camera ];
        ASSERT_TRUE( Near( made.horizontalFov, 0.95002, 1e-4 ) );    // 2 atan( 36 / 70 )
        ASSERT_TRUE( Near( made.nearClip, 10.0 ) && Near( made.sensorWidth, 36.0 ) );

        CUnrealMovieScene movieScene;
        movieScene.name = "Flight";
        movieScene.playbackStart = 0;
        movieScene.playbackEnd = 24000;
        CUnrealMovieScene::SBinding camera = Possessable( "A", "Cam_1", "/Game/Maps/Main.Main:PersistentLevel.Cam_1" );
        camera.tracks.push_back( TranslationTrack() );
        movieScene.bindings.push_back( camera );
        CUnrealMovieScene::SBinding lens = Possessable( "B", "CameraComponent", "CameraComponent", "A" );
        lens.tracks.push_back( FocalLengthTrack() );
        movieScene.bindings.push_back( lens );
        CUnrealMovieScene::SBinding lost = Possessable( "C", "Gone", "/Game/Maps/Main.Main:PersistentLevel.Gone" );
        lost.tracks.push_back( TranslationTrack() );
        movieScene.bindings.push_back( lost );
        CUnrealMovieScene::SCameraCut cut;
        cut.tick = 0;
        cut.bindingGuid = "A";
        movieScene.cameraCuts.push_back( cut );

        // the focal length changes from 35 to 70 over the second
        CUnrealMovieSceneChannel& focal = movieScene.bindings[ 1 ].tracks[ 0 ].sections[ 0 ].channels[ "CurrentFocalLength" ];
        CUnrealMovieSceneChannel::SKey key;
        key.interpMode = 0;
        focal.hasDefaultValue = false;
        key.value = 35.0;
        focal.times.push_back( 0 );
        focal.values.push_back( key );
        key.value = 70.0;
        focal.times.push_back( 24000 );
        focal.values.push_back( key );

        CUnrealPackage package;
        CUnrealObjectPathResolver resolver;
        CConversionReport report;
        CORE::CDataNode actorProperties( "properties" );
        SetValue( actorProperties, "PlaybackSettings/bAutoPlay", CORE::CVariant( true ) );
        const Int32 index = CUnrealLevelSequenceConverter::AddToLevel( package, "/Game/Cinematics/Flight", movieScene, resolver, binder, sequenceActor, actorProperties, scene, report );
        ASSERT_TRUE( 0 == index && 1 == scene.sequences.size() );
        const CAssetSequence& sequence = scene.sequences[ 0 ];
        ASSERT_TRUE( "Flight" == sequence.name && (Int32) sequenceActor == sequence.node && sequence.autoPlay );
        ASSERT_TRUE( Near( sequence.start, 0.0 ) && Near( sequence.end, 1.0 ) );

        // the transform channels sit on the node of the actor
        ASSERT_TRUE( 0 == sequence.animation && 1 == scene.animations.size() );
        ASSERT_TRUE( "SequenceActor/Flight" == scene.animations[ 0 ].name );
        bool onActor = false;
        for ( size_t c=0; c<scene.animations[ 0 ].channels.size(); ++c )
            onActor = onActor || scene.animations[ 0 ].channels[ c ].targetNode == actorNode;
        ASSERT_TRUE( onActor );

        // focal length and the field of view derived from it with the sensor width of 36
        const CAssetSequence::SPropertyTrack* focalTrack = GUCEF_NULL;
        const CAssetSequence::SPropertyTrack* fovTrack = GUCEF_NULL;
        for ( size_t p=0; p<sequence.properties.size(); ++p )
        {
            if ( "focalLength" == sequence.properties[ p ].property && sequence.properties[ p ].node == cameraNode ) focalTrack = &sequence.properties[ p ];
            if ( "horizontalFov" == sequence.properties[ p ].property && sequence.properties[ p ].node == cameraNode ) fovTrack = &sequence.properties[ p ];
        }
        ASSERT_TRUE( GUCEF_NULL != focalTrack && 2 == focalTrack->keys.size() && Near( focalTrack->keys[ 1 ].value, 70.0 ) );
        ASSERT_TRUE( GUCEF_NULL != fovTrack && 2 == fovTrack->keys.size() );
        ASSERT_TRUE( Near( fovTrack->keys[ 0 ].value, 0.95002, 1e-4 ) );    // 2 atan( 36 / 70 )
        ASSERT_TRUE( Near( fovTrack->keys[ 1 ].value, 0.50338, 1e-4 ) );    // 2 atan( 36 / 140 )

        // the cut shows the camera of the component
        ASSERT_TRUE( 1 == sequence.cameraCuts.size() && cameraNode == sequence.cameraCuts[ 0 ].cameraNode );

        // the actor that the level does not hold is reported and bound to nothing
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "Gone" ) );
        ASSERT_TRUE( 1 == sequence.extras.GetAttributeValue( "unresolvedBindings" ).AsUInt32() );
        ASSERT_TRUE( 2 == sequence.extras.GetAttributeValue( "boundBindings" ).AsUInt32() );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "SequenceBinding: spawn, visibility, events and a sequence that plays itself" )
    try
    {
        CAssetScene scene;
        CUnrealLevelSequenceBinder binder;
        UInt32 actorNode = 0, componentNode = 0, sequenceActor = 0;
        BuildLevelScene( scene, binder, actorNode, componentNode, sequenceActor );

        CUnrealMovieScene movieScene;
        movieScene.name = "Seq";
        movieScene.playbackStart = 0;
        movieScene.playbackEnd = 96000;     // 4 seconds
        CUnrealMovieScene::SBinding prop;
        prop.guid = "P";
        prop.name = "Prop";
        prop.kind = CUnrealMovieScene::BINDING_SPAWNABLE;

        // spawned from 1 s to 3 s
        CUnrealMovieScene::STrack spawn;
        spawn.className = "MovieSceneSpawnTrack";
        CUnrealMovieScene::SSection section;
        section.rangeStart = 24000;
        section.rangeEnd = 72000;
        section.rangeStartOpen = section.rangeEndOpen = false;
        section.boolDefault = true;
        section.hasBoolDefault = true;
        spawn.sections.push_back( section );
        prop.tracks.push_back( spawn );

        // hidden at 2 s
        CUnrealMovieScene::STrack visibility;
        visibility.className = "MovieSceneVisibilityTrack";
        CUnrealMovieScene::SSection visible;
        visible.rangeStart = 0;
        visible.rangeEnd = 96000;
        visible.rangeStartOpen = visible.rangeEndOpen = false;
        visible.boolTimes.push_back( 48000 );
        visible.boolValues.push_back( 1 );      // hidden = true
        visibility.sections.push_back( visible );
        prop.tracks.push_back( visibility );
        movieScene.bindings.push_back( prop );

        // two events and a repeater on a track that belongs to no binding
        CUnrealMovieScene::STrack events;
        events.className = "MovieSceneEventTrack";
        events.fireEventsForwards = true;
        CUnrealMovieScene::SSection eventSection;
        eventSection.rangeStart = 0;
        eventSection.rangeEnd = 96000;
        eventSection.rangeStartOpen = eventSection.rangeEndOpen = false;
        CUnrealMovieScene::SSection::SEventKey eventKey;
        eventKey.tick = 12000;
        eventKey.name = "Boom";
        eventSection.eventKeys.push_back( eventKey );
        eventKey.tick = 36000;
        eventKey.name = "Crash";
        eventSection.eventKeys.push_back( eventKey );
        events.sections.push_back( eventSection );
        CUnrealMovieScene::SSection repeater;
        repeater.rangeStart = 48000;
        repeater.rangeEnd = 60000;
        repeater.rangeStartOpen = repeater.rangeEndOpen = false;
        repeater.eventRepeater = true;
        repeater.eventName = "Tick";
        events.sections.push_back( repeater );
        movieScene.masterTracks.push_back( events );

        // a shot that plays this sequence again
        CUnrealMovieScene::STrack shots;
        shots.className = "MovieSceneCinematicShotTrack";
        CUnrealMovieScene::SSection shot;
        shot.rangeStart = 0;
        shot.rangeEnd = 24000;
        shot.rangeStartOpen = shot.rangeEndOpen = false;
        shot.assetPath = "/Game/Cinematics/Seq.Seq";
        shots.sections.push_back( shot );
        movieScene.masterTracks.push_back( shots );
        movieScene.masterTrackCount = 2;

        CUnrealPackage package;
        CUnrealObjectPathResolver resolver;
        CConversionReport report;
        CORE::CDataNode actorProperties( "properties" );
        const Int32 index = CUnrealLevelSequenceConverter::AddToLevel( package, "/Game/Cinematics/Seq", movieScene, resolver, binder, sequenceActor, actorProperties, scene, report );
        ASSERT_TRUE( 0 == index && 1 == scene.sequences.size() );
        const CAssetSequence& sequence = scene.sequences[ 0 ];

        // the spawnable is a node below the sequence actor
        Int32 propNode = -1;
        for ( size_t n=0; n<scene.nodes.size(); ++n )
            if ( "Prop" == scene.nodes[ n ].name && scene.nodes[ n ].parent == (Int32) sequenceActor )
                propNode = (Int32) n;
        ASSERT_TRUE( propNode >= 0 );

        const CAssetSequence::SPropertyTrack* spawned = GUCEF_NULL;
        const CAssetSequence::SPropertyTrack* shown = GUCEF_NULL;
        for ( size_t p=0; p<sequence.properties.size(); ++p )
        {
            if ( "spawned" == sequence.properties[ p ].property ) spawned = &sequence.properties[ p ];
            if ( "visible" == sequence.properties[ p ].property ) shown = &sequence.properties[ p ];
        }
        ASSERT_TRUE( GUCEF_NULL != spawned && propNode == spawned->node && 3 == spawned->keys.size() );
        ASSERT_TRUE( Near( spawned->keys[ 0 ].time, 0.0 ) && Near( spawned->keys[ 0 ].value, 0.0 ) );
        ASSERT_TRUE( Near( spawned->keys[ 1 ].time, 1.0 ) && Near( spawned->keys[ 1 ].value, 1.0 ) );
        ASSERT_TRUE( Near( spawned->keys[ 2 ].time, 3.0 ) && Near( spawned->keys[ 2 ].value, 0.0 ) );
        ASSERT_TRUE( 0 == spawned->keys[ 0 ].interpolation );
        ASSERT_TRUE( GUCEF_NULL != shown && 1 == shown->keys.size() && Near( shown->keys[ 0 ].time, 2.0 ) && Near( shown->keys[ 0 ].value, 0.0 ) );

        // the events
        ASSERT_TRUE( 3 == sequence.events.size() );
        ASSERT_TRUE( "Boom" == sequence.events[ 0 ].name && Near( sequence.events[ 0 ].time, 0.5 ) && sequence.events[ 0 ].forwards );
        ASSERT_TRUE( "Crash" == sequence.events[ 1 ].name && Near( sequence.events[ 1 ].time, 1.5 ) );
        ASSERT_TRUE( "Tick" == sequence.events[ 2 ].name && Near( sequence.events[ 2 ].time, 2.0 ) && Near( sequence.events[ 2 ].endTime, 2.5 ) );

        // the shot names the sequence itself: the cycle is cut and reported once
        ASSERT_TRUE( 1 == sequence.subSequences.size() && -1 == sequence.subSequences[ 0 ].sequence );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "plays itself" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
