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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_DRN_CDRNBULKTRANSFER_H
#include "gucefDRN_CDRNBulkTransfer.h"
#define GUCEF_DRN_CDRNBULKTRANSFER_H
#endif /* GUCEF_DRN_CDRNBULKTRANSFER_H ? */

#ifndef GUCEF_DRN_CDRNTRANSFERWINDOW_H
#include "gucefDRN_CDRNTransferWindow.h"
#define GUCEF_DRN_CDRNTRANSFERWINDOW_H
#endif /* GUCEF_DRN_CDRNTRANSFERWINDOW_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

const UInt32 CDRNTransferWindow::ChunksWithoutAllowance;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CDRNTransferWindow::GetMaxUnackedChunks( UInt64 sendAllowance )
{GUCEF_TRACE;

    if ( 0 == sendAllowance )
        return ChunksWithoutAllowance;
    const UInt64 chunks = sendAllowance / CDRNBulkTransfer::ChunkSize;
    if ( chunks < 1 )
        return 1;
    return chunks > DRN_RELIABLE_LANE_WINDOW ? DRN_RELIABLE_LANE_WINDOW : (UInt32) chunks;
}

/*-------------------------------------------------------------------------*/

CDRNTransferWindow::CDRNTransferWindow( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNTransferWindow::~CDRNTransferWindow()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt64
CDRNTransferWindow::GetSendAllowance( const CDRNPeerLink& /* link */ ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
