/*
 *  AssetWorkbenchLib: the audio of the previews: the engine, the listener at the camera and the audio effect player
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

#include <OgreCamera.h>
#include <OgreSceneNode.h>

#include "gucefCORE_Logging.h"
#include "gucefVFS_CVfsGlobal.h"
#include "gucefVFS_CVFS.h"
#include "gucefAUDIO_CAudioEngineParams.h"
#include "gucefAUDIO_CAudioListener.h"
#include "gucefAUDIO_CNullAudioDriver.h"
#include "AssetConverterLib_CVfsPaths.h"

#include "AssetWorkbenchLib_CAudioPreview.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAudioPreview::CAudioPreview( void )
    : m_engine()
    , m_player()
    , m_library()
    , m_loader()
    , m_camera( GUCEF_NULL )
    , m_driverName()
    , m_fileHandle( 0 )
    , m_initialized( false )
    , m_clipLengths()
    , m_nullFramesOwed( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAudioPreview::~CAudioPreview()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
CAudioPreview::Initialize( const AUDIO::CAudioSettings& settings, bool silent )
{GUCEF_TRACE;

    if ( m_initialized )
        return true;

    AUDIO::CAudioEngineParams params;
    settings.ApplyToEngineParams( params );
    if ( silent )
        params.SetDriverName( "null" );
    params.SetThreadingMode( AUDIO::AUDIOTHREADING_COOPERATIVE );
    if ( !m_engine.Initialize( params ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CAudioPreview: No audio device opens (driver \"" + params.GetDriverName() + "\"): the previews play without sound" );
        return false;
    }
    if ( !m_engine.StartDevice() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CAudioPreview: The audio device does not start: the previews play without sound" );
        m_engine.Shutdown();
        return false;
    }
    if ( !m_player.Initialize( &m_engine, &m_loader ) )
    {
        m_engine.Shutdown();
        return false;
    }
    m_driverName = m_engine.GetDriverName();
    m_initialized = true;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CAudioPreview: The previews play their sounds through the audio driver \"" + m_driverName + "\"" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAudioPreview::Shutdown( void )
{GUCEF_TRACE;

    if ( !m_initialized )
        return;
    m_player.Shutdown();
    m_engine.StopDevice();
    m_engine.Shutdown();
    m_fileHandle = 0;
    m_initialized = false;
}

/*-------------------------------------------------------------------------*/

bool CAudioPreview::IsInitialized( void ) const { return m_initialized; }
const CORE::CString& CAudioPreview::GetDriverName( void ) const { return m_driverName; }
void CAudioPreview::SetCamera( const Ogre::Camera* camera ) { m_camera = camera; }
AUDIO::CAudioFxLibrary& CAudioPreview::GetLibrary( void ) { return m_library; }
const AUDIO::CAudioFxLibrary& CAudioPreview::GetLibrary( void ) const { return m_library; }
AUDIO::CAudioFxPlayer* CAudioPreview::GetPlayer( void ) { return m_initialized ? &m_player : GUCEF_NULL; }
AUDIO::CAudioEngine* CAudioPreview::GetEngine( void ) { return m_initialized ? &m_engine : GUCEF_NULL; }

/*-------------------------------------------------------------------------*/

void
CAudioPreview::Update( Float32 deltaSeconds )
{GUCEF_TRACE;

    if ( !m_initialized )
        return;
    if ( GUCEF_NULL != m_camera )
    {
        const Ogre::Vector3 position = m_camera->getDerivedPosition();
        const Ogre::Vector3 forward = m_camera->getDerivedDirection();
        const Ogre::Vector3 up = m_camera->getDerivedUp();
        m_engine.GetListener().SetPose( AUDIO::CAudioListener::TPoint3( position.x, position.y, position.z ),
                                        AUDIO::CAudioListener::TVector3( forward.x, forward.y, forward.z ),
                                        AUDIO::CAudioListener::TVector3( up.x, up.y, up.z ) );
    }
    m_player.Update( deltaSeconds > 0.0f ? deltaSeconds : 0.0f );
    AUDIO::TAudioDevicePtr device = m_engine.GetDevice();
    AUDIO::CNullAudioDevice* nullDevice = device.IsNULL() ? GUCEF_NULL : device->AsNullDevice();
    if ( GUCEF_NULL != nullDevice && deltaSeconds > 0.0f )
    {
        m_nullFramesOwed += (Float64) deltaSeconds * (Float64) m_engine.GetDeviceFormat().GetSampleRate();
        const UInt64 frames = (UInt64) m_nullFramesOwed;
        m_nullFramesOwed -= (Float64) frames;
        if ( frames > 0 )
        {
            nullDevice->Render( frames );
            nullDevice->ClearRenderedAudio();
        }
    }
    m_engine.Update();
}

