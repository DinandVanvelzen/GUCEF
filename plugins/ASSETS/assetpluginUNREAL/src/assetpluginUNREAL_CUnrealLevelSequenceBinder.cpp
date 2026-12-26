/*
 *  assetpluginUNREAL: Binds the objects of a level sequence to the nodes of the level that is being converted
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCEBINDER_H
#include "assetpluginUNREAL_CUnrealLevelSequenceBinder.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCEBINDER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEVELSEQUENCEBINDER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The text without the "UEDPIE_<n>_" prefixes of play in editor sessions */
static CORE::CString
WithoutPlayInEditorPrefix( const CORE::CString& text )
{GUCEF_TRACE;

    static const char prefix[] = "UEDPIE_";
    const UInt32 prefixLength = (UInt32) sizeof( prefix ) - 1;
    CORE::CString out;
    UInt32 i = 0;
    while ( i < text.Length() )
    {
        if ( i + prefixLength < text.Length() && text.SubstrFromRange( i, i + prefixLength ) == prefix )
        {
            UInt32 j = i + prefixLength;
            while ( j < text.Length() && text[ j ] >= '0' && text[ j ] <= '9' )
                ++j;
            if ( j > i + prefixLength && j < text.Length() && '_' == text[ j ] )
            {
                i = j + 1;
                continue;
            }
        }
        out += text.SubstrFromRange( i, i + 1 );
        ++i;
    }
    return out;
}

/*-------------------------------------------------------------------------*/

