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

#include "gucefVFS_CVfsSubArchivePin.h"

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

CVfsSubArchivePin::CVfsSubArchivePin( void )
    : m_use()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CVfsSubArchivePin::~CVfsSubArchivePin()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchivePin::Hold( const CVfsSubArchiveUsePtr& use )
{GUCEF_TRACE;

    CVfsSubArchiveUsePtr next( use );
    if ( !next.IsNULL() )
        next->Hold();
    Release();
    m_use = next;
}

/*-------------------------------------------------------------------------*/

void
CVfsSubArchivePin::Release( void )
{GUCEF_TRACE;

    if ( !m_use.IsNULL() )
    {
        m_use->Release();
        m_use.Unlink();
    }
}

/*-------------------------------------------------------------------------*/

bool
CVfsSubArchivePin::IsHolding( void ) const
{GUCEF_TRACE;

    return !m_use.IsNULL();
}

/*-------------------------------------------------------------------------*/

const CVfsSubArchiveUsePtr&
CVfsSubArchivePin::GetUse( void ) const
{GUCEF_TRACE;

    return m_use;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VFS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
