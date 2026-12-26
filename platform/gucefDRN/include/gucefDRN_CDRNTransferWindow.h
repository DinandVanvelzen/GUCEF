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
 *  How many chunks a bulk transfer may have under way, unacknowledged, on a link.
 *
 *  A link that reports how much it can have under way gets as many chunks as that holds. One that reports nothing has
 *  no control of its rate: it gets a fixed, small number, since more would flood a slow line. That is what this class
 *  reports of every link; a derived class reports what it knows of its links, see
 *  CDRNBulkTransferManager::SetTransferWindow(). The limits a peer sets on what it receives are kept by the link.
 */
class GUCEF_DRN_EXPORT_CPP CDRNTransferWindow
{
    public:

    /** Chunks under way on a link that reports no allowance */
    static const UInt32 ChunksWithoutAllowance = 64;

    /**
     *  @param sendAllowance bytes the link can have under way, 0 = it reports none
     *  @return chunks of CDRNBulkTransfer::ChunkSize bytes, at least 1 and at most what a reliable lane holds
     */
    static UInt32 GetMaxUnackedChunks( UInt64 sendAllowance );

    CDRNTransferWindow( void );
    virtual ~CDRNTransferWindow();

    /** Bytes the link can have under way, 0 = it reports none. Called under the lock of the node, must not block */
    virtual UInt64 GetSendAllowance( const CDRNPeerLink& link ) const;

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
