/*
 *  assetpluginUNREAL: Converts a Control Rig of Unreal into a rig program of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCONTROLRIGCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCONTROLRIGCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODEL_H
#include "assetpluginUNREAL_CUnrealRigVMModel.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODEL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODEL_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H
#include "AssetConverterLib_CAssetRigDocument.h"
#define ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H
#endif /* ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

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
 *  Compiles the model of a Control Rig (CUnrealRigProgramCompiler) and puts the program in the scene as the rig document of
 *  kind "rigprogram". The units the runtime does not know are reported as an approximation of the rig, with their names. The
 *  program keeps the units of the source ("units": "cm", "axes": "unreal"); the runtime converts at bind.
 *
 *  STUB: filled in by the sub work package WS17j. Until then AddToScene() reports the rig as skipped ("not implemented yet")
 *  and returns false.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealControlRigConverter
{
    public:

    static bool AddToScene( CUnrealPackage& package, const CUnrealRigVMModel& model, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    private:
    CUnrealControlRigConverter( void );     /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCONTROLRIGCONVERTER_H ? */
