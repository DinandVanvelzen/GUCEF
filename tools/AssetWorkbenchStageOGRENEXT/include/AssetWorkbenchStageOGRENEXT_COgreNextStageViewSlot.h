/*
 *  AssetWorkbenchStageOGRENEXT: one view of the stage of the cook target ogrenext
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

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEVIEWSLOT_H
#define ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEVIEWSLOT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGECAMERASTATE_H
#include "AssetWorkbenchLib_CStageCameraState.h"
#define ASSETWORKBENCHLIB_CSTAGECAMERASTATE_H
#endif /* ASSETWORKBENCHLIB_CSTAGECAMERASTATE_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#include "AssetWorkbenchStageOGRENEXT_macros.h"
#define ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"   /* forward declares the classes of OgreNext in the namespace of the build */

namespace Ogre
{
    class Camera;
    class SceneManager;
    class SceneNode;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One view of a stage: a camera on a scene node of its own (the camera moves, the content does not), the rectangle of the render
 *  target that the view draws into, in pixels from the top left, and the pose and projection of the camera as the stage last set
 *  them. The camera node hangs on the root node of the scene manager, so the values of the node are those in the world also
 *  before the scene graph of a frame is derived.
 */
class ASSETWORKBENCHSTAGEOGRENEXT_PUBLIC_CPP COgreNextStageViewSlot
{
    public:

    COgreNextStageViewSlot( void );

    ~COgreNextStageViewSlot();

    /** Makes the camera of the name and its node in the scene manager; false with the reason in the log, and when already made */
    bool Initialize( Ogre::SceneManager& sceneManager, const CORE::CString& cameraName );

    /** Takes the camera and its node out of the scene manager, which has to be there still */
    void Release( void );

    bool IsInitialized( void ) const;

    /** The camera, NULL before Initialize() */
    Ogre::Camera* GetCamera( void ) const;

    /** The node the camera moves on, NULL before Initialize() */
    Ogre::SceneNode* GetNode( void ) const;

    /** The name that a compositor pass uses to select the camera */
    const CORE::CString& GetCameraName( void ) const;

    void SetRect( UInt32 left, UInt32 top, UInt32 width, UInt32 height );

    UInt32 GetLeft( void ) const;

    UInt32 GetTop( void ) const;

    UInt32 GetWidth( void ) const;

    UInt32 GetHeight( void ) const;

    /** The width over the height of the rectangle; 1 for a rectangle without height */
    Float32 GetAspect( void ) const;

    ASSETWORKBENCH::CStageCameraState& GetCameraState( void );

    const ASSETWORKBENCH::CStageCameraState& GetCameraState( void ) const;

    private:

    COgreNextStageViewSlot( const COgreNextStageViewSlot& src );
    COgreNextStageViewSlot& operator=( const COgreNextStageViewSlot& src );

    private:

    Ogre::SceneManager* m_sceneManager;
    Ogre::Camera* m_camera;
    Ogre::SceneNode* m_node;
    CORE::CString m_cameraName;
    UInt32 m_left;
    UInt32 m_top;
    UInt32 m_width;
    UInt32 m_height;
    ASSETWORKBENCH::CStageCameraState m_cameraState;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRENEXT_COGRENEXTSTAGEVIEWSLOT_H ? */
