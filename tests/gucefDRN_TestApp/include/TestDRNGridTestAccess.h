/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNGRIDTESTACCESS_H
#define GUCEF_DRN_TESTAPP_TESTDRNGRIDTESTACCESS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_CDRNDATAGRID_H
#include "gucefDRN_CDRNDataGrid.h"
#define GUCEF_DRN_CDRNDATAGRID_H
#endif /* GUCEF_DRN_CDRNDATAGRID_H ? */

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
 *  The friend of CDRNDataGrid that the tests use. Defined by the test application only.
 */
class CDRNDataGridTestAccess
{
    public:

    /** The DRN_FEATURE_* that the grid uses with a peer */
    static UInt32 GetLinkFeatures( const CDRNDataGrid& grid, UInt32 peerId ) { return grid.GetLinkFeatures( peerId ); }

    /** As if the bytes behind the item reference arrived from the member; 0 = from where the grid gets its deltas */
    static void Deliver( CDRNDataGrid& grid, UInt32 fromPeerId, UInt32 opcode, const void* data, UInt32 size )
    {
        CDRNWireReader reader( data, size );
        grid.OnItemMessage( 0 == fromPeerId ? grid.m_upstreamPeerId : fromPeerId, DRN_MSGCLASS_REPL, opcode, reader );
    }

    /** The message the grid sent last, with its item reference */
    static const UInt8* GetLastMessage( CDRNDataGrid& grid, UInt32& size )
    {
        size = grid.m_txWriter.GetOffset();
        return static_cast< const UInt8* >( grid.m_txBuffer.GetConstBufferPtr() );
    }

    /** What the grid would pass on, also before the reader sees it */
    static bool GetStoredValue( const CDRNDataGrid& grid, UInt32 index, CORE::CVariant& value ) { return grid.m_store->GetValue( index, value ); }
    static UInt32 GetSlotCount( const CDRNDataGrid& grid ) { return (UInt32) grid.m_slots.size(); }
    static CORE::TDataTableLogicalType GetStoreType( const CDRNDataGrid& grid ) { return grid.m_store->GetPlan().m_valueType; }
    static UInt32 GetBufferedBytes( const CDRNDataGrid& grid ) { return grid.m_bufferedBytes; }
    static UInt32 GetBufferedCount( const CDRNDataGrid& grid ) { return grid.m_bufferedCount; }
    static UInt32 GetHighestSequence( const CDRNDataGrid& grid ) { return grid.m_highestSeqSeen; }
    static UInt32 GetStartSequence( const CDRNDataGrid& grid ) { return grid.m_startSeq; }
    static bool IsNewestTaken( const CDRNDataGrid& grid, UInt32 sequence ) { return grid.m_ackWindow.HasAny() && sequence == grid.m_ackWindow.GetHighest(); }
    static bool HasLargeValue( const CDRNDataGrid& grid ) { return grid.m_hasLargeValue; }
    static bool IsReliableKey( const CDRNDataGrid& grid, UInt32 index ) { return grid.m_slots[ index ].reliableKey; }
    static bool HasLostPrecision( const CDRNDataGrid& grid ) { return grid.m_hasLostPrecision; }

    /** Values of members that were refused for their type since the last warning about them */
    static UInt32 GetRefusalCount( const CDRNDataGrid& grid ) { return grid.m_refusalCount; }

    /** As if another member told a new host of a key */
    static bool TakeHeldKey( CDRNDataGrid& grid, const CORE::CDynamicBuffer& data, UInt32 size, bool isWritten )
    {
        CDRNWireReader reader( data.GetConstBufferPtr(), size );
        return CDRNDataGrid::ReadHeldKey( reader, &grid, GUCEF_UINT64MAX, isWritten );
    }
    static UInt32 GetLastReliableSequence( const CDRNDataGrid& grid ) { return grid.m_lastReliableSeq; }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNGRIDTESTACCESS_H ? */
