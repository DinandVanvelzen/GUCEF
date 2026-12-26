/*
 *  AssetConverterLib: the result of a step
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

#include "AssetConverterLib_CPackBuildStepResult.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildStepResult::CPackBuildStepResult( void )
    : m_success( false )
    , m_files()
    , m_mainFile()
    , m_contentClass()
    , m_reachedRate( 0.0 )
    , m_details()
    , m_problems()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildStepResult::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "success", m_success );
    CPackProject::WriteTextList( node, "files", m_files );
    CPackProject::WriteText( node, "mainFile", m_mainFile );
    CPackProject::WriteText( node, "contentClass", m_contentClass );
    if ( m_reachedRate > 0.0 )
        node.SetAttribute( "reachedRate", CORE::CVariant( m_reachedRate ) );
    CPackProject::WriteObject( node, "details", m_details );
    if ( m_problems.empty() )
        return true;
    CORE::CDataNode* array = node.AddChild( "problems", GUCEF_DATATYPE_ARRAY );
    bool written = true;
    for ( size_t i=0; i<m_problems.size(); ++i )
        written = m_problems[ i ].Serialize( *array->AddChild( CORE::CString::Empty ) ) && written;
    return written;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildStepResult::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_success = CPackProject::ReadFlag( node, "success", false );
    m_files.clear();
    CPackProject::ReadTextList( node, "files", m_files );
    m_mainFile = CPackProject::ReadText( node, "mainFile" );
    m_contentClass = CPackProject::ReadText( node, "contentClass" );
    m_reachedRate = node.GetAttributeValueOrChildValueByName( "reachedRate" ).AsFloat64( 0.0 );
    CPackProject::ReadObject( node, "details", m_details );
    m_problems.clear();
    const CORE::CDataNode* array = node.FindChild( "problems" );
    if ( GUCEF_NULL == array )
        return true;
    bool read = true;
    CORE::CDataNode::const_iterator i = array->ConstBegin();
    while ( i != array->ConstEnd() )
    {
        m_problems.push_back( CPackProjectProblem() );
        read = m_problems.back().Deserialize( *(*i) ) && read;
        ++i;
    }
    return read;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
