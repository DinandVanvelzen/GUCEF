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

#ifndef GUCEF_PRODMAN_CPRODUCTCATALOGUE_H
#define GUCEF_PRODMAN_CPRODUCTCATALOGUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CPRODUCTDEFINITION_H
#include "gucefPRODMAN_CProductDefinition.h"
#define GUCEF_PRODMAN_CPRODUCTDEFINITION_H
#endif /* GUCEF_PRODMAN_CPRODUCTDEFINITION_H ? */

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
 *  The product catalogue (gucefPRODMAN design section 3.1): the signed document, of the kind "catalogue" of
 *  gucefPATCHER, that lists the products a publisher offers. It lives at the root of a release repository
 *  (PATCHER::CRepositoryLayout::GetCataloguePath(), "catalogue.json" with "catalogue.json.sig") and is verified with
 *  the trusted keys like the pointers and manifests of the releases.
 *
 *  Products are CProductDefinition. The catalogue knows how they relate: a child product (expansion, modification,
 *  plug-in, add-on) names its parent; the queries answer the children, descendants, ancestors, roots, the product that
 *  holds the launch plan and the order products are installed in (parents first). Validate() refuses a catalogue with
 *  duplicate ids, a parent that is not in the catalogue, a cycle in a parent chain (the problem names it
 *  "a -> b -> a"), a chain deeper than CProductDocumentRules::MaxParentDepth and every problem of a product itself.
 *
 *  The sequence only rises with each publication: a client that has accepted a sequence refuses a lower one (a
 *  catalogue is a rollback target for an attacker otherwise). An expiry, when set, ends the validity of the document.
 *
 *  The configuration form:
 *
 *    { "format": "gucef-prodman-catalogue-v1", "name": "Publisher", "sequence": "3", "createdUtc": "1767225600000",
 *      "expiresUtc": "0", "products": [ { ... CProductDefinition ... } ] }
 *
 *  Numbers are written as decimal text, which every data store codec keeps exact.
 *
 *  Plain data, no locks: share a copy, or guard it.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CProductCatalogue : public CORE::CIDataNodeSerializable
{
    public:

    static const CORE::CString FormatName;          /**< "gucef-prodman-catalogue-v1" */

    CProductCatalogue( void );

    CProductCatalogue( const CProductCatalogue& src );

    virtual ~CProductCatalogue();

    CProductCatalogue& operator=( const CProductCatalogue& src );

    bool operator==( const CProductCatalogue& other ) const;

    /** The path of the catalogue in a repository: the one of PATCHER::CRepositoryLayout */
    static CORE::CString GetDefaultPath( void );

    /** The name of the publisher or the catalogue, shown in the launcher */
    void SetName( const CORE::CString& name );

    const CORE::CString& GetName( void ) const;

    /** The publication number, at least 1 and rising with every publication */
    void SetSequence( UInt64 sequence );

    UInt64 GetSequence( void ) const;

    void SetCreatedUtc( UInt64 createdUtc );

    UInt64 GetCreatedUtc( void ) const;

    /** Milliseconds since 1970 UTC the document is valid until; 0 for no expiry */
    void SetExpiresUtc( UInt64 expiresUtc );

    UInt64 GetExpiresUtc( void ) const;

    bool IsExpiredAt( UInt64 utcMs ) const;

    /** Adds the product; false (and nothing changes) when a product with the same id is in the catalogue */
    bool AddProduct( const CProductDefinition& product );

    /** Removes the product only, its children stay and become an unknown parent problem of Validate() */
    bool RemoveProduct( const CORE::CString& productId );

    void Clear( void );

    UInt32 GetProductCount( void ) const;

    /** The product at the index in the order of the catalogue */
    const CProductDefinition& GetProduct( UInt32 index ) const;

    const TProductDefinitionVector& GetProducts( void ) const;

    /** The product of the id, GUCEF_NULL when there is none */
    const CProductDefinition* FindProduct( const CORE::CString& productId ) const;

    bool HasProduct( const CORE::CString& productId ) const;

    /** The ids of the products that name the product as their parent, in the order of the catalogue */
    void GetChildren( const CORE::CString& productId, CORE::CString::StringVector& childIds ) const;

    /** The ids of the products without a parent, in the order of the catalogue */
    void GetRootProducts( CORE::CString::StringVector& rootIds ) const;

    /** The children, their children and so on, each parent before its children */
    void GetDescendants( const CORE::CString& productId, CORE::CString::StringVector& descendantIds ) const;

    /** The parent, its parent and so on, nearest first; stops at an unknown parent and at a cycle */
    void GetAncestors( const CORE::CString& productId, CORE::CString::StringVector& ancestorIds ) const;

    /** The product at the top of the chain of parents, the product itself when it has none; empty for an unknown product */
    CORE::CString GetRootOf( const CORE::CString& productId ) const;

    /** Whether the ancestor is the parent of the product or the parent of its parent and so on */
    bool IsDescendantOf( const CORE::CString& productId, const CORE::CString& ancestorId ) const;

    /** The ids in the order products are installed in: the root of the chain first and the product last */
    void GetInstallOrder( const CORE::CString& productId, CORE::CString::StringVector& orderedIds ) const;

    /** The product itself or its nearest ancestor that has a launch plan; GUCEF_NULL when none has */
    const CProductDefinition* FindLaunchProduct( const CORE::CString& productId ) const;

    /**
     *  Adds every problem of the document to the problems: format, sequence, times, the products one by one, duplicate
     *  ids, unknown parents, cycles and too deep chains
     */
    void Validate( CORE::CString::StringVector& problems ) const;

    /** Validate() without the list: whether the catalogue is sound, and the first problems as the reason when not */
    bool IsValid( CORE::CString& reason ) const;

    /**
     *  Verifies the signature, reads and validates the catalogue at a path of the VFS (and its .sig beside it). The
     *  status is LOAD_INVALID when it is signed correctly but breaks a rule (the detail lists the problems), and
     *  LOAD_NOT_VERIFIED when the catalogue has expired at the time given. The catalogue is only changed on LOAD_OK
     */
    CProductDocumentLoader::TLoadStatus LoadFromVfs( VFS::CVFS& vfs                         ,
                                        const CORE::CString& vfsPath           ,
                                        const PATCHER::CTrustedKeySet& keys    ,
                                        UInt64 atUtc                           ,
                                        CORE::CString& detail                  ,
                                        const CORE::CString& codecName = CProductDocumentLoader::DefaultCodec );

    /** LoadFromVfs() for a URI */
    CProductDocumentLoader::TLoadStatus LoadFromUri( const CORE::CString& uri               ,
                                        const PATCHER::CTrustedKeySet& keys    ,
                                        UInt64 atUtc                           ,
                                        CORE::CString& detail                  ,
                                        const CORE::CString& codecName = CProductDocumentLoader::DefaultCodec );

    /** LoadFromVfs() for bytes and the bytes of their signature file */
    CProductDocumentLoader::TLoadStatus LoadFromBytes( const CORE::CDynamicBuffer& documentBytes   ,
                                          const CORE::CDynamicBuffer* signatureFile   ,
                                          const PATCHER::CTrustedKeySet& keys         ,
                                          UInt64 atUtc                                ,
                                          CORE::CString& detail                       ,
                                          const CORE::CString& codecName = CProductDocumentLoader::DefaultCodec );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CProductDocumentLoader::TLoadStatus Accept( CProductDocumentLoader::TLoadStatus status, CProductCatalogue& loaded, UInt64 atUtc, CORE::CString& detail );

    CORE::CString m_name;
    UInt64 m_sequence;
    UInt64 m_createdUtc;
    UInt64 m_expiresUtc;
    TProductDefinitionVector m_products;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CPRODUCTCATALOGUE_H ? */
