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

#ifndef GUCEF_DRN_CDRNLOCKSTEPPROTOCOL_H
#define GUCEF_DRN_CDRNLOCKSTEPPROTOCOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_DRN_CDRNWIREREADER_H
#include "gucefDRN_CDRNWireReader.h"
#define GUCEF_DRN_CDRNWIREREADER_H
#endif /* GUCEF_DRN_CDRNWIREREADER_H ? */

#ifndef GUCEF_DRN_CDRNWIREWRITER_H
#include "gucefDRN_CDRNWireWriter.h"
#define GUCEF_DRN_CDRNWIREWRITER_H
#endif /* GUCEF_DRN_CDRNWIREWRITER_H ? */

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Why a lockstep run ended for this member */
enum EDRNLockstepEndReason
{
    DRN_LOCKSTEP_END_NONE               = 0 ,
    DRN_LOCKSTEP_END_LEFT               = 1 ,   /**< this member left */
    DRN_LOCKSTEP_END_BY_HOST            = 2 ,   /**< the host ended the run */
    DRN_LOCKSTEP_END_HOST_LOST          = 3 ,   /**< the session closed */
    DRN_LOCKSTEP_END_REFUSED            = 4 ,   /**< the host did not take this member, or did not answer */
    DRN_LOCKSTEP_END_DROPPED            = 5 ,   /**< the run goes on without this member */
    DRN_LOCKSTEP_END_DESYNC             = 6 ,   /**< the states differ */
    DRN_LOCKSTEP_END_PROTOCOL_ERROR     = 7 ,   /**< the host sent what it may not send */
    DRN_LOCKSTEP_END_STATE_FAILED       = 8 ,   /**< joining again: the state did not arrive or does not load */
    DRN_LOCKSTEP_END_STREAM_BLOCKED     = 9 ,   /**< host: a subscriber keeps the turn stream from going on */
    DRN_LOCKSTEP_END_CLIENT_FAILED      = 10 ,  /**< the application could not begin the run */
    DRN_LOCKSTEP_END_CUT_OFF            = 11 ,  /**< host: no other member was heard from any more, see CDRNLockstepSettings::ContinuesAlone() */
    DRN_LOCKSTEP_END_BY_VOTE            = 12    /**< the members of the session decided it (DRN_LEAVE_BY_VOTE) */
};
typedef enum EDRNLockstepEndReason TDRNLockstepEndReason;

/** Why a member is no part of the run any more */
enum EDRNLockstepDropReason
{
    DRN_LOCKSTEP_DROP_NONE              = 0 ,
    DRN_LOCKSTEP_DROP_LEFT              = 1 ,   /**< the member left */
    DRN_LOCKSTEP_DROP_VOTED             = 2 ,   /**< the others voted to go on without it */
    DRN_LOCKSTEP_DROP_TIMEOUT           = 3 ,   /**< it was waited for too long */
    DRN_LOCKSTEP_DROP_PROTOCOL_ERROR    = 4 ,   /**< it sent what it may not send */
    DRN_LOCKSTEP_DROP_BY_HOST           = 5 ,   /**< the application of the host dropped it */
    DRN_LOCKSTEP_DROP_ALONE             = 6     /**< of two members the other one goes on alone (CDRNDroppedMemberInfo::REASON_ALONE) */
};
typedef enum EDRNLockstepDropReason TDRNLockstepDropReason;

/** Codes of a REFUSED message */
enum EDRNLockstepRefusal
{
    DRN_LOCKSTEP_REFUSED_VERSION        = 1 ,   /**< another version of the lockstep protocol */
    DRN_LOCKSTEP_REFUSED_CONTENT        = 2 ,   /**< another content id */
    DRN_LOCKSTEP_REFUSED_FULL           = 3 ,
    DRN_LOCKSTEP_REFUSED_STARTED        = 4 ,   /**< the run has started and the member was not part of it */
    DRN_LOCKSTEP_REFUSED_SHUT           = 5 ,   /**< the member broke the protocol earlier in this run */
    DRN_LOCKSTEP_REFUSED_TOO_SOON       = 6 ,   /**< it joined again a moment ago */
    DRN_LOCKSTEP_REFUSED_STATE          = 7 ,   /**< the host cannot give the state */
    DRN_LOCKSTEP_REFUSED_ENDED          = 8
};
typedef enum EDRNLockstepRefusal TDRNLockstepRefusal;

