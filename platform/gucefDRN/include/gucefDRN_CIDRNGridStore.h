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

#ifndef GUCEF_DRN_CIDRNGRIDSTORE_H
#define GUCEF_DRN_CIDRNGRIDSTORE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_DRN_CDRNGRIDPLAN_H
#include "gucefDRN_CDRNGridPlan.h"
#define GUCEF_DRN_CDRNGRIDPLAN_H
#endif /* GUCEF_DRN_CDRNGRIDPLAN_H ? */

#ifndef GUCEF_DRN_CDRNGRIDKEYSETTINGS_H
#include "gucefDRN_CDRNGridKeySettings.h"
#define GUCEF_DRN_CDRNGRIDKEYSETTINGS_H
#endif /* GUCEF_DRN_CDRNGRIDKEYSETTINGS_H ? */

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

typedef GUCEF::vector< Float32 > TDRNRelevanceVector;

/** What a store does with a delta that names a key */
enum TDRNGridKeyState
{
    DRN_GRIDKEY_KNOWN       = 0,    /**< it takes the value */
    DRN_GRIDKEY_UNKNOWN     = 1,    /**< the definition of the key is still on the way: the delta is not taken */
    DRN_GRIDKEY_REFUSED     = 2     /**< the key is not taken here: its value is read and left */
};

/** Whether the keys in the body of a delta have their revision and writer */
enum TDRNGridRevisions
{
    DRN_GRIDREVISIONS_NONE  = 0,    /**< a change raises the revision by one, and the writer is that of the delta */
    DRN_GRIDREVISIONS_NAMED = 1     /**< the keys that were removed have them as well */
};

/*-------------------------------------------------------------------------*/

/**
 *  The values of a grid and what each subscriber has of them: layout, search for changes and encoding. CDRNDataGrid does
 *  the rest: keys and their indices, authority, the header of a delta, acknowledgement and events.
 *
 *  Publisher and replica use the same class. The publisher writes with SetValue(), and for every delta it sends calls
 *  WriteChanges() at the moment the link may send, so that the newest values go out. The replica takes the deltas with
 *  ReadChanges(). A replica that becomes the publisher keeps its store and adds subscribers.
 *
 *  Keys are indices below GetKeyCount(). Times are microseconds of CDRNClock. No clock, no lock: one thread at a time.
 *  Once keys and subscribers are there, values of fixed size are written, encoded and read without allocating.
 */
class GUCEF_DRN_EXPORT_CPP CIDRNGridStore
{
    public:

    CIDRNGridStore( void );

    virtual ~CIDRNGridStore();

    /** The plan it was made for */
    virtual const CDRNGridPlan& GetPlan( void ) const = 0;

    // keys and values

    /** Makes room for the key indices below count; it never gets smaller. New keys have no value */
    virtual void SetKeyCount( UInt32 count ) = 0;

    virtual UInt32 GetKeyCount( void ) const = 0;

    /** Before the first value of the key; without it the key has the settings of the plan */
    virtual void SetKeySettings( UInt32 index, const CDRNGridKeySettings& settings ) = 0;

    /**
     *  @param writer peer id of the member that wrote it
     *  @return false when the index is unknown or the value does not fit the type of the plan. A value equal to the one that
     *          is there counts as a change as well.
     */
    virtual bool SetValue( UInt32 index, const CORE::CVariant& value, UInt32 writer ) = 0;

    /**
     *  As SetValue(), with two differences: a value equal to the one that is there is no change, and a value that would become
     *  another one in the type of the plan is refused (a fraction in a whole number, a truth value as a number). A floating
     *  point type takes every number within its range and rounds it to the nearest value it has, whole numbers as well.
     *  @param isChange whether the value is another one than before
     */
    virtual bool SetOtherValue( UInt32 index, const CORE::CVariant& value, UInt32 writer, bool& isChange ) = 0;

    /** Whether SetOtherValue() takes the value: the store stays as it is */
    virtual bool CanHold( const CORE::CVariant& value ) const = 0;

    /** Takes a key as another member has it, a change for the subscribers. @return as SetOtherValue() */
    virtual bool TakeValue( UInt32 index, const CORE::CVariant& value, bool isRemoved, UInt32 revision, UInt32 writer ) = 0;

