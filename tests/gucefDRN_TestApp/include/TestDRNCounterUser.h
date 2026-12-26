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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNCOUNTERUSER_H
#define GUCEF_DRN_TESTAPP_TESTDRNCOUNTERUSER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_H
#include "gucefDRN.h"
#define GUCEF_DRN_H
#endif /* GUCEF_DRN_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A user of the leadership with the smallest state there is: a number the leader counts up and the members follow. It
 *  records the calls it gets, and can fail at each of them.
 */
class CTestDRNCounterUser : public GUCEF::DRN::CIDRNLeadershipUser
{
    public:

    explicit CTestDRNCounterUser( const GUCEF::CORE::CString& name = "test.counter" );
    virtual ~CTestDRNCounterUser();

    /** How often a call came, by the name of the method */
    GUCEF::UInt32 GetCallCount( const GUCEF::CORE::CString& call ) const;

    /** The calls in order, "OnLeadershipSuspended|WriteContribution|...". IsReadyToLead() is recorded once in a row */
    GUCEF::CORE::CString GetCalls( void ) const;

    void ClearCalls( void );

    virtual GUCEF::CORE::CString GetLeadershipUserName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnLeadershipSuspended( GUCEF::DRN::CDRNSession& session ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void WriteContribution( GUCEF::DRN::CDRNSession& session, GUCEF::DRN::CDRNWireWriter& writer ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnLeadershipTaken( GUCEF::DRN::CDRNSession& session, const GUCEF::DRN::TDRNContributionVector& contributions ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsReadyToLead( const GUCEF::DRN::CDRNSession& session ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void WriteResume( GUCEF::DRN::CDRNSession& session, GUCEF::DRN::CDRNWireWriter& writer ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnLeadershipResumed( GUCEF::DRN::CDRNSession& session, GUCEF::DRN::CDRNWireReader& reader ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberMissing( GUCEF::DRN::CDRNSession& session, GUCEF::UInt32 peerId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberBack( GUCEF::DRN::CDRNSession& session, GUCEF::UInt32 oldPeerId, GUCEF::UInt32 peerId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnMemberDropped( GUCEF::DRN::CDRNSession& session, const GUCEF::DRN::CDRNDroppedMemberInfo& info ) GUCEF_VIRTUAL_OVERRIDE;
    virtual GUCEF::UInt64 GetProgress( const GUCEF::DRN::CDRNSession& session ) const GUCEF_VIRTUAL_OVERRIDE;

    GUCEF::UInt64 count;
    bool takes;                         /**< what OnLeadershipTaken() returns */
    bool goesOn;                        /**< what OnLeadershipResumed() returns */
    GUCEF::UInt32 readyAfterCalls;      /**< IsReadyToLead() is false so many times */
    GUCEF::UInt32 paddingBytes;         /**< added to the contribution */
    GUCEF::UInt32 contributionCount;    /**< what the last OnLeadershipTaken() got */
    GUCEF::UInt32 lastPeerId;           /**< of the last call about a member */

    private:

    typedef GUCEF::vector< GUCEF::CORE::CString > TCallVector;

    void Record( const char* call ) const;

    GUCEF::CORE::CString m_name;
    mutable TCallVector m_calls;
    mutable GUCEF::UInt32 m_readyCalls;
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNCOUNTERUSER_H ? */
