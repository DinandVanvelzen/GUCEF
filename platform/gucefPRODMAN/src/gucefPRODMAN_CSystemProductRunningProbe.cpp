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

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#include "gucefPRODMAN_CSystemProductRunningProbe.h"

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

CSystemProductRunningProbe::CSystemProductRunningProbe( VFS::CVFS& vfs )
    : CIProductRunningProbe()
    , m_vfs( &vfs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSystemProductRunningProbe::~CSystemProductRunningProbe()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSystemProductRunningProbe::IsRunning( const CProductDefinition& product, const CInstalledProduct& install )
{GUCEF_TRACE;

    CORE::CString nativeRoot;
    if ( !m_vfs->GetNativePath( install.GetInstallRoot(), nativeRoot, false ) )
        nativeRoot = install.GetNativePath();
    if ( nativeRoot.IsNULLOrEmpty() )
        return false;
    CORE::TProcessIdVector pids;
    if ( !CORE::FindProcessesByImagePath( nativeRoot, CORE::PROCESSIMAGEMATCH_UNDER_DIRECTORY, pids ) )
        return false;
    const CORE::TProcessId self = CORE::GetOwnProcessId();
    for ( size_t i=0; i<pids.size(); ++i )
        if ( pids[ i ] != self )
            return true;
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
