/*
 *  AssetWorkbenchLib: plays effect definitions (.gupvfx) on the stage of the workbench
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

#include <algorithm>

#include <Ogre.h>
#include <OgreParticleSystem.h>
#include <OgreParticleSystemManager.h>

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

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREPARTICLESTEPPING_H
#include "pluginglueOGRE_COgreParticleStepping.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREPARTICLESTEPPING_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREPARTICLESTEPPING_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETMOUNTER_H
#include "AssetWorkbenchLib_CAssetMounter.h"
#define ASSETWORKBENCHLIB_CASSETMOUNTER_H
#endif /* ASSETWORKBENCHLIB_CASSETMOUNTER_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELANIMATOR_H
#include "AssetWorkbenchLib_CModelAnimator.h"
#define ASSETWORKBENCHLIB_CMODELANIMATOR_H
#endif /* ASSETWORKBENCHLIB_CMODELANIMATOR_H ? */

#ifndef ASSETWORKBENCHLIB_CPARTICLEPREVIEW_H
#include "AssetWorkbenchLib_CParticlePreview.h"
#define ASSETWORKBENCHLIB_CPARTICLEPREVIEW_H
#endif /* ASSETWORKBENCHLIB_CPARTICLEPREVIEW_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETWORKBENCHLIB_CAUDIOPREVIEW_H
#include "AssetWorkbenchLib_CAudioPreview.h"
#define ASSETWORKBENCHLIB_CAUDIOPREVIEW_H
#endif /* ASSETWORKBENCHLIB_CAUDIOPREVIEW_H ? */

#include "AssetWorkbenchLib_CEffectPreview.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CEffectPreview::ClipName = "effect";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef PLUGINGLUE::OGRE::CEffectDefinition TDefinition;
typedef PLUGINGLUE::OGRE::SEffectLayer TLayer;
typedef PLUGINGLUE::OGRE::CSpecialEffectDefinition TSpecialDefinition;
typedef PLUGINGLUE::OGRE::SSpecialEffectPart TSpecialPart;

/** The time line length of an effect that plays until stopped, when its layers say nothing longer */
const Float32 UntilStoppedLength = 4.0f;

const Float32 MinimumLength = 1.0f;
const Float32 MaximumLength = 60.0f;

bool
IsEffectFile( const CORE::CString& path )
{
    return CEffectPreview::EFFECTKIND_ANY != CEffectPreview::KindOfFile( path );
}

