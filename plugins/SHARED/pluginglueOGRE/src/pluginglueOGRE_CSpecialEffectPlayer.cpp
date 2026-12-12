/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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
#include <algorithm>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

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

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H
#include "pluginglueOGRE_CEffectLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTLIBRARY_H ? */

#include "pluginglueOGRE_CSpecialEffectPlayer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const DataStoreCodecType = "json";

/*-------------------------------------------------------------------------*/

bool
LookupJsonCodec( CORE::CDStoreCodecRegistry::TDStoreCodecPtr& codec )
{GUCEF_TRACE;

    if ( CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( DataStoreCodecType, codec, false ) && !codec.IsNULL() )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectLibrary: No data store codec for \"" << DataStoreCodecType << "\" is registered" );
    return false;
}

/*-------------------------------------------------------------------------*/

/** The first node of the tree, the given one included, that has the format member with this value */
const CORE::CDataNode*
FindDocumentNode( const CORE::CDataNode& node, const CORE::CString& format )
{GUCEF_TRACE;

    if ( node.GetAttributeValueOrChildValueByName( "format" ).AsString( CORE::CString::Empty, true ) == format )
        return &node;
    CORE::CDataNode::const_iterator i = node.ConstBegin();
    while ( i != node.ConstEnd() )
    {
        const CORE::CDataNode* found = FindDocumentNode( *(*i), format );
        if ( GUCEF_NULL != found )
            return found;
        ++i;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** True when the path ends with the extension (with its dot), whatever the case */
bool
HasExtension( const CORE::CString& path, const CORE::CString& extension )
{GUCEF_TRACE;

    return path.Length() > extension.Length() && path.Lowercase().CutChars( path.Length() - extension.Length(), true ) == extension;
}

/*-------------------------------------------------------------------------*/

/** The paths of the files with this extension in a VFS folder */
bool
ListFiles( VFS::CVFS::TStringVector& files, const CORE::CString& vfsDir, bool recursive, const CORE::CString& extension )
{GUCEF_TRACE;

    return VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( files, vfsDir, recursive, true, CORE::CString( "*" ) + extension, GUCEF_UINT32MAX );
}

/*-------------------------------------------------------------------------*/

/** The factor of a curve over seconds at a time; 1 for a curve without keys */
Float32
TimeFactor( const AUDIO::TAudioFxCurve& curve, Float32 seconds )
{GUCEF_TRACE;

    return curve.GetKeyCount() > 0 ? curve.Evaluate( seconds ) : 1.0f;
}

/*-------------------------------------------------------------------------*/

/** The seed of the audio parts of a play that has none: the same effect plays the same */
UInt32
SeedOfId( const CORE::CString& id )
{GUCEF_TRACE;

    UInt32 hash = 2166136261u;
    for ( UInt32 i=0; i<id.Length(); ++i )
    {
        hash ^= (UInt32) (unsigned char) id.C_String()[ i ];
        hash *= 16777619u;
    }
    return hash;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CVfsAudioFxClipLoader                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CVfsAudioFxClipLoader::LoadClip( const CORE::CString& path, AUDIO::TAudioClipPtr& clip )
{GUCEF_TRACE;

    CORE::CString codecType = CORE::ExtractFileExtention( path ).Lowercase();
    if ( codecType.Length() > 0 && '.' == codecType.C_String()[ 0 ] )
        codecType = codecType.CutChars( 1, true );
    if ( codecType.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VfsAudioFxClipLoader: The file " << path << " has no extension to pick a codec by" );
        return false;
    }

    CORE::CDynamicBuffer buffer;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( buffer, path, "rb" ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VfsAudioFxClipLoader: The file " << path << " cannot be read" );
        return false;
    }

    CORE::CDynamicBufferAccess access( buffer );
    AUDIO::TAudioClipPtr decoded;
    if ( !AUDIO::CAudioClip::Decode( codecType, access, decoded, CORE::CValueList(), path ) || decoded.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "VfsAudioFxClipLoader: The file " << path << " cannot be decoded as \"" << codecType << "\"" );
        return false;
    }
    clip = decoded;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CSpecialEffectLibrary                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

CSpecialEffectLibrary::CSpecialEffectLibrary( void )
    : m_definitions()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpecialEffectLibrary::~CSpecialEffectLibrary()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectLibrary::Add( const CSpecialEffectDefinition& definition, bool* replaced )
{GUCEF_TRACE;

    if ( GUCEF_NULL != replaced )
        *replaced = false;

    CORE::CString problem;
    if ( !definition.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectLibrary: Not added, invalid " << problem );
        return false;
    }
    if ( GUCEF_NULL != replaced )
        *replaced = m_definitions.find( definition.id ) != m_definitions.end();

    // the shared pointer of a const type is made from one of the plain type
    CORE::CTSharedPtr< CSpecialEffectDefinition, MT::CMutex > copy( GUCEF_NEW CSpecialEffectDefinition( definition ) );
    m_definitions[ definition.id ] = TSpecialEffectDefinitionPtr( copy );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectLibrary::Remove( const CORE::CString& id )
{GUCEF_TRACE;

    TDefinitionMap::iterator i = m_definitions.find( id );
    if ( i == m_definitions.end() )
        return false;
    m_definitions.erase( i );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSpecialEffectLibrary::Clear( void )
{GUCEF_TRACE;

    m_definitions.clear();
}

/*-------------------------------------------------------------------------*/

TSpecialEffectDefinitionPtr
CSpecialEffectLibrary::Find( const CORE::CString& id ) const
{GUCEF_TRACE;

    TDefinitionMap::const_iterator i = m_definitions.find( id );
    if ( i == m_definitions.end() )
        return TSpecialEffectDefinitionPtr();
    return (*i).second;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectLibrary::Contains( const CORE::CString& id ) const
{GUCEF_TRACE;

    return m_definitions.find( id ) != m_definitions.end();
}

/*-------------------------------------------------------------------------*/

void
CSpecialEffectLibrary::GetIds( TStringVector& ids ) const
{GUCEF_TRACE;

    ids.clear();
    TDefinitionMap::const_iterator i = m_definitions.begin();
    while ( i != m_definitions.end() )
    {
        ids.push_back( (*i).first );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectLibrary::LoadFile( const CORE::CString& vfsPath, bool* replaced )
{GUCEF_TRACE;

    if ( GUCEF_NULL != replaced )
        *replaced = false;

    CORE::CDataNode tree;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( tree, vfsPath, DataStoreCodecType ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectLibrary: The file " << vfsPath << " cannot be read as " << DataStoreCodecType );
        return false;
    }
    CSpecialEffectDefinition definition;
    if ( !ReadDefinition( tree, definition ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectLibrary: The file " << vfsPath << " is no valid special effect definition" );
        return false;
    }
    bool existed = false;
    if ( !Add( definition, &existed ) )
        return false;
    if ( GUCEF_NULL != replaced )
        *replaced = existed;
    if ( existed )
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "SpecialEffectLibrary: The file " << vfsPath << " replaced the special effect \"" << definition.id << "\"" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectLibrary::LoadAudioFile( const CORE::CString& vfsPath, AUDIO::CAudioFxLibrary& audio, bool* replaced )
{GUCEF_TRACE;

    if ( GUCEF_NULL != replaced )
        *replaced = false;

    CORE::CDataNode tree;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( tree, vfsPath, DataStoreCodecType ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectLibrary: The file " << vfsPath << " cannot be read as " << DataStoreCodecType );
        return false;
    }
    AUDIO::CAudioFxDefinition definition;
    if ( !AUDIO::CAudioFxLibrary::ReadDefinition( tree, definition ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectLibrary: The file " << vfsPath << " is no valid audio effect definition" );
        return false;
    }
    AUDIO::CAudioFxLibrary::ResolveClips( definition, CORE::StripFilename( vfsPath ) );
    return audio.Add( definition, replaced );
}

/*-------------------------------------------------------------------------*/

UInt32
CSpecialEffectLibrary::LoadDirectory( const CORE::CString& vfsDir, bool recursive, CEffectLibrary* visual, AUDIO::CAudioFxLibrary* audio, TStringVector* failed )
{GUCEF_TRACE;

    UInt32 read = 0;

    {
        const CORE::CString extension = CORE::CString( "." ) + CSpecialEffectDefinition::FileExtension;
        VFS::CVFS::TStringVector files;
        if ( ListFiles( files, vfsDir, recursive, extension ) )
        {
            for ( size_t i=0; i<files.size(); ++i )
            {
                if ( !HasExtension( files[ i ], extension ) )
                    continue;
                if ( LoadFile( files[ i ] ) )
                    ++read;
                else if ( GUCEF_NULL != failed )
                    failed->push_back( files[ i ] );
            }
        }
    }

    if ( GUCEF_NULL != visual )
    {
        const CORE::CString extension = CORE::CString( "." ) + CEffectDefinition::FileExtension;
        VFS::CVFS::TStringVector files;
        if ( ListFiles( files, vfsDir, recursive, extension ) )
        {
            for ( size_t i=0; i<files.size(); ++i )
            {
                if ( !HasExtension( files[ i ], extension ) )
                    continue;
                if ( visual->LoadFile( files[ i ] ) )
                    ++read;
                else if ( GUCEF_NULL != failed )
                    failed->push_back( files[ i ] );
            }
        }
    }

    if ( GUCEF_NULL != audio )
    {
        const CORE::CString extension = ".gupafx";
        VFS::CVFS::TStringVector files;
        if ( ListFiles( files, vfsDir, recursive, extension ) )
        {
            for ( size_t i=0; i<files.size(); ++i )
            {
                if ( !HasExtension( files[ i ], extension ) )
                    continue;
                if ( LoadAudioFile( files[ i ], *audio ) )
                    ++read;
                else if ( GUCEF_NULL != failed )
                    failed->push_back( files[ i ] );
            }
        }
    }
    return read;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectLibrary::ReadDefinition( const CORE::CDataNode& document, CSpecialEffectDefinition& definition )
{GUCEF_TRACE;

    const CORE::CDataNode* node = FindDocumentNode( document, CSpecialEffectDefinition::FormatName );
    if ( GUCEF_NULL == node )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectLibrary: The data is no special effect definition, no member \"format\" with value \"" << CSpecialEffectDefinition::FormatName << "\"" );
        return false;
    }
    CSpecialEffectDefinition parsed;
    CORE::CDataNodeSerializableSettings settings;
    if ( !parsed.Deserialize( *node, settings ) )
        return false;
    definition = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectLibrary::ReadDefinitionFromJson( const CORE::CString& json, CSpecialEffectDefinition& definition )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !LookupJsonCodec( codec ) )
        return false;

    CORE::CDataNode tree;
    CORE::CDynamicBuffer buffer;
    buffer.CopyFrom( json.ByteSize() - 1, json.C_String() );
    CORE::CDynamicBufferAccess access( buffer );
    if ( !codec->BuildDataTree( &tree, &access ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectLibrary: The text is not valid JSON" );
        return false;
    }
    return ReadDefinition( tree, definition );
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectLibrary::WriteDefinitionToJson( const CSpecialEffectDefinition& definition, CORE::CString& json )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !LookupJsonCodec( codec ) )
        return false;

    CORE::CDataNode document( "specialeffect", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNodeSerializableSettings settings;
    if ( !definition.Serialize( document, settings ) )
        return false;

    CORE::CDynamicBuffer buffer;
    {
        CORE::CDynamicBufferAccess access( &buffer, false );
        if ( !codec->StoreDataTree( &document, &access ) )
            return false;
    }
    UInt32 size = buffer.GetDataSize();
    const char* data = static_cast< const char* >( buffer.GetConstBufferPtr() );
    while ( size > 0 && '\0' == data[ size-1 ] )
        --size;
    json = CORE::CString( data, size );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CSpecialEffectPlayer                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

CSpecialEffectPlayer::SPlayParams::SPlayParams( void )
    : visual()
    , volume( 1.0f )
    , seed( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpecialEffectPlayer::SPartState::SPartState( void )
    : started( false )
    , handle( 0 )
    , anchor( Ogre::Vector3::ZERO )
    , audio()
    , sounds()
    , persistent()
    , plays( 0 )
    , baseVolumes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpecialEffectPlayer::CSpecialEffectPlayer( void )
    : m_library( GUCEF_NULL )
    , m_visualPlayer( GUCEF_NULL )
    , m_audioLibrary( GUCEF_NULL )
    , m_audioPlayer( GUCEF_NULL )
    , m_plays()
    , m_nextHandle( 1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSpecialEffectPlayer::~CSpecialEffectPlayer()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectPlayer::Initialize( const CSpecialEffectLibrary* library, CEffectPlayer* visualPlayer,
                                  const AUDIO::CAudioFxLibrary* audioLibrary, AUDIO::CAudioFxPlayer* audioPlayer )
{GUCEF_TRACE;

    if ( IsInitialized() || GUCEF_NULL == library || GUCEF_NULL == visualPlayer )
        return false;

    m_library = library;
    m_visualPlayer = visualPlayer;
    m_audioLibrary = audioLibrary;
    m_audioPlayer = audioPlayer;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSpecialEffectPlayer::Shutdown( void )
{GUCEF_TRACE;

    StopAll( true );
    m_library = GUCEF_NULL;
    m_visualPlayer = GUCEF_NULL;
    m_audioLibrary = GUCEF_NULL;
    m_audioPlayer = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectPlayer::IsInitialized( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_library && GUCEF_NULL != m_visualPlayer;
}

/*-------------------------------------------------------------------------*/

CSpecialEffectPlayer::THandle
CSpecialEffectPlayer::Play( const CORE::CString& effectId, TEffectTargetId target, const SPlayParams& params )
{GUCEF_TRACE;

    if ( !IsInitialized() )
        return 0;
    return Play( m_library->Find( effectId ), target, params );
}

/*-------------------------------------------------------------------------*/

CSpecialEffectPlayer::THandle
CSpecialEffectPlayer::Play( const TSpecialEffectDefinitionPtr& definition, TEffectTargetId target, const SPlayParams& params )
{GUCEF_TRACE;

    if ( !IsInitialized() || definition.IsNULL() || 0 == target || !m_visualPlayer->IsTarget( target ) )
        return 0;
    return Start( definition, target, Ogre::Vector3::ZERO, Ogre::Quaternion::IDENTITY, params );
}

/*-------------------------------------------------------------------------*/

CSpecialEffectPlayer::THandle
CSpecialEffectPlayer::PlayAt( const CORE::CString& effectId, const Ogre::Vector3& position, const Ogre::Quaternion& orientation, const SPlayParams& params )
{GUCEF_TRACE;

    if ( !IsInitialized() )
        return 0;
    return PlayAt( m_library->Find( effectId ), position, orientation, params );
}

/*-------------------------------------------------------------------------*/

CSpecialEffectPlayer::THandle
CSpecialEffectPlayer::PlayAt( const TSpecialEffectDefinitionPtr& definition, const Ogre::Vector3& position, const Ogre::Quaternion& orientation, const SPlayParams& params )
{GUCEF_TRACE;

    if ( !IsInitialized() || definition.IsNULL() )
        return 0;
    return Start( definition, 0, position, orientation, params );
}

/*-------------------------------------------------------------------------*/

CSpecialEffectPlayer::THandle
CSpecialEffectPlayer::Start( const TSpecialEffectDefinitionPtr& definition, TEffectTargetId target, const Ogre::Vector3& position,
                             const Ogre::Quaternion& orientation, const SPlayParams& params )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !definition->Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectPlayer: Not played, invalid " << problem );
        return 0;
    }

    THandle handle = m_nextHandle++;
    if ( 0 == handle )
        handle = m_nextHandle++;

    SPlay& play = m_plays[ handle ];
    play.definition = definition;
    play.params = params;
    play.target = target;
    play.position = position;
    play.orientation = orientation;
    play.age = params.visual.startAge > 0.0f ? params.visual.startAge : 0.0f;
    play.totalAge = play.age;
    play.stopping = false;
    play.stopAge = 0.0f;
    play.stopLength = 0.0f;
    play.loops = 0;
    play.parts.assign( definition->parts.size(), SPartState() );

    StartDueParts( play );
    return handle;
}

/*-------------------------------------------------------------------------*/

void
CSpecialEffectPlayer::StartDueParts( SPlay& play )
{GUCEF_TRACE;

    const CSpecialEffectDefinition& definition = *play.definition;
    for ( size_t i=0; i<definition.parts.size(); ++i )
    {
        SPartState& state = play.parts[ i ];
        if ( state.started || definition.parts[ i ].startTime > play.age )
            continue;

        // 'started' also holds for a part that could not be started: it is not waited for
        state.started = true;
        if ( !StartPart( play, i, play.age - definition.parts[ i ].startTime ) )
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "SpecialEffectPlayer: The part \"" << definition.parts[ i ].name << "\" of \"" << definition.id << "\" did not start" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectPlayer::StartPart( SPlay& play, size_t index, Float32 partAge )
{GUCEF_TRACE;

    const SSpecialEffectPart& part = play.definition->parts[ index ];
    SPartState& state = play.parts[ index ];
    state.handle = 0;

    Ogre::Vector3 position = Ogre::Vector3::ZERO;
    PartPosition( play, part, position );
    state.anchor = position;

    if ( SPECIALEFFECTPART_VFX == part.kind )
    {
        // the layers the audio parts listen to are followed from the start
        GUCEF::vector< CORE::CString > tracked;
        for ( size_t p=0; p<play.definition->parts.size(); ++p )
        {
            const SSpecialEffectPart& listener = play.definition->parts[ p ];
            if ( SPECIALEFFECTPART_AFX == listener.kind && SPECIALEFFECTTRIGGER_START != listener.trigger &&
                 &part == play.definition->FindLayerPart( listener ) )
                tracked.push_back( listener.layer );
        }
        CEffectPlayer::SPlayParams visual = play.params.visual;
        visual.startAge = partAge;
        if ( !part.socket.IsNULLOrEmpty() )
            visual.socketOverride = part.socket.C_String();
        if ( !tracked.empty() )
            visual.trackedLayers = &tracked;
        if ( 0 != play.target )
            state.handle = m_visualPlayer->Play( part.effect, play.target, visual );
        else
            state.handle = m_visualPlayer->PlayAt( part.effect, play.position, play.orientation, visual );
        return 0 != state.handle;
    }

    if ( GUCEF_NULL == m_audioPlayer || GUCEF_NULL == m_audioLibrary )
        return false;
    AUDIO::TAudioFxDefinitionPtr audio = m_audioLibrary->Find( part.effect );
    if ( audio.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectPlayer: The audio effect \"" << part.effect << "\" of \"" << play.definition->id << "\" is not in the audio library" );
        return false;
    }
    if ( part.overrideAttenuation || part.overrideConcurrency )
    {
        CORE::CTSharedPtr< AUDIO::CAudioFxDefinition, MT::CMutex > copy( GUCEF_NEW AUDIO::CAudioFxDefinition( *audio ) );
        if ( part.overrideAttenuation )
        {
            copy->spatial = true;
            copy->attenuation = part.attenuation;
        }
        if ( part.overrideConcurrency )
        {
            // the sounds of this part, over all plays of the special effect, count together
            copy->maxInstances = part.maxInstances;
            copy->resolution = part.resolution;
            copy->concurrencyGroup = play.definition->id + "#" + ( part.name.IsNULLOrEmpty() ? CORE::UInt32ToString( (UInt32) index ) : part.name );
        }
        audio = AUDIO::TAudioFxDefinitionPtr( copy );
    }
    state.audio = audio;

    // the particle triggers play as the particles come
    if ( SPECIALEFFECTTRIGGER_START != part.trigger )
        return true;
    const Float32 startVolume = play.params.volume * part.volume * TimeFactor( part.volumeOverTime, play.totalAge );
    const Float32 startPitch = part.pitch * TimeFactor( part.pitchOverTime, play.totalAge );
    state.handle = PlaySound( play, index, position, partAge + part.clipStart, startVolume, startPitch > 0.001f ? startPitch : 0.001f );
    if ( 0 != state.handle && part.volumeAfterStop.GetKeyCount() > 0 )
        state.baseVolumes[ state.handle ] = startVolume;
    return 0 != state.handle;
}

/*-------------------------------------------------------------------------*/

UInt32
CSpecialEffectPlayer::PlaySound( SPlay& play, size_t index, const Ogre::Vector3& position, Float32 startAge, Float32 volume, Float32 pitch )
{GUCEF_TRACE;

    SPartState& state = play.parts[ index ];
    if ( GUCEF_NULL == m_audioPlayer || state.audio.IsNULL() )
        return 0;
    AUDIO::CAudioFxPlayer::SPlayParams audioParams;
    audioParams.startAge = startAge;
    audioParams.seed = ( 0 != play.params.seed ? play.params.seed : SeedOfId( play.definition->id ) ) + (UInt32) index + 7919u * state.plays;
    ++state.plays;
    audioParams.volume = volume;
    audioParams.pitch = pitch;
    audioParams.hasPosition = true;
    audioParams.position = AUDIO::CAudioFxPlayer::TPoint3( position.x, position.y, position.z );
    return m_audioPlayer->Play( state.audio, audioParams );
}

/*-------------------------------------------------------------------------*/

void
CSpecialEffectPlayer::UpdateParticleParts( SPlay& play )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_audioPlayer )
        return;
    const CSpecialEffectDefinition& definition = *play.definition;

    // the births of a layer are taken once and go to every part that listens to it
    GUCEF::map< CORE::CString, CEffectPlayer::TParticleVector > births;
    for ( size_t p=0; p<definition.parts.size(); ++p )
    {
        const SSpecialEffectPart& part = definition.parts[ p ];
        if ( SPECIALEFFECTPART_AFX != part.kind || SPECIALEFFECTTRIGGER_START == part.trigger )
            continue;
        const SSpecialEffectPart* layerPart = definition.FindLayerPart( part );
        if ( GUCEF_NULL == layerPart )
            continue;
        const size_t layerIndex = (size_t) ( layerPart - &definition.parts[ 0 ] );
        const SPartState& layerState = play.parts[ layerIndex ];
        if ( !layerState.started || 0 == layerState.handle )
            continue;
        SPartState& state = play.parts[ p ];

        // a particle counts for the part when it was born after the part started
        const Float32 layerAge = m_visualPlayer->GetAge( layerState.handle );
        const Float32 sinceStart = layerAge >= 0.0f ? layerPart->startTime + layerAge - part.startTime : -1.0f;

        if ( SPECIALEFFECTTRIGGER_PER_PARTICLE == part.trigger )
        {
            const CORE::CString key = CORE::UInt32ToString( (UInt32) layerIndex ) + "/" + part.layer;
            GUCEF::map< CORE::CString, CEffectPlayer::TParticleVector >::iterator taken = births.find( key );
            if ( taken == births.end() )
            {
                taken = births.insert( std::make_pair( key, CEffectPlayer::TParticleVector() ) ).first;
                m_visualPlayer->TakeParticleBirths( layerState.handle, part.layer, (*taken).second );
            }

            // the plays of earlier births that ended are let go
            GUCEF::vector< UInt32 >::iterator s = state.sounds.begin();
            while ( s != state.sounds.end() )
            {
                if ( m_audioPlayer->IsPlaying( *s ) )
                    ++s;
                else
                {
                    state.baseVolumes.erase( *s );
                    s = state.sounds.erase( s );
                }
            }
            if ( !state.started )
                continue;

            // the oldest births first
            const CEffectPlayer::TParticleVector& born = (*taken).second;
            GUCEF::vector< size_t > order;
            for ( size_t b=0; b<born.size(); ++b )
                if ( born[ b ].age <= sinceStart + 1.0e-4f )
                    order.push_back( b );
            for ( size_t a=1; a<order.size(); ++a )
                for ( size_t c=a; c>0 && born[ order[ c ] ].age > born[ order[ c-1 ] ].age; --c )
                    std::swap( order[ c ], order[ c-1 ] );
            if ( 0 != part.maxPlaysPerUpdate && order.size() > part.maxPlaysPerUpdate )
                order.resize( part.maxPlaysPerUpdate );
            for ( size_t o=0; o<order.size(); ++o )
            {
                const CEffectPlayer::SParticle& particle = born[ order[ o ] ];
                const Float32 birthTime = play.totalAge > particle.age ? play.totalAge - particle.age : 0.0f;
                const Float32 birthVolume = play.params.volume * part.volume * TimeFactor( part.volumeOverTime, birthTime );
                const Float32 birthPitch = part.pitch * TimeFactor( part.pitchOverTime, birthTime );
                const UInt32 sound = PlaySound( play, p, particle.position, particle.age + part.clipStart, birthVolume, birthPitch > 0.001f ? birthPitch : 0.001f );
                if ( 0 != sound )
                {
                    state.sounds.push_back( sound );
                    if ( part.volumeAfterStop.GetKeyCount() > 0 )
                        state.baseVolumes[ sound ] = birthVolume;
                }
            }
            continue;
        }

        // PERSISTENT: a sound per live particle
        if ( !state.started )
            continue;
        CEffectPlayer::TParticleVector live;
        m_visualPlayer->GetLiveParticles( layerState.handle, part.layer, live );
        GUCEF::set< UInt64 > alive;
        for ( size_t l=0; l<live.size(); ++l )
        {
            const CEffectPlayer::SParticle& particle = live[ l ];
            alive.insert( particle.id );
            const Float32 normalised = particle.lifetime > 0.0f ? particle.age / particle.lifetime : 0.0f;
            Float32 volume = play.params.volume * part.volume;
            Float32 pitch = part.pitch;
            if ( part.volumeOverAge.GetKeyCount() > 0 )
                volume *= part.volumeOverAge.Evaluate( normalised );
            if ( part.pitchOverAge.GetKeyCount() > 0 )
                pitch *= part.pitchOverAge.Evaluate( normalised );
            const Float32 baseVolume = volume;
            volume *= TimeFactor( part.volumeOverTime, play.totalAge );
            pitch *= TimeFactor( part.pitchOverTime, play.totalAge );
            if ( volume < 0.0f )
                volume = 0.0f;
            if ( !( pitch > 0.001f ) )
                pitch = 0.001f;
            GUCEF::map< UInt64, UInt32 >::iterator found = state.persistent.find( particle.id );
            if ( found == state.persistent.end() )
            {
                // a particle born before the part started has no sound; a refused one is not asked again
                const UInt32 sound = particle.age <= sinceStart + 1.0e-4f ?
                    PlaySound( play, p, particle.position, particle.age + part.clipStart, volume, pitch ) : 0;
                state.persistent[ particle.id ] = sound;
                if ( 0 != sound && part.volumeAfterStop.GetKeyCount() > 0 )
                    state.baseVolumes[ sound ] = baseVolume;
                continue;
            }
            const UInt32 sound = (*found).second;
            if ( 0 == sound )
                continue;
            m_audioPlayer->SetPosition( sound, AUDIO::CAudioFxPlayer::TPoint3( particle.position.x, particle.position.y, particle.position.z ) );
            m_audioPlayer->SetVolume( sound, volume );
            m_audioPlayer->SetPitch( sound, pitch );
            if ( part.volumeAfterStop.GetKeyCount() > 0 )
                state.baseVolumes[ sound ] = baseVolume;
        }
        // the sounds of the particles that died stop
        GUCEF::map< UInt64, UInt32 >::iterator i = state.persistent.begin();
        while ( i != state.persistent.end() )
        {
            if ( alive.find( (*i).first ) != alive.end() )
            {
                ++i;
                continue;
            }
            if ( 0 != (*i).second )
            {
                m_audioPlayer->Stop( (*i).second );
                state.baseVolumes.erase( (*i).second );
            }
            state.persistent.erase( i++ );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectPlayer::PartPosition( const SPlay& play, const SSpecialEffectPart& part, Ogre::Vector3& position ) const
{GUCEF_TRACE;

    const Ogre::Vector3 offset( part.offset.x, part.offset.y, part.offset.z );

    // a sound of a layer is where the layer is, once the layer was placed
    if ( SPECIALEFFECTPART_AFX == part.kind && !part.layer.IsNULLOrEmpty() )
    {
        const SSpecialEffectPart* layerPart = play.definition->FindLayerPart( part );
        if ( GUCEF_NULL != layerPart )
        {
            const SPartState& layerState = play.parts[ (size_t) ( layerPart - &play.definition->parts[ 0 ] ) ];
            Ogre::Vector3 layerPosition;
            if ( layerState.started && 0 != layerState.handle && m_visualPlayer->GetLayerPosition( layerState.handle, part.layer, layerPosition ) )
            {
                position = layerPosition + offset;
                return true;
            }
        }
    }

    if ( 0 == play.target )
    {
        // a play at a world point: the sounds stay at the point
        position = play.position + offset;
        return true;
    }

    // the offset is in the world axes, the attach point is asked without one
    Ogre::Vector3 point = Ogre::Vector3::ZERO;
    const TEffectAttach attach = EFFECTATTACH_WORLD == part.attach ? EFFECTATTACH_SOCKET : part.attach;
    const CORE::CString socket = EFFECTATTACH_SOCKET == part.attach ? part.socket : CORE::CString::Empty;
    if ( !m_visualPlayer->GetAttachPoint( play.target, attach, socket, Ogre::Vector3::ZERO, point ) )
        return false;
    position = point + offset;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectPlayer::IsPartPlaying( const SPlay& play, size_t index ) const
{GUCEF_TRACE;

    const SPartState& state = play.parts[ index ];
    const SSpecialEffectPart& part = play.definition->parts[ index ];
    if ( state.started && SPECIALEFFECTPART_AFX == part.kind && SPECIALEFFECTTRIGGER_START != part.trigger )
    {
        // a particle part plays while its layer may still make particles, or one of its sounds plays
        if ( !state.persistent.empty() )
            return true;
        for ( size_t s=0; s<state.sounds.size(); ++s )
            if ( GUCEF_NULL != m_audioPlayer && m_audioPlayer->IsPlaying( state.sounds[ s ] ) )
                return true;
        const SSpecialEffectPart* layerPart = play.definition->FindLayerPart( part );
        return GUCEF_NULL != layerPart && IsPartPlaying( play, (size_t) ( layerPart - &play.definition->parts[ 0 ] ) );
    }
    if ( !state.started || 0 == state.handle )
        return false;
    if ( SPECIALEFFECTPART_VFX == part.kind )
        return m_visualPlayer->IsPlaying( state.handle );
    return GUCEF_NULL != m_audioPlayer && m_audioPlayer->IsPlaying( state.handle );
}

/*-------------------------------------------------------------------------*/

void
CSpecialEffectPlayer::StopParts( SPlay& play, bool immediate, bool keepFadingAudio )
{GUCEF_TRACE;

    for ( size_t i=0; i<play.parts.size(); ++i )
    {
        SPartState& state = play.parts[ i ];
        if ( keepFadingAudio && state.started && SPECIALEFFECTPART_AFX == play.definition->parts[ i ].kind &&
             play.definition->parts[ i ].volumeAfterStop.GetKeyCount() > 0 )
            continue;
        if ( GUCEF_NULL != m_audioPlayer )
        {
            for ( size_t s=0; s<state.sounds.size(); ++s )
                m_audioPlayer->Stop( state.sounds[ s ] );
            for ( GUCEF::map< UInt64, UInt32 >::const_iterator p = state.persistent.begin(); p != state.persistent.end(); ++p )
                if ( 0 != (*p).second )
                    m_audioPlayer->Stop( (*p).second );
        }
        state.sounds.clear();
        state.persistent.clear();
        state.baseVolumes.clear();
        if ( !state.started || 0 == state.handle )
            continue;
        if ( SPECIALEFFECTPART_VFX == play.definition->parts[ i ].kind )
            m_visualPlayer->Stop( state.handle, immediate );
        else
        if ( GUCEF_NULL != m_audioPlayer )
            m_audioPlayer->Stop( state.handle );
        state.handle = 0;
    }
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectPlayer::HasFadingAudio( const SPlay& play ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_audioPlayer )
        return false;
    for ( size_t i=0; i<play.parts.size(); ++i )
        if ( play.parts[ i ].started && SPECIALEFFECTPART_AFX == play.definition->parts[ i ].kind &&
             play.definition->parts[ i ].volumeAfterStop.GetKeyCount() > 0 )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CSpecialEffectPlayer::BeginStop( SPlay& play )
{GUCEF_TRACE;

    play.stopping = true;
    play.stopAge = 0.0f;
    play.stopLength = 0.0f;
    for ( size_t i=0; i<play.parts.size(); ++i )
    {
        const SSpecialEffectPart& part = play.definition->parts[ i ];
        if ( !play.parts[ i ].started || SPECIALEFFECTPART_AFX != part.kind || 0 == part.volumeAfterStop.GetKeyCount() )
            continue;
        const Float32 last = part.volumeAfterStop.GetKey( part.volumeAfterStop.GetKeyCount() - 1 ).time;
        if ( last > play.stopLength )
            play.stopLength = last;
    }
    StopParts( play, false, true );
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectPlayer::UpdateStopping( SPlay& play, Float32 deltaSeconds )
{GUCEF_TRACE;

    const Float32 delta = deltaSeconds > 0.0f ? deltaSeconds : 0.0f;
    play.age += delta;
    play.totalAge += delta;
    play.stopAge += delta;

    bool sounding = false;
    if ( play.stopAge < play.stopLength )
    {
        for ( size_t p=0; p<play.parts.size(); ++p )
        {
            SPartState& state = play.parts[ p ];
            const SSpecialEffectPart& part = play.definition->parts[ p ];
            if ( !state.started || SPECIALEFFECTPART_AFX != part.kind || 0 == part.volumeAfterStop.GetKeyCount() )
                continue;
            const Float32 fade = part.volumeAfterStop.Evaluate( play.stopAge );
            const bool persistent = SPECIALEFFECTTRIGGER_PERSISTENT == part.trigger;
            const Float32 timeFactor = persistent ? TimeFactor( part.volumeOverTime, play.totalAge ) : 1.0f;

            GUCEF::vector< UInt32 > sounds;
            if ( 0 != state.handle )
                sounds.push_back( state.handle );
            sounds.insert( sounds.end(), state.sounds.begin(), state.sounds.end() );
            for ( GUCEF::map< UInt64, UInt32 >::const_iterator s = state.persistent.begin(); s != state.persistent.end(); ++s )
                if ( 0 != (*s).second )
                    sounds.push_back( (*s).second );

            for ( size_t s=0; s<sounds.size(); ++s )
            {
                if ( !m_audioPlayer->IsPlaying( sounds[ s ] ) )
                    continue;
                GUCEF::map< UInt32, Float32 >::const_iterator base = state.baseVolumes.find( sounds[ s ] );
                if ( base == state.baseVolumes.end() )
                    continue;
                const Float32 volume = (*base).second * timeFactor * fade;
                m_audioPlayer->SetVolume( sounds[ s ], volume > 0.0f ? volume : 0.0f );
                sounding = true;
            }
        }
    }
    if ( sounding )
        return true;
    StopParts( play, false );
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectPlayer::Stop( THandle handle, bool immediate )
{GUCEF_TRACE;

    TPlayMap::iterator i = m_plays.find( handle );
    if ( i == m_plays.end() )
        return false;
    SPlay& play = (*i).second;
    if ( IsInitialized() )
    {
        if ( play.stopping && !immediate )
            return true;
        if ( !immediate && !play.stopping && HasFadingAudio( play ) )
        {
            BeginStop( play );
            return true;
        }
        StopParts( play, immediate );
    }
    m_plays.erase( i );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSpecialEffectPlayer::StopAll( bool immediate )
{GUCEF_TRACE;

    if ( IsInitialized() )
    {
        TPlayMap::iterator i = m_plays.begin();
        while ( i != m_plays.end() )
        {
            SPlay& play = (*i).second;
            if ( !immediate && ( play.stopping || HasFadingAudio( play ) ) )
            {
                if ( !play.stopping )
                    BeginStop( play );
                ++i;
                continue;
            }
            StopParts( play, immediate );
            m_plays.erase( i++ );
        }
        return;
    }
    m_plays.clear();
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectPlayer::IsPlaying( THandle handle ) const
{GUCEF_TRACE;

    TPlayMap::const_iterator i = m_plays.find( handle );
    if ( i == m_plays.end() )
        return false;
    const SPlay& play = (*i).second;
    if ( play.stopping )
        return true;
    if ( play.definition->duration > 0.0f )
        return play.age < play.definition->duration ||
               ( play.definition->looping && ( 0 == play.definition->loopCount || play.loops + 1 < play.definition->loopCount ) );
    for ( size_t p=0; p<play.parts.size(); ++p )
        if ( !play.parts[ p ].started || IsPartPlaying( play, p ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

Float32
CSpecialEffectPlayer::GetAge( THandle handle ) const
{GUCEF_TRACE;

    TPlayMap::const_iterator i = m_plays.find( handle );
    return i == m_plays.end() ? -1.0f : (*i).second.age;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectPlayer::GetPartHandles( THandle handle, GUCEF::vector< UInt32 >& partHandles ) const
{GUCEF_TRACE;

    partHandles.clear();
    TPlayMap::const_iterator i = m_plays.find( handle );
    if ( i == m_plays.end() )
        return false;
    const SPlay& play = (*i).second;
    for ( size_t p=0; p<play.parts.size(); ++p )
        partHandles.push_back( play.parts[ p ].started ? play.parts[ p ].handle : 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectPlayer::GetPartSounds( THandle handle, UInt32 partIndex, GUCEF::vector< UInt32 >& sounds ) const
{GUCEF_TRACE;

    sounds.clear();
    TPlayMap::const_iterator i = m_plays.find( handle );
    if ( i == m_plays.end() || partIndex >= (*i).second.parts.size() || GUCEF_NULL == m_audioPlayer )
        return false;
    const SPlay& play = (*i).second;
    const SPartState& state = play.parts[ partIndex ];
    if ( SPECIALEFFECTPART_AFX != play.definition->parts[ partIndex ].kind )
        return false;
    if ( 0 != state.handle && m_audioPlayer->IsPlaying( state.handle ) )
        sounds.push_back( state.handle );
    for ( size_t s=0; s<state.sounds.size(); ++s )
        if ( m_audioPlayer->IsPlaying( state.sounds[ s ] ) )
            sounds.push_back( state.sounds[ s ] );
    for ( GUCEF::map< UInt64, UInt32 >::const_iterator p = state.persistent.begin(); p != state.persistent.end(); ++p )
        if ( 0 != (*p).second && m_audioPlayer->IsPlaying( (*p).second ) )
            sounds.push_back( (*p).second );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSpecialEffectPlayer::Update( Float32 deltaSeconds )
{GUCEF_TRACE;

    if ( !IsInitialized() )
        return;

    TPlayMap::iterator i = m_plays.begin();
    while ( i != m_plays.end() )
    {
        SPlay& play = (*i).second;
        const CSpecialEffectDefinition& definition = *play.definition;
        if ( play.stopping )
        {
            if ( UpdateStopping( play, deltaSeconds ) )
                ++i;
            else
                m_plays.erase( i++ );
            continue;
        }
        const Float32 delta = deltaSeconds > 0.0f ? deltaSeconds : 0.0f;
        play.age += delta;
        play.totalAge += delta;

        bool ended = false;
        if ( definition.duration > 0.0f && play.age >= definition.duration )
        {
            if ( definition.looping && ( 0 == definition.loopCount || play.loops + 1 < definition.loopCount ) )
            {
                // every part starts again, the age wrapped
                ++play.loops;
                StopParts( play, false );
                play.age = (Float32) fmod( play.age, definition.duration );
                for ( size_t p=0; p<play.parts.size(); ++p )
                    play.parts[ p ] = SPartState();
            }
            else
            if ( HasFadingAudio( play ) )
            {
                BeginStop( play );
                ++i;
                continue;
            }
            else
            {
                StopParts( play, false );
                ended = true;
            }
        }

        if ( !ended )
        {
            StartDueParts( play );

            // the sounds that follow the target or their layer
            for ( size_t p=0; p<play.parts.size(); ++p )
            {
                const SSpecialEffectPart& part = definition.parts[ p ];
                const SPartState& state = play.parts[ p ];
                const bool ofLayer = !part.layer.IsNULLOrEmpty();
                if ( SPECIALEFFECTPART_AFX != part.kind || !part.follow || ( !ofLayer && ( 0 == play.target || EFFECTATTACH_WORLD == part.attach ) ) ||
                     !state.started || 0 == state.handle || GUCEF_NULL == m_audioPlayer )
                    continue;
                Ogre::Vector3 position;
                if ( PartPosition( play, part, position ) )
                    m_audioPlayer->SetPosition( state.handle, AUDIO::CAudioFxPlayer::TPoint3( position.x, position.y, position.z ) );
            }

            UpdateParticleParts( play );

            // without a duration the play lasts until its last part ended
            if ( definition.duration <= 0.0f )
            {
                bool active = false;
                for ( size_t p=0; p<play.parts.size() && !active; ++p )
                    active = !play.parts[ p ].started || IsPartPlaying( play, p );
                ended = !active;
            }
        }

        if ( ended )
            m_plays.erase( i++ );
        else
            ++i;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
