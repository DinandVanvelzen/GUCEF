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

#ifndef GUCEF_PRODMAN_CPRODUCTDEFINITION_H
#define GUCEF_PRODMAN_CPRODUCTDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTINFO_H
#include "gucefPRODMAN_CProductInfo.h"
#define GUCEF_PRODMAN_CPRODUCTINFO_H
#endif /* GUCEF_PRODMAN_CPRODUCTINFO_H ? */

#ifndef GUCEF_PRODMAN_CLAUNCHDESCRIPTOR_H
#include "gucefPRODMAN_CLaunchDescriptor.h"
#define GUCEF_PRODMAN_CLAUNCHDESCRIPTOR_H
#endif /* GUCEF_PRODMAN_CLAUNCHDESCRIPTOR_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTCATALOGUECHANNEL_H
#include "gucefPRODMAN_CProductCatalogueChannel.h"
#define GUCEF_PRODMAN_CPRODUCTCATALOGUECHANNEL_H
#endif /* GUCEF_PRODMAN_CPRODUCTCATALOGUECHANNEL_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTCATALOGUECOMPONENT_H
#include "gucefPRODMAN_CProductCatalogueComponent.h"
#define GUCEF_PRODMAN_CPRODUCTCATALOGUECOMPONENT_H
#endif /* GUCEF_PRODMAN_CPRODUCTCATALOGUECOMPONENT_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTSTOREENTRY_H
#include "gucefPRODMAN_CProductStoreEntry.h"
#define GUCEF_PRODMAN_CPRODUCTSTOREENTRY_H
#endif /* GUCEF_PRODMAN_CPRODUCTSTOREENTRY_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTCONTENTREF_H
#include "gucefPRODMAN_CProductContentRef.h"
#define GUCEF_PRODMAN_CPRODUCTCONTENTREF_H
#endif /* GUCEF_PRODMAN_CPRODUCTCONTENTREF_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTREQUIREMENTS_H
#include "gucefPRODMAN_CProductRequirements.h"
#define GUCEF_PRODMAN_CPRODUCTREQUIREMENTS_H
#endif /* GUCEF_PRODMAN_CPRODUCTREQUIREMENTS_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTENTITLEMENTHINT_H
#include "gucefPRODMAN_CProductEntitlementHint.h"
#define GUCEF_PRODMAN_CPRODUCTENTITLEMENTHINT_H
#endif /* GUCEF_PRODMAN_CPRODUCTENTITLEMENTHINT_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTREPOSITORYREF_H
#include "gucefPRODMAN_CProductRepositoryRef.h"
#define GUCEF_PRODMAN_CPRODUCTREPOSITORYREF_H
#endif /* GUCEF_PRODMAN_CPRODUCTREPOSITORYREF_H ? */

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
 *  One product of the catalogue (gucefPRODMAN design section 3.1): identity and display text, the type with the
 *  parent of an expansion, modification, plug-in or add-on, the release channels, the components with their owner,
 *  the launch plan (a CLaunchDescriptor with entries per platform), the stores that sell it, the reference to its art
 *  and news pack, what it requires of the machine, the entitlement hint and the repositories that hold it.
 *
 *  A child product (every type but independent) has a parent product. It is installed after its parent and is
 *  started through the launch plan of its nearest ancestor that has one, unless it has a plan of its own.
 *
 *  The configuration form (an object of the "products" array of the catalogue):
 *
 *    { "id": "mygame", "name": "My Game", "description": "...", "infoUrl": "https://...", "type": "independent", "parent": "",
 *      "channels": [ ... ], "components": [ ... ], "launch": { ... }, "stores": [ ... ], "content": { ... },
 *      "requires": { ... }, "entitlement": { ... }, "repositories": [ ... ] }
 */
class GUCEF_PRODMAN_PUBLIC_CPP CProductDefinition : public CORE::CIDataNodeSerializable
{
    public:

    enum EProductType
    {
        PRODUCTTYPE_INDEPENDENT = 0 ,
        PRODUCTTYPE_EXPANSION       ,
        PRODUCTTYPE_MODIFICATION    ,
        PRODUCTTYPE_PLUGIN          ,
        PRODUCTTYPE_ADDON
    };
    typedef enum EProductType TProductType;

    typedef GUCEF::vector< CProductCatalogueChannel > TChannelVector;
    typedef GUCEF::vector< CProductCatalogueComponent > TComponentVector;
    typedef GUCEF::vector< CProductStoreEntry > TStoreEntryVector;
    typedef GUCEF::vector< CProductRepositoryRef > TRepositoryRefVector;

    CProductDefinition( void );

    CProductDefinition( const CProductDefinition& src );

    virtual ~CProductDefinition();

