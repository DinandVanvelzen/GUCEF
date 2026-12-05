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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefANIMATION_CRigMappingProposal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CRigMappingProposal::SRole::HasReason( TMappingConfidenceReason reason ) const
{GUCEF_TRACE;

    return 0 != ( reasons & ( static_cast< UInt32 >( 1 ) << reason ) );
}

/*-------------------------------------------------------------------------*/

CRigMappingProposal::CRigMappingProposal( void )
    : mapping()
    , roles()
    , aliasTableIds()
    , unassignedBones()
    , ignoredBones()
    , warnings()
    , fit( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigMappingProposal::Clear( void )
{GUCEF_TRACE;

    mapping.Clear();
    roles.clear();
    aliasTableIds.clear();
    unassignedBones.clear();
    ignoredBones.clear();
    warnings.clear();
    fit = 0.0f;
}

/*-------------------------------------------------------------------------*/

const CRigMappingProposal::SRole*
CRigMappingProposal::FindRole( const CORE::CString& profileId, const CORE::CString& role ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<roles.size(); ++i )
    {
        if ( roles[ i ].role == role && ( profileId.IsNULLOrEmpty() || roles[ i ].profileId == profileId ) )
            return &roles[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
