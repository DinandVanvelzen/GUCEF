/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H
#define GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#include "OgrePrerequisites.h"

#ifndef GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#include "assetcookerOGRENEXT_macros.h"
#define GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre {
class MeshLodGenerator;
class NULLRenderSystem;
class NULLVaoManager;
class VaoManager;
namespace v1 {
class DefaultHardwareBufferManagerBase;
class HardwareBufferManagerBase;
}
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What OgreNext needs to build and write meshes and skeletons without a window and without a graphics driver.
 *
 *  Prepare() takes the Root of the process and makes the rest, once:
 *    - the Root through pluginglueOGRENEXT (COgreNextGlobal), when no Root exists, with the NULL render system: the Root
 *      without plugin, configuration and log files, its log in the GUCEF logs;
 *    - the MeshLodGenerator, when there is none;
 *    - the resource group of the cooker (ResourceGroupName), outside the global pool, where the meshes and skeletons live
 *      while an asset is cooked;
 *    - buffer managers of its own, for the v1 meshes that the cook builds (GetHardwareBufferManager()) and for the v2
 *      meshes that are imported from them (GetVaoManager()). Their buffers are in memory. A mesh of the cook uses these and
 *      not those of the render system, so a cook makes no graphics call, whatever render system the Root has.
 *  Release() takes down what Prepare() made, in the opposite order; what was there already is left to its owner.
 *
 *  The default LOD strategy of a Root of the process stays as it is; the meshes are built with that of COgreNextRootSetup.
 *
 *  The managers of OgreNext take no locks. Prepare() and Release() hold the line lock of pluginglueOGRENEXT
 *  (COgreNextLineLockScope) while they work on them, and so does a cook for its work on the managers.
 */
class GUCEF_ASSETCOOKER_OGRENEXT_EXPORT_CPP COgreNextCookEnvironment
{
    public:

    static const CORE::CString ResourceGroupName;   /**< "AssetCookerOGRENEXT" */

    COgreNextCookEnvironment( void );

    ~COgreNextCookEnvironment();

    /** True when everything is there; false with the reason in 'problem' */
    bool Prepare( CORE::CString& problem );

    void Release( void );

    bool IsPrepared( void ) const;

    /** Whether Prepare() made the Root, else it is the one of the process */
    bool IsRootOwned( void ) const;

    /** The manager for the buffers of the v1 meshes of the cook (v1::Mesh::setHardwareBufferManager()), null when not prepared */
    Ogre::v1::HardwareBufferManagerBase* GetHardwareBufferManager( void ) const;

    /** The manager for the buffers of the v2 meshes of the cook (Mesh::_setVaoManager()) and for MeshSerializer, null when not prepared */
    Ogre::VaoManager* GetVaoManager( void ) const;

    private:

    /** Makes the Root with the NULL render system. Called without the line lock, which the making of the Root takes itself */
    bool MakeRoot( CORE::CString& problem );

    COgreNextCookEnvironment( const COgreNextCookEnvironment& src );              /**< not implemented */
    COgreNextCookEnvironment& operator=( const COgreNextCookEnvironment& src );   /**< not implemented */

    private:

    bool m_prepared;
    bool m_ownsRoot;
    bool m_madeOgreGlobal;
    bool m_madeResourceGroup;
    Ogre::NULLRenderSystem* m_renderSystem;
    Ogre::MeshLodGenerator* m_lodGenerator;
    Ogre::v1::DefaultHardwareBufferManagerBase* m_bufferManager;
    Ogre::NULLVaoManager* m_vaoManager;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRENEXT_COGRENEXTCOOKENVIRONMENT_H ? */
