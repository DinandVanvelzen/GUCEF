/*
 *  AssetWorkbenchLib: the task data factory of the session jobs of a workbench tool set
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

#include "AssetWorkbenchLib_CWorkbenchSessionJobTaskDataFactory.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchSessionJobTaskDataFactory::CWorkbenchSessionJobTaskDataFactory( const CORE::CString& taskTypeName )
    : TBaseFactory()
    , m_taskTypeName( taskTypeName )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchSessionJobTaskDataFactory::~CWorkbenchSessionJobTaskDataFactory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchSessionJobTaskDataFactory::TProductPtr
CWorkbenchSessionJobTaskDataFactory::Create( void )
{GUCEF_TRACE;

    CWorkbenchSessionJobTaskData* data = GUCEF_NEW CWorkbenchSessionJobTaskData( m_taskTypeName );
    CORE::CIDataNodeSerializableTaskData* base = static_cast< CORE::CIDataNodeSerializableTaskData* >( data );
    return TProductPtr( base, this, data );
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CWorkbenchSessionJobTaskDataFactory::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CWorkbenchSessionJobTaskDataFactory( m_taskTypeName );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
