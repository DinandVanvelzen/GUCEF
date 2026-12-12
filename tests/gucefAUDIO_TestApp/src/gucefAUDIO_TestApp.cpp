/*
 *  gucefAUDIO_TestApp: GUCEF test application for the AUDIO module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#define GUCEF_TESTFW_IMPL

#ifndef GUCEF_MACROS_H
#include "gucef_macros.h"
#define GUCEF_MACROS_H
#endif /* GUCEF_MACROS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_LOG_CALLBACK_H
#include "gucef_test_log_callback.h"
#define GUCEF_TEST_LOG_CALLBACK_H
#endif /* GUCEF_TEST_LOG_CALLBACK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEFAUDIO_H
#include "gucefAUDIO.h"
#define GUCEFAUDIO_H
#endif /* GUCEFAUDIO_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "TestAudioFormat.h"
#include "TestAudioConversion.h"
#include "TestAudioCodecs.h"
#include "TestAudioTestSignals.h"
#include "TestAudioAlsa.h"
#include "TestAudioCodecPlugin.h"
#include "TestAudioCodecFlac.h"
#include "TestAudioCodecMp3.h"
#include "TestAudioCodecOgg.h"
#include "TestAudioStreaming.h"
#include "TestAudioBenchmark.h"
#include "TestAudioWebAudio.h"
#include "TestAudioStream.h"
#include "TestAudioDevices.h"
#include "TestAudioCapture.h"
#include "TestAudioMixer.h"
#include "TestAudioDsp.h"
#include "TestAudioEngine.h"
#include "TestAudioEffects.h"
#include "TestAudioLimiter.h"
#include "TestAudioCompressor.h"
#include "TestAudioEqualizer.h"
#include "TestAudioDelay.h"
#include "TestAudioDucker.h"
#include "TestAudioNoiseGate.h"
#include "TestAudioAutomaticGain.h"
#include "TestAudioReverb.h"
#include "TestAudioBuiltinEffects.h"
#include "TestAudioRouting.h"
#include "TestAudioEngineReopen.h"
#include "TestAudioSettings.h"
#include "TestAudioBusLayout.h"
#include "TestAudioSincResampler.h"
#include "TestAudioPcmStreamConverter.h"
#include "TestAudioUtteranceCollector.h"
#include "TestAudioRealFft.h"
#include "TestAudioRealtime.h"
#include "TestAudioVoiceEffects.h"
#include "TestAudioVoiceActivity.h"
#include "TestAudioVoiceCodec.h"
#include "TestAudioVoicePacket.h"
#include "TestAudioVoiceJitter.h"
#include "TestAudioVoiceSender.h"
#include "TestAudioVoiceReceiver.h"
#include "TestAudioVoiceCodecOpus.h"
#include "TestAudioVoiceLink.h"
#include "TestAudioHalfDuplex.h"
#include "TestAudioNoiseSuppressor.h"
#include "TestAudioEchoCanceller.h"
#include "TestAudioIntercomHardware.h"
#include "TestAudioSpatial.h"
#include "TestAudioSpatialVoice.h"
#include "TestAudioFx.h"
#include "TestAudioGeoSpace.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *      Application entry point
 */
GUCEF_OSMAIN_BEGIN
{GUCEF_TRACE;

    try
    {
        GUCEF::CORE::CString logFilename = GUCEF::CORE::RelativePath( "$CURWORKDIR$" );
        GUCEF::CORE::AppendToPath( logFilename, "gucefAUDIO_TestApp_Log.txt" );
        GUCEF::CORE::CFileAccess logFileAccess( logFilename, "w" );

        GUCEF::CORE::CStdLogger logger( logFileAccess );
        GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( &logger );

        GUCEF::CORE::CPlatformNativeConsoleLogger console;
        if ( GUCEF_APP_TYPE == GUCEF_APP_TYPE_CONSOLE )
            GUCEF::CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( console.GetLogger() );

        GUCEF::AUDIO::CAudioGlobal::Instance();

        GUCEF_TESTFW_INIT( "gucefAUDIO_TestApp" );
        GUCEF_TESTFW_SET_CALLBACK( GUCEF::TESTFW::TestFrameworkLogCallback, GUCEF_NULL );

        GUCEF::CORE::CString xmlPath = GUCEF::CORE::RelativePath( "$CURWORKDIR$" );
        GUCEF::CORE::AppendToPath( xmlPath, "gucefAUDIO_TestApp_Results.xml" );

        PerformAudioFormatTests();
        PerformAudioConversionTests();
        PerformAudioCodecTests();
        PerformAudioDeviceTests();
        PerformAudioCaptureTests();
        PerformAudioMixerTests();
        PerformAudioDspTests();
        PerformAudioEngineTests();
        PerformAudioEffectTests();
        PerformAudioLimiterTests();
        PerformAudioCompressorTests();
        PerformAudioEqualizerTests();
        PerformAudioDelayTests();
        PerformAudioDuckerTests();
        PerformAudioReverbTests();
        PerformAudioBuiltinEffectTests();
        PerformAudioRoutingTests();
        PerformAudioVoiceEffectsTests();
        PerformAudioVoiceActivityTests();
        PerformAudioNoiseGateTests();
        PerformAudioAutomaticGainTests();
        PerformAudioVoiceCodecTests();
        PerformAudioVoicePacketTests();
        PerformAudioVoiceJitterTests();
        PerformAudioVoiceSenderTests();
        PerformAudioVoiceReceiverTests();
        PerformAudioVoiceCodecOpusTests();
        PerformAudioVoiceLinkTests();
        PerformAudioHalfDuplexTests();
        PerformAudioNoiseSuppressorTests();
        PerformAudioEchoCancellerTests();
        PerformAudioEngineReopenTests();
        PerformAudioRealtimeTests();
        PerformAudioSettingsTests();
        PerformAudioBusLayoutTests();
        PerformAudioSpatialTests();
        PerformAudioSpatialVoiceTests();
        PerformAudioFxTests();
        PerformAudioGeoSpaceTests();
        PerformAudioSincResamplerTests();
        PerformAudioPcmStreamConverterTests();
        PerformAudioUtteranceCollectorTests();
        PerformAudioRealFftTests();
        PerformAudioStreamTests();
        PerformAudioTestSignalTests();
        PerformAudioAlsaTests();
        PerformAudioIntercomHardwareTests();
        PerformAudioCodecPluginTests();
        PerformAudioCodecFlacTests();
        PerformAudioCodecMp3Tests();
        PerformAudioCodecOggTests();
        PerformAudioStreamingTests();
        PerformAudioBenchmarkTests();
        PerformAudioWebAudioTests();

        GUCEF_TESTFW_WRITE_RESULTS( xmlPath.C_String() );
        return GUCEF_TESTFW_EXITCODE;
    }
    catch ( ... )
    {
        GUCEF::CORE::ShowErrorMessage( "Unknown exception"                                                                 ,
                                       "Unhandled exception during program execution, the application will now terminate"  );
    }
    return 1;
}
GUCEF_OSMAIN_END

/*-------------------------------------------------------------------------*/
