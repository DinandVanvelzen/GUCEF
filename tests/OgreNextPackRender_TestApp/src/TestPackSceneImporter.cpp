/*
 *  OgreNextPackRender_TestApp: draws the content of a resource pack with OgreNext, with nothing but the pack mounted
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

#include "OgreResourceGroupManager.h"
#include "OgreRoot.h"
#include "OgreSceneFormatImporter.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "TestPackSceneImporter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackSceneImporter::CPackSceneImporter( void )
    : PLUGINGLUE::OGRENEXT::CIOgreNextSceneImporter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackSceneImporter::~CPackSceneImporter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackSceneImporter::ImportScene( const CORE::CString& sceneName, const CORE::CString& group, Ogre::SceneManager& sceneManager, Ogre::SceneNode& dynamicRoot, Ogre::SceneNode& staticRoot, CORE::CString& )
{GUCEF_TRACE;

    const Ogre::String text = Ogre::ResourceGroupManager::getSingleton().openResource( sceneName.STL_String(), group.STL_String() )->getAsString();
    Ogre::SceneFormatImporter importer( Ogre::Root::getSingletonPtr(), &sceneManager, Ogre::BLANKSTRING );
    importer.setRootNodes( &dynamicRoot, &staticRoot );
    importer.setParentlessRootNodes( &dynamicRoot, &staticRoot );
    importer.importScene( sceneName.STL_String(), text.c_str(), (Ogre::uint32) ( Ogre::SceneFlags::SceneNodes | Ogre::SceneFlags::Items | Ogre::SceneFlags::Lights | Ogre::SceneFlags::Decals ) );
    return true;
}

/*-------------------------------------------------------------------------*/
