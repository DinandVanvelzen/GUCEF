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

#ifndef GUCEF_PRODMAN_CCONTENTSELECTIONREQUEST_H
#define GUCEF_PRODMAN_CCONTENTSELECTIONREQUEST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PRODMAN_MACROS_H
#include "gucefPRODMAN_macros.h"
#define GUCEF_PRODMAN_MACROS_H
#endif /* GUCEF_PRODMAN_MACROS_H ? */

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
 *  What the content feed is asked for when it selects the news (CIContentFeed::GetNews() and CContentSelector): the time, the store the application runs under, the language and its fallback, the product the
 *  player is looking at and the data saving mode. The store is the one the install is managed by ("direct" when none): the store filter of the pack is applied with it, so a build under a store never gets the news
 *  and links of other stores (gucefPRODMAN design section 6.4).
 */
class GUCEF_PRODMAN_PUBLIC_CPP CContentSelectionRequest : public CORE::CIDataNodeSerializable
{
    public:

    CContentSelectionRequest( void );

    CContentSelectionRequest( const CContentSelectionRequest& src );

    virtual ~CContentSelectionRequest();

    CContentSelectionRequest& operator=( const CContentSelectionRequest& src );

    bool operator==( const CContentSelectionRequest& other ) const;

    bool operator!=( const CContentSelectionRequest& other ) const;

    /** The time the news must be valid at, milliseconds since 1970 UTC */
    void SetNowUtc( UInt64 value );

    UInt64 GetNowUtc( void ) const;

    /** The id of the store of the application: "direct", or the id of a store integration */
    void SetStore( const CORE::CString& value );

    const CORE::CString& GetStore( void ) const;

    /** The language tag the texts are wanted in */
    void SetLanguage( const CORE::CString& value );

    const CORE::CString& GetLanguage( void ) const;

    /** The language tag used when a text has none in the wanted language */
    void SetFallbackLanguage( const CORE::CString& value );

    const CORE::CString& GetFallbackLanguage( void ) const;

    /** Only the news for this product; empty for the news of every product */
    void SetProductId( const CORE::CString& value );

    const CORE::CString& GetProductId( void ) const;

    /** Data saving: images are left out unless the item has a thumbnail */
    void SetReducedData( bool value );

    bool GetReducedData( void ) const;

    /** The most items to return; 0 for all */
    void SetMaxItems( UInt32 value );

    UInt32 GetMaxItems( void ) const;

    /** Adds what is wrong to the problems, each prefixed with 'where' */
    void Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    UInt64 m_nowUtc;
    CORE::CString m_store;
    CORE::CString m_language;
    CORE::CString m_fallbackLanguage;
    CORE::CString m_productId;
    bool m_reducedData;
    UInt32 m_maxItems;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CCONTENTSELECTIONREQUEST_H ? */
