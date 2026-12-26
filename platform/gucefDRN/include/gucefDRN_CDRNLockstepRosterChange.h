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

#ifndef GUCEF_DRN_CDRNLOCKSTEPROSTERCHANGE_H
#define GUCEF_DRN_CDRNLOCKSTEPROSTERCHANGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLOCKSTEPMEMBERINFO_H
#include "gucefDRN_CDRNLockstepMemberInfo.h"
#define GUCEF_DRN_CDRNLOCKSTEPMEMBERINFO_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPMEMBERINFO_H ? */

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

/** A change of the members of a run, part of a sealed turn: every member sees it in the same turn */
class GUCEF_DRN_EXPORT_CPP CDRNLockstepRosterChange
{
    public:

    enum EKind
    {
        KIND_DROPPED    = 1 ,   /**< from this turn on the run goes on without the member */
        KIND_ADDED      = 2 ,   /**< the member is back, its input is part of the turns from activeFromTurn on */
        KIND_CONNECTED  = 3     /**< the member joined again before it was dropped: another peer id, nothing else */
    };
    typedef enum EKind TKind;

    CDRNLockstepRosterChange( void );

    void Write( CDRNWireWriter& writer ) const;

    bool Read( CDRNWireReader& reader );

    /** Changes what is known of the member as the change says */
    void ApplyTo( CDRNLockstepMemberInfo& member ) const;

    TKind GetKind( void ) const { return m_kind; }
    void SetKind( TKind value ) { m_kind = value; }

    UInt32 GetMemberId( void ) const { return m_memberId; }
    void SetMemberId( UInt32 value ) { m_memberId = value; }

    /** KIND_DROPPED */
    TDRNLockstepDropReason GetReason( void ) const { return m_reason; }
    void SetReason( TDRNLockstepDropReason value ) { m_reason = value; }

    /** KIND_ADDED, KIND_CONNECTED */
    UInt32 GetPeerId( void ) const { return m_peerId; }
    void SetPeerId( UInt32 value ) { m_peerId = value; }

    /** KIND_ADDED, KIND_CONNECTED */
    UInt32 GetEpoch( void ) const { return m_epoch; }
    void SetEpoch( UInt32 value ) { m_epoch = value; }

    /** KIND_ADDED */
    UInt32 GetActiveFromTurn( void ) const { return m_activeFromTurn; }
    void SetActiveFromTurn( UInt32 value ) { m_activeFromTurn = value; }

    private:

    TKind m_kind;
    UInt32 m_memberId;
    TDRNLockstepDropReason m_reason;
    UInt32 m_peerId;
    UInt32 m_epoch;
    UInt32 m_activeFromTurn;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEPROSTERCHANGE_H ? */
