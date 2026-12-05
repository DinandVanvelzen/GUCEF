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


#include "gucefASSETSTORE_CIAssetStorageScanObserver.h"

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

/*-------------------------------------------------------------------------*/

CIAssetStorageScanObserver::CIAssetStorageScanObserver( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIAssetStorageScanObserver::~CIAssetStorageScanObserver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CIAssetStorageScanObserver::IsCancelRequested( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CIAssetStorageScanObserver::OnScanProgress( UInt32 done, UInt32 total, const CORE::CString& packFolder )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIAssetStorageScanObserver::EPackHold
CIAssetStorageScanObserver::TryHoldPack( const CORE::CString& packId )
{GUCEF_TRACE;

    return PACK_HELD;
}

/*-------------------------------------------------------------------------*/

void
CIAssetStorageScanObserver::ReleasePack( const CORE::CString& packId )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CIAssetStorageScanObserver::OnPackChanged( const CORE::CString& packId, bool added )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
