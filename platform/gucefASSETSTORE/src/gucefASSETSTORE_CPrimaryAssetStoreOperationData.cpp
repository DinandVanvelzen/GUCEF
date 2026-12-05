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

#include "gucefASSETSTORE_CPrimaryAssetStoreOperationData.h"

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

CPrimaryAssetStoreOperationData::CPrimaryAssetStoreOperationData( void )
    : CORE::CICloneable()
    , store( GUCEF_NULL )
    , operation( OPERATION_INGEST )
    , request()
    , ingestId()
    , query()
    , locationId()
    , packId()
    , dryRun( false )
    , indexOptions()
    , buildMissing( false )
    , machineCaller( false )
    , source()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPrimaryAssetStoreOperationData::~CPrimaryAssetStoreOperationData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CPrimaryAssetStoreOperationData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CPrimaryAssetStoreOperationData( *this );
}

/*-------------------------------------------------------------------------*/

const char*
CPrimaryAssetStoreOperationData::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

const char*
CPrimaryAssetStoreOperationData::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::ASSETSTORE::CPrimaryAssetStoreOperationData";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