/** The index of the last occurrence of the character, -1 when there is none */
static Int32
LastIndexOf( const CORE::CString& text, char c )
{GUCEF_TRACE;

    for ( Int32 i=(Int32) text.Length() - 1; i>=0; --i )
        if ( text[ (UInt32) i ] == c )
            return i;
    return -1;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
WithoutGenVariable( const CORE::CString& name )
{GUCEF_TRACE;

    static const char suffix[] = "_GEN_VARIABLE";
    const UInt32 length = (UInt32) sizeof( suffix ) - 1;
    if ( name.Length() > length && name.SubstrFromRange( name.Length() - length, name.Length() ) == suffix )
        return name.SubstrFromRange( 0, name.Length() - length );
    return name;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealLevelSequenceBinder::CUnrealLevelSequenceBinder( void )
    : m_scene( GUCEF_NULL )
    , m_persistentWorld()
    , m_worlds()
    , m_components()
    , m_overrides()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealLevelSequenceBinder::~CUnrealLevelSequenceBinder()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUnrealLevelSequenceBinder::SetScene( const ASSETCONVERTER::CAssetScene* scene )
{GUCEF_TRACE;

    m_scene = scene;
}

/*-------------------------------------------------------------------------*/

void
CUnrealLevelSequenceBinder::AddWorld( const CORE::CString& worldPath )
{GUCEF_TRACE;

    const CORE::CString package = WorldPackageOf( worldPath );
    if ( m_worlds.empty() )
        m_persistentWorld = package;
    if ( m_worlds.find( package ) == m_worlds.end() )
        m_worlds[ package ] = TActorMap();
}

/*-------------------------------------------------------------------------*/

void
CUnrealLevelSequenceBinder::AddActor( const CORE::CString& worldPath, const CORE::CString& exportName, UInt32 node )
{GUCEF_TRACE;

    AddWorld( worldPath );
    m_worlds[ WorldPackageOf( worldPath ) ][ exportName ].push_back( node );
}

/*-------------------------------------------------------------------------*/

void
CUnrealLevelSequenceBinder::AddComponent( UInt32 actorNode, const CORE::CString& componentName, UInt32 node )
{GUCEF_TRACE;

    m_components[ actorNode ][ componentName ] = node;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealLevelSequenceBinder::WorldPackageOf( const CORE::CString& objectPath )
{GUCEF_TRACE;

    const CORE::CString path = WithoutPlayInEditorPrefix( objectPath );
    const Int32 colon = path.HasChar( ':' );
    const CORE::CString head = colon >= 0 ? path.SubstrFromRange( 0, (UInt32) colon ) : path;
    if ( head.IsNULLOrEmpty() || head.HasSubstr( "PersistentLevel" ) >= 0 )
        return CORE::CString();
    if ( colon < 0 && head.HasChar( '/' ) < 0 )
        return CORE::CString();
    const Int32 dot = LastIndexOf( head, '.' );
    return dot > LastIndexOf( head, '/' ) ? head.SubstrFromRange( 0, (UInt32) dot ) : head;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealLevelSequenceBinder::ActorNameOf( const CORE::CString& objectPath )
{GUCEF_TRACE;

    const CORE::CString path = WithoutPlayInEditorPrefix( objectPath );
    static const char level[] = "PersistentLevel.";
    const Int32 at = path.HasSubstr( "PersistentLevel." );
    CORE::CString tail = path;
    if ( at >= 0 )
        tail = path.SubstrFromRange( (UInt32) at + (UInt32) sizeof( level ) - 1, path.Length() );
    else
    {
        const Int32 cut = LastIndexOf( path, '.' );
        const Int32 colon = LastIndexOf( path, ':' );
        const Int32 last = cut > colon ? cut : colon;
        if ( last >= 0 )
            tail = path.SubstrFromRange( (UInt32) last + 1, path.Length() );
    }
    // an object below the actor ("Actor.Component") names the actor
    const Int32 dot = tail.HasChar( '.' );
    return dot >= 0 ? tail.SubstrFromRange( 0, (UInt32) dot ) : tail;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealLevelSequenceBinder::BindActor( const CORE::CString& objectPath, GUCEF::vector< UInt32 >& nodes )
{GUCEF_TRACE;

    const CORE::CString package = WorldPackageOf( objectPath );
    const CORE::CString actor = ActorNameOf( objectPath );
    if ( actor.IsNULLOrEmpty() )
        return false;

    const size_t before = nodes.size();
    if ( !package.IsNULLOrEmpty() )
    {
        TWorldMap::const_iterator world = m_worlds.find( package );
        if ( world == m_worlds.end() )
            return false;
        TActorMap::const_iterator found = (*world).second.find( actor );
        if ( found != (*world).second.end() )
            nodes.insert( nodes.end(), (*found).second.begin(), (*found).second.end() );
        return nodes.size() > before;
    }

    // relative to the persistent world, then to any world that holds an actor of this name
    TWorldMap::const_iterator persistent = m_worlds.find( m_persistentWorld );
    if ( persistent != m_worlds.end() )
    {
        TActorMap::const_iterator found = (*persistent).second.find( actor );
        if ( found != (*persistent).second.end() )
        {
            nodes.insert( nodes.end(), (*found).second.begin(), (*found).second.end() );
            return true;
        }
    }
    for ( TWorldMap::const_iterator w = m_worlds.begin(); w != m_worlds.end(); ++w )
    {
        TActorMap::const_iterator found = (*w).second.find( actor );
        if ( found != (*w).second.end() )
            nodes.insert( nodes.end(), (*found).second.begin(), (*found).second.end() );
    }
    return nodes.size() > before;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealLevelSequenceBinder::BindComponent( UInt32 actorNode, const CORE::CString& componentName, UInt32& node )
{GUCEF_TRACE;

    const CORE::CString name = WithoutGenVariable( componentName );
    TComponentsOfActorMap::const_iterator actor = m_components.find( actorNode );
    if ( actor != m_components.end() )
    {
        TComponentMap::const_iterator found = (*actor).second.find( name );
        if ( found == (*actor).second.end() )
            found = (*actor).second.find( componentName );
        if ( found != (*actor).second.end() )
        {
            node = (*found).second;
            return true;
        }
    }
    if ( GUCEF_NULL == m_scene || actorNode >= m_scene->m_nodes.size() )
        return false;

    // the nodes below the actor, the first one by the name (the clone of a Blueprint holds its components by the name of their variable)
    GUCEF::vector< UInt32 > open;
    open.push_back( actorNode );
    while ( !open.empty() )
    {
        const UInt32 current = open.back();
        open.pop_back();
        const ASSETCONVERTER::CAssetNode::TUInt32Vector& children = m_scene->m_nodes[ current ].children;
        for ( size_t c=0; c<children.size(); ++c )
        {
            if ( children[ c ] >= m_scene->m_nodes.size() )
                continue;
            if ( WithoutGenVariable( m_scene->m_nodes[ children[ c ] ].name ) == name )
            {
                node = children[ c ];
                return true;
            }
            open.push_back( children[ c ] );
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealLevelSequenceBinder::BindOverride( const CORE::CString& bindingGuid, GUCEF::vector< UInt32 >& nodes, bool& replacesDefault )
{GUCEF_TRACE;

    bool any = false;
    replacesDefault = false;
    for ( size_t o=0; o<m_overrides.size(); ++o )
    {
        if ( m_overrides[ o ].bindingGuid != bindingGuid )
            continue;
        if ( BindActor( m_overrides[ o ].objectPath, nodes ) )
        {
            any = true;
            replacesDefault = replacesDefault || m_overrides[ o ].replacesDefault;
        }
    }
    return any;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealLevelSequenceBinder::ReadBindingOverrides( const CORE::CDataNode& overrideProperties, const CUnrealPackage& package )
{GUCEF_TRACE;

    const CUnrealObjectProperties props( overrideProperties );
    const CORE::CString base = props.Has( "BindingOverrides/BindingData" ) ? "BindingOverrides/BindingData" : "BindingData";
    UInt32 read = 0;
    const UInt32 count = props.GetCount( base );
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString entry = base + "/" + CORE::UInt32ToString( i );
        SOverride item;
        item.bindingGuid = props.GetString( entry + "/ObjectBindingId/Guid" );
        item.replacesDefault = props.GetBool( entry + "/bOverridesDefault", false );

        // the target: an actor of the level package that holds the actor, or an object path of another package
        const CORE::CDataNode* target = props.Find( entry + "/Object" );
        if ( GUCEF_NULL != target )
        {
            const CORE::CString text = props.GetString( entry + "/Object" );
            const Int32 index = target->GetValue().AsInt32( 0, true );
            if ( index > 0 && (size_t) index <= package.GetExports().size() && CORE::UInt32ToString( (UInt32) index ) == text )
                item.objectPath = package.GetExports()[ (size_t) index - 1 ].objectName;
            else
                item.objectPath = text;
        }
        if ( item.bindingGuid.IsNULLOrEmpty() || item.objectPath.IsNULLOrEmpty() || "None" == item.objectPath )
            continue;
        m_overrides.push_back( item );
        ++read;
    }
    return read;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealLevelSequenceBinder::ReadPlaybackSettings( const CORE::CDataNode& actorProperties, ASSETCONVERTER::CAssetSequence& sequence )
{GUCEF_TRACE;

    const CUnrealObjectProperties props( actorProperties );
    const bool hasSettings = props.Has( "PlaybackSettings" );
    if ( !hasSettings && !props.Has( "bAutoPlay" ) )
        return false;

    if ( hasSettings )
    {
        sequence.m_autoPlay = props.GetBool( "PlaybackSettings/bAutoPlay", sequence.m_autoPlay );
        if ( props.Has( "PlaybackSettings/LoopCount/Value" ) )
            sequence.m_loopCount = props.GetInt32( "PlaybackSettings/LoopCount/Value", sequence.m_loopCount );
        else
        if ( props.Has( "PlaybackSettings/LoopCount" ) )
            sequence.m_loopCount = props.GetInt32( "PlaybackSettings/LoopCount", sequence.m_loopCount );
        sequence.m_playRate = (Float32) props.GetDouble( "PlaybackSettings/PlayRate", sequence.m_playRate );
        sequence.m_startTime = (Float32) props.GetDouble( "PlaybackSettings/StartTime", sequence.m_startTime );
        sequence.m_randomStartTime = props.GetBool( "PlaybackSettings/bRandomStartTime", sequence.m_randomStartTime );
        sequence.m_restoreState = props.GetBool( "PlaybackSettings/bRestoreState", sequence.m_restoreState );
        sequence.m_disableCameraCuts = props.GetBool( "PlaybackSettings/bDisableCameraCuts", sequence.m_disableCameraCuts );
        sequence.m_pauseAtEnd = props.GetBool( "PlaybackSettings/bPauseAtEnd", sequence.m_pauseAtEnd );
    }
    if ( props.Has( "bAutoPlay" ) )
        sequence.m_autoPlay = props.GetBool( "bAutoPlay", sequence.m_autoPlay );
    return true;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
