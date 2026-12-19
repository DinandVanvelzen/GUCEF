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

#ifndef ASSETWORKBENCHLIB_CAUDIOPREVIEW_H
#define ASSETWORKBENCHLIB_CAUDIOPREVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_AUDIO_CAUDIOENGINE_H
#include "gucefAUDIO_CAudioEngine.h"
#define GUCEF_AUDIO_CAUDIOENGINE_H
#endif /* GUCEF_AUDIO_CAUDIOENGINE_H ? */

#ifndef GUCEF_AUDIO_CAUDIOSETTINGS_H
#include "gucefAUDIO_CAudioSettings.h"
#define GUCEF_AUDIO_CAUDIOSETTINGS_H
#endif /* GUCEF_AUDIO_CAUDIOSETTINGS_H ? */

#ifndef GUCEF_AUDIO_CAUDIOFXPLAYER_H
#include "gucefAUDIO_CAudioFxPlayer.h"
#define GUCEF_AUDIO_CAUDIOFXPLAYER_H
#endif /* GUCEF_AUDIO_CAUDIOFXPLAYER_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {
class CVfsAudioFxClipLoader;
}
}
namespace ASSETWORKBENCH {

class CIWorkbenchStage;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The audio of the workbench previews: one audio engine on the device of the audio settings (the null driver for a
 *  silent session: a capture, a test), its listener at the camera of the stage, an audio effect library and the player
 *  of the audio effects. The effect preview plays the sounds of special effects and audio effects through it, the
 *  asset presenter the audio files that are opened.
 *
 *  Use it on the thread that renders: the engine runs cooperatively and Update() pumps it.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CAudioPreview
{
    public:

    CAudioPreview( void );
    ~CAudioPreview();

    /**
     *  Opens the device of 'settings' (its driver, or the first driver that opens when it names none) and starts it.
     *  'silent' takes the null driver: the sounds play, nothing is heard. False when no device opens (logged); the
     *  previews then play without sound.
     */
    bool Initialize( const AUDIO::CAudioSettings& settings, bool silent );

    void Shutdown( void );

    bool IsInitialized( void ) const;

    /** The name of the driver that plays; empty before Initialize() */
    const CORE::CString& GetDriverName( void ) const;

    /** The stage whose first view camera the listener follows (GetViewCamera(); not owned); NULL keeps the listener where it is */
    void SetStage( const CIWorkbenchStage* stage );

    /**
     *  Moves the listener to the camera, advances the audio effects by 'deltaSeconds' and pumps the engine. The null driver
     *  has no clock of its own: it renders the time that passed, so the sounds of a silent session play out and end as
     *  they would be heard
     */
    void Update( Float32 deltaSeconds );

    /** Silences every sound (a scrubbing time line); the sounds go on in silence */
    void SetMuted( bool muted );
    bool IsMuted( void ) const;

    AUDIO::CAudioFxLibrary& GetLibrary( void );
    const AUDIO::CAudioFxLibrary& GetLibrary( void ) const;

    /** NULL before Initialize() succeeded */
    AUDIO::CAudioFxPlayer* GetPlayer( void );
    AUDIO::CAudioEngine* GetEngine( void );

    /**
     *  Plays an audio file of the VFS (wav, flac, ogg, opus, mp3) or an audio effect file (.gupafx) once, without a place
     *  (2D), stopping the one PlayFile() played before. False when it cannot be read or nothing plays
     */
    bool PlayFile( const CORE::CString& vfsPath );

    /** Stops what PlayFile() plays */
    void StopFile( void );

    bool IsFilePlaying( void ) const;

    /**
     *  Seconds an audio effect lasts with its default parameters, over its graph: the longest over a number of seeds
     *  for one that picks at random; < 0 for one that plays until stopped
     */
    Float32 GetEffectLength( const AUDIO::CAudioFxDefinition& definition );

    private:

    CAudioPreview( const CAudioPreview& src );
    CAudioPreview& operator=( const CAudioPreview& src );

    AUDIO::CAudioEngine m_engine;
    AUDIO::CAudioFxPlayer m_player;
    AUDIO::CAudioFxLibrary m_library;
    PLUGINGLUE::OGRE::CVfsAudioFxClipLoader* m_loader;
    const CIWorkbenchStage* m_stage;
    CORE::CString m_driverName;
    AUDIO::CAudioFxPlayer::THandle m_fileHandle;
    bool m_initialized;
    Float64 m_nullFramesOwed;                       /**< the part of a frame the null device is behind the time */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CAUDIOPREVIEW_H ? */
