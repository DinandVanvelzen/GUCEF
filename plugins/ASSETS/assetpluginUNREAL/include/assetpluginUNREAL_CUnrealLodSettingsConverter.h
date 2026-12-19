/*
 *  assetpluginUNREAL: Applies the LOD settings that a skeletal mesh names to the scene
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLODSETTINGSCONVERTER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLODSETTINGSCONVERTER_H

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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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
 *  Applies the SkeletalMeshLODSettings asset that a skeletal mesh names (its LODSettings property, found through the resolver) to
 *  the scene:
 *   - the LOD group of the mesh takes the screen size of the LOD group of the settings for each level the mesh itself gives none;
 *   - the rig fact "lodSettings" holds the settings as CUnrealSkeletalMeshLodSettingsReader read them (MinLod, hysteresis,
 *     reduction settings, bones to prioritise);
 *   - the rig fact "lodBoneRemoval" holds per LOD (the position of the LOD group in the settings) the names of the bones the
 *     bone filter removes, which CAssetSkeletonBuilder puts in the skeleton file.
 *
 *  The bone filter: the action "remove" removes the listed bone and everything below it, the bone itself stays when its entry
 *  has excludeSelf; the action "keep" removes every bone that is not a listed bone, below one or above one.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealLodSettingsConverter
{
    public:

    /**
     *  @param settings the data node CUnrealSkeletalMeshLodSettingsReader::Read() filled in
     *  @param skeleton the reference skeleton of the mesh
     *  @param group an entry of "groups" of 'settings'
     *  @param removed receives the names of the bones the filter removes
     */
    static void FindRemovedBones( const CORE::CDataNode& group, const CUnrealReferenceSkeleton& skeleton, CORE::CString::StringVector& removed, CORE::CString::StringVector& notes );

    /** Writes the facts of settings that were read; the number of LOD groups of the settings */
    static UInt32 ApplyToScene( const CORE::CDataNode& settings, const CUnrealReferenceSkeleton& skeleton, const CORE::CString& subject, UInt32 rootNode, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    /**
     *  Reads the settings asset that a mesh names and applies it. 'rootNode' is the node of the mesh whose LOD group gets the screen sizes.
     *  @param lodSettingsAsset the object the property LODSettings of the mesh holds, null for none
     *  @return the number of LOD groups of the settings, 0 when the mesh names none or the asset cannot be read
     */
    static UInt32 AddToScene( CUnrealPackage& meshPackage, UInt32 meshExport, const CUnrealPackageIndex& lodSettingsAsset, const CUnrealReferenceSkeleton& skeleton, const CUnrealObjectPathResolver& resolver, UInt32 rootNode, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    private:

    CUnrealLodSettingsConverter( void );            /**< only static members */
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLODSETTINGSCONVERTER_H ? */
