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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORAGESCANSCHEDULETASKCONSUMER_H
#include "gucefASSETSTORE_CAssetStorageScanScheduleTaskConsumer.h"
#define GUCEF_ASSETSTORE_CASSETSTORAGESCANSCHEDULETASKCONSUMER_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORAGESCANSCHEDULETASKCONSUMER_H ? */

#include "gucefASSETSTORE_CAssetStorageScanScheduleTaskData.h"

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

CAssetStorageScanScheduleTaskData::CAssetStorageScanScheduleTaskData( void )
    : CORE::CIDataNodeSerializableTaskData()
    , serviceKey()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetStorageScanScheduleTaskData::CAssetStorageScanScheduleTaskData( const CAssetStorageScanScheduleTaskData& src )
    : CORE::CIDataNodeSerializableTaskData( src )
    , serviceKey( src.serviceKey )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetStorageScanScheduleTaskData::~CAssetStorageScanScheduleTaskData()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetStorageScanScheduleTaskData::ToPayload( CORE::CDataNode& payload ) const
{GUCEF_TRACE;

    payload.Clear();
    payload.SetName( "payload" );
    payload.SetNodeType( GUCEF_DATATYPE_OBJECT );
    CORE::CDataNodeSerializableSettings settings;
    Serialize( payload, settings );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetStorageScanScheduleTaskData::GetTaskTypeName( void ) const
{GUCEF_TRACE;

    return CAssetStorageScanScheduleTaskConsumer::TaskType;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetStorageScanScheduleTaskData::GetThreadPoolName( void ) const
{GUCEF_TRACE;

    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScanScheduleTaskData::GetOnlyUseExistingThreadPool( void ) const
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScanScheduleTaskData::GetTaskCanBeQueued( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetStorageScanScheduleTaskData::GetTaskId( void ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScanScheduleTaskData::Serialize( CORE::CDataNode& domRootNode                        ,
                                              const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    bool success = domRootNode.SetAttribute( "serviceKey", serviceKey );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScanScheduleTaskData::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                                const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    serviceKey = domRootNode.GetAttributeValueOrChildValueByName( "serviceKey" ).AsString( CORE::CString::Empty, true );
    return !serviceKey.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetStorageScanScheduleTaskData::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetStorageScanScheduleTaskData( *this );
}

/*-------------------------------------------------------------------------*/

const char*
CAssetStorageScanScheduleTaskData::GetCloneableTypeName( void ) const
{GUCEF_TRACE;

    return CloneableTypeName();
}

/*-------------------------------------------------------------------------*/

const char*
CAssetStorageScanScheduleTaskData::CloneableTypeName( void )
{GUCEF_TRACE;

    return "GUCEF::ASSETSTORE::CAssetStorageScanScheduleTaskData";
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetStorageScanScheduleTaskData::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetStorageScanScheduleTaskData";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
