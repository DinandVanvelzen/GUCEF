/*
 *  gucefAUDIO: GUCEF module providing audio functionality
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

#ifndef GUCEF_AUDIO_CPCMSTREAMCONVERTER_H
#define GUCEF_AUDIO_CPCMSTREAMCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_AUDIO_CAUDIOFORMAT_H
#include "gucefAUDIO_CAudioFormat.h"
#define GUCEF_AUDIO_CAUDIOFORMAT_H
#endif /* GUCEF_AUDIO_CAUDIOFORMAT_H ? */

#ifndef GUCEF_AUDIO_CSINCRESAMPLER_H
#include "gucefAUDIO_CSincResampler.h"
#define GUCEF_AUDIO_CSINCRESAMPLER_H
#endif /* GUCEF_AUDIO_CSINCRESAMPLER_H ? */

#ifndef GUCEF_AUDIO_MACROS_H
#include "gucefAUDIO_macros.h"
#define GUCEF_AUDIO_MACROS_H
#endif /* GUCEF_AUDIO_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AUDIO {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Converts a stream of PCM, block by block, into mono float at another sample rate: any sample type, any channel count
 *  (the channels are mixed down), the resampler keeping its state between blocks (CAudioConverter converts whole buffers
 *  only). Speech that arrives from a synthesis engine at one rate goes to an encoder or a device at another with it.
 *  Not thread safe.
 */
class GUCEF_AUDIO_PUBLIC_CPP CPcmStreamConverter
{
    public:

    CPcmStreamConverter( void );
    ~CPcmStreamConverter();

    /** Prepares for a stream; forgets any stream before. False for an invalid format or a rate ratio the resampler cannot do */
    bool Configure( const CAudioFormat& inputFormat, UInt32 outputRate );

    bool IsConfigured( void ) const;

    /** The next block, interleaved in the input format: the converted frames are appended to 'output' */
    bool Process( const void* interleaved, UInt32 frameCount, GUCEF::vector< Float32 >& output );

    /** The stream has ended: what the resampler still holds is appended to 'output'. Reset() starts a new stream */
    void Flush( GUCEF::vector< Float32 >& output );

    /** A new stream of the same formats */
    void Reset( void );

    private:

    CPcmStreamConverter( const CPcmStreamConverter& src );              /**< not implemented */
    CPcmStreamConverter& operator=( const CPcmStreamConverter& src );   /**< not implemented */

    void Resample( const Float32* mono, UInt32 frameCount, GUCEF::vector< Float32 >& output );

    private:

    CAudioFormat m_inputFormat;
    UInt32 m_outputRate;
    CSincResampler m_resampler;                 /**< not used when the rates are equal */
    GUCEF::vector< Float32 > m_matrix;          /**< the mix down of the channels */
    GUCEF::vector< Float32 > m_samples;         /**< the block as float */
    GUCEF::vector< Float32 > m_mono;
    GUCEF::vector< Float32 > m_pending;         /**< input the resampler has not taken yet */
    UInt64 m_framesIn;
    UInt64 m_framesOut;
    bool m_configured;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace AUDIO */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AUDIO_CPCMSTREAMCONVERTER_H ? */
