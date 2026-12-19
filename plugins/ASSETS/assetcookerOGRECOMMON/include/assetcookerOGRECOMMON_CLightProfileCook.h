/*
 *  assetcookerOGRECOMMON: Cooks the light profiles of a scene of an asset of the intermediate into .gupies files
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLIGHTPROFILECOOK_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLIGHTPROFILECOOK_H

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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKCONTEXT_H
#include "assetcookerOGRECOMMON_CDataObjectCookContext.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKCONTEXT_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CDATAOBJECTCOOKCONTEXT_H ? */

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
 *  Cooks the light profiles (IES distributions) of the scene of one asset of the intermediate: each profile becomes the file
 *  "<profile name>.gupies.<codec>" (format "gupies", version 1: the members of CAssetLightProfile as its Serialize() writes
 *  them, which the light profile reader of a runtime reads; the codec is the data store codec of the cook setting "dataCodec", "json" by
 *  default, and the runtime takes it from the last extension of the file name). Each light with a profile gets the user data
 *  property "lightProfile", set to the resource name of the file of its profile.
 *
 *  The profiles are those of the scene, else those of the sidecar; the lights are those of the sidecar when it holds as many as the
 *  scene (the scene file is written from them), else those of the scene. A profile that
 *  CAssetLightProfile::IsValid() refuses is left out with a warning and the lights that use it get no property; a light whose
 *  profile index is no profile gets none either.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CLightProfileCook
{
    public:

    typedef CDataObjectCookContext::TFileCallback TFileCallback;

    CLightProfileCook( const ASSETCONVERTER::CAssetScene& scene     ,
                       OGRECOMMON::COutputNames& names                          ,
                       ASSETCONVERTER::CConversionReport& report    ,
                       const CORE::CString& sourceName           );

    /** The light profiles and the lights of the sidecar, used when the scene has no profiles of its own */
    void SetSidecar( const CORE::CDataNode& sidecar );

    /** The codec of the files: the name of a registered data store codec ("json" by default) */
    void SetCodec( const CORE::CString& codec );

    /**
     *  Writes a file per profile through 'addFile' and sets the light property on 'dotScene' (before it writes). 'sceneStem' is
     *  the stem of the cooked scene. False when a file cannot be made; true with nothing written when there are no profiles.
     */
    bool Cook( const CORE::CString& sceneStem, CIScenePropertySink& sceneSink, TFileCallback addFile, void* context );

    /** The resource names of the files the last Cook() wrote */
    const CORE::CString::StringVector& GetFiles( void ) const;

    private:

    CLightProfileCook( const CLightProfileCook& src );              /**< not implemented */
    CLightProfileCook& operator=( const CLightProfileCook& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    OGRECOMMON::COutputNames& m_names;
    ASSETCONVERTER::CConversionReport& m_report;
    CORE::CString m_sourceName;
    CORE::CString m_codec;
    const CORE::CDataNode* m_sidecar;
    CORE::CString::StringVector m_files;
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

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLIGHTPROFILECOOK_H ? */
