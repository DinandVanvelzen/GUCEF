/*
 *  animpluginOGRENEXT_TestApp: GUCEF test application for the animpluginOGRENEXT plugin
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
#include "OgreAbiUtils.h"
#include "OgreNULLRenderSystem.h"
#include "OgreArchiveManager.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsUnlit.h"
#include "OgreSceneManager.h"

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "TestOgreNextAnimSceneEnvironment.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The folder of the data of a module in the build tree: the folder 'data' beside the folder of the programs */
CORE::CString
GetModuleDataFolder( const CORE::CString& moduleName )
{GUCEF_TRACE;

    CORE::CString path = CORE::CombinePath( CORE::RelativePath( "$MODULEDIR$" ), ".." );
    path = CORE::CombinePath( path, "data" );
    return CORE::CombinePath( path, moduleName );
}

/*-------------------------------------------------------------------------*/

/** The folder that holds the Ogre-Next files of a folder name that the Hlms gives, as 'Hlms/Common/GLSL' */
CORE::CString
GetHlmsFolder( const Ogre::String& relativePath )
{GUCEF_TRACE;

    const size_t first = relativePath.find( '/' );
    if ( Ogre::String::npos == first )
        return CORE::CString::Empty;
    const size_t second = relativePath.find( '/', first + 1 );
    const Ogre::String element = relativePath.substr( first + 1, Ogre::String::npos == second ? Ogre::String::npos : second - first - 1 );

    CORE::CString moduleName;
    if ( "Common" == element )
        moduleName = "OgreNextMain";
    else if ( "Unlit" == element )
        moduleName = "OgreNextHlmsUnlit";
    else
        return CORE::CString::Empty;
    return CORE::CombinePath( GetModuleDataFolder( moduleName ), relativePath );
}

}

/*-------------------------------------------------------------------------*/

CSceneEnvironment::CSceneEnvironment( void )
    : m_setup()
    , m_renderSystem( GUCEF_NULL )
    , m_fileSystemFactory( GUCEF_NULL )
    , m_sceneManager( GUCEF_NULL )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CSceneEnvironment::~CSceneEnvironment()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
CSceneEnvironment::Create( void )
{GUCEF_TRACE;

    if ( !m_setup.CreateRoot() )
        return false;
    Ogre::Root* root = m_setup.GetRoot();
    m_renderSystem = OGRE_NEW Ogre::NULLRenderSystem();
    root->addRenderSystem( m_renderSystem );
    root->setRenderSystem( m_renderSystem );
    root->initialise( true );

    m_fileSystemFactory = OGRE_NEW Ogre::FileSystemArchiveFactory();
    Ogre::ArchiveManager::getSingleton().addArchiveFactory( m_fileSystemFactory );

    Ogre::String dataFolder;
    Ogre::StringVector libraries;
    Ogre::HlmsUnlit::getDefaultPaths( dataFolder, libraries );
    Ogre::ArchiveManager& archives = Ogre::ArchiveManager::getSingleton();
    Ogre::Archive* dataArchive = archives.load( GetHlmsFolder( dataFolder ).STL_String(), m_fileSystemFactory->getType(), true );
    Ogre::ArchiveVec libraryArchives;
    for ( size_t i=0; i<libraries.size(); ++i )
        libraryArchives.push_back( archives.load( GetHlmsFolder( libraries[ i ] ).STL_String(), m_fileSystemFactory->getType(), true ) );
    if ( GUCEF_NULL == dataArchive )
        return false;
    root->getHlmsManager()->registerHlms( OGRE_NEW Ogre::HlmsUnlit( dataArchive, &libraryArchives ) );
    root->getHlmsManager()->useDefaultDatablockFrom( Ogre::HLMS_UNLIT );

    m_sceneManager = root->createSceneManager( Ogre::ST_GENERIC, 0, "animpluginOGRENEXT_TestApp" );
    return GUCEF_NULL != m_sceneManager;
}

/*-------------------------------------------------------------------------*/

void
CSceneEnvironment::Destroy( void )
{GUCEF_TRACE;

    Ogre::Root* root = m_setup.GetRoot();
    if ( GUCEF_NULL != root && GUCEF_NULL != m_sceneManager )
        root->destroySceneManager( m_sceneManager );
    m_sceneManager = GUCEF_NULL;
    m_setup.DestroyRoot();
    if ( GUCEF_NULL != m_renderSystem )
        OGRE_DELETE m_renderSystem;
    m_renderSystem = GUCEF_NULL;
    if ( GUCEF_NULL != m_fileSystemFactory )
        OGRE_DELETE m_fileSystemFactory;
    m_fileSystemFactory = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneManager*
CSceneEnvironment::GetSceneManager( void ) const
{GUCEF_TRACE;

    return m_sceneManager;
}

/*-------------------------------------------------------------------------*/
