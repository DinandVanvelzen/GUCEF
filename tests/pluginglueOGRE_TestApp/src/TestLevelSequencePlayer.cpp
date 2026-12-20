/*
 *  pluginglueOGRE_TestApp: Tests of the level sequence definition and player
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

#include "OgreAnimation.h"
#include "OgreAnimationState.h"
#include "OgreAnimationTrack.h"
#include "OgreCamera.h"
#include "OgreException.h"
#include "OgreKeyFrame.h"
#include "OgreLight.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"

#include "gucefCORE.h"
#include "gucefVFS.h"
#include "gucefMATH_CTMathConstants.h"
#include "pluginglueOGRE_COgreRootSetup.h"
#include "gucefSFX_CLevelSequenceDefinition.h"
#include "pluginglueOGRE_CLevelSequencePlayer.h"
#include "pluginglueOGRE_CMaterialParameterCollectionRegistry.h"
#include "pluginglueOGRE_COgreGlobal.h"
#include "pluginglueOGRE_CLevelSequenceCameraCutEventData.h"
#include "pluginglueOGRE_CLevelSequenceEventData.h"
#include "pluginglueOGRE_CLevelSequenceAudioEventData.h"
#include "pluginglueOGRE_CLevelSequenceClipEventData.h"
#include "pluginglueOGRE_CLevelSequenceFadeEventData.h"
#include "TestSupport.h"

#include "TestLevelSequencePlayer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef SFX::CLevelSequenceDefinition  TDefinition;
typedef PLUGINGLUE::OGRE::CLevelSequencePlayer      TPlayer;

const char* const MoverAnimation = "level/Flight/Mover";

/*-------------------------------------------------------------------------*/

