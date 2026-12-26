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

#ifndef GUCEF_DRN_CDRNPEERLINK_H
#include "gucefDRN_CDRNPeerLink.h"
#define GUCEF_DRN_CDRNPEERLINK_H
#endif /* GUCEF_DRN_CDRNPEERLINK_H ? */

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

const UInt32 CDRNTransferWindow::PacketsWithoutAllowance;
const UInt32 CDRNTransferWindow::BacklogWithoutAllowance;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CDRNTransferWindow::HasRoom( const CDRNPeerLink& link, UInt64 allowance )
{GUCEF_TRACE;

    if ( 0 != allowance )
        return link.GetKeptSendBytes() < allowance;
    return link.GetUnackedCount() < PacketsWithoutAllowance && link.GetSendBacklogBytes() < BacklogWithoutAllowance;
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
CDRNTransferWindow::GetFileAllowance( const CDRNPeerLink& link ) const
{GUCEF_TRACE;

    return link.GetFileAllowance();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
