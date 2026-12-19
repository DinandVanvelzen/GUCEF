/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CIEFFECTSOCKETSOURCE_H
#define GUCEF_PLUGINGLUE_OGRE_CIEFFECTSOCKETSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#include "pluginglueOGRE_ogreline.h"
#define GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_OGRELINE_H ? */

#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
#include "OgreVector3.h"
#else
#include "OgreVector.h"
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */
#include "OgreQuaternion.h"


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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Where the sockets of an effect target are, in world space, for the effect player. The player owns the scene nodes
 *  of its effects and places them from this every Update(), so effects never hang on the target's own nodes or bones:
 *  no Ogre TagPoints, nothing dangles when the target's entity goes, and sockets move also while the entity is not
 *  rendered. Implementations: CEffectNodeSocketSource (scene nodes and Ogre bones), and in animpluginOGRE
 *  COgreSocketAttacher (from the evaluated GUCEF pose).
 *
 *  The source must be up to date before CEffectPlayer::Update() runs (apply the frame's pose first). Called on the
 *  thread that renders. GetSocketWorldTransform() is on the hot path: no allocation.
 */
class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP CIEffectSocketSource
{
    public:

    enum { InvalidSocket = 0xFFFFFFFF };

    virtual ~CIEffectSocketSource();

    /** The index of a named socket, InvalidSocket when there is none; the player resolves names once per play */
    virtual UInt32 FindSocket( const CORE::CString& name ) const = 0;

    virtual UInt32 GetSocketCount( void ) const = 0;

    /** False for an invalid index; the outputs are then unchanged */
    virtual bool GetSocketWorldTransform( UInt32 socketIndex, Ogre::Vector3& position, Ogre::Quaternion& orientation ) const = 0;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CIEFFECTSOCKETSOURCE_H ? */
