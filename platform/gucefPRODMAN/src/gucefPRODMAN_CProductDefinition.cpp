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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#include "gucefPRODMAN_CProductDocumentRules.h"
#define GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#endif /* GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H ? */

#include "gucefPRODMAN_CProductDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Reads an array of objects of one class from the child of the name; false when an element is refused or there are too many */
template< class TElement, class TVector >
bool
ReadObjectArray( const CORE::CDataNode& node, const CORE::CString& name, UInt32 maxElements, TVector& elements, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    elements.clear();
    const CORE::CDataNode* list = node.FindChild( name );
    if ( GUCEF_NULL == list )
        return node.GetAttributeValueOrChildValueByName( name ).IsNULLOrEmpty();
    if ( list->GetNrOfDirectChildNodes() > maxElements )
        return false;
    for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
    {
        TElement element;
        if ( GUCEF_NULL == (*i) || !element.Deserialize( *(*i), settings ) )
            return false;
        elements.push_back( element );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Writes an array of objects of one class as the child of the name; nothing for an empty array */
template< class TVector >
bool
WriteObjectArray( CORE::CDataNode& node, const CORE::CString& name, const TVector& elements, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    if ( elements.empty() )
        return true;
    CORE::CDataNode* list = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == list )
        return false;
    for ( size_t i=0; i<elements.size(); ++i )
    {
        CORE::CDataNode* element = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == element || !elements[ i ].Serialize( *element, settings ) )
            return false;
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CProductDefinition::CProductDefinition( void )
    : CORE::CIDataNodeSerializable()
    , m_id()
    , m_name()
    , m_description()
    , m_infoUrl()
    , m_type( PRODUCTTYPE_INDEPENDENT )
    , m_parent()
    , m_channels()
    , m_components()
    , m_launch()
    , m_stores()
    , m_content()
    , m_requires()
    , m_entitlement()
    , m_repositories()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductDefinition::CProductDefinition( const CProductDefinition& src )
    : CORE::CIDataNodeSerializable( src )
    , m_id( src.m_id )
    , m_name( src.m_name )
    , m_description( src.m_description )
    , m_infoUrl( src.m_infoUrl )
    , m_type( src.m_type )
    , m_parent( src.m_parent )
    , m_channels( src.m_channels )
    , m_components( src.m_components )
    , m_launch( src.m_launch )
    , m_stores( src.m_stores )
    , m_content( src.m_content )
    , m_requires( src.m_requires )
    , m_entitlement( src.m_entitlement )
    , m_repositories( src.m_repositories )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductDefinition::~CProductDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductDefinition&
CProductDefinition::operator=( const CProductDefinition& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_id = src.m_id;
        m_name = src.m_name;
        m_description = src.m_description;
        m_infoUrl = src.m_infoUrl;
        m_type = src.m_type;
        m_parent = src.m_parent;
        m_channels = src.m_channels;
        m_components = src.m_components;
        m_launch = src.m_launch;
        m_stores = src.m_stores;
        m_content = src.m_content;
        m_requires = src.m_requires;
        m_entitlement = src.m_entitlement;
        m_repositories = src.m_repositories;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CProductDefinition::operator==( const CProductDefinition& other ) const
{GUCEF_TRACE;

    return m_id == other.m_id && m_name == other.m_name && m_description == other.m_description && m_infoUrl == other.m_infoUrl &&
           m_type == other.m_type && m_parent == other.m_parent && m_channels == other.m_channels && m_components == other.m_components &&
           m_launch == other.m_launch && m_stores == other.m_stores && m_content == other.m_content && m_requires == other.m_requires &&
           m_entitlement == other.m_entitlement && m_repositories == other.m_repositories;
}

/*-------------------------------------------------------------------------*/

bool
CProductDefinition::operator!=( const CProductDefinition& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

void CProductDefinition::SetId( const CORE::CString& id ) {GUCEF_TRACE; m_id = id; }
const CORE::CString& CProductDefinition::GetId( void ) const {GUCEF_TRACE; return m_id; }
void CProductDefinition::SetName( const CORE::CString& name ) {GUCEF_TRACE; m_name = name; }
const CORE::CString& CProductDefinition::GetName( void ) const {GUCEF_TRACE; return m_name; }
void CProductDefinition::SetDescription( const CORE::CString& description ) {GUCEF_TRACE; m_description = description; }
const CORE::CString& CProductDefinition::GetDescription( void ) const {GUCEF_TRACE; return m_description; }
void CProductDefinition::SetInfoUrl( const CORE::CString& infoUrl ) {GUCEF_TRACE; m_infoUrl = infoUrl; }
const CORE::CString& CProductDefinition::GetInfoUrl( void ) const {GUCEF_TRACE; return m_infoUrl; }
void CProductDefinition::SetType( TProductType type ) {GUCEF_TRACE; m_type = type; }
CProductDefinition::TProductType CProductDefinition::GetType( void ) const {GUCEF_TRACE; return m_type; }
void CProductDefinition::SetParent( const CORE::CString& parent ) {GUCEF_TRACE; m_parent = parent; }
const CORE::CString& CProductDefinition::GetParent( void ) const {GUCEF_TRACE; return m_parent; }
bool CProductDefinition::IsChild( void ) const {GUCEF_TRACE; return !m_parent.IsNULLOrEmpty(); }
void CProductDefinition::SetChannels( const TChannelVector& channels ) {GUCEF_TRACE; m_channels = channels; }
const CProductDefinition::TChannelVector& CProductDefinition::GetChannels( void ) const {GUCEF_TRACE; return m_channels; }
void CProductDefinition::AddChannel( const CProductCatalogueChannel& channel ) {GUCEF_TRACE; m_channels.push_back( channel ); }
void CProductDefinition::SetComponents( const TComponentVector& components ) {GUCEF_TRACE; m_components = components; }
const CProductDefinition::TComponentVector& CProductDefinition::GetComponents( void ) const {GUCEF_TRACE; return m_components; }
void CProductDefinition::AddComponent( const CProductCatalogueComponent& component ) {GUCEF_TRACE; m_components.push_back( component ); }
void CProductDefinition::SetLaunch( const CLaunchDescriptor& launch ) {GUCEF_TRACE; m_launch = launch; }
const CLaunchDescriptor& CProductDefinition::GetLaunch( void ) const {GUCEF_TRACE; return m_launch; }
void CProductDefinition::SetStores( const TStoreEntryVector& stores ) {GUCEF_TRACE; m_stores = stores; }
const CProductDefinition::TStoreEntryVector& CProductDefinition::GetStores( void ) const {GUCEF_TRACE; return m_stores; }
void CProductDefinition::AddStore( const CProductStoreEntry& store ) {GUCEF_TRACE; m_stores.push_back( store ); }
void CProductDefinition::SetContent( const CProductContentRef& content ) {GUCEF_TRACE; m_content = content; }
const CProductContentRef& CProductDefinition::GetContent( void ) const {GUCEF_TRACE; return m_content; }
void CProductDefinition::SetRequires( const CProductRequirements& requirements ) {GUCEF_TRACE; m_requires = requirements; }
const CProductRequirements& CProductDefinition::GetRequires( void ) const {GUCEF_TRACE; return m_requires; }
void CProductDefinition::SetEntitlement( const CProductEntitlementHint& entitlement ) {GUCEF_TRACE; m_entitlement = entitlement; }
const CProductEntitlementHint& CProductDefinition::GetEntitlement( void ) const {GUCEF_TRACE; return m_entitlement; }
void CProductDefinition::SetRepositories( const TRepositoryRefVector& repositories ) {GUCEF_TRACE; m_repositories = repositories; }
const CProductDefinition::TRepositoryRefVector& CProductDefinition::GetRepositories( void ) const {GUCEF_TRACE; return m_repositories; }
void CProductDefinition::AddRepository( const CProductRepositoryRef& repository ) {GUCEF_TRACE; m_repositories.push_back( repository ); }

/*-------------------------------------------------------------------------*/

const CProductCatalogueChannel*
CProductDefinition::FindChannel( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_channels.size(); ++i )
        if ( m_channels[ i ].GetName() == name )
            return &m_channels[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CProductCatalogueChannel*
CProductDefinition::GetDefaultChannel( void ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_channels.size(); ++i )
        if ( m_channels[ i ].IsDefault() )
            return &m_channels[ i ];
    return m_channels.empty() ? GUCEF_NULL : &m_channels[ 0 ];
}

/*-------------------------------------------------------------------------*/

const CProductCatalogueComponent*
CProductDefinition::FindComponent( const CORE::CString& name ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_components.size(); ++i )
        if ( m_components[ i ].GetName() == name )
            return &m_components[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CProductDefinition::GetStoreOwnedComponentNames( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    for ( size_t i=0; i<m_components.size(); ++i )
        if ( m_components[ i ].IsStoreOwned() )
            names.push_back( m_components[ i ].GetName() );
}

/*-------------------------------------------------------------------------*/

void
CProductDefinition::GetLauncherOwnedComponentNames( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    names.clear();
    for ( size_t i=0; i<m_components.size(); ++i )
        if ( m_components[ i ].IsLauncherOwned() )
            names.push_back( m_components[ i ].GetName() );
}

/*-------------------------------------------------------------------------*/

const CProductStoreEntry*
CProductDefinition::FindStore( const CORE::CString& storeId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_stores.size(); ++i )
        if ( m_stores[ i ].GetStoreId() == storeId )
            return &m_stores[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductDefinition::GetEntitlementKey( void ) const
{GUCEF_TRACE;

    return m_entitlement.GetKey().IsNULLOrEmpty() ? m_id : m_entitlement.GetKey();
}

/*-------------------------------------------------------------------------*/

const CProductRepositoryRef*
CProductDefinition::FindRepository( const CORE::CString& repositoryId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_repositories.size(); ++i )
        if ( m_repositories[ i ].GetId() == repositoryId )
            return &m_repositories[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CProductDefinition::GetSourcePrefixes( CORE::CString::StringVector& sources ) const
{GUCEF_TRACE;

    sources.clear();
    // by priority, the order of the catalogue within a priority
    UInt32 emitted = 0;
    GUCEF::vector< bool > done( m_repositories.size(), false );
    while ( emitted < m_repositories.size() )
    {
        size_t best = m_repositories.size();
        for ( size_t i=0; i<m_repositories.size(); ++i )
            if ( !done[ i ] && ( best == m_repositories.size() || m_repositories[ i ].GetPriority() < m_repositories[ best ].GetPriority() ) )
                best = i;
        done[ best ] = true;
        ++emitted;
        if ( !m_repositories[ best ].GetSource().IsNULLOrEmpty() )
            sources.push_back( m_repositories[ best ].GetSource() );
    }
}

/*-------------------------------------------------------------------------*/

CProductInfo
CProductDefinition::ToProductInfo( void ) const
{GUCEF_TRACE;

    CProductInfo info;
    info.SetName( m_name.IsNULLOrEmpty() ? m_id : m_name );
    info.SetParentName( m_parent );
    info.SetDescription( m_description );
    info.SetInfoURL( m_infoUrl );
    info.SetDeploymentState( CProductInfo::DEPLOYMENTSTATE_AVAILABLEFORDOWNLOAD );
    switch ( m_type )
    {
        case PRODUCTTYPE_EXPANSION:     info.SetProductType( CProductInfo::PRODUCTTYPE_EXPANSION ); break;
        case PRODUCTTYPE_MODIFICATION:  info.SetProductType( CProductInfo::PRODUCTTYPE_MODIFICATION ); break;
        case PRODUCTTYPE_PLUGIN:        info.SetProductType( CProductInfo::PRODUCTTYPE_PLUGIN ); break;
        case PRODUCTTYPE_ADDON:         info.SetProductType( CProductInfo::PRODUCTTYPE_PLUGIN ); break;
        default:                        info.SetProductType( CProductInfo::PRODUCTTYPE_INDEPENDANT ); break;
    }
    return info;
}

/*-------------------------------------------------------------------------*/

const char*
CProductDefinition::ProductTypeToString( TProductType type )
{GUCEF_TRACE;

    switch ( type )
    {
        case PRODUCTTYPE_INDEPENDENT:   return "independent";
        case PRODUCTTYPE_EXPANSION:     return "expansion";
        case PRODUCTTYPE_MODIFICATION:  return "modification";
        case PRODUCTTYPE_PLUGIN:        return "plugin";
        case PRODUCTTYPE_ADDON:         return "add-on";
    }
    return "independent";
}

/*-------------------------------------------------------------------------*/

bool
CProductDefinition::TryParseProductType( const CORE::CString& text, TProductType& type )
{GUCEF_TRACE;

    static const TProductType types[] = { PRODUCTTYPE_INDEPENDENT, PRODUCTTYPE_EXPANSION, PRODUCTTYPE_MODIFICATION, PRODUCTTYPE_PLUGIN, PRODUCTTYPE_ADDON };
    for ( size_t i=0; i<sizeof( types ) / sizeof( types[ 0 ] ); ++i )
    {
        if ( text == ProductTypeToString( types[ i ] ) )
        {
            type = types[ i ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CProductDefinition::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    const CORE::CString at = where + ( m_id.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + m_id + ")" );
    if ( !CProductDocumentRules::IsIdentifier( m_id ) )
        CProductDocumentRules::AddProblem( problems, at, "the product id \"" + m_id + "\" is not an identifier" );
    if ( !CProductDocumentRules::IsText( m_name, CProductDocumentRules::MaxTextBytes, false ) )
        CProductDocumentRules::AddProblem( problems, at, "the name is empty or not plain text of at most 256 bytes" );
    if ( !CProductDocumentRules::IsMultilineText( m_description, CProductDocumentRules::MaxDescriptionBytes, true ) )
        CProductDocumentRules::AddProblem( problems, at, "the description is not valid text" );
    if ( !CProductDocumentRules::IsWebUrl( m_infoUrl, true ) )
        CProductDocumentRules::AddProblem( problems, at, "the info URL is not an http or https link" );

    if ( PRODUCTTYPE_INDEPENDENT == m_type && !m_parent.IsNULLOrEmpty() )
        CProductDocumentRules::AddProblem( problems, at, "an independent product has no parent, this one names \"" + m_parent + "\"" );
    if ( PRODUCTTYPE_INDEPENDENT != m_type && m_parent.IsNULLOrEmpty() )
        CProductDocumentRules::AddProblem( problems, at, "a product of the type \"" + CORE::CString( ProductTypeToString( m_type ) ) + "\" needs a parent" );
    if ( !m_parent.IsNULLOrEmpty() && !CProductDocumentRules::IsIdentifier( m_parent ) )
        CProductDocumentRules::AddProblem( problems, at, "the parent \"" + m_parent + "\" is not an identifier" );
    if ( m_parent == m_id && !m_id.IsNULLOrEmpty() )
        CProductDocumentRules::AddProblem( problems, at, "the product is its own parent" );

    // channels
    if ( m_channels.empty() )
        CProductDocumentRules::AddProblem( problems, at, "the product has no channel" );
    if ( m_channels.size() > CProductDocumentRules::MaxChannelsPerProduct )
        CProductDocumentRules::AddProblem( problems, at, "the product has more than " + CORE::ToString( CProductDocumentRules::MaxChannelsPerProduct ) + " channels" );
    UInt32 defaults = 0;
    for ( size_t i=0; i<m_channels.size(); ++i )
    {
        m_channels[ i ].Validate( at, problems );
        if ( m_channels[ i ].IsDefault() )
            ++defaults;
        for ( size_t j=0; j<i; ++j )
            if ( m_channels[ j ].GetName() == m_channels[ i ].GetName() )
                CProductDocumentRules::AddProblem( problems, at, "the channel \"" + m_channels[ i ].GetName() + "\" is listed twice" );
    }
    if ( defaults > 1 )
        CProductDocumentRules::AddProblem( problems, at, "more than one channel is the default" );

    // components
    if ( m_components.size() > CProductDocumentRules::MaxComponentsPerProduct )
        CProductDocumentRules::AddProblem( problems, at, "the product has more than " + CORE::ToString( CProductDocumentRules::MaxComponentsPerProduct ) + " components" );
    for ( size_t i=0; i<m_components.size(); ++i )
    {
        m_components[ i ].Validate( at, problems );
        for ( size_t j=0; j<i; ++j )
            if ( m_components[ j ].GetName() == m_components[ i ].GetName() )
                CProductDocumentRules::AddProblem( problems, at, "the component \"" + m_components[ i ].GetName() + "\" is listed twice" );
    }

    // stores
    if ( m_stores.size() > CProductDocumentRules::MaxStoresPerProduct )
        CProductDocumentRules::AddProblem( problems, at, "the product has more than " + CORE::ToString( CProductDocumentRules::MaxStoresPerProduct ) + " stores" );
    for ( size_t i=0; i<m_stores.size(); ++i )
    {
        m_stores[ i ].Validate( at, problems );
        for ( size_t j=0; j<i; ++j )
            if ( m_stores[ j ].GetStoreId() == m_stores[ i ].GetStoreId() )
                CProductDocumentRules::AddProblem( problems, at, "the store \"" + m_stores[ i ].GetStoreId() + "\" is listed twice" );
    }

    // repositories
    if ( m_repositories.size() > CProductDocumentRules::MaxRepositoriesPerProduct )
        CProductDocumentRules::AddProblem( problems, at, "the product has more than " + CORE::ToString( CProductDocumentRules::MaxRepositoriesPerProduct ) + " repositories" );
    for ( size_t i=0; i<m_repositories.size(); ++i )
    {
        m_repositories[ i ].Validate( at, problems );
        for ( size_t j=0; j<i; ++j )
            if ( m_repositories[ j ].GetId() == m_repositories[ i ].GetId() )
                CProductDocumentRules::AddProblem( problems, at, "the repository \"" + m_repositories[ i ].GetId() + "\" is listed twice" );
    }

    CORE::CString launchReason;
    if ( !m_launch.IsValid( launchReason ) )
        CProductDocumentRules::AddProblem( problems, at, "the launch plan is not valid: " + launchReason );
    m_content.Validate( at, problems );
    m_requires.Validate( at, problems );
    m_entitlement.Validate( at, problems );
}

/*-------------------------------------------------------------------------*/

bool
CProductDefinition::Serialize( CORE::CDataNode& domRootNode                        ,
                               const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "id", m_id );
    domRootNode.SetAttribute( "name", m_name );
    if ( !m_description.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "description", m_description );
    if ( !m_infoUrl.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "infoUrl", m_infoUrl );
    domRootNode.SetAttribute( "type", CORE::CString( ProductTypeToString( m_type ) ) );
    if ( !m_parent.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "parent", m_parent );
    if ( !WriteObjectArray( domRootNode, "channels", m_channels, settings ) ||
         !WriteObjectArray( domRootNode, "components", m_components, settings ) ||
         !WriteObjectArray( domRootNode, "stores", m_stores, settings ) ||
         !WriteObjectArray( domRootNode, "repositories", m_repositories, settings ) )
        return false;

    if ( !m_launch.IsEmpty() )
    {
        CORE::CDataNode* launchNode = domRootNode.AddChild( "launch", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == launchNode || !m_launch.Serialize( *launchNode, settings ) )
            return false;
    }
    if ( !m_content.IsEmpty() )
    {
        CORE::CDataNode* contentNode = domRootNode.AddChild( "content", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == contentNode || !m_content.Serialize( *contentNode, settings ) )
            return false;
    }
    CORE::CDataNode* requiresNode = domRootNode.AddChild( "requires", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == requiresNode || !m_requires.Serialize( *requiresNode, settings ) )
        return false;
    CORE::CDataNode* entitlementNode = domRootNode.AddChild( "entitlement", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == entitlementNode || !m_entitlement.Serialize( *entitlementNode, settings ) )
        return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductDefinition::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                 const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CProductDefinition product;
    product.m_id = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "id" );
    product.m_name = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "name" );
    product.m_description = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "description" );
    product.m_infoUrl = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "infoUrl" );
    product.m_parent = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "parent" );
    const CORE::CString typeText = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "type" );
    if ( !typeText.IsNULLOrEmpty() && !TryParseProductType( typeText, product.m_type ) )
        return false;

    if ( !ReadObjectArray< CProductCatalogueChannel >( domRootNode, "channels", CProductDocumentRules::MaxChannelsPerProduct, product.m_channels, settings )          ||
         !ReadObjectArray< CProductCatalogueComponent >( domRootNode, "components", CProductDocumentRules::MaxComponentsPerProduct, product.m_components, settings ) ||
         !ReadObjectArray< CProductStoreEntry >( domRootNode, "stores", CProductDocumentRules::MaxStoresPerProduct, product.m_stores, settings )                    ||
         !ReadObjectArray< CProductRepositoryRef >( domRootNode, "repositories", CProductDocumentRules::MaxRepositoriesPerProduct, product.m_repositories, settings )  )
        return false;

    const CORE::CDataNode* launchNode = domRootNode.FindChild( "launch" );
    if ( GUCEF_NULL != launchNode && !product.m_launch.Deserialize( *launchNode, settings ) )
        return false;
    const CORE::CDataNode* contentNode = domRootNode.FindChild( "content" );
    if ( GUCEF_NULL != contentNode && !product.m_content.Deserialize( *contentNode, settings ) )
        return false;
    const CORE::CDataNode* requiresNode = domRootNode.FindChild( "requires" );
    if ( GUCEF_NULL != requiresNode && !product.m_requires.Deserialize( *requiresNode, settings ) )
        return false;
    const CORE::CDataNode* entitlementNode = domRootNode.FindChild( "entitlement" );
    if ( GUCEF_NULL != entitlementNode && !product.m_entitlement.Deserialize( *entitlementNode, settings ) )
        return false;
    *this = product;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CProductDefinition::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CProductDefinition( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CProductDefinition";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
