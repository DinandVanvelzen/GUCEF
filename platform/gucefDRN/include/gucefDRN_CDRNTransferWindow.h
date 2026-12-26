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

#ifndef GUCEF_DRN_CDRNTRANSFERWINDOW_H
#define GUCEF_DRN_CDRNTRANSFERWINDOW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_ETYPES_H
#include "gucefDRN_ETypes.h"
#define GUCEF_DRN_ETYPES_H
#endif /* GUCEF_DRN_ETYPES_H ? */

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

class CDRNPeerLink;

/**
 *  Whether a bulk transfer queues another chunk on a link.
 *
 *  A link that controls its rate says how many bytes are worth keeping on it (CDRNPeerLink::GetFileAllowance()): chunks are
 *  added until so much is kept, all transfers over the link and the messages beside them together. One that does not gets a
 *  fixed, small number of packets, since more would flood a slow line. A derived class can report another allowance, see
 *  CDRNBulkTransferManager::SetTransferWindow(). The limits a peer sets on what it receives are kept by the link.
 */
class GUCEF_DRN_EXPORT_CPP CDRNTransferWindow
{
    public:

    /** Packets that are not acknowledged on a datagram link that reports no allowance */
    static const UInt32 PacketsWithoutAllowance = 64;

    /** Bytes waiting to be sent on a link that reports no allowance: streams have no acknowledgements */
    static const UInt32 BacklogWithoutAllowance = 1024 * 1024;

    /** @param allowance as GetFileAllowance() gave it */
    static bool HasRoom( const CDRNPeerLink& link, UInt64 allowance );

    CDRNTransferWindow( void );
    virtual ~CDRNTransferWindow();

    /** Bytes that are worth keeping on the link, 0 = it reports none. Called under the lock of the node, must not block */
    virtual UInt64 GetFileAllowance( const CDRNPeerLink& link ) const;

    private:

    CDRNTransferWindow( const CDRNTransferWindow& src );             /**< not implemented */
    CDRNTransferWindow& operator=( const CDRNTransferWindow& src );  /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNTRANSFERWINDOW_H ? */
