/*
 *  pluginglueOGRE: What the two Ogre lines do differently for the level sequence player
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCELINE_H
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCELINE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#include "gucefSFX_CLevelSequenceDefinition.h"
#define GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#endif /* GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#include "pluginglueOGRE_ogreline.h"
#define GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_OGRELINE_H ? */

#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
namespace Ogre { class SceneManager; class SceneNode; class Camera; namespace v1 { class AnimationState; } }
#else
namespace Ogre { class SceneManager; class SceneNode; class Camera; class AnimationState; }
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
typedef Ogre::v1::AnimationState TSequenceAnimationState;
#else
typedef Ogre::AnimationState TSequenceAnimationState;
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  How the source of the level sequence player, which both Ogre lines compile, finds things in a scene of its line. It is an internal class of
 *  the support library of each line, defined in pluginglueOGRE_CLevelSequenceLine.cpp for Ogre 1.x and in
 *  pluginglueOGRENEXT_CLevelSequenceLine.cpp for OgreNext.
 */
class CLevelSequenceLine
{
    public:

    typedef GUCEF::vector< Ogre::SceneNode* > TSceneNodeVector;

    /** The node of a name, the first one when there are more. NULL without one */
    static Ogre::SceneNode* FindNode( Ogre::SceneManager& sceneManager, const CORE::CString& name );

    /** NULL without one */
    static Ogre::Camera* FindCamera( Ogre::SceneManager& sceneManager, const CORE::CString& name );

    /** Adds the scene nodes that an animation of the scene moves */
    static void GetAnimatedNodes( Ogre::SceneManager& sceneManager, const CORE::CString& animation, TSceneNodeVector& nodes );

    /** The value of a parameter that a track moves. False when there is no such material, parameter or collection, or the line cannot set it */
    static bool GetMaterialValue( const SFX::CLevelSequenceDefinition::SMaterialTrack& track, Float32 value[ 4 ] );

    static void SetMaterialValue( const SFX::CLevelSequenceDefinition::SMaterialTrack& track, const Float32 value[ 4 ] );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCELINE_H ? */
