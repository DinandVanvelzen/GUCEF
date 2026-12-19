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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_TESTAPP_TESTOGRENEXTANIMSCENEENVIRONMENT_H
#define GUCEF_ANIMPLUGIN_OGRENEXT_TESTAPP_TESTOGRENEXTANIMSCENEENVIRONMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"
#include "OgreFileSystem.h"

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTROOTSETUP_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A Root with the NULL render system and the Unlit Hlms as the default one, so that items can be made. Owns what it
 *  makes and takes it down again in the opposite order
 */
class CSceneEnvironment
{
    public:

    CSceneEnvironment( void );

    ~CSceneEnvironment();

    bool Create( void );

    void Destroy( void );

    Ogre::SceneManager* GetSceneManager( void ) const;

    private:

    CSceneEnvironment( const CSceneEnvironment& src );
    CSceneEnvironment& operator=( const CSceneEnvironment& src );

    private:

    GUCEF::PLUGINGLUE::OGRENEXT::COgreNextRootSetup m_setup;
    Ogre::RenderSystem* m_renderSystem;
    Ogre::FileSystemArchiveFactory* m_fileSystemFactory;
    Ogre::SceneManager* m_sceneManager;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_TESTAPP_TESTOGRENEXTANIMSCENEENVIRONMENT_H ? */
