/*
 *  assetpluginUNREAL: Puts the simple collision of static meshes and physics assets into the scene as colliders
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H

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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUP_H
#include "assetpluginUNREAL_CUnrealBodySetup.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUP_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALBODYSETUP_H ? */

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
 *  Colliders of the intermediate from the collision of Unreal assets: the BodySetup of a static mesh onto the node of the mesh, the
 *  SkeletalBodySetups of the PhysicsAsset of a skeletal mesh onto the bone nodes (with the constraints in the extras of the nodes).
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealCollisionConverter
{
    public:

    /**
     *  Adds the colliders of the body setup of the static mesh export to the node; returns the number of colliders added. The physical
     *  material of the body is found through the resolver and becomes CAssetCollider::physicalMaterial of the colliders
     *  (CUnrealPhysicalMaterialReader::AddReferenced()).
     */
    static UInt32 AddStaticMeshColliders( CUnrealPackage& package, UInt32 staticMeshExport, UInt32 meshNode, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    /**
     *  Adds the colliders of the physics asset of the skeletal mesh export to the bone nodes below meshRootNode (found by name
     *  without regard to case); returns the number of colliders added. The physics asset is found through the resolver.
     */
    static UInt32 AddPhysicsAssetColliders( CUnrealPackage& meshPackage, UInt32 skeletalMeshExport, const CUnrealObjectPathResolver& resolver, UInt32 meshRootNode, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    /**
     *  Adds the colliders of the physics asset at the object path ("/Game/Path/Package.Asset") to the bone nodes below rootNode
     *  (found by name without regard to case); returns the number of colliders added, 'colliderNodes' the nodes that got them.
     *  The physics asset is found through the resolver; 'ownerName' is the subject of the report entries.
     */
    static UInt32 AddPhysicsAssetCollidersOfPath( const CORE::CString& objectPath, const CORE::CString& ownerName, const CUnrealObjectPathResolver& resolver, UInt32 rootNode,
                                                  ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report, GUCEF::vector< UInt32 >& colliderNodes );

    /** Adds one shape to the node; returns the index of the new collider in the node, -1 when the shape cannot be added (it is disabled, or a convex shape has no usable hull) */
    static Int32 AddShape( const CUnrealBodySetup::SShape& shape, const CORE::CString& ownerName, UInt32 node, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    private:
    CUnrealCollisionConverter( void );  /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCOLLISIONCONVERTER_H ? */
