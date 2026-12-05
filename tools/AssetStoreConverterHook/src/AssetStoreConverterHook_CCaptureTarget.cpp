/*
 *  AssetStoreConverterHook: what one target of a capture is made of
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetStoreConverterHook_CCaptureTarget.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCaptureTarget::CCaptureTarget( void )
    : converterPackId()
    , storePackId()
    , storeAssetId()
    , stage()
    , profile()
    , mainRelative()
    , files()
    , owners()
    , m_lease( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCaptureTarget::~CCaptureTarget()
{GUCEF_TRACE;

    GUCEF_DELETE m_lease;
    m_lease = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::CAssetSubArchiveLease&
CCaptureTarget::GetLease( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_lease )
        m_lease = GUCEF_NEW ASSETSTORE::CAssetSubArchiveLease( "capture:" + CORE::ToString( (UInt64) (size_t) this ) );
    return *m_lease;
}

/*-------------------------------------------------------------------------*/

UInt64
CCaptureTarget::GetByteCount( void ) const
{GUCEF_TRACE;

    UInt64 bytes = 0;
    for ( size_t i=0; i<files.size(); ++i )
        bytes += files[ i ].bytes;
    return bytes;
}

/*-------------------------------------------------------------------------*/

bool
CCaptureTarget::HasFile( const CORE::CString& relative ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<files.size(); ++i )
        if ( files[ i ].relative == relative )
            return true;
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
