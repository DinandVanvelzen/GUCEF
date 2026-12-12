/*
 *  gucefAUDIO: GUCEF module providing audio playback, mixing and decoding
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_AUDIO_CAUDIOCODECREGISTRY_H
#include "gucefAUDIO_CAudioCodecRegistry.h"
#define GUCEF_AUDIO_CAUDIOCODECREGISTRY_H
#endif /* GUCEF_AUDIO_CAUDIOCODECREGISTRY_H ? */

#ifndef GUCEF_AUDIO_CAUDIODRIVERREGISTRY_H
#include "gucefAUDIO_CAudioDriverRegistry.h"
#define GUCEF_AUDIO_CAUDIODRIVERREGISTRY_H
#endif /* GUCEF_AUDIO_CAUDIODRIVERREGISTRY_H ? */

#ifndef GUCEF_AUDIO_CNULLAUDIODRIVER_H
#include "gucefAUDIO_CNullAudioDriver.h"
#define GUCEF_AUDIO_CNULLAUDIODRIVER_H
#endif /* GUCEF_AUDIO_CNULLAUDIODRIVER_H ? */

#ifndef GUCEF_AUDIO_CAUDIOENGINE_H
#include "gucefAUDIO_CAudioEngine.h"
#define GUCEF_AUDIO_CAUDIOENGINE_H
#endif /* GUCEF_AUDIO_CAUDIOENGINE_H ? */

#ifndef GUCEF_AUDIO_CWAVAUDIOCODEC_H
#include "gucefAUDIO_CWavAudioCodec.h"
#define GUCEF_AUDIO_CWAVAUDIOCODEC_H
#endif /* GUCEF_AUDIO_CWAVAUDIOCODEC_H ? */

#ifndef GUCEF_AUDIO_CRAWAUDIOCODEC_H
#include "gucefAUDIO_CRawAudioCodec.h"
#define GUCEF_AUDIO_CRAWAUDIOCODEC_H
#endif /* GUCEF_AUDIO_CRAWAUDIOCODEC_H ? */

#ifndef GUCEF_AUDIO_CAUDIOSTREAM_H
#include "gucefAUDIO_CAudioStream.h"
#define GUCEF_AUDIO_CAUDIOSTREAM_H
#endif /* GUCEF_AUDIO_CAUDIOSTREAM_H ? */

#ifndef GUCEF_AUDIO_CAUDIOCODECPLUGINMANAGER_H
#include "gucefAUDIO_CAudioCodecPluginManager.h"
#define GUCEF_AUDIO_CAUDIOCODECPLUGINMANAGER_H
#endif /* GUCEF_AUDIO_CAUDIOCODECPLUGINMANAGER_H ? */

#ifndef GUCEF_AUDIO_CAUDIOEFFECTREGISTRY_H
#include "gucefAUDIO_CAudioEffectRegistry.h"
#define GUCEF_AUDIO_CAUDIOEFFECTREGISTRY_H
#endif /* GUCEF_AUDIO_CAUDIOEFFECTREGISTRY_H ? */

#ifndef GUCEF_AUDIO_CTAUDIOEFFECTFACTORY_H
#include "gucefAUDIO_CTAudioEffectFactory.h"
#define GUCEF_AUDIO_CTAUDIOEFFECTFACTORY_H
#endif /* GUCEF_AUDIO_CTAUDIOEFFECTFACTORY_H ? */

#ifndef GUCEF_AUDIO_CLIMITEREFFECT_H
#include "gucefAUDIO_CLimiterEffect.h"
#define GUCEF_AUDIO_CLIMITEREFFECT_H
#endif /* GUCEF_AUDIO_CLIMITEREFFECT_H ? */

#ifndef GUCEF_AUDIO_CDYNAMICSLIMITEREFFECT_H
#include "gucefAUDIO_CDynamicsLimiterEffect.h"
#define GUCEF_AUDIO_CDYNAMICSLIMITEREFFECT_H
#endif /* GUCEF_AUDIO_CDYNAMICSLIMITEREFFECT_H ? */

