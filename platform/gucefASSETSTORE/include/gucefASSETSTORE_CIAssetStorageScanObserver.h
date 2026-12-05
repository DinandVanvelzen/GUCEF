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

#ifndef GUCEF_ASSETSTORE_CIASSETSTORAGESCANOBSERVER_H
#define GUCEF_ASSETSTORE_CIASSETSTORAGESCANOBSERVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a storage scan (CAssetStorageScan) tells while it runs and asks of the one that runs it. The scan works on one
 *  pack at a time; before it touches a pack of the catalogue it asks to hold it, so it does not work on a pack that
 *  another job works on. The defaults hold every pack and say nothing.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CIAssetStorageScanObserver
{
    public:

    enum EPackHold
    {
        PACK_HELD = 0       ,   /**< the pack is the scan's until ReleasePack() */
        PACK_BUSY_RUNNING   ,   /**< a job of the pack runs: the scan waits for it */
        PACK_BUSY_QUEUED        /**< a job of the pack waits for its turn: the scan leaves the pack for the next run */
    };

    CIAssetStorageScanObserver( void );
    virtual ~CIAssetStorageScanObserver();

    virtual bool IsCancelRequested( void ) const;

    virtual void OnScanProgress( UInt32 done, UInt32 total, const CORE::CString& packFolder );

    virtual EPackHold TryHoldPack( const CORE::CString& packId );

    virtual void ReleasePack( const CORE::CString& packId );

    /** The rows of a pack changed; 'added' for a pack the catalogue did not have */
    virtual void OnPackChanged( const CORE::CString& packId, bool added );

    private:

    CIAssetStorageScanObserver( const CIAssetStorageScanObserver& src );              /**< not implemented */
    CIAssetStorageScanObserver& operator=( const CIAssetStorageScanObserver& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CIASSETSTORAGESCANOBSERVER_H ? */
