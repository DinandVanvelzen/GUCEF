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

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#define GUCEF_ANIMATION_CRIGMAPPING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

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
class CRigProfileRegistry;

/*-------------------------------------------------------------------------*/

/**
 *  Which bones of one skeleton play which roles. Every binding maps roles of one rig profile; several bindings on
 *  disjoint bones form a composite mapping (a humanoid upper body with a serpent tail). A bone has at most one role.
 *  The mapping also holds the corrections that bring the bind pose into the reference pose of the profiles.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigMapping : public CORE::CIDataNodeSerializable
{
    public:

    typedef CORE::CString::StringVector TStringVector;
    typedef CORE::CString::StringMap TRoleToBoneMap;
    typedef GUCEF::map< CORE::CString, TStringVector > TChainMap;
    typedef GUCEF::map< CORE::CString, MATH::TFloat32Quaternion > TCorrectionMap;

    struct SBinding
    {
        CORE::CString profileId;
        TRoleToBoneMap roles;       /**< bone and derived roles: role id to bone name */
        TChainMap chains;           /**< chain roles: role id to the bones in order from the start of the chain */
        bool partial;               /**< the binding may lack required roles */
        CORE::CString attach;       /**< the role of an earlier binding that this one hangs on, may be empty */

        SBinding( void ) : profileId(), roles(), chains(), partial( false ), attach() {}
    };
    typedef GUCEF::vector< SBinding > TBindingVector;

    /** The value of the format member of the DataNode form (.rigmap.json) */
    static const char* const FormatName;

    static const UInt32 FormatVersion = 1;

    CORE::CString skeletonPath;             /**< the skeleton the mapping is made for */
    UInt64 skeletonHash;                    /**< CSkeletonDefinition::GetContentHash() of it, 0 when unknown */
    TBindingVector bindings;
    TCorrectionMap referenceCorrections;    /**< bone name to the local rotation that corrects the bind pose: reference local rotation = bind local rotation * correction */
    TUnmappedBoneMode unmappedBones;
    CORE::CString rootMotionBone;           /**< may be empty */
    bool footIkFixup;
    Float32 rootScaleHorizontal;            /**< retargeting: multiplies the height ratio for the planar root translation and root motion, default 1 */
    Float32 rootScaleVertical;              /**< retargeting: multiplies the height ratio for the vertical root translation and root motion, default 1 */
    bool limits;                            /**< retargeting: clamp role rotations to the limits of the roles, default false */

    CRigMapping( void );

    CRigMapping( const CRigMapping& src );

    virtual ~CRigMapping() GUCEF_VIRTUAL_OVERRIDE;

    CRigMapping& operator=( const CRigMapping& src );

    void Clear( void );

    /** Takes the id and content hash of the skeleton */
    void SetSkeleton( const CSkeletonDefinition& skeleton );

    /** Whether the stored content hash is the one of the skeleton */
    bool IsForSkeleton( const CSkeletonDefinition& skeleton ) const;

    /** The binding of the profile, made at the end when there is none. The reference is valid until bindings change */
    SBinding& GetOrAddBinding( const CORE::CString& profileId );

    /** NULL when there is none */
    const SBinding* FindBinding( const CORE::CString& profileId ) const;

    /**
     *  The bones of a role in the first binding that maps it: one for a bone role, the chain for a chain role.
     *
     *  @param profileId    only bindings of this profile, any when empty
     */
    bool GetBonesOfRole( const CORE::CString& profileId, const CORE::CString& role, TStringVector& bones ) const;

    /** 'chainIndex' receives the place in a chain, -1 for a bone role */
    bool FindRoleOfBone( const CORE::CString& bone, CORE::CString& profileId, CORE::CString& role, Int32& chainIndex ) const;

    /** Checks what needs no profile and no skeleton: profile ids, no empty names, no bone with two roles, unit corrections */
    bool Validate( TStringVector* problems = GUCEF_NULL ) const;

    /**
     *  As Validate() and: the profiles are registered, the roles are theirs and of the right kind, the bones exist in
     *  the skeleton, chains run down the hierarchy with a joint count in range, required roles are mapped unless the
     *  binding is partial, and attach roles exist. The content hash is not compared, see IsForSkeleton().
     */
    bool ValidateAgainst( const CRigProfileRegistry& profiles, const CSkeletonDefinition& skeleton, TStringVector* problems = GUCEF_NULL ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Invalid data fails and leaves this mapping unchanged */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    void CollectProblems( TStringVector& found ) const;

    static bool Report( const CORE::CString& skeleton, const TStringVector& found, TStringVector* problems );
};

/*-------------------------------------------------------------------------*/

/** A shared, immutable rig mapping */
typedef CORE::CTSharedPtr< const CRigMapping, MT::CMutex > TRigMappingPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */
