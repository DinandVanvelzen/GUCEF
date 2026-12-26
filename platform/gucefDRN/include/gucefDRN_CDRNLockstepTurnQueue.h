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

#ifndef GUCEF_DRN_CDRNLOCKSTEPTURNQUEUE_H
#define GUCEF_DRN_CDRNLOCKSTEPTURNQUEUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNLOCKSTEPTURN_H
#include "gucefDRN_CDRNLockstepTurn.h"
#define GUCEF_DRN_CDRNLOCKSTEPTURN_H
#endif /* GUCEF_DRN_CDRNLOCKSTEPTURN_H ? */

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

/** The sealed turns a member has not executed yet, in order. The turn objects are kept and used again. */
class GUCEF_DRN_EXPORT_CPP CDRNLockstepTurnQueue
{
    public:

    CDRNLockstepTurnQueue( void );

    ~CDRNLockstepTurnQueue();

    /** Adds a turn at the end and gives it to be filled, empty */
    CDRNLockstepTurn& Push( UInt32 turn );

    /** Takes back the turn Push() added last */
    void PopBack( void );

    /** Lets go of the oldest turn */
    void Pop( void );

    /** The turn at the index, 0 is the oldest */
    const CDRNLockstepTurn& Get( UInt32 index ) const;

    UInt32 GetCount( void ) const;

    /** The size of the commands of all turns that wait */
    UInt64 GetCommandBytes( void ) const;

    bool IsEmpty( void ) const;

    void Clear( void );

    private:

    typedef GUCEF::vector< CDRNLockstepTurn* > TTurnVector;

    CDRNLockstepTurnQueue( const CDRNLockstepTurnQueue& src );
    CDRNLockstepTurnQueue& operator=( const CDRNLockstepTurnQueue& src );

    TTurnVector m_ring;
    UInt32 m_head;
    UInt32 m_count;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLOCKSTEPTURNQUEUE_H ? */
