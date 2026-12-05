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

#include "gucefVFS_CIVfsRemoteBackend.h"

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

CORE::CString
CIVfsRemoteBackend::GetPlaceDescription( void ) const
{GUCEF_TRACE;

    return "the remote place";
}

/*-------------------------------------------------------------------------*/

void
CIVfsRemoteBackend::GetBackendStatistics( CVfsRemoteStatistics& /* statistics */ ) const
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CIVfsRemoteBackend::InvalidateMetadata( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CIVfsRemoteBackend::InvalidateMetadata( const CORE::CString& /* path */ )
{GUCEF_TRACE;

}

CVfsCallResult
CIVfsRemoteBackend::OpenSubArchive( const CORE::CString& /* path */, const CORE::CString& /* expectedRevision */, CVfsRemoteEntry& entry )
{GUCEF_TRACE;

    entry = CVfsRemoteEntry();
    return CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_SUPPORTED, "the remote place does not open archives as folders" );
}

/*-------------------------------------------------------------------------*/

CVfsCallResult
CIVfsRemoteBackend::CloseSubArchive( const CORE::CString& /* path */, CVfsRemoteEntry& entry )
{GUCEF_TRACE;

    entry = CVfsRemoteEntry();
    return CVfsCallResult( CORE::FILESYSTEMACCESS_NOT_SUPPORTED, "the remote place does not open archives as folders" );
}

/*-------------------------------------------------------------------------*/

void
CIVfsRemoteBackend::CloseSubArchiveNoWait( const CORE::CString& path )
{GUCEF_TRACE;

    CVfsRemoteEntry entry;
    CloseSubArchive( path, entry );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VFS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
