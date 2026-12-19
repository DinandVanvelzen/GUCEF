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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CINTERMEDIATEREADER_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CINTERMEDIATEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#include "AssetConverterLib_CAssetPluginRegistry.h"
#define ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKSETTINGS_H
#include "AssetConverterLib_CCookSettings.h"
#define ASSETCONVERTERLIB_CCOOKSETTINGS_H
#endif /* ASSETCONVERTERLIB_CCOOKSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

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
 *  Reads the assets of an intermediate back into the model: the folder of the intermediate as a pack of its own, read with the
 *  glTF importer, with the authored clips of an asset as animations of its skeletons under the bone names of the runtime files.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CIntermediateReader
{
    public:

    /** 'reportSource' is the name under which the reader reports: that of the cooker it works for */
    explicit CIntermediateReader( const CORE::CString& reportSource );

    ~CIntermediateReader();

    /** False, with an error in the report under the name of the profile, when the importer or the folder is not there */
    bool Open( const CORE::CString& intermediateDir                 ,
               const CORE::CString& packId                          ,
               const CORE::CString& profileName                     ,
               ASSETCONVERTER::CConversionReport& report            );

    /** The glTF file of an asset, empty when it has no model */
    static CORE::CString FindModelFile( const ASSETCONVERTER::CCookSettings::SAsset& asset );

    /** The effect definition or socket set of an asset without a model, which is cooked as it is; false when it has neither */
    static bool FindPassThroughFile( const ASSETCONVERTER::CCookSettings::SAsset& asset, CORE::CString& file, ASSETCONVERTER::EAssetKind& kind );

    /** The model of the glTF file; false, with the errors in the report, when it cannot be read */
    bool ReadScene( const CORE::CString& asset                      ,
                    const CORE::CString& gltfPath                   ,
                    ASSETCONVERTER::CAssetScene& scene              ,
                    ASSETCONVERTER::CConversionReport& report       );

    /** The authored clips of the asset, added to the scene */
    void AddAuthoredClips( const CORE::CString& asset               ,
                           ASSETCONVERTER::CAssetScene& scene       ,
                           ASSETCONVERTER::CConversionReport& report ) const;

    /** Gives the submeshes without normals those of their faces, as glTF draws them */
    void AddMissingNormals( ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report ) const;

    /** The sidecar of the asset; left empty when it has none */
    static void ReadSidecar( const ASSETCONVERTER::CCookSettings::SAsset& asset, CORE::CDataNode& sidecar );

    private:

    CIntermediateReader( const CIntermediateReader& src );              /**< not implemented */
    CIntermediateReader& operator=( const CIntermediateReader& src );   /**< not implemented */

    private:

    CORE::CString m_reportSource;
    CORE::CString m_intermediateDir;
    ASSETCONVERTER::TAssetImporterPtr m_importer;
    ASSETCONVERTER::CAssetPackContext m_context;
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

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CINTERMEDIATEREADER_H ? */
