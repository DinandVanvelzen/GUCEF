/*
 *  animpluginOGRE: GUCEF plugin joining gucefANIMATION and Ogre 1.x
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREPOSEAPPLIER_H
#define GUCEF_ANIMPLUGIN_OGRE_COGREPOSEAPPLIER_H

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

#ifndef GUCEF_ANIMPLUGIN_OGRE_MACROS_H
#include "animpluginOGRE_macros.h"
#define GUCEF_ANIMPLUGIN_OGRE_MACROS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_MACROS_H ? */

#include "OgrePrerequisites.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Writes poses of a skeleton definition into the bones of an Ogre skeleton, normally the SkeletonInstance of an
 *  entity.
 *
 *  Bind() matches every bone of the definition with an Ogre bone by name, by handle (the index in the definition)
 *  when the name is not found, and accepts the match only when the Ogre parent is the bone bound to the parent in the
 *  definition: a skeleton from another source with another hierarchy is not driven wrongly. Every bound bone is made
 *  manually controlled, so Ogre leaves it out of AnimationState updates and marks the skeleton dirty when it moves;
 *  an entity then updates its skinning without any enabled AnimationState. The table is built once.
 *
 *  Apply() sets the local position, orientation and scale of every bound bone from the pose: Ogre bone transforms are
 *  relative to the parent, as the locals of gucefANIMATION. It allocates nothing and runs on the thread that owns
 *  Ogre; entities that share a skeleton instance need one applier for the instance.
 *
 *  Held bones (SetHeldBones) are left out of Apply(): the bones that a level of detail does not evaluate stay in the
 *  initial state of the Ogre skeleton, which is the bind pose, from the moment they are held.
 *
 *  The applier does not own the Ogre skeleton: Unbind() before the skeleton is destroyed hands the bones back to Ogre;
 *  destroying a bound applier forgets the bones without touching them.
 */
class GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP COgrePoseApplier
{
    public:

    COgrePoseApplier( void );

    ~COgrePoseApplier();

    /** Binds; false (and unbound) when no bone of the definition matches. Allocates */
    bool Bind( const ANIMATION::TSkeletonDefinitionPtr& definition, Ogre::Skeleton* skeleton );

    /** Hands the bound bones back to Ogre (not manually controlled) and, with 'resetBones', to their initial state */
    void Unbind( bool resetBones = true );

    bool IsBound( void ) const;

    const ANIMATION::TSkeletonDefinitionPtr& GetDefinition( void ) const;

    Ogre::Skeleton* GetSkeleton( void ) const;

    /** The number of bones of the definition that drive an Ogre bone */
    UInt32 GetBoundBoneCount( void ) const;

    /** The Ogre bone a bone of the definition drives, NULL when it drives none */
    Ogre::Bone* GetOgreBone( UInt32 definitionBone ) const;

    /**
     *  Holds the bones of the list (indices of the definition, as ANIMATION::CSkeletonDefinition::GetLodRemovedBones gives them) and releases the
     *  others: held bones are not written by Apply() and a bone that becomes held goes back to its initial state. Allocates nothing.
     *  @return the number of bones held
     */
    UInt32 SetHeldBones( const ANIMATION::CSkeletonDefinition::TUInt32Vector& bones );

    UInt32 GetHeldBoneCount( void ) const;

    /** Writes the pose; false, writing nothing, when unbound or the pose has another bone count than the definition */
    bool Apply( const ANIMATION::CPose& pose ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    COgrePoseApplier( const COgrePoseApplier& src );                /**< not implemented */
    COgrePoseApplier& operator=( const COgrePoseApplier& src );     /**< not implemented */

    private:

    typedef GUCEF::vector< Ogre::Bone* > TBoneVector;

    ANIMATION::TSkeletonDefinitionPtr m_definition;
    Ogre::Skeleton* m_skeleton;
    TBoneVector m_bones;            /**< per bone of the definition */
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

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREPOSEAPPLIER_H ? */
