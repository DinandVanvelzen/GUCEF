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

#include "gucefPRODMAN_CContentProductArt.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CContentProductArt::CContentProductArt( void )
    : CORE::CIDataNodeSerializable()
    , m_productId()
    , m_accentColour()
    , m_logoPath()
    , m_iconPath()
    , m_heroes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CContentProductArt::CContentProductArt( const CContentProductArt& src )
    : CORE::CIDataNodeSerializable( src )
    , m_productId( src.m_productId )
    , m_accentColour( src.m_accentColour )
    , m_logoPath( src.m_logoPath )
    , m_iconPath( src.m_iconPath )
    , m_heroes( src.m_heroes )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CContentProductArt::~CContentProductArt()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CContentProductArt&
CContentProductArt::operator=( const CContentProductArt& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_productId = src.m_productId;
        m_accentColour = src.m_accentColour;
        m_logoPath = src.m_logoPath;
        m_iconPath = src.m_iconPath;
        m_heroes = src.m_heroes;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CContentProductArt::operator==( const CContentProductArt& other ) const
{GUCEF_TRACE;

    return m_productId == other.m_productId && m_accentColour == other.m_accentColour && m_logoPath == other.m_logoPath &&
           m_iconPath == other.m_iconPath && m_heroes == other.m_heroes;
}

/*-------------------------------------------------------------------------*/

void CContentProductArt::SetProductId( const CORE::CString& productId ) {GUCEF_TRACE; m_productId = productId; }
const CORE::CString& CContentProductArt::GetProductId( void ) const {GUCEF_TRACE; return m_productId; }
void CContentProductArt::SetAccentColour( const CORE::CString& accentColour ) {GUCEF_TRACE; m_accentColour = accentColour; }
const CORE::CString& CContentProductArt::GetAccentColour( void ) const {GUCEF_TRACE; return m_accentColour; }
void CContentProductArt::SetLogoPath( const CORE::CString& logoPath ) {GUCEF_TRACE; m_logoPath = logoPath; }
const CORE::CString& CContentProductArt::GetLogoPath( void ) const {GUCEF_TRACE; return m_logoPath; }
void CContentProductArt::SetIconPath( const CORE::CString& iconPath ) {GUCEF_TRACE; m_iconPath = iconPath; }
const CORE::CString& CContentProductArt::GetIconPath( void ) const {GUCEF_TRACE; return m_iconPath; }
void CContentProductArt::SetHeroes( const CContentHeroImage::TVector& heroes ) {GUCEF_TRACE; m_heroes = heroes; }
const CContentHeroImage::TVector& CContentProductArt::GetHeroes( void ) const {GUCEF_TRACE; return m_heroes; }
void CContentProductArt::AddHero( const CContentHeroImage& hero ) {GUCEF_TRACE; m_heroes.push_back( hero ); }

/*-------------------------------------------------------------------------*/

bool
CContentProductArt::FindNearestHero( UInt32 panelWidth, UInt32 panelHeight, CContentHeroImage& hero ) const
{GUCEF_TRACE;

    if ( m_heroes.empty() )
        return false;
    size_t best = 0;
    Float64 bestDistance = m_heroes[ 0 ].GetAspectDistance( panelWidth, panelHeight );
    for ( size_t i=1; i<m_heroes.size(); ++i )
    {
        const Float64 distance = m_heroes[ i ].GetAspectDistance( panelWidth, panelHeight );
        if ( distance < bestDistance )
        {
            best = i;
            bestDistance = distance;
        }
    }
    hero = m_heroes[ best ];
    return true;
}

/*-------------------------------------------------------------------------*/

void
CContentProductArt::Validate( const CORE::CString& where, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    const CORE::CString at = where + ( m_productId.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + m_productId + ")" );
    if ( !CProductDocumentRules::IsIdentifier( m_productId ) )
        CProductDocumentRules::AddProblem( problems, at, "the product id \"" + m_productId + "\" is not an identifier" );
    if ( !CProductDocumentRules::IsColour( m_accentColour, true ) )
        CProductDocumentRules::AddProblem( problems, at, "the accent colour \"" + m_accentColour + "\" is not #RRGGBB or #RRGGBBAA" );
    if ( !CProductDocumentRules::IsRelativePath( m_logoPath, true ) )
        CProductDocumentRules::AddProblem( problems, at, "the logo path is not a relative path" );
    if ( !CProductDocumentRules::IsRelativePath( m_iconPath, true ) )
        CProductDocumentRules::AddProblem( problems, at, "the icon path is not a relative path" );
    if ( m_heroes.size() > CProductDocumentRules::MaxHeroImagesPerProduct )
        CProductDocumentRules::AddProblem( problems, at, "more than " + CORE::ToString( CProductDocumentRules::MaxHeroImagesPerProduct ) + " hero images" );
    for ( size_t i=0; i<m_heroes.size(); ++i )
        m_heroes[ i ].Validate( at, problems );
}

/*-------------------------------------------------------------------------*/

bool
CContentProductArt::Serialize( CORE::CDataNode& domRootNode                        ,
                               const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "productId", m_productId );
    if ( !m_accentColour.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "accentColour", m_accentColour );
    if ( !m_logoPath.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "logo", m_logoPath );
    if ( !m_iconPath.IsNULLOrEmpty() )
        domRootNode.SetAttribute( "icon", m_iconPath );
    if ( m_heroes.empty() )
        return true;
    CORE::CDataNode* list = domRootNode.AddChild( "heroes", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == list )
        return false;
    for ( size_t i=0; i<m_heroes.size(); ++i )
    {
        CORE::CDataNode* node = list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !m_heroes[ i ].Serialize( *node, settings ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CContentProductArt::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                 const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CContentProductArt art;
    art.m_productId = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "productId" );
    art.m_accentColour = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "accentColour" );
    art.m_logoPath = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "logo" );
    art.m_iconPath = PATCHER::CReleaseDocumentRules::ReadString( domRootNode, "icon" );
    const CORE::CDataNode* list = domRootNode.FindChild( "heroes" );
    if ( GUCEF_NULL != list )
    {
        if ( list->GetNrOfDirectChildNodes() > CProductDocumentRules::MaxHeroImagesPerProduct )
            return false;
        for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
        {
            CContentHeroImage hero;
            if ( GUCEF_NULL == (*i) || !hero.Deserialize( *(*i), settings ) )
                return false;
            art.m_heroes.push_back( hero );
        }
    }
    *this = art;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CContentProductArt::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CContentProductArt( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CContentProductArt::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CContentProductArt";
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
