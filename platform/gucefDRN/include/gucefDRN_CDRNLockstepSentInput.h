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

#ifndef GUCEF_DRN_CDRNLOCKSTEPSENTINPUT_H
#define GUCEF_DRN_CDRNLOCKSTEPSENTINPUT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLOCKSTEPTURN_H
#include "gucefDRN_CDRNLockstepTurn.h"
#define GUCEF_DRN_CDRNLOCKSTEPTURN_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPTURN_H ? */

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

/**
 *  The last inputs and state hashes a member of a lockstep run sent. It checks that the sealed turns have its commands as
 *  it gave them, and sends to a new host again what the old one did not seal.
 */
class GUCEF_DRN_EXPORT_CPP CDRNLockstepSentInput
{
    public:

    CDRNLockstepSentInput( void );

    /** Forgets everything and keeps as much as a run with these settings needs */
    void Reset( const CDRNLockstepSettings& settings );

    /** Commands as CDRNLockstepProtocol::AreCommandsValid() takes them */
    void AddInput( UInt32 turn, const UInt8* commands, UInt32 size );

    /** NULL when the input of the turn is not kept, or was not sent */
    const CORE::CDynamicBuffer* GetInput( UInt32 turn ) const;

    /** Whether the commands of the member in the turn are the ones sent for it. True when these are not kept */
    bool IsInTurn( const CDRNLockstepTurn& turn, UInt32 memberId ) const;

    /** Round r is the hash after turn ( r + 1 ) * hashIntervalTurns - 1 */
    void AddHash( UInt32 round, UInt64 hash );

    /** False when the hash is not kept */
    bool GetHash( UInt32 round, UInt64& hash ) const;

    private:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< UInt64 > TUInt64Vector;
    typedef GUCEF::vector< CORE::CDynamicBuffer > TBufferVector;

    TUInt32Vector m_inputTurns;         /**< a ring by turn number, GUCEF_UINT32MAX for an empty place */
    TBufferVector m_inputs;
    TUInt32Vector m_hashRounds;         /**< a ring by round, GUCEF_UINT32MAX for an empty place */
    TUInt64Vector m_hashes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEPSENTINPUT_H ? */
