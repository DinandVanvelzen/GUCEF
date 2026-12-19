/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
 *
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

#ifndef GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#include "gucefBEHAVETREE_CBehaveConfigSupport.h"
#define GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#endif /* GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEDOCUMENTFILE_H
#include "gucefBEHAVETREE_CBehaveDocumentFile.h"
#define GUCEF_BEHAVETREE_CBEHAVEDOCUMENTFILE_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEDOCUMENTFILE_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */


#include "gucefBEHAVETREE_CBlackboardDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString CBlackboardDefinition::FormatName = "gupbb";
const CString CBlackboardDefinition::FileExtension = ".gupbb";
const CString CBlackboardDefinition::DefaultCodecName = "json";
const UInt32 CBlackboardDefinition::FormatVersion = 1;

/*-------------------------------------------------------------------------*/

CBlackboardDefinition::CBlackboardDefinition( void )
    : CORE::CIConfigurable()
    , m_name()
    , m_parentName()
    , m_keys()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBlackboardDefinition::CBlackboardDefinition( const CString& name )
    : CORE::CIConfigurable()
    , m_name( name )
    , m_parentName()
    , m_keys()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBlackboardDefinition::~CBlackboardDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CBlackboardDefinition::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardDefinition::SetName( const CString& name )
{GUCEF_TRACE;

    m_name = name;
}

/*-------------------------------------------------------------------------*/

const CString&
CBlackboardDefinition::GetParentName( void ) const
{GUCEF_TRACE;

    return m_parentName;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardDefinition::SetParentName( const CString& parentName )
{GUCEF_TRACE;

    m_parentName = parentName;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardDefinition::Clear( void )
{GUCEF_TRACE;

    m_name.Clear();
    m_parentName.Clear();
    m_keys.clear();
}

/*-------------------------------------------------------------------------*/

void
CBlackboardDefinition::AddKey( const CBlackboardKeyDefinition& key )
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( FindKeyIndex( key.GetName(), index ) )
        m_keys[ index ] = key;
    else
        m_keys.push_back( key );
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardDefinition::FindKeyIndex( const CString& name, UInt32& index ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_keys.size(); ++i )
    {
        if ( m_keys[ i ].GetName() == name )
        {
            index = (UInt32) i;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const CBlackboardKeyDefinition*
CBlackboardDefinition::FindKey( const CString& name ) const
{GUCEF_TRACE;

    UInt32 index = 0;
    if ( FindKeyIndex( name, index ) )
        return &m_keys[ index ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CBlackboardDefinition::TKeyVector&
CBlackboardDefinition::GetKeys( void ) const
{GUCEF_TRACE;

    return m_keys;
}

/*-------------------------------------------------------------------------*/

void
CBlackboardDefinition::MergeParent( const CBlackboardDefinition& parent )
{GUCEF_TRACE;

    TKeyVector merged;
    for ( size_t i=0; i<parent.m_keys.size(); ++i )
    {
        UInt32 index = 0;
        if ( !FindKeyIndex( parent.m_keys[ i ].GetName(), index ) )
            merged.push_back( parent.m_keys[ i ] );
    }
    for ( size_t i=0; i<m_keys.size(); ++i )
        merged.push_back( m_keys[ i ] );
    m_keys = merged;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardDefinition::Validate( CString& problem ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_keys.size(); ++i )
    {
        if ( m_keys[ i ].GetName().IsNULLOrEmpty() )
        {
            problem = "a key has no name";
            return false;
        }
        for ( size_t j=i+1; j<m_keys.size(); ++j )
        {
            if ( m_keys[ j ].GetName() == m_keys[ i ].GetName() )
            {
                problem = "the key name \"" + m_keys[ i ].GetName() + "\" is used more than once";
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardDefinition::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    const CORE::CDataNode& document = CBehaveDocumentFile::FindDocument( config );

    const CString format = CBehaveConfigSupport::ReadString( document, "format", FormatName );
    if ( format != FormatName )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BlackboardDefinition: the document has the format \"" << format << "\" instead of \"" << FormatName << "\"" );
        return false;
    }
    const UInt32 version = CBehaveConfigSupport::ReadUInt32( document, "version", FormatVersion );
    if ( version > FormatVersion )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "BlackboardDefinition: the document has version " << version << ", this reader knows version " << FormatVersion << ", members it does not know are ignored" );
    }

    CBlackboardDefinition parsed;
    parsed.m_name = CBehaveConfigSupport::ReadString( document, "name" );
    parsed.m_parentName = CBehaveConfigSupport::ReadString( document, "parent" );
    const CORE::CDataNode* keysNode = document.FindChild( "keys" );
    if ( GUCEF_NULL != keysNode )
    {
        for ( CORE::CDataNode::const_iterator i = keysNode->ConstBegin(); i != keysNode->ConstEnd(); ++i )
        {
            CBlackboardKeyDefinition key;
            if ( !key.Deserialize( *(*i) ) )
                return false;
            if ( GUCEF_NULL != parsed.FindKey( key.GetName() ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BlackboardDefinition: the key name \"" << key.GetName() << "\" is used more than once" );
                return false;
            }
            parsed.m_keys.push_back( key );
        }
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardDefinition::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BlackboardDefinition: Cannot write an invalid definition: " << problem );
        return false;
    }

    if ( !config.SetAttribute( "format", FormatName ) || !config.SetAttribute( "version", FormatVersion ) )
        return false;
    if ( !CBehaveConfigSupport::WriteString( config, "name", m_name ) || !CBehaveConfigSupport::WriteString( config, "parent", m_parentName ) )
        return false;

    CORE::CDataNode* keysNode = config.AddChild( "keys", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == keysNode )
        return false;
    for ( size_t i=0; i<m_keys.size(); ++i )
    {
        CORE::CDataNode* node = keysNode->AddChild( "key", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node || !m_keys[ i ].Serialize( *node ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CBlackboardDefinition::MakeFileName( const CString& name, const CString& codecName )
{GUCEF_TRACE;

    return CBehaveDocumentFile::MakeFileName( name, FileExtension, codecName );
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardDefinition::LoadFromFile( const CString& path )
{GUCEF_TRACE;

    CORE::CDataNode document;
    return CBehaveDocumentFile::LoadTree( path, document ) && LoadConfig( document );
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardDefinition::SaveToFile( const CString& path ) const
{GUCEF_TRACE;

    CORE::CDataNode document;
    return SaveConfig( document ) && CBehaveDocumentFile::StoreTree( path, document );
}

/*-------------------------------------------------------------------------*/

const CString&
CBlackboardDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString typeName = "GUCEF::BEHAVETREE::CBlackboardDefinition";
    return typeName;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardDefinition::operator==( const CBlackboardDefinition& other ) const
{GUCEF_TRACE;

    if ( m_name != other.m_name || m_parentName != other.m_parentName || m_keys.size() != other.m_keys.size() )
        return false;
    for ( size_t i=0; i<m_keys.size(); ++i )
        if ( m_keys[ i ] != other.m_keys[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlackboardDefinition::operator!=( const CBlackboardDefinition& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
