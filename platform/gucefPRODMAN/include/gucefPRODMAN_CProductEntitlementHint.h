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

#ifndef GUCEF_PRODMAN_CPRODUCTENTITLEMENTHINT_H
#define GUCEF_PRODMAN_CPRODUCTENTITLEMENTHINT_H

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
 *  What the catalogue says about the right to a product, as a hint to an entitlement provider (CIEntitlementProvider): the key the provider knows the product by (empty: the product id), whether a right is
 *  needed at all (a free product needs none), and whether the product can be bought. The catalogue cannot grant a right: the provider decides.
 *
 *  The configuration form: { "key": "mygame-dlc1", "required": true, "purchasable": true }
 */
class GUCEF_PRODMAN_PUBLIC_CPP CProductEntitlementHint : public CORE::CIDataNodeSerializable
{
    public:

    CProductEntitlementHint( void );

    CProductEntitlementHint( const CProductEntitlementHint& src );

    virtual ~CProductEntitlementHint();

    CProductEntitlementHint& operator=( const CProductEntitlementHint& src );

    bool operator==( const CProductEntitlementHint& other ) const;

    bool operator!=( const CProductEntitlementHint& other ) const;

    /** The entitlement key; empty for the id of the product */
    void SetKey( const CORE::CString& value );

    const CORE::CString& GetKey( void ) const;

    /** The product can only be installed with an entitlement */
    void SetRequired( bool value );

    bool GetRequired( void ) const;

    /** The product can be bought, so a missing entitlement shows a Buy action and not a locked product */
    void SetPurchasable( bool value );

    bool GetPurchasable( void ) const;

    /** Adds what is wrong to the problems, each prefixed with 'where' */
    void Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_key;
    bool m_required;
    bool m_purchasable;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CPRODUCTENTITLEMENTHINT_H ? */
