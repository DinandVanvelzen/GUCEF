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

#ifndef GUCEF_PRODMAN_CIREPOSITORYSHARESOURCE_H
#define GUCEF_PRODMAN_CIREPOSITORYSHARESOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PRODUCTMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODUCTMAN_MACROS_H
#endif /* GUCEF_PRODUCTMAN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Where the shares of a remote service that repositories read from stand, for CUpdateServiceMounts: a repository of
 *  the source "hubShare" (CUpdateRepositorySettings) reads a share that something else mounts in the VFS, at
 *  CUpdateRepositorySettings::GetHubShareMountPath() of the share (for a fleet node: CFleetHubShareMounts, over the
 *  session of the link to the hub). The repository is mounted only while its share is online, and taken away when
 *  the share goes offline, so its targets fail over to their other repositories.
 *
 *  Called on the thread that drives CUpdateServiceMounts: an implementation answers at once, without waiting.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CIRepositoryShareSource
{
    public:

    CIRepositoryShareSource( void );

    virtual ~CIRepositoryShareSource();

    /**
     *  Whether the share is mounted and its service reachable now
     *
     *  @param share    the name of the share at the service
     *  @param reason   receives why not (not configured, not paired, the link is down, ...); empty when it is online
     */
    virtual bool IsShareOnline( const CORE::CString& share, CORE::CString& reason ) const = 0;

    private:

    CIRepositoryShareSource( const CIRepositoryShareSource& src );              /**< not implemented */
    CIRepositoryShareSource& operator=( const CIRepositoryShareSource& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CIREPOSITORYSHARESOURCE_H ? */
