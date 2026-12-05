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

#include "gucefVFS_CVfsSubArchiveIOAccess.h"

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

CVfsSubArchiveIOAccess::CVfsSubArchiveIOAccess( const CORE::IOAccessPtr& access          ,
                                                const TBasicVfsResourcePtr& resource     ,
                                                const TArchiveRef& archive               ,
                                                const CVfsSubArchiveUsePtr& use          )
    : CORE::CProgressReportingIOAccess( *CORE::IOAccessPtr( access ).GetPointerAlways() )
    , m_pin()
    , m_archive( archive )
    , m_resource( resource )
    , m_access( access )
{GUCEF_TRACE;

    m_pin.Hold( use );
}

/*-------------------------------------------------------------------------*/

CVfsSubArchiveIOAccess::~CVfsSubArchiveIOAccess()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CVfsSubArchiveIOAccess::Clone( void ) const
{GUCEF_TRACE;

    CORE::IOAccessPtr access( m_access );
    CORE::CICloneable* copy = access->Clone();
    if ( GUCEF_NULL == copy )
        return GUCEF_NULL;
    return GUCEF_NEW CVfsSubArchiveIOAccess( CORE::IOAccessPtr( static_cast< CORE::CIOAccess* >( copy ) ), m_resource, m_archive, m_pin.GetUse() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VFS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
