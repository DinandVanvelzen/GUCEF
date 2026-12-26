/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#include "TestDRNCounterUser.h"

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestDRNCounterUser::CTestDRNCounterUser( const CORE::CString& name )
    : DRN::CIDRNLeadershipUser()
    , count( 0 )
    , takes( true )
    , goesOn( true )
    , readyAfterCalls( 0 )
    , paddingBytes( 0 )
    , contributionCount( 0 )
    , lastPeerId( 0 )
    , m_name( name )
    , m_calls()
    , m_readyCalls( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTestDRNCounterUser::~CTestDRNCounterUser()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTestDRNCounterUser::Record( const char* call ) const
{GUCEF_TRACE;

    m_calls.push_back( call );
}

/*-------------------------------------------------------------------------*/

UInt32
CTestDRNCounterUser::GetCallCount( const CORE::CString& call ) const
{GUCEF_TRACE;

    UInt32 calls = 0;
    for ( UInt32 i=0; i<m_calls.size(); ++i )
    {
        if ( m_calls[ i ] == call )
            ++calls;
    }
    return calls;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestDRNCounterUser::GetCalls( void ) const
{GUCEF_TRACE;

    CORE::CString calls;
    for ( UInt32 i=0; i<m_calls.size(); ++i )
        calls += ( i > 0 ? "|" : "" ) + m_calls[ i ];
    return calls;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNCounterUser::ClearCalls( void )
{GUCEF_TRACE;

    m_calls.clear();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestDRNCounterUser::GetLeadershipUserName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNCounterUser::OnLeadershipSuspended( DRN::CDRNSession& /* session */ )
{GUCEF_TRACE;

    Record( "OnLeadershipSuspended" );
}

/*-------------------------------------------------------------------------*/

void
CTestDRNCounterUser::WriteContribution( DRN::CDRNSession& /* session */, DRN::CDRNWireWriter& writer )
{GUCEF_TRACE;

    Record( "WriteContribution" );
    writer.WriteVarUInt64( count );
    for ( UInt32 i=0; i<paddingBytes; ++i )
        writer.WriteUInt8( 0 );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNCounterUser::OnLeadershipTaken( DRN::CDRNSession& /* session */, const DRN::TDRNContributionVector& contributions )
{GUCEF_TRACE;

    Record( "OnLeadershipTaken" );
    m_readyCalls = 0;
    contributionCount = (UInt32) contributions.size();
    for ( UInt32 i=0; i<contributions.size(); ++i )
    {
        DRN::CDRNWireReader reader( contributions[ i ].m_block );
        UInt64 value = 0;
        if ( !reader.ReadVarUInt64( value ) )
            return false;
        if ( value > count )
            count = value;
    }
    return takes;
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNCounterUser::IsReadyToLead( const DRN::CDRNSession& /* session */ ) const
{GUCEF_TRACE;

    if ( m_calls.empty() || m_calls.back() != "IsReadyToLead" )
        Record( "IsReadyToLead" );
    return m_readyCalls++ >= readyAfterCalls;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNCounterUser::WriteResume( DRN::CDRNSession& /* session */, DRN::CDRNWireWriter& writer )
{GUCEF_TRACE;

    Record( "WriteResume" );
    writer.WriteVarUInt64( count );
}

/*-------------------------------------------------------------------------*/

bool
CTestDRNCounterUser::OnLeadershipResumed( DRN::CDRNSession& /* session */, DRN::CDRNWireReader& reader )
{GUCEF_TRACE;

    Record( "OnLeadershipResumed" );
    return reader.ReadVarUInt64( count ) && goesOn;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNCounterUser::OnMemberMissing( DRN::CDRNSession& /* session */, UInt32 peerId )
{GUCEF_TRACE;

    Record( "OnMemberMissing" );
    lastPeerId = peerId;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNCounterUser::OnMemberBack( DRN::CDRNSession& /* session */, UInt32 /* oldPeerId */, UInt32 peerId )
{GUCEF_TRACE;

    Record( "OnMemberBack" );
    lastPeerId = peerId;
}

/*-------------------------------------------------------------------------*/

void
CTestDRNCounterUser::OnMemberDropped( DRN::CDRNSession& /* session */, const DRN::CDRNDroppedMemberInfo& info )
{GUCEF_TRACE;

    Record( "OnMemberDropped" );
    lastPeerId = info.m_peerId;
}

/*-------------------------------------------------------------------------*/

UInt64
CTestDRNCounterUser::GetProgress( const DRN::CDRNSession& /* session */ ) const
{GUCEF_TRACE;

    return count;
}