    /** The key was never written, and is not on its way to anybody */
    virtual void ResetKey( UInt32 index ) = 0;

    /** The key loses its value; subscribers are told that it was removed. @return false when the index is unknown */
    virtual bool RemoveValue( UInt32 index, UInt32 writer ) = 0;

    /** @return false when the key has no value: never written, removed or not visible */
    virtual bool GetValue( UInt32 index, CORE::CVariant& value ) const = 0;

    virtual bool HasValue( UInt32 index ) const = 0;

    /** It has a value, was removed or is not visible */
    virtual bool IsWritten( UInt32 index ) const = 0;

    /** Removed, as opposed to never written */
    virtual bool IsRemoved( UInt32 index ) const = 0;

    /** Replica: the publisher does not send the key to this member at present; it exists */
    virtual bool IsNotVisible( UInt32 index ) const = 0;

    /** Goes up with every change */
    virtual UInt32 GetRevision( UInt32 index ) const = 0;

    virtual UInt32 GetLastWriter( UInt32 index ) const = 0;

    // publishing

    /**
     *  A subscriber that has nothing yet: every key with a value is a change for it
     *  @param format how its deltas are written, by what its node announced
     *  @return the index for the other calls, used again after RemoveSubscriber()
     */
    virtual UInt32 AddSubscriber( TDRNGridFormat format ) = 0;

    virtual void RemoveSubscriber( UInt32 subscriber ) = 0;

    /** Everything goes to the subscriber again, for example because it asked for the whole state */
    virtual void MarkAllChanged( UInt32 subscriber ) = 0;

    /** The subscriber has everything as it is: only what changes from here on goes to it */
    virtual void MarkAllSent( UInt32 subscriber ) = 0;

    /**
     *  From the first call on the changes go to the subscribers in updates: a delta carries keys that were written before the
     *  last call, with their newest values. What does not fit into one pass can so go in the next ones without the keys that
     *  changed since. Without a call every delta takes all changes there are.
     */
    virtual void BeginUpdate( void ) = 0;

    /**
     *  How many bytes of deltas may go to the subscriber in the calls of WriteChanges() that follow, DRN_UNLIMITED = no limit.
     *  When every change goes, the order does not matter, and subscribers with the same changes share what is written.
     *  Without this call the keys go in their order.
     */
    virtual void SetBudget( UInt32 subscriber, UInt64 budget ) = 0;

    /** Whether there is something a delta would carry. The cost does not depend on the number of keys */
    virtual bool HasChanges( UInt32 subscriber, bool reliable ) const = 0;

    /**
     *  Writes the body of one delta: the changes the subscriber does not have and that are not on their way to it, the most
     *  important first. In the format DRN_GRIDFORMAT_VALUES the body is
     *
     *      u16 count, ( varint index, [varint revision, varint writer], variant )*
     *
     *  and in DRN_GRIDFORMAT_RUNS that of CDRNGridRunCodec. Revision and writer are in reliable deltas only.
     *
     *  @param deltaSequence the sequence of the delta in the count of the grid, another one for every delta of a subscriber
     *  @param reliable the reliable keys or the others: a delta never has both
     *  @param maxBytes for the body. One key that is larger by itself goes alone. The link splits a
     *         reliable message; an unreliable one that no datagram holds is for the caller to send in another way
     *  @return the number of keys written, 0 = nothing was written
     */
    virtual UInt32 WriteChanges( UInt32 subscriber, UInt64 now, UInt32 deltaSequence, bool reliable, UInt32 maxBytes, CDRNWireWriter& writer ) = 0;

    /**
     *  Writes a part of the whole state: every written key, whatever its kind and with revision and writer, as a reliable delta
     *  has them. The subscriber has the keys then.
     *  @param position the first key of the part, 0 at first; set to that of the next part, DRN_INVALID_INDEX after the last one
     *  @return the number of keys written, 0 = there is nothing
     */
    virtual UInt32 WriteState( UInt32 subscriber, UInt64 now, UInt32& position, UInt32 maxBytes, CDRNWireWriter& writer ) = 0;

    /**
     *  The subscriber has a delta and those of the 32 before it whose bit is set (bit n: ackSequence - 1 - n). Of the others
     *  up to that one the keys go again: something newer arrived and they did not. The cost follows the deltas on their way.
     *  @return whether keys have to go again
     */
    virtual bool OnAck( UInt32 subscriber, UInt64 now, UInt32 ackSequence, UInt32 ackBits ) = 0;

