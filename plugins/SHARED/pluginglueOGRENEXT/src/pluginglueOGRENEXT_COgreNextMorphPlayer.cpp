/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include "OgreItem.h"
#include "OgreSubItem.h"
#include "OgreSubMesh2.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRENEXT_COgreNextMorphPlayer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
ReadFloats( const CORE::CDataNode& parent, const char* name, size_t count, GUCEF::vector< Float32 >& values )
{GUCEF_TRACE;

    CORE::CString::StringVector texts;
    parent.GetValuesOfChildByName( name, texts );
    for ( size_t i=0; i<count; ++i )
        values.push_back( i < texts.size() ? CORE::StringToFloat( texts[ i ] ) : 0.0f );
}

}

/*-------------------------------------------------------------------------*/

/** The weights of a clip over time */
class COgreNextMorphPlayer::CTrack
{
    public:

    CTrack( const CORE::CDataNode& animation, size_t targetCount );

    const CORE::CString& GetClipName( void ) const { return m_clipName; }
    Float32 GetLength( void ) const { return m_length; }
    bool IsLooping( void ) const { return m_loop; }

    void Sample( Float32 time, GUCEF::vector< Float32 >& weights ) const;

    private:

    CORE::CString m_clipName;
    Float32 m_length;
    bool m_loop;
    GUCEF::vector< Float32 > m_times;
    GUCEF::vector< Float32 > m_weights;     /**< those of the first key, those of the second, ... */
};

/*-------------------------------------------------------------------------*/

/** What a 'morph' object says */
class COgreNextMorphPlayer::CTargets
{
    public:

    explicit CTargets( const CORE::CDataNode& morph );
    ~CTargets();

    const CORE::CDataNode* GetSource( void ) const { return m_source; }
    const CORE::CString::StringVector& GetNames( void ) const { return m_names; }
    const GUCEF::vector< Float32 >& GetRestWeights( void ) const { return m_restWeights; }
    const GUCEF::vector< CTrack* >& GetTracks( void ) const { return m_tracks; }

    Int32 FindTarget( const CORE::CString& name ) const;
    const CTrack* FindTrack( const CORE::CString& clipName ) const;

    private:

    CTargets( const CTargets& src );
    CTargets& operator=( const CTargets& src );

    private:

    const CORE::CDataNode* m_source;
    CORE::CString::StringVector m_names;
    GUCEF::vector< Float32 > m_restWeights;
    GUCEF::vector< CTrack* > m_tracks;
};

/*-------------------------------------------------------------------------*/

/** A node: the poses of its sub items, its weights and the clip it plays */
class COgreNextMorphPlayer::CNode
{
    public:

    CNode( const CORE::CString& name, const CTargets& targets );

    const CORE::CString& GetName( void ) const { return m_name; }
    const CTargets& GetTargets( void ) const { return m_targets; }
    const CTrack* GetTrack( void ) const { return m_track; }
    Float32 GetWeight( size_t target ) const { return m_weights[ target ]; }

    /** The poses of the item with the names of targets; false when it has none */
    bool AddItem( Ogre::Item& item );

    void SetWeight( size_t target, Float32 weight );
    void Play( const CTrack* track );
    void Sample( const CTrack& track, Float32 time, Float32 influence );
    void Update( Float32 deltaSeconds );

    private:

    void ShowWeights( void );

    CNode( const CNode& src );
    CNode& operator=( const CNode& src );

    private:

