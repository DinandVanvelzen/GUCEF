/*
 *  AssetConverterLib: A sequence of a scene: property tracks, camera cuts, events, audio, clips and sub sequences over time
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

#ifndef ASSETCONVERTERLIB_CASSETSEQUENCE_H
#include "AssetConverterLib_CAssetSequence.h"
#define ASSETCONVERTERLIB_CASSETSEQUENCE_H
#endif /* ASSETCONVERTERLIB_CASSETSEQUENCE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetSequence::SKey::SKey( void )
    : time( 0.0f )
    , value( 0.0f )
    , inTangent( 0.0f )
    , outTangent( 0.0f )
    , interpolation( INTERPOLATION_LINEAR )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSequence::SPropertyTrack::SPropertyTrack( void )
    : node( -1 )
    , property()
    , keys()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSequence::SMaterialTrack::SMaterialTrack( void )
    : material( -1 )
    , collection()
    , parameter()
    , component( 0 )
    , keys()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSequence::SCameraCut::SCameraCut( void )
    : time( 0.0f )
    , cameraNode( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSequence::SEvent::SEvent( void )
    : time( 0.0f )
    , endTime( 0.0f )
    , name()
    , payload( "payload", GUCEF_DATATYPE_OBJECT )
    , node( -1 )
    , forwards( true )
    , backwards( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSequence::SAudio::SAudio( void )
    : start( 0.0f )
    , end( 0.0f )
    , offset( 0.0f )
    , node( -1 )
    , audioEffect( -1 )
    , volume()
    , pitch()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSequence::SClip::SClip( void )
    : start( 0.0f )
    , end( 0.0f )
    , offset( 0.0f )
    , playRate( 1.0f )
    , reverse( false )
    , node( -1 )
    , clip()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSequence::SSubSequence::SSubSequence( void )
    : start( 0.0f )
    , end( 0.0f )
    , offset( 0.0f )
    , timeScale( 1.0f )
    , sequence( -1 )
    , source()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSequence::CAssetSequence( void )
    : m_name()
    , m_node( -1 )
    , m_animation( -1 )
    , m_start( 0.0f )
    , m_end( 0.0f )
    , m_frameRate( 30.0f )
    , m_autoPlay( false )
    , m_loopCount( 0 )
    , m_playRate( 1.0f )
    , m_startTime( 0.0f )
    , m_randomStartTime( false )
    , m_restoreState( false )
    , m_disableCameraCuts( false )
    , m_pauseAtEnd( false )
    , m_properties()
    , m_materials()
    , m_cameraCuts()
    , m_events()
    , m_audio()
    , m_clips()
    , m_subSequences()
    , m_extras( "extras", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

/** A reference to a node or a material after the removal of some: -1 for none stays, one that is gone gives -2 */
static Int32
RemapReference( const GUCEF::vector< Int32 >& oldToNew, Int32 reference )
{GUCEF_TRACE;

    if ( reference < 0 )
        return -1;
    if ( (size_t) reference >= oldToNew.size() )
        return -2;
    return oldToNew[ reference ] < 0 ? -2 : oldToNew[ reference ];
}

/*-------------------------------------------------------------------------*/

static void
ScaleKeys( CAssetSequence::TKeyVector& keys, Float32 scale )
{GUCEF_TRACE;

    for ( size_t k=0; k<keys.size(); ++k )
    {
        keys[ k ].value *= scale;
        keys[ k ].inTangent *= scale;
        keys[ k ].outTangent *= scale;
    }
}

/*-------------------------------------------------------------------------*/

static void
WriteKeys( CORE::CDataNode& parent, const char* listName, const CAssetSequence::TKeyVector& keys )
{GUCEF_TRACE;

    CORE::CDataNode* list = parent.AddChild( listName, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == list )
        return;
    for ( size_t k=0; k<keys.size(); ++k )
    {
        CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "time", keys[ k ].time );
        entry->SetAttribute( "value", keys[ k ].value );
        entry->SetAttribute( "inTangent", keys[ k ].inTangent );
        entry->SetAttribute( "outTangent", keys[ k ].outTangent );
        entry->SetAttribute( "interpolation", (Int32) keys[ k ].interpolation );
    }
}

/*-------------------------------------------------------------------------*/

