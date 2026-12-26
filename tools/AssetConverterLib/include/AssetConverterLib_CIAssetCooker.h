/*
 *  AssetConverterLib: the interface of the cookers of the intermediate into runtime files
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

#ifndef ASSETCONVERTERLIB_CIASSETCOOKER_H
#define ASSETCONVERTERLIB_CIASSETCOOKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTGLOBALONREGISTRY_H
#include "gucefCORE_CTGlobalONRegistry.h"
#define GUCEF_CORE_CTGLOBALONREGISTRY_H
#endif /* GUCEF_CORE_CTGLOBALONREGISTRY_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */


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

class CAssetScene;
class CCookSettings;
class CConversionReport;

/*-------------------------------------------------------------------------*/

/**
 *  A cooker: turns the intermediate of a pack into the runtime files of a target ("ogre", "ogrenext"). The pipeline
 *  calls Cook() once per cook profile, on the calling thread, with the assets to cook (those whose cache entry is not
 *  current and whose validation allows it) and the output folder of the profile. For each asset the cooker selects it
 *  in the report (CConversionReport::SelectAsset() with CCookSettings::SAsset::assetPath) and reports the files it
 *  wrote with the profile name and the files each references: the reference graph and the size report are made of
 *  them. GetVersion() is part of the cache key.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CIAssetCooker
{
    public:

    CIAssetCooker( void );

    virtual ~CIAssetCooker();

    virtual CORE::CString GetTargetName( void ) const = 0;

    virtual UInt32 GetVersion( void ) const = 0;

    /** The most bones a submesh may use with the hardware skinning of the target, for the BoneLimit validator; 0 for no limit (the default) */
    virtual UInt32 GetMaxBonesPerSubMesh( void ) const;

    /**
     *  Whether Cook() carries out the rule, one of CAssetPackManifest::GetCookerRules(); false is the default. A run whose manifest
     *  has such a rule and whose cookers all answer false is refused
     */
    virtual bool SupportsRule( const CORE::CString& ruleName ) const;

    /**
     *  Whether the shaders of the target normalise the normal and the tangent per pixel before they turn a normal map, instead of using them as
     *  they are interpolated (the default). A bake for the target needs to know (CSurfaceTransferSettings::ETangentFrame)
     */
    virtual bool UsesNormalisedTangentFrame( void ) const;

    virtual bool Cook( const CORE::CString& intermediateDir, const CORE::CString& outDir, const CCookSettings& settings, CConversionReport& report ) = 0;

    /**
     *  An optional capability: builds the runtime objects of a scene in memory, in the engine of the target, without writing
     *  files, for a viewer that shows an edited scene as the cook would make it (the rig edit session of the workbench). The
     *  objects are made by the same code as those of Cook(). Called on the thread the engine is used on (that of Cook()).
     *
     *  'options': "name" (a prefix that makes the names of the objects unique; required), "materials" (a child with one
     *  value per material of the scene: the name of an engine material to use for it, empty for the default) and
     *  "defaultMaterial" (for submeshes without a material, or whose material is not named). With "levels" (true) the meshes
     *  get the authored levels of the LOD groups of the scene; without it, or when the cooker has no levels for its mesh, there
     *  is a mesh for each of them. "textureRoot" and "textureGroup" give the materials that the cooker makes their textures:
     *  a VFS folder to write to, and the resource group of the engine that has this folder as a location. The files are in the
     *  folder <textureRoot>/<name>, which the caller removes after ReleaseInMemory(). A cooker that makes no materials ignores both.
     *  'built' gets what was made, for ReleaseInMemory() and for the viewer: "resourceGroup", and per mesh a child "mesh"
     *  with "name", "mesh" (its index in the scene), "skin" (-1 for none), "skeleton" (the name of its skeleton, empty
     *  for none), "levels" (how many levels of detail it has, the first one included; of cookers that build them) and "meshApi" ("v1" for a mesh that entities show, the meaning of a missing value; "v2" for a mesh of
     *  OgreNext that items show), per skin a child "skeleton" with "name" and "skin", and per material that was made a
     *  child "material" with its name as the value, per texture of those materials a child "texture" with its name in the engine.
     *  False when the cooker cannot (the default) or when nothing could be built; what was built is in 'built' either way.
     */
    virtual bool BuildInMemory( const CAssetScene& scene, const CORE::CDataNode& options, CORE::CDataNode& built, CConversionReport& report );

    /** Takes what BuildInMemory() made out of the engine again; the default does nothing */
    virtual void ReleaseInMemory( const CORE::CDataNode& built );

    private:

    CIAssetCooker( const CIAssetCooker& src );            /**< not implemented */
    CIAssetCooker& operator=( const CIAssetCooker& src ); /**< not implemented */
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CIAssetCooker, MT::CMutex > TAssetCookerPtr;
typedef CORE::CTGlobalONRegistry< CIAssetCooker, MT::CMutex > TAssetCookerRegistry;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CIASSETCOOKER_H ? */
