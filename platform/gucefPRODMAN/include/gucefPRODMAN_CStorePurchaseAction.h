/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CSTOREPURCHASEACTION_H
#define GUCEF_PRODMAN_CSTOREPURCHASEACTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PRODUCTMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODUCTMAN_MACROS_H
#endif /* GUCEF_PRODUCTMAN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The Buy side of a store integration (CIStoreIntegration::GetPurchaseAction()): whether the product can be bought through this store and how it is shown: the price as text the store formats (opaque: no number,
 *  currency or tax is interpreted here), the label of the button and a sentence for a tooltip. The purchase itself is handed over with CIStoreIntegration::BeginPurchase().
 */
class GUCEF_PRODMAN_PUBLIC_CPP CStorePurchaseAction : public CORE::CIDataNodeSerializable
{
    public:

    CStorePurchaseAction( void );

    CStorePurchaseAction( const CStorePurchaseAction& src );

    virtual ~CStorePurchaseAction();

    CStorePurchaseAction& operator=( const CStorePurchaseAction& src );

    bool operator==( const CStorePurchaseAction& other ) const;

    bool operator!=( const CStorePurchaseAction& other ) const;

    /** The product can be bought through the store */
    void SetPurchasable( bool value );

    bool GetPurchasable( void ) const;

    /** The id of the integration */
    void SetStoreId( const CORE::CString& value );

    const CORE::CString& GetStoreId( void ) const;

    /** The price as the store shows it, opaque */
    void SetPriceText( const CORE::CString& value );

    const CORE::CString& GetPriceText( void ) const;

    /** The text of the button; empty for the default */
    void SetLabel( const CORE::CString& value );

    const CORE::CString& GetLabel( void ) const;

    /** Why the product cannot be bought, or what the purchase does */
    void SetDetail( const CORE::CString& value );

    const CORE::CString& GetDetail( void ) const;

    /** Adds what is wrong to the problems, each prefixed with 'where' */
    void Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    bool m_purchasable;
    CORE::CString m_storeId;
    CORE::CString m_priceText;
    CORE::CString m_label;
    CORE::CString m_detail;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CSTOREPURCHASEACTION_H ? */
