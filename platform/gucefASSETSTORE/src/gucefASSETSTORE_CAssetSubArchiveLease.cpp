/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
 *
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

#include "gucefASSETSTORE_CAssetSubArchiveLease.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetSubArchiveLease::CAssetSubArchiveLease( const CORE::CString& leaseOwner )
    : m_leaseOwner( leaseOwner )
    , m_lease( leaseOwner )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetSubArchiveLease::~CAssetSubArchiveLease()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

bool
CAssetSubArchiveLease::OpenFor( const CORE::CString& originalFolder, const CORE::CString::StringVector& assetPaths, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    for ( size_t a=0; a<assetPaths.size(); ++a )
    {
        CORE::CString failedFile;
        const VFS::CVfsCallResult result = m_lease.OpenPath( originalFolder, assetPaths[ a ], failedFile );
        // an archive file that is not there is nothing to lease: the work that reads the asset finds it missing and says so by its path
        if ( !result.IsSuccess() && CORE::FILESYSTEMACCESS_NOT_FOUND != result.result )
        {
            problem = "the archive file " + failedFile + " cannot be opened: " + result.ToString();
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AssetSubArchiveLease: " << m_leaseOwner << ": " << problem );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetSubArchiveLease::Close( void )
{GUCEF_TRACE;

    m_lease.Close();
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CAssetSubArchiveLease::GetOpenFiles( void ) const
{GUCEF_TRACE;

    return m_lease.GetOpenFiles();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
