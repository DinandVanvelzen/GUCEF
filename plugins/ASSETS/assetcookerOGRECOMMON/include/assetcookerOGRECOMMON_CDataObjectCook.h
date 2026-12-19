/*
 *  assetcookerOGRECOMMON: shared by the asset cookers of the Ogre lines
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H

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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKSETTINGS_H
#include "AssetConverterLib_CCookSettings.h"
#define ASSETCONVERTERLIB_CCOOKSETTINGS_H
#endif /* ASSETCONVERTERLIB_CCOOKSETTINGS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#include "assetcookerOGRECOMMON_COutputNames.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKCONTEXT_H
#include "assetcookerOGRECOMMON_CDataObjectCookContext.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKCONTEXT_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKCONTEXT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKSTEPREGISTRY_H
#include "assetcookerOGRECOMMON_CDataObjectCookStepRegistry.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKSTEPREGISTRY_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKSTEPREGISTRY_H ? */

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
 *  Cooks the data objects of one asset of the intermediate (CAssetScene::dataObjects, or the "dataObjects" of its sidecar
 *  when the scene read back from glTF has none) into one file each:
 *
 *    - the file of the cook step that is registered for the kind of the object (CIDataObjectCookStep), in the format of
 *      the engine of the kind;
 *    - the generic container "<name>.gupassetdata.<codec>" for every other kind: { "format": "gupassetdata", "version": 1,
 *      "kind", "name", "className", "source", "payload" } (CAssetDataObject::BuildDocument()).
 *
 *  The files are data node files: the codec (the data store codec of the last extension) is the setting "dataCodec" of the
 *  cook settings, "json" by default. In every file the references of the payload (nodes with "kind" and "path") get
 *  "cooked", the resource name of the cooked file they lead to; a reference whose cooked name cannot be derived is reported
 *  once. The names of the files are fixed before the first one is written, so objects of one asset name each other's files.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CDataObjectCook
{
    public:

    /** The name of the cook setting that chooses the codec of the files */
    static const char* const CodecSetting;

    /** The codec when the cook settings do not say: "json" */
    static const char* const DefaultCodec;

    /** 'steps' are the cook steps of the kinds; 'sourceName' is the name the report entries have */
    CDataObjectCook( const ASSETCONVERTER::CAssetScene& scene          ,
                     OGRECOMMON::COutputNames& names                               ,
                     const ASSETCONVERTER::CCookSettings& settings     ,
                     const CORE::CString& assetPath                    ,
                     ASSETCONVERTER::CConversionReport& report         ,
                     CDataObjectCookStepRegistry& steps                ,
                     const CORE::CString& sourceName                   );

    /** The data objects of the sidecar when the scene has none */
    void SetSidecar( const CORE::CDataNode& sidecar );

    /** Writes the files through 'addFile'. False when a file cannot be made or the codec is not there */
    bool Cook( CDataObjectCookContext::TFileCallback addFile, void* context );

    /** The resource names of the files the last Cook() wrote */
    const CORE::CString::StringVector& GetFiles( void ) const;

    /** The number of objects the last Cook() wrote through a cook step of their kind */
    UInt32 GetStepCookedCount( void ) const;

    private:

    CDataObjectCook( const CDataObjectCook& src );              /**< not implemented */
    CDataObjectCook& operator=( const CDataObjectCook& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    OGRECOMMON::COutputNames& m_names;
    const ASSETCONVERTER::CCookSettings& m_settings;
    CORE::CString m_assetPath;
    ASSETCONVERTER::CConversionReport& m_report;
    CDataObjectCookStepRegistry& m_steps;
    CORE::CString m_sourceName;
    ASSETCONVERTER::CAssetDataObject::TDataObjectVector m_objects;
    CORE::CString::StringVector m_files;
    UInt32 m_stepCooked;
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

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOK_H ? */
