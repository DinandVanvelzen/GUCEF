/*
 *  gucefPRODMANGUI: GUCEF module providing the product forms of a launcher and updater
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

#ifndef GUCEF_PRODMANGUI_CIPRODUCTACTIONSINK_H
#define GUCEF_PRODMANGUI_CIPRODUCTACTIONSINK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTSTATUS_H
#include "gucefPRODMAN_CProductStatus.h"
#define GUCEF_PRODMAN_CPRODUCTSTATUS_H
#endif /* GUCEF_PRODMAN_CPRODUCTSTATUS_H ? */

#ifndef GUCEF_PRODMANGUI_MACROS_H
#include "gucefPRODMANGUI_macros.h"
#define GUCEF_PRODMANGUI_MACROS_H
#endif /* GUCEF_PRODMANGUI_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANGUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Where the button of a product form sends what the player asked for. The default implementation
 *  (CProductManagerActionSink) calls the product manager; an application that wants to take part (ask for
 *  a confirmation first, count the click for telemetry, choose the install location, open the store page itself)
 *  gives the forms a sink of its own, which may call the product manager at the end or later.
 *
 *  The forms call the sink on the thread of the GUI, as part of the handling of a click or a key, so a sink does
 *  not block. A sink says false, with the reason, for an action it did not take; the form tells its observers.
 */
class GUCEF_PRODMANGUI_PUBLIC_CPP CIProductActionSink
{
    public:

    CIProductActionSink( void );

    virtual ~CIProductActionSink();

    /**
     *  Carries out the action of a product: Install, Update, Play, Pause, Resume, Retry, Repair or Buy.
     *
     *  @param reason   receives why the action was not taken, for a sink that says false
     */
    virtual bool Invoke( const CORE::CString& productId, PRODMAN::CProductStatus::TProductAction action, CORE::CString& reason ) = 0;

    /**
     *  Opens the folder of a product in the file manager of the system (the action "Open folder" of a queue entry).
     *  The default says false; CProductManagerActionSink shows the folder with CORE::ShowPathInFileManager(), and a sink
     *  of an application can do it its own way
     */
    virtual bool OpenFolder( const CORE::CString& productId, const CORE::CString& folder, CORE::CString& reason );

    private:

    CIProductActionSink( const CIProductActionSink& src );              /**< not implemented */
    CIProductActionSink& operator=( const CIProductActionSink& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANGUI_CIPRODUCTACTIONSINK_H ? */
