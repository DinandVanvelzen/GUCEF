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

#ifndef GUCEF_ANIMATION_CBONEMASKBUILDER_H
#define GUCEF_ANIMATION_CBONEMASKBUILDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_CBONEMASKDEFINITION_H
#include "gucefANIMATION_CBoneMaskDefinition.h"
#define GUCEF_ANIMATION_CBONEMASKDEFINITION_H
#endif /* GUCEF_ANIMATION_CBONEMASKDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRIGMAPPING_H
#include "gucefANIMATION_CRigMapping.h"
#define GUCEF_ANIMATION_CRIGMAPPING_H
#endif /* GUCEF_ANIMATION_CRIGMAPPING_H ? */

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

class CBoneMask;
class CSkeletonDefinition;
class CRigProfileRegistry;

/*-------------------------------------------------------------------------*/

/**
 *  Binds mask definitions to a skeleton: bone entries by name, role entries through a rig mapping. A subtree entry of a
 *  role that is not mapped (an optional role such as a shoulder) applies to the nearest mapped roles below it when the
 *  profiles are given. With a falloff, the weight of a chain role that is taken without its subtree fades in over the
 *  bones of the chain. Building allocates; it is not for the hot path.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CBoneMaskBuilder
{
    public:

    typedef CORE::CString::StringVector TStringVector;

    struct SReport
    {
        TStringVector unresolved;       /**< the roles and bones of entries that named nothing on the skeleton */
        UInt32 resolvedEntries;

        SReport( void ) : unresolved(), resolvedEntries( 0 ) {}
    };

    CBoneMaskBuilder( void );

    /**
     *  Sizes 'mask' for the skeleton, with weight 0, and applies the entries. False, when the definition is invalid or
     *  has entries of which none resolves.
     */
    bool Build( const CBoneMaskDefinition& definition           ,
                const CSkeletonDefinition& skeleton             ,
                CBoneMask& mask                                 ,
                const CRigMapping* mapping = GUCEF_NULL         ,
                const CRigProfileRegistry* profiles = GUCEF_NULL,
                SReport* report = GUCEF_NULL                    ) const;

    /** The mask of this name of every profile the mapping binds, applied to one CBoneMask. False when none resolves */
    bool BuildProfileMask( const CORE::CString& maskName         ,
                           const CSkeletonDefinition& skeleton   ,
                           const CRigMapping& mapping            ,
                           const CRigProfileRegistry& profiles   ,
                           CBoneMask& mask                       ,
                           SReport* report = GUCEF_NULL          ) const;

    private:

    void Apply( const CBoneMaskDefinition& definition , const CSkeletonDefinition& skeleton ,
                const CRigMapping* mapping            , const CRigProfileRegistry* profiles ,
                CBoneMask& mask                       , SReport& report                     ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CBONEMASKBUILDER_H ? */
