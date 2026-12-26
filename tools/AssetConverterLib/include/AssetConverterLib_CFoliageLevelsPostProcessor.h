/*
 *  AssetConverterLib: gives trees their levels of detail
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

#ifndef ASSETCONVERTERLIB_CFOLIAGELEVELSPOSTPROCESSOR_H
#define ASSETCONVERTERLIB_CFOLIAGELEVELSPOSTPROCESSOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CFOLIAGELEVELSETTINGS_H
#include "AssetConverterLib_CFoliageLevelSettings.h"
#define ASSETCONVERTERLIB_CFOLIAGELEVELSETTINGS_H
#endif /* ASSETCONVERTERLIB_CFOLIAGELEVELSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H
#include "AssetConverterLib_CIAssetPostProcessor.h"
#define ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CIASSETPOSTPROCESSOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  "FoliageLevels": gives the trees of an asset a level of detail of cluster cards (CFoliageClusterBuilder) for the middle distances. It is in every stack, behind
 *  the reduction of the meshes and the transfer of their surface, and works on every mesh that is a tree (CFoliageClusterBuilder::FindFoliage()) unless the settings
 *  of the asset have "FoliageLevels" with "enabled" false.
 *
 *  - The first level loses the cards that no view and no light reaches.
 *  - The cluster level is a mesh, a material and PNG pictures of its own: colour with opacity, normal, and roughness with metalness when it is not matte. They are
 *    beside the pictures that an importer takes out of a file ("embedded" in the intermediate folder). It becomes the second level of the LOD group of the node.
 *  - Further levels that the asset has itself, or that a reduction would make, are left out: they show other leaves than the first level and pop.
 *  - What replaces the tree in the far distance is the picture that the cooker of an engine makes (an impostor).
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CFoliageLevelsPostProcessor : public CIAssetPostProcessor
{
    public:

    static const CORE::CString TypeName;    /**< "FoliageLevels" */
    static const CORE::CString ExtrasName;  /**< "foliageLevels": the member of the extras of the sidecar with an entry per tree */

    CFoliageLevelsPostProcessor( void );

    virtual ~CFoliageLevelsPostProcessor() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetVersion( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsActiveFor( const CAssetScene& scene, const CORE::CDataNode& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Process( CAssetScene& scene, const CORE::CDataNode& settings, CConversionReport& report ) GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Gives the trees of the scene their cluster level.
     *  @param folder the VFS folder for the pictures; it is made
     *  @param assetName names the textures and materials
     *  @return the number of trees that got one
     */
    static UInt32 AddLevels( CAssetScene& scene, const CFoliageLevelSettings& settings, const CORE::CString& folder, const CORE::CString& assetName, CConversionReport& report );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CFOLIAGELEVELSPOSTPROCESSOR_H ? */
