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

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#include "gucefPRODMAN_CProductDocumentRules.h"
#define GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H
#endif /* GUCEF_PRODMAN_CPRODUCTDOCUMENTRULES_H ? */

#include "gucefPRODMAN_CProductCatalogue.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CProductCatalogue::FormatName = "gucef-prodman-catalogue-v1";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CProductCatalogue::CProductCatalogue( void )
    : CORE::CIDataNodeSerializable()
    , m_name()
    , m_sequence( 1 )
    , m_createdUtc( 0 )
    , m_expiresUtc( 0 )
    , m_products()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductCatalogue::CProductCatalogue( const CProductCatalogue& src )
    : CORE::CIDataNodeSerializable( src )
    , m_name( src.m_name )
    , m_sequence( src.m_sequence )
    , m_createdUtc( src.m_createdUtc )
    , m_expiresUtc( src.m_expiresUtc )
    , m_products( src.m_products )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductCatalogue::~CProductCatalogue()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CProductCatalogue&
CProductCatalogue::operator=( const CProductCatalogue& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_name = src.m_name;
        m_sequence = src.m_sequence;
        m_createdUtc = src.m_createdUtc;
        m_expiresUtc = src.m_expiresUtc;
        m_products = src.m_products;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogue::operator==( const CProductCatalogue& other ) const
{GUCEF_TRACE;

    return m_name == other.m_name && m_sequence == other.m_sequence && m_createdUtc == other.m_createdUtc &&
           m_expiresUtc == other.m_expiresUtc && m_products == other.m_products;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductCatalogue::GetDefaultPath( void )
{GUCEF_TRACE;

    return PATCHER::CRepositoryLayout::GetCataloguePath();
}

/*-------------------------------------------------------------------------*/

void CProductCatalogue::SetName( const CORE::CString& name ) {GUCEF_TRACE; m_name = name; }
const CORE::CString& CProductCatalogue::GetName( void ) const {GUCEF_TRACE; return m_name; }
void CProductCatalogue::SetSequence( UInt64 sequence ) {GUCEF_TRACE; m_sequence = sequence; }
UInt64 CProductCatalogue::GetSequence( void ) const {GUCEF_TRACE; return m_sequence; }
void CProductCatalogue::SetCreatedUtc( UInt64 createdUtc ) {GUCEF_TRACE; m_createdUtc = createdUtc; }
UInt64 CProductCatalogue::GetCreatedUtc( void ) const {GUCEF_TRACE; return m_createdUtc; }
void CProductCatalogue::SetExpiresUtc( UInt64 expiresUtc ) {GUCEF_TRACE; m_expiresUtc = expiresUtc; }
UInt64 CProductCatalogue::GetExpiresUtc( void ) const {GUCEF_TRACE; return m_expiresUtc; }
bool CProductCatalogue::IsExpiredAt( UInt64 utcMs ) const {GUCEF_TRACE; return 0 != m_expiresUtc && utcMs >= m_expiresUtc; }
UInt32 CProductCatalogue::GetProductCount( void ) const {GUCEF_TRACE; return (UInt32) m_products.size(); }
const CProductDefinition& CProductCatalogue::GetProduct( UInt32 index ) const {GUCEF_TRACE; return m_products[ index ]; }
const TProductDefinitionVector& CProductCatalogue::GetProducts( void ) const {GUCEF_TRACE; return m_products; }
void CProductCatalogue::Clear( void ) {GUCEF_TRACE; m_products.clear(); }

/*-------------------------------------------------------------------------*/

bool
CProductCatalogue::AddProduct( const CProductDefinition& product )
{GUCEF_TRACE;

    if ( HasProduct( product.GetId() ) )
        return false;
    m_products.push_back( product );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogue::RemoveProduct( const CORE::CString& productId )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_products.size(); ++i )
    {
        if ( m_products[ i ].GetId() == productId )
        {
            m_products.erase( m_products.begin() + i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const CProductDefinition*
CProductCatalogue::FindProduct( const CORE::CString& productId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_products.size(); ++i )
        if ( m_products[ i ].GetId() == productId )
            return &m_products[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogue::HasProduct( const CORE::CString& productId ) const
{GUCEF_TRACE;

    return GUCEF_NULL != FindProduct( productId );
}

/*-------------------------------------------------------------------------*/

void
CProductCatalogue::GetChildren( const CORE::CString& productId, CORE::CString::StringVector& childIds ) const
{GUCEF_TRACE;

    childIds.clear();
    if ( productId.IsNULLOrEmpty() )
        return;
    for ( size_t i=0; i<m_products.size(); ++i )
        if ( m_products[ i ].GetParent() == productId )
            childIds.push_back( m_products[ i ].GetId() );
}

/*-------------------------------------------------------------------------*/

void
CProductCatalogue::GetRootProducts( CORE::CString::StringVector& rootIds ) const
{GUCEF_TRACE;

    rootIds.clear();
    for ( size_t i=0; i<m_products.size(); ++i )
        if ( !m_products[ i ].IsChild() )
            rootIds.push_back( m_products[ i ].GetId() );
}

/*-------------------------------------------------------------------------*/

void
CProductCatalogue::GetDescendants( const CORE::CString& productId, CORE::CString::StringVector& descendantIds ) const
{GUCEF_TRACE;

    descendantIds.clear();
    // an explicit stack (the chains are bounded, a cycle is cut by the set of what was seen)
    CORE::CString::StringSet seen;
    seen.insert( productId );
    CORE::CString::StringVector pending;
    pending.push_back( productId );
    while ( !pending.empty() )
    {
        const CORE::CString current = pending.back();
        pending.pop_back();
        CORE::CString::StringVector children;
        GetChildren( current, children );
        // pushed in reverse so the first child is visited first
        for ( size_t i=children.size(); i>0; --i )
        {
            if ( seen.insert( children[ i - 1 ] ).second )
                pending.push_back( children[ i - 1 ] );
        }
        if ( current != productId )
            descendantIds.push_back( current );
    }
}

/*-------------------------------------------------------------------------*/

void
CProductCatalogue::GetAncestors( const CORE::CString& productId, CORE::CString::StringVector& ancestorIds ) const
{GUCEF_TRACE;

    ancestorIds.clear();
    CORE::CString::StringSet seen;
    seen.insert( productId );
    const CProductDefinition* product = FindProduct( productId );
    while ( GUCEF_NULL != product && product->IsChild() )
    {
        const CORE::CString& parent = product->GetParent();
        if ( !seen.insert( parent ).second || !HasProduct( parent ) )
            break;
        ancestorIds.push_back( parent );
        product = FindProduct( parent );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CProductCatalogue::GetRootOf( const CORE::CString& productId ) const
{GUCEF_TRACE;

    if ( !HasProduct( productId ) )
        return CORE::CString::Empty;
    CORE::CString::StringVector ancestors;
    GetAncestors( productId, ancestors );
    return ancestors.empty() ? productId : ancestors.back();
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogue::IsDescendantOf( const CORE::CString& productId, const CORE::CString& ancestorId ) const
{GUCEF_TRACE;

    CORE::CString::StringVector ancestors;
    GetAncestors( productId, ancestors );
    return CProductDocumentRules::Contains( ancestors, ancestorId );
}

/*-------------------------------------------------------------------------*/

void
CProductCatalogue::GetInstallOrder( const CORE::CString& productId, CORE::CString::StringVector& orderedIds ) const
{GUCEF_TRACE;

    orderedIds.clear();
    if ( !HasProduct( productId ) )
        return;
    CORE::CString::StringVector ancestors;
    GetAncestors( productId, ancestors );
    for ( size_t i=ancestors.size(); i>0; --i )
        orderedIds.push_back( ancestors[ i - 1 ] );
    orderedIds.push_back( productId );
}

/*-------------------------------------------------------------------------*/

const CProductDefinition*
CProductCatalogue::FindLaunchProduct( const CORE::CString& productId ) const
{GUCEF_TRACE;

    const CProductDefinition* product = FindProduct( productId );
    if ( GUCEF_NULL == product )
        return GUCEF_NULL;
    if ( !product->GetLaunch().IsEmpty() )
        return product;
    CORE::CString::StringVector ancestors;
    GetAncestors( productId, ancestors );
    for ( size_t i=0; i<ancestors.size(); ++i )
    {
        const CProductDefinition* ancestor = FindProduct( ancestors[ i ] );
        if ( GUCEF_NULL != ancestor && !ancestor->GetLaunch().IsEmpty() )
            return ancestor;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CProductCatalogue::Validate( CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( m_sequence < 1 )
        CProductDocumentRules::AddProblem( problems, "catalogue", "the sequence is 0: the first publication has sequence 1" );
    if ( 0 == m_createdUtc )
        CProductDocumentRules::AddProblem( problems, "catalogue", "the creation time is not set" );
    if ( 0 != m_expiresUtc && m_expiresUtc <= m_createdUtc )
        CProductDocumentRules::AddProblem( problems, "catalogue", "the expiry is not after the creation" );
    if ( !CProductDocumentRules::IsText( m_name, CProductDocumentRules::MaxTextBytes, true ) )
        CProductDocumentRules::AddProblem( problems, "catalogue", "the name is not plain text of at most 256 bytes" );
    if ( m_products.size() > CProductDocumentRules::MaxProducts )
        CProductDocumentRules::AddProblem( problems, "catalogue", "more than " + CORE::ToString( CProductDocumentRules::MaxProducts ) + " products" );

    CORE::CString::StringSet ids;
    for ( size_t i=0; i<m_products.size(); ++i )
    {
        m_products[ i ].Validate( "product " + CORE::ToString( (UInt32) i ), problems );
        if ( !ids.insert( m_products[ i ].GetId() ).second )
            CProductDocumentRules::AddProblem( problems, "catalogue", "the product id \"" + m_products[ i ].GetId() + "\" is used twice" );
    }

    // relations: unknown parents, cycles, depth. A product is reported once, at the product where the chain is found wrong
    CORE::CString::StringSet reported;
    for ( size_t i=0; i<m_products.size(); ++i )
    {
        const CProductDefinition& product = m_products[ i ];
        if ( !product.IsChild() || product.GetParent() == product.GetId() )
            continue;
        CORE::CString::StringVector chain;
        chain.push_back( product.GetId() );
        const CProductDefinition* current = &product;
        bool cycle = false;
        bool unknown = false;
        while ( GUCEF_NULL != current && current->IsChild() )
        {
            const CORE::CString& parent = current->GetParent();
            if ( CProductDocumentRules::Contains( chain, parent ) )
            {
                cycle = true;
                chain.push_back( parent );
                break;
            }
            const CProductDefinition* next = FindProduct( parent );
            if ( GUCEF_NULL == next )
            {
                unknown = true;
                chain.push_back( parent );
                break;
            }
            chain.push_back( parent );
            current = next;
            if ( chain.size() > CProductDocumentRules::MaxParentDepth + 1 )
                break;
        }
        CORE::CString text;
        for ( size_t c=0; c<chain.size(); ++c )
            text += ( 0 == c ? "" : " -> " ) + chain[ c ];
        if ( cycle )
        {
            // every product of one cycle names the same loop: report the loop once
            CORE::CString::StringSet members( chain.begin(), chain.end() );
            CORE::CString key;
            for ( CORE::CString::StringSet::const_iterator m = members.begin(); m != members.end(); ++m )
                key += (*m) + ",";
            if ( reported.insert( "cycle:" + key ).second )
                CProductDocumentRules::AddProblem( problems, "catalogue", "the parents of the products form a cycle: " + text );
        }
        else
        if ( unknown )
            CProductDocumentRules::AddProblem( problems, "product " + product.GetId(), "the parent \"" + chain.back() + "\" is not in the catalogue" );
        else
        if ( chain.size() > CProductDocumentRules::MaxParentDepth + 1 )
            CProductDocumentRules::AddProblem( problems, "product " + product.GetId(), "the chain of parents is deeper than " + CORE::ToString( CProductDocumentRules::MaxParentDepth ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogue::IsValid( CORE::CString& reason ) const
{GUCEF_TRACE;

    CORE::CString::StringVector problems;
    Validate( problems );
    reason = CProductDocumentRules::JoinProblems( problems );
    return problems.empty();
}

/*-------------------------------------------------------------------------*/

CProductDocumentLoader::TLoadStatus
CProductCatalogue::Accept( CProductDocumentLoader::TLoadStatus status, CProductCatalogue& loaded, UInt64 atUtc, CORE::CString& detail )
{GUCEF_TRACE;

    if ( CProductDocumentLoader::LOAD_OK != status )
        return status;
    if ( loaded.IsExpiredAt( atUtc ) )
    {
        detail = "the catalogue expired";
        return CProductDocumentLoader::LOAD_NOT_VERIFIED;
    }
    CORE::CString::StringVector problems;
    loaded.Validate( problems );
    if ( !problems.empty() )
    {
        detail = CProductDocumentRules::JoinProblems( problems );
        return CProductDocumentLoader::LOAD_INVALID;
    }
    *this = loaded;
    return CProductDocumentLoader::LOAD_OK;
}

/*-------------------------------------------------------------------------*/

CProductDocumentLoader::TLoadStatus
CProductCatalogue::LoadFromVfs( VFS::CVFS& vfs, const CORE::CString& vfsPath, const PATCHER::CTrustedKeySet& keys, UInt64 atUtc, CORE::CString& detail, const CORE::CString& codecName )
{GUCEF_TRACE;

    CProductCatalogue loaded;
    return Accept( CProductDocumentLoader::LoadFromVfs( vfs, vfsPath, PATCHER::CSignedDocument::DOCUMENTKIND_CATALOGUE, keys, atUtc, codecName, loaded, detail ), loaded, atUtc, detail );
}

/*-------------------------------------------------------------------------*/

CProductDocumentLoader::TLoadStatus
CProductCatalogue::LoadFromUri( const CORE::CString& uri, const PATCHER::CTrustedKeySet& keys, UInt64 atUtc, CORE::CString& detail, const CORE::CString& codecName )
{GUCEF_TRACE;

    CProductCatalogue loaded;
    return Accept( CProductDocumentLoader::LoadFromUri( uri, PATCHER::CSignedDocument::DOCUMENTKIND_CATALOGUE, keys, atUtc, codecName, loaded, detail ), loaded, atUtc, detail );
}

/*-------------------------------------------------------------------------*/

CProductDocumentLoader::TLoadStatus
CProductCatalogue::LoadFromBytes( const CORE::CDynamicBuffer& documentBytes, const CORE::CDynamicBuffer* signatureFile, const PATCHER::CTrustedKeySet& keys, UInt64 atUtc, CORE::CString& detail, const CORE::CString& codecName )
{GUCEF_TRACE;

    CProductCatalogue loaded;
    return Accept( CProductDocumentLoader::ParseSigned( documentBytes, signatureFile, PATCHER::CSignedDocument::DOCUMENTKIND_CATALOGUE, keys, atUtc, codecName, loaded, detail ), loaded, atUtc, detail );
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogue::Serialize( CORE::CDataNode& domRootNode                        ,
                              const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "format", FormatName );
    if ( !m_name.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "name", m_name );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "sequence", m_sequence );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "createdUtc", m_createdUtc );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "expiresUtc", m_expiresUtc );

    CORE::CDataNode* list = domRootNode.AddChild( "products", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == list )
        return false;
    for ( size_t i=0; i<m_products.size(); ++i )
    {
        CORE::CDataNode* node = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !m_products[ i ].Serialize( *node, settings ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CProductCatalogue::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CProductCatalogue catalogue;
    if ( FormatName != PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "format" ) )
        return false;
    catalogue.m_name = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "name" );
    if ( !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "sequence", true, 0, catalogue.m_sequence )       ||
         !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "createdUtc", true, 0, catalogue.m_createdUtc )   ||
         !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "expiresUtc", false, 0, catalogue.m_expiresUtc )  )
        return false;

    const CORE::CDataNode* list = domRootNode.FindChild( "products" );
    if ( GUCEF_NULL != list )
    {
        if ( list->GetNrOfDirectChildNodes() > CProductDocumentRules::MaxProducts )
            return false;
        for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
        {
            CProductDefinition product;
            if ( GUCEF_NULL == (*i) || !product.Deserialize( *(*i), settings ) )
                return false;
            // a duplicate id is kept: Validate() reports it, and a document that holds one is refused there
            catalogue.m_products.push_back( product );
        }
    }
    else
    if ( !domRootNode.GetAttributeValueOrChildValueByName( "products" ).IsNULLOrEmpty() )
    {
        return false;
    }
    *this = catalogue;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CProductCatalogue::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CProductCatalogue( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CProductCatalogue::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CProductCatalogue";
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