bool
Near( Float32 a, Float32 b, Float32 tolerance = 1.0e-5f )
{
    return fabsf( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

TDefinition::SKey
MakeKey( Float32 time, Float32 value, UInt8 interpolation, Float32 inTangent = 0.0f, Float32 outTangent = 0.0f )
{GUCEF_TRACE;

    TDefinition::SKey key;
    key.time = time;
    key.value = value;
    key.interpolation = interpolation;
    key.inTangent = inTangent;
    key.outTangent = outTangent;
    return key;
}

/*-------------------------------------------------------------------------*/

TDefinition::SPropertyTrack
MakeTrack( const char* node, const char* property )
{GUCEF_TRACE;

    TDefinition::SPropertyTrack track;
    track.node = node;
    track.property = property;
    return track;
}

/*-------------------------------------------------------------------------*/

TDefinition::SEvent
MakeEvent( Float32 time, const char* name )
{GUCEF_TRACE;

    TDefinition::SEvent event;
    event.time = time;
    event.endTime = time;
    event.name = name;
    return event;
}

/*-------------------------------------------------------------------------*/

/** A flight of 2 seconds: cuts from CamA to CamB at 1 s, events at 0.25 and 0.75 s, the camera field of view, a visibility step track, a light, audio, a clip and a fade */
TDefinition
MakeFlight( void )
{GUCEF_TRACE;

    TDefinition d;
    d.name = "Flight";
    d.start = 0.0f;
    d.end = 2.0f;
    d.frameRate = 30.0f;
    d.animations.push_back( MoverAnimation );

    TDefinition::SCameraCut cut;
    cut.time = 0.0f;
    cut.camera = "CamA";
    d.cameraCuts.push_back( cut );
    cut.time = 1.0f;
    cut.camera = "CamB";
    d.cameraCuts.push_back( cut );

    // listed out of order: the player orders events by time
    d.events.push_back( MakeEvent( 0.75f, "second" ) );
    d.events.push_back( MakeEvent( 0.25f, "first" ) );
    d.events.back().node = "Mover";
    d.events.back().payload.SetAttribute( "volume", 0.5f );

    TDefinition::SPropertyTrack fov = MakeTrack( "CamA", "horizontalFov" );
    fov.keys.push_back( MakeKey( 0.0f, MATH::CTMathConstants< Float32 >::HalfPi(), 0 ) );
    d.properties.push_back( fov );
    TDefinition::SPropertyTrack focal = MakeTrack( "CamA", "focalLength" );
    focal.keys.push_back( MakeKey( 0.0f, 35.0f, 1 ) );
    focal.keys.push_back( MakeKey( 2.0f, 70.0f, 1 ) );
    d.properties.push_back( focal );
    TDefinition::SPropertyTrack visible = MakeTrack( "Mover", "visible" );
    visible.keys.push_back( MakeKey( 0.0f, 1.0f, 0 ) );
    visible.keys.push_back( MakeKey( 0.5f, 0.0f, 0 ) );
    visible.keys.push_back( MakeKey( 1.0f, 1.0f, 0 ) );
    d.properties.push_back( visible );
    TDefinition::SPropertyTrack intensity = MakeTrack( "Mover", "lightIntensity" );
    intensity.keys.push_back( MakeKey( 0.0f, 0.0f, 1 ) );
    intensity.keys.push_back( MakeKey( 2.0f, 10.0f, 1 ) );
    d.properties.push_back( intensity );
    TDefinition::SPropertyTrack fade = MakeTrack( "", "fade" );
    fade.keys.push_back( MakeKey( 0.0f, 0.0f, 1 ) );
    fade.keys.push_back( MakeKey( 2.0f, 1.0f, 1 ) );
    d.properties.push_back( fade );

    TDefinition::SAudio audio;
    audio.start = 0.5f;
    audio.end = 1.5f;
    audio.offset = 0.1f;
    audio.node = "Mover";
    audio.effect = "level.boom.gupafx";
    audio.volume.push_back( MakeKey( 0.5f, 1.0f, 1 ) );
    d.audio.push_back( audio );

    TDefinition::SClip clip;
    clip.start = 0.0f;
    clip.end = 1.0f;
    clip.offset = 0.5f;
    clip.playRate = 2.0f;
    clip.node = "Mover";
    clip.clip = "Walk";
    d.clips.push_back( clip );
    return d;
}

/*-------------------------------------------------------------------------*/

/** A definition with every member and track kind set to something other than its default */
TDefinition
MakeFull( void )
{GUCEF_TRACE;

    TDefinition d = MakeFlight();
    d.start = 0.5f;
    d.end = 12.25f;
    d.frameRate = 24.0f;
    d.autoPlay = true;
    d.loopCount = -1;
    d.playRate = 1.5f;
    d.startTime = 0.75f;
    d.randomStartTime = true;
    d.restoreState = true;
    d.disableCameraCuts = true;
    d.pauseAtEnd = true;
    d.properties[ 1 ].keys[ 1 ] = MakeKey( 2.0f, 70.0f, 2, 1.25f, -3.5f );
    TDefinition::SEvent repeater = MakeEvent( 1.0f, "tick" );
    repeater.endTime = 3.0f;
    repeater.forwards = false;
    repeater.backwards = true;
    d.events.push_back( repeater );
    d.audio[ 0 ].pitch.push_back( MakeKey( 1.0f, 0.5f, 2, 0.1f, 0.2f ) );
    d.clips[ 0 ].reverse = true;
    TDefinition::SSubSequence sub;
    sub.start = 1.0f;
    sub.end = 3.0f;
    sub.offset = 0.25f;
    sub.timeScale = 2.0f;
    sub.file = "level.shot.gupseq.json";
    d.subSequences.push_back( sub );
    TDefinition::SMaterialTrack material;
    material.material = "stone";
    material.parameter = "Tint";
    material.component = 2;
    material.keys.push_back( MakeKey( 0.5f, 0.25f, 2, 0.1f, 0.2f ) );
    d.materials.push_back( material );
    material.material.Clear();
    material.collection = "world.gupmpc";
    d.materials.push_back( material );
    return d;
}

/*-------------------------------------------------------------------------*/

bool
SameKeys( const TDefinition::TKeyVector& a, const TDefinition::TKeyVector& b )
{GUCEF_TRACE;

    if ( a.size() != b.size() )
        return false;
    for ( size_t i=0; i<a.size(); ++i )
        if ( !Near( a[ i ].time, b[ i ].time, 1.0e-6f ) || !Near( a[ i ].value, b[ i ].value, 1.0e-6f ) || !Near( a[ i ].inTangent, b[ i ].inTangent, 1.0e-6f ) ||
             !Near( a[ i ].outTangent, b[ i ].outTangent, 1.0e-6f ) || a[ i ].interpolation != b[ i ].interpolation )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
Same( const TDefinition& a, const TDefinition& b )
{GUCEF_TRACE;

    if ( a.name != b.name || !Near( a.start, b.start ) || !Near( a.end, b.end ) || !Near( a.frameRate, b.frameRate ) || a.autoPlay != b.autoPlay ||
         a.loopCount != b.loopCount || !Near( a.playRate, b.playRate ) || !Near( a.startTime, b.startTime ) || a.randomStartTime != b.randomStartTime ||
         a.restoreState != b.restoreState || a.disableCameraCuts != b.disableCameraCuts || a.pauseAtEnd != b.pauseAtEnd || a.animations != b.animations )
        return false;
    if ( a.materials.size() != b.materials.size() )
        return false;
    for ( size_t i=0; i<a.materials.size(); ++i )
        if ( a.materials[ i ].material != b.materials[ i ].material || a.materials[ i ].collection != b.materials[ i ].collection || a.materials[ i ].parameter != b.materials[ i ].parameter ||
             a.materials[ i ].component != b.materials[ i ].component || !SameKeys( a.materials[ i ].keys, b.materials[ i ].keys ) )
            return false;
    if ( a.cameraCuts.size() != b.cameraCuts.size() || a.properties.size() != b.properties.size() || a.events.size() != b.events.size() ||
         a.audio.size() != b.audio.size() || a.clips.size() != b.clips.size() || a.subSequences.size() != b.subSequences.size() )
        return false;
    for ( size_t i=0; i<a.cameraCuts.size(); ++i )
        if ( !Near( a.cameraCuts[ i ].time, b.cameraCuts[ i ].time ) || a.cameraCuts[ i ].camera != b.cameraCuts[ i ].camera )
            return false;
    for ( size_t i=0; i<a.properties.size(); ++i )
        if ( a.properties[ i ].node != b.properties[ i ].node || a.properties[ i ].property != b.properties[ i ].property || !SameKeys( a.properties[ i ].keys, b.properties[ i ].keys ) )
            return false;
    for ( size_t i=0; i<a.events.size(); ++i )
    {
        const TDefinition::SEvent& x = a.events[ i ];
        const TDefinition::SEvent& y = b.events[ i ];
        if ( !Near( x.time, y.time ) || !Near( x.endTime, y.endTime ) || x.name != y.name || x.node != y.node || x.forwards != y.forwards || x.backwards != y.backwards ||
             !Near( x.payload.GetAttributeValueOrChildValueByName( "volume" ).AsFloat32( -1.0f ), y.payload.GetAttributeValueOrChildValueByName( "volume" ).AsFloat32( -1.0f ) ) )
            return false;
    }
    for ( size_t i=0; i<a.audio.size(); ++i )
    {
        const TDefinition::SAudio& x = a.audio[ i ];
        const TDefinition::SAudio& y = b.audio[ i ];
        if ( !Near( x.start, y.start ) || !Near( x.end, y.end ) || !Near( x.offset, y.offset ) || x.node != y.node || x.effect != y.effect ||
             !SameKeys( x.volume, y.volume ) || !SameKeys( x.pitch, y.pitch ) )
            return false;
    }
    for ( size_t i=0; i<a.clips.size(); ++i )
    {
        const TDefinition::SClip& x = a.clips[ i ];
        const TDefinition::SClip& y = b.clips[ i ];
        if ( !Near( x.start, y.start ) || !Near( x.end, y.end ) || !Near( x.offset, y.offset ) || !Near( x.playRate, y.playRate ) || x.reverse != y.reverse ||
             x.node != y.node || x.clip != y.clip )
            return false;
    }
    for ( size_t i=0; i<a.subSequences.size(); ++i )
    {
        const TDefinition::SSubSequence& x = a.subSequences[ i ];
        const TDefinition::SSubSequence& y = b.subSequences[ i ];
        if ( !Near( x.start, y.start ) || !Near( x.end, y.end ) || !Near( x.offset, y.offset ) || !Near( x.timeScale, y.timeScale ) || x.file != y.file )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
LoadJsonCodec( void )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    CORE::CDStoreCodecRegistry& registry = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry();
    if ( registry.TryLookup( "json", codec, false ) && !codec.IsNULL() )
        return true;
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true ) )
        pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "test", true );
    return registry.TryLookup( "json", codec, false ) && !codec.IsNULL();
}

/*-------------------------------------------------------------------------*/

CORE::CString
Millis( Float32 seconds )
{GUCEF_TRACE;

    return CORE::Int32ToString( (Int32) floorf( seconds * 1000.0f + 0.5f ) );
}

/*-------------------------------------------------------------------------*/

/** Writes what the player notifies as lines "<kind>:<name>@<time in milliseconds>" */
class CSequenceRecorder : public CORE::CObserver
{
    public:

    CORE::CString::StringVector lines;
    GUCEF::vector< Ogre::Camera* > cameras;
    Float32 lastFade;
    Float32 lastClipTime;
    Float32 lastAudioOffset;
    CORE::CString lastEventNode;
    Float32 lastEventVolume;

    CSequenceRecorder( void )
        : CORE::CObserver(), lines(), cameras(), lastFade( -1.0f ), lastClipTime( -1.0f ), lastAudioOffset( -1.0f ), lastEventNode(), lastEventVolume( -1.0f )
    {GUCEF_TRACE;
    }

    virtual ~CSequenceRecorder()
    {GUCEF_TRACE;

        UnsubscribeAllFromObserver();
    }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( TPlayer::CameraCutEvent == eventId )
        {
            const PLUGINGLUE::OGRE::CLevelSequenceCameraCutEventData* data = static_cast< const PLUGINGLUE::OGRE::CLevelSequenceCameraCutEventData* >( eventData );
            lines.push_back( "cut:" + data->cameraName + "@" + Millis( data->time ) );
            cameras.push_back( data->camera );
        }
        else if ( TPlayer::SequenceEventEvent == eventId )
        {
            const PLUGINGLUE::OGRE::CLevelSequenceEventData* data = static_cast< const PLUGINGLUE::OGRE::CLevelSequenceEventData* >( eventData );
            lines.push_back( "event:" + data->name + "@" + Millis( data->time ) );
            if ( !data->node.IsNULLOrEmpty() )
            {
                lastEventNode = data->node;
                lastEventVolume = data->payload.GetAttributeValueOrChildValueByName( "volume" ).AsFloat32( -1.0f );
            }
        }
        else if ( TPlayer::AudioStartEvent == eventId || TPlayer::AudioStopEvent == eventId )
        {
            const PLUGINGLUE::OGRE::CLevelSequenceAudioEventData* data = static_cast< const PLUGINGLUE::OGRE::CLevelSequenceAudioEventData* >( eventData );
            lines.push_back( CORE::CString( TPlayer::AudioStartEvent == eventId ? "audioStart:" : "audioStop:" ) + data->effect + "@" + Millis( data->time ) );
            if ( TPlayer::AudioStartEvent == eventId )
                lastAudioOffset = data->offset;
        }
        else if ( TPlayer::ClipEvent == eventId )
        {
            lastClipTime = static_cast< const PLUGINGLUE::OGRE::CLevelSequenceClipEventData* >( eventData )->localTime;
        }
        else if ( TPlayer::FadeEvent == eventId )
        {
            lastFade = static_cast< const PLUGINGLUE::OGRE::CLevelSequenceFadeEventData* >( eventData )->amount;
        }
    }

    /** The lines of a kind ("cut", "event", "audioStart", "audioStop") */
    CORE::CString::StringVector Of( const char* kind ) const
    {GUCEF_TRACE;

        CORE::CString::StringVector found;
        const CORE::CString prefix = CORE::CString( kind ) + ":";
        for ( size_t i=0; i<lines.size(); ++i )
            if ( 0 == lines[ i ].HasSubstr( prefix ) )
                found.push_back( lines[ i ] );
        return found;
    }
};

