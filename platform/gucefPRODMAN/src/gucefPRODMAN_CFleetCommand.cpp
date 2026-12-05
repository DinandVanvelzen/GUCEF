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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPRODMAN_CFleetCommand.h"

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

CFleetCommand::CFleetCommand( void )
    : type( FLEETCOMMAND_PREPARE )
    , machineId()
    , orderId()
    , product()
    , channel()
    , sequence( 0 )
    , manifestSha256()
    , deadlineUtcMs( 0 )
    , kind( FLEETORDERKIND_UPDATE )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetCommand::CFleetCommand( TFleetCommandType commandType               ,
                              const CORE::CString& commandMachineId       ,
                              const CORE::CString& commandOrderId         ,
                              const CORE::CString& commandProduct         ,
                              const CORE::CString& commandChannel         ,
                              UInt64 commandSequence                      ,
                              const CORE::CString& commandManifestSha256  ,
                              UInt64 commandDeadlineUtcMs                 ,
                              TFleetOrderKind commandKind                 )
    : type( commandType )
    , machineId( commandMachineId )
    , orderId( commandOrderId )
    , product( commandProduct )
    , channel( commandChannel )
    , sequence( commandSequence )
    , manifestSha256( commandManifestSha256 )
    , deadlineUtcMs( commandDeadlineUtcMs )
    , kind( commandKind )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetCommand::CFleetCommand( const CFleetCommand& src )
    : type( src.type )
    , machineId( src.machineId )
    , orderId( src.orderId )
    , product( src.product )
    , channel( src.channel )
    , sequence( src.sequence )
    , manifestSha256( src.manifestSha256 )
    , deadlineUtcMs( src.deadlineUtcMs )
    , kind( src.kind )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetCommand::~CFleetCommand()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetCommand&
CFleetCommand::operator=( const CFleetCommand& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        type = src.type;
        machineId = src.machineId;
        orderId = src.orderId;
        product = src.product;
        channel = src.channel;
        sequence = src.sequence;
        manifestSha256 = src.manifestSha256;
        deadlineUtcMs = src.deadlineUtcMs;
        kind = src.kind;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CFleetCommand::operator==( const CFleetCommand& other ) const
{GUCEF_TRACE;

    return type == other.type                       &&
           machineId == other.machineId             &&
           orderId == other.orderId                 &&
           product == other.product                 &&
           channel == other.channel                 &&
           sequence == other.sequence               &&
           manifestSha256 == other.manifestSha256   &&
           deadlineUtcMs == other.deadlineUtcMs     &&
           kind == other.kind;
}

/*-------------------------------------------------------------------------*/

bool
CFleetCommand::operator!=( const CFleetCommand& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFleetCommand::ToString( void ) const
{GUCEF_TRACE;

    CORE::CString text = FleetCommandTypeToString( type );
    text += ' ';
    text += machineId;
    text += ' ';
    text += orderId;
    text += ' ';
    text += product;
    text += '/';
    text += channel;
    text += '#';
    text += CORE::UInt64ToString( sequence );
    if ( FLEETORDERKIND_UPDATE != kind )
        text += " (" + FleetOrderKindToString( kind ) + ")";
    return text;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
