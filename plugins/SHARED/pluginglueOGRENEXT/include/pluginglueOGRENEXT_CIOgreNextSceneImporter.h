/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTSCENEIMPORTER_H
#define GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTSCENEIMPORTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"   /* forward declares the Ogre classes, which live in a build dependent namespace of OgreNext */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Imports a scene file of the SceneFormat of OgreNext for COgreNextSceneExtras. The application implements it with
 *  Ogre::SceneFormatImporter, in the component OgreNextSceneFormat, which this library does not link
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP CIOgreNextSceneImporter
{
    public:

    CIOgreNextSceneImporter( void );

    virtual ~CIOgreNextSceneImporter();

    /**
     *  Imports the nodes, items and lights of the scene file 'sceneName' of the resource group: 'dynamicRoot' and 'staticRoot' take
     *  the place of the root node of the scene (SceneFormatImporter::setRootNodes and setParentlessRootNodes). False with the reason
     *  in 'problem'; an Ogre::Exception that comes out of it counts as false.
     */
    virtual bool ImportScene( const CORE::CString& sceneName      ,
                              const CORE::CString& group          ,
                              Ogre::SceneManager& sceneManager    ,
                              Ogre::SceneNode& dynamicRoot        ,
                              Ogre::SceneNode& staticRoot         ,
                              CORE::CString& problem              ) = 0;

    private:

    CIOgreNextSceneImporter( const CIOgreNextSceneImporter& src );             /**< not implemented */
    CIOgreNextSceneImporter& operator=( const CIOgreNextSceneImporter& src );  /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CIOGRENEXTSCENEIMPORTER_H ? */
