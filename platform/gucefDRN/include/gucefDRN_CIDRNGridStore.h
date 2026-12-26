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

    /** The key loses its value; subscribers are told that it was removed. @return false when the index is unknown */
    virtual bool RemoveValue( UInt32 index, UInt32 writer ) = 0;

    /** @return false when the key has no value: never written, removed or not visible */
    virtual bool GetValue( UInt32 index, CORE::CVariant& value ) const = 0;

    virtual bool HasValue( UInt32 index ) const = 0;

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
     *  @param maxBytes for the body. One key that is larger by itself goes alone: the link splits the message
     *  @return the number of keys written, 0 = nothing was written
     */
    virtual UInt32 WriteChanges( UInt32 subscriber, UInt64 now, UInt32 deltaSequence, bool reliable, UInt32 maxBytes, CDRNWireWriter& writer ) = 0;

    /**
     *  What became of a delta, once each. A reliable one, and one that nobody acknowledges, counts as arrived when it is
     *  sent. Of one that is lost, the keys whose change the subscriber still does not have go again, with their newest value.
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

    /**
     *  Takes the body of a delta. A key changes only by a delta newer than the one that brought its value, and a reliable
     *  key only by a reliable delta.
     *
     *  @param format as the publisher wrote it
     *  @param snapshot the delta is part of the whole state: it counts for every key, whatever came before
     *  @param ownerPeerId counts as the writer in deltas that do not name one
     *  @param changed the keys that changed are added to it
     *  @return false when the body is not well-formed or names a key that is not known here (its definition is still on the
     *          way). The delta must not be acknowledged then; keys read before that point keep their new values.
     */
    virtual bool ReadChanges( CDRNWireReader& reader                ,
                              TDRNGridFormat format                 ,
                              UInt32 deltaSequence                  ,
                              bool reliable                         ,
                              bool snapshot                         ,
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
