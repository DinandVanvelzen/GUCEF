/*
 *  gucefSFX: The cooked form of a level sequence (.gupseq)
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

#ifndef GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#include "gucefSFX_CLevelSequenceDefinition.h"
#define GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#endif /* GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CLevelSequenceDefinition::FormatName = "gupseq";
const UInt32 CLevelSequenceDefinition::FormatVersion;
const char* const CLevelSequenceDefinition::FileExtension = "gupseq";
const char* const CLevelSequenceDefinition::BaseColourFactor = "baseColorFactor";
const char* const CLevelSequenceDefinition::EmissiveFactor = "emissiveFactor";
const char* const CLevelSequenceDefinition::MetallicFactor = "metallicFactor";
const char* const CLevelSequenceDefinition::RoughnessFactor = "roughnessFactor";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CLevelSequenceDefinition::TKeyVector    TKeyVector;

const CORE::CVariant&
GetValue( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    return node.GetAttributeValueOrChildValueByName( name );
}

/*-------------------------------------------------------------------------*/

/** Keys as an array of [ time, value, inTangent, outTangent, interpolation ] arrays */
bool
WriteKeys( CORE::CDataNode& parent, const char* name, const TKeyVector& keys )
{GUCEF_TRACE;

    CORE::CDataNode* list = parent.AddChild( name, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == list )
        return false;
    for ( size_t i=0; i<keys.size(); ++i )
    {
        const CLevelSequenceDefinition::SKey& key = keys[ i ];
        CORE::CDataNode* entry = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == entry ||
             GUCEF_NULL == entry->AddValueAsChild( CORE::CVariant( key.time ) ) ||
             GUCEF_NULL == entry->AddValueAsChild( CORE::CVariant( key.value ) ) ||
             GUCEF_NULL == entry->AddValueAsChild( CORE::CVariant( key.inTangent ) ) ||
             GUCEF_NULL == entry->AddValueAsChild( CORE::CVariant( key.outTangent ) ) ||
             GUCEF_NULL == entry->AddValueAsChild( CORE::CVariant( (UInt32) key.interpolation ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Reads the keys of WriteKeys(); false for a key that is not an array of two to five numbers or an interpolation above 2 */
bool
ReadKeys( const CORE::CDataNode& parent, const char* name, TKeyVector& keys )
{GUCEF_TRACE;

    keys.clear();
    const CORE::CDataNode* list = parent.FindChild( name );
    if ( GUCEF_NULL == list )
        return true;
    for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        Float32 values[ 5 ] = { 0.0f, 0.0f, 0.0f, 0.0f, 1.0f };
        UInt32 count = 0;
        for ( const CORE::CDataNode* value = entry->GetFirstChild(); GUCEF_NULL != value; value = value->GetNext() )
        {
            if ( count < 5 )
                values[ count ] = value->GetValue().AsFloat32( values[ count ] );
            ++count;
        }
        if ( count < 2 || count > 5 || values[ 4 ] < 0.0f || values[ 4 ] > 2.0f )
            return false;
        CLevelSequenceDefinition::SKey key;
        key.time = values[ 0 ];
        key.value = values[ 1 ];
        key.inTangent = values[ 2 ];
        key.outTangent = values[ 3 ];
        key.interpolation = (UInt8) values[ 4 ];
        keys.push_back( key );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode*
AddObject( CORE::CDataNode& list )
{GUCEF_TRACE;

    return list.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
}

/*-------------------------------------------------------------------------*/

/** The data store codec of a ".gupseq.<codec>" path: its last extension; empty when the path ends in the format extension itself */
CORE::CString
GetCodecOfPath( const CORE::CString& path )
{GUCEF_TRACE;

    const CORE::CString extension = CORE::ExtractFileExtention( path );
    if ( extension.Equals( CLevelSequenceDefinition::FileExtension, false ) )
        return CORE::CString::Empty;
    return extension;
}

}

/*-------------------------------------------------------------------------*/

CLevelSequenceDefinition::SKey::SKey( void )
    : time( 0.0f )
    , value( 0.0f )
    , inTangent( 0.0f )
    , outTangent( 0.0f )
    , interpolation( 1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLevelSequenceDefinition::SPropertyTrack::SPropertyTrack( void )
    : node()
    , property()
    , keys()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLevelSequenceDefinition::SMaterialTrack::SMaterialTrack( void )
    : material()
    , collection()
    , parameter()
    , component( 0 )
    , keys()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLevelSequenceDefinition::SCameraCut::SCameraCut( void )
    : time( 0.0f )
    , camera()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLevelSequenceDefinition::SEvent::SEvent( void )
    : time( 0.0f )
    , endTime( 0.0f )
    , name()
    , node()
    , forwards( true )
    , backwards( false )
    , payload( "payload", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLevelSequenceDefinition::SAudio::SAudio( void )
    : start( 0.0f )
    , end( 0.0f )
    , offset( 0.0f )
    , node()
    , effect()
    , volume()
    , pitch()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLevelSequenceDefinition::SClip::SClip( void )
    : start( 0.0f )
    , end( 0.0f )
    , offset( 0.0f )
    , playRate( 1.0f )
    , reverse( false )
    , node()
    , clip()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLevelSequenceDefinition::SSubSequence::SSubSequence( void )
    : start( 0.0f )
    , end( 0.0f )
    , offset( 0.0f )
    , timeScale( 1.0f )
    , file()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLevelSequenceDefinition::CLevelSequenceDefinition( void )
    : CORE::CIDataNodeSerializable()
    , m_name()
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
    , m_animations()
    , m_cameraCuts()
    , m_properties()
    , m_materials()
    , m_events()
    , m_audio()
    , m_clips()
    , m_subSequences()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CLevelSequenceDefinition::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_animations.empty() && m_cameraCuts.empty() && m_properties.empty() && m_materials.empty() && m_events.empty() && m_audio.empty() && m_clips.empty() && m_subSequences.empty();
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequenceDefinition::Serialize( CORE::CDataNode& domRootNode                        ,
                                     const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool ok = domRootNode.SetAttribute( "format", FormatName ) && domRootNode.SetAttribute( "version", FormatVersion );
    ok = ok && domRootNode.SetAttribute( "name", m_name );
    ok = ok && domRootNode.SetAttribute( "start", m_start ) && domRootNode.SetAttribute( "end", m_end ) && domRootNode.SetAttribute( "frameRate", m_frameRate );
    ok = ok && domRootNode.SetAttribute( "autoPlay", m_autoPlay ) && domRootNode.SetAttribute( "loopCount", m_loopCount );
    ok = ok && domRootNode.SetAttribute( "playRate", m_playRate ) && domRootNode.SetAttribute( "startTime", m_startTime );
    ok = ok && domRootNode.SetAttribute( "randomStartTime", m_randomStartTime ) && domRootNode.SetAttribute( "restoreState", m_restoreState );
    ok = ok && domRootNode.SetAttribute( "disableCameraCuts", m_disableCameraCuts ) && domRootNode.SetAttribute( "pauseAtEnd", m_pauseAtEnd );
    if ( !ok )
        return false;

    CORE::CDataNode* list = domRootNode.AddChild( "animations", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_animations.size(); ++i )
        if ( GUCEF_NULL == list->AddValueAsChild( m_animations[ i ] ) )
            return false;

    list = domRootNode.AddChild( "cameraCuts", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_cameraCuts.size(); ++i )
    {
        CORE::CDataNode* entry = AddObject( *list );
        if ( GUCEF_NULL == entry || !entry->SetAttribute( "time", m_cameraCuts[ i ].time ) || !entry->SetAttribute( "camera", m_cameraCuts[ i ].camera ) )
            return false;
    }

    list = domRootNode.AddChild( "properties", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_properties.size(); ++i )
    {
        const SPropertyTrack& track = m_properties[ i ];
        CORE::CDataNode* entry = AddObject( *list );
        if ( GUCEF_NULL == entry || !entry->SetAttribute( "node", track.node ) || !entry->SetAttribute( "property", track.property ) || !WriteKeys( *entry, "keys", track.keys ) )
            return false;
    }

    list = domRootNode.AddChild( "materials", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_materials.size(); ++i )
    {
        const SMaterialTrack& track = m_materials[ i ];
        CORE::CDataNode* entry = AddObject( *list );
        if ( GUCEF_NULL == entry || !entry->SetAttribute( "material", track.material ) || !entry->SetAttribute( "collection", track.collection ) ||
             !entry->SetAttribute( "parameter", track.parameter ) || !entry->SetAttribute( "component", track.component ) || !WriteKeys( *entry, "keys", track.keys ) )
            return false;
    }

    list = domRootNode.AddChild( "events", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_events.size(); ++i )
    {
        const SEvent& event = m_events[ i ];
        CORE::CDataNode* entry = AddObject( *list );
        if ( GUCEF_NULL == entry || !entry->SetAttribute( "time", event.time ) || !entry->SetAttribute( "endTime", event.endTime ) ||
             !entry->SetAttribute( "name", event.name ) || !entry->SetAttribute( "node", event.node ) ||
             !entry->SetAttribute( "forwards", event.forwards ) || !entry->SetAttribute( "backwards", event.backwards ) )
            return false;
        CORE::CDataNode* payload = entry->AddChild( event.payload );
        if ( GUCEF_NULL == payload )
            return false;
        payload->SetName( "payload" );
    }

    list = domRootNode.AddChild( "audio", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_audio.size(); ++i )
    {
        const SAudio& section = m_audio[ i ];
        CORE::CDataNode* entry = AddObject( *list );
        if ( GUCEF_NULL == entry || !entry->SetAttribute( "start", section.start ) || !entry->SetAttribute( "end", section.end ) ||
             !entry->SetAttribute( "offset", section.offset ) || !entry->SetAttribute( "node", section.node ) || !entry->SetAttribute( "effect", section.effect ) ||
             !WriteKeys( *entry, "volume", section.volume ) || !WriteKeys( *entry, "pitch", section.pitch ) )
            return false;
    }

    list = domRootNode.AddChild( "clips", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_clips.size(); ++i )
    {
        const SClip& clip = m_clips[ i ];
        CORE::CDataNode* entry = AddObject( *list );
        if ( GUCEF_NULL == entry || !entry->SetAttribute( "start", clip.start ) || !entry->SetAttribute( "end", clip.end ) ||
             !entry->SetAttribute( "offset", clip.offset ) || !entry->SetAttribute( "playRate", clip.playRate ) || !entry->SetAttribute( "reverse", clip.reverse ) ||
             !entry->SetAttribute( "node", clip.node ) || !entry->SetAttribute( "clip", clip.clip ) )
            return false;
    }

    list = domRootNode.AddChild( "subSequences", GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<m_subSequences.size(); ++i )
    {
        const SSubSequence& sub = m_subSequences[ i ];
        CORE::CDataNode* entry = AddObject( *list );
        if ( GUCEF_NULL == entry || !entry->SetAttribute( "start", sub.start ) || !entry->SetAttribute( "end", sub.end ) ||
             !entry->SetAttribute( "offset", sub.offset ) || !entry->SetAttribute( "timeScale", sub.timeScale ) || !entry->SetAttribute( "file", sub.file ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequenceDefinition::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                       const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    const CORE::CString format = GetValue( domRootNode, "format" ).AsString();
    if ( !format.Equals( FormatName, false ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CLevelSequenceDefinition:Deserialize: the format is \"" << format << "\", not \"" << FormatName << "\"" );
        return false;
    }
    const UInt32 version = GetValue( domRootNode, "version" ).AsUInt32( 0 );
    if ( 0 == version || version > FormatVersion )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CLevelSequenceDefinition:Deserialize: version " << version << " is not read, this reader reads up to version " << FormatVersion );
        return false;
    }

    CLevelSequenceDefinition parsed;
    parsed.m_name = GetValue( domRootNode, "name" ).AsString();
    parsed.m_start = GetValue( domRootNode, "start" ).AsFloat32( parsed.m_start );
    parsed.m_end = GetValue( domRootNode, "end" ).AsFloat32( parsed.m_end );
    parsed.m_frameRate = GetValue( domRootNode, "frameRate" ).AsFloat32( parsed.m_frameRate );
    parsed.m_autoPlay = GetValue( domRootNode, "autoPlay" ).AsBool( parsed.m_autoPlay );
    parsed.m_loopCount = GetValue( domRootNode, "loopCount" ).AsInt32( parsed.m_loopCount );
    parsed.m_playRate = GetValue( domRootNode, "playRate" ).AsFloat32( parsed.m_playRate );
    parsed.m_startTime = GetValue( domRootNode, "startTime" ).AsFloat32( parsed.m_startTime );
    parsed.m_randomStartTime = GetValue( domRootNode, "randomStartTime" ).AsBool( parsed.m_randomStartTime );
    parsed.m_restoreState = GetValue( domRootNode, "restoreState" ).AsBool( parsed.m_restoreState );
    parsed.m_disableCameraCuts = GetValue( domRootNode, "disableCameraCuts" ).AsBool( parsed.m_disableCameraCuts );
    parsed.m_pauseAtEnd = GetValue( domRootNode, "pauseAtEnd" ).AsBool( parsed.m_pauseAtEnd );
    if ( parsed.m_end < parsed.m_start )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CLevelSequenceDefinition:Deserialize: the end " << parsed.m_end << " is before the start " << parsed.m_start );
        return false;
    }

    const CORE::CDataNode* list = domRootNode.FindChild( "animations" );
    if ( GUCEF_NULL != list )
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
            parsed.m_animations.push_back( entry->GetValue().AsString() );

    list = domRootNode.FindChild( "cameraCuts" );
    if ( GUCEF_NULL != list )
    {
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            SCameraCut cut;
            cut.time = GetValue( *entry, "time" ).AsFloat32( cut.time );
            cut.camera = GetValue( *entry, "camera" ).AsString();
            parsed.m_cameraCuts.push_back( cut );
        }
    }

    list = domRootNode.FindChild( "properties" );
    if ( GUCEF_NULL != list )
    {
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            SPropertyTrack track;
            track.node = GetValue( *entry, "node" ).AsString();
            track.property = GetValue( *entry, "property" ).AsString();
            if ( track.property.IsNULLOrEmpty() || !ReadKeys( *entry, "keys", track.keys ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CLevelSequenceDefinition:Deserialize: property track " << parsed.m_properties.size() << " has no property or keys that cannot be read" );
                return false;
            }
            parsed.m_properties.push_back( track );
        }
    }

    list = domRootNode.FindChild( "materials" );
    if ( GUCEF_NULL != list )
    {
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            SMaterialTrack track;
            track.material = GetValue( *entry, "material" ).AsString();
            track.collection = GetValue( *entry, "collection" ).AsString();
            track.parameter = GetValue( *entry, "parameter" ).AsString();
            track.component = GetValue( *entry, "component" ).AsUInt32( 0 );
            if ( track.parameter.IsNULLOrEmpty() || track.material.IsNULLOrEmpty() == track.collection.IsNULLOrEmpty() || track.component > 3 || !ReadKeys( *entry, "keys", track.keys ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CLevelSequenceDefinition:Deserialize: material track " << parsed.m_materials.size() << " needs a parameter, a component below 4, keys, and either a material or a collection" );
                return false;
            }
            parsed.m_materials.push_back( track );
        }
    }

    list = domRootNode.FindChild( "events" );
    if ( GUCEF_NULL != list )
    {
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            SEvent event;
            event.time = GetValue( *entry, "time" ).AsFloat32( event.time );
            event.endTime = GetValue( *entry, "endTime" ).AsFloat32( event.time );
            event.name = GetValue( *entry, "name" ).AsString();
            event.node = GetValue( *entry, "node" ).AsString();
            event.forwards = GetValue( *entry, "forwards" ).AsBool( event.forwards );
            event.backwards = GetValue( *entry, "backwards" ).AsBool( event.backwards );
            const CORE::CDataNode* payload = entry->FindChild( "payload" );
            if ( GUCEF_NULL != payload )
                event.payload = *payload;
            if ( event.endTime < event.time )
                event.endTime = event.time;
            parsed.m_events.push_back( event );
        }
    }

    list = domRootNode.FindChild( "audio" );
    if ( GUCEF_NULL != list )
    {
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            SAudio section;
            section.start = GetValue( *entry, "start" ).AsFloat32( section.start );
            section.end = GetValue( *entry, "end" ).AsFloat32( section.end );
            section.offset = GetValue( *entry, "offset" ).AsFloat32( section.offset );
            section.node = GetValue( *entry, "node" ).AsString();
            section.effect = GetValue( *entry, "effect" ).AsString();
            if ( !ReadKeys( *entry, "volume", section.volume ) || !ReadKeys( *entry, "pitch", section.pitch ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CLevelSequenceDefinition:Deserialize: audio section " << parsed.m_audio.size() << " has keys that cannot be read" );
                return false;
            }
            parsed.m_audio.push_back( section );
        }
    }

    list = domRootNode.FindChild( "clips" );
    if ( GUCEF_NULL != list )
    {
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            SClip clip;
            clip.start = GetValue( *entry, "start" ).AsFloat32( clip.start );
            clip.end = GetValue( *entry, "end" ).AsFloat32( clip.end );
            clip.offset = GetValue( *entry, "offset" ).AsFloat32( clip.offset );
            clip.playRate = GetValue( *entry, "playRate" ).AsFloat32( clip.playRate );
            clip.reverse = GetValue( *entry, "reverse" ).AsBool( clip.reverse );
            clip.node = GetValue( *entry, "node" ).AsString();
            clip.clip = GetValue( *entry, "clip" ).AsString();
            parsed.m_clips.push_back( clip );
        }
    }

    list = domRootNode.FindChild( "subSequences" );
    if ( GUCEF_NULL != list )
    {
        for ( const CORE::CDataNode* entry = list->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
        {
            SSubSequence sub;
            sub.start = GetValue( *entry, "start" ).AsFloat32( sub.start );
            sub.end = GetValue( *entry, "end" ).AsFloat32( sub.end );
            sub.offset = GetValue( *entry, "offset" ).AsFloat32( sub.offset );
            sub.timeScale = GetValue( *entry, "timeScale" ).AsFloat32( sub.timeScale );
            sub.file = GetValue( *entry, "file" ).AsString();
            if ( sub.file.IsNULLOrEmpty() || 0.0f == sub.timeScale )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CLevelSequenceDefinition:Deserialize: sub sequence " << parsed.m_subSequences.size() << " has no file or a time scale of 0" );
                return false;
            }
            parsed.m_subSequences.push_back( sub );
        }
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CLevelSequenceDefinition::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CLevelSequenceDefinition( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLevelSequenceDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::SFX::CLevelSequenceDefinition";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequenceDefinition::Load( const CORE::CString& vfsPath, CLevelSequenceDefinition& out, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString codec = GetCodecOfPath( vfsPath );
    if ( codec.IsNULLOrEmpty() )
    {
        problem = "the path " + vfsPath + " names no data store codec: a level sequence file is \"<name>." + FileExtension + ".<codec>\"";
        return false;
    }
    CORE::CDataNode tree;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( tree, vfsPath, codec ) )
    {
        problem = "the file " + vfsPath + " cannot be read with the data store codec " + codec;
        return false;
    }
    CLevelSequenceDefinition parsed;
    const CORE::CDataNodeSerializableSettings settings;
    if ( !parsed.Deserialize( tree, settings ) )
    {
        problem = "the file " + vfsPath + " is no valid level sequence (see the log)";
        return false;
    }
    out = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequenceDefinition::Save( const CORE::CString& vfsPath, const CLevelSequenceDefinition& definition, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString codec = GetCodecOfPath( vfsPath );
    if ( codec.IsNULLOrEmpty() )
    {
        problem = "the path " + vfsPath + " names no data store codec: a level sequence file is \"<name>." + FileExtension + ".<codec>\"";
        return false;
    }
    CORE::CDataNode tree( FormatName, GUCEF_DATATYPE_OBJECT );
    const CORE::CDataNodeSerializableSettings settings;
    if ( !definition.Serialize( tree, settings ) )
    {
        problem = "the level sequence cannot be serialized";
        return false;
    }
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().StoreAsFile( vfsPath, tree, codec, true ) )
    {
        problem = "the file " + vfsPath + " cannot be written with the data store codec " + codec;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
