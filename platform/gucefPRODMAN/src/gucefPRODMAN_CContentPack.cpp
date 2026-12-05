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

#include "gucefPRODMAN_CContentPack.h"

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

const CORE::CString CContentPack::FormatName = "gucef-prodman-content-v1";
const CORE::CString CContentPack::DefaultFileName = "launcher-content.json";
const UInt32 CContentPack::CurrentSchemaVersion;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CContentPack::CContentPack( void )
    : CORE::CIDataNodeSerializable()
    , m_schemaVersion( CurrentSchemaVersion )
    , m_sequence( 1 )
    , m_createdUtc( 0 )
    , m_expiresUtc( 0 )
    , m_products()
    , m_news()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CContentPack::CContentPack( const CContentPack& src )
    : CORE::CIDataNodeSerializable( src )
    , m_schemaVersion( src.m_schemaVersion )
    , m_sequence( src.m_sequence )
    , m_createdUtc( src.m_createdUtc )
    , m_expiresUtc( src.m_expiresUtc )
    , m_products( src.m_products )
    , m_news( src.m_news )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CContentPack::~CContentPack()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CContentPack&
CContentPack::operator=( const CContentPack& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_schemaVersion = src.m_schemaVersion;
        m_sequence = src.m_sequence;
        m_createdUtc = src.m_createdUtc;
        m_expiresUtc = src.m_expiresUtc;
        m_products = src.m_products;
        m_news = src.m_news;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CContentPack::operator==( const CContentPack& other ) const
{GUCEF_TRACE;

    return m_schemaVersion == other.m_schemaVersion && m_sequence == other.m_sequence && m_createdUtc == other.m_createdUtc &&
           m_expiresUtc == other.m_expiresUtc && m_products == other.m_products && m_news == other.m_news;
}

/*-------------------------------------------------------------------------*/

void CContentPack::SetSchemaVersion( UInt32 schemaVersion ) {GUCEF_TRACE; m_schemaVersion = schemaVersion; }
UInt32 CContentPack::GetSchemaVersion( void ) const {GUCEF_TRACE; return m_schemaVersion; }
void CContentPack::SetSequence( UInt64 sequence ) {GUCEF_TRACE; m_sequence = sequence; }
UInt64 CContentPack::GetSequence( void ) const {GUCEF_TRACE; return m_sequence; }
void CContentPack::SetCreatedUtc( UInt64 createdUtc ) {GUCEF_TRACE; m_createdUtc = createdUtc; }
UInt64 CContentPack::GetCreatedUtc( void ) const {GUCEF_TRACE; return m_createdUtc; }
void CContentPack::SetExpiresUtc( UInt64 expiresUtc ) {GUCEF_TRACE; m_expiresUtc = expiresUtc; }
UInt64 CContentPack::GetExpiresUtc( void ) const {GUCEF_TRACE; return m_expiresUtc; }
bool CContentPack::IsExpiredAt( UInt64 utcMs ) const {GUCEF_TRACE; return 0 != m_expiresUtc && utcMs >= m_expiresUtc; }
const CContentProductArt::TVector& CContentPack::GetProducts( void ) const {GUCEF_TRACE; return m_products; }
const CNewsItem::TVector& CContentPack::GetNews( void ) const {GUCEF_TRACE; return m_news; }
bool CContentPack::IsEmpty( void ) const {GUCEF_TRACE; return m_products.empty() && m_news.empty(); }

/*-------------------------------------------------------------------------*/

bool
CContentPack::AddProductArt( const CContentProductArt& art )
{GUCEF_TRACE;

    if ( GUCEF_NULL != FindProductArt( art.GetProductId() ) )
        return false;
    m_products.push_back( art );
    return true;
}

/*-------------------------------------------------------------------------*/

const CContentProductArt*
CContentPack::FindProductArt( const CORE::CString& productId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_products.size(); ++i )
        if ( m_products[ i ].GetProductId() == productId )
            return &m_products[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CContentPack::AddNewsItem( const CNewsItem& item )
{GUCEF_TRACE;

    if ( GUCEF_NULL != FindNewsItem( item.GetId() ) )
        return false;
    m_news.push_back( item );
    return true;
}

/*-------------------------------------------------------------------------*/

const CNewsItem*
CContentPack::FindNewsItem( const CORE::CString& itemId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_news.size(); ++i )
        if ( m_news[ i ].GetId() == itemId )
            return &m_news[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CContentPack::Validate( CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( m_schemaVersion < 1 || m_schemaVersion > CurrentSchemaVersion )
        CProductDocumentRules::AddProblem( problems, "content pack", "the schema version " + CORE::ToString( m_schemaVersion ) + " is not one this code reads" );
    if ( m_sequence < 1 )
        CProductDocumentRules::AddProblem( problems, "content pack", "the sequence is 0: the first publication has sequence 1" );
    if ( 0 == m_createdUtc )
        CProductDocumentRules::AddProblem( problems, "content pack", "the creation time is not set" );
    if ( 0 != m_expiresUtc && m_expiresUtc <= m_createdUtc )
        CProductDocumentRules::AddProblem( problems, "content pack", "the expiry is not after the creation" );
    if ( m_products.size() > CProductDocumentRules::MaxProducts )
        CProductDocumentRules::AddProblem( problems, "content pack", "more than " + CORE::ToString( CProductDocumentRules::MaxProducts ) + " products" );
    if ( m_news.size() > CProductDocumentRules::MaxNewsItems )
        CProductDocumentRules::AddProblem( problems, "content pack", "more than " + CORE::ToString( CProductDocumentRules::MaxNewsItems ) + " news items" );

    CORE::CString::StringSet ids;
    for ( size_t i=0; i<m_products.size(); ++i )
    {
        m_products[ i ].Validate( "product art " + CORE::ToString( (UInt32) i ), problems );
        if ( !ids.insert( m_products[ i ].GetProductId() ).second )
            CProductDocumentRules::AddProblem( problems, "content pack", "the art of the product \"" + m_products[ i ].GetProductId() + "\" is there twice" );
    }
    ids.clear();
    for ( size_t i=0; i<m_news.size(); ++i )
    {
        m_news[ i ].Validate( "news item " + CORE::ToString( (UInt32) i ), problems );
        if ( !ids.insert( m_news[ i ].GetId() ).second )
            CProductDocumentRules::AddProblem( problems, "content pack", "the news item \"" + m_news[ i ].GetId() + "\" is there twice" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CContentPack::IsValid( CORE::CString& reason ) const
{GUCEF_TRACE;

    CORE::CString::StringVector problems;
    Validate( problems );
    reason = CProductDocumentRules::JoinProblems( problems );
    return problems.empty();
}

/*-------------------------------------------------------------------------*/

CProductDocumentLoader::TLoadStatus
CContentPack::Accept( CProductDocumentLoader::TLoadStatus status, CContentPack& loaded, UInt64 atUtc, CORE::CString& detail )
{GUCEF_TRACE;

    if ( CProductDocumentLoader::LOAD_OK != status )
        return status;
    if ( loaded.m_schemaVersion > CurrentSchemaVersion )
    {
        detail = "the content pack has the schema version " + CORE::ToString( loaded.m_schemaVersion ) + ", this code reads up to " + CORE::ToString( CurrentSchemaVersion );
        return CProductDocumentLoader::LOAD_NOT_VERIFIED;
    }
    if ( loaded.IsExpiredAt( atUtc ) )
    {
        detail = "the content pack expired";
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
CContentPack::LoadFromVfs( VFS::CVFS& vfs, const CORE::CString& vfsPath, const PATCHER::CTrustedKeySet& keys, UInt64 atUtc, CORE::CString& detail, const CORE::CString& codecName )
{GUCEF_TRACE;

    CContentPack loaded;
    return Accept( CProductDocumentLoader::LoadFromVfs( vfs, vfsPath, PATCHER::CSignedDocument::DOCUMENTKIND_CONTENT, keys, atUtc, codecName, loaded, detail ), loaded, atUtc, detail );
}

/*-------------------------------------------------------------------------*/

CProductDocumentLoader::TLoadStatus
CContentPack::LoadFromUri( const CORE::CString& uri, const PATCHER::CTrustedKeySet& keys, UInt64 atUtc, CORE::CString& detail, const CORE::CString& codecName )
{GUCEF_TRACE;

    CContentPack loaded;
    return Accept( CProductDocumentLoader::LoadFromUri( uri, PATCHER::CSignedDocument::DOCUMENTKIND_CONTENT, keys, atUtc, codecName, loaded, detail ), loaded, atUtc, detail );
}

/*-------------------------------------------------------------------------*/

CProductDocumentLoader::TLoadStatus
CContentPack::LoadFromBytes( const CORE::CDynamicBuffer& documentBytes, const CORE::CDynamicBuffer* signatureFile, const PATCHER::CTrustedKeySet& keys, UInt64 atUtc, CORE::CString& detail, const CORE::CString& codecName )
{GUCEF_TRACE;

    CContentPack loaded;
    return Accept( CProductDocumentLoader::ParseSigned( documentBytes, signatureFile, PATCHER::CSignedDocument::DOCUMENTKIND_CONTENT, keys, atUtc, codecName, loaded, detail ), loaded, atUtc, detail );
}

/*-------------------------------------------------------------------------*/

bool
CContentPack::Serialize( CORE::CDataNode& domRootNode                        ,
                         const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "format", FormatName );
    domRootNode.SetAttribute( "schemaVersion", m_schemaVersion );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "sequence", m_sequence );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "createdUtc", m_createdUtc );
    PATCHER::CReleaseDocumentRules::WriteUInt64( domRootNode, "expiresUtc", m_expiresUtc );

    CORE::CDataNode* products = domRootNode.AddChild( "products", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == products )
        return false;
    for ( size_t i=0; i<m_products.size(); ++i )
    {
        CORE::CDataNode* node = products->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !m_products[ i ].Serialize( *node, settings ) )
            return false;
    }
    CORE::CDataNode* news = domRootNode.AddChild( "news", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == news )
        return false;
    for ( size_t i=0; i<m_news.size(); ++i )
    {
        CORE::CDataNode* node = news->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !m_news[ i ].Serialize( *node, settings ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CContentPack::Deserialize( const CORE::CDataNode& domRootNode                  ,
                           const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CContentPack pack;
    if ( FormatName != PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "format" ) )
        return false;
    if ( !CProductDocumentRules::ReadBoundedUInt32( domRootNode, "schemaVersion", CurrentSchemaVersion, 0xFFFFFFFFu, pack.m_schemaVersion ) ||
         !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "sequence", true, 0, pack.m_sequence )                                    ||
         !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "createdUtc", true, 0, pack.m_createdUtc )                                ||
         !PATCHER::CReleaseDocumentRules::ReadUInt64( domRootNode, "expiresUtc", false, 0, pack.m_expiresUtc )                               )
        return false;

    const CORE::CDataNode* products = domRootNode.FindChild( "products" );
    if ( GUCEF_NULL != products )
    {
        if ( products->GetNrOfDirectChildNodes() > CProductDocumentRules::MaxProducts )
            return false;
        for ( CORE::CDataNode::const_iterator i = products->ConstBegin(); i != products->ConstEnd(); ++i )
        {
            CContentProductArt art;
            if ( GUCEF_NULL == (*i) || !art.Deserialize( *(*i), settings ) )
                return false;
            pack.m_products.push_back( art );
        }
    }
    const CORE::CDataNode* news = domRootNode.FindChild( "news" );
    if ( GUCEF_NULL != news )
    {
        if ( news->GetNrOfDirectChildNodes() > CProductDocumentRules::MaxNewsItems )
            return false;
        for ( CORE::CDataNode::const_iterator i = news->ConstBegin(); i != news->ConstEnd(); ++i )
        {
            CNewsItem item;
            if ( GUCEF_NULL == (*i) || !item.Deserialize( *(*i), settings ) )
                return false;
            pack.m_news.push_back( item );
        }
    }
    *this = pack;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CContentPack::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CContentPack( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CContentPack::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CContentPack";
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
