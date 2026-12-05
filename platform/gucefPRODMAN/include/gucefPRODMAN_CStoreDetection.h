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

#ifndef GUCEF_PRODMAN_CSTOREDETECTION_H
#define GUCEF_PRODMAN_CSTOREDETECTION_H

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
 *  What a store integration found out about an install (CIStoreIntegration::Detect()): whether the store owns it, under which application id, which components the store verifies and updates (empty: the
 *  components the catalogue marks as store-owned), whether the store started the program that manages the install (the product is then started as a child process of it), and a sentence for the log.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CStoreDetection : public CORE::CIDataNodeSerializable
{
    public:

    CStoreDetection( void );

    CStoreDetection( const CStoreDetection& src );

    virtual ~CStoreDetection();

    CStoreDetection& operator=( const CStoreDetection& src );

    bool operator==( const CStoreDetection& other ) const;

    bool operator!=( const CStoreDetection& other ) const;

    /** The install is owned by the store: store-owned components are never written */
    void SetManaged( bool value );

    bool GetManaged( void ) const;

    /** The id of the integration that recognised the install */
    void SetStoreId( const CORE::CString& value );

    const CORE::CString& GetStoreId( void ) const;

    /** The identity of the product in the store */
    void SetApplicationId( const CORE::CString& value );

    const CORE::CString& GetApplicationId( void ) const;

    /** The components the store verifies and updates */
    void SetOwnedComponents( const CORE::CString::StringVector& value );

    const CORE::CString::StringVector& GetOwnedComponents( void ) const;

    /** The store started the program that manages the install: starting the product goes as a child process with the arguments passed through */
    void SetStartedByStore( bool value );

    bool GetStartedByStore( void ) const;

    /** What the detection saw, for the log */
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

    bool m_managed;
    CORE::CString m_storeId;
    CORE::CString m_applicationId;
    CORE::CString::StringVector m_ownedComponents;
    bool m_startedByStore;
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

#endif /* GUCEF_PRODMAN_CSTOREDETECTION_H ? */
