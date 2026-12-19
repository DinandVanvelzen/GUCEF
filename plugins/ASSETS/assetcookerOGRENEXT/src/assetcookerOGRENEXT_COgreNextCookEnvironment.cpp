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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreRoot.h"
#include "OgreException.h"
#include "OgreMeshLodGenerator.h"
#include "OgreDefaultHardwareBufferManager.h"
#include "OgreResourceGroupManager.h"
#include "OgreNULLRenderSystem.h"
#include "Vao/OgreNULLVaoManager.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#include "pluginglueOGRENEXT_COgreNextLineLockScope.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTLINELOCKSCOPE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

#include "assetcookerOGRENEXT_COgreNextCookEnvironment.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString COgreNextCookEnvironment::ResourceGroupName = "AssetCookerOGRENEXT";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextCookEnvironment::COgreNextCookEnvironment( void )
    : m_prepared( false )
    , m_ownsRoot( false )
    , m_madeOgreGlobal( false )
    , m_madeResourceGroup( false )
    , m_renderSystem( GUCEF_NULL )
    , m_lodGenerator( GUCEF_NULL )
    , m_bufferManager( GUCEF_NULL )
    , m_vaoManager( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextCookEnvironment::~COgreNextCookEnvironment()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCookEnvironment::IsPrepared( void ) const
{GUCEF_TRACE;

    return m_prepared;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCookEnvironment::IsRootOwned( void ) const
{GUCEF_TRACE;

    return m_ownsRoot;
}

/*-------------------------------------------------------------------------*/

Ogre::v1::HardwareBufferManagerBase*
COgreNextCookEnvironment::GetHardwareBufferManager( void ) const
{GUCEF_TRACE;

    return m_bufferManager;
}

/*-------------------------------------------------------------------------*/

Ogre::VaoManager*
COgreNextCookEnvironment::GetVaoManager( void ) const
{GUCEF_TRACE;

    return m_vaoManager;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCookEnvironment::MakeRoot( CORE::CString& problem )
{GUCEF_TRACE;

    m_madeOgreGlobal = GUCEF_NULL == PLUGINGLUE::OGRENEXT::COgreNextGlobal::GetThreadCurrentContextOwnerIfLoaded();
    PLUGINGLUE::OGRENEXT::COgreNextRootSetup& rootSetup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
    if ( !rootSetup.CreateRoot() || GUCEF_NULL == rootSetup.GetRoot() )
    {
        problem = "the OgreNext Root cannot be made";
        return false;
    }
    m_ownsRoot = true;

    PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
    Ogre::Root* root = rootSetup.GetRoot();
    m_renderSystem = OGRE_NEW Ogre::NULLRenderSystem();
    root->addRenderSystem( m_renderSystem );
    root->setRenderSystem( m_renderSystem );
    // the window of the NULL render system, with which its managers come, is not a window of the system
    root->initialise( true );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "assetcookerOGRENEXT: Made the OgreNext Root, headless" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextCookEnvironment::Prepare( CORE::CString& problem )
{GUCEF_TRACE;

    if ( m_prepared )
        return true;

    try
    {
        if ( GUCEF_NULL == Ogre::Root::getSingletonPtr() && !MakeRoot( problem ) )
        {
            Release();
            return false;
        }

        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;
        m_bufferManager = OGRE_NEW Ogre::v1::DefaultHardwareBufferManagerBase();
        m_vaoManager = OGRE_NEW Ogre::NULLVaoManager();
        if ( GUCEF_NULL == Ogre::MeshLodGenerator::getSingletonPtr() )
            m_lodGenerator = OGRE_NEW Ogre::MeshLodGenerator();

        Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
        if ( !groups.resourceGroupExists( ResourceGroupName.STL_String() ) )
        {
            groups.createResourceGroup( ResourceGroupName.STL_String(), false );
            m_madeResourceGroup = true;
        }
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "OgreNext cannot be prepared: " + CORE::CString( e.getFullDescription() );
        Release();
        return false;
    }

    m_prepared = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreNextCookEnvironment::Release( void )
{GUCEF_TRACE;

    m_prepared = false;
    {
        PLUGINGLUE::OGRENEXT::COgreNextLineLockScope lineLock;

        // the meshes of the group go before the managers of their buffers
        try
        {
            if ( m_madeResourceGroup && GUCEF_NULL != Ogre::ResourceGroupManager::getSingletonPtr() )
                Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( ResourceGroupName.STL_String() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "assetcookerOGRENEXT: The resource group of the cooker cannot be destroyed: " << e.getFullDescription() );
        }
        m_madeResourceGroup = false;

        OGRE_DELETE m_lodGenerator;
        m_lodGenerator = GUCEF_NULL;
        OGRE_DELETE m_vaoManager;
        m_vaoManager = GUCEF_NULL;
        OGRE_DELETE m_bufferManager;
        m_bufferManager = GUCEF_NULL;
    }

    // the Root uses its render system until it is gone
    if ( m_madeOgreGlobal )
        PLUGINGLUE::OGRENEXT::COgreNextGlobal::Deinstance();
    else
    if ( m_ownsRoot )
        PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup().DestroyRoot();
    m_madeOgreGlobal = false;
    m_ownsRoot = false;
    OGRE_DELETE m_renderSystem;
    m_renderSystem = GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
