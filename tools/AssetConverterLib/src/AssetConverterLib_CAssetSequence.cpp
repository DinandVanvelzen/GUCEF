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
    : name()
    , node( -1 )
    , animation( -1 )
    , start( 0.0f )
    , end( 0.0f )
    , frameRate( 30.0f )
    , autoPlay( false )
    , loopCount( 0 )
    , playRate( 1.0f )
    , startTime( 0.0f )
    , randomStartTime( false )
    , restoreState( false )
    , disableCameraCuts( false )
    , pauseAtEnd( false )
    , properties()
    , materials()
    , cameraCuts()
    , events()
    , audio()
    , clips()
    , subSequences()
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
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

    const Int32 actor = RemapReference( oldToNew, node );
    node = actor < 0 ? -1 : actor;

    // a track of a removed node goes; a reference to no node stays as it is
    TPropertyTrackVector tracks;
    for ( size_t t=0; t<properties.size(); ++t )
    {
        const Int32 mapped = RemapReference( oldToNew, properties[ t ].node );
        if ( -2 == mapped )
            continue;
        tracks.push_back( properties[ t ] );
        tracks.back().node = mapped;
    }
    properties = tracks;

    // a cut to a removed camera goes: the camera before it stays on
    TCameraCutVector cuts;
    for ( size_t c=0; c<cameraCuts.size(); ++c )
    {
        const Int32 mapped = RemapReference( oldToNew, cameraCuts[ c ].cameraNode );
        if ( -2 == mapped )
            continue;
        cuts.push_back( cameraCuts[ c ] );
        cuts.back().cameraNode = mapped;
    }
    cameraCuts = cuts;

    // an event keeps firing without its node
    for ( size_t e=0; e<events.size(); ++e )
    {
        const Int32 mapped = RemapReference( oldToNew, events[ e ].node );
        events[ e ].node = mapped < 0 ? -1 : mapped;
    }

    TAudioVector sounds;
    for ( size_t a=0; a<audio.size(); ++a )
    {
        const Int32 mapped = RemapReference( oldToNew, audio[ a ].node );
        if ( -2 == mapped )
            continue;
        sounds.push_back( audio[ a ] );
        sounds.back().node = mapped;
    }
    audio = sounds;

    TClipVector kept;
    for ( size_t c=0; c<clips.size(); ++c )
    {
        const Int32 mapped = RemapReference( oldToNew, clips[ c ].node );
        if ( -2 == mapped )
            continue;
        kept.push_back( clips[ c ] );
        kept.back().node = mapped;
    }
    clips = kept;
}

/*-------------------------------------------------------------------------*/

