/*
 *  gucefVFS: GUCEF module implementing a Virtual File System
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "gucefVFS_CVfsSubArchiveUse.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CVfsSubArchiveUse::CVfsSubArchiveUse( void )
    : m_holds( 0 )
    , m_lastReleaseMs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVfsSubArchiveUse::~CVfsSubArchiveUse()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt64
CVfsSubArchiveUse::NowMs( void )
{GUCEF_TRACE;

    return MT::PrecisionTickCount() * 1000 / MT::PrecisionTimerResolution();
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveUse::Hold( void )
{GUCEF_TRACE;

    m_holds.FetchAdd( 1 );
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchiveUse::Release( void )
{GUCEF_TRACE;

    // the time first: a reader that sees no holds sees the time the idle time starts at
    m_lastReleaseMs.Store( NowMs() );
    m_holds.FetchSub( 1 );
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchiveUse::IsHeld( void ) const
{GUCEF_TRACE;

    return 0 != m_holds.Load();
}

/*-------------------------------------------------------------------------*/

UInt64
CVfsSubArchiveUse::GetLastReleaseMs( void ) const
{GUCEF_TRACE;

    return m_lastReleaseMs.Load();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VFS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
