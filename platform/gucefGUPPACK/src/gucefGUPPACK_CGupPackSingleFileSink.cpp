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

#ifndef GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#include "gucefGUPPACK_CGupPackNativeFileAccess.h"
#define GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H
#endif /* GUCEF_GUPPACK_CGUPPACKNATIVEFILEACCESS_H ? */

#include "gucefGUPPACK_CGupPackSingleFileSink.h"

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

CGupPackSingleFileSink::CGupPackSingleFileSink( const CORE::CString& path, const TGupPackFileAccessPtr& fileAccess )
    : IGupPackVolumeSink()
    , m_path( path )
    , m_fileAccess( fileAccess.IsNULL() ? CGupPackNativeFileAccess::Make() : fileAccess )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackSingleFileSink::~CGupPackSingleFileSink()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::IOAccessPtr
CGupPackSingleFileSink::CreateVolume( UInt32 volumeIndex )
{GUCEF_TRACE;

    if ( volumeIndex != 0 )
        return CORE::IOAccessPtr();
    return m_fileAccess->Create( m_path );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackSingleFileSink::GetPath( void ) const
{GUCEF_TRACE;

    return m_path;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
