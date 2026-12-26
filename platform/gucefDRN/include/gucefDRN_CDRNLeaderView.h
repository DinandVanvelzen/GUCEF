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

#ifndef GUCEF_DRN_CDRNLEADERVIEW_H
#define GUCEF_DRN_CDRNLEADERVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLEADERFIGURES_H
#include "gucefDRN_CDRNLeaderFigures.h"
#define GUCEF_DRN_CDRNLEADERFIGURES_H
#endif /* GUCEF_DRN_CDRNLEADERFIGURES_H ? */

#ifndef GUCEF_DRN_CDRNLEADERVIEWREFERENCE_H
#include "gucefDRN_CDRNLeaderViewReference.h"
#define GUCEF_DRN_CDRNLEADERVIEWREFERENCE_H
#endif /* GUCEF_DRN_CDRNLEADERVIEWREFERENCE_H ? */

#ifndef GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#include "gucefDRN_CDRNLeadershipProtocol.h"
#define GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H
#endif /* GUCEF_DRN_CDRNLEADERSHIPPROTOCOL_H ? */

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

/**
 *  What a member sees at the start of an election round: message VIEW
 */
class GUCEF_DRN_EXPORT_CPP CDRNLeaderView
{
    public:

    UInt32 m_term;
    UInt32 m_rosterVersion;
    UInt32 m_peerId;                          /**< of the sender */
    TDRNPeerIdVector m_heard;                 /**< the members it hears, without itself */
    CDRNLeaderFigures m_figures;
    UInt8 m_commitment[ DRN_LEADER_DIGEST_SIZE ];  /**< to its number, see MakeCommitment() */

    CDRNLeaderView( void );

    void Write( CDRNWireWriter& writer ) const;

    /** False when the data is cut off or cannot be */
    bool Read( CDRNWireReader& reader );

    /** SHA-256 over the encoded view */
    void GetDigest( UInt8* digest ) const;

    CDRNLeaderViewReference GetReference( void ) const;

    /** Whether the reference names this view */
    bool IsNamedBy( const CDRNLeaderViewReference& reference ) const;

    /**
     *  What a member is held to before it knows the numbers of the others: SHA-256 over { string session name,
     *  varint term, varint peer id, u32 number, salt }
     */
    static void MakeCommitment( const CORE::CString& sessionName, UInt32 term, UInt32 peerId, UInt32 number, const UInt8* salt, UInt8* commitment );
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CDRNLeaderView > TDRNLeaderViewVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLEADERVIEW_H ? */