    CORE::CString m_name;
    const CTargets& m_targets;
    const CTrack* m_track;
    Float32 m_time;
    GUCEF::vector< Float32 > m_weights;
    GUCEF::vector< Float32 > m_sampled;     /**< the weights of a clip that is blended */
    // three lists of one length: the pose of a sub item and the target that gives its weight
    GUCEF::vector< Ogre::SubItem* > m_poseSubItems;
    GUCEF::vector< UInt32 > m_poseIndices;
    GUCEF::vector< UInt32 > m_poseTargets;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextMorphPlayer::CTrack::CTrack( const CORE::CDataNode& animation, size_t targetCount )
    : m_clipName( animation.GetAttributeValueOrChildValueByName( "name" ).AsString() )
    , m_length( animation.GetAttributeValueOrChildValueByName( "length" ).AsFloat32() )
    , m_loop( animation.GetAttributeValueOrChildValueByName( "loop" ).AsBool() )
    , m_times()
    , m_weights()
{GUCEF_TRACE;

    // the name is that of the clip and that of the node, and neither has to be free of the separator: the node is the parent of the object
    const CORE::CString nodeName = GUCEF_NULL != animation.GetParent() && GUCEF_NULL != animation.GetParent()->GetParent() && GUCEF_NULL != animation.GetParent()->GetParent()->GetParent() ?
                                   animation.GetParent()->GetParent()->GetParent()->GetName() : CORE::CString::Empty;
    const CORE::CString ending = "/" + nodeName;
    if ( !nodeName.IsNULLOrEmpty() && m_clipName.Length() > ending.Length() && m_clipName.EndsWith( ending ) )
        m_clipName = m_clipName.SubstrFromRange( 0, m_clipName.Length() - ending.Length() );

    const CORE::CDataNode* keys = animation.FindChild( "keys" );
    if ( GUCEF_NULL == keys )
        return;
    for ( const CORE::CDataNode* key = keys->GetFirstChild(); GUCEF_NULL != key; key = key->GetNext() )
    {
        m_times.push_back( key->GetAttributeValueOrChildValueByName( "time" ).AsFloat32() );
        ReadFloats( *key, "weights", targetCount, m_weights );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextMorphPlayer::CTrack::Sample( Float32 time, GUCEF::vector< Float32 >& weights ) const
{GUCEF_TRACE;

    if ( m_times.empty() )
        return;
    // the first key that is not before the time
    size_t next = 0;
    size_t end = m_times.size();
    while ( next < end )
    {
        const size_t middle = ( next + end ) / 2;
        if ( m_times[ middle ] < time )
            next = middle + 1;
        else
            end = middle;
    }
    const size_t last = m_times.size() - 1;
    const size_t to = next < last ? next : last;
    const size_t from = next > last || 0 == next ? to : next - 1;
    const Float32 span = m_times[ to ] - m_times[ from ];
    const Float32 part = span > 0.0f ? ( time - m_times[ from ] ) / span : 0.0f;
    const size_t count = weights.size();
    for ( size_t t=0; t<count; ++t )
        weights[ t ] = m_weights[ from * count + t ] + ( m_weights[ to * count + t ] - m_weights[ from * count + t ] ) * part;
}

/*-------------------------------------------------------------------------*/

COgreNextMorphPlayer::CTargets::CTargets( const CORE::CDataNode& morph )
    : m_source( &morph )
    , m_names()
    , m_restWeights()
    , m_tracks()
{GUCEF_TRACE;

    morph.GetValuesOfChildByName( "targets", m_names );
    ReadFloats( morph, "weights", m_names.size(), m_restWeights );
    const CORE::CDataNode* animations = morph.FindChild( "animations" );
    if ( GUCEF_NULL == animations )
        return;
    for ( const CORE::CDataNode* animation = animations->GetFirstChild(); GUCEF_NULL != animation; animation = animation->GetNext() )
        m_tracks.push_back( GUCEF_NEW CTrack( *animation, m_names.size() ) );
}

/*-------------------------------------------------------------------------*/

COgreNextMorphPlayer::CTargets::~CTargets()
{GUCEF_TRACE;

    for ( size_t t=0; t<m_tracks.size(); ++t )
        GUCEF_DELETE m_tracks[ t ];
}

/*-------------------------------------------------------------------------*/

Int32
COgreNextMorphPlayer::CTargets::FindTarget( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t t=0; t<m_names.size(); ++t )
        if ( m_names[ t ] == name )
            return (Int32) t;
    return -1;
}

/*-------------------------------------------------------------------------*/

const COgreNextMorphPlayer::CTrack*
COgreNextMorphPlayer::CTargets::FindTrack( const CORE::CString& clipName ) const
{GUCEF_TRACE;

    for ( size_t t=0; t<m_tracks.size(); ++t )
        if ( m_tracks[ t ]->GetClipName() == clipName )
            return m_tracks[ t ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

COgreNextMorphPlayer::CNode::CNode( const CORE::CString& name, const CTargets& targets )
    : m_name( name )
    , m_targets( targets )
    , m_track( GUCEF_NULL )
    , m_time( 0.0f )
    , m_weights( targets.GetRestWeights() )
    , m_sampled( targets.GetRestWeights() )
    , m_poseSubItems()
    , m_poseIndices()
    , m_poseTargets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
COgreNextMorphPlayer::CNode::AddItem( Ogre::Item& item )
{GUCEF_TRACE;

    const size_t before = m_poseSubItems.size();
    const CORE::CString::StringVector& names = m_targets.GetNames();
    for ( size_t s=0; s<item.getNumSubItems(); ++s )
    {
        Ogre::SubItem* subItem = item.getSubItem( s );
        const size_t poseCount = subItem->getNumPoses();
        for ( size_t t=0; t<names.size() && poseCount > 0; ++t )
        {
            // a target without an offset in the sub mesh, and one after the last pose a sub mesh can have, has no pose in it
            const size_t pose = subItem->getSubMesh()->getPoseIndex( names[ t ].STL_String() );
            if ( pose >= poseCount )
                continue;
            m_poseSubItems.push_back( subItem );
            m_poseIndices.push_back( (UInt32) pose );
            m_poseTargets.push_back( (UInt32) t );
        }
    }
    ShowWeights();
    return m_poseSubItems.size() > before;
}

/*-------------------------------------------------------------------------*/

void
COgreNextMorphPlayer::CNode::ShowWeights( void )
{GUCEF_TRACE;

    for ( size_t p=0; p<m_poseSubItems.size(); ++p )
        m_poseSubItems[ p ]->setPoseWeight( (size_t) m_poseIndices[ p ], m_weights[ m_poseTargets[ p ] ] );
}

/*-------------------------------------------------------------------------*/

void
COgreNextMorphPlayer::CNode::SetWeight( size_t target, Float32 weight )
{GUCEF_TRACE;

    m_weights[ target ] = weight;
    ShowWeights();
}

/*-------------------------------------------------------------------------*/

void
COgreNextMorphPlayer::CNode::Play( const CTrack* track )
{GUCEF_TRACE;

    m_track = track;
    m_time = 0.0f;
    const GUCEF::vector< Float32 >& rest = m_targets.GetRestWeights();
    for ( size_t t=0; t<rest.size(); ++t )
        m_weights[ t ] = rest[ t ];
    if ( GUCEF_NULL != m_track )
        m_track->Sample( 0.0f, m_weights );
    ShowWeights();
}

/*-------------------------------------------------------------------------*/

void
COgreNextMorphPlayer::CNode::Sample( const CTrack& track, Float32 time, Float32 influence )
{GUCEF_TRACE;

    m_track = GUCEF_NULL;
    const Float32 length = track.GetLength();
    if ( track.IsLooping() && length > 0.0f && ( time < 0.0f || time > length ) )
    {
        time = fmodf( time, length );
        time = time < 0.0f ? time + length : time;
    }
    else
        time = time < 0.0f ? 0.0f : ( time > length ? length : time );

    // a clip without keys keeps the weights at rest
    const GUCEF::vector< Float32 >& rest = m_targets.GetRestWeights();
    for ( size_t t=0; t<rest.size(); ++t )
        m_sampled[ t ] = rest[ t ];
    track.Sample( time, m_sampled );
    const Float32 part = influence < 0.0f ? 0.0f : ( influence > 1.0f ? 1.0f : influence );
    for ( size_t t=0; t<m_weights.size(); ++t )
        m_weights[ t ] = part >= 1.0f ? m_sampled[ t ] : m_weights[ t ] + ( m_sampled[ t ] - m_weights[ t ] ) * part;
    ShowWeights();
}

/*-------------------------------------------------------------------------*/

void
COgreNextMorphPlayer::CNode::Update( Float32 deltaSeconds )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_track )
        return;
    const Float32 length = m_track->GetLength();
    m_time += deltaSeconds;
    bool ended = false;
    if ( m_time >= length )
    {
        if ( m_track->IsLooping() && length > 0.0f )
            m_time = fmodf( m_time, length );
        else
        {
            m_time = length;
            ended = true;
        }
    }
    m_track->Sample( m_time, m_weights );
    ShowWeights();
    if ( ended )
        m_track = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

COgreNextMorphPlayer::COgreNextMorphPlayer( void )
    : m_targets()
    , m_nodes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextMorphPlayer::~COgreNextMorphPlayer()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

const COgreNextMorphPlayer::CTargets*
COgreNextMorphPlayer::GetTargets( const CORE::CDataNode& morph )
{GUCEF_TRACE;

    // the instances of a prefab are added one after the other
    for ( size_t t=m_targets.size(); t>0; --t )
        if ( m_targets[ t-1 ]->GetSource() == &morph )
            return m_targets[ t-1 ];
    m_targets.push_back( GUCEF_NEW CTargets( morph ) );
    return m_targets.back();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextMorphPlayer::AddNode( const CORE::CString& nodeName, const TItemVector& items, const CORE::CDataNode& morph, CORE::CString& problem )
{GUCEF_TRACE;

    const CTargets* targets = GetTargets( morph );
    CNode* node = GUCEF_NEW CNode( nodeName, *targets );
    bool hasPoses = false;
    for ( size_t i=0; i<items.size(); ++i )
        if ( GUCEF_NULL != items[ i ] )
            hasPoses = node->AddItem( *items[ i ] ) || hasPoses;
    if ( !hasPoses )
    {
        problem = items.empty() ? CORE::CString( "it has no item" ) : CORE::CString( "its mesh has none of the poses" );
        GUCEF_DELETE node;
        return false;
    }
    m_nodes.push_back( node );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextMorphPlayer::Clear( void )
{GUCEF_TRACE;

    for ( size_t n=0; n<m_nodes.size(); ++n )
        GUCEF_DELETE m_nodes[ n ];
    m_nodes.clear();
    for ( size_t t=0; t<m_targets.size(); ++t )
        GUCEF_DELETE m_targets[ t ];
    m_targets.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextMorphPlayer::GetNodeCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_nodes.size();
}

/*-------------------------------------------------------------------------*/

void
COgreNextMorphPlayer::GetClipNames( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    for ( size_t t=0; t<m_targets.size(); ++t )
    {
        const GUCEF::vector< CTrack* >& tracks = m_targets[ t ]->GetTracks();
        for ( size_t i=0; i<tracks.size(); ++i )
        {
            bool known = false;
            for ( size_t n=0; n<names.size() && !known; ++n )
                known = names[ n ] == tracks[ i ]->GetClipName();
            if ( !known )
                names.push_back( tracks[ i ]->GetClipName() );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreNextMorphPlayer::Play( const CORE::CString& clipName )
{GUCEF_TRACE;

    bool found = false;
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        const CTrack* track = m_nodes[ n ]->GetTargets().FindTrack( clipName );
        if ( GUCEF_NULL == track )
            continue;
        m_nodes[ n ]->Play( track );
        found = true;
    }
    return found;
}

/*-------------------------------------------------------------------------*/

void
COgreNextMorphPlayer::Stop( void )
{GUCEF_TRACE;

    for ( size_t n=0; n<m_nodes.size(); ++n )
        m_nodes[ n ]->Play( GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextMorphPlayer::IsPlaying( void ) const
{GUCEF_TRACE;

    for ( size_t n=0; n<m_nodes.size(); ++n )
        if ( GUCEF_NULL != m_nodes[ n ]->GetTrack() )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextMorphPlayer::Sample( const CORE::CString& clipName, Float32 time, Float32 influence )
{GUCEF_TRACE;

    bool found = false;
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        const CTrack* track = m_nodes[ n ]->GetTargets().FindTrack( clipName );
        if ( GUCEF_NULL == track )
            continue;
        m_nodes[ n ]->Sample( *track, time, influence );
        found = true;
    }
    return found;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextMorphPlayer::GetTargetNames( const CORE::CString& nodeName, CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        if ( nodeName != m_nodes[ n ]->GetName() )
            continue;
        names = m_nodes[ n ]->GetTargets().GetNames();
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextMorphPlayer::SetWeight( const CORE::CString& nodeName, const CORE::CString& targetName, Float32 weight )
{GUCEF_TRACE;

    bool found = false;
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        const Int32 target = nodeName == m_nodes[ n ]->GetName() ? m_nodes[ n ]->GetTargets().FindTarget( targetName ) : -1;
        if ( target < 0 )
            continue;
        m_nodes[ n ]->SetWeight( (size_t) target, weight );
        found = true;
    }
    return found;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextMorphPlayer::GetWeight( const CORE::CString& nodeName, const CORE::CString& targetName, Float32& weight ) const
{GUCEF_TRACE;

    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        const Int32 target = nodeName == m_nodes[ n ]->GetName() ? m_nodes[ n ]->GetTargets().FindTarget( targetName ) : -1;
        if ( target < 0 )
            continue;
        weight = m_nodes[ n ]->GetWeight( (size_t) target );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
COgreNextMorphPlayer::Update( Float32 deltaSeconds )
{GUCEF_TRACE;

    for ( size_t n=0; n<m_nodes.size(); ++n )
        m_nodes[ n ]->Update( deltaSeconds );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
