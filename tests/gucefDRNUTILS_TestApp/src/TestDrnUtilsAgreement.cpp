/*
 *  gucefDRNUTILS_TestApp: GUCEF test application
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

#include <exception>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_DRN_CDRNDATAGRID_H
#include "gucefDRN_CDRNDataGrid.h"
#define GUCEF_DRN_CDRNDATAGRID_H
#endif /* GUCEF_DRN_CDRNDATAGRID_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEP_H
#include "gucefDRN_CDRNLockstep.h"
#define GUCEF_DRN_CDRNLOCKSTEP_H
#endif /* GUCEF_DRN_CDRNLOCKSTEP_H ? */

#ifndef GUCEF_DRN_CIDRNLOCKSTEPCLIENT_H
#include "gucefDRN_CIDRNLockstepClient.h"
#define GUCEF_DRN_CIDRNLOCKSTEPCLIENT_H
#endif /* GUCEF_DRN_CIDRNLOCKSTEPCLIENT_H ? */

#ifndef GUCEF_DRNUTILS_CSESSIONAGREEMENT_H
#include "gucefDRNUTILS_CSessionAgreement.h"
#define GUCEF_DRNUTILS_CSESSIONAGREEMENT_H
#endif /* GUCEF_DRNUTILS_CSESSIONAGREEMENT_H ? */

#ifndef GUCEF_DRNUTILS_TESTAPP_TESTDRNUTILSDRNGROUP_H
#include "TestDrnUtilsDrnGroup.h"
#define GUCEF_DRNUTILS_TESTAPP_TESTDRNUTILSDRNGROUP_H
#endif /* GUCEF_DRNUTILS_TESTAPP_TESTDRNUTILSDRNGROUP_H ? */

#include "TestDrnUtilsAgreement.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
/** What the rest of a test cannot do without: ends the test when it does not hold */
#define REQUIRE_TRUE(t)  do { if ( !(t) ) { ::GUCEF::TESTFW::CTestContext::Instance().RecordFailure( #t, __FILE__, __LINE__ ); throw std::exception(); } } while ( 0 )

using namespace GUCEF;
using namespace GUCEF::DRNUTILS;
using namespace DRNUTILSTEST;

namespace {

static const char* const AgreementName = "test.agreement";

typedef CSessionAgreementMember TMember;

/** Sessions with an agreement on each, updated by every pulse of the test */
class CAgreementWorld : public CORE::CObservingNotifier
{
    public:

    CDrnUtilsGroup group;
    GUCEF::vector< CSessionAgreement* > agreements;     /**< by member, NULL for one without */
    UInt32 memberEventCount;
    UInt32 agreementEventCount;
    CSessionAgreement* closeInEvent;

    CAgreementWorld( const char* name, DRN::TDRNTopology topology, bool ownThread = false )
        : group( name ), agreements(), memberEventCount( 0 ), agreementEventCount( 0 ), closeInEvent( GUCEF_NULL )
    {
        group.hostSettings.m_topology = topology;
        group.nodeSettings.m_ownThread = ownThread;
    }

    ~CAgreementWorld()
    {
        for ( size_t i=0; i<agreements.size(); ++i )
            GUCEF_DELETE agreements[ i ];
    }

    CSessionAgreement& operator[]( UInt32 index ) { return *agreements[ index ]; }

    UInt32 PeerId( UInt32 index ) { return group[ index ].GetLocalPeerId(); }

    /** An agreement for the next session of the group, with the values every member has */
    CSessionAgreement& Add( void )
    {
        CSessionAgreement* agreement = GUCEF_NEW CSessionAgreement();
        agreement->SetValue( "version", "1.0" );
        agreement->SetValue( "data", "abc" );
        agreements.push_back( agreement );
        return *agreement;
    }

    bool OpenAll( void )
    {
        for ( UInt32 i=0; i<agreements.size(); ++i )
        {
            if ( agreements[ i ]->IsOpen() )
                continue;
            agreements[ i ]->Publish();
            if ( !agreements[ i ]->Open( group[ i ], AgreementName ) )
                return false;
        }
        return true;
    }

