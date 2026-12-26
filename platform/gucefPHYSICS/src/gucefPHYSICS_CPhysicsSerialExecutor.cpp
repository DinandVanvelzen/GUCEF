/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#include "gucefPHYSICS_CPhysicsSerialExecutor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhysicsSerialExecutor::CPhysicsSerialExecutor( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPhysicsSerialExecutor::~CPhysicsSerialExecutor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

TPhysicsResult
CPhysicsSerialExecutor::Run( CBody& body, UInt32 chunkCount )
{GUCEF_TRACE;

    for ( UInt32 i = 0; i < chunkCount; ++i )
    {
        try
        {
            body.ExecuteChunk( i, 0 );
        }
        catch ( ... )
        {
            return PHYSICSRESULT_BACKEND_ERROR;
        }
    }
    return PHYSICSRESULT_SUCCESS;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhysicsSerialExecutor::GetMaxParticipantCount( void ) const
{
    return 1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
