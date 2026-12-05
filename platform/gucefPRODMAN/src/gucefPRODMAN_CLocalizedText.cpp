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

#include "gucefPRODMAN_CLocalizedText.h"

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

const CORE::CString CLocalizedText::DefaultKey = "default";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLocalizedText::CLocalizedText( void )
    : CORE::CIDataNodeSerializable()
    , m_defaultText()
    , m_texts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLocalizedText::CLocalizedText( const CORE::CString& defaultText )
    : CORE::CIDataNodeSerializable()
    , m_defaultText( defaultText )
    , m_texts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLocalizedText::CLocalizedText( const CLocalizedText& src )
    : CORE::CIDataNodeSerializable( src )
    , m_defaultText( src.m_defaultText )
    , m_texts( src.m_texts )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLocalizedText::~CLocalizedText()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLocalizedText&
CLocalizedText::operator=( const CLocalizedText& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        m_defaultText = src.m_defaultText;
        m_texts = src.m_texts;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CLocalizedText::operator==( const CLocalizedText& other ) const
{GUCEF_TRACE;

    return m_defaultText == other.m_defaultText && m_texts == other.m_texts;
}

/*-------------------------------------------------------------------------*/

void
CLocalizedText::SetDefaultText( const CORE::CString& text )
{GUCEF_TRACE;

    m_defaultText = text;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLocalizedText::GetDefaultText( void ) const
{GUCEF_TRACE;

    return m_defaultText;
}

/*-------------------------------------------------------------------------*/

bool
CLocalizedText::SetText( const CORE::CString& language, const CORE::CString& text )
{GUCEF_TRACE;

    if ( language == DefaultKey || !CProductDocumentRules::IsLanguageTag( language ) )
        return false;
    m_texts[ language ] = text;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLocalizedText::GetText( const CORE::CString& language, CORE::CString& text ) const
{GUCEF_TRACE;

    CORE::CString::StringMap::const_iterator i = m_texts.find( language );
    if ( i == m_texts.end() )
        return false;
    text = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLocalizedText::GetLanguages( CORE::CString::StringVector& languages ) const
{GUCEF_TRACE;

    languages.clear();
    for ( CORE::CString::StringMap::const_iterator i = m_texts.begin(); i != m_texts.end(); ++i )
        languages.push_back( (*i).first );
}

/*-------------------------------------------------------------------------*/

UInt32
CLocalizedText::GetLanguageCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_texts.size();
}

/*-------------------------------------------------------------------------*/

bool
CLocalizedText::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_defaultText.IsNULLOrEmpty() && m_texts.empty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLocalizedText::GetPrimarySubtag( const CORE::CString& language )
{GUCEF_TRACE;

    const Int32 dash = language.HasChar( '-', true );
    return dash > 0 ? language.SubstrToIndex( (UInt32) dash, true ) : language;
}

/*-------------------------------------------------------------------------*/

bool
CLocalizedText::Resolve( const CORE::CString& language, const CORE::CString& fallbackLanguage, CORE::CString& text ) const
{GUCEF_TRACE;

    text.Clear();
    CORE::CString::StringVector attempts;
    if ( !language.IsNULLOrEmpty() )
    {
        attempts.push_back( language );
        attempts.push_back( GetPrimarySubtag( language ) );
    }
    if ( !fallbackLanguage.IsNULLOrEmpty() )
    {
        attempts.push_back( fallbackLanguage );
        attempts.push_back( GetPrimarySubtag( fallbackLanguage ) );
    }
    for ( size_t i=0; i<attempts.size(); ++i )
    {
        CORE::CString::StringMap::const_iterator found = m_texts.find( attempts[ i ] );
        if ( found != m_texts.end() && !(*found).second.IsNULLOrEmpty() )
        {
            text = (*found).second;
            return true;
        }
    }
    if ( !m_defaultText.IsNULLOrEmpty() )
    {
        text = m_defaultText;
        return true;
    }
    for ( CORE::CString::StringMap::const_iterator i = m_texts.begin(); i != m_texts.end(); ++i )
    {
        if ( !(*i).second.IsNULLOrEmpty() )
        {
            text = (*i).second;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CLocalizedText::Validate( const CORE::CString& where, UInt32 maxBytes, bool multiline, CORE::CString::StringVector& problems ) const
{GUCEF_TRACE;

    if ( m_texts.size() > CProductDocumentRules::MaxLanguagesPerText )
        CProductDocumentRules::AddProblem( problems, where, "the text has more than " + CORE::ToString( CProductDocumentRules::MaxLanguagesPerText ) + " languages" );
    const bool defaultOk = multiline ? CProductDocumentRules::IsMultilineText( m_defaultText, maxBytes, true ) : CProductDocumentRules::IsText( m_defaultText, maxBytes, true );
    if ( !defaultOk )
        CProductDocumentRules::AddProblem( problems, where, "the default text is not valid text of at most " + CORE::ToString( maxBytes ) + " bytes" );
    for ( CORE::CString::StringMap::const_iterator i = m_texts.begin(); i != m_texts.end(); ++i )
    {
        if ( !CProductDocumentRules::IsLanguageTag( (*i).first ) )
            CProductDocumentRules::AddProblem( problems, where, "\"" + (*i).first + "\" is not a language tag" );
        const bool ok = multiline ? CProductDocumentRules::IsMultilineText( (*i).second, maxBytes, true ) : CProductDocumentRules::IsText( (*i).second, maxBytes, true );
        if ( !ok )
            CProductDocumentRules::AddProblem( problems, where, "the text for \"" + (*i).first + "\" is not valid text of at most " + CORE::ToString( maxBytes ) + " bytes" );
    }
}

/*-------------------------------------------------------------------------*/

bool
CLocalizedText::Serialize( CORE::CDataNode& domRootNode                        ,
                           const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    if ( !m_defaultText.IsNULLOrEmpty() )
        domRootNode.SetAttribute( DefaultKey, m_defaultText );
    for ( CORE::CString::StringMap::const_iterator i = m_texts.begin(); i != m_texts.end(); ++i )
        domRootNode.SetAttribute( (*i).first, (*i).second );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLocalizedText::Deserialize( const CORE::CDataNode& domRootNode                  ,
                             const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CLocalizedText value;
    if ( domRootNode.GetAttCount() + domRootNode.GetNrOfDirectChildNodes() > CProductDocumentRules::MaxLanguagesPerText + 1 )
        return false;
    for ( UInt32 a=0; a<domRootNode.GetAttCount(); ++a )
    {
        const CORE::CDataNode::TKeyValuePair* attribute = domRootNode.GetAttribute( a );
        if ( GUCEF_NULL == attribute )
            return false;
        const CORE::CString text = attribute->second.AsString( CORE::CString::Empty, false );
        if ( attribute->first == DefaultKey )
            value.m_defaultText = text;
        else
        if ( !value.SetText( attribute->first, text ) )
            return false;
    }
    for ( CORE::CDataNode::const_iterator c = domRootNode.ConstBegin(); c != domRootNode.ConstEnd(); ++c )
    {
        const CORE::CDataNode* child = (*c);
        if ( GUCEF_NULL == child || child->GetNrOfDirectChildNodes() > 0 || child->GetAttCount() > 0 )
            return false;
        const CORE::CString text = child->GetValue().AsString( CORE::CString::Empty, false );
        if ( child->GetName() == DefaultKey )
            value.m_defaultText = text;
        else
        if ( !value.SetText( child->GetName(), text ) )
            return false;
    }
    // a plain text instead of an object is the default text; so is the value of the node itself
    if ( value.IsEmpty() )
        value.m_defaultText = domRootNode.GetValue().AsString( CORE::CString::Empty, false );
    *this = value;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CLocalizedText::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CLocalizedText( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLocalizedText::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CLocalizedText";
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