/*-------------------------------------------------------------------------*/

void
CAudioPreview::SetMuted( bool muted )
{GUCEF_TRACE;

    m_player.SetMuted( muted );
}

/*-------------------------------------------------------------------------*/

bool
CAudioPreview::IsMuted( void ) const
{GUCEF_TRACE;

    return m_player.IsMuted();
}

/*-------------------------------------------------------------------------*/

bool
CAudioPreview::PlayFile( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    StopFile();
    if ( !m_initialized )
        return false;
    // an opened file is heard, also after a scrubbed effect muted the sounds
    SetMuted( false );

    AUDIO::CAudioFxDefinition definition;
    if ( "gupafx" == ASSETCONVERTER::CVfsPaths::ExtensionOf( vfsPath ).Lowercase() )
    {
        CORE::CDataNode tree;
        if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( tree, vfsPath, "json" ) ||
             !AUDIO::CAudioFxLibrary::ReadDefinition( tree, definition ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CAudioPreview: The audio effect " + vfsPath + " cannot be read" );
            return false;
        }
        AUDIO::CAudioFxLibrary::ResolveClips( definition, ASSETCONVERTER::CVfsPaths::FolderOf( vfsPath ) );
    }
    else
    {
        definition.id = ASSETCONVERTER::CVfsPaths::NameOf( vfsPath );
        AUDIO::SAudioFxVariation variation;
        variation.clip = vfsPath;
        definition.variations.push_back( variation );
    }
    // an opened file plays where the listener is: heard as it is, without the distance
    definition.spatial = false;
    definition.loopCount = 1;
    AUDIO::CAudioFxPlayer::SPlayParams params;
    params.hasPosition = false;
    // the shared pointer of a const definition is made from that of a mutable one (CTSharedPtr)
    CORE::CTSharedPtr< AUDIO::CAudioFxDefinition, MT::CMutex > copy( GUCEF_NEW AUDIO::CAudioFxDefinition( definition ) );
    m_fileHandle = m_player.Play( AUDIO::TAudioFxDefinitionPtr( copy ), params );
    return 0 != m_fileHandle;
}

/*-------------------------------------------------------------------------*/

void
CAudioPreview::StopFile( void )
{GUCEF_TRACE;

    if ( 0 != m_fileHandle && m_initialized )
        m_player.Stop( m_fileHandle );
    m_fileHandle = 0;
}

/*-------------------------------------------------------------------------*/

bool
CAudioPreview::IsFilePlaying( void ) const
{GUCEF_TRACE;

    return 0 != m_fileHandle && m_initialized && m_player.IsPlaying( m_fileHandle );
}

Float32
CAudioPreview::GetClipLength( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, Float32 >::iterator i = m_clipLengths.find( vfsPath );
    if ( i != m_clipLengths.end() )
        return (*i).second;
    AUDIO::TAudioClipPtr clip;
    Float32 length = 0.0f;
    if ( m_loader.LoadClip( vfsPath, clip ) && !clip.IsNULL() )
        length = (Float32) clip->GetDurationInSeconds();
    m_clipLengths[ vfsPath ] = length;
    return length;
}

/*-------------------------------------------------------------------------*/

Float32
CAudioPreview::GetEffectLength( const AUDIO::CAudioFxDefinition& definition )
{GUCEF_TRACE;

    if ( 0 == definition.loopCount )
        return -1.0f;
    Float32 once = 0.0f;
    for ( size_t v=0; v<definition.variations.size(); ++v )
    {
        const Float32 clip = GetClipLength( definition.variations[ v ].clip );
        if ( AUDIO::AUDIOFXPLAYMODE_SEQUENCE == definition.playMode )
            once += clip;
        else
            once = clip > once ? clip : once;
    }
    return definition.delay + once * (Float32) definition.loopCount;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
