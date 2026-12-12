/*
 *  assetpluginUNREAL: Converts an AnimBlueprint of Unreal into an animation graph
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINTCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINTCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONGRAPH_H
#include "AssetConverterLib_CAssetAnimationGraph.h"
#define ASSETCONVERTERLIB_CASSETANIMATIONGRAPH_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATIONGRAPH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINT_H
#include "assetpluginUNREAL_CUnrealAnimBlueprint.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINT_H ? */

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
 *  Converts an AnimBlueprint read by CUnrealAnimBlueprintReader into a CAssetAnimationGraph: the variables become parameters,
 *  the AnimGraph the nodes (blend space players through CUnrealBlendSpaceConverter::BuildNode), the state machines
 *  stateMachine nodes with their transitions (rules through CUnrealTransitionRule). What is logic stays reported.
 *
 *  STUB: filled in by the sub work package WS10l. Until then AddToScene() reports the asset as skipped ("not implemented
 *  yet") and returns false.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealAnimBlueprintConverter
{
    public:

    static bool AddToScene( const CUnrealAnimBlueprint& blueprint, CUnrealPackage& package, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    private:
    CUnrealAnimBlueprintConverter( void );  /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALANIMBLUEPRINTCONVERTER_H ? */
