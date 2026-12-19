/*
 *  assetpluginUNREAL: Puts the translation retargeting modes and the retarget sources of a Skeleton asset in the rig facts of a scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONRIGFACTS_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONRIGFACTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALREFERENCESKELETON_H
#include "assetpluginUNREAL_CUnrealReferenceSkeleton.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALREFERENCESKELETON_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALREFERENCESKELETON_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONREADER_H
#include "assetpluginUNREAL_CUnrealSkeletonReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONREADER_H ? */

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
 *  Puts what a Skeleton asset knows about retargeting in the rig facts of the scene (CAssetScene::rig), where
 *  CAssetSkeletonBuilder picks it up when it builds the skeleton file:
 *   - "translationRetarget": an attribute per bone that has a mode other than the default, named after the bone, with the mode
 *     ("skeleton", "animationScaled", "animationRelative", "orientAndScale");
 *   - "retargetSources": an array per retarget source, named after the source, of objects with the bone name and the local
 *     "translation" and "rotation" of the bone in the reference pose of that source. The values are in the space of the
 *     scene when the facts are written; the normaliser converts them to the target frame and unit with the nodes.
 *  A retarget source the scene has already is not written again.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealSkeletonRigFacts
{
    public:

    /**
     *  Writes the facts of a skeleton that was read; 'skeleton' and 'reader' are the results of CUnrealSkeletonReader::Read().
     *  @param subject the name the report uses for the asset that needs the skeleton
     *  @return the number of translation retarget modes and retarget sources that were written
     */
    static UInt32 AddToScene( const CUnrealSkeletonReader& reader, const CUnrealReferenceSkeleton& skeleton, const CORE::CString& subject, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    /**
     *  Writes one retarget source: 'pose' holds ten numbers per bone of 'skeleton' (rotation x y z w, translation x y z, scale x y z).
     *  @return false when the scene has a source of that name already or the pose does not fit the skeleton
     */
    static bool AddRetargetSource( const CORE::CString& name, const GUCEF::vector< Float64 >& pose, const CUnrealReferenceSkeleton& skeleton, ASSETCONVERTER::CAssetScene& scene );

    /** Whether the rig facts of the scene have the retarget source */
    static bool HasRetargetSource( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& name );

    /**
     *  Finds the Skeleton asset that a mesh package imports (through the resolver), reads it and writes its facts.
     *  @param skeletonAsset the Skeleton object the mesh uses, null for none
     *  @return the number of translation retarget modes and retarget sources that were written
     */
    static UInt32 AddOfMesh( CUnrealPackage& meshPackage, UInt32 meshExport, const CUnrealPackageIndex& skeletonAsset, const CUnrealObjectPathResolver& resolver, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    private:

    CUnrealSkeletonRigFacts( void );            /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETONRIGFACTS_H ? */
