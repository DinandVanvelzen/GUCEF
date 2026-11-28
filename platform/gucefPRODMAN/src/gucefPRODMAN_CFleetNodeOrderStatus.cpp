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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefPRODMAN_CFleetNodeOrderStatus.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFleetNodeOrderStatus::CFleetNodeOrderStatus( void )
    : orderId()
    , state( FLEETNODESTATE_PREPARING )
    , detail()
    , bytesDone( 0 )
    , bytesTotal( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetNodeOrderStatus::CFleetNodeOrderStatus( const CORE::CString& statusOrderId ,
                                              TFleetNodeState statusState        ,
                                              const CORE::CString& statusDetail  ,
                                              UInt64 statusBytesDone             ,
                                              UInt64 statusBytesTotal            )
    : orderId( statusOrderId )
    , state( statusState )
    , detail( statusDetail )
    , bytesDone( statusBytesDone )
    , bytesTotal( statusBytesTotal )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetNodeOrderStatus::CFleetNodeOrderStatus( const CFleetNodeOrderStatus& src )
    : orderId( src.orderId )
    , state( src.state )
    , detail( src.detail )
    , bytesDone( src.bytesDone )
    , bytesTotal( src.bytesTotal )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetNodeOrderStatus::~CFleetNodeOrderStatus()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetNodeOrderStatus&
CFleetNodeOrderStatus::operator=( const CFleetNodeOrderStatus& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        orderId = src.orderId;
        state = src.state;
        detail = src.detail;
        bytesDone = src.bytesDone;
        bytesTotal = src.bytesTotal;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeOrderStatus::operator==( const CFleetNodeOrderStatus& other ) const
{GUCEF_TRACE;

    return orderId == other.orderId         &&
           state == other.state             &&
           detail == other.detail           &&
           bytesDone == other.bytesDone     &&
           bytesTotal == other.bytesTotal;
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeOrderStatus::operator!=( const CFleetNodeOrderStatus& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
