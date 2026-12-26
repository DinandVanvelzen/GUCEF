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

#include "gucefDRN_CDRNLockstepSentInput.h"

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

CDRNLockstepSentInput::CDRNLockstepSentInput( void )
    : m_inputTurns()
    , m_inputs()
    , m_hashRounds()
    , m_hashes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepSentInput::Reset( const CDRNLockstepSettings& settings )
{GUCEF_TRACE;

    const size_t inputCount = settings.GetMaxInputDelayTurns() + 1;
    const size_t hashCount = 0 == settings.GetHashIntervalTurns() ? 0 : settings.GetMaxInputDelayTurns() / settings.GetHashIntervalTurns() + 3;
    m_inputTurns.clear();
    m_inputTurns.resize( inputCount, GUCEF_UINT32MAX );
    m_inputs.resize( inputCount );
    m_hashRounds.clear();
    m_hashRounds.resize( hashCount, GUCEF_UINT32MAX );
    m_hashes.resize( hashCount, 0 );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepSentInput::AddInput( UInt32 turn, const UInt8* commands, UInt32 size )
{GUCEF_TRACE;

    if ( m_inputs.empty() )
        return;
    const size_t place = turn % m_inputs.size();
    m_inputs[ place ].SetDataSize( 0 );
    m_inputTurns[ place ] = size == m_inputs[ place ].CopyFrom( 0, size, commands ) ? turn : GUCEF_UINT32MAX;
}

/*-------------------------------------------------------------------------*/

const CORE::CDynamicBuffer*
CDRNLockstepSentInput::GetInput( UInt32 turn ) const
{GUCEF_TRACE;

    if ( m_inputs.empty() || GUCEF_UINT32MAX == turn || m_inputTurns[ turn % m_inputs.size() ] != turn )
        return GUCEF_NULL;
    return &m_inputs[ turn % m_inputs.size() ];
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSentInput::IsInTurn( const CDRNLockstepTurn& turn, UInt32 memberId ) const
{GUCEF_TRACE;

    const CORE::CDynamicBuffer* sent = GetInput( turn.GetTurn() );
    if ( GUCEF_NULL == sent )
        return true;
    CDRNWireReader reader( *sent );
    UInt32 left = 0;
    reader.ReadVarUInt32( left );
    for ( UInt32 i=0; i<turn.GetCommandCount(); ++i )
    {
        if ( turn.GetCommandMember( i ) != memberId )
            continue;
        const UInt8* data = GUCEF_NULL;
        UInt32 size = 0;
        if ( 0 == left || !reader.ReadSizedBytes( data, size ) || size != turn.GetCommandSize( i ) || 0 != memcmp( data, turn.GetCommandData( i ), size ) )
            return false;
        --left;
    }
    return 0 == left;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepSentInput::AddHash( UInt32 round, UInt64 hash )
{GUCEF_TRACE;

    if ( m_hashes.empty() )
        return;
    m_hashRounds[ round % m_hashes.size() ] = round;
    m_hashes[ round % m_hashes.size() ] = hash;
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepSentInput::GetHash( UInt32 round, UInt64& hash ) const
{GUCEF_TRACE;

    if ( m_hashes.empty() || GUCEF_UINT32MAX == round || m_hashRounds[ round % m_hashes.size() ] != round )
        return false;
    hash = m_hashes[ round % m_hashes.size() ];
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
