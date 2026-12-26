/*
 *  pluginglueOGRE: Plays a level sequence in an Ogre scene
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H
#include "pluginglueOGRE_CLevelSequencePlayer.h"
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCEPLAYER_H ? */

#include <algorithm>
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreAnimation.h"
#include "OgreAnimationState.h"
#include "OgreAnimationTrack.h"
#include "OgreCamera.h"
#include "OgreLight.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#ifndef GUCEF_MATH_CTHERMITESPLINE_H
#include "gucefMATH_CTHermiteSpline.h"
#define GUCEF_MATH_CTHERMITESPLINE_H
#endif /* GUCEF_MATH_CTHERMITESPLINE_H ? */

#ifndef GUCEF_MATH_CTNUMERICTRAITS_H
#include "gucefMATH_CTNumericTraits.h"
#define GUCEF_MATH_CTNUMERICTRAITS_H
#endif /* GUCEF_MATH_CTNUMERICTRAITS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef SFX::CLevelSequenceDefinition::TKeyVector    TKeyVector;
typedef SFX::CLevelSequenceDefinition::SKey          TKey;

/** The deepest nesting of sub sequences that is bound */
const UInt32 MaxSubSequenceDepth = 16;

/*-------------------------------------------------------------------------*/

bool
IsKeyEarlier( const TKey& a, const TKey& b )
{
    return a.time < b.time;
}

/*-------------------------------------------------------------------------*/

/** The value of keys sorted by time at a time: the first value before the first key, the last after the last */
Float32
EvaluateKeys( const TKeyVector& keys, Float32 time )
{GUCEF_TRACE;

    if ( keys.empty() )
        return 0.0f;
    if ( time <= keys.front().time )
        return keys.front().value;
    if ( time >= keys.back().time )
        return keys.back().value;

    size_t low = 0;
    size_t high = keys.size() - 1;
    while ( high - low > 1 )
    {
        const size_t middle = ( low + high ) / 2;
        if ( keys[ middle ].time <= time )
            low = middle;
        else
            high = middle;
    }
    const TKey& k0 = keys[ low ];
    const TKey& k1 = keys[ high ];
    const Float32 span = k1.time - k0.time;
    if ( span <= 0.0f )
        return k1.value;
    const Float32 u = ( time - k0.time ) / span;
    switch ( k0.interpolation )
    {
        case 0: return k0.value;
        case 2: return MATH::HermiteEvaluate< Float32 >( k0.value, k0.outTangent * span, k1.value, k1.inTangent * span, u );
        default: return MATH::Lerp< Float32 >( k0.value, k1.value, u );
    }
}

/*-------------------------------------------------------------------------*/

/** Whether passing from 'from' to 'to' (either direction) passes over the time 't' */
bool
IsPassed( Float32 t, Float32 from, Float32 to, bool includeFrom )
{
    if ( includeFrom && t == from )
        return true;
    if ( to >= from )
        return t > from && t <= to;
    return t < from && t >= to;
}

/*-------------------------------------------------------------------------*/

