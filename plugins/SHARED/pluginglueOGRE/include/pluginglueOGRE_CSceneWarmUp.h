/*
 *  pluginglueOGRE: applies the LOD hysteresis of meshes to the mesh LOD changes of Ogre entities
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENEWARMUP_H
#define GUCEF_PLUGINGLUE_OGRE_CSCENEWARMUP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Draws a scene once with all of its objects, so that the programs of the materials are generated, compiled and linked while a scene loads and not when
 *  an object comes into view for the first time. Its textures are loaded with it. The picture goes to the target of the viewport and its buffers are not swapped: the frame that follows
 *  draws over it.
 *
 *  The view and the shadow textures have the objects outside of them too, those farther than their rendering distance and those hidden with
 *  setVisible( false ). A scene whose meshes have levels of detail is drawn once per level, because a level can be another mesh with materials of its own. What the
 *  objects had is as before afterwards. Materials that an object gets later are not made. The compositors of the viewport are drawn with it.
 *
 *  Draw() is called between two frames, from the thread that renders.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CSceneWarmUp
{
    public:

    /** False with the reason when the viewport could not be drawn; the scene is as it was then too. 'objectCount' is what the scene had to draw */
    static bool Draw( Ogre::Viewport& viewport, UInt32& objectCount, CORE::CString& problem );

    private:

    enum ELimits
    {
        MaxLevels = 16          /**< the levels of detail that are drawn */
    };

    /** An object with what it had before */
    class CShownObject
    {
        public:

        Ogre::MovableObject* object;
        Ogre::Real distance;
        bool isVisible;
    };
    typedef GUCEF::vector< CShownObject > TShownObjectVector;

    /** Makes the objects of a node and those below it visible at every distance */
    static void Show( const Ogre::SceneNode& node, TShownObjectVector& objects, UInt32& levelCount );

    CSceneWarmUp( void );                                     /**< not implemented */
    CSceneWarmUp( const CSceneWarmUp& src );                  /**< not implemented */
    CSceneWarmUp& operator=( const CSceneWarmUp& src );       /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENEWARMUP_H ? */
