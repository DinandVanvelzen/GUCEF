/*
 *  assetcookerOGRECOMMON: what the cookers of the Ogre lines share: names, script writers and tables without Ogre itself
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CAUDIOCOOK_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CAUDIOCOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CCOOKSETTINGS_H
#include "AssetConverterLib_CCookSettings.h"
#define ASSETCONVERTERLIB_CCOOKSETTINGS_H
#endif /* ASSETCONVERTERLIB_CCOOKSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSOUNDEMITTER_H
#include "AssetConverterLib_CAssetSoundEmitter.h"
#define ASSETCONVERTERLIB_CASSETSOUNDEMITTER_H
#endif /* ASSETCONVERTERLIB_CASSETSOUNDEMITTER_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What the cook of an audio effect made */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP SCookedAudioEffect
{
    public:

    CORE::CString id;               /**< the id of the ".gupafx" */
    CORE::CString fileName;         /**< the resource name of the ".gupafx"; empty when it was not made */
    Float32 duration;               /**< seconds of one play of the longest variation; 0 when it is not known or the effect loops until stopped */
    bool endless;                   /**< the effect loops until stopped */

    SCookedAudioEffect( void );
};
typedef GUCEF::vector< SCookedAudioEffect > TCookedAudioEffectVector;

/*-------------------------------------------------------------------------*/

/**
 *  Cooks the audio of an asset: the audio files of the audio effects (intermediate FLAC or WAV) become Ogg Vorbis, one
 *  file per source file, with the quality of the cook setting "audioQuality" (0.6 by default; -0.1 to 1); when the "ogg"
 *  codec cannot encode, the source file is copied as it is and a warning says so. Every audio effect becomes a ".gupafx"
 *  whose clips are the names of the cooked files in the folder of the ".gupafx". The sound emitters of the asset become
 *  the "afx" parts of a ".gupsfx" that also holds the "vfx" part of the visual effect of the asset.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CAudioCook
{
    public:

    /** The setting that gives the Vorbis quality */
    static const char* const QualitySetting;

    /** 'reportSource' is the name under which the cook reports: that of the cooker it works for */
    CAudioCook( const ASSETCONVERTER::CCookSettings& settings   ,
                const CORE::CString& reportSource               ,
                const CORE::CString& profileDir                 ,
                COutputNames& names                             ,
                ASSETCONVERTER::CConversionReport& report       );

    ~CAudioCook();

    /** Cooks the files and the ".gupafx" of every effect; 'cooked' has one entry per effect. False when a file could not be made */
    bool CookEffects( const ASSETCONVERTER::CAssetAudioEffect::TAudioEffectVector& effects, TCookedAudioEffectVector& cooked );

    /**
     *  Writes the ".gupsfx" of the asset: the visual effect 'visualEffectId' (when not empty; its file 'visualEffectFile',
     *  its length 'visualDuration', 0 when it plays until stopped) and a part per sound emitter. 'systemLayers' holds
     *  the layer of the visual effect of each particle system of the asset (empty for one that has none): a sound of a
     *  particle system plays with that layer. 'specialEffectFile' receives the resource name of the file. False when
     *  it cannot be made or no part is left
     */
    bool CookSpecialEffect( const CORE::CString& name                                                       ,
                            const ASSETCONVERTER::CAssetSoundEmitter::TSoundEmitterVector& emitters         ,
                            const TCookedAudioEffectVector& cooked                                          ,
                            const CORE::CString& visualEffectId                                             ,
                            const CORE::CString& visualEffectFile                                           ,
                            Float32 visualDuration                                                          ,
                            const CORE::CString::StringVector& systemLayers                                 ,
                            CORE::CString& specialEffectFile                                                );

    private:

    /** The resource name of the cooked file of a source audio file, made when it is not yet; empty when it fails */
    CORE::CString CookClip( const CORE::CString& source, Float32& duration );

    CORE::CString ToVfsPath( const CORE::CString& name ) const;

    CAudioCook( const CAudioCook& src );              /**< not implemented */
    CAudioCook& operator=( const CAudioCook& src );   /**< not implemented */

    private:

    struct SCookedClip
    {
        CORE::CString fileName;
        Float32 duration;
    };
    typedef GUCEF::map< CORE::CString, SCookedClip > TClipMap;

    const ASSETCONVERTER::CCookSettings& m_settings;
    CORE::CString m_reportSource;
    CORE::CString m_profileDir;
    COutputNames& m_names;
    ASSETCONVERTER::CConversionReport& m_report;
    TClipMap m_clips;
    bool m_warnedNoEncoder;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CAUDIOCOOK_H ? */