/** The first object of a movable type attached to a node */
Ogre::MovableObject*
GetAttached( Ogre::SceneNode* node, const Ogre::String& movableType )
{GUCEF_TRACE;

    if ( GUCEF_NULL == node )
        return GUCEF_NULL;
    for ( unsigned short i=0; i<node->numAttachedObjects(); ++i )
    {
        Ogre::MovableObject* object = node->getAttachedObject( i );
        if ( movableType == object->getMovableType() )
            return object;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The index of a colour channel property ("<prefix>r|g|b"), -1 when the property is none */
Int32
GetChannel( const CORE::CString& property, const char* prefix )
{GUCEF_TRACE;

    const CORE::CString start( prefix );
    if ( property.Length() != start.Length() + 1 || 0 != property.HasSubstr( start ) )
        return -1;
    switch ( property[ start.Length() ] )
    {
        case 'r': return 0;
        case 'g': return 1;
        case 'b': return 2;
        default: return -1;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CLevelSequencePlayer::CameraCutEvent = "GUCEF::PLUGINGLUE::" GUCEF_PLUGINGLUE_OGRELINE_NAMESPACE_NAME "::CLevelSequencePlayer::CameraCutEvent";
const CORE::CEvent CLevelSequencePlayer::SequenceEventEvent = "GUCEF::PLUGINGLUE::" GUCEF_PLUGINGLUE_OGRELINE_NAMESPACE_NAME "::CLevelSequencePlayer::SequenceEventEvent";
const CORE::CEvent CLevelSequencePlayer::AudioStartEvent = "GUCEF::PLUGINGLUE::" GUCEF_PLUGINGLUE_OGRELINE_NAMESPACE_NAME "::CLevelSequencePlayer::AudioStartEvent";
const CORE::CEvent CLevelSequencePlayer::AudioStopEvent = "GUCEF::PLUGINGLUE::" GUCEF_PLUGINGLUE_OGRELINE_NAMESPACE_NAME "::CLevelSequencePlayer::AudioStopEvent";
const CORE::CEvent CLevelSequencePlayer::ClipEvent = "GUCEF::PLUGINGLUE::" GUCEF_PLUGINGLUE_OGRELINE_NAMESPACE_NAME "::CLevelSequencePlayer::ClipEvent";
const CORE::CEvent CLevelSequencePlayer::FadeEvent = "GUCEF::PLUGINGLUE::" GUCEF_PLUGINGLUE_OGRELINE_NAMESPACE_NAME "::CLevelSequencePlayer::FadeEvent";

/*-------------------------------------------------------------------------*/

void
CLevelSequencePlayer::RegisterEvents( void )
{GUCEF_TRACE;

    CameraCutEvent.Initialize();
    SequenceEventEvent.Initialize();
    AudioStartEvent.Initialize();
    AudioStopEvent.Initialize();
    ClipEvent.Initialize();
    FadeEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CLevelSequencePlayer::CLevelSequencePlayer( void )
    : CORE::CObservingNotifier()
    , m_sceneManager( GUCEF_NULL )
    , m_definition()
    , m_namePrefix()
    , m_problem()
    , m_time( 0.0f )
    , m_viewportAspect( 1.777778f )
    , m_state( STATE_STOPPED )
    , m_completedLoops( 0 )
    , m_random( 1, 1 )
    , m_parent( GUCEF_NULL )
    , m_parentSection( 0 )
    , m_subDefinitions()
    , m_subPlayers()
    , m_unresolved()
    , m_resolvedCount( 0 )
    , m_animationStates()
    , m_cutOrder()
    , m_cutCameras()
    , m_cutNames()
    , m_eventOrder()
    , m_eventNodes()
    , m_trackNodes()
    , m_trackCameras()
    , m_trackLights()
    , m_hasMaterialValue()
    , m_audioNodes()
    , m_audioSounding()
    , m_clipNodes()
    , m_hasFade( false )
    , m_restoreNodes()
    , m_restoreTransforms()
    , m_restoreObjects()
    , m_restoreVisible()
    , m_restoreCameras()
    , m_restoreFovs()
    , m_restoreLights()
    , m_restoreLightValues()
    , m_restoreMaterialValues()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CLevelSequencePlayer::~CLevelSequencePlayer()
{GUCEF_TRACE;

    Unbind();
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
CLevelSequencePlayer::FindNode( const CORE::CString& name ) const
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() || GUCEF_NULL == m_sceneManager )
        return GUCEF_NULL;
    Ogre::SceneNode* node = CLevelSequenceLine::FindNode( *m_sceneManager, m_namePrefix + name );
    if ( GUCEF_NULL == node && !m_namePrefix.IsNULLOrEmpty() )
        node = CLevelSequenceLine::FindNode( *m_sceneManager, name );
    return node;
}

/*-------------------------------------------------------------------------*/

Ogre::Camera*
CLevelSequencePlayer::FindCamera( const CORE::CString& nodeName ) const
{GUCEF_TRACE;

    Ogre::Camera* camera = static_cast< Ogre::Camera* >( GetAttached( FindNode( nodeName ), "Camera" ) );
    if ( GUCEF_NULL != camera || nodeName.IsNULLOrEmpty() )
        return camera;
    camera = CLevelSequenceLine::FindCamera( *m_sceneManager, m_namePrefix + nodeName );
    return GUCEF_NULL != camera ? camera : CLevelSequenceLine::FindCamera( *m_sceneManager, nodeName );
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::Bind( Ogre::SceneManager& sceneManager, const SFX::CLevelSequenceDefinition& definition, const CORE::CString& namePrefix )
{GUCEF_TRACE;

    Unbind();
    m_problem.Clear();
    CORE::CString::StringVector unresolved;
    UInt32 resolved = 0;
    if ( !BindDefinition( sceneManager, definition, namePrefix, 0, CORE::CString::StringVector(), unresolved, resolved ) )
    {
        Unbind();
        return false;
    }
    m_unresolved = unresolved;
    m_resolvedCount = resolved;
    if ( 0 == resolved && !unresolved.empty() )
    {
        m_problem = "none of the " + CORE::UInt32ToString( (UInt32) unresolved.size() ) + " names of the sequence " + definition.m_name + " is in the scene (the first: " + unresolved.front() + ")";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CLevelSequencePlayer:Bind: " << m_problem );
        Unbind();
        m_unresolved = unresolved;
        return false;
    }
    for ( size_t i=0; i<unresolved.size(); ++i )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CLevelSequencePlayer:Bind: the sequence " << definition.m_name << " names " << unresolved[ i ] << ", which the scene does not have" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::BindDefinition( Ogre::SceneManager& sceneManager, const SFX::CLevelSequenceDefinition& definition, const CORE::CString& namePrefix,
                                      UInt32 depth, const CORE::CString::StringVector& fileChain, CORE::CString::StringVector& unresolved, UInt32& resolved )
{GUCEF_TRACE;

    m_sceneManager = &sceneManager;
    m_definition = definition;
    m_namePrefix = namePrefix;
    m_time = definition.m_start;
    m_state = STATE_STOPPED;

    // keys and the order of cuts and events by time
    for ( size_t t=0; t<m_definition.m_properties.size(); ++t )
        std::stable_sort( m_definition.m_properties[ t ].keys.begin(), m_definition.m_properties[ t ].keys.end(), IsKeyEarlier );
    for ( size_t t=0; t<m_definition.m_materials.size(); ++t )
        std::stable_sort( m_definition.m_materials[ t ].keys.begin(), m_definition.m_materials[ t ].keys.end(), IsKeyEarlier );
    m_cutOrder.clear();
    for ( UInt32 i=0; i<(UInt32) m_definition.m_cameraCuts.size(); ++i )
    {
        size_t at = m_cutOrder.size();
        while ( at > 0 && m_definition.m_cameraCuts[ m_cutOrder[ at-1 ] ].time > m_definition.m_cameraCuts[ i ].time )
            --at;
        m_cutOrder.insert( m_cutOrder.begin() + at, i );
    }
    m_eventOrder.clear();
    for ( UInt32 i=0; i<(UInt32) m_definition.m_events.size(); ++i )
    {
        size_t at = m_eventOrder.size();
        while ( at > 0 && m_definition.m_events[ m_eventOrder[ at-1 ] ].time > m_definition.m_events[ i ].time )
            --at;
        m_eventOrder.insert( m_eventOrder.begin() + at, i );
    }

    for ( size_t i=0; i<m_definition.m_animations.size(); ++i )
    {
        const CORE::CString& name = m_definition.m_animations[ i ];
        TSequenceAnimationState* state = GUCEF_NULL;
        if ( sceneManager.hasAnimationState( ( namePrefix + name ).STL_String() ) )
            state = sceneManager.getAnimationState( ( namePrefix + name ).STL_String() );
        else if ( sceneManager.hasAnimationState( name.STL_String() ) )
            state = sceneManager.getAnimationState( name.STL_String() );
        m_animationStates.push_back( state );
        if ( GUCEF_NULL == state )
            unresolved.push_back( "animation " + name );
        else
            ++resolved;
    }

    for ( size_t i=0; i<m_definition.m_cameraCuts.size(); ++i )
    {
        const CORE::CString& name = m_definition.m_cameraCuts[ i ].camera;
        Ogre::Camera* camera = name.IsNULLOrEmpty() ? GUCEF_NULL : FindCamera( name );
        Ogre::SceneNode* node = FindNode( name );
        m_cutCameras.push_back( camera );
        m_cutNames.push_back( GUCEF_NULL != node ? CORE::CString( node->getName().c_str() ) : name );
        if ( !name.IsNULLOrEmpty() )
        {
            if ( GUCEF_NULL == camera )
                unresolved.push_back( "camera " + name );
            else
                ++resolved;
        }
    }

    for ( size_t i=0; i<m_definition.m_properties.size(); ++i )
    {
        const SFX::CLevelSequenceDefinition::SPropertyTrack& track = m_definition.m_properties[ i ];
        Ogre::SceneNode* node = FindNode( track.node );
        m_trackNodes.push_back( node );
        m_trackCameras.push_back( static_cast< Ogre::Camera* >( GetAttached( node, "Camera" ) ) );
        m_trackLights.push_back( static_cast< Ogre::Light* >( GetAttached( node, "Light" ) ) );
        if ( "fade" == track.property || GetChannel( track.property, "fadeColour." ) >= 0 )
        {
            m_hasFade = true;
            continue;
        }
        if ( GUCEF_NULL == node )
            unresolved.push_back( "node " + track.node + " (" + track.property + ")" );
        else
            ++resolved;
    }

    for ( size_t i=0; i<m_definition.m_materials.size(); ++i )
    {
        const SFX::CLevelSequenceDefinition::SMaterialTrack& track = m_definition.m_materials[ i ];
        Float32 value[ 4 ];
        const bool isFound = CLevelSequenceLine::GetMaterialValue( track, value );
        m_hasMaterialValue.push_back( isFound ? 1 : 0 );
        if ( isFound )
            ++resolved;
        else
            unresolved.push_back( "parameter " + track.parameter + " of " + ( track.material.IsNULLOrEmpty() ? "collection " + track.collection : "material " + track.material ) );
    }

    for ( size_t i=0; i<m_definition.m_events.size(); ++i )
    {
        Ogre::SceneNode* node = FindNode( m_definition.m_events[ i ].node );
        m_eventNodes.push_back( GUCEF_NULL != node ? CORE::CString( node->getName().c_str() ) : m_definition.m_events[ i ].node );
    }
    for ( size_t i=0; i<m_definition.m_audio.size(); ++i )
    {
        Ogre::SceneNode* node = FindNode( m_definition.m_audio[ i ].node );
        m_audioNodes.push_back( GUCEF_NULL != node ? CORE::CString( node->getName().c_str() ) : m_definition.m_audio[ i ].node );
        m_audioSounding.push_back( 0 );
    }
    for ( size_t i=0; i<m_definition.m_clips.size(); ++i )
    {
        Ogre::SceneNode* node = FindNode( m_definition.m_clips[ i ].node );
        m_clipNodes.push_back( GUCEF_NULL != node ? CORE::CString( node->getName().c_str() ) : m_definition.m_clips[ i ].node );
    }

    // the sub sequences get a player each when their definition is known
    const CLevelSequencePlayer* top = GetTop();
    for ( UInt32 i=0; i<(UInt32) m_definition.m_subSequences.size(); ++i )
    {
        const CORE::CString& file = m_definition.m_subSequences[ i ].file;
        m_subPlayers.push_back( GUCEF_NULL );
        TDefinitionMap::const_iterator found = top->m_subDefinitions.find( file );
        if ( top->m_subDefinitions.end() == found )
        {
            unresolved.push_back( "sub sequence " + file );
            continue;
        }
        if ( fileChain.end() != std::find( fileChain.begin(), fileChain.end(), file ) )
        {
            unresolved.push_back( "sub sequence " + file + " (it contains itself)" );
            continue;
        }
        if ( depth + 1 > MaxSubSequenceDepth )
        {
            unresolved.push_back( "sub sequence " + file + " (nested deeper than " + CORE::UInt32ToString( MaxSubSequenceDepth ) + ")" );
            continue;
        }
        CORE::CString::StringVector chain = fileChain;
        chain.push_back( file );
        CLevelSequencePlayer* sub = GUCEF_NEW CLevelSequencePlayer();
        sub->m_parent = this;
        sub->m_parentSection = i;
        sub->m_viewportAspect = m_viewportAspect;
        if ( !sub->BindDefinition( sceneManager, found->second, namePrefix, depth + 1, chain, unresolved, resolved ) )
        {
            GUCEF_DELETE sub;
            return false;
        }
        m_subPlayers[ i ] = sub;
        ++resolved;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLevelSequencePlayer::Unbind( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_sceneManager && GUCEF_NULL == m_parent )
        StopAudio();
    for ( size_t i=0; i<m_subPlayers.size(); ++i )
        GUCEF_DELETE m_subPlayers[ i ];
    m_subPlayers.clear();
    m_sceneManager = GUCEF_NULL;
    m_state = STATE_STOPPED;
    m_completedLoops = 0;
    m_unresolved.clear();
    m_resolvedCount = 0;
    m_animationStates.clear();
    m_cutOrder.clear();
    m_cutCameras.clear();
    m_cutNames.clear();
    m_eventOrder.clear();
    m_eventNodes.clear();
    m_trackNodes.clear();
    m_trackCameras.clear();
    m_trackLights.clear();
    m_hasMaterialValue.clear();
    m_audioNodes.clear();
    m_audioSounding.clear();
    m_clipNodes.clear();
    m_hasFade = false;
    m_restoreNodes.clear();
    m_restoreTransforms.clear();
    m_restoreObjects.clear();
    m_restoreVisible.clear();
    m_restoreCameras.clear();
    m_restoreFovs.clear();
    m_restoreLights.clear();
    m_restoreLightValues.clear();
    m_restoreMaterialValues.clear();
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::IsBound( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_sceneManager;
}

/*-------------------------------------------------------------------------*/

const CLevelSequencePlayer*
CLevelSequencePlayer::GetTop( void ) const
{GUCEF_TRACE;

    const CLevelSequencePlayer* player = this;
    while ( GUCEF_NULL != player->m_parent )
        player = player->m_parent;
    return player;
}

/*-------------------------------------------------------------------------*/

Float32
CLevelSequencePlayer::ToSubTime( UInt32 section, Float32 time ) const
{GUCEF_TRACE;

    const SFX::CLevelSequenceDefinition::SSubSequence& sub = m_definition.m_subSequences[ section ];
    const Float32 subStart = GUCEF_NULL != m_subPlayers[ section ] ? m_subPlayers[ section ]->m_definition.m_start : 0.0f;
    return subStart + sub.offset + ( time - sub.start ) * sub.timeScale;
}

/*-------------------------------------------------------------------------*/

Float32
CLevelSequencePlayer::ToTopTime( Float32 time ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_parent )
        return time;
    const SFX::CLevelSequenceDefinition::SSubSequence& sub = m_parent->m_definition.m_subSequences[ m_parentSection ];
    return m_parent->ToTopTime( sub.start + ( time - m_definition.m_start - sub.offset ) / sub.timeScale );
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::Notify( const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    return GetTop()->NotifyObservers( eventId, eventData );
}

/*-------------------------------------------------------------------------*/

void
CLevelSequencePlayer::ApplyState( Float32 time )
{GUCEF_TRACE;

    const Float32 local = time - m_definition.m_start;
    for ( size_t i=0; i<m_animationStates.size(); ++i )
    {
        TSequenceAnimationState* state = m_animationStates[ i ];
        if ( GUCEF_NULL == state )
            continue;
        state->setLoop( false );
        state->setWeight( 1.0f );
        state->setEnabled( true );
        state->setTimePosition( local );
    }

    for ( size_t i=0; i<m_definition.m_materials.size(); ++i )
    {
        const SFX::CLevelSequenceDefinition::SMaterialTrack& track = m_definition.m_materials[ i ];
        Float32 value[ 4 ];
        if ( 0 == m_hasMaterialValue[ i ] || track.keys.empty() || !CLevelSequenceLine::GetMaterialValue( track, value ) )
            continue;
        value[ track.component ] = EvaluateKeys( track.keys, time );
        CLevelSequenceLine::SetMaterialValue( track, value );
    }

    GUCEF::vector< Ogre::SceneNode* > shownNodes;
    GUCEF::vector< UInt8 > shown;
    for ( size_t i=0; i<m_definition.m_properties.size(); ++i )
    {
        const SFX::CLevelSequenceDefinition::SPropertyTrack& track = m_definition.m_properties[ i ];
        Ogre::SceneNode* node = m_trackNodes[ i ];
        if ( GUCEF_NULL == node || track.keys.empty() )
            continue;
        const Float32 value = EvaluateKeys( track.keys, time );
        const CORE::CString& property = track.property;
        Ogre::Camera* camera = m_trackCameras[ i ];
        Ogre::Light* light = m_trackLights[ i ];
        if ( "visible" == property || "spawned" == property )
        {
            size_t at = 0;
            while ( at < shownNodes.size() && shownNodes[ at ] != node )
                ++at;
            if ( at == shownNodes.size() )
            {
                shownNodes.push_back( node );
                shown.push_back( 1 );
            }
            if ( value < 0.5f )
                shown[ at ] = 0;
            continue;
        }
        if ( "horizontalFov" == property && GUCEF_NULL != camera )
        {
            typedef MATH::CTNumericTraits< Float32 > TTraits;
            const Float32 aspect = m_viewportAspect > 0.0f ? m_viewportAspect : 1.0f;
            camera->setFOVy( Ogre::Radian( 2.0f * TTraits::Atan( TTraits::Tan( 0.5f * value ) / aspect ) ) );
            continue;
        }
        if ( "lightIntensity" == property && GUCEF_NULL != light )
        {
            light->setPowerScale( value );
            continue;
        }
        const Int32 channel = GetChannel( property, "lightColour." );
        if ( channel >= 0 && GUCEF_NULL != light )
        {
            Ogre::ColourValue colour = light->getDiffuseColour();
            colour[ channel ] = value;
            light->setDiffuseColour( colour );
            continue;
        }
        if ( "fade" == property || GetChannel( property, "fadeColour." ) >= 0 )
            continue;
        if ( GUCEF_NULL != camera && ( "focalLength" == property || "aperture" == property || "focusDistance" == property ) )
            static_cast< Ogre::MovableObject* >( camera )->getUserObjectBindings().setUserAny( property.STL_String(), Ogre::Any( (Ogre::Real) value ) );
        else
            node->getUserObjectBindings().setUserAny( property.STL_String(), Ogre::Any( (Ogre::Real) value ) );
    }
    for ( size_t i=0; i<shownNodes.size(); ++i )
        shownNodes[ i ]->setVisible( 0 != shown[ i ], true );
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::Advance( Float32 from, Float32 to, bool includeFrom )
{GUCEF_TRACE;

    const bool forwards = to >= from;
    const Float32 low = forwards ? from : to;
    const Float32 high = forwards ? to : from;

    if ( !m_definition.m_disableCameraCuts )
    {
        for ( size_t n=0; n<m_cutOrder.size(); ++n )
        {
            const UInt32 i = m_cutOrder[ forwards ? n : m_cutOrder.size() - 1 - n ];
            const SFX::CLevelSequenceDefinition::SCameraCut& cut = m_definition.m_cameraCuts[ i ];
            if ( !IsPassed( cut.time, from, to, includeFrom ) )
                continue;
            CLevelSequenceCameraCutEventData data;
            data.cameraName = m_cutNames[ i ];
            data.camera = m_cutCameras[ i ];
            data.time = ToTopTime( cut.time );
            if ( !Notify( CameraCutEvent, &data ) )
                return false;
        }
    }

    for ( size_t n=0; n<m_eventOrder.size(); ++n )
    {
        const UInt32 i = m_eventOrder[ forwards ? n : m_eventOrder.size() - 1 - n ];
        const SFX::CLevelSequenceDefinition::SEvent& event = m_definition.m_events[ i ];
        if ( forwards ? !event.forwards : !event.backwards )
            continue;
        Float32 at = event.time;
        if ( event.endTime > event.time )
        {
            // a repeater fires once per pass that touches its range
            if ( event.time > high || event.endTime < low || ( from == to && !includeFrom ) )
                continue;
            at = MATH::Clamp< Float32 >( to, event.time, event.endTime );
        }
        else if ( !IsPassed( event.time, from, to, includeFrom ) )
        {
            continue;
        }
        CLevelSequenceEventData data;
        data.name = event.name;
        data.node = m_eventNodes[ i ];
        data.payload = event.payload;
        data.time = ToTopTime( at );
        if ( !Notify( SequenceEventEvent, &data ) )
            return false;
    }

    for ( UInt32 i=0; i<(UInt32) m_subPlayers.size(); ++i )
    {
        CLevelSequencePlayer* sub = m_subPlayers[ i ];
        if ( GUCEF_NULL == sub )
            continue;
        const SFX::CLevelSequenceDefinition::SSubSequence& section = m_definition.m_subSequences[ i ];
        if ( high < section.start || low > section.end )
            continue;
        const bool startsInside = from >= section.start && from <= section.end;
        const bool subIncludeFrom = startsInside ? includeFrom : true;
        const Float32 subFrom = MATH::Clamp< Float32 >( from, section.start, section.end );
        const Float32 subTo = MATH::Clamp< Float32 >( to, section.start, section.end );
        if ( subFrom == subTo && !subIncludeFrom )
            continue;
        if ( !sub->Advance( ToSubTime( i, subFrom ), ToSubTime( i, subTo ), subIncludeFrom ) )
            return false;
        if ( to < section.start || to >= section.end )
        {
            if ( !sub->StopAudio() )
                return false;
        }
    }

    for ( size_t i=0; i<m_definition.m_audio.size(); ++i )
    {
        const SFX::CLevelSequenceDefinition::SAudio& section = m_definition.m_audio[ i ];
        const bool sounding = to >= section.start && to < section.end;
        if ( sounding == ( 0 != m_audioSounding[ i ] ) )
            continue;
        m_audioSounding[ i ] = sounding ? 1 : 0;
        CLevelSequenceAudioEventData data;
        data.effect = section.effect;
        data.node = m_audioNodes[ i ];
        data.offset = sounding ? section.offset + ( forwards ? to - section.start : 0.0f ) : section.offset;
        data.time = ToTopTime( to );
        if ( !Notify( sounding ? AudioStartEvent : AudioStopEvent, &data ) )
            return false;
    }

    ApplyState( to );

    for ( size_t i=0; i<m_definition.m_clips.size(); ++i )
    {
        const SFX::CLevelSequenceDefinition::SClip& clip = m_definition.m_clips[ i ];
        if ( to < clip.start || to >= clip.end )
            continue;
        CLevelSequenceClipEventData data;
        data.node = m_clipNodes[ i ];
        data.clip = clip.clip;
        data.reverse = clip.reverse;
        data.localTime = clip.offset + ( clip.reverse ? clip.end - to : to - clip.start ) * clip.playRate;
        data.time = ToTopTime( to );
        if ( !Notify( ClipEvent, &data ) )
            return false;
    }

    if ( m_hasFade )
    {
        CLevelSequenceFadeEventData data;
        for ( size_t i=0; i<m_definition.m_properties.size(); ++i )
        {
            const SFX::CLevelSequenceDefinition::SPropertyTrack& track = m_definition.m_properties[ i ];
            if ( "fade" == track.property )
                data.amount = EvaluateKeys( track.keys, to );
            const Int32 channel = GetChannel( track.property, "fadeColour." );
            if ( channel >= 0 )
                data.colour[ channel ] = EvaluateKeys( track.keys, to );
        }
        data.time = ToTopTime( to );
        if ( !Notify( FadeEvent, &data ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::StopAudio( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_subPlayers.size(); ++i )
        if ( GUCEF_NULL != m_subPlayers[ i ] && !m_subPlayers[ i ]->StopAudio() )
            return false;
    for ( size_t i=0; i<m_audioSounding.size(); ++i )
    {
        if ( 0 == m_audioSounding[ i ] )
            continue;
        m_audioSounding[ i ] = 0;
        CLevelSequenceAudioEventData data;
        data.effect = m_definition.m_audio[ i ].effect;
        data.node = m_audioNodes[ i ];
        data.offset = m_definition.m_audio[ i ].offset;
        data.time = ToTopTime( m_time );
        if ( !Notify( AudioStopEvent, &data ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLevelSequencePlayer::RecordInitialState( void )
{GUCEF_TRACE;

    m_restoreNodes.clear();
    m_restoreTransforms.clear();
    m_restoreObjects.clear();
    m_restoreVisible.clear();
    m_restoreCameras.clear();
    m_restoreFovs.clear();
    m_restoreLights.clear();
    m_restoreLightValues.clear();
    m_restoreMaterialValues.clear();

    CLevelSequenceLine::TSceneNodeVector nodes;
    for ( size_t i=0; i<m_animationStates.size(); ++i )
    {
        if ( GUCEF_NULL != m_animationStates[ i ] )
            CLevelSequenceLine::GetAnimatedNodes( *m_sceneManager, m_animationStates[ i ]->getAnimationName(), nodes );
    }
    for ( size_t i=0; i<m_trackNodes.size(); ++i )
        if ( GUCEF_NULL != m_trackNodes[ i ] )
            nodes.push_back( m_trackNodes[ i ] );

    for ( size_t i=0; i<nodes.size(); ++i )
    {
        Ogre::SceneNode* node = nodes[ i ];
        if ( m_restoreNodes.end() != std::find( m_restoreNodes.begin(), m_restoreNodes.end(), node ) )
            continue;
        m_restoreNodes.push_back( node );
        const Ogre::Vector3& position = node->getPosition();
        const Ogre::Quaternion& orientation = node->getOrientation();
        const Ogre::Vector3& scale = node->getScale();
        const Float32 values[ 10 ] = { position.x, position.y, position.z, orientation.w, orientation.x, orientation.y, orientation.z, scale.x, scale.y, scale.z };
        m_restoreTransforms.insert( m_restoreTransforms.end(), values, values + 10 );

        // the visibility of everything below a node a visibility track sets
        GUCEF::vector< Ogre::SceneNode* > below( 1, node );
        for ( size_t b=0; b<below.size(); ++b )
        {
            for ( unsigned short o=0; o<below[ b ]->numAttachedObjects(); ++o )
            {
                Ogre::MovableObject* object = below[ b ]->getAttachedObject( o );
                if ( m_restoreObjects.end() != std::find( m_restoreObjects.begin(), m_restoreObjects.end(), object ) )
                    continue;
                m_restoreObjects.push_back( object );
                m_restoreVisible.push_back( object->getVisible() ? 1 : 0 );
            }
            for ( unsigned short c=0; c<below[ b ]->numChildren(); ++c )
                below.push_back( static_cast< Ogre::SceneNode* >( below[ b ]->getChild( c ) ) );
        }
    }
    for ( size_t i=0; i<m_trackCameras.size(); ++i )
    {
        Ogre::Camera* camera = m_trackCameras[ i ];
        if ( GUCEF_NULL == camera || m_restoreCameras.end() != std::find( m_restoreCameras.begin(), m_restoreCameras.end(), camera ) )
            continue;
        m_restoreCameras.push_back( camera );
        m_restoreFovs.push_back( camera->getFOVy().valueRadians() );
    }
    for ( size_t i=0; i<m_trackLights.size(); ++i )
    {
        Ogre::Light* light = m_trackLights[ i ];
        if ( GUCEF_NULL == light || m_restoreLights.end() != std::find( m_restoreLights.begin(), m_restoreLights.end(), light ) )
            continue;
        m_restoreLights.push_back( light );
        const Ogre::ColourValue& colour = light->getDiffuseColour();
        const Float32 values[ 5 ] = { light->getPowerScale(), colour.r, colour.g, colour.b, colour.a };
        m_restoreLightValues.insert( m_restoreLightValues.end(), values, values + 5 );
    }
    for ( size_t i=0; i<m_definition.m_materials.size(); ++i )
    {
        Float32 value[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        if ( 0 != m_hasMaterialValue[ i ] )
            CLevelSequenceLine::GetMaterialValue( m_definition.m_materials[ i ], value );
        m_restoreMaterialValues.insert( m_restoreMaterialValues.end(), value, value + 4 );
    }
    for ( size_t i=0; i<m_subPlayers.size(); ++i )
        if ( GUCEF_NULL != m_subPlayers[ i ] )
            m_subPlayers[ i ]->RecordInitialState();
}

/*-------------------------------------------------------------------------*/

void
CLevelSequencePlayer::RestoreInitialState( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_subPlayers.size(); ++i )
        if ( GUCEF_NULL != m_subPlayers[ i ] )
            m_subPlayers[ i ]->RestoreInitialState();
    for ( size_t i=0; i<m_animationStates.size(); ++i )
        if ( GUCEF_NULL != m_animationStates[ i ] )
            m_animationStates[ i ]->setEnabled( false );
    for ( size_t i=0; i<m_restoreNodes.size(); ++i )
    {
        const Float32* v = &m_restoreTransforms[ i * 10 ];
        const Ogre::Vector3 position( v[ 0 ], v[ 1 ], v[ 2 ] ), scale( v[ 7 ], v[ 8 ], v[ 9 ] );
        const Ogre::Quaternion orientation( v[ 3 ], v[ 4 ], v[ 5 ], v[ 6 ] );
        Ogre::SceneNode* node = m_restoreNodes[ i ];
        // a node that did not move stays as it is: a static one of OgreNext must not be touched
        if ( position == node->getPosition() && orientation == node->getOrientation() && scale == node->getScale() )
            continue;
        node->setPosition( position );
        node->setOrientation( orientation );
        node->setScale( scale );
    }
    for ( size_t i=0; i<m_restoreObjects.size(); ++i )
        m_restoreObjects[ i ]->setVisible( 0 != m_restoreVisible[ i ] );
    for ( size_t i=0; i<m_restoreCameras.size(); ++i )
        m_restoreCameras[ i ]->setFOVy( Ogre::Radian( m_restoreFovs[ i ] ) );
    for ( size_t i=0; i<m_restoreLights.size(); ++i )
    {
        const Float32* v = &m_restoreLightValues[ i * 5 ];
        m_restoreLights[ i ]->setPowerScale( v[ 0 ] );
        m_restoreLights[ i ]->setDiffuseColour( Ogre::ColourValue( v[ 1 ], v[ 2 ], v[ 3 ], v[ 4 ] ) );
    }
    for ( size_t i=0; i*4<m_restoreMaterialValues.size(); ++i )
        if ( 0 != m_hasMaterialValue[ i ] )
            CLevelSequenceLine::SetMaterialValue( m_definition.m_materials[ i ], &m_restoreMaterialValues[ i * 4 ] );
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::Play( void )
{GUCEF_TRACE;

    if ( !IsBound() )
        return false;
    if ( STATE_PLAYING == m_state )
        return true;
    if ( STATE_PAUSED == m_state )
    {
        m_state = STATE_PLAYING;
        return true;
    }

    const Float32 length = m_definition.m_end - m_definition.m_start;
    Float32 time = m_definition.m_playRate < 0.0f ? m_definition.m_end - m_definition.m_startTime : m_definition.m_start + m_definition.m_startTime;
    if ( m_definition.m_randomStartTime )
        time = m_definition.m_start + length * (Float32) ( m_random.NextUInt32() / 4294967296.0 );
    m_time = MATH::Clamp< Float32 >( time, m_definition.m_start, m_definition.m_end );
    m_completedLoops = 0;
    if ( m_definition.m_restoreState )
        RecordInitialState();
    m_state = STATE_PLAYING;
    return Advance( m_time, m_time, true );
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::Pause( void )
{GUCEF_TRACE;

    if ( STATE_PLAYING != m_state )
        return false;
    m_state = STATE_PAUSED;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::Stop( void )
{GUCEF_TRACE;

    if ( !IsBound() )
        return false;
    const bool wasActive = STATE_STOPPED != m_state;
    m_state = STATE_STOPPED;
    if ( !StopAudio() )
        return false;
    if ( wasActive && m_definition.m_restoreState )
        RestoreInitialState();
    m_time = m_definition.m_start;
    m_completedLoops = 0;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::SetTime( Float32 time )
{GUCEF_TRACE;

    if ( !IsBound() )
        return false;
    m_time = MATH::Clamp< Float32 >( time, m_definition.m_start, m_definition.m_end );
    ApplyState( m_time );
    for ( UInt32 i=0; i<(UInt32) m_subPlayers.size(); ++i )
    {
        const SFX::CLevelSequenceDefinition::SSubSequence& section = m_definition.m_subSequences[ i ];
        if ( GUCEF_NULL != m_subPlayers[ i ] && m_time >= section.start && m_time <= section.end )
            m_subPlayers[ i ]->SetTime( ToSubTime( i, m_time ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::HasLoopsLeft( void ) const
{GUCEF_TRACE;

    return m_definition.m_loopCount < 0 || m_completedLoops < (UInt32) m_definition.m_loopCount;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::Finish( void )
{GUCEF_TRACE;

    if ( m_definition.m_pauseAtEnd )
    {
        m_state = STATE_PAUSED;
        return true;
    }
    return Stop();
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::Update( Float32 deltaSeconds )
{GUCEF_TRACE;

    if ( !IsBound() || STATE_PLAYING != m_state )
        return false;

    const Float32 start = m_definition.m_start;
    const Float32 end = m_definition.m_end;
    const Float32 length = end - start;
    Float32 remaining = deltaSeconds * m_definition.m_playRate;
    if ( length <= 0.0f )
    {
        if ( !Advance( m_time, m_time, false ) )
            return false;
        return Finish();
    }

    bool includeFrom = false;
    while ( true )
    {
        if ( remaining >= 0.0f )
        {
            const Float32 to = m_time + remaining;
            if ( to < end || ( to == end && HasLoopsLeft() ) )
            {
                const Float32 from = m_time;
                m_time = to;
                return Advance( from, to, includeFrom );
            }
            const Float32 from = m_time;
            m_time = end;
            if ( !Advance( from, end, includeFrom ) )
                return false;
            if ( !HasLoopsLeft() )
                return Finish();
            ++m_completedLoops;
            remaining = to - end;
            m_time = start;
        }
        else
        {
            const Float32 to = m_time + remaining;
            if ( to > start || ( to == start && HasLoopsLeft() ) )
            {
                const Float32 from = m_time;
                m_time = to;
                return Advance( from, to, includeFrom );
            }
            const Float32 from = m_time;
            m_time = start;
            if ( !Advance( from, start, includeFrom ) )
                return false;
            if ( !HasLoopsLeft() )
                return Finish();
            ++m_completedLoops;
            remaining = to - start;
            m_time = end;
        }
        // the time continues from the other end, which counts as passed over
        includeFrom = true;
        if ( !StopAudio() )
            return false;
    }
}

/*-------------------------------------------------------------------------*/

void
CLevelSequencePlayer::SetViewportAspect( Float32 aspect )
{GUCEF_TRACE;

    m_viewportAspect = aspect;
    for ( size_t i=0; i<m_subPlayers.size(); ++i )
        if ( GUCEF_NULL != m_subPlayers[ i ] )
            m_subPlayers[ i ]->SetViewportAspect( aspect );
}

/*-------------------------------------------------------------------------*/

Float32
CLevelSequencePlayer::GetViewportAspect( void ) const
{GUCEF_TRACE;

    return m_viewportAspect;
}

/*-------------------------------------------------------------------------*/

void
CLevelSequencePlayer::SetSubSequenceDefinition( const CORE::CString& file, const SFX::CLevelSequenceDefinition& definition )
{GUCEF_TRACE;

    m_subDefinitions[ file ] = definition;
}

/*-------------------------------------------------------------------------*/

void
CLevelSequencePlayer::SetRandomSeed( UInt64 seed )
{GUCEF_TRACE;

    m_random.Seed( seed, 1 );
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CLevelSequencePlayer::GetUnresolvedNames( void ) const
{GUCEF_TRACE;

    return m_unresolved;
}

/*-------------------------------------------------------------------------*/

UInt32
CLevelSequencePlayer::GetResolvedCount( void ) const
{GUCEF_TRACE;

    return m_resolvedCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CLevelSequencePlayer::GetSubSequencePlayerCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<m_subPlayers.size(); ++i )
        if ( GUCEF_NULL != m_subPlayers[ i ] )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CLevelSequencePlayer::GetCompletedLoops( void ) const
{GUCEF_TRACE;

    return m_completedLoops;
}

/*-------------------------------------------------------------------------*/

Float32
CLevelSequencePlayer::GetTime( void ) const
{GUCEF_TRACE;

    return m_time;
}

/*-------------------------------------------------------------------------*/

CLevelSequencePlayer::EState
CLevelSequencePlayer::GetState( void ) const
{GUCEF_TRACE;

    return m_state;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequencePlayer::IsPlaying( void ) const
{GUCEF_TRACE;

    return STATE_PLAYING == m_state;
}

/*-------------------------------------------------------------------------*/

const SFX::CLevelSequenceDefinition&
CLevelSequencePlayer::GetDefinition( void ) const
{GUCEF_TRACE;

    return m_definition;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLevelSequencePlayer::GetProblem( void ) const
{GUCEF_TRACE;

    return m_problem;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
