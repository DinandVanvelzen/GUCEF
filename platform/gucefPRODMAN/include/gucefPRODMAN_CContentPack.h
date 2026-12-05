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

#ifndef GUCEF_PRODMAN_CCONTENTPACK_H
#define GUCEF_PRODMAN_CCONTENTPACK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_PRODMAN_CCONTENTPRODUCTART_H
#include "gucefPRODMAN_CContentProductArt.h"
#define GUCEF_PRODMAN_CCONTENTPRODUCTART_H
#endif /* GUCEF_PRODMAN_CCONTENTPRODUCTART_H ? */

#ifndef GUCEF_PRODMAN_CNEWSITEM_H
#include "gucefPRODMAN_CNewsItem.h"
#define GUCEF_PRODMAN_CNEWSITEM_H
#endif /* GUCEF_PRODMAN_CNEWSITEM_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDOCUMENTLOADER_H
#include "gucefPRODMAN_CProductDocumentLoader.h"
#define GUCEF_PRODMAN_CPRODUCTDOCUMENTLOADER_H
#endif /* GUCEF_PRODMAN_CPRODUCTDOCUMENTLOADER_H ? */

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
 *  The art and news pack of a launcher (gucefPRODMAN design section 5): "launcher-content.json", a signed document of
 *  the kind "content" of gucefPATCHER that a launcher-owned component of a product carries. It holds, per product, the
 *  hero images per aspect ratio with focal point and safe area, the logo, the icon and the accent colour
 *  (CContentProductArt), and the news items (CNewsItem). The images are files below the art mount the pack is mounted
 *  at; the GUI loads them from VFS paths.
 *
 *  The pack is data: a new pack needs no new launcher. Validate() refuses a pack with a news item or a product that
 *  breaks a rule, an action outside the fixed set of CNewsAction, and duplicate ids. The sequence rises with each
 *  publication and an expiry, when set, ends the pack's validity. The schema version says how the document is laid
 *  out: a pack of a newer schema than this code knows is refused, not guessed at.
 *
 *  The configuration form:
 *
 *    { "format": "gucef-prodman-content-v1", "schemaVersion": 1, "sequence": "7", "createdUtc": "1767225600000", "expiresUtc": "0",
 *      "products": [ { ... CContentProductArt ... } ], "news": [ { ... CNewsItem ... } ] }
 *
 *  Plain data, no locks.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CContentPack : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString FormatName;          /**< "gucef-prodman-content-v1" */
    static const CORE::CString DefaultFileName;     /**< "launcher-content.json" */
    static const UInt32 CurrentSchemaVersion = 1;

    typedef CORE::CTSharedPtr< CContentPack, MT::CMutex > TSharedPtr;

    CContentPack( void );

    CContentPack( const CContentPack& src );

    virtual ~CContentPack();

    CContentPack& operator=( const CContentPack& src );

    bool operator==( const CContentPack& other ) const;

    void SetSchemaVersion( UInt32 schemaVersion );

    UInt32 GetSchemaVersion( void ) const;

    void SetSequence( UInt64 sequence );

    UInt64 GetSequence( void ) const;

    void SetCreatedUtc( UInt64 createdUtc );

    UInt64 GetCreatedUtc( void ) const;

    /** Milliseconds since 1970 UTC the pack is valid until; 0 for no expiry */
    void SetExpiresUtc( UInt64 expiresUtc );

    UInt64 GetExpiresUtc( void ) const;

    bool IsExpiredAt( UInt64 utcMs ) const;

    /** Adds the art of a product; false when the pack has the product's art already */
    bool AddProductArt( const CContentProductArt& art );

    const CContentProductArt::TVector& GetProducts( void ) const;

    /** The art of the product, GUCEF_NULL for none */
    const CContentProductArt* FindProductArt( const CORE::CString& productId ) const;

    /** Adds the news item; false when the pack has an item with the id already */
    bool AddNewsItem( const CNewsItem& item );

    const CNewsItem::TVector& GetNews( void ) const;

    const CNewsItem* FindNewsItem( const CORE::CString& itemId ) const;

    /** Whether the pack holds nothing: no art, no news (the plain pack, the last fallback) */
    bool IsEmpty( void ) const;

    void Validate( CORE::CString::StringVector& problems ) const;

    bool IsValid( CORE::CString& reason ) const;

    /**
     *  Verifies the signature (kind "content"), reads and validates the pack at a path of the VFS and the .sig beside
     *  it. LOAD_INVALID when it is signed correctly but breaks a rule, LOAD_NOT_VERIFIED when it expired at the time
     *  given or has a newer schema than this code reads. The pack is only changed on LOAD_OK
     */
    CProductDocumentLoader::TLoadStatus LoadFromVfs( VFS::CVFS& vfs, const CORE::CString& vfsPath, const PATCHER::CTrustedKeySet& keys, UInt64 atUtc, CORE::CString& detail,
                                                     const CORE::CString& codecName = CProductDocumentLoader::DefaultCodec );

    CProductDocumentLoader::TLoadStatus LoadFromUri( const CORE::CString& uri, const PATCHER::CTrustedKeySet& keys, UInt64 atUtc, CORE::CString& detail,
                                                     const CORE::CString& codecName = CProductDocumentLoader::DefaultCodec );

    CProductDocumentLoader::TLoadStatus LoadFromBytes( const CORE::CDynamicBuffer& documentBytes, const CORE::CDynamicBuffer* signatureFile, const PATCHER::CTrustedKeySet& keys,
                                                       UInt64 atUtc, CORE::CString& detail, const CORE::CString& codecName = CProductDocumentLoader::DefaultCodec );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CProductDocumentLoader::TLoadStatus Accept( CProductDocumentLoader::TLoadStatus status, CContentPack& loaded, UInt64 atUtc, CORE::CString& detail );

    UInt32 m_schemaVersion;
    UInt64 m_sequence;
    UInt64 m_createdUtc;
    UInt64 m_expiresUtc;
    CContentProductArt::TVector m_products;
    CNewsItem::TVector m_news;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CCONTENTPACK_H ? */
