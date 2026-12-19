/*
 *  pluginglueOGRECOMMON: Header only adapters between GUCEF and the Ogre 1.x and Ogre-Next APIs, compiled into the plugins that use them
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

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_OGREV1NAMES_H
#define GUCEF_PLUGINGLUE_OGRECOMMON_OGREV1NAMES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H
#include "pluginglueOGRECOMMON_macros.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_MACROS_H ? */

#include "OgreSkeleton.h"
#include "OgreSkeletonSerializer.h"
#include "OgreAnimation.h"
#include "OgreAnimationTrack.h"
#include "OgreKeyFrame.h"
#include "OgreResourceGroupManager.h"
#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #include "OgreOldBone.h"
  #include "OgreOldSkeletonManager.h"
#else
  #include "OgreBone.h"
  #include "OgreSkeletonManager.h"
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The skeleton and animation classes of the Ogre 1.x API under one set of names for both lines. Ogre-Next keeps
 *  these classes as the "v1" classes, in Ogre::v1, and names the bone and the skeleton manager of them OldBone,
 *  OldNode and OldSkeletonManager; Ogre 1.x has them in Ogre under their plain names. Code that reads or writes
 *  skeleton files and the animations of a skeleton is written once against these names.
 *
 *  OgreV1 is the namespace of the classes, for the names that are the same in both lines (Skeleton, Animation,
 *  TransformKeyFrame, SkeletonSerializer, the interpolation modes). The typedefs are the names that differ.
 */
#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
namespace OgreV1 = Ogre::v1;
#else
namespace OgreV1 = Ogre;
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

typedef OgreV1::Skeleton                    TOgreV1Skeleton;
typedef OgreV1::SkeletonPtr                 TOgreV1SkeletonPtr;
typedef OgreV1::SkeletonSerializer          TOgreV1SkeletonSerializer;
typedef OgreV1::Animation                   TOgreV1Animation;
typedef OgreV1::TransformKeyFrame           TOgreV1TransformKeyFrame;

#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT

typedef OgreV1::OldBone                     TOgreV1Bone;
typedef OgreV1::OldNode                     TOgreV1Node;
typedef OgreV1::OldSkeletonManager          TOgreV1SkeletonManager;
typedef OgreV1::OldNodeAnimationTrack       TOgreV1NodeAnimationTrack;
typedef OgreV1::Animation::OldNodeTrackList TOgreV1NodeTrackList;

#else

typedef OgreV1::Bone                        TOgreV1Bone;
typedef OgreV1::Node                        TOgreV1Node;
typedef OgreV1::SkeletonManager             TOgreV1SkeletonManager;
typedef OgreV1::NodeAnimationTrack          TOgreV1NodeAnimationTrack;
typedef OgreV1::Animation::NodeTrackList    TOgreV1NodeTrackList;

#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/*-------------------------------------------------------------------------*/

/** The tracks of an animation that animate the bones of a skeleton, by bone handle */
inline const TOgreV1NodeTrackList&
GetOgreV1NodeTrackList( const TOgreV1Animation& animation )
{GUCEF_TRACE;

    #if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
    return animation._getOldNodeTrackList();
    #else
    return animation._getNodeTrackList();
    #endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */
}

/*-------------------------------------------------------------------------*/

/** The resource group that Ogre keeps for resources that belong to no file set */
inline Ogre::String
GetOgreV1InternalResourceGroupName( void )
{GUCEF_TRACE;

    #if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
    return Ogre::ResourceGroupManager::INTERNAL_RESOURCE_GROUP_NAME;
    #else
    return Ogre::String( Ogre::RGN_INTERNAL );
    #endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_NAMESPACE */
}  /* namespace PLUGINGLUE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_OGREV1NAMES_H ? */
