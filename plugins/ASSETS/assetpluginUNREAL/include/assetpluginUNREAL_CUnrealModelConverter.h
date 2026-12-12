/*
 *  assetpluginUNREAL: Converts the BSP model of a level into meshes of the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELCONVERTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODEL_H
#include "assetpluginUNREAL_CUnrealModel.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODEL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODEL_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSCENEASSETCACHE_H
#include "assetpluginUNREAL_CUnrealSceneAssetCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSCENEASSETCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSCENEASSETCACHE_H ? */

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
 *  Puts the BSP model of a level into the scene: a node "BSP" below the level node (positions are in level space) with one child
 *  node and mesh per ModelComponent (named "BSP_<n>"), one sub mesh per element (one material), texture UV in set 0 and the light map
 *  UV in set 1, normals and tangents from the surface vectors, the triangles turned as CUnrealStaticMeshConverter::TurnsTriangles()
 *  says, two sided surfaces in both windings. Surfaces without PF_NotSolid make a trimesh collider per component; invisible
 *  surfaces (PF_Invisible) go into a collision only mesh. Materials are the level materials of the cache.
 *
 *  STUB: filled in by the sub work package WS22b2. Until then AddToScene() reports the model as skipped ("not implemented yet") and
 *  adds nothing to the scene.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealModelConverter
{
    public:

    static bool AddToScene( const CUnrealModel& model, UInt32 levelNode, CUnrealSceneAssetCache& cache, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    private:
    CUnrealModelConverter( void );          /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODELCONVERTER_H ? */
