/*
 *  assetcookerOGRECOMMON: Writes the wind sources of a scene as user data of their nodes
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CWINDSOURCECOOK_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CWINDSOURCECOOK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#include "assetcookerOGRECOMMON_CIScenePropertySink.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CISCENEPROPERTYSINK_H ? */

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
 *  The wind sources of a scene (a wind directional source of a level) as the user data "wind" of their nodes. The sources are the
 *  array "wind" of CAssetScene::extras: objects with "node" (index of the scene node), "strength", "speed", "minGust", "maxGust",
 *  "radius" (0 for a source without a radius) and "pointWind" (bool). The user data is the string
 *  "strength speed minGust maxGust radius pointWind" (pointWind as 0 or 1); the direction of the wind is the forward axis of the
 *  node. The runtime sets CWindSettings from it, which publishes the reserved collection "gucef:wind" that material graphs read.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CWindSourceCook
{
    public:

    /** The name of the user data of a wind source */
    static const char* const UserDataName;

    /**
     *  Sets the user data of the nodes of the wind sources on 'dotScene'. A source whose node does not exist is reported and left
     *  out. The number of sources written
     */
    static UInt32 Apply( const ASSETCONVERTER::CAssetScene& scene, CIScenePropertySink& sceneSink, ASSETCONVERTER::CConversionReport& report, const CORE::CString& sourceName );

    private:

    CWindSourceCook( void );
    ~CWindSourceCook();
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

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CWINDSOURCECOOK_H ? */
