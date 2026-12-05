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

#include "gucefANIMATION_CIAnimationCodec.h"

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

CIAnimationCodec::CIAnimationCodec( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIAnimationCodec::~CIAnimationCodec()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIAnimationCodec::ReadSkeleton( CORE::CIOAccess& in, CSkeletonDefinition& skeleton ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIAnimationCodec::WriteSkeleton( const CSkeletonDefinition& skeleton, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIAnimationCodec::ReadClip( CORE::CIOAccess& in, CAnimationClip& clip ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIAnimationCodec::WriteClip( const CAnimationClip& clip, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return false;
}

bool
CIAnimationCodec::ReadRigProfile( CORE::CIOAccess& in, CRigProfile& profile ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIAnimationCodec::WriteRigProfile( const CRigProfile& profile, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIAnimationCodec::ReadRigMapping( CORE::CIOAccess& in, CRigMapping& mapping ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIAnimationCodec::WriteRigMapping( const CRigMapping& mapping, CORE::CIOAccess& out ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIAnimationCodec::ReadGraph( CORE::CIOAccess& /*in*/, CAnimationGraphDefinition& /*graph*/ ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIAnimationCodec::WriteGraph( const CAnimationGraphDefinition& /*graph*/, CORE::CIOAccess& /*out*/ ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
