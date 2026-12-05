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

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITIONBUILDER_H
#define GUCEF_ANIMATION_CSKELETONDEFINITIONBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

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

/**
 *  Builds a CSkeletonDefinition from bones given in any order. The parent of a bone is the index of another bone in
 *  the order they were added, -1 for a root.
 *
 *  Build() reorders the bones parent-first and returns the permutation. Input that already is parent-first keeps its
 *  order; otherwise the order is that of a depth-first walk from the roots, with roots and siblings in input order.
 *
 *  An inverse bind matrix that was not supplied is computed from the bind pose. A supplied one is kept; when it differs
 *  from the computed one beyond the tolerance (a file whose nodes are not at bind) that is reported.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CSkeletonDefinitionBuilder
{
    public:

    typedef CSkeletonDefinition::TUInt32Vector TUInt32Vector;
    typedef GUCEF::vector< Int32 > TInt32Vector;
    typedef GUCEF::vector< CORE::CString > TStringVector;
    typedef GUCEF::vector< MATH::TFloat32Transform3D > TTransformVector;

    /** What a Build() did */
    struct SBuildReport
    {
        bool reordered;                         /**< the order of the definition differs from the input order */
        TUInt32Vector newToOld;                 /**< input index of every bone of the definition */
        TUInt32Vector inverseBindMismatches;    /**< bones (definition indices) whose supplied inverse bind differs from the bind pose */
        CORE::CString error;                    /**< why Build() failed, empty when it did not */

        SBuildReport( void ) : reordered( false ), newToOld(), inverseBindMismatches(), error() {}

        void Clear( void ) { reordered = false; newToOld.clear(); inverseBindMismatches.clear(); error = CORE::CString::Empty; }
    };

    CSkeletonDefinitionBuilder( void );

    /** Removes the bones and the id; the tolerance stays */
    void Clear( void );

    void SetId( const CORE::CString& id );

    const CORE::CString& GetId( void ) const;

    /** Largest accepted difference per element between a supplied inverse bind matrix and the computed one, default 1e-4 */
    void SetInverseBindTolerance( Float32 tolerance );

    /** Adds a bone and returns its input index */
    UInt32 AddBone( const CORE::CString& name, Int32 parent, const MATH::TFloat32Transform3D& bindLocal );

    /** Replaces the bones by those of the three arrays of equal size. False, changing nothing, when the sizes differ */
    bool SetBones( const TStringVector& names, const TInt32Vector& parents, const TTransformVector& bindLocals );

    /** The inverse bind matrix of the source for the bone with this input index. False when there is no such bone */
    bool SetInverseBind( UInt32 inputIndex, const MATH::TFloat32Matrix4D& inverseBind );

    bool SetRoleHint( UInt32 inputIndex, const CORE::CString& roleHint );

    UInt32 GetBoneCount( void ) const;

    /**
     *  Makes the definition. Fails, leaving 'out' and 'oldToNew' unchanged, on an empty or duplicate name, a parent
     *  index out of range, a cycle of parents, or a bind transform that is not finite or has a rotation of zero length.
     *  Rotations that are not of unit length are normalised.
     *
     *  @param out the definition
     *  @param oldToNew the index in the definition of every input bone, to remap vertex joint indices with
     *  @param report optional details
     */
    bool Build( CSkeletonDefinition& out, TUInt32Vector& oldToNew, SBuildReport* report = GUCEF_NULL ) const;

    bool Build( CSkeletonDefinition& out ) const;

    private:

    struct SInputBone
    {
        CSkeletonDefinition::SBone bone;
        bool hasInverseBind;

        SInputBone( void ) : bone(), hasInverseBind( false ) {}
    };
    typedef GUCEF::vector< SInputBone > TInputBoneVector;

    /** The input indices in the order of the definition. False when the parents are invalid */
    bool DetermineOrder( TUInt32Vector& newToOld, CORE::CString& error ) const;

    bool Fail( const CORE::CString& error, SBuildReport* report ) const;

    private:

    TInputBoneVector m_bones;
    CORE::CString m_id;
    Float32 m_inverseBindTolerance;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CSKELETONDEFINITIONBUILDER_H ? */
