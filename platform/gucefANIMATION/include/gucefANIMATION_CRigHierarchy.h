/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CRIGHIERARCHY_H
#define GUCEF_ANIMATION_CRIGHIERARCHY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CSkeletonDefinition;

/**
 *  The transforms of the bones of a skeleton as a rig program sees them: a local transform per bone and, derived from
 *  it, a global (model space) transform per bone that is computed when it is asked for. Setting the local or global
 *  transform of a bone marks the global transforms of everything below it as stale; they are recomputed on demand, so
 *  a program that writes a few bones and reads a few does the work for those only.
 *
 *  Setting a transform has two modes: with 'propagateToChildren' the bones below move along (their local transforms
 *  stay as they are); without it they stay where they are in model space (their local transforms are recomputed).
 *
 *  Items: the bones of the skeleton are the items 0 to GetBoneCount()-1; AddItem() adds items after them (the nulls and
 *  controls of a rig program). An item may have an offset transform between its parent and itself (a control: global =
 *  parent global * offset * local). SetParent() changes the parent of an item; a parent may then come after its child, the
 *  stale marking handles that. Poses (SetFromLocalPose(), ExportPoses(), ...) cover the bones only.
 *
 *  Bind() and AddItem() allocate; every other function is realtime-safe. One thread at a time.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigHierarchy
{
    public:

    typedef MATH::TFloat32Transform3D TTransform;

    CRigHierarchy( void );

    ~CRigHierarchy();

    /** Binds to a skeleton and takes its bind pose. Allocates. */
    bool Bind( const CSkeletonDefinition& skeleton );

    bool IsBound( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetBoneCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The bones and the items added after them */
    UInt32 GetItemCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Adds an item after the bones and the items added before; 'parent' is an item or -1. Its index, or -1 for a parent that does not exist. Allocates */
    Int32 AddItem( Int32 parent, const TTransform& offset, const TTransform& local );

    /** The parent of an item, -1 for a root */
    Int32 GetParent( UInt32 bone ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Gives an item another parent (-1: none); with 'keepGlobal' it stays where it is in model space (its local transform
     *  is recomputed), else its local transform stays. False, nothing changed, for an item or parent that does not exist or
     *  a parent below the item.
     */
    bool SetParent( UInt32 item, Int32 parent, bool keepGlobal ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The offset transform of an item (identity for a bone), local to its parent */
    const TTransform& GetOffset( UInt32 item ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Sets the offset transform of an item; the item and what is below it move along */
    void SetOffset( UInt32 item, const TTransform& offset ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The global transform of the parent space of an item: parent global * offset */
    TTransform GetParentSpace( UInt32 item ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Takes the local transforms of a pose of the bone count of the skeleton; false, nothing changed, for another bone count */
    bool SetFromLocalPose( const CPose& local ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Takes the transforms, parents and offsets of another hierarchy of the same item count */
    bool CopyFrom( const CRigHierarchy& other ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    const TTransform& GetLocal( UInt32 bone ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Computes the global transform when it is stale */
    const TTransform& GetGlobal( UInt32 bone ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    void SetLocal( UInt32 bone, const TTransform& local, bool propagateToChildren ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    void SetGlobal( UInt32 bone, const TTransform& global, bool propagateToChildren ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Writes the local transforms into a pose of the bone count of the skeleton */
    bool ExportLocalPose( CPose& local ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Writes the local and the model space pose, both of the bone count of the skeleton */
    bool ExportPoses( CPose& local, CModelSpacePose& model ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Takes the local transforms of some bones of a pose; what is below them is stale afterwards */
    void ImportLocalTransforms( const CPose& local, const UInt32* bones, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    CRigHierarchy( const CRigHierarchy& src );              /**< not implemented */
    CRigHierarchy& operator=( const CRigHierarchy& src );   /**< not implemented */

    void MarkStale( UInt32 bone ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    void SetLocalInternal( UInt32 bone, const TTransform& local, bool propagateToChildren ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    typedef GUCEF::vector< TTransform > TTransformVector;
    typedef GUCEF::vector< UInt8 > TFlagVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    typedef GUCEF::vector< Int32 > TInt32Vector;

    TInt32Vector m_parents;
    UInt32 m_boneCount;
    UInt32 m_itemCount;
    bool m_isParentFirst;
    TTransformVector m_offset;
    TFlagVector m_hasOffset;
    TTransformVector m_local;
    TTransformVector m_global;
    TTransformVector m_saved;
    TFlagVector m_stale;
    TUInt32Vector m_chain;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGHIERARCHY_H ? */
