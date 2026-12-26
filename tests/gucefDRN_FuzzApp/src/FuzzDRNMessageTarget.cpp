/*
 *  gucefDRN_FuzzApp: GUCEF fuzz test application for the DRN module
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

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGETARGET_H
#include "FuzzDRNMessageTarget.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGETARGET_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNMESSAGETARGET_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H
#include "FuzzDRNGuard.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNGUARD_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#include "FuzzDRNReport.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNREPORT_H ? */

#ifndef GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H
#include "FuzzDRNEnvironment.h"
#define GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H
#endif /* GUCEF_DRN_FUZZAPP_FUZZDRNENVIRONMENT_H ? */

/*-------------------------------------------------------------------------*/

namespace DRNFUZZ {

using namespace GUCEF;

static const UInt8 MessageRecordToHost = 0x01;
static const UInt8 MessageRecordUnreliable = 0x02;
static const UInt8 MessageRecordStep = 0x04;

static const UInt32 MaxMessageRecords = 32;

static UInt32 g_inputsPerWorld = 1;

/*-------------------------------------------------------------------------*/

CFuzzDRNMessageTarget::CFuzzDRNMessageTarget( const char* name, const char* description, CFuzzDRNWorld::TKind worldKind,
                                              const SFuzzDRNMessageLine* lines, UInt32 lineCount, TSampleMaker sampleMaker )
    : CFuzzDRNTarget( name, description )
    , m_worldKind( worldKind )
    , m_lines( lines )
    , m_lineCount( lineCount )
    , m_sampleMaker( sampleMaker )
    , m_world( GUCEF_NULL )
    , m_inputsOfWorld( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CFuzzDRNMessageTarget::~CFuzzDRNMessageTarget()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNMessageTarget::SetInputsPerWorld( UInt32 count )
{GUCEF_TRACE;

    g_inputsPerWorld = 0 == count ? 1 : count;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNMessageTarget::Release( void )
{GUCEF_TRACE;

    GUCEF_DELETE m_world;
    m_world = GUCEF_NULL;
    m_inputsOfWorld = 0;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNMessageTarget::Run( const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_world )
    {
        m_world = GUCEF_NEW CFuzzDRNWorld();
        if ( !m_world->Start( m_worldKind ) )
            CFuzzDRNReport::Fail( CORE::CString( GetName() ) + ": no world without an input" );
        m_world->DoTraffic( 1 );
        m_inputsOfWorld = 0;
    }

    CFuzzDRNGuard::Begin();
    CFuzzDRNInput input( data, size );
    for ( UInt32 n=0; n<MaxMessageRecords && !input.IsAtEnd(); ++n )
    {
        UInt8 flags = input.ReadByte();
        const SFuzzDRNMessageLine& line = m_lines[ input.ReadByte() % m_lineCount ];
        UInt32 opcode = FuzzDRNAnyOpcode == line.opcode ? input.ReadByte() : line.opcode;
        UInt32 payloadSize = 0;
        const UInt8* payload = input.ReadBlock( payloadSize );
        m_world->Send( 0 != ( flags & MessageRecordToHost ),
                       0 != ( flags & MessageRecordUnreliable ) ? DRN::DRN_LANE_UNRELIABLE : DRN::DRN_LANE_RELIABLE_ORDERED,
                       line.msgClass, opcode, payload, payloadSize );
        if ( 0 != ( flags & MessageRecordStep ) )
            m_world->Step( 2 );
    }
    m_world->Step( 4 );
    CFuzzDRNGuard::End( GetName() );

    CORE::CString why;
    if ( !m_world->IsStillServing( why ) )
        CFuzzDRNReport::Fail( CORE::CString( GetName() ) + ": " + why );
    if ( ++m_inputsOfWorld >= g_inputsPerWorld || !m_world->IsUntouched() )
        Release();
}

/*-------------------------------------------------------------------------*/

UInt32
CFuzzDRNMessageTarget::FindLine( const CFuzzDRNMessageRecord& record ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_lineCount; ++i )
    {
        if ( m_lines[ i ].msgClass == record.msgClass && ( m_lines[ i ].opcode == record.opcode || FuzzDRNAnyOpcode == m_lines[ i ].opcode ) )
            return i;
    }
    return m_lineCount;
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNMessageTarget::Append( CFuzzDRNOutput& output, const CFuzzDRNMessageRecord& record, UInt32 line ) const
{GUCEF_TRACE;

    UInt8 flags = MessageRecordStep;
    if ( record.toHost )
        flags |= MessageRecordToHost;
    if ( DRN::DRN_LANE_UNRELIABLE == record.lane )
        flags |= MessageRecordUnreliable;
    output.WriteByte( flags );
    output.WriteByte( (UInt8) line );
    if ( FuzzDRNAnyOpcode == m_lines[ line ].opcode )
        output.WriteByte( (UInt8) record.opcode );
    output.WriteBlock( record.payload.GetConstBufferPtr(), record.payload.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

void
CFuzzDRNMessageTarget::MakeSeeds( CFuzzDRNSeedWriter& seeds )
{GUCEF_TRACE;

    Release();
    TFuzzDRNMessageRecordVector records;
    {
        CFuzzDRNWorld world;
        if ( !world.Start( m_worldKind, &records ) )
            return;
        world.DoTraffic( 3 );
    }
    if ( GUCEF_NULL != m_sampleMaker )
        m_sampleMaker( records );

    // at most three of every opcode and direction by itself, and one input with the first of each in their order
    CFuzzDRNOutput sequence;
    UInt32 inSequence = 0;
    GUCEF::map< UInt32, UInt32 > taken;
    for ( size_t i=0; i<records.size(); ++i )
    {
        const CFuzzDRNMessageRecord& record = records[ i ];
        UInt32 line = FindLine( record );
        if ( line >= m_lineCount || record.payload.GetDataSize() > 0xFFFF )
            continue;
        UInt32 kind = ( (UInt32) record.msgClass << 16 ) | ( record.opcode << 1 ) | ( record.toHost ? 1 : 0 );
        UInt32 count = taken[ kind ];
        if ( count >= 3 )
            continue;
        taken[ kind ] = count + 1;
        CFuzzDRNOutput output;
        Append( output, record, line );
        seeds.Add( "class" + CORE::UInt32ToString( record.msgClass ) + "_opcode" + CORE::UInt32ToString( record.opcode ) +
                   ( record.toHost ? "_tohost_" : "_tomember_" ) + CORE::UInt32ToString( count ), output );
        if ( 0 == count && inSequence < MaxMessageRecords && output.GetSize() < 2000 )
        {
            Append( sequence, record, line );
            ++inSequence;
        }
    }
    seeds.Add( "sequence", sequence );
}

}; /* namespace DRNFUZZ */