static bool
ReadKeys( const CORE::CDataNode& parent, const char* listName, CAssetSequence::TKeyVector& keys )
{GUCEF_TRACE;

    keys.clear();
    const CORE::CDataNode* list = parent.FindChild( listName );
    if ( GUCEF_NULL == list )
        return true;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        CAssetSequence::SKey key;
        key.time = entry->GetAttributeValueOrChildValueByName( "time" ).AsFloat32( 0.0f );
        key.value = entry->GetAttributeValueOrChildValueByName( "value" ).AsFloat32( 0.0f );
        key.inTangent = entry->GetAttributeValueOrChildValueByName( "inTangent" ).AsFloat32( 0.0f );
        key.outTangent = entry->GetAttributeValueOrChildValueByName( "outTangent" ).AsFloat32( 0.0f );
        const Int32 interpolation = entry->GetAttributeValueOrChildValueByName( "interpolation" ).AsInt32( (Int32) CAssetSequence::INTERPOLATION_LINEAR );
        if ( interpolation < (Int32) CAssetSequence::INTERPOLATION_STEP || interpolation > (Int32) CAssetSequence::INTERPOLATION_CUBIC )
            return false;
        key.interpolation = (UInt8) interpolation;
        keys.push_back( key );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static void
WriteExtras( CORE::CDataNode& parent, const char* name, const CORE::CDataNode& source )
{GUCEF_TRACE;

    if ( source.GetAttCount() == 0 && !source.HasChildren() && source.GetValue().IsNULLOrEmpty() )
        return;
    CORE::CDataNode* copy = parent.AddChild( name, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL != copy )
    {
        *copy = source;
        copy->SetName( name );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetSequence::RemapNodes( const GUCEF::vector< Int32 >& oldToNew )
{GUCEF_TRACE;

    const Int32 actor = RemapReference( oldToNew, m_node );
    m_node = actor < 0 ? -1 : actor;

    // a track of a removed node goes; a reference to no node stays as it is
    TPropertyTrackVector tracks;
    for ( size_t t=0; t<m_properties.size(); ++t )
    {
        const Int32 mapped = RemapReference( oldToNew, m_properties[ t ].node );
        if ( -2 == mapped )
            continue;
        tracks.push_back( m_properties[ t ] );
        tracks.back().node = mapped;
    }
    m_properties = tracks;

    // a cut to a removed camera goes: the camera before it stays on
    TCameraCutVector cuts;
    for ( size_t c=0; c<m_cameraCuts.size(); ++c )
    {
        const Int32 mapped = RemapReference( oldToNew, m_cameraCuts[ c ].cameraNode );
        if ( -2 == mapped )
            continue;
        cuts.push_back( m_cameraCuts[ c ] );
        cuts.back().cameraNode = mapped;
    }
    m_cameraCuts = cuts;

    // an event keeps firing without its node
    for ( size_t e=0; e<m_events.size(); ++e )
    {
        const Int32 mapped = RemapReference( oldToNew, m_events[ e ].node );
        m_events[ e ].node = mapped < 0 ? -1 : mapped;
    }

    TAudioVector sounds;
    for ( size_t a=0; a<m_audio.size(); ++a )
    {
        const Int32 mapped = RemapReference( oldToNew, m_audio[ a ].node );
        if ( -2 == mapped )
            continue;
        sounds.push_back( m_audio[ a ] );
        sounds.back().node = mapped;
    }
    m_audio = sounds;

    TClipVector kept;
    for ( size_t c=0; c<m_clips.size(); ++c )
    {
        const Int32 mapped = RemapReference( oldToNew, m_clips[ c ].node );
        if ( -2 == mapped )
            continue;
        kept.push_back( m_clips[ c ] );
        kept.back().node = mapped;
    }
    m_clips = kept;
}

/*-------------------------------------------------------------------------*/

void
CAssetSequence::RemapMaterials( const GUCEF::vector< Int32 >& oldToNew )
{GUCEF_TRACE;

    TMaterialTrackVector tracks;
    for ( size_t t=0; t<m_materials.size(); ++t )
    {
        const Int32 mapped = RemapReference( oldToNew, m_materials[ t ].material );
        if ( -2 == mapped )
            continue;
        tracks.push_back( m_materials[ t ] );
        tracks.back().material = mapped;
    }
    m_materials = tracks;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSequence::HasTrackOfMaterial( UInt32 material ) const
{GUCEF_TRACE;

    for ( size_t t=0; t<m_materials.size(); ++t )
        if ( m_materials[ t ].material == (Int32) material )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CAssetSequence::ScaleDistances( Float32 scale )
{GUCEF_TRACE;

    for ( size_t t=0; t<m_properties.size(); ++t )
    {
        if ( m_properties[ t ].property.Equals( "focusDistance", false ) )
            ScaleKeys( m_properties[ t ].keys, scale );
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetSequence::Serialize( CORE::CDataNode& dataNode ) const
{GUCEF_TRACE;

    dataNode.SetAttribute( "name", m_name );
    dataNode.SetAttribute( "node", m_node );
    dataNode.SetAttribute( "animation", m_animation );
    dataNode.SetAttribute( "start", m_start );
    dataNode.SetAttribute( "end", m_end );
    dataNode.SetAttribute( "frameRate", m_frameRate );
    dataNode.SetAttribute( "autoPlay", m_autoPlay );
    dataNode.SetAttribute( "loopCount", m_loopCount );
    dataNode.SetAttribute( "playRate", m_playRate );
    dataNode.SetAttribute( "startTime", m_startTime );
    dataNode.SetAttribute( "randomStartTime", m_randomStartTime );
    dataNode.SetAttribute( "restoreState", m_restoreState );
    dataNode.SetAttribute( "disableCameraCuts", m_disableCameraCuts );
    dataNode.SetAttribute( "pauseAtEnd", m_pauseAtEnd );

    if ( !m_properties.empty() )
    {
        CORE::CDataNode* list = dataNode.AddChild( "properties", GUCEF_DATATYPE_ARRAY );
        for ( size_t t=0; t<m_properties.size(); ++t )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "node", m_properties[ t ].node );
            entry->SetAttribute( "property", m_properties[ t ].property );
            WriteKeys( *entry, "keys", m_properties[ t ].keys );
        }
    }

    if ( !m_materials.empty() )
    {
        CORE::CDataNode* list = dataNode.AddChild( "materials", GUCEF_DATATYPE_ARRAY );
        for ( size_t t=0; t<m_materials.size(); ++t )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "material", m_materials[ t ].material );
            entry->SetAttribute( "collection", m_materials[ t ].collection );
            entry->SetAttribute( "parameter", m_materials[ t ].parameter );
            entry->SetAttribute( "component", m_materials[ t ].component );
            WriteKeys( *entry, "keys", m_materials[ t ].keys );
        }
    }

    if ( !m_cameraCuts.empty() )
    {
        CORE::CDataNode* list = dataNode.AddChild( "cameraCuts", GUCEF_DATATYPE_ARRAY );
        for ( size_t c=0; c<m_cameraCuts.size(); ++c )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "time", m_cameraCuts[ c ].time );
            entry->SetAttribute( "cameraNode", m_cameraCuts[ c ].cameraNode );
        }
    }

    if ( !m_events.empty() )
    {
        CORE::CDataNode* list = dataNode.AddChild( "events", GUCEF_DATATYPE_ARRAY );
        for ( size_t e=0; e<m_events.size(); ++e )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "time", m_events[ e ].time );
            entry->SetAttribute( "endTime", m_events[ e ].endTime );
            entry->SetAttribute( "name", m_events[ e ].name );
            entry->SetAttribute( "node", m_events[ e ].node );
            entry->SetAttribute( "forwards", m_events[ e ].forwards );
            entry->SetAttribute( "backwards", m_events[ e ].backwards );
            WriteExtras( *entry, "payload", m_events[ e ].payload );
        }
    }

    if ( !m_audio.empty() )
    {
        CORE::CDataNode* list = dataNode.AddChild( "audio", GUCEF_DATATYPE_ARRAY );
        for ( size_t a=0; a<m_audio.size(); ++a )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "start", m_audio[ a ].start );
            entry->SetAttribute( "end", m_audio[ a ].end );
            entry->SetAttribute( "offset", m_audio[ a ].offset );
            entry->SetAttribute( "node", m_audio[ a ].node );
            entry->SetAttribute( "audioEffect", m_audio[ a ].audioEffect );
            if ( !m_audio[ a ].volume.empty() )
                WriteKeys( *entry, "volume", m_audio[ a ].volume );
            if ( !m_audio[ a ].pitch.empty() )
                WriteKeys( *entry, "pitch", m_audio[ a ].pitch );
        }
    }

    if ( !m_clips.empty() )
    {
        CORE::CDataNode* list = dataNode.AddChild( "clips", GUCEF_DATATYPE_ARRAY );
        for ( size_t c=0; c<m_clips.size(); ++c )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "start", m_clips[ c ].start );
            entry->SetAttribute( "end", m_clips[ c ].end );
            entry->SetAttribute( "offset", m_clips[ c ].offset );
            entry->SetAttribute( "playRate", m_clips[ c ].playRate );
            entry->SetAttribute( "reverse", m_clips[ c ].reverse );
            entry->SetAttribute( "node", m_clips[ c ].node );
            entry->SetAttribute( "clip", m_clips[ c ].clip );
        }
    }

    if ( !m_subSequences.empty() )
    {
        CORE::CDataNode* list = dataNode.AddChild( "subSequences", GUCEF_DATATYPE_ARRAY );
        for ( size_t s=0; s<m_subSequences.size(); ++s )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "start", m_subSequences[ s ].start );
            entry->SetAttribute( "end", m_subSequences[ s ].end );
            entry->SetAttribute( "offset", m_subSequences[ s ].offset );
            entry->SetAttribute( "timeScale", m_subSequences[ s ].timeScale );
            entry->SetAttribute( "sequence", m_subSequences[ s ].sequence );
            entry->SetAttribute( "source", m_subSequences[ s ].source );
        }
    }

    WriteExtras( dataNode, "extras", m_extras );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSequence::Deserialize( const CORE::CDataNode& dataNode )
{GUCEF_TRACE;

    const CAssetSequence defaults;
    *this = defaults;
    bool ok = true;

    m_name = dataNode.GetAttributeValueOrChildValueByName( "name" ).AsString();
    m_node = dataNode.GetAttributeValueOrChildValueByName( "node" ).AsInt32( defaults.m_node );
    m_animation = dataNode.GetAttributeValueOrChildValueByName( "animation" ).AsInt32( defaults.m_animation );
    m_start = dataNode.GetAttributeValueOrChildValueByName( "start" ).AsFloat32( defaults.m_start );
    m_end = dataNode.GetAttributeValueOrChildValueByName( "end" ).AsFloat32( defaults.m_end );
    m_frameRate = dataNode.GetAttributeValueOrChildValueByName( "frameRate" ).AsFloat32( defaults.m_frameRate );
    m_autoPlay = dataNode.GetAttributeValueOrChildValueByName( "autoPlay" ).AsBool( defaults.m_autoPlay );
    m_loopCount = dataNode.GetAttributeValueOrChildValueByName( "loopCount" ).AsInt32( defaults.m_loopCount );
    m_playRate = dataNode.GetAttributeValueOrChildValueByName( "playRate" ).AsFloat32( defaults.m_playRate );
    m_startTime = dataNode.GetAttributeValueOrChildValueByName( "startTime" ).AsFloat32( defaults.m_startTime );
    m_randomStartTime = dataNode.GetAttributeValueOrChildValueByName( "randomStartTime" ).AsBool( defaults.m_randomStartTime );
    m_restoreState = dataNode.GetAttributeValueOrChildValueByName( "restoreState" ).AsBool( defaults.m_restoreState );
    m_disableCameraCuts = dataNode.GetAttributeValueOrChildValueByName( "disableCameraCuts" ).AsBool( defaults.m_disableCameraCuts );
    m_pauseAtEnd = dataNode.GetAttributeValueOrChildValueByName( "pauseAtEnd" ).AsBool( defaults.m_pauseAtEnd );

    const CORE::CDataNode* list = dataNode.FindChild( "properties" );
    if ( GUCEF_NULL != list )
    {
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            SPropertyTrack track;
            track.node = entry->GetAttributeValueOrChildValueByName( "node" ).AsInt32( -1 );
            track.property = entry->GetAttributeValueOrChildValueByName( "property" ).AsString();
            ok = ReadKeys( *entry, "keys", track.keys ) && ok;
            m_properties.push_back( track );
        }
    }

    list = dataNode.FindChild( "materials" );
    if ( GUCEF_NULL != list )
    {
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            SMaterialTrack track;
            track.material = entry->GetAttributeValueOrChildValueByName( "material" ).AsInt32( -1 );
            track.collection = entry->GetAttributeValueOrChildValueByName( "collection" ).AsString();
            track.parameter = entry->GetAttributeValueOrChildValueByName( "parameter" ).AsString();
            const Int32 component = entry->GetAttributeValueOrChildValueByName( "component" ).AsInt32( 0 );
            ok = ReadKeys( *entry, "keys", track.keys ) && component >= 0 && component <= 3 && ok;
            track.component = component >= 0 && component <= 3 ? (UInt32) component : 0;
            m_materials.push_back( track );
        }
    }

    list = dataNode.FindChild( "cameraCuts" );
    if ( GUCEF_NULL != list )
    {
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            SCameraCut cut;
            cut.time = entry->GetAttributeValueOrChildValueByName( "time" ).AsFloat32( 0.0f );
            cut.cameraNode = entry->GetAttributeValueOrChildValueByName( "cameraNode" ).AsInt32( -1 );
            m_cameraCuts.push_back( cut );
        }
    }

    list = dataNode.FindChild( "events" );
    if ( GUCEF_NULL != list )
    {
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            SEvent event;
            event.time = entry->GetAttributeValueOrChildValueByName( "time" ).AsFloat32( 0.0f );
            event.endTime = entry->GetAttributeValueOrChildValueByName( "endTime" ).AsFloat32( event.time );
            event.name = entry->GetAttributeValueOrChildValueByName( "name" ).AsString();
            event.node = entry->GetAttributeValueOrChildValueByName( "node" ).AsInt32( -1 );
            event.forwards = entry->GetAttributeValueOrChildValueByName( "forwards" ).AsBool( true );
            event.backwards = entry->GetAttributeValueOrChildValueByName( "backwards" ).AsBool( false );
            const CORE::CDataNode* payload = entry->FindChild( "payload" );
            if ( GUCEF_NULL != payload )
            {
                event.payload = *payload;
                event.payload.SetName( "payload" );
            }
            m_events.push_back( event );
        }
    }

    list = dataNode.FindChild( "audio" );
    if ( GUCEF_NULL != list )
    {
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            SAudio sound;
            sound.start = entry->GetAttributeValueOrChildValueByName( "start" ).AsFloat32( 0.0f );
            sound.end = entry->GetAttributeValueOrChildValueByName( "end" ).AsFloat32( 0.0f );
            sound.offset = entry->GetAttributeValueOrChildValueByName( "offset" ).AsFloat32( 0.0f );
            sound.node = entry->GetAttributeValueOrChildValueByName( "node" ).AsInt32( -1 );
            sound.audioEffect = entry->GetAttributeValueOrChildValueByName( "audioEffect" ).AsInt32( -1 );
            ok = ReadKeys( *entry, "volume", sound.volume ) && ok;
            ok = ReadKeys( *entry, "pitch", sound.pitch ) && ok;
            m_audio.push_back( sound );
        }
    }

    list = dataNode.FindChild( "clips" );
    if ( GUCEF_NULL != list )
    {
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            SClip clip;
            clip.start = entry->GetAttributeValueOrChildValueByName( "start" ).AsFloat32( 0.0f );
            clip.end = entry->GetAttributeValueOrChildValueByName( "end" ).AsFloat32( 0.0f );
            clip.offset = entry->GetAttributeValueOrChildValueByName( "offset" ).AsFloat32( 0.0f );
            clip.playRate = entry->GetAttributeValueOrChildValueByName( "playRate" ).AsFloat32( 1.0f );
            clip.reverse = entry->GetAttributeValueOrChildValueByName( "reverse" ).AsBool( false );
            clip.node = entry->GetAttributeValueOrChildValueByName( "node" ).AsInt32( -1 );
            clip.clip = entry->GetAttributeValueOrChildValueByName( "clip" ).AsString();
            m_clips.push_back( clip );
        }
    }

    list = dataNode.FindChild( "subSequences" );
    if ( GUCEF_NULL != list )
    {
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            SSubSequence sub;
            sub.start = entry->GetAttributeValueOrChildValueByName( "start" ).AsFloat32( 0.0f );
            sub.end = entry->GetAttributeValueOrChildValueByName( "end" ).AsFloat32( 0.0f );
            sub.offset = entry->GetAttributeValueOrChildValueByName( "offset" ).AsFloat32( 0.0f );
            sub.timeScale = entry->GetAttributeValueOrChildValueByName( "timeScale" ).AsFloat32( 1.0f );
            sub.sequence = entry->GetAttributeValueOrChildValueByName( "sequence" ).AsInt32( -1 );
            sub.source = entry->GetAttributeValueOrChildValueByName( "source" ).AsString();
            m_subSequences.push_back( sub );
        }
    }

    const CORE::CDataNode* source = dataNode.FindChild( "extras" );
    if ( GUCEF_NULL != source )
    {
        m_extras = *source;
        m_extras.SetName( "extras" );
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
