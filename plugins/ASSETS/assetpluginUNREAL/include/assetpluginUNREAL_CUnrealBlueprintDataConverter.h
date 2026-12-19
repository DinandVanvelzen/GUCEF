/*
 *  assetpluginUNREAL: The variables and the default values of a Blueprint class as a data object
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTDATACONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTDATACONVERTER_H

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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINT_H
#include "assetpluginUNREAL_CUnrealBlueprint.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#include "assetpluginUNREAL_CUnrealDataExporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDATAEXPORTER_H ? */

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
 *  The data part of a Blueprint class next to its component tree (CUnrealBlueprintConverter): an "object" data object named after the
 *  Blueprint, class name the generated class, class path the parent class, with the payload arrays "variables" (the NewVariables of the
 *  Blueprint: name, type, default, as CUnrealUserTypeReader::ReadVariables() makes them) and "properties" (the tagged properties of the
 *  class default object, as CUnrealDataExporter makes them). A Blueprint without variables and without default properties adds nothing.
 *  The graphs are not converted: the counts of what they hold are in the attributes of the payload.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealBlueprintDataConverter
{
    public:

    /**
     *  @param blueprintExport the export of the Blueprint in the package
     *  @return true when a data object was added to the scene
     */
    static bool AddToScene( CUnrealPackage& package                     ,
                            UInt32 blueprintExport                      ,
                            const CUnrealBlueprint& blueprint           ,
                            const CUnrealObjectPathResolver& resolver   ,
                            const CORE::CString& sourcePath             ,
                            ASSETCONVERTER::CAssetScene& scene          ,
                            ASSETCONVERTER::CConversionReport& report   );

    private:

    CUnrealBlueprintDataConverter( void );      /**< not implemented: only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINTDATACONVERTER_H ? */
