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

#ifndef GUCEF_DRN_CDRNLOCKSTEPLOG_H
#define GUCEF_DRN_CDRNLOCKSTEPLOG_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CIDRNLOCKSTEPCLIENT_H
#include "gucefDRN_CIDRNLockstepClient.h"
#define GUCEF_DRN_CIDRNLOCKSTEPCLIENT_H
#endif /* GUCEF_DRN_CIDRNLOCKSTEPCLIENT_H ? */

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
 *  The log of a lockstep run: the run info, for a member that joined again the state it began with, then every turn
 *  it executed with the state hashes. Enough to simulate the run again.
 *
 *  File: "GLSLOG01", the body, the SHA-256 of both. A file or buffer from elsewhere is checked completely when it is
 *  loaded, so that a log that loads can be replayed; the commands in it are for the client to check, as in a run.
 */
class GUCEF_DRN_EXPORT_CPP CDRNLockstepLog
{
    public:

    CDRNLockstepLog( void );
    CDRNLockstepLog( const CDRNLockstepLog& src );
    ~CDRNLockstepLog();
    CDRNLockstepLog& operator=( const CDRNLockstepLog& src );

    void Clear( void );

    /** Starts the log of a run, at most maxBytes of turns and hashes (0 = as many as fit a buffer) */
    void Begin( const CDRNLockstepRunInfo& runInfo, UInt32 maxBytes );

    /** The log begins with a state before the given turn, not with the first turn of the run. Turns that are in it go. */
    void SetStartState( UInt32 turn, const CORE::CDynamicBuffer& state );

    /** Adds a turn, the one after the last. False once the log is full. */
    bool AddTurn( const CDRNLockstepTurn& turn );

    /** Adds the hash of the state after the turn added last */
    bool AddHash( UInt64 hash );

    void SetDiagnostics( const CORE::CDynamicBuffer& diagnostics );

    const CDRNLockstepRunInfo& GetRunInfo( void ) const;

    bool HasStartState( void ) const;

    /** The first turn of the log */
    UInt32 GetFirstTurn( void ) const;

    UInt32 GetTurnCount( void ) const;

    UInt32 GetHashCount( void ) const;

    /** False when the log was full before the run ended */
    bool IsComplete( void ) const;

    const CORE::CDynamicBuffer& GetDiagnostics( void ) const;

    /** Reads a turn by its place in the log, for tools. hasHash tells whether there is a hash after it. */
    bool GetTurn( UInt32 index, CDRNLockstepTurn& turn, bool& hasHash, UInt64& hash ) const;

    void SaveToBuffer( CORE::CDynamicBuffer& buffer ) const;

    bool LoadFromBuffer( const void* data, UInt32 size );

    bool SaveToFile( const CORE::CString& filePath ) const;

    bool LoadFromFile( const CORE::CString& filePath );

    /**
     *  Simulates the run again with the client and compares the hashes.
     *  @param differs          set when a hash differs
     *  @param differentTurn    the first turn with another hash; the replay stops there
     *  @return false when the client could not begin the run or take the start state
     */
    bool Replay( CIDRNLockstepClient& client, bool& differs, UInt32& differentTurn ) const;

    private:

    enum ERecord
    {
        RECORD_TURN = 1 ,
        RECORD_HASH = 2
    };

    enum { MarkInterval = 64 };

    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    bool AddRecord( UInt8 record, const CORE::CDynamicBuffer& body, UInt32 size );
    bool ReadRecord( CDRNWireReader& reader, CDRNLockstepTurn& turn, bool& hasHash, UInt64& hash ) const;

    CDRNLockstepRunInfo m_runInfo;
    bool m_hasStartState;
    UInt32 m_firstTurn;
    CORE::CDynamicBuffer m_startState;
    CORE::CDynamicBuffer m_records;
    TUInt32Vector m_marks;              /**< where every MarkInterval-th turn is in m_records */
    CORE::CDynamicBuffer m_diagnostics;
    CORE::CDynamicBuffer m_scratch;
    UInt32 m_maxBytes;
    UInt32 m_turnCount;
    UInt32 m_hashCount;
    bool m_complete;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEPLOG_H ? */
