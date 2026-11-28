/*
 *  vfspluginGUPPACK: GUCEF VFS plugin for the guppack asset package format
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "vfspluginGUPPACK_CGupPackFileVolumeOpener.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackFileVolumeOpener::CGupPackFileVolumeOpener( const CORE::CString& indexFilePath )
    : IGupPackVolumeOpener()
    , m_basePath( CORE::StripFileExtention( indexFilePath ) )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackFileVolumeOpener::~CGupPackFileVolumeOpener()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CGupPackFileVolumeOpener::GetVolumePath( UInt32 volumeIndex ) const
{GUCEF_TRACE;

    CORE::CString number = CORE::ToString( volumeIndex );
    while ( number.Length() < 3 )
        number = "0" + number;
    return m_basePath + "." + number + ".gupvol";
}

/*-------------------------------------------------------------------------*/

CORE::IOAccessPtr
CGupPackFileVolumeOpener::OpenVolume( UInt32 volumeIndex )
{GUCEF_TRACE;

    const CORE::CString path = GetVolumePath( volumeIndex );

    // a volume is a file of its own, a link is not followed: find the directory entry of the volume and look at what it is
    const CORE::CString leaf = CORE::ExtractFilename( path );
    bool found = false;
    bool acceptable = false;
    CORE::CFileSystemIterator iterator;
    if ( iterator.FindFirst( CORE::StripFilename( path ) ) )
    {
        do
        {
            if ( iterator.GetResourceName() == leaf )
            {
                found = true;
                acceptable = iterator.IsAFile() && !iterator.IsSymlink() && !iterator.IsADirectory();
                break;
            }
        }
        while ( iterator.FindNext() );
        iterator.FindClose();
    }
    if ( !found )
        return CORE::IOAccessPtr();
    if ( !acceptable )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupPackFileVolumeOpener: The volume " << volumeIndex << " is not a plain file" );
        return CORE::IOAccessPtr();
    }

    CORE::IOAccessPtr access( GUCEF_NEW CORE::CFileAccess( path, "rb" ) );
    if ( !access->Opened() )
        return CORE::IOAccessPtr();
    return access;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
