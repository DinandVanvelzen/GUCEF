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

#ifndef TESTPACKSCENEIMPORTER_H
#define TESTPACKSCENEIMPORTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTSCENEIMPORTER_H
#include "pluginglueOGRENEXT_CIOgreNextSceneImporter.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTSCENEIMPORTER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTSCENEIMPORTER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Imports scene files with the component of OgreNext */
class CPackSceneImporter : public GUCEF::PLUGINGLUE::OGRENEXT::CIOgreNextSceneImporter
{
    public:

    CPackSceneImporter( void );

    virtual ~CPackSceneImporter() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ImportScene( const GUCEF::CORE::CString& sceneName      ,
                              const GUCEF::CORE::CString& group          ,
                              Ogre::SceneManager& sceneManager           ,
                              Ogre::SceneNode& dynamicRoot               ,
                              Ogre::SceneNode& staticRoot                ,
                              GUCEF::CORE::CString& problem              ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CPackSceneImporter( const CPackSceneImporter& src );                /**< not implemented */
    CPackSceneImporter& operator=( const CPackSceneImporter& src );     /**< not implemented */
};

/*-------------------------------------------------------------------------*/

#endif /* TESTPACKSCENEIMPORTER_H ? */
