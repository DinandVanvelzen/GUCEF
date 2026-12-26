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

#ifndef GUCEF_DRN_CDRNLOCKSTEPMEMBERINFO_H
#define GUCEF_DRN_CDRNLOCKSTEPMEMBERINFO_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_DRN_CDRNLOCKSTEPPROTOCOL_H
#include "gucefDRN_CDRNLockstepProtocol.h"
#define GUCEF_DRN_CDRNLOCKSTEPPROTOCOL_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPPROTOCOL_H ? */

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

/** A member of a lockstep run as every member knows it */
class GUCEF_DRN_EXPORT_CPP CDRNLockstepMemberInfo
{
    public:

    CDRNLockstepMemberInfo( void );

    void Write( CDRNWireWriter& writer ) const;

    bool Read( CDRNWireReader& reader );

    /** What a new host needs to know the member again when it lost its connection; not part of Write() */
    void WriteIdentity( CDRNWireWriter& writer ) const;

    bool ReadIdentity( CDRNWireReader& reader );

    /** 1 is the member that started the run; the same for the whole run, also when the member joins again */
    UInt32 GetMemberId( void ) const { return m_memberId; }
    void SetMemberId( UInt32 value ) { m_memberId = value; }

    const CORE::CString& GetName( void ) const { return m_name; }
    void SetName( const CORE::CString& value ) { m_name = value; }

    /** The member in the DRN session, another one after it joined again */
    UInt32 GetPeerId( void ) const { return m_peerId; }
    void SetPeerId( UInt32 value ) { m_peerId = value; }

    /** Its input is part of the turns */
    bool IsActive( void ) const { return m_active; }
    void SetIsActive( bool value ) { m_active = value; }

    /** One more with every time it joined again */
    UInt32 GetEpoch( void ) const { return m_epoch; }
    void SetEpoch( UInt32 value ) { m_epoch = value; }

    /** The first turn that needs its input */
    UInt32 GetActiveFromTurn( void ) const { return m_activeFromTurn; }
    void SetActiveFromTurn( UInt32 value ) { m_activeFromTurn = value; }

    /** SHA-256 of the rejoin token of the member, CORE::CSha256::DigestSize bytes; zeros when it is not known */
    const UInt8* GetTokenHash( void ) const { return m_tokenHash; }
    void SetTokenHash( const UInt8* value ) { memcpy( m_tokenHash, value, sizeof( m_tokenHash ) ); }

    /** What the DRN authentication said, empty when it established nobody or it is not known */
    const CORE::CString& GetUserId( void ) const { return m_userId; }
    void SetUserId( const CORE::CString& value ) { m_userId = value; }

    private:

    UInt32 m_memberId;
    CORE::CString m_name;
    UInt32 m_peerId;
    bool m_active;
    UInt32 m_epoch;
    UInt32 m_activeFromTurn;
    UInt8 m_tokenHash[ CORE::CSha256::DigestSize ];
    CORE::CString m_userId;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEPMEMBERINFO_H ? */
