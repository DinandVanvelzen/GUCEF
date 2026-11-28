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

#ifndef GUCEF_PRODMAN_CSYSTEMPRODUCTRUNNINGPROBE_H
#define GUCEF_PRODMAN_CSYSTEMPRODUCTRUNNINGPROBE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CIPRODUCTRUNNINGPROBE_H
#include "gucefPRODMAN_CIProductRunningProbe.h"
#define GUCEF_PRODMAN_CIPRODUCTRUNNINGPROBE_H
#endif /* GUCEF_PRODMAN_CIPRODUCTRUNNINGPROBE_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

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
 *  The running probe of the product layer: a product runs when a process of the system has its image below the install root of the
 *  product (CORE::FindProcessesByImagePath(), the process helper of gucefCORE), not counting the process of the caller. The install
 *  root is the native path of the VFS install root (the directory the install is mounted from) or, without a mount, the native path
 *  the record keeps.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CSystemProductRunningProbe : public CIProductRunningProbe
{
    public:

    explicit CSystemProductRunningProbe( VFS::CVFS& vfs );

    virtual ~CSystemProductRunningProbe();

    virtual bool IsRunning( const CProductDefinition& product, const CInstalledProduct& install ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    VFS::CVFS* m_vfs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CSYSTEMPRODUCTRUNNINGPROBE_H ? */