#ifndef GUCEF_AUDIO_CCOMPRESSOREFFECT_H
#include "gucefAUDIO_CCompressorEffect.h"
#define GUCEF_AUDIO_CCOMPRESSOREFFECT_H
#endif /* GUCEF_AUDIO_CCOMPRESSOREFFECT_H ? */

#ifndef GUCEF_AUDIO_CEQUALIZEREFFECT_H
#include "gucefAUDIO_CEqualizerEffect.h"
#define GUCEF_AUDIO_CEQUALIZEREFFECT_H
#endif /* GUCEF_AUDIO_CEQUALIZEREFFECT_H ? */

#ifndef GUCEF_AUDIO_CFILTEREFFECT_H
#include "gucefAUDIO_CFilterEffect.h"
#define GUCEF_AUDIO_CFILTEREFFECT_H
#endif /* GUCEF_AUDIO_CFILTEREFFECT_H ? */

#ifndef GUCEF_AUDIO_CDELAYEFFECT_H
#include "gucefAUDIO_CDelayEffect.h"
#define GUCEF_AUDIO_CDELAYEFFECT_H
#endif /* GUCEF_AUDIO_CDELAYEFFECT_H ? */

#ifndef GUCEF_AUDIO_CDUCKEREFFECT_H
#include "gucefAUDIO_CDuckerEffect.h"
#define GUCEF_AUDIO_CDUCKEREFFECT_H
#endif /* GUCEF_AUDIO_CDUCKEREFFECT_H ? */

#ifndef GUCEF_AUDIO_CNOISEGATEEFFECT_H
#include "gucefAUDIO_CNoiseGateEffect.h"
#define GUCEF_AUDIO_CNOISEGATEEFFECT_H
#endif /* GUCEF_AUDIO_CNOISEGATEEFFECT_H ? */

#ifndef GUCEF_AUDIO_CNOISESUPPRESSOREFFECT_H
#include "gucefAUDIO_CNoiseSuppressorEffect.h"
#define GUCEF_AUDIO_CNOISESUPPRESSOREFFECT_H
#endif /* GUCEF_AUDIO_CNOISESUPPRESSOREFFECT_H ? */

#ifndef GUCEF_AUDIO_CAUTOMATICGAINEFFECT_H
#include "gucefAUDIO_CAutomaticGainEffect.h"
#define GUCEF_AUDIO_CAUTOMATICGAINEFFECT_H
#endif /* GUCEF_AUDIO_CAUTOMATICGAINEFFECT_H ? */

#ifndef GUCEF_AUDIO_CREVERBEFFECT_H
#include "gucefAUDIO_CReverbEffect.h"
#define GUCEF_AUDIO_CREVERBEFFECT_H
#endif /* GUCEF_AUDIO_CREVERBEFFECT_H ? */

#ifndef GUCEF_AUDIO_CAUDIOSPATIALIZERREGISTRY_H
#include "gucefAUDIO_CAudioSpatializerRegistry.h"
#define GUCEF_AUDIO_CAUDIOSPATIALIZERREGISTRY_H
#endif /* GUCEF_AUDIO_CAUDIOSPATIALIZERREGISTRY_H ? */

#ifndef GUCEF_AUDIO_CTAUDIOSPATIALIZERFACTORY_H
#include "gucefAUDIO_CTAudioSpatializerFactory.h"
#define GUCEF_AUDIO_CTAUDIOSPATIALIZERFACTORY_H
#endif /* GUCEF_AUDIO_CTAUDIOSPATIALIZERFACTORY_H ? */

#ifndef GUCEF_AUDIO_CPANNINGSPATIALIZER_H
#include "gucefAUDIO_CPanningSpatializer.h"
#define GUCEF_AUDIO_CPANNINGSPATIALIZER_H
#endif /* GUCEF_AUDIO_CPANNINGSPATIALIZER_H ? */

#ifndef GUCEF_AUDIO_CVOICECODECREGISTRY_H
#include "gucefAUDIO_CVoiceCodecRegistry.h"
#define GUCEF_AUDIO_CVOICECODECREGISTRY_H
#endif /* GUCEF_AUDIO_CVOICECODECREGISTRY_H ? */

