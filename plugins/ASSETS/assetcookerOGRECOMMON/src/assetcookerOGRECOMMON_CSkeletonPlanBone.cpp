/*
 *  assetcookerOGRECOMMON: a bone of the plan of a skeleton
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

#include "assetcookerOGRECOMMON_CSkeletonPlanBone.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSkeletonPlanBone::CSkeletonPlanBone( void )
    : m_name()
    , m_parent( -1 )
    , m_bindingPose()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSkeletonPlanBone::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonPlanBone::SetName( const CORE::CString& name )
{GUCEF_TRACE;

    m_name = name;
}

/*-------------------------------------------------------------------------*/

Int32
CSkeletonPlanBone::GetParent( void ) const
{GUCEF_TRACE;

    return m_parent;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonPlanBone::SetParent( Int32 parent )
{GUCEF_TRACE;

    m_parent = parent;
}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Transform3D&
CSkeletonPlanBone::GetBindingPose( void ) const
{GUCEF_TRACE;

    return m_bindingPose;
}

/*-------------------------------------------------------------------------*/

void
CSkeletonPlanBone::SetBindingPose( const MATH::TFloat32Transform3D& pose )
{GUCEF_TRACE;

    m_bindingPose = pose;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
