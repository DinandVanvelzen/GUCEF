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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CRESOURCEMETADATA_H
#include "gucefCORE_CResourceMetaData.h"
#define GUCEF_CORE_CRESOURCEMETADATA_H
#endif /* GUCEF_CORE_CRESOURCEMETADATA_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#include "gucefPATCHER_CHealthProbeFile.h"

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

CHealthProbeFile::CHealthProbeFile( const CORE::CString& vfsPath, UInt64 notAfterUtcMs )
    : IUpdateHealthProbe()
    , m_vfsPath( vfsPath )
    , m_notAfterUtcMs( notAfterUtcMs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CHealthProbeFile::~CHealthProbeFile()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

IUpdateHealthProbe::THealth
CHealthProbeFile::Check( UInt64 nowMs, CORE::CString& detail )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.FileExists( m_vfsPath ) )
    {
        detail = "the health file \"" + m_vfsPath + "\" is not there";
        return HEALTH_PENDING;
    }
    CORE::CResourceMetaData metaData;
    if ( !vfs.GetFileMetaData( m_vfsPath, metaData ) || !metaData.hasModifiedDateTime )
    {
        detail = "the time of the health file \"" + m_vfsPath + "\" is not known";
        return HEALTH_PENDING;
    }
    const UInt64 modifiedUtcMs = metaData.modifiedDateTime.ToUnixEpochBasedTicksInMillisecs();
    if ( modifiedUtcMs <= m_notAfterUtcMs )
    {
        detail = "the health file \"" + m_vfsPath + "\" is of before the update";
        return HEALTH_PENDING;
    }
    detail = "the health file \"" + m_vfsPath + "\" is written after the update";
    return HEALTH_HEALTHY;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CHealthProbeFile::GetPath( void ) const
{GUCEF_TRACE;

    return m_vfsPath;
}

/*-------------------------------------------------------------------------*/

UInt64
CHealthProbeFile::GetNotAfterUtcMs( void ) const
{GUCEF_TRACE;

    return m_notAfterUtcMs;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
