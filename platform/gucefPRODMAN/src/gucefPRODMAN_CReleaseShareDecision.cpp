/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#include "gucefPRODMAN_CReleaseShareDecision.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReleaseShareDecision::CReleaseShareDecision( void )
    : DRNUTILS::CIRemoteShareDecision()
    , m_reads( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CReleaseShareDecision::~CReleaseShareDecision()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CReleaseShareDecision::MayRead( const DRNUTILS::CDeviceRecord& device, const CORE::CString& share, const CORE::CString& name, CORE::CString& refusal )
{GUCEF_TRACE;

    ++m_reads;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
CReleaseShareDecision::GetReadCount( void ) const
{GUCEF_TRACE;

    return m_reads.Load();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
