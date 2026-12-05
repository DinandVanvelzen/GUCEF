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

#ifndef GUCEF_ANIMATION_CSKELETONSIGNATURE_H
#define GUCEF_ANIMATION_CSKELETONSIGNATURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_ANIMATION_ETYPES_H
#include "gucefANIMATION_ETypes.h"
#define GUCEF_ANIMATION_ETYPES_H
#endif /* GUCEF_ANIMATION_ETYPES_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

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
class CRigMappingProposal;

/*-------------------------------------------------------------------------*/

/**
 *  What a skeleton is made of, in a form that two skeletons can be compared by:
 *
 *  - the bone count and the chain count (unbranched runs, as CSkeletonTopologyAnalyzer finds them);
 *  - a canonical topology string: the tree written with the children of every bone ordered by subtree size (largest
 *    first) and then by their own topology string, so that the string does not depend on names or on the order in
 *    which the bones were authored. A bone is written as "(" + its children + ")"; several roots follow each other;
 *  - the canonical order: the bones in the pre-order of that tree, where children with the same size and shape are
 *    further ordered by side (left, center, right; from the bind geometry when the skeleton has any, else from the
 *    name) and by normalised name (CBoneNameNormalizer);
 *  - per bone in canonical order: the normalised name, a comparison term (the role of the bone when a mapping
 *    proposal is given, else its normalised name; empty for generic names such as "Bone_012"), its side, the ratio of
 *    its segment length (joint to parent joint) to the length of the longest root-to-leaf chain, and its offset from
 *    the parent joint relative to that length;
 *  - the reference pose direction of every chain, in the canonical order of the first bone of the chain.
 *
 *  The length ratios do not depend on the scale of the skeleton. Not for the hot path: Compute() allocates.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CSkeletonSignature
{
    public:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Int32 > TInt32Vector;
    typedef GUCEF::vector< MATH::TFloat32Vector3D > TVector3DVector;

    struct GUCEF_ANIMATION_PUBLIC_CPP SBone
    {
        UInt32 bone;                        /**< the index in the skeleton definition */
        Int32 parent;                       /**< the canonical index of the parent, -1 for a root */
        UInt32 subtreeSize;                 /**< the bone and all bones below it */
        UInt32 depth;                       /**< the number of ancestors */
        CORE::CString name;                 /**< the normalised name: lower case, namespace and tool prefix removed */
        CORE::CString term;                 /**< "<profile>/<role>", else the side and the words of the name, empty for a generic name */
        TRoleSide side;
        Float32 lengthRatio;                /**< segment length over the length of the longest chain, 0 for a root */
        MATH::TFloat32Vector3D offset;      /**< joint minus parent joint over that length, zero for a root */

        SBone( void );
    };
    typedef GUCEF::vector< SBone > TBoneVector;

    CSkeletonSignature( void );

    void Clear( void );

    /**
     *  @param roles    a mapping proposal of the skeleton whose roles become the comparison terms, may be NULL
     *  @return false, with an empty signature, for a skeleton without bones
     */
    bool Compute( const CSkeletonDefinition& skeleton, const CRigMappingProposal* roles = GUCEF_NULL );

    bool IsEmpty( void ) const;

    UInt32 GetBoneCount( void ) const;

    UInt32 GetChainCount( void ) const;

    const CORE::CString& GetTopology( void ) const;

    /** 'canonicalIndex' must be below GetBoneCount() */
    const SBone& GetBone( UInt32 canonicalIndex ) const;

    const TBoneVector& GetBones( void ) const;

    /** The canonical index of a bone of the skeleton, -1 when out of range */
    Int32 GetCanonicalIndex( UInt32 boneIndex ) const;

    /** Per canonical index its children, in canonical order */
    const TUInt32Vector& GetChildren( UInt32 canonicalIndex ) const;

    /** The canonical indices of the roots, in canonical order */
    const TUInt32Vector& GetRoots( void ) const;

    /** The unit direction of every chain at bind, zero for a chain without extent */
    const TVector3DVector& GetChainDirections( void ) const;

    /** The length of the longest root-to-leaf chain, in the units of the skeleton */
    Float32 GetLongestChainLength( void ) const;

    const CORE::CString& GetSkeletonId( void ) const;

    UInt64 GetSkeletonHash( void ) const;

    /** Whether the bones carry the same normalised names in canonical order */
    bool HasSameNames( const CSkeletonSignature& other ) const;

    private:

    typedef GUCEF::vector< TUInt32Vector > TUInt32VectorVector;

    CORE::CString m_topology;
    TBoneVector m_bones;
    TInt32Vector m_canonicalOfBone;
    TUInt32VectorVector m_children;
    TUInt32Vector m_roots;
    TVector3DVector m_chainDirections;
    UInt32 m_chainCount;
    Float32 m_longestChain;
    CORE::CString m_skeletonId;
    UInt64 m_skeletonHash;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CSKELETONSIGNATURE_H ? */
