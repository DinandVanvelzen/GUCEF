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

#ifndef GUCEF_PRODMANGUI_CPRODUCTMANAGERACTIONSINK_H
#define GUCEF_PRODMANGUI_CPRODUCTMANAGERACTIONSINK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CPRODUCTMANAGER_H
#include "gucefPRODMAN_CProductManager.h"
#define GUCEF_PRODMAN_CPRODUCTMANAGER_H
#endif /* GUCEF_PRODMAN_CPRODUCTMANAGER_H ? */

#ifndef GUCEF_PRODMANGUI_CIPRODUCTACTIONSINK_H
#include "gucefPRODMANGUI_CIProductActionSink.h"
#define GUCEF_PRODMANGUI_CIPRODUCTACTIONSINK_H
#endif /* GUCEF_PRODMANGUI_CIPRODUCTACTIONSINK_H ? */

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
 *  The action sink that calls the product manager: Install(), UpdateProduct(), Play(), Pause(), Resume(), Retry(),
 *  Repair() and Buy(), each with the reason the manager gives when it refuses. The manager is not owned and has to
 *  outlive the sink or be taken away with SetManager( NULL ).
 *
 *  Install() is asked with the default channel and the default install location of the product: an application that
 *  asks the player for them derives a sink, asks, and calls the manager itself. An address that the manager hands back
 *  (the store page of a purchase, the store URI of a launch plan) is passed to OpenUri(), which opens http and https
 *  addresses in the browser of the system and refuses the rest; a store that has its own scheme overrides it.
 */
class GUCEF_PRODMANGUI_PUBLIC_CPP CProductManagerActionSink : public CIProductActionSink
{
    public:

    CProductManagerActionSink( void );

    explicit CProductManagerActionSink( PRODMAN::CProductManager* manager );

    virtual ~CProductManagerActionSink() GUCEF_VIRTUAL_OVERRIDE;

    void SetManager( PRODMAN::CProductManager* manager );

    PRODMAN::CProductManager* GetManager( void ) const;

    virtual bool Invoke( const CORE::CString& productId, PRODMAN::CProductStatus::TProductAction action, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    /** Shows the folder in the file manager of the system (CORE::ShowPathInFileManager()); an empty folder is refused */
    virtual bool OpenFolder( const CORE::CString& productId, const CORE::CString& folder, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    protected:

    /** Opens an address that the manager handed back; the default opens http and https addresses with the browser of the system */
    virtual bool OpenUri( const CORE::CString& uri, CORE::CString& reason );

    private:

    CProductManagerActionSink( const CProductManagerActionSink& src );              /**< not implemented */
    CProductManagerActionSink& operator=( const CProductManagerActionSink& src );   /**< not implemented */

    PRODMAN::CProductManager* m_manager;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANGUI_CPRODUCTMANAGERACTIONSINK_H ? */
