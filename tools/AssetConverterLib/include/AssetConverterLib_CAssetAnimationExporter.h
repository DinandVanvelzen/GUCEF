/*
 *  AssetConverterLib: writes the skeletons, rig mapping proposals and animation clips of a scene into the intermediate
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

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H
#define ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETROOTMOTIONEXTRACTOR_H
#include "AssetConverterLib_CAssetRootMotionExtractor.h"
#define ASSETCONVERTERLIB_CASSETROOTMOTIONEXTRACTOR_H
#endif /* ASSETCONVERTERLIB_CASSETROOTMOTIONEXTRACTOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CConversionReport;

/*-------------------------------------------------------------------------*/

/**
 *  The animation step of a conversion, run by the pipeline for a scene with skins or muscle space clips after the
 *  export and before the sidecar. Next to the glTF of the asset it writes:
 *
 *  - "<stem>.gucskel.json" per skeleton (CAssetSkeletonBuilder; further skeletons "<stem>.<skin>.gucskel.json");
 *  - "<stem>.rigmap.proposed.json" when no mapping file is of the skeleton (CRigMappingLookup);
 *  - "<stem>.clips/<name>.gucanim" per animation that moves the skeleton: with a mapping (a mapping file, or a proposal
 *    whose required roles are sure enough) a role space clip of every profile of the mapping that the animation moves
 *    ("<name>.<profile>" for the further ones), with its root motion split off (CAssetRootMotionExtractor), sampled
 *    at the frame rate of the source (at least the minimum rate) and its keys reduced; without a mapping, or when the
 *    animation moves nothing the mapping covers, a skeleton space clip with the keys of the source.
 *
 *  Each muscle space clip of the rig facts (CAssetMuscleClipBuilder) becomes "<stem>.clips/<name>.gucanim" as well, a
 *  role space clip of the humanoid profile, with root motion split off the root role and its keys reduced. It needs no
 *  skeleton. Its facts have "source": "muscle", no "skeleton", "animation" only when the scene has an animation with the
 *  transform curves of the same clip, and "decode": "avatarLimits" when the scene has an avatar description, else
 *  "defaultLimits". The report says of every such clip that it is an approximation, and which limits were used.
 *
 *  A clip of a mapped skeleton gets the tag paths that the delivered vocabulary of its rig profile suggests for the
 *  name of its take (ANIMATION::CAnimationTagVocabulary::SuggestTags; a skeleton space clip those of the first profile
 *  of the mapping, a muscle space clip those of the humanoid profile for its name). They are in the clip file info and, as "tags", in the facts of the clip. Without a mapping no
 *  profile is known and a clip gets none.
 *
 *  The sockets of the scene (CAssetSocket) that hang below a joint of a skeleton are written as an ANIMATION::CSocketSet
 *  "<stem>.sockets.json" (further skeletons "<stem>.<skin>.sockets.json"), with the skeleton file as its reference; the
 *  facts of the skeleton have "sockets" (the count) and "socketsFile".
 *
 *  The facts go into CAssetScene::rig as "animation": { "skeletons": [..], "clips": [..] }, which the sidecar carries
 *  and from which the pack index makes its "animation-clip" resources. The mapping files of the asset are
 *  dependencies of the import.
 *
 *  Settings: the member "animationClips" of the effective settings: "export" (true), "mappingThreshold" (0.8),
 *  "minimumSampleRate" (30), "reduceKeys" (true) and "rootMotion" (CAssetRootMotionExtractor::ReadSettings()).
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetAnimationExporter
{
    public:

    static const CORE::CString SettingsName;        /**< "animationClips": the settings, and the plugin key in cache entries */
    static const CORE::CString FactsName;           /**< "animation": the member of CAssetScene::rig and of "rig" in the sidecar */
    static const CORE::CString SkeletonSuffix;      /**< ".gucskel.json" */
    static const CORE::CString ClipFolderSuffix;    /**< ".clips" */
    static const UInt32 Version = 5;

    class ASSETCONVERTERLIB_PUBLIC_CPP SSettings
    {
        public:

        bool enabled;
        Float32 mappingThreshold;
        Float32 minimumSampleRate;
        bool reduceKeys;
        CAssetRootMotionExtractor::SSettings rootMotion;

        SSettings( void );
    };

    static void ReadSettings( const CORE::CDataNode& effectiveSettings, SSettings& settings );

    /** Whether the step has something to do for the scene: it has skins or muscle space clips and the settings do not switch it off */
    static bool AppliesTo( const CAssetScene& scene );

    /**
     *  @param intermediateDir  the intermediate folder of the pack
     *  @param assetPath        the path of the asset in the pack
     *  @param licenceRecordId  recorded in the clips
     *  @return false when a file cannot be written (reported as an error of the asset)
     */
    static bool Export( CAssetScene& scene                         ,
                        const CORE::CString& intermediateDir       ,
                        const CORE::CString& assetPath             ,
                        const CORE::CString& licenceRecordId       ,
                        CConversionReport& report                  );

    /** A name that can be a file name on every platform: separators and reserved characters become '_' */
    static CORE::CString MakeFileName( const CORE::CString& name, const CORE::CString& fallback );

    private:

    CAssetAnimationExporter( void );
    ~CAssetAnimationExporter();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H ? */
