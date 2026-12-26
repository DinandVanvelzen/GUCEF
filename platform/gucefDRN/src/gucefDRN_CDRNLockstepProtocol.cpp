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

#include "gucefDRN_CDRNLockstepProtocol.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CDRNLockstepProtocol::TurnStreamName = "drn.lockstep.turns";
const CORE::CString CDRNLockstepProtocol::InputStreamName = "drn.lockstep.input";
const CORE::CString CDRNLockstepProtocol::StateTransferName = "drn.lockstep.state";
const CORE::CString CDRNLockstepProtocol::LogTransferName = "drn.lockstep.log";
const CORE::CString CDRNLockstepProtocol::NamePrefix = "drn.lockstep.";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CDRNLockstepProtocol::AreCommandsValid( const UInt8* data, UInt32 size, UInt32 maxCommands, UInt32 maxCommandBytes, UInt32 maxBytes )
{GUCEF_TRACE;

    if ( size > maxBytes )
        return false;
    CDRNWireReader reader( data, size );
    UInt32 count = 0;
    if ( !reader.ReadVarUInt32( count ) || count > maxCommands )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        const UInt8* command = GUCEF_NULL;
        UInt32 commandSize = 0;
        if ( !reader.ReadSizedBytes( command, commandSize ) || 0 == commandSize || commandSize > maxCommandBytes )
            return false;
    }
    return 0 == reader.GetRemaining();
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepProtocol::ReadBoundedString( CDRNWireReader& reader, CORE::CString& str, UInt32 maxLength )
{GUCEF_TRACE;

    const UInt8* data = GUCEF_NULL;
    UInt32 size = 0;
    CDRNWireReader ahead( reader );
    return ahead.ReadSizedBytes( data, size ) && size <= maxLength && reader.ReadString( str );
}

/*-------------------------------------------------------------------------*/

const char*
CDRNLockstepProtocol::EndReasonToString( TDRNLockstepEndReason reason )
{GUCEF_TRACE;

    switch ( reason )
    {
        case DRN_LOCKSTEP_END_NONE:             return "none";
        case DRN_LOCKSTEP_END_LEFT:             return "left";
        case DRN_LOCKSTEP_END_BY_HOST:          return "ended by the host";
        case DRN_LOCKSTEP_END_HOST_LOST:        return "host lost";
        case DRN_LOCKSTEP_END_REFUSED:          return "refused";
        case DRN_LOCKSTEP_END_DROPPED:          return "dropped";
        case DRN_LOCKSTEP_END_DESYNC:           return "states differ";
        case DRN_LOCKSTEP_END_PROTOCOL_ERROR:   return "protocol error";
        case DRN_LOCKSTEP_END_STATE_FAILED:     return "no state";
        case DRN_LOCKSTEP_END_STREAM_BLOCKED:   return "turn stream blocked";
        case DRN_LOCKSTEP_END_CLIENT_FAILED:    return "the application could not begin the run";
        case DRN_LOCKSTEP_END_CUT_OFF:          return "cut off from the other members";
        case DRN_LOCKSTEP_END_BY_VOTE:          return "ended by a vote";
    }
    return "unknown";
}

/*-------------------------------------------------------------------------*/

const char*
CDRNLockstepProtocol::DropReasonToString( TDRNLockstepDropReason reason )
{GUCEF_TRACE;

    switch ( reason )
    {
        case DRN_LOCKSTEP_DROP_NONE:            return "none";
        case DRN_LOCKSTEP_DROP_LEFT:            return "left";
        case DRN_LOCKSTEP_DROP_VOTED:           return "voted";
        case DRN_LOCKSTEP_DROP_TIMEOUT:         return "timeout";
        case DRN_LOCKSTEP_DROP_PROTOCOL_ERROR:  return "protocol error";
        case DRN_LOCKSTEP_DROP_BY_HOST:         return "dropped by the host";
        case DRN_LOCKSTEP_DROP_ALONE:           return "the other one goes on alone";
    }
    return "unknown";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
