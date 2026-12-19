/*
 *  assetpluginUNREAL: SoundConcurrency assets as sound concurrency data objects of the intermediate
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


#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCONCURRENCYCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCONCURRENCYCONVERTER_H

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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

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
 *  A SoundConcurrency of a package as a "soundConcurrency" data object (CAssetDataObject::KindSoundConcurrency) named after
 *  the asset. The payload holds the group the sounds that name the asset get in their .gupafx (CAudioFxDefinition::
 *  concurrencyGroups): the attributes "id" (the object path, which is the group id of those sounds), "maxInstances",
 *  "resolution" (CAudioFxDefinition::ResolutionToString), "volumeScale", "retriggerTime" and "perOwner". The data object is
 *  written as "<name>.gupassetdata.<codec>".
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealSoundConcurrencyConverter
{
    public:

    /** Adds the concurrency export as a data object of the scene; false (with the error in the report) when it cannot be read */
    static bool AddToScene( CUnrealPackage& package                     ,
                            UInt32 exportIndex                          ,
                            const CORE::CString& sourcePath             ,
                            ASSETCONVERTER::CAssetScene& scene          ,
                            ASSETCONVERTER::CConversionReport& report   );

    /** Reports for each concurrency data object of the scene how many sounds of the scene are in its group; the sounds of other imports are not known here */
    static void ReportUsage( const ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    private:

    CUnrealSoundConcurrencyConverter( void );    /**< only static members */
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOUNDCONCURRENCYCONVERTER_H ? */
