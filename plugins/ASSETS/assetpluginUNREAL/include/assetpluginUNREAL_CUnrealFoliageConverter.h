/*
 *  assetpluginUNREAL: Converts the foliage types, grass types and procedural foliage spawners of Unreal into placement rules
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGECONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGECONVERTER_H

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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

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
 *  Turns foliage assets into placement data of the scene: a foliage type, a grass type or a procedural foliage spawner
 *  becomes an entry of the scene (foliageTypes, grassTypes, extras "proceduralFoliageSpawner") and a root node named after the
 *  asset. The meshes stay assets of their own, they are referenced. The instances themselves are not placed here.
 *  The units stay those of Unreal (cm, degrees, density per square cm) until the normalisation converts them.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealFoliageConverter
{
    public:

    /**
     *  The foliage type asset (FoliageType_InstancedStaticMesh or FoliageType_Actor) at the export. Root node: prefabInstance = the
     *  mesh, extras attribute "foliageType" = the index in scene.foliageTypes. False (with an error in the report) when the
     *  type cannot be read.
     */
    static bool AddFoliageTypeAsset( CUnrealPackage& package, UInt32 exportIndex, const CUnrealObjectPathResolver& resolver,
                                     ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, UInt32& rootNode );

    /** A LandscapeGrassType: root node with extras attribute "grassType" = the index in scene.grassTypes, one child node per variety */
    static bool AddGrassTypeAsset( CUnrealPackage& package, UInt32 exportIndex, const CUnrealObjectPathResolver& resolver,
                                   ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, UInt32& rootNode );

    /** A ProceduralFoliageSpawner: scene.extras "proceduralFoliageSpawner" and a relation dependsOn to each of its foliage types */
    static bool AddProceduralSpawnerAsset( CUnrealPackage& package, UInt32 exportIndex, const CUnrealObjectPathResolver& resolver,
                                           ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, UInt32& rootNode );

    /**
     *  The foliage of an InstancedFoliageActor of a level: one instance batch per foliage type that has instances, on a node
     *  "Foliage/<type name>" below parentNode. The transforms are those of the level (cm, Unreal rotators as quaternions). A type
     *  of the level is added to scene.foliageTypes; a type that is an asset is a relation dependsOn. The mesh comes from the
     *  foliage component (relation usesMesh), else from the type. Foliage of actors is reported as skipped. No mesh geometry is
     *  made. Returns the number of batches added; a damaged actor is reported as an error and gives 0.
     */
    static UInt32 AddFoliageActor( CUnrealPackage& package, UInt32 foliageActorExport, const CUnrealObjectPathResolver& resolver,
                                   CUnrealExportPropertyCache& properties, UInt32 parentNode,
                                   ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    private:
    CUnrealFoliageConverter( void );        /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALFOLIAGECONVERTER_H ? */
