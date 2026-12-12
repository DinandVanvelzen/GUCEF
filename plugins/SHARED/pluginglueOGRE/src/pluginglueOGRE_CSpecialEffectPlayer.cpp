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
        CEffectPlayer::SPlayParams visual = play.params.visual;
        visual.startAge = partAge;
        if ( !part.socket.IsNULLOrEmpty() )
            visual.socketOverride = part.socket.C_String();
        if ( 0 != play.target )
            state.handle = m_visualPlayer->Play( part.effect, play.target, visual );
        else
            state.handle = m_visualPlayer->PlayAt( part.effect, play.position, play.orientation, visual );
        return 0 != state.handle;
    }

    if ( GUCEF_NULL == m_audioPlayer || GUCEF_NULL == m_audioLibrary )
        return false;
    const AUDIO::TAudioFxDefinitionPtr audio = m_audioLibrary->Find( part.effect );
    if ( audio.IsNULL() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SpecialEffectPlayer: The audio effect \"" << part.effect << "\" of \"" << play.definition->id << "\" is not in the audio library" );
        return false;
    }
    AUDIO::CAudioFxPlayer::SPlayParams audioParams;
    audioParams.startAge = partAge;
    audioParams.seed = ( 0 != play.params.seed ? play.params.seed : SeedOfId( play.definition->id ) ) + (UInt32) index;
    audioParams.volume = play.params.volume * part.volume;
    audioParams.pitch = part.pitch;
    audioParams.hasPosition = true;
    audioParams.position = AUDIO::CAudioFxPlayer::TPoint3( position.x, position.y, position.z );
    state.handle = m_audioPlayer->Play( audio, audioParams );
    return 0 != state.handle;
}

/*-------------------------------------------------------------------------*/

bool
CSpecialEffectPlayer::PartPosition( const SPlay& play, const SSpecialEffectPart& part, Ogre::Vector3& position ) const
{GUCEF_TRACE;

    const Ogre::Vector3 offset( part.offset.x, part.offset.y, part.offset.z );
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
    if ( !state.started || 0 == state.handle )
        return false;
    if ( SPECIALEFFECTPART_VFX == play.definition->parts[ index ].kind )
        return m_visualPlayer->IsPlaying( state.handle );
    return GUCEF_NULL != m_audioPlayer && m_audioPlayer->IsPlaying( state.handle );
}

/*-------------------------------------------------------------------------*/

void
CSpecialEffectPlayer::StopParts( SPlay& play, bool immediate )
{GUCEF_TRACE;

    for ( size_t i=0; i<play.parts.size(); ++i )
    {
        SPartState& state = play.parts[ i ];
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
CSpecialEffectPlayer::Stop( THandle handle, bool immediate )
{GUCEF_TRACE;

    TPlayMap::iterator i = m_plays.find( handle );
    if ( i == m_plays.end() )
        return false;
    if ( IsInitialized() )
        StopParts( (*i).second, immediate );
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
            StopParts( (*i).second, immediate );
            ++i;
        }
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
    if ( play.definition->duration > 0.0f )
        return play.definition->looping || play.age < play.definition->duration;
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
        play.age += deltaSeconds > 0.0f ? deltaSeconds : 0.0f;

        bool ended = false;
        if ( definition.duration > 0.0f && play.age >= definition.duration )
        {
            if ( definition.looping )
            {
                // every part starts again, the age wrapped
                StopParts( play, false );
                play.age = (Float32) fmod( play.age, definition.duration );
                for ( size_t p=0; p<play.parts.size(); ++p )
                    play.parts[ p ] = SPartState();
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

            // the sounds that follow the target
            for ( size_t p=0; p<play.parts.size(); ++p )
            {
                const SSpecialEffectPart& part = definition.parts[ p ];
                const SPartState& state = play.parts[ p ];
                if ( SPECIALEFFECTPART_AFX != part.kind || !part.follow || 0 == play.target || EFFECTATTACH_WORLD == part.attach ||
                     !state.started || 0 == state.handle || GUCEF_NULL == m_audioPlayer )
                    continue;
                Ogre::Vector3 position;
                if ( PartPosition( play, part, position ) )
                    m_audioPlayer->SetPosition( state.handle, AUDIO::CAudioFxPlayer::TPoint3( position.x, position.y, position.z ) );
            }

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
