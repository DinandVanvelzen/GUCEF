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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEAPPLIER_H
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEAPPLIER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H
#include "animpluginOGRENEXT_macros.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H ? */

#include "OgrePrerequisites.h"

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

/**
 *  Writes poses of a skeleton definition into the bones of an Ogre-Next skeleton instance, normally the instance of an
 *  Item.
 *
 *  Bind() matches every bone of the definition with a bone of the instance by name and accepts the match only when the
 *  parent of the Ogre-Next bone is the bone bound to the parent in the definition: a skeleton from another source
 *  with another hierarchy is not driven wrongly. Every bound bone is made a manual bone, so the skeleton instance does
 *  not reset it to the binding pose. The table is built once.
 *
 *  Apply() sets the local position, orientation and scale of every bound bone from the pose: Ogre-Next bone
 *  transforms are relative to the parent, as the locals of gucefANIMATION. It allocates nothing and runs on the thread
 *  that owns the scene manager; items that share a skeleton instance need one applier for the instance.
 *
 *  Held bones (SetHeldBones) are left out of Apply(): the bones that a level of detail does not evaluate are set to
 *  the binding pose of the Ogre-Next skeleton definition from the moment they are held.
 *
 *  The applier does not own the skeleton instance: Unbind() before the instance is destroyed hands the bones back to
 *  Ogre-Next; destroying a bound applier forgets the bones without touching them.
 */
class GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_CPP COgreNextPoseApplier
{
    public:

    COgreNextPoseApplier( void );

    ~COgreNextPoseApplier();

    /** Binds; false (and unbound) when no bone of the definition matches. Allocates */
    bool Bind( const ANIMATION::TSkeletonDefinitionPtr& definition, Ogre::SkeletonInstance* skeleton );

    /** Hands the bound bones back to Ogre-Next (not manual bones) and, with 'resetBones', to the binding pose */
    void Unbind( bool resetBones = true );

    bool IsBound( void ) const;

    const ANIMATION::TSkeletonDefinitionPtr& GetDefinition( void ) const;

    Ogre::SkeletonInstance* GetSkeletonInstance( void ) const;

    /** The number of bones of the definition that drive an Ogre-Next bone */
    UInt32 GetBoundBoneCount( void ) const;

    /** The Ogre-Next bone a bone of the definition drives, NULL when it drives none */
    Ogre::Bone* GetOgreBone( UInt32 definitionBone ) const;

    /**
     *  Holds the bones of the list (indices of the definition, as ANIMATION::CSkeletonDefinition::GetLodRemovedBones gives them) and releases the
     *  others: held bones are not written by Apply() and a bone that becomes held goes back to the binding pose. Allocates nothing.
     *  @return the number of bones held
     */
    UInt32 SetHeldBones( const ANIMATION::CSkeletonDefinition::TUInt32Vector& bones );

    UInt32 GetHeldBoneCount( void ) const;

    /** Writes the pose; false, writing nothing, when unbound or the pose has another bone count than the definition */
    bool Apply( const ANIMATION::CPose& pose ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    COgreNextPoseApplier( const COgreNextPoseApplier& src );                /**< not implemented */
    COgreNextPoseApplier& operator=( const COgreNextPoseApplier& src );     /**< not implemented */

    void SetToBindingPose( UInt32 definitionBone );

    private:

    typedef GUCEF::vector< Ogre::Bone* > TBoneVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    ANIMATION::TSkeletonDefinitionPtr m_definition;
    Ogre::SkeletonInstance* m_skeleton;
    TBoneVector m_bones;            /**< per bone of the definition */
    TUInt32Vector m_bindingBones;   /**< per bone of the definition: the index in the bone list of the Ogre-Next skeleton definition */
    GUCEF::vector< UInt8 > m_held;  /**< per bone of the definition: 1 for a bone that Apply() leaves alone */
    GUCEF::vector< UInt8 > m_nextHeld;
    UInt32 m_heldCount;
    UInt32 m_boundCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEAPPLIER_H ? */
