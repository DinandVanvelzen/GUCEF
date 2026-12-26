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

#include "gucefDRN_CDRNLockstepTurn.h"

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

static const UInt32 KeptDataBytes = 64 * 1024;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNLockstepTurn::CDRNLockstepTurn( void )
    : m_turn( 0 )
    , m_newInputDelay( 0 )
    , m_changes()
    , m_commandMembers()
    , m_commandOffsets()
    , m_commandSizes()
    , m_data()
{GUCEF_TRACE;

    m_data.SetGrowthStrategy( CORE::CDynamicBuffer::GROWTHSTRATEGY_GEOMETRIC );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepTurn::Clear( UInt32 turn )
{GUCEF_TRACE;

    m_turn = turn;
    m_newInputDelay = 0;
    m_changes.clear();
    m_commandMembers.clear();
    m_commandOffsets.clear();
    m_commandSizes.clear();
    // a turn that was unusually large does not keep its memory for good
    if ( m_data.GetBufferSize() > KeptDataBytes )
        m_data.Clear();
    m_data.SetDataSize( 0 );
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepTurn::GetCommandBytes( void ) const
{GUCEF_TRACE;

    return m_data.GetDataSize();
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepTurn::GetTurn( void ) const
{GUCEF_TRACE;

    return m_turn;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepTurn::GetCommandCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_commandSizes.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepTurn::GetCommandMember( UInt32 index ) const
{GUCEF_TRACE;

    return m_commandMembers[ index ];
}

/*-------------------------------------------------------------------------*/

const UInt8*
CDRNLockstepTurn::GetCommandData( UInt32 index ) const
{GUCEF_TRACE;

    return static_cast< const UInt8* >( m_data.GetConstBufferPtr() ) + m_commandOffsets[ index ];
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepTurn::GetCommandSize( UInt32 index ) const
{GUCEF_TRACE;

    return m_commandSizes[ index ];
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepTurn::GetRosterChangeCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_changes.size();
}

/*-------------------------------------------------------------------------*/

const CDRNLockstepRosterChange&
CDRNLockstepTurn::GetRosterChange( UInt32 index ) const
{GUCEF_TRACE;

    return m_changes[ index ];
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNLockstepTurn::GetNewInputDelay( void ) const
{GUCEF_TRACE;

    return m_newInputDelay;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepTurn::AddCommand( UInt32 memberId, const void* data, UInt32 size )
{GUCEF_TRACE;

    UInt32 offset = m_data.GetDataSize();
    m_data.CopyFrom( offset, size, data );
    m_commandMembers.push_back( memberId );
    m_commandOffsets.push_back( offset );
    m_commandSizes.push_back( size );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepTurn::AddRosterChange( const CDRNLockstepRosterChange& change )
{GUCEF_TRACE;

    m_changes.push_back( change );
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepTurn::SetNewInputDelay( UInt32 inputDelayTurns )
{GUCEF_TRACE;

    m_newInputDelay = inputDelayTurns;
}

/*-------------------------------------------------------------------------*/

void
CDRNLockstepTurn::Write( CDRNWireWriter& writer ) const
{GUCEF_TRACE;

    writer.WriteVarUInt32( m_turn );
    writer.WriteVarUInt32( m_newInputDelay );
    writer.WriteVarUInt32( (UInt32) m_changes.size() );
    for ( size_t i=0; i<m_changes.size(); ++i )
        m_changes[ i ].Write( writer );
    writer.WriteVarUInt32( GetCommandCount() );
    for ( UInt32 i=0; i<GetCommandCount(); ++i )
    {
        writer.WriteVarUInt32( m_commandMembers[ i ] );
        writer.WriteSizedBytes( GetCommandData( i ), m_commandSizes[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNLockstepTurn::Read( CDRNWireReader& reader, const CDRNLockstepSettings& settings )
{GUCEF_TRACE;

    Clear();
    UInt32 changeCount = 0;
    if ( reader.GetRemaining() > settings.GetMaxTurnBytes() || !reader.ReadVarUInt32( m_turn ) || !reader.ReadVarUInt32( m_newInputDelay ) ||
         m_newInputDelay > settings.GetMaxInputDelayTurns() || !reader.ReadVarUInt32( changeCount ) || changeCount > 4 * settings.GetMaxMembers() )
        return false;
    for ( UInt32 i=0; i<changeCount; ++i )
    {
        CDRNLockstepRosterChange change;
        if ( !change.Read( reader ) )
            return false;
        m_changes.push_back( change );
    }

    UInt32 commandCount = 0;
    if ( !reader.ReadVarUInt32( commandCount ) || commandCount > settings.GetMaxMembers() * settings.GetMaxCommandsPerTurn() )
        return false;
    UInt32 lastMember = 0;
    UInt32 ofMember = 0;
    for ( UInt32 i=0; i<commandCount; ++i )
    {
        UInt32 memberId = 0;
        const UInt8* data = GUCEF_NULL;
        UInt32 size = 0;
        if ( !reader.ReadVarUInt32( memberId ) || memberId < 1 || memberId > settings.GetMaxMembers() || memberId < lastMember ||
             !reader.ReadSizedBytes( data, size ) || 0 == size || size > settings.GetMaxCommandBytes() )
            return false;
        ofMember = memberId == lastMember ? ofMember + 1 : 1;
        if ( ofMember > settings.GetMaxCommandsPerTurn() )
            return false;
        lastMember = memberId;
        AddCommand( memberId, data, size );
    }
    return 0 == reader.GetRemaining();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
