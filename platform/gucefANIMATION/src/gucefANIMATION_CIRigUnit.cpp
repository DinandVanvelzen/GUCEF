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

#include "gucefANIMATION_CIRigUnit.h"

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

CIRigUnit::CIRigUnit( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIRigUnit::~CIRigUnit()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CIRigUnit::Reset( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIRigUnit::IsStateful( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIRigUnit::IsLoopIterator( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

UInt32
CIRigUnit::GetLoopCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return 0;
}

/*-------------------------------------------------------------------------*/

void
CIRigUnit::SetLoopIteration( UInt32 /* index */, UInt32 /* count */ ) GUCEF_ANIMATION_REALTIME_CONTEXT
{

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