void
CAssetSequence::RemapMaterials( const GUCEF::vector< Int32 >& oldToNew )
{GUCEF_TRACE;

    TMaterialTrackVector tracks;
    for ( size_t t=0; t<materials.size(); ++t )
    {
        const Int32 mapped = RemapReference( oldToNew, materials[ t ].material );
        if ( -2 == mapped )
            continue;
        tracks.push_back( materials[ t ] );
        tracks.back().material = mapped;
    }
    materials = tracks;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSequence::HasTrackOfMaterial( UInt32 material ) const
{GUCEF_TRACE;

    for ( size_t t=0; t<materials.size(); ++t )
        if ( materials[ t ].material == (Int32) material )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CAssetSequence::ScaleDistances( Float32 scale )
{GUCEF_TRACE;

    for ( size_t t=0; t<properties.size(); ++t )
    {
        if ( properties[ t ].property.Equals( "focusDistance", false ) )
            ScaleKeys( properties[ t ].keys, scale );
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetSequence::Serialize( CORE::CDataNode& dataNode ) const
{GUCEF_TRACE;

    dataNode.SetAttribute( "name", name );
    dataNode.SetAttribute( "node", node );
    dataNode.SetAttribute( "animation", animation );
    dataNode.SetAttribute( "start", start );
    dataNode.SetAttribute( "end", end );
    dataNode.SetAttribute( "frameRate", frameRate );
    dataNode.SetAttribute( "autoPlay", autoPlay );
    dataNode.SetAttribute( "loopCount", loopCount );
    dataNode.SetAttribute( "playRate", playRate );
    dataNode.SetAttribute( "startTime", startTime );
    dataNode.SetAttribute( "randomStartTime", randomStartTime );
    dataNode.SetAttribute( "restoreState", restoreState );
    dataNode.SetAttribute( "disableCameraCuts", disableCameraCuts );
    dataNode.SetAttribute( "pauseAtEnd", pauseAtEnd );

    if ( !properties.empty() )
    {
        CORE::CDataNode* list = dataNode.AddChild( "properties", GUCEF_DATATYPE_ARRAY );
        for ( size_t t=0; t<properties.size(); ++t )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "node", properties[ t ].node );
            entry->SetAttribute( "property", properties[ t ].property );
            WriteKeys( *entry, "keys", properties[ t ].keys );
        }
    }

    if ( !materials.empty() )
    {
        CORE::CDataNode* list = dataNode.AddChild( "materials", GUCEF_DATATYPE_ARRAY );
        for ( size_t t=0; t<materials.size(); ++t )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "material", materials[ t ].material );
            entry->SetAttribute( "collection", materials[ t ].collection );
            entry->SetAttribute( "parameter", materials[ t ].parameter );
            entry->SetAttribute( "component", materials[ t ].component );
            WriteKeys( *entry, "keys", materials[ t ].keys );
        }
    }

    if ( !cameraCuts.empty() )
    {
        CORE::CDataNode* list = dataNode.AddChild( "cameraCuts", GUCEF_DATATYPE_ARRAY );
        for ( size_t c=0; c<cameraCuts.size(); ++c )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "time", cameraCuts[ c ].time );
            entry->SetAttribute( "cameraNode", cameraCuts[ c ].cameraNode );
        }
    }

    if ( !events.empty() )
    {
        CORE::CDataNode* list = dataNode.AddChild( "events", GUCEF_DATATYPE_ARRAY );
        for ( size_t e=0; e<events.size(); ++e )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "time", events[ e ].time );
            entry->SetAttribute( "endTime", events[ e ].endTime );
            entry->SetAttribute( "name", events[ e ].name );
            entry->SetAttribute( "node", events[ e ].node );
            entry->SetAttribute( "forwards", events[ e ].forwards );
            entry->SetAttribute( "backwards", events[ e ].backwards );
            WriteExtras( *entry, "payload", events[ e ].payload );
        }
    }

    if ( !audio.empty() )
    {
        CORE::CDataNode* list = dataNode.AddChild( "audio", GUCEF_DATATYPE_ARRAY );
        for ( size_t a=0; a<audio.size(); ++a )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "start", audio[ a ].start );
            entry->SetAttribute( "end", audio[ a ].end );
            entry->SetAttribute( "offset", audio[ a ].offset );
            entry->SetAttribute( "node", audio[ a ].node );
            entry->SetAttribute( "audioEffect", audio[ a ].audioEffect );
            if ( !audio[ a ].volume.empty() )
                WriteKeys( *entry, "volume", audio[ a ].volume );
            if ( !audio[ a ].pitch.empty() )
                WriteKeys( *entry, "pitch", audio[ a ].pitch );
        }
    }

    if ( !clips.empty() )
    {
        CORE::CDataNode* list = dataNode.AddChild( "clips", GUCEF_DATATYPE_ARRAY );
        for ( size_t c=0; c<clips.size(); ++c )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "start", clips[ c ].start );
            entry->SetAttribute( "end", clips[ c ].end );
            entry->SetAttribute( "offset", clips[ c ].offset );
            entry->SetAttribute( "playRate", clips[ c ].playRate );
            entry->SetAttribute( "reverse", clips[ c ].reverse );
            entry->SetAttribute( "node", clips[ c ].node );
            entry->SetAttribute( "clip", clips[ c ].clip );
        }
    }

    if ( !subSequences.empty() )
    {
        CORE::CDataNode* list = dataNode.AddChild( "subSequences", GUCEF_DATATYPE_ARRAY );
        for ( size_t s=0; s<subSequences.size(); ++s )
        {
            CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "start", subSequences[ s ].start );
            entry->SetAttribute( "end", subSequences[ s ].end );
            entry->SetAttribute( "offset", subSequences[ s ].offset );
            entry->SetAttribute( "timeScale", subSequences[ s ].timeScale );
            entry->SetAttribute( "sequence", subSequences[ s ].sequence );
            entry->SetAttribute( "source", subSequences[ s ].source );
        }
    }

    WriteExtras( dataNode, "extras", extras );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetSequence::Deserialize( const CORE::CDataNode& dataNode )
{GUCEF_TRACE;

    const CAssetSequence defaults;
    *this = defaults;
    bool ok = true;

    name = dataNode.GetAttributeValueOrChildValueByName( "name" ).AsString();
    node = dataNode.GetAttributeValueOrChildValueByName( "node" ).AsInt32( defaults.node );
    animation = dataNode.GetAttributeValueOrChildValueByName( "animation" ).AsInt32( defaults.animation );
    start = dataNode.GetAttributeValueOrChildValueByName( "start" ).AsFloat32( defaults.start );
    end = dataNode.GetAttributeValueOrChildValueByName( "end" ).AsFloat32( defaults.end );
    frameRate = dataNode.GetAttributeValueOrChildValueByName( "frameRate" ).AsFloat32( defaults.frameRate );
    autoPlay = dataNode.GetAttributeValueOrChildValueByName( "autoPlay" ).AsBool( defaults.autoPlay );
    loopCount = dataNode.GetAttributeValueOrChildValueByName( "loopCount" ).AsInt32( defaults.loopCount );
    playRate = dataNode.GetAttributeValueOrChildValueByName( "playRate" ).AsFloat32( defaults.playRate );
    startTime = dataNode.GetAttributeValueOrChildValueByName( "startTime" ).AsFloat32( defaults.startTime );
    randomStartTime = dataNode.GetAttributeValueOrChildValueByName( "randomStartTime" ).AsBool( defaults.randomStartTime );
    restoreState = dataNode.GetAttributeValueOrChildValueByName( "restoreState" ).AsBool( defaults.restoreState );
    disableCameraCuts = dataNode.GetAttributeValueOrChildValueByName( "disableCameraCuts" ).AsBool( defaults.disableCameraCuts );
    pauseAtEnd = dataNode.GetAttributeValueOrChildValueByName( "pauseAtEnd" ).AsBool( defaults.pauseAtEnd );

    const CORE::CDataNode* list = dataNode.FindChild( "properties" );
    if ( GUCEF_NULL != list )
    {
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            SPropertyTrack track;
            track.node = entry->GetAttributeValueOrChildValueByName( "node" ).AsInt32( -1 );
            track.property = entry->GetAttributeValueOrChildValueByName( "property" ).AsString();
            ok = ReadKeys( *entry, "keys", track.keys ) && ok;
            properties.push_back( track );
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
            materials.push_back( track );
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
            cameraCuts.push_back( cut );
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
            events.push_back( event );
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
            audio.push_back( sound );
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
            clips.push_back( clip );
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
            subSequences.push_back( sub );
        }
    }

    const CORE::CDataNode* source = dataNode.FindChild( "extras" );
    if ( GUCEF_NULL != source )
    {
        extras = *source;
        extras.SetName( "extras" );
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