    bool Start( UInt32 members )
    {
        if ( !group.Start( members ) )
            return false;
        while ( agreements.size() < members )
            Add();
        return true;
    }

    void Update( void )
    {
        for ( size_t i=0; i<agreements.size(); ++i )
            if ( GUCEF_NULL != agreements[ i ] )
                agreements[ i ]->Update();
    }

    /** Whether every member sees this member in this state */
    bool WaitForState( UInt32 index, CSessionAgreement::TMemberState state, UInt32 timeoutMs = 10000 )
    {
        class CSeen : public CCondition
        {
            public:
            CAgreementWorld& w;
            UInt32 peerId;
            CSessionAgreement::TMemberState state;
            CSeen( CAgreementWorld& world, UInt32 id, CSessionAgreement::TMemberState s ) : w( world ), peerId( id ), state( s ) {}
            virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE
            {
                w.Update();
                for ( size_t i=0; i<w.agreements.size(); ++i )
                    if ( GUCEF_NULL != w.agreements[ i ] && w.agreements[ i ]->IsOpen() && w.agreements[ i ]->GetMemberState( peerId ) != state )
                        return false;
                return true;
            }
        };
        CSeen seen( *this, PeerId( index ), state );
        return PumpUntil( seen, timeoutMs );
    }

    bool WaitForAgreement( bool agreed = true, UInt32 timeoutMs = 10000 )
    {
        class CAgreed : public CCondition
        {
            public:
            CAgreementWorld& w;
            bool agreed;
            CAgreed( CAgreementWorld& world, bool a ) : w( world ), agreed( a ) {}
            virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE
            {
                w.Update();
                for ( size_t i=0; i<w.agreements.size(); ++i )
                    if ( GUCEF_NULL != w.agreements[ i ] && w.agreements[ i ]->IsOpen() && w.agreements[ i ]->IsAgreed() != agreed )
                        return false;
                return true;
            }
        };
        CAgreed condition( *this, agreed );
        return PumpUntil( condition, timeoutMs );
    }

    void PumpAndUpdate( UInt32 milliseconds )
    {
        for ( UInt32 i=0; i<milliseconds; i+=10 )
        {
            PumpFor( 10 );
            Update();
        }
    }

    void Observe( CSessionAgreement& agreement )
    {
        SubscribeTo( &agreement );
    }

    protected:

    virtual void OnNotify( CORE::CNotifier* /* notifier */, const CORE::CEvent& eventId, CORE::CICloneable* /* eventData */ = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( CSessionAgreement::MemberChangedEvent == eventId )
            ++memberEventCount;
        else
        if ( CSessionAgreement::AgreementChangedEvent == eventId )
            ++agreementEventCount;
        else
            return;
        if ( GUCEF_NULL != closeInEvent )
            closeInEvent->Close();
    }
};

/** A simulation of nothing */
class CEmptySimulation : public DRN::CIDRNLockstepClient
{
    public:

