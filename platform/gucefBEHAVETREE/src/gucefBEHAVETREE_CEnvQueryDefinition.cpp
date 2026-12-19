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

#ifndef GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#include "gucefBEHAVETREE_CBehaveEnumNames.h"
#define GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H ? */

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


#include "gucefBEHAVETREE_CEnvQueryDefinition.h"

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

const CString CEnvQueryDefinition::FormatName = "gupeqs";
const CString CEnvQueryDefinition::FileExtension = ".gupeqs";
const CString CEnvQueryDefinition::DefaultCodecName = "json";
const UInt32 CEnvQueryDefinition::FormatVersion = 1;

/*-------------------------------------------------------------------------*/

CEnvQueryDefinition::CEnvQueryDefinition( void )
    : CORE::CIConfigurable()
    , m_name()
    , m_runMode( ENVQUERYRUN_ALL_MATCHING )
    , m_options()
    , m_parameters()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEnvQueryDefinition::CEnvQueryDefinition( const CString& name )
    : CORE::CIConfigurable()
    , m_name( name )
    , m_runMode( ENVQUERYRUN_ALL_MATCHING )
    , m_options()
    , m_parameters()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CEnvQueryDefinition::~CEnvQueryDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CEnvQueryDefinition::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryDefinition::SetName( const CString& name )
{GUCEF_TRACE;

    m_name = name;
}

/*-------------------------------------------------------------------------*/

TEnvQueryRunMode
CEnvQueryDefinition::GetRunMode( void ) const
{GUCEF_TRACE;

    return m_runMode;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryDefinition::SetRunMode( const TEnvQueryRunMode runMode )
{GUCEF_TRACE;

    m_runMode = runMode;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryDefinition::AddOption( const CEnvQueryOptionDefinition& option )
{GUCEF_TRACE;

    m_options.push_back( option );
}

/*-------------------------------------------------------------------------*/

const CEnvQueryDefinition::TOptionVector&
CEnvQueryDefinition::GetOptions( void ) const
{GUCEF_TRACE;

    return m_options;
}

/*-------------------------------------------------------------------------*/

void
CEnvQueryDefinition::SetParameter( const CString& name, const Float32 value )
{GUCEF_TRACE;

    m_parameters[ name ] = value;
}

/*-------------------------------------------------------------------------*/

const CEnvQueryDefinition::TParameterMap&
CEnvQueryDefinition::GetParameters( void ) const
{GUCEF_TRACE;

    return m_parameters;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryDefinition::Validate( CString& problem ) const
{GUCEF_TRACE;

    if ( m_options.empty() )
    {
        problem = "the query has no options";
        return false;
    }
    for ( size_t i=0; i<m_options.size(); ++i )
    {
        const CEnvQueryGeneratorDefinition& generator = m_options[ i ].GetGenerator();
        if ( ENVQUERYGENERATOR_ACTORS_OF_CLASS == generator.GetGeneratorType() && generator.GetClassName().IsNULLOrEmpty() )
        {
            problem = "an actors of class generator has no class name";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryDefinition::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    const CORE::CDataNode& document = CBehaveDocumentFile::FindDocument( config );

    const CString format = CBehaveConfigSupport::ReadString( document, "format", FormatName );
    if ( format != FormatName )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EnvQueryDefinition: the document has the format \"" << format << "\" instead of \"" << FormatName << "\"" );
        return false;
    }
    const UInt32 version = CBehaveConfigSupport::ReadUInt32( document, "version", FormatVersion );
    if ( version > FormatVersion )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "EnvQueryDefinition: the document has version " << version << ", this reader knows version " << FormatVersion << ", members it does not know are ignored" );
    }

    CEnvQueryDefinition parsed;
    parsed.m_name = CBehaveConfigSupport::ReadString( document, "name" );
    const CString runModeName = CBehaveConfigSupport::ReadString( document, "runMode", "allMatching" );
    if ( !CBehaveEnumNames::FromString( runModeName, parsed.m_runMode ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EnvQueryDefinition: the run mode \"" << runModeName << "\" is not known" );
        return false;
    }

    const CORE::CDataNode* parametersNode = document.FindChild( "parameters" );
    if ( GUCEF_NULL != parametersNode )
    {
        for ( UInt32 i=0; i<parametersNode->GetAttCount(); ++i )
        {
            const CORE::CDataNode::TKeyValuePair* attribute = parametersNode->GetAttribute( i );
            if ( GUCEF_NULL != attribute )
                parsed.m_parameters[ attribute->first ] = attribute->second.AsFloat32( 0.0f, true );
        }
    }

    const CORE::CDataNode* optionsNode = document.FindChild( "options" );
    if ( GUCEF_NULL != optionsNode )
    {
        for ( CORE::CDataNode::const_iterator i = optionsNode->ConstBegin(); i != optionsNode->ConstEnd(); ++i )
        {
            CEnvQueryOptionDefinition option;
            if ( !option.Deserialize( *(*i) ) )
                return false;
            parsed.m_options.push_back( option );
        }
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryDefinition::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EnvQueryDefinition: Cannot write an invalid query: " << problem );
        return false;
    }

    if ( !config.SetAttribute( "format", FormatName ) || !config.SetAttribute( "version", FormatVersion ) ||
         !CBehaveConfigSupport::WriteString( config, "name", m_name ) ||
         !CBehaveConfigSupport::WriteText( config, "runMode", CBehaveEnumNames::ToString( m_runMode ), "allMatching" ) )
        return false;

    if ( !m_parameters.empty() )
    {
        CORE::CDataNode* parametersNode = config.AddChild( "parameters", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == parametersNode )
            return false;
        for ( TParameterMap::const_iterator i = m_parameters.begin(); i != m_parameters.end(); ++i )
            if ( !parametersNode->SetAttribute( (*i).first, (*i).second ) )
                return false;
    }

    CORE::CDataNode* optionsNode = config.AddChild( "options", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == optionsNode )
        return false;
    for ( size_t i=0; i<m_options.size(); ++i )
    {
        CORE::CDataNode* optionNode = optionsNode->AddChild( "option", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == optionNode || !m_options[ i ].Serialize( *optionNode ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CEnvQueryDefinition::MakeFileName( const CString& name, const CString& codecName )
{GUCEF_TRACE;

    return CBehaveDocumentFile::MakeFileName( name, FileExtension, codecName );
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryDefinition::LoadFromFile( const CString& path )
{GUCEF_TRACE;

    CORE::CDataNode document;
    return CBehaveDocumentFile::LoadTree( path, document ) && LoadConfig( document );
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryDefinition::SaveToFile( const CString& path ) const
{GUCEF_TRACE;

    CORE::CDataNode document;
    return SaveConfig( document ) && CBehaveDocumentFile::StoreTree( path, document );
}

/*-------------------------------------------------------------------------*/

const CString&
CEnvQueryDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString typeName = "GUCEF::BEHAVETREE::CEnvQueryDefinition";
    return typeName;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryDefinition::operator==( const CEnvQueryDefinition& other ) const
{GUCEF_TRACE;

    if ( m_name != other.m_name || m_runMode != other.m_runMode || m_options.size() != other.m_options.size() || m_parameters != other.m_parameters )
        return false;
    for ( size_t i=0; i<m_options.size(); ++i )
        if ( m_options[ i ] != other.m_options[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CEnvQueryDefinition::operator!=( const CEnvQueryDefinition& other ) const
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
