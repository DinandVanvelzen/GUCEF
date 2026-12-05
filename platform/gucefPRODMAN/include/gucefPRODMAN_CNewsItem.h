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

#ifndef GUCEF_PRODMAN_CNEWSITEM_H
#define GUCEF_PRODMAN_CNEWSITEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CLOCALIZEDTEXT_H
#include "gucefPRODMAN_CLocalizedText.h"
#define GUCEF_PRODMAN_CLOCALIZEDTEXT_H
#endif /* GUCEF_PRODMAN_CLOCALIZEDTEXT_H ? */

#ifndef GUCEF_PRODMAN_CNEWSACTION_H
#include "gucefPRODMAN_CNewsAction.h"
#define GUCEF_PRODMAN_CNEWSACTION_H
#endif /* GUCEF_PRODMAN_CNEWSACTION_H ? */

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
 *  One news item of the content pack (gucefPRODMAN design section 5): an id, a title and a text per language, an
 *  image and a thumbnail (paths below the art mount), a priority, the window of time it is shown in (startUtc
 *  inclusive, endUtc exclusive, 0 for open ended), the products it is about and the stores it is shown under (empty:
 *  every product, every store), and the action chosen from the fixed set of CNewsAction.
 *
 *  The store filter is data, enforced by the content selector (CContentSelector) and not by launcher code: a rule
 *  change is a pack change.
 *
 *  The configuration form:
 *
 *    { "id": "launch-news", "title": { "default": "Out now", "de": "Jetzt erhaeltlich" }, "body": "Text", "image": "news/a.png",
 *      "thumbnail": "news/a-small.png", "priority": 10, "startUtc": "1767225600000", "endUtc": "0",
 *      "products": [ "mygame" ], "stores": [ "direct", "somestore" ], "action": { "kind": "select-product", "target": "mygame" } }
 */
class GUCEF_PRODMAN_PUBLIC_CPP CNewsItem : public CORE::CIDataNodeSerializable
{
    public:

    typedef GUCEF::vector< CNewsItem > TVector;

    CNewsItem( void );

    CNewsItem( const CNewsItem& src );

    virtual ~CNewsItem();

    CNewsItem& operator=( const CNewsItem& src );

    bool operator==( const CNewsItem& other ) const;

    void SetId( const CORE::CString& id );

    const CORE::CString& GetId( void ) const;

    void SetTitle( const CLocalizedText& title );

    const CLocalizedText& GetTitle( void ) const;

    void SetBody( const CLocalizedText& body );

    const CLocalizedText& GetBody( void ) const;

    void SetImagePath( const CORE::CString& imagePath );

    const CORE::CString& GetImagePath( void ) const;

    /** The small image shown instead of the image in the data saving mode; empty for none */
    void SetThumbnailPath( const CORE::CString& thumbnailPath );

    const CORE::CString& GetThumbnailPath( void ) const;

    /** The higher the number the more prominent the item */
    void SetPriority( UInt32 priority );

    UInt32 GetPriority( void ) const;

    void SetStartUtc( UInt64 startUtc );

    UInt64 GetStartUtc( void ) const;

    void SetEndUtc( UInt64 endUtc );

    UInt64 GetEndUtc( void ) const;

    /** The products the item is about; empty for all */
    void SetProductFilter( const CORE::CString::StringVector& products );

    const CORE::CString::StringVector& GetProductFilter( void ) const;

    /** The stores the item is shown under ("direct", or the id of a store integration); empty for all */
    void SetStoreFilter( const CORE::CString::StringVector& stores );

    const CORE::CString::StringVector& GetStoreFilter( void ) const;

    void SetAction( const CNewsAction& action );

    const CNewsAction& GetAction( void ) const;

    /** Whether the item is inside its window of time at the UTC time (milliseconds since 1970) */
    bool IsActiveAt( UInt64 utcMs ) const;

    /** Whether the product filter lets the product through; an empty filter, and an empty product id, let everything through */
    bool IsForProduct( const CORE::CString& productId ) const;

    /** Whether the store filter lets the store through; an empty filter lets everything through */
    bool IsForStore( const CORE::CString& storeId ) const;

    void Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    static bool ReadText( const CORE::CDataNode& node, const CORE::CString& name, const CORE::CDataNodeSerializableSettings& settings, CLocalizedText& text );

    CORE::CString m_id;
    CLocalizedText m_title;
    CLocalizedText m_body;
    CORE::CString m_imagePath;
    CORE::CString m_thumbnailPath;
    UInt32 m_priority;
    UInt64 m_startUtc;
    UInt64 m_endUtc;
    CORE::CString::StringVector m_productFilter;
    CORE::CString::StringVector m_storeFilter;
    CNewsAction m_action;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CNEWSITEM_H ? */
