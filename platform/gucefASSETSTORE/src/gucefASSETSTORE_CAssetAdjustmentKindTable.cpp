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

#ifndef GUCEF_ASSETSTORE_CASSETREVISIONENTRY_H
#include "gucefASSETSTORE_CAssetRevisionEntry.h"
#define GUCEF_ASSETSTORE_CASSETREVISIONENTRY_H
#endif /* GUCEF_ASSETSTORE_CASSETREVISIONENTRY_H ? */

#include "gucefASSETSTORE_CAssetAdjustmentKindTable.h"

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

/** A row of the built-in document; targets and patterns separated by ';' */
void
AddRow( CORE::CDataNode& kinds, const char* kind, const char* tier, const char* targets, const char* placement, const char* patterns,
        const char* consumer, const CORE::CString& effect, bool authoredInput, bool addsFiles )
{
    CAssetAdjustmentKind row;
    row.kind = kind;
    row.tier = tier;
    row.targets = CORE::CString( targets ).ParseUniqueElements( ';', false );
    row.placement = placement;
    row.patterns = CORE::CString( patterns ).ParseElements( ';', false );
    row.consumer = consumer;
    row.effect = effect;
    row.authoredInput = authoredInput;
    row.addsFiles = addsFiles;
    CORE::CDataNode* node = kinds.AddChild( "kind", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL != node )
        row.Serialize( *node, CORE::CDataNodeSerializableSettings() );
}

const CORE::CDataNode*
FindRows( const CORE::CDataNode& document )
{
    if ( GUCEF_DATATYPE_ARRAY == document.GetNodeType() )
        return &document;
    return document.FindChild( "kinds" );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetAdjustmentKindTable::CAssetAdjustmentKindTable( void )
    : CORE::CIDataNodeSerializable()
    , m_kinds()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetAdjustmentKindTable::~CAssetAdjustmentKindTable()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetAdjustmentKindTable::Clear( void )
{GUCEF_TRACE;

    m_kinds.clear();
}

/*-------------------------------------------------------------------------*/

void
CAssetAdjustmentKindTable::GetBuiltInDocument( CORE::CDataNode& document )
{GUCEF_TRACE;

    document.Clear();
    document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* kinds = document.AddChild( "kinds", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == kinds )
        return;
    const char* in = "intermediate";
    const char* target = "target";
    AddRow( *kinds, "rig-edit", in, "", "{stem}.rigedit.json", "*.rigedit.json", "CRigEditPostProcessor", CAssetAdjustmentKind::EffectReimport, true, false );
    AddRow( *kinds, "rig-mapping", in, "", "{stem}.rigmap.json", "*.rigmap.json", "CRigMappingLookup", CAssetAdjustmentKind::EffectRecook, true, false );
    AddRow( *kinds, "clip", in, "", "{stem}.authored-clips/{name}.gucanim", "*.gucanim", "the cooker, as an animation of the skeleton, and the clips of the asset in the workbench", CAssetAdjustmentKind::EffectRecook, true, false );
    AddRow( *kinds, "clip-meta", in, "", "{stem}.authored-clips/{name}.clip.json", "*.clip.json", "the name, loop, tags and events of the clip: in the workbench, and the name in the cooker", CAssetAdjustmentKind::EffectRecook, true, false );
    AddRow( *kinds, "material-params", in, "", "{stem}.material-params.json", "*.material-params.json", "the material mapping of the importer", CAssetAdjustmentKind::EffectReimport, true, false );
    AddRow( *kinds, "texture-replacement", in, "", "{stem}.replace/{name}", "*.png;*.ktx2", "the importer, by the name of the texture the entry replaces", CAssetAdjustmentKind::EffectReimport, true, false );
    AddRow( *kinds, "mesh-replacement", in, "", "{stem}.replace/{name}.glb", "*.glb", "the importer, in place of the intermediate glTF of the asset", CAssetAdjustmentKind::EffectRecook, true, false );
    AddRow( *kinds, "conversion-override", in, "", "{stem}.import.json", "*.import.json", "CImportSettingsBuilder", CAssetAdjustmentKind::EffectReimport, true, false );
    AddRow( *kinds, "ogre-material", target, "ogre", "{name}.material", "*.material", "Ogre material scripts", CAssetAdjustmentKind::EffectOverlay, false, false );
    AddRow( *kinds, "ogre-lod", target, "ogre", "{name}.mesh", "*.mesh", "Ogre mesh LOD", CAssetAdjustmentKind::EffectOverlay, false, true );
    AddRow( *kinds, "ogre-particle", target, "ogre", "{name}.particle", "*.particle", "Ogre particle scripts", CAssetAdjustmentKind::EffectOverlay, false, false );
    AddRow( *kinds, "ogrenext-hlms", target, "ogrenext", "{name}.material.json", "*.material.json", "Hlms PBS datablocks", CAssetAdjustmentKind::EffectOverlay, false, false );
}

/*-------------------------------------------------------------------------*/

void
CAssetAdjustmentKindTable::LoadBuiltIn( void )
{GUCEF_TRACE;

    CORE::CDataNode document;
    GetBuiltInDocument( document );
    Deserialize( document, CORE::CDataNodeSerializableSettings() );
}

/*-------------------------------------------------------------------------*/

bool
CAssetAdjustmentKindTable::ApplyConfiguration( const CORE::CDataNode& configuration, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    const CORE::CDataNode* rows = FindRows( configuration );
    if ( GUCEF_NULL == rows )
        return true;

    TKindVector kinds( m_kinds );
    CORE::CDataNode::const_iterator i = rows->ConstBegin();
    while ( i != rows->ConstEnd() )
    {
        const CORE::CDataNode& rowNode = *(*i);
        ++i;
        CAssetAdjustmentKind row;
        if ( !row.Deserialize( rowNode, CORE::CDataNodeSerializableSettings() ) )
        {
            problem = "a row of the configuration of the adjustment kinds has no kind";
            return false;
        }
        CAssetAdjustmentKind* existing = GUCEF_NULL;
        for ( size_t k=0; k<kinds.size(); ++k )
            if ( kinds[ k ].kind == row.kind )
                existing = &kinds[ k ];
        if ( GUCEF_NULL == existing )
        {
            if ( !row.IsValid( problem ) )
                return false;
            kinds.push_back( row );
            continue;
        }

        // a kind the table has: what the row names must match, the rest can only narrow
        if ( GUCEF_NULL != rowNode.GetAttribute( "tier" ) && row.tier != existing->tier )
        {
            problem = "the configuration cannot change the tier of the kind " + row.kind;
            return false;
        }
        if ( GUCEF_NULL != rowNode.GetAttribute( "placement" ) && row.placement != existing->placement )
        {
            problem = "the configuration cannot change the placement of the kind " + row.kind;
            return false;
        }
        if ( GUCEF_NULL != rowNode.GetAttribute( "effect" ) && row.effect != existing->effect )
        {
            problem = "the configuration cannot change the effect of the kind " + row.kind;
            return false;
        }
        if ( GUCEF_NULL != rowNode.FindChild( "targets" ) )
        {
            CORE::CString::StringSet narrowed;
            for ( CORE::CString::StringSet::const_iterator t=row.targets.begin(); t!=row.targets.end(); ++t )
                if ( existing->targets.end() != existing->targets.find( (*t) ) )
                    narrowed.insert( (*t) );
            if ( CAssetRevisionEntry::TierTarget == existing->tier && narrowed.empty() )
            {
                problem = "the configuration leaves the kind " + row.kind + " without a target";
                return false;
            }
            existing->targets = narrowed;
        }
        if ( GUCEF_NULL != rowNode.FindChild( "patterns" ) )
        {
            CORE::CString::StringVector narrowed;
            for ( size_t p=0; p<row.patterns.size(); ++p )
                for ( size_t e=0; e<existing->patterns.size(); ++e )
                    if ( existing->patterns[ e ] == row.patterns[ p ] )
                        narrowed.push_back( row.patterns[ p ] );
            if ( narrowed.empty() )
            {
                problem = "the configuration leaves the kind " + row.kind + " without a file name pattern";
                return false;
            }
            existing->patterns = narrowed;
        }
        if ( row.maxBytes > 0 && ( 0 == existing->maxBytes || row.maxBytes < existing->maxBytes ) )
            existing->maxBytes = row.maxBytes;
    }
    m_kinds = kinds;
    return true;
}

/*-------------------------------------------------------------------------*/

const CAssetAdjustmentKind*
CAssetAdjustmentKindTable::Find( const CORE::CString& kind ) const
{GUCEF_TRACE;

    for ( size_t k=0; k<m_kinds.size(); ++k )
        if ( m_kinds[ k ].kind == kind )
            return &m_kinds[ k ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CAssetAdjustmentKindTable::TKindVector&
CAssetAdjustmentKindTable::GetKinds( void ) const
{GUCEF_TRACE;

    return m_kinds;
}

/*-------------------------------------------------------------------------*/

bool
CAssetAdjustmentKindTable::IsAuthoredInput( const CORE::CString& path ) const
{GUCEF_TRACE;

    for ( size_t k=0; k<m_kinds.size(); ++k )
    {
        const CAssetAdjustmentKind& row = m_kinds[ k ];
        if ( row.authoredInput && CAssetRevisionEntry::TierIntermediate == row.tier && row.MatchesPlacementOfAnyAsset( path ) && row.MatchesPattern( path ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CAssetAdjustmentKindTable::GetAuthoredInputPlacements( CORE::CString::StringVector& placements ) const
{GUCEF_TRACE;

    placements.clear();
    for ( size_t k=0; k<m_kinds.size(); ++k )
    {
        const CAssetAdjustmentKind& row = m_kinds[ k ];
        if ( !row.authoredInput || CAssetRevisionEntry::TierIntermediate != row.tier )
            continue;
        const Int32 slash = row.placement.HasChar( '/', false );
        const CORE::CString fileName = slash >= 0 ? row.placement.CutChars( (UInt32) slash + 1, true ) : row.placement;
        if ( "{name}" != fileName || row.patterns.empty() )
        {
            placements.push_back( row.placement );
            continue;
        }
        const CORE::CString folder = slash >= 0 ? row.placement.SubstrToIndex( (UInt32) slash + 1, true ) : CORE::CString::Empty;
        for ( size_t p=0; p<row.patterns.size(); ++p )
            placements.push_back( folder + row.patterns[ p ].ReplaceSubstr( "*", "{name}" ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetAdjustmentKindTable::Serialize( CORE::CDataNode& domRootNode                        ,
                                      const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    CORE::CDataNode* kinds = domRootNode.AddChild( "kinds", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == kinds )
        return false;
    bool success = true;
    for ( size_t k=0; k<m_kinds.size(); ++k )
    {
        CORE::CDataNode* node = kinds->AddChild( "kind", GUCEF_DATATYPE_OBJECT );
        success = GUCEF_NULL != node && m_kinds[ k ].Serialize( *node, settings ) && success;
    }
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CAssetAdjustmentKindTable::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                        const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    m_kinds.clear();
    const CORE::CDataNode* rows = FindRows( domRootNode );
    if ( GUCEF_NULL == rows )
        return true;
    bool success = true;
    CORE::CDataNode::const_iterator i = rows->ConstBegin();
    while ( i != rows->ConstEnd() )
    {
        CAssetAdjustmentKind row;
        CORE::CString problem;
        if ( row.Deserialize( *(*i), settings ) && row.IsValid( problem ) && GUCEF_NULL == Find( row.kind ) )
            m_kinds.push_back( row );
        else
            success = false;
        ++i;
    }
    return success;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CAssetAdjustmentKindTable::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CAssetAdjustmentKindTable( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAssetAdjustmentKindTable::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETSTORE::CAssetAdjustmentKindTable";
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
