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

#ifndef GUCEF_PRODMAN_CSTOREINFO_H
#define GUCEF_PRODMAN_CSTOREINFO_H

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
 *  What a store integration says about its store, for display: the id and name of the store, the user who is signed in there, whether the store client is there and whether it runs.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CStoreInfo : public CORE::CIDataNodeSerializable
{
    public:

    CStoreInfo( void );

    CStoreInfo( const CStoreInfo& src );

    virtual ~CStoreInfo();

    CStoreInfo& operator=( const CStoreInfo& src );

    bool operator==( const CStoreInfo& other ) const;

    bool operator!=( const CStoreInfo& other ) const;

    /** The id of the integration */
    void SetStoreId( const CORE::CString& value );

    const CORE::CString& GetStoreId( void ) const;

    /** The name of the store */
    void SetDisplayName( const CORE::CString& value );

    const CORE::CString& GetDisplayName( void ) const;

    /** The user who is signed in to the store; empty when unknown */
    void SetUserName( const CORE::CString& value );

    const CORE::CString& GetUserName( void ) const;

    /** The store client is there (installed, reachable) */
    void SetAvailable( bool value );

    bool GetAvailable( void ) const;

    /** The store client runs */
    void SetRunning( bool value );

    bool GetRunning( void ) const;

    /** A sentence for the display */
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

    CORE::CString m_storeId;
    CORE::CString m_displayName;
    CORE::CString m_userName;
    bool m_available;
    bool m_running;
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

#endif /* GUCEF_PRODMAN_CSTOREINFO_H ? */
