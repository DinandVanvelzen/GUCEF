/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CTDRNTYPEDGRIDSTORE_H
#include "gucefDRN_CTDRNTypedGridStore.h"
#define GUCEF_DRN_CTDRNTYPEDGRIDSTORE_H
#endif /* GUCEF_DRN_CTDRNTYPEDGRIDSTORE_H ? */

#include "gucefDRN_CDRNGridStoreSelector.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIDRNGridStorePtr
CDRNGridStoreSelector::Create( const CDRNGridPlan& plan, bool /* encodeOnce */ )
{GUCEF_TRACE;

    switch ( plan.m_valueType )
    {
        case CORE::DATATABLE_TYPE_BOOL: return CIDRNGridStorePtr( GUCEF_NEW CTDRNTypedGridStore< bool >( plan ) );
        case CORE::DATATABLE_TYPE_INT8: return CIDRNGridStorePtr( GUCEF_NEW CTDRNTypedGridStore< Int8 >( plan ) );
        case CORE::DATATABLE_TYPE_UINT8: return CIDRNGridStorePtr( GUCEF_NEW CTDRNTypedGridStore< UInt8 >( plan ) );
        case CORE::DATATABLE_TYPE_INT16: return CIDRNGridStorePtr( GUCEF_NEW CTDRNTypedGridStore< Int16 >( plan ) );
        case CORE::DATATABLE_TYPE_UINT16: return CIDRNGridStorePtr( GUCEF_NEW CTDRNTypedGridStore< UInt16 >( plan ) );
        case CORE::DATATABLE_TYPE_DATE:
        case CORE::DATATABLE_TYPE_INT32: return CIDRNGridStorePtr( GUCEF_NEW CTDRNTypedGridStore< Int32 >( plan ) );
        case CORE::DATATABLE_TYPE_UINT32: return CIDRNGridStorePtr( GUCEF_NEW CTDRNTypedGridStore< UInt32 >( plan ) );
        case CORE::DATATABLE_TYPE_TIMESTAMP:
        case CORE::DATATABLE_TYPE_INT64: return CIDRNGridStorePtr( GUCEF_NEW CTDRNTypedGridStore< Int64 >( plan ) );
        case CORE::DATATABLE_TYPE_UINT64: return CIDRNGridStorePtr( GUCEF_NEW CTDRNTypedGridStore< UInt64 >( plan ) );
        case CORE::DATATABLE_TYPE_FLOAT32: return CIDRNGridStorePtr( GUCEF_NEW CTDRNTypedGridStore< Float32 >( plan ) );
        case CORE::DATATABLE_TYPE_FLOAT64: return CIDRNGridStorePtr( GUCEF_NEW CTDRNTypedGridStore< Float64 >( plan ) );
        default: return CIDRNGridStorePtr( GUCEF_NEW CDRNVariantGridStore( plan ) );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