/*-------------------------------------------------------------------------*/

/** A scene without a render system: two camera nodes, a node "Mover" with a light, the animation of the mover (10 m along x in 2 s) */
class CSequenceScene
{
    public:

    Ogre::SceneManager* sceneManager;
    Ogre::SceneNode* mover;
    Ogre::Camera* cameraA;
    Ogre::Camera* cameraB;
    Ogre::Light* light;

    CSequenceScene( void )
        : sceneManager( GUCEF_NULL ), mover( GUCEF_NULL ), cameraA( GUCEF_NULL ), cameraB( GUCEF_NULL ), light( GUCEF_NULL )
    {GUCEF_TRACE;

        sceneManager = Ogre::Root::getSingleton().createSceneManager();
        cameraA = sceneManager->createCamera( "CamA.camera" );
        cameraA->setFOVy( Ogre::Radian( 0.5f ) );
        sceneManager->getRootSceneNode()->createChildSceneNode( "CamA" )->attachObject( cameraA );
        cameraB = sceneManager->createCamera( "CamB.camera" );
        sceneManager->getRootSceneNode()->createChildSceneNode( "CamB" )->attachObject( cameraB );
        mover = sceneManager->getRootSceneNode()->createChildSceneNode( "Mover", Ogre::Vector3( 1.0f, 0.0f, 0.0f ) );
        mover->setInitialState();
        light = sceneManager->createLight( "Mover.light" );
        light->setPowerScale( 3.0f );
        mover->attachObject( light );

        Ogre::Animation* animation = sceneManager->createAnimation( MoverAnimation, 2.0f );
        animation->setInterpolationMode( Ogre::Animation::IM_LINEAR );
        Ogre::NodeAnimationTrack* track = animation->createNodeTrack( 0, mover );
        track->createNodeKeyFrame( 0.0f )->setTranslate( Ogre::Vector3::ZERO );
        track->createNodeKeyFrame( 2.0f )->setTranslate( Ogre::Vector3( 10.0f, 0.0f, 0.0f ) );
        sceneManager->createAnimationState( MoverAnimation );
    }

