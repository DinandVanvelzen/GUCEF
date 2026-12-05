/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#include "gucefGUPPACK_CGupPackJobData.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackJobData::CGupPackJobData( const TGupPackJobPtr& job, const CORE::CFutureResultSource& source )
    : CORE::CICloneable()
    , job( job )
    , source( source )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackJobData::CGupPackJobData( const CGupPackJobData& src )
    : CORE::CICloneable( src )
    , job( src.job )
    , source( src.source )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackJobData::~CGupPackJobData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CGupPackJobData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CGupPackJobData( *this );
}

/*-------------------------------------------------------------------------*/

const char*
CGupPackJobData::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

const char*
CGupPackJobData::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::GUPPACK::CGupPackJobData";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
