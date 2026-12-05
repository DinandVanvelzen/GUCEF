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

#ifndef GUCEF_PRODMANGUI_CPRODUCTACTIONEVENTDATA_H
#define GUCEF_PRODMANGUI_CPRODUCTACTIONEVENTDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CICLONEABLE_H
#include "CICloneable.h"
#define GUCEF_CORE_CICLONEABLE_H
#endif /* GUCEF_CORE_CICLONEABLE_H ? */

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
 *  What the events of the product forms carry about an action: the product, the action of the button and, for
 *  an action that the action sink refused, why. It is a plain value that is cloned with the event.
 */
class GUCEF_PRODMANGUI_PUBLIC_CPP CProductActionEventData : public CORE::CICloneable
{
    public:

    CProductActionEventData( void );

    CProductActionEventData( const CORE::CString& productId, PRODMAN::CProductStatus::TProductAction action, const CORE::CString& reason = CORE::CString::Empty );

    CProductActionEventData( const CProductActionEventData& src );

    virtual ~CProductActionEventData() GUCEF_VIRTUAL_OVERRIDE;

    CProductActionEventData& operator=( const CProductActionEventData& src );

    const CORE::CString& GetProductId( void ) const;

    PRODMAN::CProductStatus::TProductAction GetAction( void ) const;

    /** Empty for an action that was carried out; the reason of the refusal for an action the sink refused */
    const CORE::CString& GetReason( void ) const;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const char* GetCloneableTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name GetCloneableTypeName() says, see CORE::CICloneable::CloneableAs() */
    static const char* CloneableTypeName( void );

    private:

    CORE::CString m_productId;
    PRODMAN::CProductStatus::TProductAction m_action;
    CORE::CString m_reason;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANGUI_CPRODUCTACTIONEVENTDATA_H ? */
