/*
 *  AssetConverterLib: the result of an operation on pack projects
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

#include "AssetConverterLib_CPackProjectOperationResult.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPackProjectOperationResult::CodeUnknownOperation = "unknown-operation";
const CORE::CString CPackProjectOperationResult::CodeArguments = "invalid-arguments";
const CORE::CString CPackProjectOperationResult::CodeRefused = "refused";
const CORE::CString CPackProjectOperationResult::CodeNotAvailable = "not-available";
const CORE::CString CPackProjectOperationResult::CodeCancelled = "cancelled";
const CORE::CString CPackProjectOperationResult::CodeBusy = "busy";
const CORE::CString CPackProjectOperationResult::CodeExists = "exists";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectOperationResult::CPackProjectOperationResult( void )
    : m_success( false )
    , m_code()
    , m_message()
    , m_document()
    , m_problems()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPackProjectOperationResult::SetError( const CORE::CString& errorCode, const CORE::CString& errorMessage )
{GUCEF_TRACE;

    m_success = false;
    m_code = errorCode;
    m_message = errorMessage;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectOperationResult::SetProblems( const TPackProjectProblemVector& found, const CORE::CString& fallbackCode, const CORE::CString& fallbackMessage )
{GUCEF_TRACE;

    m_problems = found;
    for ( size_t p=0; p<found.size(); ++p )
    {
        if ( PACKPROBLEMSEVERITY_ERROR != found[ p ].GetSeverity() )
            continue;
        SetError( found[ p ].GetCode(), found[ p ].GetText() );
        return;
    }
    SetError( fallbackCode, fallbackMessage );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectOperationResult::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "success", m_success );
    if ( !m_success )
    {
        node.SetAttribute( "code", m_code );
        node.SetAttribute( "message", m_message );
    }
    if ( CPackProject::HasMembers( m_document ) )
        CPackProject::WriteObject( node, "result", m_document );
    if ( !m_problems.empty() && GUCEF_NULL == m_document.FindChild( "problems" ) )
    {
        CORE::CDataNode* array = node.AddChild( "problems", GUCEF_DATATYPE_ARRAY );
        for ( size_t p=0; p<m_problems.size(); ++p )
            m_problems[ p ].Serialize( *array->AddChild( CORE::CString::Empty ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectOperationResult::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    if ( node.GetAttributeValueOrChildValueByName( "success" ).IsNULLOrEmpty() )
        return false;
    m_success = CPackProject::ReadFlag( node, "success", false );
    m_code = CPackProject::ReadText( node, "code" );
    m_message = CPackProject::ReadText( node, "message" );
    m_document = CORE::CDataNode( "result", GUCEF_DATATYPE_OBJECT );
    CPackProject::ReadObject( node, "result", m_document );
    m_problems.clear();
    const CORE::CDataNode* array = node.FindChild( "problems" );
    if ( GUCEF_NULL == array )
        array = m_document.FindChild( "problems" );
    for ( CORE::CDataNode::const_iterator p = GUCEF_NULL != array ? array->ConstBegin() : node.ConstEnd(); GUCEF_NULL != array && p != array->ConstEnd(); ++p )
    {
        CPackProjectProblem problem;
        if ( !problem.Deserialize( *(*p) ) )
            return false;
        m_problems.push_back( problem );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