    virtual bool BeginLockstepRun( const DRN::CDRNLockstepRunInfo& /* runInfo */ ) GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual void SimulateLockstepTick( const DRN::CDRNLockstepTurn& /* turn */, UInt32 /* tickInTurn */ ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual UInt64 GetLockstepStateHash( void ) GUCEF_VIRTUAL_OVERRIDE { return 1; }
    virtual bool SaveLockstepState( CORE::CDynamicBuffer& /* state */ ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool LoadLockstepState( const CORE::CDynamicBuffer& /* state */ ) GUCEF_VIRTUAL_OVERRIDE { return false; }
};

/** The character so many times */
CORE::CString
Repeat( char character, UInt32 count )
{
    GUCEF::vector< char > text( count, character );
    return CORE::CString( &text[ 0 ], count );
}

/** A grid as a CSessionAgreement publishes it, written by hand */
DRN::CDRNDataGrid*
CreateRawGrid( DRN::CDRNSession& session )
{
    DRN::CDRNDataGridSettings settings;
    settings.m_name = AgreementName;
    settings.m_authority = DRN::DRN_AUTHORITY_OWNER;
    settings.m_reliable = true;
    return session.CreateGrid( settings );
}

};

/*-------------------------------------------------------------------------*/

static void
PerformValueTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Values have limits and a digest of their own" );
    {
        try
        {
            CSessionAgreement a;
            CSessionAgreement b;
            const CORE::CString longKey = Repeat( 'k', CSessionAgreement::MaxKeyLength );
            const CORE::CString longValue = Repeat( 'v', CSessionAgreement::MaxValueLength );
            ASSERT_TRUE( a.SetValue( longKey, longValue ) );
            ASSERT_TRUE( !a.SetValue( longKey + "k", "1" ) );
            ASSERT_TRUE( !a.SetValue( "a", longValue + "v" ) );
            ASSERT_TRUE( !a.SetValue( "", "1" ) );
            ASSERT_TRUE( !a.SetValue( CSessionAgreement::DigestKey, "1" ) );
            ASSERT_TRUE( a.RemoveValue( longKey ) );
            ASSERT_TRUE( !a.RemoveValue( longKey ) );
            for ( UInt32 i=0; i<CSessionAgreement::MaxValueCount; ++i )
                ASSERT_TRUE( a.SetValue( CORE::ToString( i ), "1" ) );
            ASSERT_TRUE( !a.SetValue( "one more", "1" ) );
            ASSERT_TRUE( a.SetValue( "0", "2" ) );

            // the digest is that of what is published, and no two sets look the same
            a.ClearValues();
            ASSERT_TRUE( a.GetDigest().IsNULLOrEmpty() );
            a.SetValue( "a", "1" );
            a.SetValue( "b", "" );
            a.Publish();
            b.SetValue( "b", "" );
            b.SetValue( "a", "1" );
            b.Publish();
            ASSERT_TRUE( 64 == a.GetDigest().Length() );
            ASSERT_TRUE( a.GetDigest() == b.GetDigest() );
            b.RemoveValue( "b" );
            ASSERT_TRUE( a.GetDigest() == b.GetDigest() );
            b.Publish();
            ASSERT_TRUE( a.GetDigest() != b.GetDigest() );
            CSessionAgreement::TValueMap one;
            CSessionAgreement::TValueMap two;
            one[ "a" ] = "1\n1:b=1:2";
            two[ "a" ] = "1";
            two[ "b" ] = "2";
            ASSERT_TRUE( CSessionAgreement::MakeDigest( one ) != CSessionAgreement::MakeDigest( two ) );

            // without a session there is nothing to agree with
            a.Update();
            ASSERT_TRUE( !a.IsOpen() && !a.IsAgreed() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
PerformSessionTests( DRN::TDRNTopology topology, const char* sessionName )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Members with the same values agree" );
    {
        try
        {
            CAgreementWorld w( sessionName, topology );
            REQUIRE_TRUE( w.Start( 3 ) );
            w.Observe( w[ 1 ] );
            ASSERT_TRUE( !w[ 0 ].Open( w.group[ 0 ], "" ) );
            REQUIRE_TRUE( w.OpenAll() );
            ASSERT_TRUE( !w[ 0 ].Open( w.group[ 0 ], AgreementName ) );
            ASSERT_TRUE( w.WaitForAgreement() );
            for ( UInt32 i=0; i<3; ++i )
            {
                CSessionAgreement::TPeerIdVector peerIds;
                w[ i ].GetMembers( TMember::MEMBERSTATE_AGREES, peerIds );
                REQUIRE_TRUE( 3 == peerIds.size() );
                w[ i ].GetMembers( TMember::MEMBERSTATE_WAITING, peerIds );
                ASSERT_TRUE( peerIds.empty() );
                ASSERT_TRUE( w[ i ].DescribeDifferences( w.PeerId( 1 ) ).IsNULLOrEmpty() );
            }
            ASSERT_TRUE( w.memberEventCount >= 3 );
            ASSERT_TRUE( 1 == w.agreementEventCount );
            ASSERT_TRUE( TMember::MEMBERSTATE_WAITING == w[ 0 ].GetMemberState( 12345 ) );

            // nothing changes, nothing is told
            const UInt32 eventCount = w.memberEventCount;
            w.PumpAndUpdate( 200 );
            ASSERT_TRUE( eventCount == w.memberEventCount && 1 == w.agreementEventCount );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "What differs is named by key with both values, on every member" );
    {
        try
        {
            CAgreementWorld w( sessionName, topology );
            REQUIRE_TRUE( w.Start( 3 ) );
            w[ 0 ].SetValue( "only host", "h" );
            w[ 1 ].SetValue( "only host", "h" );
            w[ 2 ].SetValue( "data", "xyz" );
            w[ 2 ].SetValue( "only member", "m" );
            REQUIRE_TRUE( w.OpenAll() );
            ASSERT_TRUE( w.WaitForState( 2, TMember::MEMBERSTATE_DIFFERS ) );
            ASSERT_TRUE( w.WaitForState( 1, TMember::MEMBERSTATE_AGREES ) );
            for ( UInt32 i=0; i<3; ++i )
            {
                ASSERT_TRUE( !w[ i ].IsAgreed() );
                CSessionAgreement::TDifferenceVector differences;
                w[ i ].GetDifferences( w.PeerId( 2 ), differences );
                REQUIRE_TRUE( 3 == differences.size() );
                ASSERT_TRUE( differences[ 0 ].key == "data" && differences[ 0 ].isInReference && differences[ 0 ].isInMember );
                ASSERT_TRUE( differences[ 0 ].referenceValue == "abc" && differences[ 0 ].memberValue == "xyz" );
                ASSERT_TRUE( differences[ 1 ].key == "only host" && differences[ 1 ].isInReference && !differences[ 1 ].isInMember );
                ASSERT_TRUE( differences[ 2 ].key == "only member" && !differences[ 2 ].isInReference && differences[ 2 ].isInMember );
                ASSERT_TRUE( w[ i ].DescribeDifferences( w.PeerId( 2 ) ) == "data: \"xyz\" instead of \"abc\"; only host: missing instead of \"h\"; only member: \"m\" instead of nothing" );
            }

            // the member mends it, in two steps: the other difference is told as well
            w.Observe( w[ 0 ] );
            w[ 2 ].SetValue( "data", "abc" );
            w[ 2 ].SetValue( "only host", "h" );
            ASSERT_TRUE( !w.WaitForAgreement( true, 200 ) );
            ASSERT_TRUE( 0 == w.memberEventCount );
            w[ 2 ].Publish();
            w.PumpAndUpdate( 300 );
            ASSERT_TRUE( w.memberEventCount >= 1 && 0 == w.agreementEventCount );
            ASSERT_TRUE( w[ 0 ].DescribeDifferences( w.PeerId( 2 ) ) == "only member: \"m\" instead of nothing" );
            w[ 2 ].RemoveValue( "only member" );
            w[ 2 ].Publish();
            ASSERT_TRUE( w.WaitForAgreement() );

            // the reference changes: the others are the ones that differ
            w[ 0 ].SetValue( "version", "1.1" );
            w[ 0 ].Publish();
            ASSERT_TRUE( w.WaitForState( 1, TMember::MEMBERSTATE_DIFFERS ) );
            ASSERT_TRUE( w.WaitForState( 0, TMember::MEMBERSTATE_AGREES ) );
            ASSERT_TRUE( w.WaitForAgreement( false ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A member that joins later has to agree as well, one that leaves counts no more" );
    {
        try
        {
            CAgreementWorld w( sessionName, topology );
            REQUIRE_TRUE( w.Start( 2 ) );
            REQUIRE_TRUE( w.OpenAll() );
            ASSERT_TRUE( w.WaitForAgreement() );

            // opened before it is in the session
            ASSERT_TRUE( w.group.AddNode() );
            CSessionAgreement& late = w.Add();
            late.SetValue( "version", "0.9" );
            REQUIRE_TRUE( w.OpenAll() );
            DRN::CDRNSessionSettings settings;
            settings.m_sessionName = sessionName;
            ASSERT_TRUE( w.group[ 2 ].Join( DRN::CDRNEndpointList( w.group.endpoints[ 0 ] ), settings ) );
            class CJoined : public CCondition
            {
                public:
                DRN::CDRNSession& s;
                explicit CJoined( DRN::CDRNSession& session ) : s( session ) {}
                virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return s.IsActive(); }
            };
            CJoined joined( w.group[ 2 ] );
            ASSERT_TRUE( PumpUntil( joined, 10000 ) );
            ASSERT_TRUE( w.WaitForState( 2, TMember::MEMBERSTATE_DIFFERS ) );
            ASSERT_TRUE( w.WaitForAgreement( false ) );
            ASSERT_TRUE( late.DescribeDifferences( w.PeerId( 2 ) ) == "version: \"0.9\" instead of \"1.0\"" );
            late.SetValue( "version", "1.0" );
            late.Publish();
            ASSERT_TRUE( w.WaitForAgreement() );

            // it differs again and leaves
            late.SetValue( "version", "0.9" );
            late.Publish();
            ASSERT_TRUE( w.WaitForAgreement( false ) );
            w.group[ 2 ].Leave();
            w.PumpAndUpdate( 100 );
            ASSERT_TRUE( !late.IsAgreed() );
            late.SetValue( "version", "1.0" );
            late.Publish();
            class CTwoAgree : public CCondition
            {
                public:
                CAgreementWorld& w;
                explicit CTwoAgree( CAgreementWorld& world ) : w( world ) {}
                virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { w.Update(); return w[ 0 ].IsAgreed() && w[ 1 ].IsAgreed(); }
            };
            CTwoAgree twoAgree( w );
            ASSERT_TRUE( PumpUntil( twoAgree, 10000 ) );

            // the same object follows its session when that joins again
            ASSERT_TRUE( w.group[ 2 ].Join( DRN::CDRNEndpointList( w.group.endpoints[ 0 ] ), settings ) );
            ASSERT_TRUE( PumpUntil( joined, 10000 ) );
            ASSERT_TRUE( w.WaitForState( 2, TMember::MEMBERSTATE_AGREES ) );
            ASSERT_TRUE( w.WaitForAgreement() );
            CSessionAgreement::TPeerIdVector peerIds;
            w[ 0 ].GetMembers( TMember::MEMBERSTATE_AGREES, peerIds );
            REQUIRE_TRUE( 3 == peerIds.size() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Who has not published is waited for, also when it is the sequencer" );
    {
        try
        {
            CAgreementWorld w( sessionName, topology );
            REQUIRE_TRUE( w.Start( 3 ) );
            w[ 1 ].Publish();
            ASSERT_TRUE( w[ 0 ].Open( w.group[ 0 ], AgreementName ) );
            ASSERT_TRUE( w[ 1 ].Open( w.group[ 1 ], AgreementName ) );
            w.PumpAndUpdate( 200 );
            ASSERT_TRUE( TMember::MEMBERSTATE_WAITING == w[ 1 ].GetMemberState( w.PeerId( 1 ) ) );
            w[ 0 ].Publish();
            ASSERT_TRUE( w.WaitForState( 1, TMember::MEMBERSTATE_AGREES ) );
            ASSERT_TRUE( w.WaitForState( 2, TMember::MEMBERSTATE_WAITING ) );
            ASSERT_TRUE( !w[ 0 ].IsAgreed() && !w[ 1 ].IsAgreed() );
            w[ 2 ].Publish();
            ASSERT_TRUE( w[ 2 ].Open( w.group[ 2 ], AgreementName ) );
            ASSERT_TRUE( w.WaitForAgreement() );

            // a member that takes its values back is waited for again, and can come back
            w[ 2 ].Close();
            ASSERT_TRUE( !w[ 2 ].IsOpen() );
            ASSERT_TRUE( w.WaitForState( 2, TMember::MEMBERSTATE_WAITING ) );
            ASSERT_TRUE( w[ 2 ].Open( w.group[ 2 ], AgreementName ) );
            ASSERT_TRUE( w.WaitForAgreement() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The largest set of values arrives whole" );
    {
        try
        {
            CAgreementWorld w( sessionName, topology );
            REQUIRE_TRUE( w.Start( 3 ) );
            for ( UInt32 m=0; m<3; ++m )
            {
                w[ m ].ClearValues();
                for ( UInt32 i=0; i<CSessionAgreement::MaxValueCount; ++i )
                    ASSERT_TRUE( w[ m ].SetValue( "key " + CORE::ToString( i ), Repeat( static_cast< char >( 'a' + i % 26 ), CSessionAgreement::MaxValueLength ) ) );
            }
            REQUIRE_TRUE( w.OpenAll() );
            ASSERT_TRUE( w.WaitForAgreement( true, 60000 ) );

            // all of them other keys: the old ones make no room on the way
            for ( UInt32 round=0; round<3; ++round )
            {
                for ( UInt32 m=0; m<3; ++m )
                {
                    w[ m ].ClearValues();
                    for ( UInt32 i=0; i<CSessionAgreement::MaxValueCount; ++i )
                        ASSERT_TRUE( w[ m ].SetValue( "round " + CORE::ToString( round ) + " key " + CORE::ToString( i ), "1" ) );
                    w[ m ].Publish();
                }
                w.PumpAndUpdate( 50 );
                ASSERT_TRUE( w.WaitForAgreement( true, 60000 ) );
                CSessionAgreement::TPeerIdVector peerIds;
                w[ 0 ].GetMembers( TMember::MEMBERSTATE_INVALID, peerIds );
                ASSERT_TRUE( peerIds.empty() );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "A table that is no set of values is not taken over" );
    {
        try
        {
            CAgreementWorld w( sessionName, topology );
            REQUIRE_TRUE( w.group.Start( 2 ) );
            w.Add();
            REQUIRE_TRUE( w.OpenAll() );
            DRN::CDRNDataGrid* grid = CreateRawGrid( w.group[ 1 ] );
            REQUIRE_TRUE( GUCEF_NULL != grid );
            const UInt32 peerId = w.PeerId( 1 );

            // the right values without their digest, or with another: on their way
            ASSERT_TRUE( grid->SetValue( CORE::CVariant( "version" ), CORE::CVariant( "1.0" ) ) );
            ASSERT_TRUE( grid->SetValue( CORE::CVariant( "data" ), CORE::CVariant( "abc" ) ) );
            w.PumpAndUpdate( 300 );
            ASSERT_TRUE( TMember::MEMBERSTATE_WAITING == w[ 0 ].GetMemberState( peerId ) );
            grid->SetValue( CORE::CVariant( CSessionAgreement::DigestKey ), CORE::CVariant( "0123" ) );
            w.PumpAndUpdate( 300 );
            ASSERT_TRUE( TMember::MEMBERSTATE_WAITING == w[ 0 ].GetMemberState( peerId ) );
            grid->SetValue( CORE::CVariant( CSessionAgreement::DigestKey ), CORE::CVariant( w[ 0 ].GetDigest() ) );
            ASSERT_TRUE( w.WaitForState( 1, TMember::MEMBERSTATE_AGREES ) );
            ASSERT_TRUE( w[ 0 ].IsAgreed() );

            // no text, too long, too many
            grid->SetValue( CORE::CVariant( "data" ), CORE::CVariant( static_cast< UInt32 >( 7 ) ) );
            ASSERT_TRUE( w.WaitForState( 1, TMember::MEMBERSTATE_INVALID ) );
            ASSERT_TRUE( !w[ 0 ].IsAgreed() );
            ASSERT_TRUE( w[ 0 ].DescribeDifferences( peerId ).IsNULLOrEmpty() );
            grid->SetValue( CORE::CVariant( "data" ), CORE::CVariant( "abc" ) );
            ASSERT_TRUE( w.WaitForState( 1, TMember::MEMBERSTATE_AGREES ) );
            grid->SetValue( CORE::CVariant( "data" ), CORE::CVariant( Repeat( 'v', CSessionAgreement::MaxValueLength + 1 ) ) );
            ASSERT_TRUE( w.WaitForState( 1, TMember::MEMBERSTATE_INVALID ) );
            grid->SetValue( CORE::CVariant( "data" ), CORE::CVariant( "abc" ) );
            ASSERT_TRUE( w.WaitForState( 1, TMember::MEMBERSTATE_AGREES ) );
            grid->SetValue( CORE::CVariant( Repeat( 'k', CSessionAgreement::MaxKeyLength + 1 ) ), CORE::CVariant( "1" ) );
            ASSERT_TRUE( w.WaitForState( 1, TMember::MEMBERSTATE_INVALID ) );
            grid->RemoveKey( CORE::CVariant( Repeat( 'k', CSessionAgreement::MaxKeyLength + 1 ) ) );
            ASSERT_TRUE( w.WaitForState( 1, TMember::MEMBERSTATE_AGREES ) );
            grid->SetValue( CORE::CVariant( static_cast< UInt32 >( 7 ) ), CORE::CVariant( "1" ) );
            ASSERT_TRUE( w.WaitForState( 1, TMember::MEMBERSTATE_INVALID ) );
            grid->RemoveKey( CORE::CVariant( static_cast< UInt32 >( 7 ) ) );
            ASSERT_TRUE( w.WaitForState( 1, TMember::MEMBERSTATE_AGREES ) );
            for ( UInt32 i=0; i<CSessionAgreement::MaxValueCount; ++i )
                grid->SetValue( CORE::CVariant( "more " + CORE::ToString( i ) ), CORE::CVariant( "1" ) );
            ASSERT_TRUE( w.WaitForState( 1, TMember::MEMBERSTATE_INVALID ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
PerformLifeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "An observer can close the agreement, and the session can go first" );
    {
        try
        {
            CAgreementWorld w( "agreementlife", DRN::DRN_TOPOLOGY_CLIENT_SERVER );
            REQUIRE_TRUE( w.Start( 2 ) );
            w.Observe( w[ 0 ] );
            w.closeInEvent = w.agreements[ 0 ];
            REQUIRE_TRUE( w.OpenAll() );
            w.PumpAndUpdate( 500 );
            ASSERT_TRUE( 1 == w.memberEventCount );
            ASSERT_TRUE( !w[ 0 ].IsOpen() );
            w.closeInEvent = GUCEF_NULL;
            ASSERT_TRUE( w[ 0 ].Open( w.group[ 0 ], AgreementName ) );
            ASSERT_TRUE( w.WaitForAgreement() );
            w.group.Stop();
            ASSERT_TRUE( !w[ 0 ].IsOpen() && !w[ 1 ].IsOpen() );
            ASSERT_TRUE( !w[ 0 ].IsAgreed() );
            w.Update();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Two agreements on one session do not mix" );
    {
        try
        {
            CAgreementWorld w( "agreementtwo", DRN::DRN_TOPOLOGY_CLIENT_SERVER );
            REQUIRE_TRUE( w.Start( 2 ) );
            CSessionAgreement others[ 2 ];
            others[ 0 ].SetValue( "map", "a" );
            others[ 1 ].SetValue( "map", "b" );
            for ( UInt32 i=0; i<2; ++i )
            {
                others[ i ].Publish();
                ASSERT_TRUE( others[ i ].Open( w.group[ i ], "test.other" ) );
            }
            REQUIRE_TRUE( w.OpenAll() );
            for ( UInt32 i=0; i<300; ++i )
            {
                w.PumpAndUpdate( 10 );
                others[ 0 ].Update();
                others[ 1 ].Update();
                if ( TMember::MEMBERSTATE_DIFFERS == others[ 0 ].GetMemberState( w.PeerId( 1 ) ) && TMember::MEMBERSTATE_DIFFERS == others[ 1 ].GetMemberState( w.PeerId( 1 ) ) )
                    break;
            }
            ASSERT_TRUE( others[ 0 ].DescribeDifferences( w.PeerId( 1 ) ) == "map: \"b\" instead of \"a\"" );
            ASSERT_TRUE( others[ 1 ].DescribeDifferences( w.PeerId( 1 ) ) == "map: \"b\" instead of \"a\"" );
            ASSERT_TRUE( w.WaitForAgreement() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "The digest as content id keeps a member out of a lockstep run whose values changed after the agreement" );
    {
        try
        {
            CEmptySimulation simulations[ 3 ];
            CAgreementWorld w( "agreementlockstep", DRN::DRN_TOPOLOGY_PEER_TO_PEER );
            w.group.hostSettings.m_lockstep.SetIsEnabled( true );
            REQUIRE_TRUE( w.Start( 3 ) );
            REQUIRE_TRUE( w.OpenAll() );
            ASSERT_TRUE( w.WaitForAgreement() );

            // one member has other values between the agreement and the run
            w[ 2 ].SetValue( "version", "0.9" );
            w[ 2 ].Publish();
            for ( UInt32 i=0; i<3; ++i )
            {
                DRN::CDRNLockstepSettings settings;
                settings.SetContentId( w[ i ].GetDigest() );
                ASSERT_TRUE( w.group[ i ].GetLockstep().Open( simulations[ i ], settings, "member" ) );
            }
            DRN::CDRNLockstep& host = w.group[ 0 ].GetLockstep();
            for ( UInt32 i=0; i<5000 && ( DRN::CDRNLockstep::LOCKSTEPSTATE_READY != w.group[ 1 ].GetLockstep().GetState() || DRN::CDRNLockstep::LOCKSTEPSTATE_ENDED != w.group[ 2 ].GetLockstep().GetState() ); ++i )
            {
                PumpFor( 1 );
                for ( UInt32 m=0; m<3; ++m )
                    w.group[ m ].GetLockstep().Update();
            }
            ASSERT_TRUE( DRN::CDRNLockstep::LOCKSTEPSTATE_READY == w.group[ 1 ].GetLockstep().GetState() );
            ASSERT_TRUE( DRN::DRN_LOCKSTEP_END_REFUSED == w.group[ 2 ].GetLockstep().GetEndReason() );
            ASSERT_TRUE( !host.Start( CORE::CDynamicBuffer() ) );

            // with the right ones it is let in
            w[ 2 ].SetValue( "version", "1.0" );
            w[ 2 ].Publish();
            DRN::CDRNLockstepSettings settings;
            settings.SetContentId( w[ 2 ].GetDigest() );
            ASSERT_TRUE( w.group[ 2 ].GetLockstep().Close() );
            ASSERT_TRUE( w.group[ 2 ].GetLockstep().Open( simulations[ 2 ], settings, "member" ) );
            bool started = false;
            for ( UInt32 i=0; i<5000 && w.group[ 2 ].GetLockstep().GetTurn() < 20; ++i )
            {
                PumpFor( 1 );
                started = started || host.Start( CORE::CDynamicBuffer() );
                for ( UInt32 m=0; m<3; ++m )
                    w.group[ m ].GetLockstep().Update();
            }
            ASSERT_TRUE( started && w.group[ 2 ].GetLockstep().GetTurn() >= 20 );
            for ( UInt32 i=3; i>0; --i )
                ASSERT_TRUE( w.group[ i-1 ].GetLockstep().Close() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "Nodes on threads of their own" );
    {
        try
        {
            CAgreementWorld w( "agreementthread", DRN::DRN_TOPOLOGY_PEER_TO_PEER, true );
            REQUIRE_TRUE( w.Start( 3 ) );
            REQUIRE_TRUE( w.OpenAll() );
            ASSERT_TRUE( w.WaitForAgreement() );
            for ( UInt32 i=0; i<50; ++i )
            {
                for ( UInt32 m=0; m<3; ++m )
                {
                    w[ m ].SetValue( "round", CORE::ToString( i ) );
                    w[ m ].SetValue( "round " + CORE::ToString( i % 5 ), CORE::ToString( i ) );
                    w[ m ].Publish();
                }
                ASSERT_TRUE( w.WaitForAgreement() );
            }
            w[ 2 ].SetValue( "round", "other" );
            w[ 2 ].Publish();
            ASSERT_TRUE( w.WaitForState( 2, TMember::MEMBERSTATE_DIFFERS ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
PerformDrnUtilsAgreementTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "DrnUtilsSessionAgreement" );

    PerformValueTests();
    PerformSessionTests( DRN::DRN_TOPOLOGY_CLIENT_SERVER, "agreementcs" );
    PerformSessionTests( DRN::DRN_TOPOLOGY_PEER_TO_PEER, "agreementp2p" );
    PerformLifeTests();
}

/*-------------------------------------------------------------------------*/
