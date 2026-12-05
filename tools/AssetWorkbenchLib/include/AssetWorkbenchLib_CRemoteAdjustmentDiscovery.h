/*
 *  AssetWorkbenchLib: the adjustment documents of a model of a remote store, fetched with the model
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

#ifndef ASSETWORKBENCHLIB_CREMOTEADJUSTMENTDISCOVERY_H
#define ASSETWORKBENCHLIB_CREMOTEADJUSTMENTDISCOVERY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CIREMOTEFILEDISCOVERY_H
#include "gucefASSETSTORE_CIRemoteFileDiscovery.h"
#define GUCEF_ASSETSTORE_CIREMOTEFILEDISCOVERY_H
#endif /* GUCEF_ASSETSTORE_CIREMOTEFILEDISCOVERY_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The adjustment documents that the published revisions of an asset of a pack put beside it in the intermediate area: its rig
 *  edit document, its rig mapping, its conversion override, its material parameters and its authored clips. The views and the
 *  tools read them on the thread of the interface, which never waits for the service, so they are brought into the cache with
 *  the asset. It runs on the thread of the transfer.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CRemoteAdjustmentDiscovery : public ASSETSTORE::CIRemoteFileDiscovery
{
    public:

    /** 'clientPath' is the VFS path of the original of the asset as the views know it */
    explicit CRemoteAdjustmentDiscovery( const CORE::CString& clientPath );

    virtual ~CRemoteAdjustmentDiscovery() GUCEF_VIRTUAL_OVERRIDE;

    virtual void Discover( ASSETSTORE::CIRemoteFileSource& system, CORE::CString::StringVector& servicePaths ) GUCEF_VIRTUAL_OVERRIDE;

    /** How many documents the last Discover() found */
    UInt32 GetFoundCount( void ) const;

    private:

    CRemoteAdjustmentDiscovery( const CRemoteAdjustmentDiscovery& src );
    CRemoteAdjustmentDiscovery& operator=( const CRemoteAdjustmentDiscovery& src );

    private:

    CORE::CString m_clientPath;
    UInt32 m_found;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CREMOTEADJUSTMENTDISCOVERY_H ? */
