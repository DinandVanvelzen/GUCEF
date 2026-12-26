/*
 *  AssetConverterLib: what an import of a mapping table changes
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#include "AssetConverterLib_CPackProjectTableImport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

namespace {

void
WriteNames( CORE::CDataNode& node, const CORE::CString& name, const CORE::CString::StringVector& names )
{GUCEF_TRACE;

    CORE::CDataNode* array = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<names.size(); ++i )
        array->AddValueAsChild( names[ i ] );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectTableImport::CPackProjectTableImport( void )
    : m_addedItems()
    , m_changedItems()
    , m_removedItems()
    , m_missingItems()
    , m_unknownColumns()
    , m_problems()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackProjectTableImport::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    WriteNames( node, "addedItems", m_addedItems );
    WriteNames( node, "changedItems", m_changedItems );
    WriteNames( node, "removedItems", m_removedItems );
    WriteNames( node, "missingItems", m_missingItems );
    WriteNames( node, "unknownColumns", m_unknownColumns );
    CORE::CDataNode* array = node.AddChild( "problems", GUCEF_DATATYPE_ARRAY );
    bool success = true;
    for ( size_t i=0; i<m_problems.size(); ++i )
        success = m_problems[ i ].Serialize( *array->AddChild( CORE::CString::Empty ) ) && success;
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectTableImport::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    CPackProject::ReadTextList( node, "addedItems", m_addedItems );
    CPackProject::ReadTextList( node, "changedItems", m_changedItems );
    CPackProject::ReadTextList( node, "removedItems", m_removedItems );
    CPackProject::ReadTextList( node, "missingItems", m_missingItems );
    CPackProject::ReadTextList( node, "unknownColumns", m_unknownColumns );
    m_problems.clear();
    bool success = true;
    const CORE::CDataNode* array = node.FindChild( "problems" );
    if ( GUCEF_NULL != array )
    {
        CORE::CDataNode::const_iterator i = array->ConstBegin();
        while ( i != array->ConstEnd() )
        {
            m_problems.push_back( CPackProjectProblem() );
            success = m_problems.back().Deserialize( *(*i) ) && success;
            ++i;
        }
    }
    return success;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