    CProductDefinition& operator=( const CProductDefinition& src );

    bool operator==( const CProductDefinition& other ) const;

    bool operator!=( const CProductDefinition& other ) const;

    /** The product id, an identifier, unique in the catalogue; also the product of the release the engine installs */
    void SetId( const CORE::CString& id );

    const CORE::CString& GetId( void ) const;

    void SetName( const CORE::CString& name );

    const CORE::CString& GetName( void ) const;

    void SetDescription( const CORE::CString& description );

    const CORE::CString& GetDescription( void ) const;

    void SetInfoUrl( const CORE::CString& infoUrl );

    const CORE::CString& GetInfoUrl( void ) const;

    void SetType( TProductType type );

    TProductType GetType( void ) const;

    /** The id of the product this one extends; empty for an independent product */
    void SetParent( const CORE::CString& parent );

    const CORE::CString& GetParent( void ) const;

    /** Whether the product extends another one: it has a parent */
    bool IsChild( void ) const;

    void SetChannels( const TChannelVector& channels );

    const TChannelVector& GetChannels( void ) const;

    void AddChannel( const CProductCatalogueChannel& channel );

    /** The channel of the name, GUCEF_NULL for none */
    const CProductCatalogueChannel* FindChannel( const CORE::CString& name ) const;

    /** The channel marked as default, else the first one; GUCEF_NULL when the product has no channel */
    const CProductCatalogueChannel* GetDefaultChannel( void ) const;

    void SetComponents( const TComponentVector& components );

    const TComponentVector& GetComponents( void ) const;

    void AddComponent( const CProductCatalogueComponent& component );

    const CProductCatalogueComponent* FindComponent( const CORE::CString& name ) const;

    /** The names of the components the store owns */
    void GetStoreOwnedComponentNames( CORE::CString::StringVector& names ) const;

    /** The names of the components the engine installs */
    void GetLauncherOwnedComponentNames( CORE::CString::StringVector& names ) const;

    /** How the product is started; empty for none (a child that is started through its parent) */
    void SetLaunch( const CLaunchDescriptor& launch );

    const CLaunchDescriptor& GetLaunch( void ) const;

    void SetStores( const TStoreEntryVector& stores );

    const TStoreEntryVector& GetStores( void ) const;

    void AddStore( const CProductStoreEntry& store );

    /** The entry of the store, GUCEF_NULL when the store does not sell the product */
    const CProductStoreEntry* FindStore( const CORE::CString& storeId ) const;

    void SetContent( const CProductContentRef& content );

    const CProductContentRef& GetContent( void ) const;

    void SetRequires( const CProductRequirements& requirements );

    const CProductRequirements& GetRequires( void ) const;

    void SetEntitlement( const CProductEntitlementHint& entitlement );

    const CProductEntitlementHint& GetEntitlement( void ) const;

    /** The key an entitlement provider knows the product by: the key of the hint, else the product id */
    CORE::CString GetEntitlementKey( void ) const;

    void SetRepositories( const TRepositoryRefVector& repositories );

    const TRepositoryRefVector& GetRepositories( void ) const;

    void AddRepository( const CProductRepositoryRef& repository );

    /** The repository of the id, GUCEF_NULL for none */
    const CProductRepositoryRef* FindRepository( const CORE::CString& repositoryId ) const;

    /** The VFS path prefixes of the release views of the product, best repository first: what the sources of an update target are */
    void GetSourcePrefixes( CORE::CString::StringVector& sources ) const;

    /** The display and summary form of the product, for the lists of the legacy product information (CProductInfo) */
    CProductInfo ToProductInfo( void ) const;

    static const char* ProductTypeToString( TProductType type );

    static bool TryParseProductType( const CORE::CString& text, TProductType& type );

    /**
     *  Adds what is wrong with the product on its own to the problems: identifiers, text, a child without a parent
     *  or an independent product with one, channels (unique names, at most one default, at least one), components,
     *  stores, repositories, launch plan, content, requirements and entitlement. Relations between products (unknown
     *  parents, cycles, duplicate ids) are for the catalogue
     */
    void Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CORE::CString m_id;
    CORE::CString m_name;
    CORE::CString m_description;
    CORE::CString m_infoUrl;
    TProductType m_type;
    CORE::CString m_parent;
    TChannelVector m_channels;
    TComponentVector m_components;
    CLaunchDescriptor m_launch;
    TStoreEntryVector m_stores;
    CProductContentRef m_content;
    CProductRequirements m_requires;
    CProductEntitlementHint m_entitlement;
    TRepositoryRefVector m_repositories;
};

typedef GUCEF::vector< CProductDefinition > TProductDefinitionVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CPRODUCTDEFINITION_H ? */