/** The seed of the sounds of an effect: the same for every play of the id, so a scrub hears what a play hears */
UInt32
SeedOf( const CORE::CString& id )
{
    UInt32 hash = 2166136261u;
    const char* text = id.C_String();
    for ( UInt32 i=0; i<id.Length(); ++i )
        hash = ( hash ^ (UInt8) text[ i ] ) * 16777619u;
    return 0 != hash ? hash : 1;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CEffectPreview::EEffectKind
CEffectPreview::KindOfFile( const CORE::CString& path )
{GUCEF_TRACE;

    const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( path ).Lowercase();
    if ( extension == TDefinition::FileExtension )
        return EFFECTKIND_VISUAL;
    if ( extension == TSpecialDefinition::FileExtension )
        return EFFECTKIND_SPECIAL;
    if ( extension == AUDIO::CAudioFxDefinition::FileExtension )
        return EFFECTKIND_AUDIO;
    return EFFECTKIND_ANY;
}

/*-------------------------------------------------------------------------*/

CEffectPreview::CEffectPreview( void )
    : m_library()
    , m_player()
    , m_animator( GUCEF_NULL )
    , m_paths()
    , m_specialLibrary()
    , m_specialPlayer()
    , m_audio( GUCEF_NULL )
    , m_kind( EFFECTKIND_ANY )
    , m_effect()
    , m_special()
    , m_audioEffect()
    , m_handle( 0 )
    , m_specialHandle( 0 )
    , m_audioHandle( 0 )
    , m_playedTarget( 0 )
    , m_host( HOST_NONE )
    , m_hostPosition( Ogre::Vector3::ZERO )
    , m_beamTarget( Ogre::Vector3::ZERO )
    , m_hasBeamTarget( false )
    , m_stacks( 1 )
    , m_radius( 2.0f )
    , m_time( 0.0f )
    , m_timeInMs( 0 )
    , m_hasTime( false )
    , m_ownClip( false )
    , m_animatorEffects( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEffectPreview::~CEffectPreview()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
CEffectPreview::Initialize( Ogre::SceneManager* sceneManager, Ogre::Camera* camera, CModelAnimator* animator )
{GUCEF_TRACE;

    if ( GUCEF_NULL == sceneManager || m_player.IsInitialized() )
        return false;
    if ( !m_player.Initialize( sceneManager, &m_library ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CEffectPreview: The effect player cannot be started on the stage" );
        return false;
    }
    m_player.SetCamera( camera );
    InitializeSpecialPlayer();
    m_animator = animator;
    ConnectAnimator();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::InitializeSpecialPlayer( void )
{GUCEF_TRACE;

    if ( m_specialPlayer.IsInitialized() )
        m_specialPlayer.Shutdown();
    if ( !m_player.IsInitialized() )
        return;
    AUDIO::CAudioFxPlayer* audioPlayer = GUCEF_NULL != m_audio ? m_audio->GetPlayer() : GUCEF_NULL;
    const AUDIO::CAudioFxLibrary* audioLibrary = GUCEF_NULL != audioPlayer ? &m_audio->GetLibrary() : GUCEF_NULL;
    if ( !m_specialPlayer.Initialize( &m_specialLibrary, &m_player, audioLibrary, audioPlayer ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CEffectPreview: The special effect player cannot be started" );
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::SetAudio( CAudioPreview* audio )
{GUCEF_TRACE;

    if ( audio == m_audio )
        return;
    StopPlayed();
    m_audio = audio;
    InitializeSpecialPlayer();
}

/*-------------------------------------------------------------------------*/

CAudioPreview*
CEffectPreview::GetAudio( void ) const
{GUCEF_TRACE;

    return m_audio;
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::SetMuted( bool muted )
{GUCEF_TRACE;

    // only the sounds of the selected effect make the time line's mute: a visual effect leaves the audio preview alone
    if ( GUCEF_NULL != m_audio && ( EFFECTKIND_SPECIAL == m_kind || EFFECTKIND_AUDIO == m_kind ) && muted != m_audio->IsMuted() )
        m_audio->SetMuted( muted );
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::Shutdown( void )
{GUCEF_TRACE;

    // the animator's target goes from the player before the player's objects do
    if ( GUCEF_NULL != m_animator && m_animator->GetEffectPlayer() == &m_player )
        m_animator->SetEffectPlayer( GUCEF_NULL );
    m_animator = GUCEF_NULL;
    StopPlayed();
    if ( m_specialPlayer.IsInitialized() )
        m_specialPlayer.Shutdown();
    if ( m_player.IsInitialized() )
        m_player.Shutdown();
}

/*-------------------------------------------------------------------------*/

bool
CEffectPreview::IsInitialized( void ) const
{GUCEF_TRACE;

    return m_player.IsInitialized();
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRE::CEffectLibrary&
CEffectPreview::GetLibrary( void )
{GUCEF_TRACE;

    return m_library;
}

/*-------------------------------------------------------------------------*/

const PLUGINGLUE::OGRE::CEffectLibrary&
CEffectPreview::GetLibrary( void ) const
{GUCEF_TRACE;

    return m_library;
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRE::CSpecialEffectLibrary&
CEffectPreview::GetSpecialLibrary( void )
{GUCEF_TRACE;

    return m_specialLibrary;
}

/*-------------------------------------------------------------------------*/

const PLUGINGLUE::OGRE::CSpecialEffectLibrary&
CEffectPreview::GetSpecialLibrary( void ) const
{GUCEF_TRACE;

    return m_specialLibrary;
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::GetEffectIds( CORE::CString::StringVector& ids ) const
{GUCEF_TRACE;

    CORE::CString::StringSet all;
    PLUGINGLUE::OGRE::CEffectLibrary::TStringVector visual;
    m_library.GetIds( visual );
    all.insert( visual.begin(), visual.end() );
    PLUGINGLUE::OGRE::CSpecialEffectLibrary::TStringVector special;
    m_specialLibrary.GetIds( special );
    all.insert( special.begin(), special.end() );
    if ( GUCEF_NULL != m_audio )
    {
        AUDIO::CAudioFxLibrary::TStringVector audio;
        m_audio->GetLibrary().GetIds( audio );
        all.insert( audio.begin(), audio.end() );
    }
    ids.clear();
    ids.insert( ids.end(), all.begin(), all.end() );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPreview::LoadFile( const CORE::CString& vfsPath, CORE::CString& id )
{GUCEF_TRACE;

    id.Clear();
    const CORE::CString path = CAssetMounter::NormalizePath( vfsPath );
    const EEffectKind kind = KindOfFile( path );
    // read as the libraries read them (CEffectLibrary::LoadFile() and the others), keeping the id for the path
    CORE::CDataNode tree;
    bool read = VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( tree, path, "json" );
    if ( read && EFFECTKIND_SPECIAL == kind )
    {
        TSpecialDefinition definition;
        read = PLUGINGLUE::OGRE::CSpecialEffectLibrary::ReadDefinition( tree, definition ) && m_specialLibrary.Add( definition );
        if ( read )
        {
            id = definition.id;
            // the parts are the visual and audio effects next to it (a cooked asset folder)
            PLUGINGLUE::OGRE::CSpecialEffectLibrary::TStringVector failed;
            m_specialLibrary.LoadDirectory( ASSETCONVERTER::CVfsPaths::FolderOf( path ), false, &m_library,
                                            GUCEF_NULL != m_audio ? &m_audio->GetLibrary() : GUCEF_NULL, &failed );
            for ( size_t f=0; f<failed.size(); ++f )
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CEffectPreview: The effect " << failed[ f ] << " next to " << path << " cannot be read" );
        }
    }
    else
    if ( read && EFFECTKIND_AUDIO == kind )
    {
        AUDIO::CAudioFxDefinition definition;
        read = GUCEF_NULL != m_audio && AUDIO::CAudioFxLibrary::ReadDefinition( tree, definition );
        if ( read )
        {
            AUDIO::CAudioFxLibrary::ResolveClips( definition, ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
            read = m_audio->GetLibrary().Add( definition );
            id = definition.id;
        }
    }
    else
    if ( read )
    {
        TDefinition definition;
        read = PLUGINGLUE::OGRE::CEffectLibrary::ReadDefinition( tree, definition ) && m_library.Add( definition );
        id = definition.id;
    }
    if ( !read )
    {
        id.Clear();
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CEffectPreview: The effect " << path << " cannot be read" );
        return false;
    }
    m_paths[ id ] = path;
    // the selected effect from this file shows what the file says now
    if ( HasEffect() && GetEffectId() == id && kind == m_kind )
        SetEffect( id, m_kind );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::FindEffectFiles( const CAssetMounter& mounter, CORE::CString::StringVector& vfsPaths, UInt32 maxFiles )
{GUCEF_TRACE;

    vfsPaths.clear();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString::StringSet seen;
    const char* const extensions[] = { TDefinition::FileExtension, TSpecialDefinition::FileExtension, AUDIO::CAudioFxDefinition::FileExtension };
    for ( UInt32 m=0; m<mounter.GetMountCount() && (UInt32) vfsPaths.size() < maxFiles; ++m )
    {
        const CAssetMounter::SMount& mount = mounter.GetMount( m );
        for ( size_t e=0; e<sizeof( extensions ) / sizeof( extensions[ 0 ] ); ++e )
        {
            CORE::CString::StringVector files;
            vfs.GetFileList( files, mount.mountPoint, true, true, CORE::CString( "*." ) + extensions[ e ], maxFiles );
            for ( size_t f=0; f<files.size() && (UInt32) vfsPaths.size() < maxFiles; ++f )
            {
                const CORE::CString path = CAssetMounter::NormalizePath( files[ f ] );
                if ( IsEffectFile( path ) && seen.insert( path ).second )
                    vfsPaths.push_back( path );
            }
        }
    }
    std::sort( vfsPaths.begin(), vfsPaths.end() );
}

/*-------------------------------------------------------------------------*/

UInt32
CEffectPreview::LoadMountedEffects( CAssetMounter& mounter )
{GUCEF_TRACE;

    CORE::CString::StringVector paths;
    FindEffectFiles( mounter, paths );
    UInt32 read = 0;
    for ( size_t p=0; p<paths.size(); ++p )
    {
        CORE::CString id;
        if ( !LoadFile( paths[ p ], id ) )
            continue;
        ++read;
        // the particle templates and materials of an effect are in the scripts next to it (a cooked asset folder)
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( paths[ p ], relative );
        if ( !group.IsNULLOrEmpty() )
            CParticlePreview::ParseScriptsNear( group, relative );
    }
    return read;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CEffectPreview::GetPathOf( const CORE::CString& id ) const
{GUCEF_TRACE;

    TPathMap::const_iterator i = m_paths.find( id );
    return i != m_paths.end() ? (*i).second : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPreview::ApplyDefinition( const PLUGINGLUE::OGRE::CEffectDefinition& definition )
{GUCEF_TRACE;

    if ( !m_library.Add( definition ) )
        return false;
    if ( EFFECTKIND_VISUAL == m_kind && !m_effect.IsNULL() && m_effect->id == definition.id )
        SetEffect( definition.id, EFFECTKIND_VISUAL );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPreview::SaveDefinition( const PLUGINGLUE::OGRE::CEffectDefinition& definition, const CORE::CString& vfsPath )
{GUCEF_TRACE;

    const CORE::CString path = CAssetMounter::NormalizePath( vfsPath );
    if ( !PLUGINGLUE::OGRE::CEffectLibrary::SaveFile( definition, path ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CEffectPreview: The effect " << definition.id << " cannot be saved to " << path );
        return false;
    }
    m_paths[ definition.id ] = path;
    return ApplyDefinition( definition );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPreview::SetEffect( const CORE::CString& id, EEffectKind kind )
{GUCEF_TRACE;

    if ( EFFECTKIND_ANY == kind || EFFECTKIND_SPECIAL == kind )
    {
        const PLUGINGLUE::OGRE::TSpecialEffectDefinitionPtr special = m_specialLibrary.Find( id );
        if ( !special.IsNULL() )
        {
            StopPlayed();
            Forget();
            m_special = special;
            m_kind = EFFECTKIND_SPECIAL;
            PlayAt( m_hasTime ? m_time : 0.0f );
            return true;
        }
    }
    if ( EFFECTKIND_ANY == kind || EFFECTKIND_VISUAL == kind )
    {
        const PLUGINGLUE::OGRE::TEffectDefinitionPtr definition = m_library.Find( id );
        if ( !definition.IsNULL() )
            return SetEffect( definition );
    }
    if ( ( EFFECTKIND_ANY == kind || EFFECTKIND_AUDIO == kind ) && GUCEF_NULL != m_audio )
    {
        const AUDIO::TAudioFxDefinitionPtr audio = m_audio->GetLibrary().Find( id );
        if ( !audio.IsNULL() )
        {
            StopPlayed();
            Forget();
            m_audioEffect = audio;
            m_kind = EFFECTKIND_AUDIO;
            PlayAt( m_hasTime ? m_time : 0.0f );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::Forget( void )
{GUCEF_TRACE;

    // an audio effect leaves the audio preview as it found it
    SetMuted( false );
    m_effect = PLUGINGLUE::OGRE::TEffectDefinitionPtr();
    m_special = PLUGINGLUE::OGRE::TSpecialEffectDefinitionPtr();
    m_audioEffect = AUDIO::TAudioFxDefinitionPtr();
    m_kind = EFFECTKIND_ANY;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPreview::SetEffect( const PLUGINGLUE::OGRE::TEffectDefinitionPtr& definition )
{GUCEF_TRACE;

    if ( definition.IsNULL() )
    {
        ClearEffect();
        return false;
    }
    StopPlayed();
    Forget();
    m_effect = definition;
    m_kind = EFFECTKIND_VISUAL;
    PlayAt( m_hasTime ? m_time : 0.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::ClearEffect( void )
{GUCEF_TRACE;

    StopPlayed();
    Forget();
}

/*-------------------------------------------------------------------------*/

bool
CEffectPreview::HasEffect( void ) const
{GUCEF_TRACE;

    return EFFECTKIND_ANY != m_kind;
}

/*-------------------------------------------------------------------------*/

CEffectPreview::EEffectKind
CEffectPreview::GetEffectKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

const PLUGINGLUE::OGRE::TSpecialEffectDefinitionPtr&
CEffectPreview::GetSpecialEffect( void ) const
{GUCEF_TRACE;

    return m_special;
}

/*-------------------------------------------------------------------------*/

const AUDIO::TAudioFxDefinitionPtr&
CEffectPreview::GetAudioEffect( void ) const
{GUCEF_TRACE;

    return m_audioEffect;
}

/*-------------------------------------------------------------------------*/

const PLUGINGLUE::OGRE::TEffectDefinitionPtr&
CEffectPreview::GetEffect( void ) const
{GUCEF_TRACE;

    return m_effect;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CEffectPreview::GetEffectId( void ) const
{GUCEF_TRACE;

    switch ( m_kind )
    {
        case EFFECTKIND_VISUAL: return m_effect->id;
        case EFFECTKIND_SPECIAL: return m_special->id;
        case EFFECTKIND_AUDIO: return m_audioEffect->id;
        default: return CORE::CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

Float32
CEffectPreview::GetVisualLength( const PLUGINGLUE::OGRE::CEffectDefinition& definition, bool withParticleLife ) const
{GUCEF_TRACE;

    Float32 length = definition.GetLength();
    if ( length <= 0.0f )
        length = UntilStoppedLength;

    // the particles a layer emits last live on after it: their life is in the template, which Ogre knows once its script is parsed
    if ( withParticleLife && !definition.looping && GUCEF_NULL != Ogre::ParticleSystemManager::getSingletonPtr() )
    {
        for ( size_t l=0; l<definition.layers.size(); ++l )
        {
            const TLayer& layer = definition.layers[ l ];
            if ( PLUGINGLUE::OGRE::EFFECTLAYERKIND_PARTICLE != layer.kind || layer.particleTemplate.IsNULLOrEmpty() )
                continue;
            const Ogre::ParticleSystem* templ = Ogre::ParticleSystemManager::getSingleton().getTemplate( layer.particleTemplate.STL_String() );
            if ( GUCEF_NULL == templ )
                continue;
            Float32 layerEnd = layer.duration > 0.0f ? layer.startTime + layer.duration : ( definition.duration > 0.0f ? definition.duration : length );
            Float32 life = 0.0f;
            for ( unsigned short e=0; e<templ->getNumEmitters(); ++e )
            {
                const Float32 ttl = (Float32) templ->getEmitter( e )->getMaxTimeToLive();
                life = ttl > life ? ttl : life;
            }
            // an emitter without a duration of its own: one emission cycle as the stepping measures it
            if ( life <= 0.0f )
                life = PLUGINGLUE::OGRE::COgreParticleStepping::GetLength( *templ );
            layerEnd += life;
            length = layerEnd > length ? layerEnd : length;
        }
    }
    return length;
}

/*-------------------------------------------------------------------------*/

Float32
CEffectPreview::GetAudioLength( const AUDIO::CAudioFxDefinition& definition ) const
{GUCEF_TRACE;

    const Float32 length = GUCEF_NULL != m_audio ? m_audio->GetEffectLength( definition ) : -1.0f;
    return length > 0.0f ? length : UntilStoppedLength;
}

/*-------------------------------------------------------------------------*/

Float32
CEffectPreview::GetSpecialLength( const PLUGINGLUE::OGRE::CSpecialEffectDefinition& definition ) const
{GUCEF_TRACE;

    if ( definition.duration > 0.0f )
        return definition.duration;
    // until the last part ends
    Float32 length = 0.0f;
    for ( size_t p=0; p<definition.parts.size(); ++p )
    {
        const TSpecialPart& part = definition.parts[ p ];
        Float32 partLength = UntilStoppedLength;
        if ( PLUGINGLUE::OGRE::SPECIALEFFECTPART_VFX == part.kind )
        {
            const PLUGINGLUE::OGRE::TEffectDefinitionPtr visual = m_library.Find( part.effect );
            if ( !visual.IsNULL() )
                partLength = GetVisualLength( *visual, true );
        }
        else
        if ( GUCEF_NULL != m_audio )
        {
            const AUDIO::TAudioFxDefinitionPtr audio = m_audio->GetLibrary().Find( part.effect );
            if ( !audio.IsNULL() )
                partLength = GetAudioLength( *audio );
        }
        const Float32 end = part.startTime + partLength;
        length = end > length ? end : length;
    }
    return length > 0.0f ? length : UntilStoppedLength;
}

/*-------------------------------------------------------------------------*/

UInt32
CEffectPreview::GetEffectLengthInMs( void ) const
{GUCEF_TRACE;

    Float32 length = 0.0f;
    switch ( m_kind )
    {
        case EFFECTKIND_VISUAL: length = GetVisualLength( *m_effect, true ); break;
        case EFFECTKIND_SPECIAL: length = GetSpecialLength( *m_special ); break;
        case EFFECTKIND_AUDIO: length = GetAudioLength( *m_audioEffect ); break;
        default: return 0;
    }
    length = length < MinimumLength ? MinimumLength : ( length > MaximumLength ? MaximumLength : length );
    return (UInt32) ( length * 1000.0f + 0.5f );
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::SetHost( EHost host )
{GUCEF_TRACE;

    if ( host == m_host )
        return;
    m_host = host;
    ConnectAnimator();
    if ( HasEffect() )
        PlayAt( m_time );
}

/*-------------------------------------------------------------------------*/

CEffectPreview::EHost
CEffectPreview::GetHost( void ) const
{GUCEF_TRACE;

    return m_host;
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::SetHostPosition( const Ogre::Vector3& position )
{GUCEF_TRACE;

    m_hostPosition = position;
    if ( HasEffect() && 0 == m_playedTarget )
        PlayAt( m_time );
}

/*-------------------------------------------------------------------------*/

const Ogre::Vector3&
CEffectPreview::GetHostPosition( void ) const
{GUCEF_TRACE;

    return m_hostPosition;
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRE::TEffectTargetId
CEffectPreview::GetCharacterTarget( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_animator || m_animator->GetEffectPlayer() != &m_player )
        return 0;
    return m_animator->GetEffectTarget();
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::SetAnimatorEffects( bool on )
{GUCEF_TRACE;

    m_animatorEffects = on;
    ConnectAnimator();
}

/*-------------------------------------------------------------------------*/

bool
CEffectPreview::IsAnimatorEffects( void ) const
{GUCEF_TRACE;

    return m_animatorEffects;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPreview::IsAnimatorConnected( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_animator && m_animator->GetEffectPlayer() == &m_player;
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::ConnectAnimator( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_animator )
        return;
    const bool wanted = m_player.IsInitialized() && ( m_animatorEffects || HOST_CHARACTER == m_host );
    if ( wanted == IsAnimatorConnected() )
        return;
    // the effect that plays on the character goes with its target
    if ( !wanted && 0 != m_playedTarget )
        StopPlayed();
    m_animator->SetEffectPlayer( wanted ? &m_player : GUCEF_NULL );
    m_player.Update( 0.0f );
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::StopPlayed( void )
{GUCEF_TRACE;

    if ( 0 != m_specialHandle && m_specialPlayer.IsInitialized() )
        m_specialPlayer.Stop( m_specialHandle, true );
    if ( 0 != m_handle && m_player.IsInitialized() )
        m_player.Stop( m_handle, true );
    AUDIO::CAudioFxPlayer* audioPlayer = GUCEF_NULL != m_audio ? m_audio->GetPlayer() : GUCEF_NULL;
    if ( 0 != m_audioHandle && GUCEF_NULL != audioPlayer )
        audioPlayer->Stop( m_audioHandle );
    m_handle = 0;
    m_specialHandle = 0;
    m_audioHandle = 0;
    m_playedTarget = 0;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPreview::HasPlayed( void ) const
{GUCEF_TRACE;

    return 0 != m_handle || 0 != m_specialHandle || 0 != m_audioHandle;
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::PlayAt( Float32 startAge )
{GUCEF_TRACE;

    StopPlayed();
    if ( !HasEffect() || !m_player.IsInitialized() )
        return;
    PLUGINGLUE::OGRE::CEffectPlayer::SPlayParams params;
    params.stacks = m_stacks;
    params.radius = m_radius;
    params.startAge = startAge > 0.0f ? startAge : 0.0f;
    const PLUGINGLUE::OGRE::TEffectTargetId target = HOST_CHARACTER == m_host ? GetCharacterTarget() : 0;
    if ( EFFECTKIND_SPECIAL == m_kind && m_specialPlayer.IsInitialized() )
    {
        PLUGINGLUE::OGRE::CSpecialEffectPlayer::SPlayParams specialParams;
        specialParams.visual = params;
        specialParams.seed = SeedOf( m_special->id );
        if ( 0 != target )
            m_specialHandle = m_specialPlayer.Play( m_special, target, specialParams );
        else
            m_specialHandle = m_specialPlayer.PlayAt( m_special, m_hostPosition, Ogre::Quaternion::IDENTITY, specialParams );
        m_playedTarget = 0 != m_specialHandle ? target : 0;
        // the beam end goes to the visual parts that started
        GUCEF::vector< UInt32 > parts;
        if ( 0 != m_specialHandle && m_hasBeamTarget && m_specialPlayer.GetPartHandles( m_specialHandle, parts ) )
            for ( size_t p=0; p<parts.size() && p<m_special->parts.size(); ++p )
                if ( 0 != parts[ p ] && PLUGINGLUE::OGRE::SPECIALEFFECTPART_VFX == m_special->parts[ p ].kind )
                    m_player.SetBeamEnd( parts[ p ], m_beamTarget );
        m_specialPlayer.Update( 0.0f );
    }
    else
    if ( EFFECTKIND_AUDIO == m_kind )
    {
        AUDIO::CAudioFxPlayer* audioPlayer = GUCEF_NULL != m_audio ? m_audio->GetPlayer() : GUCEF_NULL;
        if ( GUCEF_NULL != audioPlayer )
        {
            // at the ground point of the character, else at the host position
            Ogre::Vector3 position = m_hostPosition;
            const bool onTarget = 0 != target && m_player.GetAttachPoint( target, PLUGINGLUE::OGRE::EFFECTATTACH_GROUND, CORE::CString::Empty, Ogre::Vector3::ZERO, position );
            AUDIO::CAudioFxPlayer::SPlayParams audioParams;
            audioParams.startAge = params.startAge;
            audioParams.seed = SeedOf( m_audioEffect->id );
            audioParams.hasPosition = true;
            audioParams.position = AUDIO::CAudioFxPlayer::TPoint3( position.x, position.y, position.z );
            m_audioHandle = audioPlayer->Play( m_audioEffect, audioParams );
            m_playedTarget = 0 != m_audioHandle && onTarget ? target : 0;
        }
    }
    else
    if ( EFFECTKIND_VISUAL == m_kind )
    {
        if ( 0 != target )
            m_handle = m_player.Play( m_effect, target, params );
        else
            m_handle = m_player.PlayAt( m_effect, m_hostPosition, Ogre::Quaternion::IDENTITY, params );
        m_playedTarget = 0 != m_handle ? target : 0;
        if ( 0 != m_handle && m_hasBeamTarget )
            m_player.SetBeamEnd( m_handle, m_beamTarget );
    }
    // placed now, so a paused time line shows it
    m_player.Update( 0.0f );
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::Play( void )
{GUCEF_TRACE;

    PlayAt( m_time );
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::Stop( bool immediate )
{GUCEF_TRACE;

    if ( immediate )
    {
        StopPlayed();
        return;
    }
    // the visual parts fade out; sounds stop
    if ( 0 != m_specialHandle && m_specialPlayer.IsInitialized() )
        m_specialPlayer.Stop( m_specialHandle, false );
    if ( 0 != m_handle && m_player.IsInitialized() )
        m_player.Stop( m_handle, false );
    AUDIO::CAudioFxPlayer* audioPlayer = GUCEF_NULL != m_audio ? m_audio->GetPlayer() : GUCEF_NULL;
    if ( 0 != m_audioHandle && GUCEF_NULL != audioPlayer )
        audioPlayer->Stop( m_audioHandle );
    m_audioHandle = 0;
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::Restart( void )
{GUCEF_TRACE;

    PlayAt( 0.0f );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPreview::IsPlaying( void ) const
{GUCEF_TRACE;

    if ( 0 != m_specialHandle )
        return m_specialPlayer.IsInitialized() && m_specialPlayer.IsPlaying( m_specialHandle );
    if ( 0 != m_audioHandle )
    {
        const AUDIO::CAudioFxPlayer* audioPlayer = GUCEF_NULL != m_audio ? m_audio->GetPlayer() : GUCEF_NULL;
        return GUCEF_NULL != audioPlayer && audioPlayer->IsPlaying( m_audioHandle );
    }
    return 0 != m_handle && m_player.IsInitialized() && m_player.IsPlaying( m_handle );
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::SetStacks( UInt32 stacks )
{GUCEF_TRACE;

    m_stacks = stacks;
    if ( 0 != m_handle )
        m_player.SetStacks( m_handle, stacks );
}

/*-------------------------------------------------------------------------*/

UInt32
CEffectPreview::GetStacks( void ) const
{GUCEF_TRACE;

    return m_stacks;
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::GetParameters( AUDIO::CAudioFxDefinition::TParameterVector& parameters ) const
{GUCEF_TRACE;

    parameters.clear();
    if ( GUCEF_NULL == m_audio )
        return;
    GUCEF::vector< AUDIO::TAudioFxDefinitionPtr > effects;
    if ( EFFECTKIND_AUDIO == m_kind && !m_audioEffect.IsNULL() )
        effects.push_back( m_audioEffect );
    if ( EFFECTKIND_SPECIAL == m_kind && !m_special.IsNULL() )
    {
        for ( size_t p=0; p<m_special->parts.size(); ++p )
        {
            if ( PLUGINGLUE::OGRE::SPECIALEFFECTPART_AFX != m_special->parts[ p ].kind )
                continue;
            const AUDIO::TAudioFxDefinitionPtr effect = m_audio->GetLibrary().Find( m_special->parts[ p ].effect );
            if ( !effect.IsNULL() )
                effects.push_back( effect );
        }
    }
    for ( size_t e=0; e<effects.size(); ++e )
    {
        for ( size_t p=0; p<effects[ e ]->parameters.size(); ++p )
        {
            bool known = false;
            for ( size_t k=0; k<parameters.size() && !known; ++k )
                known = parameters[ k ].name == effects[ e ]->parameters[ p ].name;
            if ( !known )
                parameters.push_back( effects[ e ]->parameters[ p ] );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CEffectPreview::SetParameter( const CORE::CString& name, Float32 value )
{GUCEF_TRACE;

    AUDIO::CAudioFxPlayer* player = GUCEF_NULL != m_audio ? m_audio->GetPlayer() : GUCEF_NULL;
    if ( GUCEF_NULL == player || name.IsNULLOrEmpty() )
        return false;
    player->SetGlobalParameter( name, value );
    m_parameters[ name ] = value;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPreview::GetParameter( const CORE::CString& name, Float32& value ) const
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, Float32 >::const_iterator found = m_parameters.find( name );
    if ( found != m_parameters.end() )
    {
        value = (*found).second;
        return true;
    }
    AUDIO::CAudioFxDefinition::TParameterVector parameters;
    GetParameters( parameters );
    for ( size_t p=0; p<parameters.size(); ++p )
    {
        if ( parameters[ p ].name == name && parameters[ p ].hasDefault )
        {
            value = parameters[ p ].defaultValue;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::SetQualityLevel( UInt32 level )
{GUCEF_TRACE;

    AUDIO::CAudioFxPlayer* player = GUCEF_NULL != m_audio ? m_audio->GetPlayer() : GUCEF_NULL;
    if ( GUCEF_NULL != player )
        player->SetQualityLevel( level );
}

/*-------------------------------------------------------------------------*/

UInt32
CEffectPreview::GetQualityLevel( void ) const
{GUCEF_TRACE;

    const AUDIO::CAudioFxPlayer* player = GUCEF_NULL != m_audio ? const_cast< CAudioPreview* >( m_audio )->GetPlayer() : GUCEF_NULL;
    return GUCEF_NULL != player ? player->GetQualityLevel() : 0;
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::SetRadius( Float32 radius )
{GUCEF_TRACE;

    m_radius = radius;
    if ( 0 != m_handle )
        m_player.SetRadius( m_handle, radius );
}

/*-------------------------------------------------------------------------*/

Float32
CEffectPreview::GetRadius( void ) const
{GUCEF_TRACE;

    return m_radius;
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::SetBeamTargetPosition( const Ogre::Vector3& position )
{GUCEF_TRACE;

    m_beamTarget = position;
    m_hasBeamTarget = true;
    if ( 0 != m_specialHandle )
        PlayAt( m_time );
    else
    if ( 0 != m_handle )
    {
        m_player.SetBeamEnd( m_handle, position );
        m_player.Update( 0.0f );
    }
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::ClearBeamTarget( void )
{GUCEF_TRACE;

    m_hasBeamTarget = false;
    if ( 0 != m_specialHandle )
        PlayAt( m_time );
    else
    if ( 0 != m_handle )
        m_player.SetBeamTargets( m_handle, GUCEF_NULL, 0 );
}

/*-------------------------------------------------------------------------*/

bool
CEffectPreview::HasBeamTarget( void ) const
{GUCEF_TRACE;

    return m_hasBeamTarget;
}

/*-------------------------------------------------------------------------*/

const Ogre::Vector3&
CEffectPreview::GetBeamTargetPosition( void ) const
{GUCEF_TRACE;

    return m_beamTarget;
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::OnTimelineTime( UInt32 timeInMs, bool continuous, UInt32 clipLengthInMs )
{GUCEF_TRACE;

    if ( !m_player.IsInitialized() )
        return;
    const Float32 seconds = 0.001f * (Float32) timeInMs;
    // the sounds are heard while the time line plays, not while it is scrubbed, stepped or paused
    SetMuted( !continuous );
    if ( continuous && m_hasTime && timeInMs >= m_timeInMs )
    {
        Advance( 0.001f * (Float32) ( timeInMs - m_timeInMs ) );
    }
    else
    if ( continuous && m_hasTime && clipLengthInMs > m_timeInMs )
    {
        // across the loop of the time line: the effects of the clip events run on, the selected effect starts again
        const Float32 delta = 0.001f * (Float32) ( clipLengthInMs - m_timeInMs + timeInMs );
        if ( m_specialPlayer.IsInitialized() )
            m_specialPlayer.Update( delta );
        m_player.Update( delta );
        if ( HasEffect() )
            PlayAt( seconds );
    }
    else
    {
        // a scrub, a step or a pause: what the time shows from the start
        if ( HasEffect() )
            PlayAt( seconds );
        else
            m_player.Update( 0.0f );
    }
    m_time = seconds;
    m_timeInMs = timeInMs;
    m_hasTime = true;
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::SetTime( Float32 seconds )
{GUCEF_TRACE;

    m_time = seconds > 0.0f ? seconds : 0.0f;
    m_timeInMs = (UInt32) ( m_time * 1000.0f + 0.5f );
    m_hasTime = true;
    PlayAt( m_time );
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::Advance( Float32 seconds )
{GUCEF_TRACE;

    if ( !m_player.IsInitialized() || seconds < 0.0f )
        return;
    // the special effects start their parts before the players advance them (CSpecialEffectPlayer::Update())
    if ( m_specialPlayer.IsInitialized() )
        m_specialPlayer.Update( seconds );
    m_player.Update( seconds );
    m_time += seconds;
    m_timeInMs = (UInt32) ( m_time * 1000.0f + 0.5f );
    m_hasTime = true;
    // a non-looping effect that ended is not in the players any more: forget its handle
    if ( 0 != m_handle && !m_player.IsPlaying( m_handle ) )
        m_handle = 0;
    if ( 0 != m_specialHandle && ( !m_specialPlayer.IsInitialized() || !m_specialPlayer.IsPlaying( m_specialHandle ) ) )
        m_specialHandle = 0;
    const AUDIO::CAudioFxPlayer* audioPlayer = GUCEF_NULL != m_audio ? m_audio->GetPlayer() : GUCEF_NULL;
    if ( 0 != m_audioHandle && ( GUCEF_NULL == audioPlayer || !audioPlayer->IsPlaying( m_audioHandle ) ) )
        m_audioHandle = 0;
    if ( !HasPlayed() )
        m_playedTarget = 0;
}

/*-------------------------------------------------------------------------*/

Float32
CEffectPreview::GetTime( void ) const
{GUCEF_TRACE;

    return m_time;
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::SetOwnClip( bool ownClip )
{GUCEF_TRACE;

    m_ownClip = ownClip;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPreview::HasOwnClip( void ) const
{GUCEF_TRACE;

    return m_ownClip;
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::Update( void )
{GUCEF_TRACE;

    if ( !m_player.IsInitialized() || !HasEffect() || HOST_CHARACTER != m_host )
        return;
    // the character came (a model was opened) or went: the effect moves to it, or to the host position
    const PLUGINGLUE::OGRE::TEffectTargetId target = GetCharacterTarget();
    if ( target != m_playedTarget && ( HasPlayed() || 0 != target ) )
        PlayAt( m_time );
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRE::CEffectPlayer&
CEffectPreview::GetPlayer( void )
{GUCEF_TRACE;

    return m_player;
}

/*-------------------------------------------------------------------------*/

const PLUGINGLUE::OGRE::CEffectPlayer&
CEffectPreview::GetPlayer( void ) const
{GUCEF_TRACE;

    return m_player;
}

/*-------------------------------------------------------------------------*/

const PLUGINGLUE::OGRE::CEffectPlayer::SStats&
CEffectPreview::GetStats( void ) const
{GUCEF_TRACE;

    return m_player.GetStats();
}

/*-------------------------------------------------------------------------*/

PLUGINGLUE::OGRE::CSpecialEffectPlayer&
CEffectPreview::GetSpecialPlayer( void )
{GUCEF_TRACE;

    return m_specialPlayer;
}

/*-------------------------------------------------------------------------*/

bool
CEffectPreview::GetPartHandles( GUCEF::vector< UInt32 >& handles ) const
{GUCEF_TRACE;

    handles.clear();
    return 0 != m_specialHandle && m_specialPlayer.IsInitialized() && m_specialPlayer.GetPartHandles( m_specialHandle, handles );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CEffectPreview::DescribeStats( void ) const
{GUCEF_TRACE;

    const PLUGINGLUE::OGRE::CEffectPlayer::SStats& stats = m_player.GetStats();
    return CORE::CString( IsPlaying() ? "Playing" : "Stopped" ) +
           " | effects " + CORE::UInt32ToString( stats.playing ) + ( stats.fading > 0 ? " (" + CORE::UInt32ToString( stats.fading ) + " fading)" : CORE::CString::Empty ) +
           " | particles " + CORE::UInt32ToString( stats.particles ) +
           " | Ogre objects " + CORE::UInt32ToString( stats.ogreObjectsCreated ) + " made, " + CORE::UInt32ToString( stats.ogreObjectsPooled ) + " pooled" +
           " | tint materials " + CORE::UInt32ToString( stats.tintMaterials ) +
           " | lights " + CORE::UInt32ToString( stats.lights ) +
           ( stats.evictions > 0 ? " | evicted " + CORE::UInt32ToString( stats.evictions ) : CORE::CString::Empty ) +
           ( GUCEF_NULL != m_audio && GUCEF_NULL != m_audio->GetPlayer() ? " | sounds " + CORE::UInt32ToString( m_audio->GetPlayer()->GetStats().plays ) + ( m_audio->IsMuted() ? " (muted)" : CORE::CString::Empty ) : CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

void
CEffectPreview::WriteInspectorData( CORE::CDataNode& root ) const
{GUCEF_TRACE;

    CORE::CDataNode* node = root.AddChild( "Effect" );
    if ( GUCEF_NULL == node )
        return;
    const PLUGINGLUE::OGRE::CEffectPlayer::SStats& stats = m_player.GetStats();
    static const char* const kindNames[] = { "none", "visual", "special", "audio" };
    node->SetAttribute( "Id", GetEffectId() );
    node->SetAttribute( "Kind", kindNames[ m_kind ] );
    node->SetAttribute( "File", HasEffect() ? GetPathOf( GetEffectId() ) : CORE::CString::Empty );
    node->SetAttribute( "Host", HOST_CHARACTER == m_host ? ( 0 != m_playedTarget ? "character" : "character (none shown)" ) : "none" );
    node->SetAttribute( "Playing", IsPlaying() ? "yes" : "no" );
    node->SetAttribute( "Time", CORE::FloatToString( m_time ) );
    node->SetAttribute( "LengthMs", CORE::UInt32ToString( GetEffectLengthInMs() ) );
    node->SetAttribute( "Effects", CORE::UInt32ToString( stats.playing ) );
    node->SetAttribute( "OgreObjects", CORE::UInt32ToString( stats.ogreObjectsCreated ) );
    node->SetAttribute( "Pooled", CORE::UInt32ToString( stats.ogreObjectsPooled ) );
    node->SetAttribute( "TintMaterials", CORE::UInt32ToString( stats.tintMaterials ) );
    node->SetAttribute( "Lights", CORE::UInt32ToString( stats.lights ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
