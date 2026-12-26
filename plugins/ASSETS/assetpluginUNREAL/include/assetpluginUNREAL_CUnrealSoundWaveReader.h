/*
 *  assetpluginUNREAL: The SoundWave export: the properties and the imported audio file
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDWAVEREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDWAVEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#include "assetpluginUNREAL_CIUnrealOodleProvider.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CIUNREALOODLEPROVIDER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What an editor package says of a SoundWave: the properties that shape the playback (looping, volume, pitch) and those
 *  that describe the audio (channels, sample rate, duration), and where the imported audio file is. An editor package
 *  keeps the file as it was imported (a WAV file, 16 bit PCM) in the bulk data "RawData"; the compressed forms of the
 *  platforms are in cooked packages only.
 *
 *  The native data after the properties is: the flag bCooked (4 bytes), on older engines the name of the compression
 *  (an FName, read past when the bulk data does not fit without it), the bulk data of RawData (legacy bulk data in
 *  UE 4 packages, an editor bulk data record from UE5 file version 1002 on) and the guid of the compressed data.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealSoundWaveReader
{
    public:

    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP SSoundSource
    {
        public:

        CORE::CString name;                     /**< the object name of the export */
        bool looping;                           /**< bLooping */
        Float32 volume;                         /**< Volume, linear */
        Float32 pitch;                          /**< Pitch, a playback rate factor */
        UInt32 channels;                        /**< NumChannels; 0 when the package does not say */
        UInt32 sampleRate;                      /**< SampleRate (ImportedSampleRate on newer engines); 0 when not said */
        Float32 duration;                       /**< seconds; 0 when not said */
        CORE::CString attenuation;              /**< the object path of AttenuationSettings, empty without */
        bool hasPayload;
        bool isLegacyPayload;                   /**< the payload is the file as it is (or zlib chunks), not a compressed buffer */
        CUnrealPayloadReference payload;

        SSoundSource( void );
    };

    CUnrealSoundWaveReader( void );

    bool Read( CUnrealPackage& package, UInt32 exportIndex, SSoundSource& out );

    /**
     *  The imported audio file of a source that Read() filled: the bytes of RawData. False with the reason in GetError();
     *  'providerMissing' tells that the payload is compressed with Oodle and no provider decompresses it.
     */
    bool ReadAudioFile( CUnrealPackage& package, CIUnrealOodleProvider* provider, const SSoundSource& source,
                        CORE::CDynamicBuffer& file, bool& providerMissing );

    const CORE::CString& GetError( void ) const;

    private:

    bool ReadRawData( CUnrealArchiveReader& reader, CUnrealPackage& package, SSoundSource& out );

    CORE::CString m_error;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDWAVEREADER_H ? */
