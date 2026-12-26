/*
 *  AssetConverterLib: an item of the list of a pack project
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

#include "AssetConverterLib_CPackProjectItem.h"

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

const CORE::CString CPackProjectItem::ClassTypeName = "GUCEF::ASSETCONVERTER::CPackProjectItem";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectItem::CPackProjectItem( void )
    : CORE::CIDataNodeSerializable()
    , m_id()
    , m_type()
    , m_required( true )
    , m_usage()
    , m_notes()
    , m_placements()
    , m_link()
    , m_workflow()
    , m_unknownMembers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectItem::~CPackProjectItem()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CPackProjectPlacement*
CPackProjectItem::FindPlacement( const CORE::CString& packId, const CORE::CString& target, const CORE::CString& variant ) const
{GUCEF_TRACE;

    const CPackProjectPlacement* best = GUCEF_NULL;
    UInt32 bestSpecificity = 0;
    for ( size_t i=0; i<m_placements.size(); ++i )
    {
        const CPackProjectPlacement& placement = m_placements[ i ];
        if ( placement.GetPackId() != packId )
            continue;

        // how specific a selector of several terms is for this variant is that of its most specific term that matches
        bool matches = placement.GetVariants().GetText().IsNULLOrEmpty();
        UInt32 specificity = 0;
        if ( !matches )
        {
            const CORE::CString::StringVector terms = placement.GetVariants().GetText().ParseElements( ' ', false );
            for ( size_t t=0; t<terms.size(); ++t )
            {
                const CPackProjectVariantSelector term( terms[ t ] );
                if ( term.Matches( target, variant ) )
                {
                    matches = true;
                    if ( term.GetSpecificity() > specificity )
                        specificity = term.GetSpecificity();
                }
            }
        }
        if ( !matches )
            continue;

        // of equally specific ones an exclusion wins, then the primary one, then the first
        if ( GUCEF_NULL == best || specificity > bestSpecificity ||
             ( specificity == bestSpecificity && !best->IsExcluded() && ( placement.IsExcluded() || ( placement.IsPrimary() && !best->IsPrimary() ) ) ) )
        {
            best = &placement;
            bestSpecificity = specificity;
        }
    }
    return GUCEF_NULL != best && !best->IsExcluded() ? best : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectItem::Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "id", m_id );
    domRootNode.SetAttribute( "type", m_type );
    if ( !m_required )
        domRootNode.SetAttribute( "required", false );
    CPackProject::WriteText( domRootNode, "usage", m_usage );
    CPackProject::WriteText( domRootNode, "notes", m_notes );
    bool success = CPackProject::WriteArray( domRootNode, "placements", m_placements, settings );
    if ( m_link.IsLinked() || !m_link.GetUnresolvedPath().IsNULLOrEmpty() || !m_link.GetPickedPath().IsNULLOrEmpty() || CPackProject::HasMembers( m_link.GetUnknownMembers() ) )
        success = m_link.Serialize( *domRootNode.AddChild( "link" ), settings ) && success;
    if ( 0 != m_workflow.GetPlannerVersion() || !m_workflow.GetTrunk().empty() || !m_workflow.GetBranches().empty() || CPackProject::HasMembers( m_workflow.GetUnknownMembers() ) )
        success = m_workflow.Serialize( *domRootNode.AddChild( "workflow" ), settings ) && success;
    if ( !m_parts.empty() )
        CSurfacePart::Serialize( m_parts, *domRootNode.AddChild( "parts", GUCEF_DATATYPE_ARRAY ) );
    CPackProject::WriteUnknown( domRootNode, m_unknownMembers );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectItem::Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    m_id = CPackProject::ReadText( domRootNode, "id" );
    m_type = CPackProject::ReadText( domRootNode, "type" );
    m_required = CPackProject::ReadFlag( domRootNode, "required", true );
    m_usage = CPackProject::ReadText( domRootNode, "usage" );
    m_notes = CPackProject::ReadText( domRootNode, "notes" );
    bool success = CPackProject::ReadArray( domRootNode, "placements", m_placements, settings );
    m_link = CPackProjectLink();
    const CORE::CDataNode* linkNode = domRootNode.FindChild( "link" );
    if ( GUCEF_NULL != linkNode )
        success = m_link.Deserialize( *linkNode, settings ) && success;
    m_workflow = CPackProjectWorkflow();
    const CORE::CDataNode* workflowNode = domRootNode.FindChild( "workflow" );
    if ( GUCEF_NULL != workflowNode )
        success = m_workflow.Deserialize( *workflowNode, settings ) && success;
    m_parts.clear();
    const CORE::CDataNode* const partsNode = domRootNode.FindChild( "parts" );
    CORE::CString problem;
    if ( GUCEF_NULL != partsNode && !CSurfacePart::Deserialize( *partsNode, m_parts, problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackProjectItem: the parts of " << m_id << " cannot be read: " << problem );
        success = false;
    }
    CPackProject::ReadUnknown( domRootNode, "id,type,required,usage,notes,placements,link,workflow,parts", m_unknownMembers );
    return success;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CPackProjectItem::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CPackProjectItem( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProjectItem::GetClassTypeName( void ) const
{GUCEF_TRACE;

    return ClassTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
