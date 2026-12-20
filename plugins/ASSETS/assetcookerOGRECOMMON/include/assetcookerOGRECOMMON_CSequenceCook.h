/*
 *  assetcookerOGRECOMMON: Cooks the level sequences of an asset of the intermediate into .gupseq files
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CSEQUENCECOOK_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CSEQUENCECOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#include "gucefSFX_CLevelSequenceDefinition.h"
#define GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#endif /* GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#include "assetcookerOGRECOMMON_CIScenePropertySink.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H
#include "assetcookerOGRECOMMON_CFoliageCook.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CFOLIAGECOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALFACTORS_H
#include "assetcookerOGRECOMMON_CMaterialFactors.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALFACTORS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALFACTORS_H ? */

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

/**
 *  Cooks the sequences of one asset of the intermediate (times in seconds, distances in metres, as the normaliser leaves them) into
 *  one "<stem>.<sequence>.gupseq.<codec>" per sequence (SFX::CLevelSequenceDefinition, format "gupseq", version 1; the codec is the data
 *  store codec of the cook setting "dataCodec", "json" by default, and a reader takes it from the last extension of the file name):
 *  the playback settings, the names of the animation states of the transform channels (written by the scene writer as
 *  "<stem>/<clip>/<node>"), the camera cuts by the written node name of the camera, the property tracks (the keys as they are,
 *  cubic keys included: the runtime evaluates the Hermite curve), the material tracks (one for every cooked material that a material of
 *  the scene becomes, and the collection by the name the cooked graphs read it by), the events, the audio sections with the cooked audio effect
 *  resource, the clips and the sub sequences by file. The scene userData "sequences" lists the files joined by ";" and the node of a
 *  sequence actor gets the userData "sequence". The sequences of a scene read back from glTF are in the sidecar (SetSidecar()).
 *
 *  The names of the nodes are those the scene writer gives (SetNodeNames()): a track, cut, event, audio section or clip of a node
 *  that is not in the scene file is dropped and reported, except that an event keeps firing without its node. A material track of a
 *  material without a graph moves one of its factors, where the cooked material keeps it as a value (SetMaterialFactors()). Tracks of
 *  other parameters, and of a collection that no cooked graph reads (SetMaterials()), are dropped and reported.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CSequenceCook
{
    public:

    typedef CFoliageCook::TFileCallback TFileCallback;
    typedef GUCEF::map< Int32, CORE::CString::StringVector > TMaterialNameMap;  /**< by the index of a material of the scene: the names of its cooked materials */

    CSequenceCook( const ASSETCONVERTER::CAssetScene& scene     ,
                   COutputNames& names                          ,
                   const CORE::CString& resourcePath            ,
                   ASSETCONVERTER::CConversionReport& report ,
                   const CORE::CString& sourceName        );

    /** The sequences of the sidecar when the scene has none */
    void SetSidecar( const CORE::CDataNode& sidecar );

    /** The codec of the files: the name of a registered data store codec ("json" by default) */
    void SetCodec( const CORE::CString& codec );

    /** The names that the scene writer gives the nodes of the scene */
    void SetNodeNames( const CIScenePropertySink::TNameMap& nodeNames );

    /**
     *  The cooked materials that the material tracks move: those that have a graph, by the material of the scene, and the names of the
     *  collections that the cooked graphs read (CMaterialGraphCook::GetCollectionNames())
     */
    void SetMaterials( const TMaterialNameMap& materialNames, const CORE::CString::StringMap& collectionNames );

    /** What the material tracks of materials without a graph can move */
    void SetMaterialFactors( const CMaterialFactors& factors );

    /** The resource names of the cooked ".gupafx" per audio effect of the scene (an empty entry: the effect was not cooked) */
    void SetAudioEffectFiles( const CORE::CString::StringVector& effectFiles );

    /**
     *  Writes the files through 'addFile' and sets the node and scene properties on 'sceneSink' (before it writes). 'sceneStem' is the
     *  stem of the cooked scene. False when a file cannot be made.
     */
    bool Cook( const CORE::CString& sceneStem, CIScenePropertySink& sceneSink, TFileCallback addFile, void* context );

    /** The resource names of the files the last Cook() wrote */
    const CORE::CString::StringVector& GetFiles( void ) const;

    private:

    /** The written name of a node of the scene; empty for none (-1), with 'dropped' set when the node is a real one that the scene file does not hold */
    CORE::CString NameOf( Int32 node, bool& dropped ) const;

    void CookMaterialTracks( const ASSETCONVERTER::CAssetSequence& source, const CORE::CString& subject, SFX::CLevelSequenceDefinition& definition );

    CSequenceCook( const CSequenceCook& src );              /**< not implemented */
    CSequenceCook& operator=( const CSequenceCook& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    COutputNames& m_names;
    CORE::CString m_resourcePath;
    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString m_sourceName;
    CORE::CString::StringVector m_files;
    CORE::CString m_codec;
    ASSETCONVERTER::CAssetSequence::TSequenceVector m_sidecarSequences;
    CIScenePropertySink::TNameMap m_nodeNames;
    CORE::CString::StringVector m_effectFiles;
    TMaterialNameMap m_materialNames;
    CORE::CString::StringMap m_collectionNames;
    CMaterialFactors m_materialFactors;
};

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CSEQUENCECOOK_H ? */
