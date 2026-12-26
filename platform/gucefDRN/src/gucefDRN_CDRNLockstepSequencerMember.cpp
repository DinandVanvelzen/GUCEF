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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefDRN_CDRNLockstepSequencerMember.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNLockstepSequencerMember::CDRNLockstepSequencerMember( void )
    : m_info()
    , m_hasToken( false )
    , m_inputStream( GUCEF_NULL )
    , m_connected( false )
    , m_joining( false )
    , m_shut( false )
    , m_hasJoinedAgain( false )
    , m_needsState( false )
    , m_lastJoinTime( 0 )
    , m_joinTurn( 0 )
    , m_joinHash( 0 )
    , m_progress( 0 )
    , m_nextInputTurn( 0 )
    , m_inputs()
    , m_nextHashRound( 0 )
    , m_firstHashRound( 0 )
    , m_hashes()
    , m_hasResumed( false )
    , m_votesAgainst( 0 )
    , m_votesCast( 0 )
{GUCEF_TRACE;

    memset( m_token, 0, sizeof( m_token ) );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepSequencerMember::SetToken( const UInt8* token )
{GUCEF_TRACE;

    UInt8 hash[ CORE::CSha256::DigestSize ];
    CORE::CSha256::Hash( token, sizeof( m_token ), hash );
    memcpy( m_token, token, sizeof( m_token ) );
    m_info.SetTokenHash( hash );
    m_hasToken = true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