    /**
     *  Counts as lost what was on its way for longer than the timeout while no delta was acknowledged, and at the latest after
     *  8 times the timeout. How many deltas and keys can be on their way is limited as well: the oldest is lost then.
     *  @return whether keys have to go again
     */
    virtual bool OnTime( UInt32 subscriber, UInt64 now, UInt64 timeout ) = 0;

    /**
     *  What became of a delta, once each, for who does not use OnAck(). Reliable ones are not waited for: they count as arrived
     *  when they are sent, and so does an unreliable one that nobody acknowledges, by this call.
     *  Of one that is lost, the keys whose change the subscriber still does not have go again, with their newest value.
     */
    virtual void OnDelta( UInt32 subscriber, UInt32 deltaSequence, bool arrived ) = 0;

    // relevance

    /**
     *  What CIDRNRelevancePolicy said, one number per key: 0 = the subscriber does not get the key, 1 = normal, more =
     *  earlier. A key that goes to 0 is reported to the subscriber as not visible, one that comes back as a change. Without
     *  this call every key has relevance 1. Ignored when the plan has no relevance.
     */
    virtual void SetRelevance( UInt32 subscriber, const GUCEF::vector< UInt32 >& keys, const TDRNRelevanceVector& relevance ) = 0;

    // receiving

    /** What deltas do that name the key. A key is known unless it was said otherwise */
    virtual void SetKeyState( UInt32 index, TDRNGridKeyState state ) = 0;

    /** The key indices from this one on are not taken here, as DRN_GRIDKEY_REFUSED. DRN_INVALID_INDEX, the default: none */
    virtual void SetKeyLimit( UInt32 limit ) = 0;

    /** The type of the values in bodies of the format DRN_GRIDFORMAT_RUNS, as the publisher named it. Default: that of the plan */
    virtual void SetReadType( CORE::TDataTableLogicalType type ) = 0;

    /** The whole state begins to arrive: the sequences of the deltas before it do not count any more */
    virtual void BeginState( void ) = 0;

    /** The delta that brought the value of a key since BeginState(). @return false when none did */
    virtual bool GetSequence( UInt32 index, UInt32& sequence ) const = 0;

    /** For a key that is taken over from another place: only newer deltas change it */
    virtual void SetSequence( UInt32 index, UInt32 sequence ) = 0;

    /**
     *  The sequences that no delta set since the call before are forgotten. For who counts so far that sequences of 32 bits
     *  cannot be compared any more: from here on it does not give deltas from before that call to ReadChanges()
     */
    virtual void AgeSequences( void ) = 0;

    /** The last ReadChanges() stopped at a value that is well-formed and that the type of the plan does not hold exactly:
     *  what is rounded is rounded by the publisher */
    virtual bool HasRefusedValue( void ) const = 0;

    /**
     *  Takes the body of a delta. A key changes only by a delta newer than the one that brought its value, and a reliable
     *  key only by a reliable delta. In the format DRN_GRIDFORMAT_RUNS more than CDRNGridRunCodec::MaxKeysWithoutContent
     *  keys that are named without a byte of their own are not well-formed: the work follows the bytes.
     *
     *  @param format as the publisher wrote it
     *  @param revisions whether the keys have revision and writer
     *  @param ownerPeerId counts as the writer in deltas that do not name one
     *  @param changed the keys that changed are added to it
     *  @return false when the body is not well-formed or names a key that is not known here (its definition is still on the
     *          way). The delta must not be acknowledged then; keys read before that point keep their new values.
     */
    virtual bool ReadChanges( CDRNWireReader& reader                ,
                              TDRNGridFormat format                 ,
                              UInt32 deltaSequence                  ,
                              bool reliable                         ,
                              TDRNGridRevisions revisions           ,
                              UInt32 ownerPeerId                    ,
                              GUCEF::vector< UInt32 >& changed      ) = 0;

    private:

    CIDRNGridStore( const CIDRNGridStore& src );
    CIDRNGridStore& operator=( const CIDRNGridStore& src );
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CIDRNGridStore, MT::CMutex > CIDRNGridStorePtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CIDRNGRIDSTORE_H ? */
