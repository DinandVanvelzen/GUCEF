/*
 *  AssetConverterLib: a pack project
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H
#include "AssetConverterLib_CPackProjectVariantSelector.h"
#define ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTVARIANT_H
#include "AssetConverterLib_CPackProjectVariant.h"
#define ASSETCONVERTERLIB_CPACKPROJECTVARIANT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTVARIANT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#include "AssetConverterLib_CPackProjectPathRules.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H ? */

#include "AssetConverterLib_CPackProject.h"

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

const CORE::CString CPackProject::FormatName = "gucef-pack-project";
const UInt32 CPackProject::FormatVersion;
const CORE::CString CPackProject::FileExtension = "packproject.json";
const CORE::CString CPackProject::ClassTypeName = "GUCEF::ASSETCONVERTER::CPackProject";

namespace {

const char* const ProjectMembers = "format,formatVersion,name,titleId,cacheLimitInBytes,licence,mounts,targets,packs,items,indexes,saved,diagrams,view";

/** Orders positions of items by the ids of the items */
class CItemIdOrder
{
    public:

    explicit CItemIdOrder( const TPackProjectItemVector& items )
        : m_items( &items )
    {GUCEF_TRACE;

    }

    bool operator()( size_t a, size_t b ) const
    {GUCEF_TRACE;

        return (*m_items)[ a ].GetId() < (*m_items)[ b ].GetId();
    }

    private:

