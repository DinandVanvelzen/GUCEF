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

#ifndef GUCEF_DRN_CDRNLOCKSTEPINBOXITEM_H
#define GUCEF_DRN_CDRNLOCKSTEPINBOXITEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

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

/** Something a session told its CDRNLockstep, kept until its next Update() */
class GUCEF_DRN_EXPORT_CPP CDRNLockstepInboxItem
{
    public:

    enum EKind
    {
        KIND_MESSAGE    = 0 ,   /**< a message of the lockstep class, id is its opcode */
        KIND_FLOOD      = 1 ,   /**< a peer sent more or larger ones than it may */
        KIND_PEER_LEFT  = 2 ,   /**< id is the TDRNLeaveReason */
        KIND_PEER_DROPPED = 4 , /**< the session goes on without it, id is the TDRNLockstepDropReason */
        KIND_TRANSFER   = 3     /**< an offered bulk transfer with a name of the lockstep protocol, id is its id */
    };
    typedef enum EKind TKind;

    CDRNLockstepInboxItem( void );

    CDRNLockstepInboxItem( const CDRNLockstepInboxItem& src );

    CDRNLockstepInboxItem& operator=( const CDRNLockstepInboxItem& src );

    #ifdef GUCEF_RVALUE_REFERENCES_SUPPORTED
    CDRNLockstepInboxItem( CDRNLockstepInboxItem&& src ) GUCEF_NOEXCEPT;

    CDRNLockstepInboxItem& operator=( CDRNLockstepInboxItem&& src ) GUCEF_NOEXCEPT;
    #endif

    void Swap( CDRNLockstepInboxItem& other ) GUCEF_NOEXCEPT;

    TKind GetKind( void ) const { return m_kind; }
    void SetKind( TKind value ) { m_kind = value; }

    UInt32 GetPeerId( void ) const { return m_peerId; }
    void SetPeerId( UInt32 value ) { m_peerId = value; }

    UInt32 GetId( void ) const { return m_id; }
    void SetId( UInt32 value ) { m_id = value; }

    const CORE::CDynamicBuffer& GetMessage( void ) const { return m_message; }
    CORE::CDynamicBuffer& GetMessage( void ) { return m_message; }
    void SetMessage( const CORE::CDynamicBuffer& value ) { m_message = value; }

    private:

    TKind m_kind;
    UInt32 m_peerId;
    UInt32 m_id;
    CORE::CDynamicBuffer m_message;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEPINBOXITEM_H ? */