    ~CSequenceScene()
    {GUCEF_TRACE;

        Ogre::Root::getSingleton().destroySceneManager( sceneManager );
    }

    Ogre::AnimationState* GetState( void ) const
    {GUCEF_TRACE;

        return sceneManager->getAnimationState( MoverAnimation );
    }

    private:

    CSequenceScene( const CSequenceScene& src );
    CSequenceScene& operator=( const CSequenceScene& src );
};

/*-------------------------------------------------------------------------*/

void
TestDefinition( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "LevelSequencePlayer: the definition has its defaults and round trips every member and track kind through a data node" )
    try
    {
        TDefinition definition;
        ASSERT_TRUE( definition.IsEmpty() );
        ASSERT_TRUE( 1.0f == definition.playRate && 0 == definition.loopCount );
        ASSERT_FALSE( definition.autoPlay || definition.restoreState || definition.pauseAtEnd );

        const TDefinition full = MakeFull();
        ASSERT_FALSE( full.IsEmpty() );
        CORE::CDataNode tree( "gupseq", GUCEF_DATATYPE_OBJECT );
        const CORE::CDataNodeSerializableSettings settings;
        ASSERT_TRUE( full.Serialize( tree, settings ) );
        ASSERT_TRUE( CORE::CString( "gupseq" ) == tree.GetAttributeValueOrChildValueByName( "format" ).AsString() );
        ASSERT_TRUE( 1 == tree.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0 ) );
        TDefinition read;
        ASSERT_TRUE( read.Deserialize( tree, settings ) );
        ASSERT_TRUE( Same( full, read ) );

        // another format or a later version is refused and leaves the definition as it was
        CORE::CDataNode later( tree );
        later.SetAttribute( "version", 2 );
        TDefinition untouched;
        ASSERT_FALSE( untouched.Deserialize( later, settings ) );
        ASSERT_TRUE( untouched.IsEmpty() );
        CORE::CDataNode other( tree );
        other.SetAttribute( "format", "guplook" );
        ASSERT_FALSE( untouched.Deserialize( other, settings ) );

        // a key with an interpolation that does not exist
        CORE::CDataNode badKey( tree );
        CORE::CDataNode* key = badKey.FindChild( "properties" )->GetFirstChild()->FindChild( "keys" )->GetFirstChild();
        key->GetFirstChild()->GetNext()->GetNext()->GetNext()->GetNext()->SetValue( CORE::CVariant( (UInt32) 7 ) );
        ASSERT_FALSE( untouched.Deserialize( badKey, settings ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelSequencePlayer: Save and Load pick the data store codec by the last extension (.gupseq.json, .gupseq.dnc); a bare .gupseq is refused" )
    try
    {
        ASSERT_TRUE( LoadJsonCodec() );
        const CORE::CString dir = MakeCleanTestDir( "sequence_vfs" );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, "ogre_test_sequence", true, false, "/seq" ) );

        const TDefinition full = MakeFull();
        CORE::CString problem;
        const char* const names[ 2 ] = { "/seq/level.flight.gupseq.json", "/seq/level.flight.gupseq.dnc" };
        for ( UInt32 n=0; n<2; ++n )
        {
            ASSERT_TRUE( TDefinition::Save( names[ n ], full, problem ) );
            TDefinition loaded;
            ASSERT_TRUE( TDefinition::Load( names[ n ], loaded, problem ) );
            ASSERT_TRUE( Same( full, loaded ) );
        }
        // the binary file is no JSON, the JSON file no binary data node file
        CORE::CDataNode probe;
        ASSERT_FALSE( vfs.LoadFile( probe, "/seq/level.flight.gupseq.dnc", "json" ) );
        ASSERT_TRUE( ReadTestFile( dir + "/level.flight.gupseq.json" ).HasSubstr( "\"gupseq\"" ) >= 0 );

        TDefinition loaded;
        ASSERT_FALSE( TDefinition::Save( "/seq/level.flight.gupseq", full, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "names no data store codec" ) >= 0 );
        ASSERT_FALSE( TDefinition::Load( "/seq/level.flight.gupseq", loaded, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "names no data store codec" ) >= 0 );
        ASSERT_FALSE( TDefinition::Load( "/seq/missing.gupseq.json", loaded, problem ) );
        ASSERT_TRUE( WriteTestFile( dir + "/broken.gupseq.json", "{ \"format\": \"gupinst\", \"version\": 1 }" ) );
        ASSERT_FALSE( TDefinition::Load( "/seq/broken.gupseq.json", loaded, problem ) );
        ASSERT_TRUE( loaded.IsEmpty() );
        vfs.UnmountArchiveByName( "ogre_test_sequence" );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestPlayer( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "LevelSequencePlayer: an unbound player plays nothing; Bind finds animation states, nodes and cameras and lists what it does not find" )
    try
    {
        TPlayer player;
        ASSERT_FALSE( player.IsBound() );
        ASSERT_FALSE( player.Play() );
        ASSERT_FALSE( player.Update( 0.5f ) );
        ASSERT_FALSE( player.SetTime( 0.5f ) );
        ASSERT_TRUE( TPlayer::STATE_STOPPED == player.GetState() );

        CSequenceScene scene;
        TDefinition flight = MakeFlight();
        flight.events.push_back( MakeEvent( 0.5f, "elsewhere" ) );
        flight.properties.push_back( MakeTrack( "NoSuchNode", "visible" ) );
        flight.properties.back().keys.push_back( MakeKey( 0.0f, 1.0f, 0 ) );
        ASSERT_TRUE( player.Bind( *scene.sceneManager, flight, "" ) );
        ASSERT_TRUE( player.IsBound() );
        // the animation, the two cameras, the four node tracks (fade has no node)
        ASSERT_TRUE( 7 == player.GetResolvedCount() );
        ASSERT_TRUE( 1 == player.GetUnresolvedNames().size() );
        ASSERT_TRUE( player.GetUnresolvedNames()[ 0 ].HasSubstr( "NoSuchNode" ) >= 0 );

        // a prefix that the scene does not use: the names without it are found
        ASSERT_TRUE( player.Bind( *scene.sceneManager, MakeFlight(), "other:" ) );
        ASSERT_TRUE( 7 == player.GetResolvedCount() );

        // nothing of the definition is in the scene
        TDefinition stranger;
        stranger.end = 1.0f;
        stranger.animations.push_back( "nothing/here" );
        stranger.cameraCuts.push_back( TDefinition::SCameraCut() );
        stranger.cameraCuts.back().camera = "Nowhere";
        ASSERT_FALSE( player.Bind( *scene.sceneManager, stranger, "" ) );
        ASSERT_FALSE( player.IsBound() );
        ASSERT_TRUE( player.GetProblem().HasSubstr( "none of the 2 names" ) >= 0 );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "LevelSequencePlayer tests: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelSequencePlayer: Play and Update move the animation state, cut at 0 and 1 s, fire the events at 0.25 and 0.75 s once and in order, set the field of view, visibility, light, audio, clip and fade" )
    try
    {
        CSequenceScene scene;
        TPlayer player;
        CSequenceRecorder recorder;
        recorder.SubscribeTo( &player );
        ASSERT_TRUE( player.Bind( *scene.sceneManager, MakeFlight(), "" ) );
        ASSERT_TRUE( Near( player.GetViewportAspect(), 1.777778f ) );

        ASSERT_TRUE( player.Play() );
        ASSERT_TRUE( player.IsPlaying() );
        ASSERT_TRUE( 1 == recorder.Of( "cut" ).size() );
        ASSERT_TRUE( "cut:CamA@0" == recorder.Of( "cut" )[ 0 ] );
        ASSERT_TRUE( scene.cameraA == recorder.cameras[ 0 ] );
        // horizontal 90 degrees in a 16:9 viewport: vertical 2 atan( 1 / 1.777778 )
        ASSERT_TRUE( Near( scene.cameraA->getFOVy().valueRadians(), 1.02478f, 1.0e-4f ) );
        ASSERT_TRUE( Near( Ogre::any_cast< Ogre::Real >( scene.cameraA->getUserObjectBindings().getUserAny( "focalLength" ) ), 35.0f ) );
        ASSERT_TRUE( scene.light->getVisible() );

        ASSERT_TRUE( player.Update( 0.5f ) );
        ASSERT_TRUE( Near( player.GetTime(), 0.5f ) );
        Ogre::AnimationState* state = scene.GetState();
        ASSERT_TRUE( Near( state->getTimePosition(), 0.5f ) );
        ASSERT_TRUE( state->getEnabled() && Near( state->getWeight(), 1.0f ) );
        ASSERT_TRUE( 1 == recorder.Of( "event" ).size() );
        ASSERT_TRUE( "event:first@250" == recorder.Of( "event" )[ 0 ] );
        ASSERT_TRUE( "Mover" == recorder.lastEventNode && Near( recorder.lastEventVolume, 0.5f ) );
        ASSERT_FALSE( scene.light->getVisible() );
        ASSERT_TRUE( Near( scene.light->getPowerScale(), 2.5f ) );
        ASSERT_TRUE( Near( Ogre::any_cast< Ogre::Real >( scene.cameraA->getUserObjectBindings().getUserAny( "focalLength" ) ), 43.75f ) );
        ASSERT_TRUE( 1 == recorder.Of( "audioStart" ).size() && Near( recorder.lastAudioOffset, 0.1f ) );
        ASSERT_TRUE( Near( recorder.lastClipTime, 1.5f ) );
        ASSERT_TRUE( Near( recorder.lastFade, 0.25f ) );
        ASSERT_TRUE( 1 == recorder.Of( "cut" ).size() );

        ASSERT_TRUE( player.Update( 0.5f ) );
        ASSERT_TRUE( 2 == recorder.Of( "event" ).size() );
        ASSERT_TRUE( "event:second@750" == recorder.Of( "event" )[ 1 ] );
        ASSERT_TRUE( 2 == recorder.Of( "cut" ).size() );
        ASSERT_TRUE( "cut:CamB@1000" == recorder.Of( "cut" )[ 1 ] );
        ASSERT_TRUE( scene.cameraB == recorder.cameras[ 1 ] );
        ASSERT_TRUE( scene.light->getVisible() );

        // the scene manager applies the state: 1 m + 10 m * 1 s / 2 s
        scene.sceneManager->_applySceneAnimations();
        ASSERT_TRUE( Near( scene.mover->getPosition().x, 6.0f ) );

        ASSERT_TRUE( player.Update( 0.5f ) );
        ASSERT_TRUE( 1 == recorder.Of( "audioStop" ).size() );
        ASSERT_TRUE( 2 == recorder.Of( "event" ).size() && 2 == recorder.Of( "cut" ).size() );

        // pause holds the time
        ASSERT_TRUE( player.Pause() );
        ASSERT_FALSE( player.Update( 0.25f ) );
        ASSERT_TRUE( Near( player.GetTime(), 1.5f ) );
        ASSERT_TRUE( player.Play() );

        // the end without loops stops: the time goes back to the start
        ASSERT_TRUE( player.Update( 1.0f ) );
        ASSERT_TRUE( TPlayer::STATE_STOPPED == player.GetState() );
        ASSERT_TRUE( Near( player.GetTime(), 0.0f ) );
        ASSERT_TRUE( 2 == recorder.Of( "event" ).size() );

        // SetTime applies without notifications
        const size_t count = recorder.lines.size();
        ASSERT_TRUE( player.SetTime( 0.6f ) );
        ASSERT_FALSE( scene.light->getVisible() );
        ASSERT_TRUE( Near( scene.GetState()->getTimePosition(), 0.6f ) );
        ASSERT_TRUE( count == recorder.lines.size() );

        // a viewport of another aspect
        player.SetViewportAspect( 1.0f );
        ASSERT_TRUE( player.SetTime( 0.1f ) );
        ASSERT_TRUE( Near( scene.cameraA->getFOVy().valueRadians(), MATH::CTMathConstants< Float32 >::HalfPi(), 1.0e-4f ) );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "LevelSequencePlayer tests: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelSequencePlayer: loopCount 1 with a length of 1 s wraps once and then stops; pauseAtEnd pauses at the end; a negative play rate plays backwards" )
    try
    {
        CSequenceScene scene;
        TDefinition loop;
        loop.name = "Loop";
        loop.end = 1.0f;
        loop.loopCount = 1;
        loop.animations.push_back( MoverAnimation );
        loop.events.push_back( MakeEvent( 0.25f, "tick" ) );
        TDefinition::SCameraCut cut;
        cut.camera = "CamA";
        loop.cameraCuts.push_back( cut );

        TPlayer player;
        CSequenceRecorder recorder;
        recorder.SubscribeTo( &player );
        ASSERT_TRUE( player.Bind( *scene.sceneManager, loop, "" ) );
        ASSERT_TRUE( player.Play() );
        ASSERT_TRUE( player.Update( 1.5f ) );
        ASSERT_TRUE( player.IsPlaying() );
        ASSERT_TRUE( 1 == player.GetCompletedLoops() );
        ASSERT_TRUE( Near( player.GetTime(), 0.5f ) );
        // the tick of both passes, the cut at the start of both passes
        ASSERT_TRUE( 2 == recorder.Of( "event" ).size() );
        ASSERT_TRUE( 2 == recorder.Of( "cut" ).size() );
        ASSERT_TRUE( player.Update( 1.0f ) );
        ASSERT_TRUE( TPlayer::STATE_STOPPED == player.GetState() );
        ASSERT_TRUE( 2 == recorder.Of( "event" ).size() );

        // all of it in one update
        recorder.lines.clear();
        ASSERT_TRUE( player.Play() );
        ASSERT_TRUE( player.Update( 2.5f ) );
        ASSERT_TRUE( TPlayer::STATE_STOPPED == player.GetState() );
        ASSERT_TRUE( 2 == recorder.Of( "event" ).size() );

        // pause at the end
        loop.loopCount = 0;
        loop.pauseAtEnd = true;
        ASSERT_TRUE( player.Bind( *scene.sceneManager, loop, "" ) );
        ASSERT_TRUE( player.Play() );
        ASSERT_TRUE( player.Update( 3.0f ) );
        ASSERT_TRUE( TPlayer::STATE_PAUSED == player.GetState() );
        ASSERT_TRUE( Near( player.GetTime(), 1.0f ) );

        // backwards from the end: an event fires only when it is marked for backwards play
        loop.pauseAtEnd = false;
        loop.playRate = -1.0f;
        loop.events.push_back( MakeEvent( 0.5f, "back" ) );
        loop.events.back().backwards = true;
        loop.events.back().forwards = false;
        recorder.lines.clear();
        ASSERT_TRUE( player.Bind( *scene.sceneManager, loop, "" ) );
        ASSERT_TRUE( player.Play() );
        ASSERT_TRUE( Near( player.GetTime(), 1.0f ) );
        ASSERT_TRUE( player.Update( 0.75f ) );
        ASSERT_TRUE( Near( player.GetTime(), 0.25f ) );
        ASSERT_TRUE( 1 == recorder.Of( "event" ).size() );
        ASSERT_TRUE( "event:back@500" == recorder.Of( "event" )[ 0 ] );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "LevelSequencePlayer tests: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelSequencePlayer: restoreState puts the node back at its initial transform, the light and the camera back after Stop" )
    try
    {
        CSequenceScene scene;
        TDefinition flight = MakeFlight();
        flight.restoreState = true;
        // a parameter collection moves too, the material of the other track is not there
        PLUGINGLUE::OGRE::CMaterialParameterCollectionRegistry& collections = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetMaterialParameterCollectionRegistry();
        collections.SetScalar( "sequencetest.gupmpc", "Level", 3.0f );
        TDefinition::SMaterialTrack track;
        track.collection = "sequencetest.gupmpc";
        track.parameter = "Level";
        track.keys.push_back( MakeKey( 0.0f, 0.0f, 1 ) );
        track.keys.push_back( MakeKey( 2.0f, 8.0f, 1 ) );
        flight.materials.push_back( track );
        track.collection.Clear();
        track.material = "stone";
        flight.materials.push_back( track );
        TPlayer player;
        ASSERT_TRUE( player.Bind( *scene.sceneManager, flight, "" ) );
        ASSERT_TRUE( 1 == player.GetUnresolvedNames().size() && player.GetUnresolvedNames()[ 0 ].HasSubstr( "stone" ) >= 0 );
        ASSERT_TRUE( player.Play() );
        ASSERT_TRUE( player.Update( 0.5f ) );
        Float32 level[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        ASSERT_TRUE( collections.GetValue( "sequencetest.gupmpc", "Level", level ) && Near( level[ 0 ], 2.0f ) );
        scene.sceneManager->_applySceneAnimations();
        ASSERT_TRUE( Near( scene.mover->getPosition().x, 3.5f ) );
        ASSERT_FALSE( scene.light->getVisible() );
        ASSERT_TRUE( Near( scene.light->getPowerScale(), 2.5f ) );

        ASSERT_TRUE( player.Stop() );
        ASSERT_TRUE( Near( scene.mover->getPosition().x, 1.0f ) );
        ASSERT_TRUE( scene.light->getVisible() );
        ASSERT_TRUE( Near( scene.light->getPowerScale(), 3.0f ) );
        ASSERT_TRUE( Near( scene.cameraA->getFOVy().valueRadians(), 0.5f ) );
        ASSERT_TRUE( collections.GetValue( "sequencetest.gupmpc", "Level", level ) && Near( level[ 0 ], 3.0f ) );
        ASSERT_FALSE( scene.GetState()->getEnabled() );
        // the scene manager no longer moves it
        scene.sceneManager->_applySceneAnimations();
        ASSERT_TRUE( Near( scene.mover->getPosition().x, 1.0f ) );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "LevelSequencePlayer tests: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelSequencePlayer: a sub sequence at 1 s with offset 1 and time scale 2 fires its event at local 2 s at the parent time 1.5 s; a sub sequence that contains itself is reported" )
    try
    {
        CSequenceScene scene;
        TDefinition shot;
        shot.name = "Shot";
        shot.end = 10.0f;
        shot.events.push_back( MakeEvent( 2.0f, "inShot" ) );
        shot.events.push_back( MakeEvent( 0.5f, "beforeOffset" ) );
        TDefinition::SCameraCut cut;
        cut.time = 3.0f;
        cut.camera = "CamB";
        shot.cameraCuts.push_back( cut );

        TDefinition parent;
        parent.name = "Parent";
        parent.end = 4.0f;
        TDefinition::SSubSequence section;
        section.start = 1.0f;
        section.end = 3.0f;
        section.offset = 1.0f;
        section.timeScale = 2.0f;
        section.file = "level.shot.gupseq.json";
        parent.subSequences.push_back( section );

        TPlayer player;
        CSequenceRecorder recorder;
        recorder.SubscribeTo( &player );
        player.SetSubSequenceDefinition( section.file, shot );
        ASSERT_TRUE( player.Bind( *scene.sceneManager, parent, "" ) );
        ASSERT_TRUE( 1 == player.GetSubSequencePlayerCount() );
        ASSERT_TRUE( player.Play() );
        for ( UInt32 i=0; i<5; ++i )
            ASSERT_TRUE( player.Update( 0.25f ) );
        ASSERT_TRUE( Near( player.GetTime(), 1.25f ) );
        ASSERT_TRUE( recorder.Of( "event" ).empty() );
        ASSERT_TRUE( player.Update( 0.25f ) );
        ASSERT_TRUE( 1 == recorder.Of( "event" ).size() );
        ASSERT_TRUE( "event:inShot@1500" == recorder.Of( "event" )[ 0 ] );
        // the cut of the shot at local 3 s: parent 1 + ( 3 - 1 ) / 2 = 2 s
        ASSERT_TRUE( recorder.Of( "cut" ).empty() );
        ASSERT_TRUE( player.Update( 0.5f ) );
        ASSERT_TRUE( 1 == recorder.Of( "cut" ).size() );
        ASSERT_TRUE( "cut:CamB@2000" == recorder.Of( "cut" )[ 0 ] );
        ASSERT_TRUE( 1 == recorder.Of( "event" ).size() );

        // a shot that names itself
        TDefinition loopShot = shot;
        loopShot.subSequences.push_back( section );
        TPlayer second;
        second.SetSubSequenceDefinition( section.file, loopShot );
        ASSERT_TRUE( second.Bind( *scene.sceneManager, loopShot, "" ) );
        ASSERT_TRUE( 1 == second.GetSubSequencePlayerCount() );
        bool reported = false;
        for ( size_t i=0; i<second.GetUnresolvedNames().size(); ++i )
            reported = reported || second.GetUnresolvedNames()[ i ].HasSubstr( "contains itself" ) >= 0;
        ASSERT_TRUE( reported );

        // a sub sequence without a definition is reported
        TPlayer third;
        ASSERT_TRUE( third.Bind( *scene.sceneManager, loopShot, "" ) );
        ASSERT_TRUE( 0 == third.GetSubSequencePlayerCount() );
        ASSERT_TRUE( 1 == third.GetUnresolvedNames().size() );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "LevelSequencePlayer tests: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformLevelSequencePlayerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "pluginglueOGRE.LevelSequencePlayer" );

    TestDefinition();

    // the player needs scene managers, not a render system, and the parameter collections of the support library
    bool ready = false;
    GUCEF_TESTFW_TESTCASE( "LevelSequencePlayer: an Ogre Root without a render system for the scenes of the player" )
    try
    {
        ready = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().CreateRoot();
        ASSERT_TRUE( ready );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    if ( ready )
        TestPlayer();

    try
    {
        PLUGINGLUE::OGRE::COgreGlobal::Deinstance();
    }
    catch( ... )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "LevelSequencePlayer tests: the destruction of the support library threw" );
    }
}

/*-------------------------------------------------------------------------*/