    const TPackProjectItemVector* m_items;
};

/*-------------------------------------------------------------------------*/

void
AddProblem( TPackProjectProblemVector& problems, EPackProblemSeverity severity, const CORE::CString& code, const CORE::CString& text, const CORE::CString& place, const CORE::CString& itemId = CORE::CString::Empty )
{GUCEF_TRACE;

    CPackProjectProblem problem = CPackProjectProblem::Make( severity, code, text, itemId );
    problem.SetPlace( place );
    problems.push_back( problem );
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakePlace( const CORE::CString& list, size_t index )
{GUCEF_TRACE;

    return list + "/" + CORE::UInt64ToString( (UInt64) index );
}

/*-------------------------------------------------------------------------*/

void
CheckId( GUCEF::set< CORE::CString >& seen, const CORE::CString& id, const CORE::CString& what, const CORE::CString& place, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    if ( !seen.insert( id ).second )
        AddProblem( problems, PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeDuplicateId, "Two " + what + " have the id \"" + id + "\"", place );
}

/*-------------------------------------------------------------------------*/

/** Whether every selector is well formed and names at least one of the variants */
void
CheckSelector( const CORE::CString& selector, const CORE::CString::StringVector& variantNames, const CORE::CString& place, const CORE::CString& itemId, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    if ( !CPackProjectVariantSelector::IsValid( selector ) )
    {
        AddProblem( problems, PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeSchema, "\"" + selector + "\" is not a selector of the form <target>/<variant>", place, itemId );
        return;
    }
    const CORE::CString::StringVector terms = selector.ParseElements( ' ', false );
    for ( size_t t=0; t<terms.size(); ++t )
    {
        const CPackProjectVariantSelector term( terms[ t ] );
        bool found = false;
        for ( size_t v=0; v<variantNames.size() && !found; ++v )
        {
            CORE::CString target;
            CORE::CString variant;
            found = CPackProjectVariantSelector::SplitVariantName( variantNames[ v ], target, variant ) && term.Matches( target, variant );
        }
        if ( !found )
            AddProblem( problems, PACKPROBLEMSEVERITY_WARNING, CPackProjectProblem::CodeUnknownId, "\"" + terms[ t ] + "\" selects no variant of the project", place, itemId );
    }
}

/*-------------------------------------------------------------------------*/

/** What makes two entries with one path the same content */
CORE::CString
MakeContentKey( const CPackProjectItem& item, const CPackProjectPlacement& placement )
{GUCEF_TRACE;

    if ( !item.GetLink().IsLinked() )
        return "item:" + item.GetId();
    // folders with one place are put together: their files are compared one by one when they are known
    if ( item.GetLink().IsFolder() )
        return "folder";
    return item.GetLink().GetSha256() + "|" + ( item.GetLink().IsExactFile() ? item.GetLink().GetPickedPath() : CORE::CString::Empty ) + "|" + placement.GetFormat();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProject::CPackProject( void )
    : CORE::CIDataNodeSerializable()
    , m_name()
    , m_titleId()
    , m_cacheLimitInBytes( 0 )
    , m_licence()
    , m_mounts()
    , m_targets()
    , m_packs()
    , m_items()
    , m_indexes()
    , m_saved()
    , m_diagrams()
    , m_view()
    , m_unknownMembers()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProject::~CPackProject()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPackProject::Clear( void )
{GUCEF_TRACE;

    *this = CPackProject();
}

/*-------------------------------------------------------------------------*/

const CPackProjectItem*
CPackProject::FindItem( const CORE::CString& itemId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_items.size(); ++i )
        if ( m_items[ i ].GetId() == itemId )
            return &m_items[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CPackProjectItem*
CPackProject::FindItem( const CORE::CString& itemId )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_items.size(); ++i )
        if ( m_items[ i ].GetId() == itemId )
            return &m_items[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CPackProjectPack*
CPackProject::FindPack( const CORE::CString& packId ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_packs.size(); ++i )
        if ( m_packs[ i ].GetId() == packId )
            return &m_packs[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CPackProjectVariant*
CPackProject::FindVariant( const CORE::CString& target, const CORE::CString& variant ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_targets.size(); ++i )
        if ( m_targets[ i ].GetId() == target )
            return m_targets[ i ].FindVariant( variant );
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CPackProject::GetVariantNames( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;

    for ( size_t t=0; t<m_targets.size(); ++t )
        for ( size_t v=0; v<m_targets[ t ].GetVariants().size(); ++v )
            names.push_back( CPackProjectVariantSelector::MakeVariantName( m_targets[ t ].GetId(), m_targets[ t ].GetVariants()[ v ].GetId() ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackProject::ReadText( const CORE::CDataNode& node, const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( name );
    return value.IsInitialized() && !value.IsNULL() ? value.AsString() : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CPackProject::ReadFlag( const CORE::CDataNode& node, const CORE::CString& name, bool fallback )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( name );
    return value.IsInitialized() && !value.IsNULL() ? value.AsBool( fallback ) : fallback;
}

/*-------------------------------------------------------------------------*/

UInt64
CPackProject::ReadNumber( const CORE::CDataNode& node, const CORE::CString& name, UInt64 fallback )
{GUCEF_TRACE;

    const CORE::CVariant& value = node.GetAttributeValueOrChildValueByName( name );
    return value.IsInitialized() && !value.IsNULL() ? value.AsUInt64( fallback ) : fallback;
}

/*-------------------------------------------------------------------------*/

void
CPackProject::ReadTextList( const CORE::CDataNode& node, const CORE::CString& name, CORE::CString::StringVector& values )
{GUCEF_TRACE;

    node.GetValuesOfChildByName( name, values );
}

/*-------------------------------------------------------------------------*/

void
CPackProject::ReadObject( const CORE::CDataNode& node, const CORE::CString& name, CORE::CDataNode& object )
{GUCEF_TRACE;

    object.Clear();
    const CORE::CDataNode* child = node.FindChild( name );
    if ( GUCEF_NULL != child )
        object = *child;
}

/*-------------------------------------------------------------------------*/

void
CPackProject::ReadUnknown( const CORE::CDataNode& node, const CORE::CString& knownNames, CORE::CDataNode& unknownMembers )
{GUCEF_TRACE;

    unknownMembers.Clear();
    const CORE::CString known = "," + knownNames + ",";
    CORE::CDataNode::TAttributeMap::const_iterator a = node.AttributeBegin();
    while ( a != node.AttributeEnd() )
    {
        if ( known.HasSubstr( "," + (*a).first + ",", true ) < 0 )
            unknownMembers.SetAttribute( (*a).first, (*a).second );
        ++a;
    }
    CORE::CDataNode::const_iterator c = node.ConstBegin();
    while ( c != node.ConstEnd() )
    {
        if ( known.HasSubstr( "," + (*c)->GetName() + ",", true ) < 0 )
            unknownMembers.AddChild( *(*c) );
        ++c;
    }
}

/*-------------------------------------------------------------------------*/

void
CPackProject::WriteText( CORE::CDataNode& node, const CORE::CString& name, const CORE::CString& value )
{GUCEF_TRACE;

    if ( !value.IsNULLOrEmpty() )
        node.SetAttribute( name, value );
}

/*-------------------------------------------------------------------------*/

void
CPackProject::WriteTextList( CORE::CDataNode& node, const CORE::CString& name, const CORE::CString::StringVector& values )
{GUCEF_TRACE;

    if ( values.empty() )
        return;
    CORE::CDataNode* array = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    for ( size_t i=0; i<values.size(); ++i )
        array->AddValueAsChild( values[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CPackProject::WriteObject( CORE::CDataNode& node, const CORE::CString& name, const CORE::CDataNode& object )
{GUCEF_TRACE;

    if ( !HasMembers( object ) )
        return;
    CORE::CDataNode* child = node.AddChild( object );
    child->SetName( name );
}

/*-------------------------------------------------------------------------*/

void
CPackProject::WriteUnknown( CORE::CDataNode& node, const CORE::CDataNode& unknownMembers, const CORE::CString& exceptNames )
{GUCEF_TRACE;

    const CORE::CString except = "," + exceptNames + ",";
    CORE::CDataNode::TAttributeMap::const_iterator a = unknownMembers.AttributeBegin();
    while ( a != unknownMembers.AttributeEnd() )
    {
        if ( except.HasSubstr( "," + (*a).first + ",", true ) < 0 )
            node.SetAttribute( (*a).first, (*a).second );
        ++a;
    }
    CORE::CDataNode::const_iterator c = unknownMembers.ConstBegin();
    while ( c != unknownMembers.ConstEnd() )
    {
        if ( except.HasSubstr( "," + (*c)->GetName() + ",", true ) < 0 )
            node.AddChild( *(*c) );
        ++c;
    }
}

/*-------------------------------------------------------------------------*/

bool
CPackProject::HasMembers( const CORE::CDataNode& object )
{GUCEF_TRACE;

    return object.HasChildren() || object.GetAttCount() > 0;
}

/*-------------------------------------------------------------------------*/

void
CPackProject::Validate( TPackProjectProblemVector& problems ) const
{GUCEF_TRACE;

    CORE::CString::StringVector variantNames;
    GetVariantNames( variantNames );

    CORE::CString licenceReason;
    if ( !m_licence.IsValid( licenceReason ) )
        AddProblem( problems, PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeSchema, licenceReason, "/licence" );
    GUCEF::set< CORE::CString > mountNames;
    for ( size_t i=0; i<m_mounts.size(); ++i )
    {
        CheckId( mountNames, m_mounts[ i ].GetName(), "mounts", MakePlace( "/mounts", i ), problems );
        if ( !m_mounts[ i ].GetLicence().IsValid( licenceReason ) )
            AddProblem( problems, PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeSchema, licenceReason, MakePlace( "/mounts", i ) + "/licence" );
    }
    GUCEF::set< CORE::CString > targetIds;
    for ( size_t i=0; i<m_targets.size(); ++i )
    {
        CheckId( targetIds, m_targets[ i ].GetId(), "targets", MakePlace( "/targets", i ), problems );
        GUCEF::set< CORE::CString > variantIds;
        for ( size_t v=0; v<m_targets[ i ].GetVariants().size(); ++v )
            CheckId( variantIds, m_targets[ i ].GetVariants()[ v ].GetId(), "variants of a target", MakePlace( MakePlace( "/targets", i ) + "/variants", v ), problems );
    }
    GUCEF::set< CORE::CString > packIds;
    for ( size_t i=0; i<m_packs.size(); ++i )
    {
        CheckId( packIds, m_packs[ i ].GetId(), "packs", MakePlace( "/packs", i ), problems );
        for ( size_t v=0; v<m_packs[ i ].GetVariants().size(); ++v )
            CheckSelector( m_packs[ i ].GetVariants()[ v ], variantNames, MakePlace( MakePlace( "/packs", i ) + "/variants", v ), CORE::CString::Empty, problems );
    }

    GUCEF::set< CORE::CString > itemIds;
    for ( size_t i=0; i<m_items.size(); ++i )
    {
        const CPackProjectItem& item = m_items[ i ];
        const CORE::CString itemPlace = MakePlace( "/items", i );
        CheckId( itemIds, item.GetId(), "items", itemPlace, problems );
        for ( size_t p=0; p<item.GetPlacements().size(); ++p )
        {
            const CPackProjectPlacement& placement = item.GetPlacements()[ p ];
            const CORE::CString place = MakePlace( itemPlace + "/placements", p );
            if ( packIds.end() == packIds.find( placement.GetPackId() ) )
                AddProblem( problems, PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeUnknownId, "There is no pack \"" + placement.GetPackId() + "\"", place, item.GetId() );
            CORE::CString reason;
            if ( !CPackProjectPathRules::IsValid( placement.GetPath(), reason ) )
                AddProblem( problems, PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodePath, reason, place, item.GetId() );
            CheckSelector( placement.GetVariants().GetText(), variantNames, place, item.GetId(), problems );
        }
        if ( item.GetLink().IsLinked() && !item.GetLink().GetMount().IsNULLOrEmpty() && mountNames.end() == mountNames.find( item.GetLink().GetMount() ) )
            AddProblem( problems, PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeUnknownId, "There is no mount \"" + item.GetLink().GetMount() + "\"", itemPlace + "/link", item.GetId() );

        GUCEF::set< CORE::CString > stepIds;
        TPackProjectWorkflowStepVector steps = item.GetWorkflow().GetTrunk();
        for ( size_t s=0; s<steps.size(); ++s )
            CheckId( stepIds, steps[ s ].GetId(), "steps of a workflow", itemPlace + "/workflow", problems );
        for ( size_t b=0; b<item.GetWorkflow().GetBranches().size(); ++b )
            for ( size_t s=0; s<item.GetWorkflow().GetBranches()[ b ].GetSteps().size(); ++s )
                CheckId( stepIds, item.GetWorkflow().GetBranches()[ b ].GetSteps()[ s ].GetId(), "steps of a workflow", itemPlace + "/workflow", problems );
    }

    GUCEF::set< CORE::CString > indexIds;
    for ( size_t i=0; i<m_indexes.size(); ++i )
    {
        CheckId( indexIds, m_indexes[ i ].GetId(), "indexes", MakePlace( "/indexes", i ), problems );
        if ( itemIds.end() == itemIds.find( m_indexes[ i ].GetItemId() ) )
            AddProblem( problems, PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeUnknownId, "There is no item \"" + m_indexes[ i ].GetItemId() + "\"", MakePlace( "/indexes", i ) );
    }
    GUCEF::set< CORE::CString > savedIds;
    for ( size_t i=0; i<m_saved.size(); ++i )
        CheckId( savedIds, m_saved[ i ].GetId(), "saved links", MakePlace( "/saved", i ), problems );

    // the places of each output. A conflict of two items is reported once, whatever the number of outputs it is in
    GUCEF::set< CORE::CString > reported;
    for ( size_t k=0; k<m_packs.size(); ++k )
    {
        for ( size_t t=0; t<m_targets.size(); ++t )
        {
            for ( size_t v=0; v<m_targets[ t ].GetVariants().size(); ++v )
            {
                const CORE::CString& target = m_targets[ t ].GetId();
                const CORE::CString& variant = m_targets[ t ].GetVariants()[ v ].GetId();
                if ( !m_packs[ k ].IsBuiltFor( target, variant ) )
                    continue;
                GUCEF::map< CORE::CString, CORE::CString > contentByPath;
                GUCEF::map< CORE::CString, CORE::CString > pathByCaseKey;
                for ( size_t i=0; i<m_items.size(); ++i )
                {
                    const CPackProjectPlacement* placement = m_items[ i ].FindPlacement( m_packs[ k ].GetId(), target, variant );
                    if ( GUCEF_NULL == placement )
                        continue;
                    const CORE::CString content = MakeContentKey( m_items[ i ], *placement );
                    const CORE::CString variantName = CPackProjectVariantSelector::MakeVariantName( target, variant );
                    GUCEF::map< CORE::CString, CORE::CString >::const_iterator same = contentByPath.find( placement->GetPath() );
                    if ( contentByPath.end() != same )
                    {
                        if ( (*same).second != content && reported.insert( "c|" + m_packs[ k ].GetId() + "|" + placement->GetPath() ).second )
                        {
                            AddProblem( problems, PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodePathConflict, "Two entries of the pack \"" + m_packs[ k ].GetId() + "\" have this path and differ", MakePlace( "/items", i ), m_items[ i ].GetId() );
                            problems.back().SetPath( placement->GetPath() );
                            problems.back().SetVariant( variantName );
                        }
                        continue;
                    }
                    contentByPath[ placement->GetPath() ] = content;
                    const CORE::CString caseKey = CPackProjectPathRules::MakeCaseKey( placement->GetPath() );
                    GUCEF::map< CORE::CString, CORE::CString >::const_iterator other = pathByCaseKey.find( caseKey );
                    if ( pathByCaseKey.end() == other )
                        pathByCaseKey[ caseKey ] = placement->GetPath();
                    else
                    if ( reported.insert( "k|" + m_packs[ k ].GetId() + "|" + caseKey ).second )
                    {
                        AddProblem( problems, PACKPROBLEMSEVERITY_WARNING, CPackProjectProblem::CodePathCase, "The path differs only in letter case from \"" + (*other).second + "\"", MakePlace( "/items", i ), m_items[ i ].GetId() );
                        problems.back().SetPath( placement->GetPath() );
                        problems.back().SetVariant( variantName );
                    }
                }
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CPackProject::Serialize( CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetNodeType( GUCEF_DATATYPE_OBJECT );
    domRootNode.SetAttribute( "format", FormatName );
    domRootNode.SetAttribute( "formatVersion", (UInt32) FormatVersion );
    domRootNode.SetAttribute( "name", m_name );
    domRootNode.SetAttribute( "titleId", m_titleId );
    if ( 0 != m_cacheLimitInBytes )
        domRootNode.SetAttribute( "cacheLimitInBytes", m_cacheLimitInBytes );
    m_licence.WriteTo( domRootNode );

    bool success = WriteArray( domRootNode, "mounts", m_mounts, settings );
    success = WriteArray( domRootNode, "targets", m_targets, settings ) && success;
    success = WriteArray( domRootNode, "packs", m_packs, settings ) && success;
    if ( !m_items.empty() )
    {
        GUCEF::vector< size_t > order;
        order.reserve( m_items.size() );
        for ( size_t i=0; i<m_items.size(); ++i )
            order.push_back( i );
        std::stable_sort( order.begin(), order.end(), CItemIdOrder( m_items ) );
        CORE::CDataNode* array = domRootNode.AddChild( "items", GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<order.size(); ++i )
            success = m_items[ order[ i ] ].Serialize( *array->AddChild( CORE::CString::Empty ), settings ) && success;
    }
    success = WriteArray( domRootNode, "indexes", m_indexes, settings ) && success;
    success = WriteArray( domRootNode, "saved", m_saved, settings ) && success;
    WriteObject( domRootNode, "diagrams", m_diagrams );
    WriteObject( domRootNode, "view", m_view );
    WriteUnknown( domRootNode, m_unknownMembers );
    return success;
}

/*-------------------------------------------------------------------------*/

bool
CPackProject::Deserialize( const CORE::CDataNode& domRootNode, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    Clear();
    m_name = ReadText( domRootNode, "name" );
    m_titleId = ReadText( domRootNode, "titleId" );
    m_cacheLimitInBytes = ReadNumber( domRootNode, "cacheLimitInBytes", 0 );
    m_licence.ReadFrom( domRootNode );
    bool success = ReadArray( domRootNode, "mounts", m_mounts, settings );
    success = ReadArray( domRootNode, "targets", m_targets, settings ) && success;
    success = ReadArray( domRootNode, "packs", m_packs, settings ) && success;
    success = ReadArray( domRootNode, "items", m_items, settings ) && success;
    success = ReadArray( domRootNode, "indexes", m_indexes, settings ) && success;
    success = ReadArray( domRootNode, "saved", m_saved, settings ) && success;
    ReadObject( domRootNode, "diagrams", m_diagrams );
    ReadObject( domRootNode, "view", m_view );
    ReadUnknown( domRootNode, ProjectMembers, m_unknownMembers );
    return success;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CPackProject::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CPackProject( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackProject::GetClassTypeName( void ) const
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
