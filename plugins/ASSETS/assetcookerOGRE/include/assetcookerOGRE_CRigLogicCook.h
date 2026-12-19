/*
 *  assetcookerOGRE: Cooks the rig logic of a scene of an asset of the intermediate into .guprig.<codec> files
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CRIGLOGICCOOK_H
#define GUCEF_ASSETCOOKER_OGRE_CRIGLOGICCOOK_H

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_COUTPUTNAMES_H
#include "assetcookerOGRE_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRE_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRE_COUTPUTNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_CFOLIAGECOOK_H
#include "assetcookerOGRE_CFoliageCook.h"
#define GUCEF_ASSETCOOKER_OGRE_CFOLIAGECOOK_H
#endif /* GUCEF_ASSETCOOKER_OGRE_CFOLIAGECOOK_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_MACROS_H
#include "assetcookerOGRE_macros.h"
#define GUCEF_ASSETCOOKER_OGRE_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRE_MACROS_H ? */

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/**
 *  Cooks the rig logic of the scene of one asset of the intermediate (the DNA behaviour of a facial rig): each rig becomes the file
 *  "<rig name>.guprig.<codec>": the data node document of ANIMATION::CRigLogicDefinition::Serialize() (arrays as base64 text of
 *  little-endian values, so a text and a binary data store codec carry it) written with the data store codec of the cook setting
 *  CDataObjectCook::CodecSetting (set with SetCodec()), which ANIMATION::CRigLogicDefinition::Deserialize() reads and animpluginOGRE's
 *  CRigLogicFile loads by the last extension of the file.
 *
 *  A scene read back from glTF holds the arrays of its rigs only; the facts (names, counts, solver settings) are those of the sidecar
 *  "rigLogics", taken by position (CAssetRigLogic::TakeArrays()). A rig that cannot be converted (CRigLogicConverter::ToDefinition())
 *  is left out with the reason in the report; the other rigs are still written.
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CRigLogicCook
{
    public:

    typedef CFoliageCook::TFileCallback TFileCallback;

    CRigLogicCook( const ASSETCONVERTER::CAssetScene& scene     ,
                   COutputNames& names                          ,
                   ASSETCONVERTER::CConversionReport& report    );

    /** The facts of the rig logic of the sidecar, used when the rigs of the scene hold arrays only */
    void SetSidecar( const CORE::CDataNode& sidecar );

    /** The codec of the files: the name of a registered data store codec ("json" by default). Before Cook() */
    void SetCodec( const CORE::CString& codec );

    /** Writes a file per rig through 'addFile'; false when a file cannot be made, true with nothing written when there is no rig */
    bool Cook( const CORE::CString& sceneStem, TFileCallback addFile, void* context );

    /** The resource names of the files the last Cook() wrote */
    const CORE::CString::StringVector& GetFiles( void ) const;

    private:

    CRigLogicCook( const CRigLogicCook& src );              /**< not implemented */
    CRigLogicCook& operator=( const CRigLogicCook& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    COutputNames& m_names;
    ASSETCONVERTER::CConversionReport& m_report;
    const CORE::CDataNode* m_sidecar;
    CORE::CString::StringVector m_files;
    CORE::CString m_codec;
};

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

#endif /* GUCEF_ASSETCOOKER_OGRE_CRIGLOGICCOOK_H ? */
