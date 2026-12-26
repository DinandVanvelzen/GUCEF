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

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTNODESOCKETSOURCE_H
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTNODESOCKETSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H
#include "pluginglueOGRE_CEffectTarget.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H ? */

#ifndef GUCEF_SFX_CIEFFECTSOCKETSOURCE_H
#include "gucefSFX_CIEffectSocketSource.h"
#define GUCEF_SFX_CIEFFECTSOCKETSOURCE_H
#endif /* GUCEF_SFX_CIEFFECTSOCKETSOURCE_H ? */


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
 *  Sockets on scene nodes and on bones of Ogre entities (OgreNext: items), for targets without a GUCEF skeleton: the muzzle node of a
 *  tower, a bone of an Ogre-animated mesh. A node socket is the node's derived transform times its offset; a bone
 *  socket is the bone's derived transform in the entity's parent node times its offset. Ogre updates bones only when
 *  it animates the entity (when it is rendered), so bone sockets of an entity off screen keep their last place; use
 *  COgreSocketAttacher of animpluginOGRE (COgreNextSocketAttacher of animpluginOGRENEXT) for GUCEF-animated characters.
 *
 *  Holds raw Ogre pointers: remove the sockets (or release the target in the player) before the nodes or entities go.
 */
class GUCEF_PLUGINGLUE_OGRELINE_EXPORT_CPP CEffectNodeSocketSource : public SFX::CIEffectSocketSource
{
    public:

    CEffectNodeSocketSource( void );
    virtual ~CEffectNodeSocketSource() GUCEF_VIRTUAL_OVERRIDE;

    /** Adds or replaces the socket of the same name; returns its index */
    UInt32 SetNodeSocket( const CORE::CString& name, Ogre::Node* node,
                          const Ogre::Vector3& offsetPosition = Ogre::Vector3::ZERO,
                          const Ogre::Quaternion& offsetOrientation = Ogre::Quaternion::IDENTITY );

    /** A bone of the entity, by name; false when the entity has no skeleton or no such bone */
    bool SetBoneSocket( const CORE::CString& name, TEffectEntity* entity, const CORE::CString& bone,
                        const Ogre::Vector3& offsetPosition = Ogre::Vector3::ZERO,
                        const Ogre::Quaternion& offsetOrientation = Ogre::Quaternion::IDENTITY );

    void Clear( void );

    virtual UInt32 FindSocket( const CORE::CString& name ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetSocketCount( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool GetSocketWorldTransform( UInt32 socketIndex, MATH::TFloat32Vector3D& position, MATH::TFloat32Quaternion& orientation ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    class SSocket
    {
        public:

        CORE::CString name;
        Ogre::Node* node;               /**< NULL for a bone socket */
        Ogre::Bone* bone;               /**< NULL for a node socket */
        TEffectEntity* entity;          /**< for a bone socket: the entity whose parent node the bone is relative to */
        Ogre::Vector3 offsetPosition;
        Ogre::Quaternion offsetOrientation;

        SSocket( void )
            : name()
            , node( GUCEF_NULL )
            , bone( GUCEF_NULL )
            , entity( GUCEF_NULL )
            , offsetPosition()
            , offsetOrientation()
        {}
    };
    typedef GUCEF::vector< SSocket > TSocketVector;
    TSocketVector m_sockets;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTNODESOCKETSOURCE_H ? */
