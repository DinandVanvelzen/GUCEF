/*
 *  animpluginOGRENEXT: GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWDSOCKETSOURCE_H
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWDSOCKETSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CSOCKETSET_H
#include "gucefANIMATION_CSocketSet.h"
#define GUCEF_ANIMATION_CSOCKETSET_H
#endif /* GUCEF_ANIMATION_CSOCKETSET_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H
#include "pluginglueOGRE_CEffectTarget.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H
#include "animpluginOGRENEXT_macros.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H ? */

namespace GUCEF { namespace ANIMATION { class CRigMapping; } }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreNextCrowd;

/**
 *  The sockets of a socket set on a character of a COgreNextCrowd, as a socket source for the effect player: what COgreNextSocketAttacher is for an animated item. The sockets follow the
 *  pose of the last COgreNextCrowd::Update() at any distance.
 *
 *  MakeTarget() gives the description to register with the player. Release the target before Unbind() and before the character is removed. Reading allocates nothing.
 */
class GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_CPP COgreNextCrowdSocketSource : public SFX::CIEffectSocketSource
{
    public:

    COgreNextCrowdSocketSource( void );

    virtual ~COgreNextCrowdSocketSource() GUCEF_VIRTUAL_OVERRIDE;

    /** Resolves the sockets for the skeleton of the character, roles through 'mapping', which may be NULL. Sockets that do not resolve are logged and left out. False without such a character */
    bool Bind( const COgreNextCrowd& crowd, UInt32 character, const ANIMATION::CSocketSet& sockets, const ANIMATION::CRigMapping* mapping = GUCEF_NULL );

    void Unbind( void );

    bool IsBound( void ) const;

    /** The node, the item and the bounding radius of the character with this source */
    PLUGINGLUE::OGRENEXT::CEffectTarget MakeTarget( void ) const;

    virtual UInt32 FindSocket( const CORE::CString& name ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetSocketCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetSocketWorldTransform( UInt32 socketIndex, MATH::TFloat32Vector3D& position, MATH::TFloat32Quaternion& orientation ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreNextCrowdSocketSource( const COgreNextCrowdSocketSource& src );              /**< not implemented */
    COgreNextCrowdSocketSource& operator=( const COgreNextCrowdSocketSource& src );   /**< not implemented */

    private:

    const COgreNextCrowd* m_crowd;
    UInt32 m_character;
    ANIMATION::CSocketSet::TResolvedSocketVector m_sockets;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTCROWDSOCKETSOURCE_H ? */
