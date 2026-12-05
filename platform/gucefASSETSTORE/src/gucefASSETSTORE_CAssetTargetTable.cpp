/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefASSETSTORE_CAssetTargetTable.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

void
AddRow( CORE::CDataNode& targets, const char* targetId, const char* area, const char* cookerId, bool enabled )
{
    CAssetTarget row;
    row.targetId = targetId;
    row.area = area;
    row.cookerId = cookerId;
    row.enabled = enabled;
    CORE::CDataNode* node = targets.AddChild( "target", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL != node )
        row.Serialize( *node, CORE::CDataNodeSerializableSettings() );
}

const CORE::CDataNode*
FindRows( const CORE::CDataNode& document )
{
    if ( GUCEF_DATATYPE_ARRAY == document.GetNodeType() )
        return &document;
    return document.FindChild( "targets" );
}

/** The names of the other areas of a storage location, which no target can have */
bool
IsReservedAreaName( const CORE::CString& area )
{
    const CORE::CString lower = area.Lowercase();
    return lower == "original" || lower == "intermediate" || lower == "staging" || lower == "generations" || lower == "revisions" || lower == "converted";
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetTargetTable::DefaultTargetId = "ogre";

/*-------------------------------------------------------------------------*/

CAssetTargetTable::CAssetTargetTable( void )
    : CORE::CIDataNodeSerializable()
    , m_targets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetTargetTable::~CAssetTargetTable()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetTargetTable::Clear( void )
{GUCEF_TRACE;

    m_targets.clear();
}

/*-------------------------------------------------------------------------*/

void
CAssetTargetTable::GetBuiltInDocument( CORE::CDataNode& document )
{GUCEF_TRACE;

    document.Clear();
    document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* targets = document.AddChild( "targets", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == targets )
        return;
    AddRow( *targets, "ogre", "gucef-ogre3d", "assetcookerOGRE", true );
    AddRow( *targets, "ogrenext", "gucef-ogrenext", "assetcookerOGRENEXT", false );
}

/*-------------------------------------------------------------------------*/

void
CAssetTargetTable::LoadBuiltIn( void )
{GUCEF_TRACE;

    CORE::CDataNode document;
    GetBuiltInDocument( document );
    Deserialize( document, CORE::CDataNodeSerializableSettings() );
}

/*-------------------------------------------------------------------------*/

bool
CAssetTargetTable::ApplyConfiguration( const CORE::CDataNode& configuration, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    const CORE::CDataNode* rows = FindRows( configuration );
    if ( GUCEF_NULL == rows )
        return true;

    TTargetVector targets( m_targets );
    CORE::CDataNode::const_iterator i = rows->ConstBegin();
    while ( i != rows->ConstEnd() )
    {
        const CORE::CDataNode& rowNode = *(*i);
        ++i;
        CAssetTarget row;
        if ( !row.Deserialize( rowNode, CORE::CDataNodeSerializableSettings() ) )
        {
            problem = "a row of the configuration of the targets has no target id";
            return false;
        }
        CAssetTarget* existing = GUCEF_NULL;
        for ( size_t t=0; t<targets.size(); ++t )
            if ( targets[ t ].targetId == row.targetId )
                existing = &targets[ t ];
        if ( GUCEF_NULL != existing )
        {
            if ( ( GUCEF_NULL != rowNode.GetAttribute( "area" ) && row.area != existing->area ) ||
                 ( GUCEF_NULL != rowNode.GetAttribute( "cookerId" ) && row.cookerId != existing->cookerId ) )
            {
                problem = "the configuration cannot change the area or the cooker of the target " + row.targetId;
                return false;
            }
            if ( GUCEF_NULL != rowNode.GetAttribute( "enabled" ) )
                existing->enabled = row.enabled;
            continue;
        }
        if ( !row.IsValid( problem ) )
            return false;
        bool taken = IsReservedAreaName( row.area );
        for ( size_t t=0; t<targets.size() && !taken; ++t )
            taken = targets[ t ].area.Equals( row.area, false );
        if ( taken )
        {
            problem = "the area " + row.area + " of the target " + row.targetId + " is the name of another area";
            return false;
        }
        targets.push_back( row );
    }
    m_targets = targets;
    return true;
}

/*-------------------------------------------------------------------------*/

const CAssetTarget*
CAssetTargetTable::Find( const CORE::CString& targetId ) const
{GUCEF_TRACE;

    for ( size_t t=0; t<m_targets.size(); ++t )
        if ( m_targets[ t ].targetId == targetId )
            return &m_targets[ t ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CAssetTarget*
CAssetTargetTable::FindByArea( const CORE::CString& area ) const
{GUCEF_TRACE;

    for ( size_t t=0; t<m_targets.size(); ++t )
        if ( m_targets[ t ].area == area )
            return &m_targets[ t ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetTargetTable::GetEnabledArea( const CORE::CString& targetId ) const
{GUCEF_TRACE;

    const CAssetTarget* target = Find( targetId );
    return ( GUCEF_NULL != target && target->enabled ) ? target->area : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CAssetTargetTable::IsEnabledTargetArea( const CORE::CString& area ) const
{GUCEF_TRACE;

    for ( size_t t=0; t<m_targets.size(); ++t )
        if ( m_targets[ t ].enabled && m_targets[ t ].area == area )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CAssetTargetTable::GetEnabledAreas( CORE::CString::StringVector& areas ) const
{GUCEF_TRACE;

    areas.clear();
    for ( size_t t=0; t<m_targets.size(); ++t )
        if ( m_targets[ t ].enabled )
            areas.push_back( m_targets[ t ].area );
}

/*-------------------------------------------------------------------------*/

const CAssetTargetTable::TTargetVector&
CAssetTargetTable::GetTargets( void ) const
{GUCEF_TRACE;

    return m_targets;
}

/*-------------------------------------------------------------------------*/

bool
CAssetTargetTable::Serialize( CORE::CDataNode& domRootNode                        ,
                              const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    CORE::CDataNode* targets = domRootNode.AddChild( "targets", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == targets )
        return false;
    bool success = true;
    for ( size_t t=0; t<m_targets.size(); ++t )
    {
        CORE::CDataNode* node = targets->AddChild( "target", GUCEF_DATATYPE_OBJECT );
        success = GUCEF_NULL != node && m_targets[ t ].Serialize( *node, settings ) && success;
    }
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetTargetTable::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    m_targets.clear();
    const CORE::CDataNode* rows = FindRows( domRootNode );
    if ( GUCEF_NULL == rows )
        return true;
    bool success = true;
    CORE::CDataNode::const_iterator i = rows->ConstBegin();
    while ( i != rows->ConstEnd() )
    {
        CAssetTarget row;
        CORE::CString problem;
        if ( row.Deserialize( *(*i), settings ) && row.IsValid( problem ) && GUCEF_NULL == Find( row.targetId ) && GUCEF_NULL == FindByArea( row.area ) && !IsReservedAreaName( row.area ) )
            m_targets.push_back( row );
        else
            success = false;
        ++i;
    }
    return success;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetTargetTable::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetTargetTable( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetTargetTable::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetTargetTable";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
