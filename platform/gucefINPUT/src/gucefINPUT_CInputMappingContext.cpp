/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_INPUT_CINPUTCONFIGSUPPORT_H
#include "gucefINPUT_CInputConfigSupport.h"
#define GUCEF_INPUT_CINPUTCONFIGSUPPORT_H
#endif /* GUCEF_INPUT_CINPUTCONFIGSUPPORT_H ? */

#include "gucefINPUT_CInputMappingContext.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInputMappingContext::CInputMappingContext( void )
    : name()
    , priority( 0 )
    , mappings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInputMappingContext::CInputMappingContext( const CString& contextName, const Int32 contextPriority )
    : name( contextName )
    , priority( contextPriority )
    , mappings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CInputMappingContext::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CInputMappingContext parsed;
    parsed.name = CInputConfigSupport::ReadString( node, "name" );
    if ( parsed.name.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputMappingContext: a context has no name" );
        return false;
    }
    parsed.priority = CInputConfigSupport::ReadInt32( node, "priority", 0 );

    const CORE::CDataNode* mappingsNode = node.FindChild( "mappings" );
    if ( GUCEF_NULL != mappingsNode )
    {
        for ( CORE::CDataNode::const_iterator i = mappingsNode->ConstBegin(); i != mappingsNode->ConstEnd(); ++i )
        {
            CInputMapping mapping;
            if ( !mapping.Deserialize( *(*i) ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "InputMappingContext: context \"" << parsed.name << "\" has a mapping that cannot be read" );
                return false;
            }
            parsed.mappings.push_back( mapping );
        }
    }

    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputMappingContext::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() )
        return false;

    if ( !node.SetAttribute( "name", name ) || !CInputConfigSupport::WriteInt32( node, "priority", priority, 0 ) )
        return false;

    if ( !mappings.empty() )
    {
        CORE::CDataNode* mappingsNode = node.AddChild( "mappings", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == mappingsNode )
            return false;
        for ( size_t i=0; i<mappings.size(); ++i )
        {
            CORE::CDataNode* mappingNode = mappingsNode->AddChild( "mapping", GUCEF_DATATYPE_OBJECT );
            if ( GUCEF_NULL == mappingNode || !mappings[ i ].Serialize( *mappingNode ) )
                return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CInputMappingContext::AddMapping( const CInputMapping& mapping )
{GUCEF_TRACE;

    mappings.push_back( mapping );
}

/*-------------------------------------------------------------------------*/

void
CInputMappingContext::AddMapping( const CString& actionName, const CInputControlPath& control )
{GUCEF_TRACE;

    mappings.push_back( CInputMapping( actionName, control ) );
}

/*-------------------------------------------------------------------------*/

CInputMappingContext::TMappingVector
CInputMappingContext::FindMappings( const CString& actionName ) const
{GUCEF_TRACE;

    TMappingVector found;
    for ( size_t i=0; i<mappings.size(); ++i )
        if ( mappings[ i ].actionName == actionName )
            found.push_back( mappings[ i ] );
    return found;
}

/*-------------------------------------------------------------------------*/

bool
CInputMappingContext::operator==( const CInputMappingContext& other ) const
{GUCEF_TRACE;

    if ( name != other.name || priority != other.priority || mappings.size() != other.mappings.size() )
        return false;
    for ( size_t i=0; i<mappings.size(); ++i )
        if ( mappings[ i ] != other.mappings[ i ] )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInputMappingContext::operator!=( const CInputMappingContext& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
