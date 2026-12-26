/*
 *  AssetConverterLib: a problem of a pack project, a plan or a build, with a stable code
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

#include "AssetConverterLib_CPackProjectProblem.h"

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

const CORE::CString CPackProjectProblem::CodeSchema = "schema";
const CORE::CString CPackProjectProblem::CodeVersion = "format-version";
const CORE::CString CPackProjectProblem::CodeSecretMember = "secret-member";
const CORE::CString CPackProjectProblem::CodeUnreadable = "unreadable";
const CORE::CString CPackProjectProblem::CodeDuplicateId = "duplicate-id";
const CORE::CString CPackProjectProblem::CodeUnknownId = "unknown-id";
const CORE::CString CPackProjectProblem::CodePath = "path";
const CORE::CString CPackProjectProblem::CodePathConflict = "path-conflict";
const CORE::CString CPackProjectProblem::CodePathCase = "path-case";
const CORE::CString CPackProjectProblem::CodeItemOpen = "item-open";
const CORE::CString CPackProjectProblem::CodeItemChanged = "item-changed";
const CORE::CString CPackProjectProblem::CodeItemUnavailable = "item-unavailable";
const CORE::CString CPackProjectProblem::CodeCodecMissing = "codec-missing";
const CORE::CString CPackProjectProblem::CodeCookerMissing = "cooker-missing";
const CORE::CString CPackProjectProblem::CodeRuntimeCodec = "runtime-codec";
const CORE::CString CPackProjectProblem::CodeProfile = "profile";
const CORE::CString CPackProjectProblem::CodeLossySource = "lossy-source";
const CORE::CString CPackProjectProblem::CodeReference = "reference";
const CORE::CString CPackProjectProblem::CodeStepFailed = "step-failed";
const CORE::CString CPackProjectProblem::CodeKey = "key";
const CORE::CString CPackProjectProblem::CodeLocked = "locked";
const CORE::CString CPackProjectProblem::CodeRevision = "revision";
const CORE::CString CPackProjectProblem::CodeOutput = "output";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectProblem::CPackProjectProblem( void )
    : m_severity( PACKPROBLEMSEVERITY_ERROR )
    , m_code()
    , m_text()
    , m_itemId()
    , m_variant()
    , m_place()
    , m_path()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectProblem
CPackProjectProblem::Make( EPackProblemSeverity severity, const CORE::CString& code, const CORE::CString& text, const CORE::CString& itemId )
{GUCEF_TRACE;

    CPackProjectProblem problem;
    problem.m_severity = severity;
    problem.m_code = code;
    problem.m_text = text;
    problem.m_itemId = itemId;
    return problem;
}

/*-------------------------------------------------------------------------*/

UInt32
CPackProjectProblem::CountErrors( const GUCEF::vector< CPackProjectProblem >& problems )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<problems.size(); ++i )
        if ( PACKPROBLEMSEVERITY_ERROR == problems[ i ].m_severity )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectProblem::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "severity", CORE::CString( PackProblemSeverityToString( m_severity ) ) );
    node.SetAttribute( "code", m_code );
    node.SetAttribute( "text", m_text );
    CPackProject::WriteText( node, "itemId", m_itemId );
    CPackProject::WriteText( node, "variant", m_variant );
    CPackProject::WriteText( node, "place", m_place );
    CPackProject::WriteText( node, "path", m_path );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectProblem::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    m_code = CPackProject::ReadText( node, "code" );
    m_text = CPackProject::ReadText( node, "text" );
    m_itemId = CPackProject::ReadText( node, "itemId" );
    m_variant = CPackProject::ReadText( node, "variant" );
    m_place = CPackProject::ReadText( node, "place" );
    m_path = CPackProject::ReadText( node, "path" );
    return PackProblemSeverityFromString( CPackProject::ReadText( node, "severity" ), m_severity );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
