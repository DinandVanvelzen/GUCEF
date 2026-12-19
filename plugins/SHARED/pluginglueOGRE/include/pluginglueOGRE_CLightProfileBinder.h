/*
 *  pluginglueOGRE: gives the lights of a scene the light profiles their user data names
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H
#define GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreLight.h"
#include "OgreSceneNode.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILELIBRARY_H
#include "pluginglueOGRE_CLightProfileLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILELIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILELIBRARY_H ? */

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
 *  Gives every light of a scene its light profile: the resource name in the user data "lightProfile" of the light (as the
 *  DotScene loader stores it) is loaded into the light profile library, and the light gets
 *  - the profile name in its user object bindings under GetBindingKey(): the lighting state GucefPbrLighting reads it each
 *    time it draws, so the profile stays right when the library lays the atlas out again;
 *  - the shader parameters of the profile at the time of binding as custom parameter GetCustomParameterIndex() for
 *    programs that take them with the auto constant light_custom.
 *  A light without a profile (no user data, or a profile that cannot be loaded) gets no binding and the custom parameter
 *  (0, 0, 0, 0) explicitly: Ogre's light_custom leaves the value of the previous light in the constant when a light has no
 *  custom parameter of the index.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CLightProfileBinder
{
    public:

    /** The user data of a light with the resource name of its profile: "lightProfile" */
    static const Ogre::String& GetUserDataKey( void );

    /** The key of the user object bindings of a light with the profile name the lighting state uses: "GucefLightProfile" */
    static const Ogre::String& GetBindingKey( void );

    /** The index of the custom parameter of a light with the shader parameters of its profile: 0 */
    static Ogre::uint16 GetCustomParameterIndex( void );

    /** The profile name a light is bound to; false when it has none */
    static bool GetBoundProfile( const Ogre::Light& light, CORE::CString& profileName );

    explicit CLightProfileBinder( CLightProfileLibrary& library );

    /**
     *  Binds every light attached under a node (its children included). Returns the number of lights that got a profile;
     *  the problems of the profiles that could not be loaded go to 'problems' and the log.
     */
    UInt32 BindScene( Ogre::SceneNode& root, CORE::CString::StringVector& problems, const CORE::CString& group = CORE::CString() );

    /**
     *  Binds one light to a profile (the empty name: no profile). False with a problem when the profile cannot be loaded:
     *  the light then has no profile.
     */
    bool BindLight( Ogre::Light& light, const CORE::CString& profileName, CORE::CString& problem, const CORE::CString& group = CORE::CString() );

    private:

    CLightProfileBinder( const CLightProfileBinder& src );              /**< not implemented */
    CLightProfileBinder& operator=( const CLightProfileBinder& src );   /**< not implemented */

    void BindNode( Ogre::SceneNode& node, CORE::CString::StringVector& problems, const CORE::CString& group, UInt32& bound );

    CLightProfileLibrary* m_library;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CLIGHTPROFILEBINDER_H ? */