#ifndef GUCEF_AUDIO_CPCMVOICECODECFACTORY_H
#include "gucefAUDIO_CPcmVoiceCodecFactory.h"
#define GUCEF_AUDIO_CPCMVOICECODECFACTORY_H
#endif /* GUCEF_AUDIO_CPCMVOICECODECFACTORY_H ? */

#include "gucefAUDIO_CAudioGlobal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AUDIO {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

CAudioGlobal* CAudioGlobal::g_instance = GUCEF_NULL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAudioGlobal*
CAudioGlobal::Instance( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_instance )
    {
        g_instance = GUCEF_NEW CAudioGlobal();
        g_instance->Initialize();
    }
    return g_instance;
}

/*-------------------------------------------------------------------------*/

void
CAudioGlobal::Deinstance( void )
{GUCEF_TRACE;

    GUCEF_DELETE g_instance;
    g_instance = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CAudioGlobal::CAudioGlobal( void )
    : m_audioCodecRegistry( GUCEF_NULL )
    , m_audioDriverRegistry( GUCEF_NULL )
    , m_audioCodecPluginManager( GUCEF_NULL )
    , m_audioEffectRegistry( GUCEF_NULL )
    , m_audioSpatializerRegistry( GUCEF_NULL )
    , m_voiceCodecRegistry( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAudioGlobal::~CAudioGlobal()
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Shutting down gucefAUDIO global systems" );
    CAudioStream::StopReadAheadTask();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnlistModuleForLinkBack( "gucefAUDIO" );

    // Codec plugins first: their codecs are in the registry and their streams may still be open
    if ( GUCEF_NULL != m_audioCodecPluginManager )
        m_audioCodecPluginManager->UnlinkAll();
    GUCEF_DELETE m_audioCodecPluginManager;
    m_audioCodecPluginManager = GUCEF_NULL;

    GUCEF_DELETE m_voiceCodecRegistry;
    m_voiceCodecRegistry = GUCEF_NULL;

    GUCEF_DELETE m_audioDriverRegistry;
    m_audioDriverRegistry = GUCEF_NULL;

    GUCEF_DELETE m_audioSpatializerRegistry;
    m_audioSpatializerRegistry = GUCEF_NULL;

    GUCEF_DELETE m_audioEffectRegistry;
    m_audioEffectRegistry = GUCEF_NULL;

    GUCEF_DELETE m_audioCodecRegistry;
    m_audioCodecRegistry = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CAudioCodecRegistry&
CAudioGlobal::GetAudioCodecRegistry( void )
{GUCEF_TRACE;

    return *m_audioCodecRegistry;
}

/*-------------------------------------------------------------------------*/

CAudioDriverRegistry&
CAudioGlobal::GetAudioDriverRegistry( void )
{GUCEF_TRACE;

    return *m_audioDriverRegistry;
}

/*-------------------------------------------------------------------------*/

CAudioCodecPluginManager&
CAudioGlobal::GetAudioCodecPluginManager( void )
{GUCEF_TRACE;

    return *m_audioCodecPluginManager;
}

/*-------------------------------------------------------------------------*/

CAudioEffectRegistry&
CAudioGlobal::GetAudioEffectRegistry( void )
{GUCEF_TRACE;

    return *m_audioEffectRegistry;
}

/*-------------------------------------------------------------------------*/

CAudioSpatializerRegistry&
CAudioGlobal::GetAudioSpatializerRegistry( void )
{GUCEF_TRACE;

    return *m_audioSpatializerRegistry;
}

/*-------------------------------------------------------------------------*/

CVoiceCodecRegistry&
CAudioGlobal::GetVoiceCodecRegistry( void )
{GUCEF_TRACE;

    return *m_voiceCodecRegistry;
}

/*-------------------------------------------------------------------------*/

void
CAudioGlobal::Initialize( void )
{GUCEF_TRACE;

    // Ensure the Core systems are initialzed first since this module depends on Core
    CORE::CCoreGlobal::Instance();

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Initializing gucefAUDIO Global systems" );

    CAudioEngine::RegisterEvents();

    m_audioCodecRegistry = GUCEF_NEW CAudioCodecRegistry();
    m_audioDriverRegistry = GUCEF_NEW CAudioDriverRegistry();
    m_audioCodecPluginManager = GUCEF_NEW CAudioCodecPluginManager();
    m_audioEffectRegistry = GUCEF_NEW CAudioEffectRegistry();
    m_audioSpatializerRegistry = GUCEF_NEW CAudioSpatializerRegistry();
    m_voiceCodecRegistry = GUCEF_NEW CVoiceCodecRegistry();

    // The driver that needs no hardware and no plugin
    m_audioDriverRegistry->TryRegisterBuiltIn( "null", TAudioDriverPtr( GUCEF_NEW CNullAudioDriver() ) );

    // The codecs that need nothing but the library itself
    m_audioCodecRegistry->TryRegisterBuiltIn( "wav", TAudioCodecPtr( GUCEF_NEW CWavAudioCodec() ) );
    m_audioCodecRegistry->TryRegisterBuiltIn( "raw", TAudioCodecPtr( GUCEF_NEW CRawAudioCodec() ) );

    // The effects that need nothing but the library itself
    m_audioEffectRegistry->RegisterFactory( TAudioEffectFactoryPtr( GUCEF_NEW CTAudioEffectFactory< CLimiterEffect >() ), true );
    m_audioEffectRegistry->RegisterFactory( TAudioEffectFactoryPtr( GUCEF_NEW CTAudioEffectFactory< CDynamicsLimiterEffect >() ), true );
    m_audioEffectRegistry->RegisterFactory( TAudioEffectFactoryPtr( GUCEF_NEW CTAudioEffectFactory< CCompressorEffect >() ), true );
    m_audioEffectRegistry->RegisterFactory( TAudioEffectFactoryPtr( GUCEF_NEW CTAudioEffectFactory< CEqualizerEffect >() ), true );
    m_audioEffectRegistry->RegisterFactory( TAudioEffectFactoryPtr( GUCEF_NEW CTAudioEffectFactory< CFilterEffect >() ), true );
    m_audioEffectRegistry->RegisterFactory( TAudioEffectFactoryPtr( GUCEF_NEW CTAudioEffectFactory< CDelayEffect >() ), true );
    m_audioEffectRegistry->RegisterFactory( TAudioEffectFactoryPtr( GUCEF_NEW CTAudioEffectFactory< CDuckerEffect >() ), true );
    m_audioEffectRegistry->RegisterFactory( TAudioEffectFactoryPtr( GUCEF_NEW CTAudioEffectFactory< CNoiseGateEffect >() ), true );
    m_audioEffectRegistry->RegisterFactory( TAudioEffectFactoryPtr( GUCEF_NEW CTAudioEffectFactory< CAutomaticGainEffect >() ), true );
    m_audioEffectRegistry->RegisterFactory( TAudioEffectFactoryPtr( GUCEF_NEW CTAudioEffectFactory< CNoiseSuppressorEffect >() ), true );
    m_audioEffectRegistry->RegisterFactory( TAudioEffectFactoryPtr( GUCEF_NEW CTAudioEffectFactory< CReverbEffect >() ), true );

    // The spatializer that needs nothing but the library itself, the default of the world settings
    m_audioSpatializerRegistry->RegisterFactory( TAudioSpatializerFactoryPtr( GUCEF_NEW CTAudioSpatializerFactory< CPanningSpatializer >() ), true );

    // The voice codecs that need nothing but the library itself
    m_voiceCodecRegistry->RegisterFactory( TVoiceCodecFactoryPtr( GUCEF_NEW CPcmVoiceCodecFactory() ), true );

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefAUDIO Global systems initialized" );
    CORE::CCoreGlobal::Instance()->GetPluginControl().ListModuleForLinkBack( "gucefAUDIO" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUDIO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
