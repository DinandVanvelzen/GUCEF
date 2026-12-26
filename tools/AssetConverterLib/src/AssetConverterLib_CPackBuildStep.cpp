/*
 *  AssetConverterLib: a step of a build plan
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#include "AssetConverterLib_CPackBuildStep.h"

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

const CORE::CString CPackBuildStep::OperationSource = "source";
const CORE::CString CPackBuildStep::OperationFetch = "fetch";
const CORE::CString CPackBuildStep::OperationConvert = "convert";
const CORE::CString CPackBuildStep::OperationCook = "cook";
const CORE::CString CPackBuildStep::OperationImage = "image";
const CORE::CString CPackBuildStep::OperationTexture = "texture";
const CORE::CString CPackBuildStep::OperationAudio = "audio";
const CORE::CString CPackBuildStep::OperationVideo = "video";
const CORE::CString CPackBuildStep::OperationCopy = "copy";
const CORE::CString CPackBuildStep::OperationRewrite = "rewrite";
const CORE::CString CPackBuildStep::OperationPack = "pack";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackBuildStep::CPackBuildStep( void )
    : m_id()
    , m_operation()
    , m_itemId()
    , m_inputSteps()
    , m_inputFiles()
    , m_variants()
    , m_settings()
    , m_key()
    , m_keyParts()
    , m_state( PACKBUILDSTEPSTATE_WILL_RUN )
    , m_reason()
    , m_resultVfsFolder()
    , m_resultFiles()
    , m_estimatedSize( 0 )
    , m_durationInMs( 0 )
    , m_pinned( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildStep::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "id", m_id );
    node.SetAttribute( "op", m_operation );
    CPackProject::WriteText( node, "item", m_itemId );
    CPackProject::WriteTextList( node, "in", m_inputSteps );
    CPackProject::WriteTextList( node, "inputFiles", m_inputFiles );
    CPackProject::WriteTextList( node, "variants", m_variants );
    CPackProject::WriteObject( node, "settings", m_settings );
    CPackProject::WriteText( node, "key", m_key );
    CPackProject::WriteObject( node, "keyParts", m_keyParts );
    node.SetAttribute( "state", PackBuildStepStateToString( m_state ) );
    CPackProject::WriteText( node, "reason", m_reason );
    CPackProject::WriteText( node, "resultFolder", m_resultVfsFolder );
    CPackProject::WriteTextList( node, "resultFiles", m_resultFiles );
    if ( m_estimatedSize > 0 )
        node.SetAttribute( "estimatedSize", m_estimatedSize );
    if ( m_durationInMs > 0 )
        node.SetAttribute( "durationInMs", m_durationInMs );
    if ( m_pinned )
        node.SetAttribute( "pinned", m_pinned );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildStep::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    *this = CPackBuildStep();
    m_id = CPackProject::ReadText( node, "id" );
    m_operation = CPackProject::ReadText( node, "op" );
    m_itemId = CPackProject::ReadText( node, "item" );
    CPackProject::ReadTextList( node, "in", m_inputSteps );
    CPackProject::ReadTextList( node, "inputFiles", m_inputFiles );
    CPackProject::ReadTextList( node, "variants", m_variants );
    CPackProject::ReadObject( node, "settings", m_settings );
    m_key = CPackProject::ReadText( node, "key" );
    CPackProject::ReadObject( node, "keyParts", m_keyParts );
    m_reason = CPackProject::ReadText( node, "reason" );
    m_resultVfsFolder = CPackProject::ReadText( node, "resultFolder" );
    CPackProject::ReadTextList( node, "resultFiles", m_resultFiles );
    m_estimatedSize = CPackProject::ReadNumber( node, "estimatedSize", 0 );
    m_durationInMs = CPackProject::ReadNumber( node, "durationInMs", 0 );
    m_pinned = CPackProject::ReadFlag( node, "pinned", false );
    return PackBuildStepStateFromString( CPackProject::ReadText( node, "state" ), m_state ) && !m_id.IsNULLOrEmpty() && !m_operation.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
