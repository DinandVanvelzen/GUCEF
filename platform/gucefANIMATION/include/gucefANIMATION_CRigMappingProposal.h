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

#ifndef GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H
#define GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

/**
 *  What the auto mapper proposes for a skeleton: a mapping, and for every mapped role how sure the mapper is and why.
 *  It is a starting point to be reviewed; the mapper never stores it.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigMappingProposal
{
    public:

    typedef CORE::CString::StringVector TStringVector;

    struct GUCEF_ANIMATION_PUBLIC_CPP SRole
    {
        CORE::CString profileId;
        CORE::CString role;
        TStringVector bones;        /**< one, for a chain role the bones in order */
        Float32 confidence;         /**< in [0, 1] */
        UInt32 reasons;             /**< a bit (1 << TMappingConfidenceReason) per reason */

        SRole( void ) : profileId(), role(), bones(), confidence( 0.0f ), reasons( 0 ) {}

        bool HasReason( TMappingConfidenceReason reason ) const;
    };
    typedef GUCEF::vector< SRole > TRoleVector;

    CRigMapping mapping;
    TRoleVector roles;                  /**< in the order of the bindings and the roles of their profiles */
    TStringVector aliasTableIds;        /**< per binding the dominant naming family, empty when none */
    TStringVector unassignedBones;      /**< without a role and not ignored */
    TStringVector ignoredBones;         /**< bones the naming family says take no role */
    TStringVector warnings;
    Float32 fit;                        /**< how well the bindings explain the skeleton, at most 1 */

    CRigMappingProposal( void );

    void Clear( void );

    /** NULL when the role has no bone; 'profileId' may be empty for any binding */
    const SRole* FindRole( const CORE::CString& profileId, const CORE::CString& role ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGMAPPINGPROPOSAL_H ? */
