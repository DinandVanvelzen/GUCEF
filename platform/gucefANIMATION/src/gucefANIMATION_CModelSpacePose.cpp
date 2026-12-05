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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefANIMATION_CModelSpacePose.h"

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

CModelSpacePose::CModelSpacePose( void )
    : CPose()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CModelSpacePose::CModelSpacePose( UInt32 boneCount )
    : CPose( boneCount )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CModelSpacePose::CModelSpacePose( const CModelSpacePose& src )
    : CPose( src )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CModelSpacePose::~CModelSpacePose()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CModelSpacePose&
CModelSpacePose::operator=( const CModelSpacePose& src )
{GUCEF_TRACE;

    CPose::operator=( src );
    return *this;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
