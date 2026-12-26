/*
 *  gucefDRNUTILS: GUCEF module providing remote view and control of job schedulers and the task manager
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

#ifndef GUCEF_DRNUTILS_CSESSIONAGREEMENT_H
#define GUCEF_DRNUTILS_CSESSIONAGREEMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_DRN_CDRNSESSION_H
#include "gucefDRN_CDRNSession.h"
#define GUCEF_DRN_CDRNSESSION_H
#endif /* GUCEF_DRN_CDRNSESSION_H ? */

#ifndef GUCEF_DRNUTILS_CSESSIONAGREEMENTDIFFERENCE_H
#include "gucefDRNUTILS_CSessionAgreementDifference.h"
#define GUCEF_DRNUTILS_CSESSIONAGREEMENTDIFFERENCE_H
#endif /* GUCEF_DRNUTILS_CSESSIONAGREEMENTDIFFERENCE_H ? */

#ifndef GUCEF_DRNUTILS_CSESSIONAGREEMENTMEMBER_H
#include "gucefDRNUTILS_CSessionAgreementMember.h"
#define GUCEF_DRNUTILS_CSESSIONAGREEMENTMEMBER_H
#endif /* GUCEF_DRNUTILS_CSESSIONAGREEMENTMEMBER_H ? */

#ifndef GUCEF_DRNUTILS_MACROS_H
#include "gucefDRNUTILS_macros.h"
#define GUCEF_DRNUTILS_MACROS_H
#endif /* GUCEF_DRNUTILS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRNUTILS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tells whether all members of a DRN session have the same values for a set of keys, such as the version of the
 *  program, the settings and the hashes of the data, and names what differs.
 *
 *  Every member publishes its values as a data grid of its own; the values of the sequencer are the reference. Every
 *  member compares all of them, so each can show what is wrong with itself and with the others. It works on any session
 *  in either topology, before something starts and later on: a member that joins has to agree as well, and a member can
 *  change its values at any time.
 *
 *  Use: SetValue() for every key, Publish(), Open(), then Update() once per frame or oftener until IsAgreed(). All
 *  methods are called on the thread of the application pulse generator of the node; the events come from within
 *  Update(). The object follows its session: when the session closes and joins again, the values are published again.
 *
 *  Nothing is said about a member before all of its values are here (MEMBERSTATE_WAITING): a digest goes with the
 *  values, and a set that does not match it is on its way. How long to wait is for the application to decide. The
 *  values are what a member says of itself: this finds mistakes, it does not stop a member that lies.
 *
 *  IsAgreed() is about now. What starts on it can carry GetDigest() along, such as in CDRNLockstepSettings::contentId:
 *  a member that changes its values in between is found then.
 */
class GUCEF_DRNUTILS_PUBLIC_CPP CSessionAgreement : public CORE::CObservingNotifier
{
    public:

    static const CORE::CEvent MemberChangedEvent;       /**< CORE::TCloneableUInt32, the peer id: GetMemberState() is another one, or the member differs in another way */
    static const CORE::CEvent AgreementChangedEvent;    /**< IsAgreed() is another one */

    static void RegisterEvents( void );

    enum
    {
        MaxValueCount   = 256 ,
        MaxKeyLength    = 128 ,     /**< bytes */
        MaxValueLength  = 4096      /**< bytes */
    };

    typedef CSessionAgreementMember::TValueMap              TValueMap;
    typedef CSessionAgreementMember::TMemberState           TMemberState;
    typedef GUCEF::vector< UInt32 >                         TPeerIdVector;
    typedef GUCEF::vector< CSessionAgreementDifference >    TDifferenceVector;

    /** The key of the digest in the published grid, not to be used for a value */
    static const CORE::CString DigestKey;

    CSessionAgreement( void );

    virtual ~CSessionAgreement();

    /**
     *  Compares over this session, which may be joining still.
     *
     *  @param name     the name of the grid, the same on every member; different names make independent agreements
     */
    bool Open( DRN::CDRNSession& session, const CORE::CString& name );

    /** Takes the values of this member back from the session. The values set stay. */
    void Close( void );

    bool IsOpen( void ) const;

    /** Sets a value of this member for the next Publish(). False when the key or value is beyond the limits. */
    bool SetValue( const CORE::CString& key, const CORE::CString& value );

    bool RemoveValue( const CORE::CString& key );

    void ClearValues( void );

    /** The values as they are set go to the others in one piece; no values at all are a set as well. A member that has not published compares nothing. */
    void Publish( void );

    /** Looks at what came */
    void Update( void );

    /** Whether every member of the session agrees with the sequencer, this one included. False while one is waited for. */
    bool IsAgreed( void ) const;

    /** MEMBERSTATE_WAITING for a peer that is no member */
    TMemberState GetMemberState( UInt32 peerId ) const;

    /** The members with this state, in ascending order */
    void GetMembers( TMemberState state, TPeerIdVector& peerIds ) const;

    /** What a member has different from the sequencer, by key; empty unless its state is MEMBERSTATE_DIFFERS */
    void GetDifferences( UInt32 peerId, TDifferenceVector& differences ) const;

    /** GetDifferences() in one line, for a log or a message */
    CORE::CString DescribeDifferences( UInt32 peerId ) const;

    /** The digest of the published values, the same for the same values on every machine; empty before Publish() */
    const CORE::CString& GetDigest( void ) const;

    static CORE::CString MakeDigest( const TValueMap& values );

    /** Whether the key and the value are within the limits */
    static bool IsValueAllowed( const CORE::CString& key, const CORE::CString& value );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventId               ,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::map< UInt32, CSessionAgreementMember > TMemberMap;

    CSessionAgreement( const CSessionAgreement& src );
    CSessionAgreement& operator=( const CSessionAgreement& src );

    const CSessionAgreementMember* FindMember( UInt32 peerId ) const;
    const CSessionAgreementMember* FindReference( void ) const;
    void WriteGrid( void );
    void ReadMembers( TPeerIdVector& changed );

    DRN::CDRNSession* m_session;        /**< NULL when not open */
    CORE::CString m_name;
    DRN::CDRNDataGrid* m_grid;          /**< the values of this member, NULL while they are not in the session */
    TValueMap m_values;
    TValueMap m_published;
    CORE::CString m_digest;             /**< of the published ones */
    bool m_isPublished;
    bool m_isGridCurrent;
    UInt32 m_sequencerPeerId;
    TMemberMap m_members;
    bool m_isAgreed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRNUTILS */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRNUTILS_CSESSIONAGREEMENT_H ? */