/*-------------------------------------------------------------------------*/

/**
 *  Names, stream entries and hard limits of the lockstep protocol, for CDRNLockstep and its helpers; its messages are
 *  those of TDRNLockstepOpcode.
 *  The hard limits bound the settings of a run, so that a host cannot have a member allocate at will.
 */
class GUCEF_DRN_EXPORT_CPP CDRNLockstepProtocol
{
    public:

    enum
    {
        Version                 = 1 ,
        ElectionVersion         = 2 ,       /**< in a session that elects its leader: START and the state say what a new host needs */
        HostMemberId            = 1 ,       /**< the member that starts the run */
        TokenSize               = 16 ,

        MaxMembers              = 32 ,
        MaxNameLength           = 64 ,
        MaxContentIdLength      = 256 ,
        MaxUserIdLength         = 256 ,
        MaxTicksPerTurn         = 1000 ,
        MaxTickIntervalUs       = 10000000 ,
        MaxInputDelayTurns      = 1000 ,
        MaxHashIntervalTurns    = 1000000 ,
        MaxDropAfterMs          = 86400000 ,
        MaxCommandsPerTurn      = 4096 ,
        MaxInputBytes           = 256 * 1024 ,
        MaxRunDataBytes         = 1024 * 1024 ,
        MaxStateBytes           = 1024 * 1024 * 1024 ,
        MaxLogBytes             = 1024 * 1024 * 1024 ,
        MaxDiagnosticsBytes     = 1024 * 1024 ,
        MaxCatchUpTurns         = 1000000 ,
        MaxMessageBytes         = 1024 ,
        MaxMessagesPerSecond    = 20 ,
        MaxVotesPerStall        = 64
    };

    /** Messages between the members while no host leads the run, after those of TDRNLockstepOpcode */
    enum EMessage
    {
        MESSAGE_WANT_TURNS  = 4 ,   /**< new host to a member that is further: { varint firstTurn } */
        MESSAGE_TURNS       = 5     /**< its answer: { varint count, count times bytes turn } */
    };

    /** Entries of the stream of a member */
    enum EInputEntry
    {
        INPUT_COMMANDS  = 1 ,
        INPUT_HASH      = 2 ,
        INPUT_LOADED    = 3 ,
        INPUT_PROGRESS  = 4 ,
        INPUT_VOTE      = 5 ,
        INPUT_LEAVE     = 6 ,
        INPUT_RESUMED   = 7         /**< the first one for a new host: { varint epoch, varint round of the first hash that follows } */
    };

    /** Entries of the stream of the host */
    enum ETurnEntry
    {
        TURN_START      = 1 ,
        TURN_TURN       = 2 ,
        TURN_STALL      = 3 ,
        TURN_DESYNC     = 4 ,
        TURN_END        = 5
    };

    static const CORE::CString TurnStreamName;
    static const CORE::CString InputStreamName;
    static const CORE::CString StateTransferName;
    static const CORE::CString LogTransferName;
    static const CORE::CString NamePrefix;          /**< what all names above start with */

    /** Whether size bytes are count commands within the limits and nothing else */
    static bool AreCommandsValid( const UInt8* data, UInt32 size, UInt32 maxCommands, UInt32 maxCommandBytes, UInt32 maxBytes );

    /** ReadString() that refuses a string longer than maxLength before it is copied */
    static bool ReadBoundedString( CDRNWireReader& reader, CORE::CString& str, UInt32 maxLength );

    static const char* EndReasonToString( TDRNLockstepEndReason reason );

    static const char* DropReasonToString( TDRNLockstepDropReason reason );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEPPROTOCOL_H ? */
