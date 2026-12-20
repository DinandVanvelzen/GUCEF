/*
 *  assetpluginUNREAL: behavior trees, blackboards and environment queries of Unreal as data objects of the intermediate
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBEHAVIORCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBEHAVIORCONVERTER_H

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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINT_H
#include "assetpluginUNREAL_CUnrealBlueprint.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBLUEPRINT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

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
 *  A BehaviorTree, a BlackboardData or an EnvQuery export of a package as a data object of the kind "behaviorTree", "blackboard"
 *  or "envQuery" (CAssetDataObject::KindBehaviorTree, KindBlackboard, KindEnvQuery) named after the asset. The payload is the
 *  document of gucefBEHAVETREE: "gupbt" for a tree (CBehaviorTreeDefinition::SaveConfig()), "gupbb" for a blackboard and "gupeqs"
 *  for a query, so the cooked file is what the runtime reads. The packages of the assets that the asset names (the blackboard
 *  of a tree, the parent of a blackboard, the trees that a tree runs) are the references of the data object.
 *
 *  The classes that cannot be expressed by the runtime are never dropped without a trace: nodes, decorators and services that
 *  become external ones are reported per class name with their number, left out generators, tests and key types likewise, and
 *  an asset that is not valid as a document is an error of the asset.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealBehaviorConverter
{
    public:

    /**
     *  @param className "BehaviorTree", "BlackboardData" or "EnvQuery"
     *  @return true when a data object was added to the scene
     */
    static bool AddToScene( CUnrealPackage& package                     ,
                            UInt32 exportIndex                          ,
                            const CORE::CString& className              ,
                            const CUnrealObjectPathResolver& resolver   ,
                            const CORE::CString& sourcePath             ,
                            ASSETCONVERTER::CAssetScene& scene          ,
                            ASSETCONVERTER::CConversionReport& report   );

    /**
     *  Whether the export is a sub object of a behavior tree, a blackboard or an environment query of the package (its nodes,
     *  key types, options, generators and tests): the converter of the asset reads them, they are no assets of their own.
     */
    static bool IsPartOfAiAsset( const CUnrealPackage& package, UInt32 exportIndex );

    /**
     *  Adds the description of a Blueprint that is a task, a decorator or a service of behavior trees as a data object of the
     *  kind behaviorTypes: its properties with their types, defaults, categories and tool tips.
     *  @param blueprintProperties the properties of the Blueprint export
     *  @param variables the variables in the GUCEF data form, one per element of NewVariables
     *  @return false when the Blueprint is none of these
     */
    static bool AddBlueprintType( const CUnrealBlueprint& blueprint               ,
                                  const CORE::CDataNode& blueprintProperties      ,
                                  const CORE::CDataNode& variables                ,
                                  const CORE::CString& sourcePath                 ,
                                  ASSETCONVERTER::CAssetScene& scene              ,
                                  ASSETCONVERTER::CConversionReport& report       );

    private:

    CUnrealBehaviorConverter( void );      /**< not implemented: only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBEHAVIORCONVERTER_H ? */
