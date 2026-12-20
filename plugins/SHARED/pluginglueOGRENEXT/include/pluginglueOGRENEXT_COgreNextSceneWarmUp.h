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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEWARMUP_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEWARMUP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"   /* forward declares the Ogre classes, which live in a build dependent namespace of OgreNext */
#include "Math/Simple/OgreAabb.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  Draws a scene once with all of its objects, so that the shaders of the materials and the states of the pipeline are made while a scene loads and
 *  not when an object comes into view for the first time. The picture goes to the target of the workspace, which is not shown: the frame that follows
 *  draws over it.
 *
 *  Every pass of the workspace draws every object of its render queues and visibility flags, the shadow maps too: objects outside of the view, farther than their
 *  rendering distance and hidden with setVisible( false ), such as the levels of detail that are meshes of their own. The boxes and the visibility are those
 *  from before afterwards. Materials that an object gets later are not made.
 *
 *  Draw() is called between two frames, from the thread that renders. The look (COgreNextSceneLook::Update()) and the application have to have set what they set before
 *  a frame. COgreNextSceneBinder calls it for the scenes with a look.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextSceneWarmUp
{
    public:

    /** False with the reason when the workspace could not be drawn; the scene is as it was then too. 'objectCount' is what the scene had to draw */
    static bool Draw( Ogre::SceneManager& sceneManager, Ogre::CompositorWorkspace& workspace, UInt32& objectCount, CORE::CString& problem );

    private:

    /** An object with what it had before */
    class CShownObject
    {
        public:

        Ogre::MovableObject* object;
        Ogre::Aabb box;
        bool isVisible;
    };
    typedef GUCEF::vector< CShownObject > TShownObjectVector;

    static void Show( Ogre::SceneManager& sceneManager, TShownObjectVector& objects );

    static void Restore( Ogre::SceneManager& sceneManager, const TShownObjectVector& objects );

    COgreNextSceneWarmUp( void );                                             /**< not implemented */
    COgreNextSceneWarmUp( const COgreNextSceneWarmUp& src );                  /**< not implemented */
    COgreNextSceneWarmUp& operator=( const COgreNextSceneWarmUp& src );       /**< not implemented */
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEWARMUP_H ? */
