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

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreVector.h"
#include "OgreQuaternion.h"
#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_SFX_CIEFFECTSOCKETSOURCE_H
#include "gucefSFX_CIEffectSocketSource.h"
#define GUCEF_SFX_CIEFFECTSOCKETSOURCE_H
#endif /* GUCEF_SFX_CIEFFECTSOCKETSOURCE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre { class SceneNode; class Entity; }

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/


/**
 *  The description of something effects play on, given to CEffectPlayer::RegisterTarget(): a base node (a unit, a
 *  tower) or a fixed world position, the entities TINT layers colour (the body, a weapon, a mount; all their sub
 *  entities), the bounding radius sizes scale with, and the source of its sockets. Effects on a socket the source does
 *  not have, or on a target without a source, play at the base node (or world position).
 *
 *  A plain value with raw pointers that owns nothing; the player keeps a copy per registered target. Release the
 *  target in the player (CEffectPlayer::ReleaseTarget) before its nodes, entities or socket source go.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CEffectTarget
{
    public:

    typedef GUCEF::vector< Ogre::Entity* > TEntityVector;

    Ogre::SceneNode* baseNode;                  /**< NULL: the target is at worldPosition */
    Ogre::Vector3 worldPosition;
    TEntityVector entities;                     /**< for TINT layers */
    Float32 boundingRadius;
    const SFX::CIEffectSocketSource* sockets;        /**< NULL: no sockets */

    CEffectTarget( void );
    explicit CEffectTarget( Ogre::SceneNode* baseNode, Float32 boundingRadius = 1.0f, const SFX::CIEffectSocketSource* sockets = GUCEF_NULL );

    static CEffectTarget AtWorldPosition( const Ogre::Vector3& position, Float32 boundingRadius = 1.0f );

    /** The base node's derived position when there is one, otherwise worldPosition */
    Ogre::Vector3 GetWorldPosition( void ) const;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H ? */
