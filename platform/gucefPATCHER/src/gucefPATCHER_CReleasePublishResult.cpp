/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#include "gucefPATCHER_CReleasePublishResult.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CReleasePublishResult::CReleasePublishResult( void )
    : success( false )
    , cancelled( false )
    , errors()
    , warnings()
    , skipped()
    , linkedFiles( 0 )
    , linkedDirectories( 0 )
    , packsWithDeltas( 0 )
    , packDeltasMade( 0 )
    , packDeltaBytes( 0 )
    , sequence( 0 )
    , previousSequence( 0 )
    , manifestName()
    , manifestPath()
    , manifestSha256()
    , pointerPath()
    , manifestBytes()
    , pointerBytes()
    , manifest()
    , counters()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CReleasePublishResult::Clear( void )
{GUCEF_TRACE;

    *this = CReleasePublishResult();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CReleasePublishResult::GetFirstError( void ) const
{GUCEF_TRACE;

    return errors.empty() ? CORE::CString::Empty : errors.front();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
