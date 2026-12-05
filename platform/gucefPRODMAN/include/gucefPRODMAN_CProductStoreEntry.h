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

#ifndef GUCEF_PRODMAN_CPRODUCTSTOREENTRY_H
#define GUCEF_PRODMAN_CPRODUCTSTOREENTRY_H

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
 *  A store that sells a product and the product's identity there: the store id (the id of a store integration provider such as "direct") and the application id the store knows the product by (opaque text,
 *  for example a numeric application id or an application name).
 *
 *  The configuration form: { "store": "somestore", "applicationId": "12345", "pageUrl": "https://shop.example/12345" }
 */
class GUCEF_PRODMAN_PUBLIC_CPP CProductStoreEntry : public CORE::CIDataNodeSerializable
{
    public:

    CProductStoreEntry( void );

    CProductStoreEntry( const CProductStoreEntry& src );

    virtual ~CProductStoreEntry();

    CProductStoreEntry& operator=( const CProductStoreEntry& src );

    bool operator==( const CProductStoreEntry& other ) const;

    bool operator!=( const CProductStoreEntry& other ) const;

    /** The id of the store, an identifier */
    void SetStoreId( const CORE::CString& value );

    const CORE::CString& GetStoreId( void ) const;

    /** The identity of the product in the store, opaque */
    void SetApplicationId( const CORE::CString& value );

    const CORE::CString& GetApplicationId( void ) const;

    /** The web page of the product in the store, shown by the news action "open store page"; empty for none */
    void SetPageUrl( const CORE::CString& value );

    const CORE::CString& GetPageUrl( void ) const;

    /** Adds what is wrong to the problems, each prefixed with 'where' */
    void Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_storeId;
    CORE::CString m_applicationId;
    CORE::CString m_pageUrl;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CPRODUCTSTOREENTRY_H ? */
