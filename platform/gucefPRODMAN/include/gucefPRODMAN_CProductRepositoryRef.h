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

#ifndef GUCEF_PRODMAN_CPRODUCTREPOSITORYREF_H
#define GUCEF_PRODMAN_CPRODUCTREPOSITORYREF_H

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
 *  A release repository that holds a product, as the catalogue refers to it: an id, the VFS path prefix of the release view the update engine reads from (the "source" of an update target), and optionally the URI
 *  the repository is mounted from. Which repositories a player's machine really mounts is the application's decision (see CIRepositorySelector); the reference tells where a product can be had.
 *
 *  The configuration form: { "id": "main", "source": "repos/main/mygame", "uri": "https://cdn.example/releases/mygame/channels/live.json", "priority": 0 }
 */
class GUCEF_PRODMAN_PUBLIC_CPP CProductRepositoryRef : public CORE::CIDataNodeSerializable
{
    public:

    CProductRepositoryRef( void );

    CProductRepositoryRef( const CProductRepositoryRef& src );

    virtual ~CProductRepositoryRef();

    CProductRepositoryRef& operator=( const CProductRepositoryRef& src );

    bool operator==( const CProductRepositoryRef& other ) const;

    bool operator!=( const CProductRepositoryRef& other ) const;

    /** The repository id, an identifier */
    void SetId( const CORE::CString& value );

    const CORE::CString& GetId( void ) const;

    /** The VFS path prefix of the release view of the product */
    void SetSource( const CORE::CString& value );

    const CORE::CString& GetSource( void ) const;

    /** Where the release view is mounted from; empty when the application mounts it */
    void SetUri( const CORE::CString& value );

    const CORE::CString& GetUri( void ) const;

    /** The lower the number the sooner the repository is tried */
    void SetPriority( UInt32 value );

    UInt32 GetPriority( void ) const;

    /** Adds what is wrong to the problems, each prefixed with 'where' */
    void Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_id;
    CORE::CString m_source;
    CORE::CString m_uri;
    UInt32 m_priority;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CPRODUCTREPOSITORYREF_H ? */
