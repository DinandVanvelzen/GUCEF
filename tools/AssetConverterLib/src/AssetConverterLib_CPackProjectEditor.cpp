/*
 *  AssetConverterLib: changes of a pack project in memory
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

#ifndef ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#include "AssetConverterLib_CAssetPluginRegistry.h"
#define ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#include "AssetConverterLib_CIPackBuildSourceResolver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSOURCE_H
#include "AssetConverterLib_CPackBuildSource.h"
#define ASSETCONVERTERLIB_CPACKBUILDSOURCE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSOURCE_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDFOLDERCONTENT_H
#include "AssetConverterLib_CPackBuildFolderContent.h"
#define ASSETCONVERTERLIB_CPACKBUILDFOLDERCONTENT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDFOLDERCONTENT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H
#include "AssetConverterLib_CPackBuildReferenceIndex.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEINDEX_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPREGISTRY_H
#include "AssetConverterLib_CPackBuildStepRegistry.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEPREGISTRY_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#include "AssetConverterLib_CPackBuildStep.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEP_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#include "AssetConverterLib_CPackProjectPathRules.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#include "AssetConverterLib_CAssetKindRegistry.h"
#define ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETKINDREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CPackProjectEditor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 IdSize = 16;

/*-------------------------------------------------------------------------*/

bool
IsNullValue( const CORE::CVariant& value )
{GUCEF_TRACE;

    return GUCEF_DATATYPE_NULL == value.GetTypeId() || GUCEF_DATATYPE_NIL == value.GetTypeId();
}

/*-------------------------------------------------------------------------*/

bool
Fail( TPackProjectProblemVector& problems, const CORE::CString& code, const CORE::CString& text, const CORE::CString& itemId = CORE::CString::Empty )
{GUCEF_TRACE;

    problems.push_back( CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, code, text, itemId ) );
    return false;
}

/*-------------------------------------------------------------------------*/

template < class T >
Int32
FindEntry( const GUCEF::vector< T >& entries, const CORE::CString& ( T::*getId )( void ) const, const CORE::CString& id )
{GUCEF_TRACE;

    for ( size_t i=0; i<entries.size(); ++i )
        if ( ( entries[ i ].*getId )() == id )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

/** Merges the members of 'value' into an entry, which is made when it is not there; the id of the entry after that is in 'newId' */
template < class T >
bool
SetEntry( GUCEF::vector< T >& entries, const CORE::CString& ( T::*getId )( void ) const, void ( T::*setId )( const CORE::CString& ), const char* idName, const CORE::CString& id, const CORE::CDataNode& value, CORE::CString& newId, CORE::CString& reason )
{GUCEF_TRACE;

    const CORE::CDataNodeSerializableSettings settings;
    const Int32 index = FindEntry( entries, getId, id );
    CORE::CDataNode document( "entry", GUCEF_DATATYPE_OBJECT );
    T entry;
    if ( index >= 0 )
        entry = entries[ index ];
    else
        ( entry.*setId )( id );
    if ( !entry.Serialize( document, settings ) )
    {
        reason = "The entry \"" + id + "\" cannot be written as a document";
        return false;
    }
    CPackProjectEditor::MergePatch( document, value );
    if ( CPackProject::ReadText( document, idName ).IsNULLOrEmpty() )
        document.SetAttribute( CORE::CString( idName ), id );
    T changed;
    if ( !changed.Deserialize( document, settings ) )
    {
        reason = "The entry \"" + id + "\" gets a value that is not known";
        return false;
    }
    newId = ( changed.*getId )();
    if ( newId.IsNULLOrEmpty() )
    {
        reason = "An entry needs an id";
        return false;
    }
    if ( newId != id && FindEntry( entries, getId, newId ) >= 0 )
    {
        reason = "There is an entry \"" + newId + "\" already";
        return false;
    }
    if ( index >= 0 )
        entries[ index ] = changed;
    else
        entries.push_back( changed );
    return true;
}

/*-------------------------------------------------------------------------*/

/** A licence with a name and no restrictions would be taken for one without any: it has to say so */
bool
CheckLicence( const CPackProjectLicence& licence, CORE::CString& reason )
{GUCEF_TRACE;

    if ( !licence.IsValid( reason ) )
        return false;
    if ( licence.IsStated() || licence.GetName().IsNULLOrEmpty() )
        return true;
    reason = "A licence needs its \"restrictions\"; an empty list says that there are none";
    return false;
}

/*-------------------------------------------------------------------------*/

/** A selector with a name of its parts replaced: 'part' 0 for the target, 1 for the variant below 'target' */
void
RenameInSelector( CORE::CString& selector, const CORE::CString& target, const CORE::CString& variant, const CORE::CString& newTarget, const CORE::CString& newVariant )
{GUCEF_TRACE;

    const CORE::CString::StringVector parts = selector.ParseElements( ' ', false );
    CORE::CString result;
    for ( size_t p=0; p<parts.size(); ++p )
    {
        CORE::CString ofTarget;
        CORE::CString ofVariant;
        CORE::CString part = parts[ p ];
        if ( CPackProjectVariantSelector::SplitVariantName( part, ofTarget, ofVariant ) && ofTarget == target && ( variant.IsNULLOrEmpty() || ofVariant == variant ) )
            part = CPackProjectVariantSelector::MakeVariantName( newTarget, variant.IsNULLOrEmpty() ? ofVariant : newVariant );
        result += ( result.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( " " ) ) + part;
    }
    selector = result;
}

/*-------------------------------------------------------------------------*/

/** An empty variant stands for all of the target */
void
RenameVariant( CPackProject& project, const CORE::CString& target, const CORE::CString& variant, const CORE::CString& newTarget, const CORE::CString& newVariant )
{GUCEF_TRACE;

    for ( size_t p=0; p<project.GetPacks().size(); ++p )
    {
        for ( size_t v=0; v<project.GetPacks()[ p ].GetVariants().size(); ++v )
            RenameInSelector( project.GetPacks()[ p ].GetVariants()[ v ], target, variant, newTarget, newVariant );
        for ( size_t o=0; o<project.GetPacks()[ p ].GetOutputs().size(); ++o )
            RenameInSelector( project.GetPacks()[ p ].GetOutputs()[ o ].GetVariant(), target, variant, newTarget, newVariant );
    }
    for ( size_t i=0; i<project.GetItems().size(); ++i )
    {
        CPackProjectItem& item = project.GetItems()[ i ];
        for ( size_t p=0; p<item.GetPlacements().size(); ++p )
            RenameInSelector( item.GetPlacements()[ p ].GetVariants().GetText(), target, variant, newTarget, newVariant );
        for ( size_t b=0; b<item.GetWorkflow().GetBranches().size(); ++b )
            for ( size_t v=0; v<item.GetWorkflow().GetBranches()[ b ].GetVariants().size(); ++v )
                RenameInSelector( item.GetWorkflow().GetBranches()[ b ].GetVariants()[ v ], target, variant, newTarget, newVariant );
    }
}

/*-------------------------------------------------------------------------*/

/** The outputs of variants that are gone */
void
RemoveOutputs( CPackProject& project )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    project.GetVariantNames( names );
    for ( size_t p=0; p<project.GetPacks().size(); ++p )
    {
        TPackProjectOutputVector kept;
        for ( size_t o=0; o<project.GetPacks()[ p ].GetOutputs().size(); ++o )
            if ( names.end() != std::find( names.begin(), names.end(), project.GetPacks()[ p ].GetOutputs()[ o ].GetVariant() ) )
                kept.push_back( project.GetPacks()[ p ].GetOutputs()[ o ] );
        project.GetPacks()[ p ].GetOutputs().swap( kept );
    }
}

/*-------------------------------------------------------------------------*/

/** "image" and "texture" are both pictures, "scene" and "prefab" hold models */
CORE::CString
MakeKindGroup( const CORE::CString& kind )
{GUCEF_TRACE;

    if ( "texture" == kind )
        return "image";
    if ( "scene" == kind || "prefab" == kind )
        return "model";
    return kind;
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakeUniqueId( const CORE::CString& base, const CORE::CString::StringSet& taken )
{GUCEF_TRACE;

    CORE::CString id = base;
    for ( UInt32 n=2; taken.end() != taken.find( id ); ++n )
        id = base + "-" + CORE::UInt32ToString( n );
    return id;
}

/*-------------------------------------------------------------------------*/

CPackProjectWorkflowStep*
FindWorkflowStep( CPackProjectWorkflow& workflow, const CORE::CString& stepId )
{GUCEF_TRACE;

    for ( size_t s=0; s<workflow.GetTrunk().size(); ++s )
        if ( workflow.GetTrunk()[ s ].GetId() == stepId )
            return &workflow.GetTrunk()[ s ];
    for ( size_t b=0; b<workflow.GetBranches().size(); ++b )
        for ( size_t s=0; s<workflow.GetBranches()[ b ].GetSteps().size(); ++s )
            if ( workflow.GetBranches()[ b ].GetSteps()[ s ].GetId() == stepId )
                return &workflow.GetBranches()[ b ].GetSteps()[ s ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The step that a plan takes the pinned settings of an operation from, else the first one with the operation */
CPackProjectWorkflowStep*
FindWorkflowStepOfOperation( CPackProjectWorkflow& workflow, const CORE::CString& operation )
{GUCEF_TRACE;

    CPackProjectWorkflowStep* first = GUCEF_NULL;
    for ( size_t s=0; s<workflow.GetTrunk().size(); ++s )
    {
        if ( workflow.GetTrunk()[ s ].GetOperation() != operation )
            continue;
        if ( workflow.GetTrunk()[ s ].IsPinned() )
            return &workflow.GetTrunk()[ s ];
        first = GUCEF_NULL != first ? first : &workflow.GetTrunk()[ s ];
    }
    for ( size_t b=0; b<workflow.GetBranches().size(); ++b )
        for ( size_t s=0; s<workflow.GetBranches()[ b ].GetSteps().size() && GUCEF_NULL == first; ++s )
            if ( workflow.GetBranches()[ b ].GetSteps()[ s ].GetOperation() == operation )
                first = &workflow.GetBranches()[ b ].GetSteps()[ s ];
    return first;
}

/*-------------------------------------------------------------------------*/

/** Whether a person can set how a step works */
bool
HasOwnSettings( const CORE::CString& operation )
{GUCEF_TRACE;

    return CPackBuildStep::OperationSource != operation && CPackBuildStep::OperationFetch != operation && CPackBuildStep::OperationCopy != operation &&
           CPackBuildStep::OperationRewrite != operation && CPackBuildStep::OperationPack != operation;
}

/*-------------------------------------------------------------------------*/

typedef GUCEF::map< CORE::CString, CORE::CDataNode > TDocumentMap;

template < class T >
void
MakeDocuments( const GUCEF::vector< T >& entries, const CORE::CString& ( T::*getId )( void ) const, const CORE::CString& prefix, TDocumentMap& documents )
{GUCEF_TRACE;

    const CORE::CDataNodeSerializableSettings settings;
    for ( size_t i=0; i<entries.size(); ++i )
    {
        CORE::CDataNode& document = documents[ prefix + ( entries[ i ].*getId )() ];
        document = CORE::CDataNode( "entry", GUCEF_DATATYPE_OBJECT );
        entries[ i ].Serialize( document, settings );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
MemberText( const CORE::CDataNode& document, const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CDataNode* child = document.FindChild( name );
    if ( GUCEF_NULL != child )
        return CCanonicalJson::ToJson( *child );
    return document.IsAttribute( name ) ? CCanonicalJson::FormatValue( document.GetAttributeValue( name ) ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
FindChangedMembers( const CORE::CDataNode& before, const CORE::CDataNode& after, CORE::CString::StringSet& members )
{GUCEF_TRACE;

    const CORE::CDataNode* const documents[] = { &before, &after };
    CORE::CString::StringSet names;
    for ( size_t d=0; d<2; ++d )
    {
        for ( CORE::CDataNode::TAttributeMap::const_iterator a = documents[ d ]->AttributeBegin(); a != documents[ d ]->AttributeEnd(); ++a )
            names.insert( (*a).first );
        for ( CORE::CDataNode::const_iterator c = documents[ d ]->ConstBegin(); c != documents[ d ]->ConstEnd(); ++c )
            names.insert( (*c)->GetName() );
    }
    for ( CORE::CString::StringSet::const_iterator n = names.begin(); n != names.end(); ++n )
        if ( MemberText( before, *n ) != MemberText( after, *n ) )
            members.insert( *n );
}

/*-------------------------------------------------------------------------*/

/** Collects the changes of one kind of entries */
class CChangeList
{
    public:

    explicit CChangeList( CORE::CDataNode& changes )
        : m_changes( &changes )
        , m_count( 0 )
    {GUCEF_TRACE;

    }

    void Add( const CORE::CString& kind, const CORE::CString& id, const char* change, const CORE::CString::StringSet& members )
    {GUCEF_TRACE;

        if ( ++m_count > CPackProjectEditor::MaxDescribedChanges )
            return;
        CORE::CDataNode* entry = m_changes->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "kind", kind );
        entry->SetAttribute( "id", id );
        entry->SetAttribute( "change", CORE::CString( change ) );
        if ( !members.empty() )
            CPackProject::WriteTextList( *entry, "members", CORE::CString::StringVector( members.begin(), members.end() ) );
    }

    void Finish( void )
    {GUCEF_TRACE;

        if ( m_count <= CPackProjectEditor::MaxDescribedChanges )
            return;
        CORE::CDataNode* entry = m_changes->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "change", CORE::CString( "more" ) );
        entry->SetAttribute( "count", m_count - CPackProjectEditor::MaxDescribedChanges );
    }

    /** True when something differs */
    bool Compare( const CORE::CString& kind, const TDocumentMap& before, const TDocumentMap& after, CORE::CString::StringVector* rebuilt )
    {GUCEF_TRACE;

        bool differs = false;
        for ( TDocumentMap::const_iterator b = before.begin(); b != before.end(); ++b )
        {
            const TDocumentMap::const_iterator a = after.find( (*b).first );
            CORE::CString::StringSet members;
            if ( a == after.end() )
            {
                Add( kind, (*b).first, "removed", members );
                differs = true;
                continue;
            }
            FindChangedMembers( (*b).second, (*a).second, members );
            if ( members.empty() )
                continue;
            differs = true;
            Add( kind, (*b).first, "changed", members );
            if ( GUCEF_NULL != rebuilt && ( members.end() != members.find( "link" ) || members.end() != members.find( "placements" ) || members.end() != members.find( "type" ) ||
                                            members.end() != members.find( "usage" ) || members.end() != members.find( "workflow" ) || members.end() != members.find( "parts" ) ) )
                rebuilt->push_back( (*b).first );
        }
        for ( TDocumentMap::const_iterator a = after.begin(); a != after.end(); ++a )
        {
            if ( before.end() != before.find( (*a).first ) )
                continue;
            Add( kind, (*a).first, "added", CORE::CString::StringSet() );
            differs = true;
            if ( GUCEF_NULL != rebuilt )
                rebuilt->push_back( (*a).first );
        }
        return differs;
    }

    private:

    CORE::CDataNode* m_changes;
    UInt32 m_count;
};

/*-------------------------------------------------------------------------*/

void
MakeSettingsDocument( const CPackProject& project, TDocumentMap& documents )
{GUCEF_TRACE;

    CORE::CDataNode& document = documents[ project.GetName() ];
    document = CORE::CDataNode( "settings", GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "titleId", project.GetTitleId() );
    document.SetAttribute( "cacheLimitInBytes", project.GetCacheLimitInBytes() );
    CPackProject::WriteObject( document, "view", project.GetView() );
    project.GetLicence().WriteTo( document );
}

/*-------------------------------------------------------------------------*/

void
MakeDiagramDocuments( const CPackProject& project, TDocumentMap& documents )
{GUCEF_TRACE;

    for ( CORE::CDataNode::const_iterator d = project.GetDiagrams().ConstBegin(); d != project.GetDiagrams().ConstEnd(); ++d )
        documents[ (*d)->GetName() ] = *(*d);
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectEditor::CPackProjectEditor( CPackProject& project, CIPackBuildSourceResolver* resolver )
    : m_project( &project )
    , m_resolver( resolver )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackProjectEditor::~CPackProjectEditor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackProjectEditor::MakeId( CORE::CString& id )
{GUCEF_TRACE;

    UInt8 bytes[ IdSize ];
    if ( !CORE::CRandom::GetRandomBytes( bytes, IdSize ) )
        return false;
    id = CORE::ConvertBytesToLowerHexString( bytes, IdSize );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectEditor::CompleteIds( CPackProject& project )
{GUCEF_TRACE;

    if ( project.GetTitleId().IsNULLOrEmpty() && !MakeId( project.GetTitleId() ) )
        return false;
    for ( size_t p=0; p<project.GetPacks().size(); ++p )
    {
        CPackProjectPack& pack = project.GetPacks()[ p ];
        for ( size_t t=0; t<project.GetTargets().size(); ++t )
        {
            for ( size_t v=0; v<project.GetTargets()[ t ].GetVariants().size(); ++v )
            {
                if ( !pack.IsBuiltFor( project.GetTargets()[ t ].GetId(), project.GetTargets()[ t ].GetVariants()[ v ].GetId() ) )
                    continue;
                const CORE::CString name = CPackProjectVariantSelector::MakeVariantName( project.GetTargets()[ t ].GetId(), project.GetTargets()[ t ].GetVariants()[ v ].GetId() );
                Int32 output = FindEntry( pack.GetOutputs(), &CPackProjectOutput::GetVariant, name );
                if ( output < 0 )
                {
                    pack.GetOutputs().push_back( CPackProjectOutput() );
                    pack.GetOutputs().back().SetVariant( name );
                    output = (Int32) pack.GetOutputs().size() - 1;
                }
                if ( pack.GetOutputs()[ output ].GetPackId().IsNULLOrEmpty() && !MakeId( pack.GetOutputs()[ output ].GetPackId() ) )
                    return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectEditor::MergePatch( CORE::CDataNode& document, const CORE::CDataNode& patch )
{GUCEF_TRACE;

    for ( CORE::CDataNode::TAttributeMap::const_iterator a = patch.AttributeBegin(); a != patch.AttributeEnd(); ++a )
    {
        document.DelChild( (*a).first );
        document.DelAttribute( (*a).first );
        if ( !IsNullValue( (*a).second ) )
            document.SetAttribute( (*a).first, (*a).second );
    }
    for ( CORE::CDataNode::const_iterator c = patch.ConstBegin(); c != patch.ConstEnd(); ++c )
    {
        const CORE::CDataNode& child = *(*c);
        const CORE::CString& name = child.GetName();
        document.DelAttribute( name );
        CORE::CDataNode* present = document.FindChild( name );
        if ( GUCEF_DATATYPE_NULL == child.GetNodeType() || GUCEF_DATATYPE_NIL == child.GetNodeType() )
        {
            document.DelChild( name );
            continue;
        }
        if ( GUCEF_DATATYPE_OBJECT == child.GetNodeType() )
        {
            if ( GUCEF_NULL == present || GUCEF_DATATYPE_OBJECT != present->GetNodeType() )
            {
                document.DelChild( name );
                present = document.AddChild( name, GUCEF_DATATYPE_OBJECT );
            }
            MergePatch( *present, child );
            continue;
        }
        document.DelChild( name );
        document.AddChild( child );
    }
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectEditor::Trace( const CORE::CString& mount, const CORE::CString& path, bool exactFile, const CORE::CString& itemType, CPackProjectLink& link, CORE::CString& reason )
{GUCEF_TRACE;

    if ( FindEntry( m_project->GetMounts(), &CPackProjectMount::GetName, mount ) < 0 )
    {
        reason = "The project has no mount \"" + mount + "\"";
        return false;
    }
    if ( GUCEF_NULL == m_resolver )
    {
        reason = "There is nothing to trace a file with here";
        return false;
    }
    CPackProjectLink traced;
    if ( !m_resolver->Trace( mount, path, exactFile, traced, reason ) || !traced.IsLinked() )
    {
        if ( reason.IsNULLOrEmpty() )
            reason = "The file \"" + path + "\" cannot be traced to an original";
        return false;
    }
    const CAssetKindRegistry& kinds = CAssetConverterGlobal::Instance()->GetPluginRegistry().GetKinds();
    const CORE::CString kind = CAssetKindRegistry::GetKindId( kinds.GetKindOfPath( traced.GetAssetPath() ) );
    if ( !itemType.IsNULLOrEmpty() && traced.IsFolder() != ( CPackBuildFolderContent::ItemType == itemType ) )
    {
        reason = "\"" + path + ( traced.IsFolder() ? "\" is a folder, which needs an item of the type \"folder\"" : "\" is a file and the item is a folder" );
        return false;
    }
    // the ending of a container does not tell what it holds: the conversion does
    if ( !traced.IsFolder() && !itemType.IsNULLOrEmpty() && kind != CAssetKindRegistry::GetKindId( ASSETKIND_OTHER ) &&
         kind != CAssetKindRegistry::GetKindId( ASSETKIND_PACKAGE ) && MakeKindGroup( kind ) != MakeKindGroup( itemType ) )
    {
        reason = "The file is of the kind \"" + kind + "\" and the item needs \"" + itemType + "\"";
        return false;
    }
    link = traced;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectEditor::TraceOperation( const CORE::CDataNode& operation, const CORE::CString& itemType, CPackProjectLink& link, CORE::CString& reason )
{GUCEF_TRACE;

    const CORE::CString originalPath = CPackProject::ReadText( operation, "originalPath" );
    CPackProjectLink traced;
    if ( !Trace( CPackProject::ReadText( operation, "mount" ), CPackProject::ReadText( operation, "path" ), CPackProject::ReadFlag( operation, "exactFile", false ),
                 itemType, traced, reason ) )
        return false;

    CORE::CString::StringVector without;
    CPackProject::ReadTextList( operation, "without", without );
    if ( !without.empty() )
    {
        if ( !traced.IsFolder() )
        {
            reason = "Files can be left out of a folder only";
            return false;
        }
        traced.SetWithout( without );
        traced.GetSha256().Clear();
        CPackBuildSource source;
        if ( !m_resolver->Resolve( traced, source ) || source.GetOriginalSha256().IsNULLOrEmpty() )
        {
            reason = source.GetReason();
            return false;
        }
        traced.SetSha256( source.GetOriginalSha256() );
    }
    if ( originalPath.IsNULLOrEmpty() )
    {
        link = traced;
        return true;
    }

    // the item is about the original; what is packed was made from it elsewhere
    if ( !traced.GetSourcePack().IsNULLOrEmpty() )
    {
        reason = "What was made from an original outside of the project cannot be a file of a store";
        return false;
    }
    CPackProjectLink original;
    if ( !Trace( CPackProject::ReadText( operation, "originalMount" ), originalPath, false, CORE::CString::Empty, original, reason ) )
        return false;
    original.SetPickedMount( traced.GetMount() );
    original.SetPickedStage( PACKASSETSTAGE_ORIGINAL );
    original.GetPickedTarget().Clear();
    original.SetPickedPath( traced.GetAssetPath() );
    original.SetPickedSha256( traced.GetSha256() );
    original.SetIsExactFile( true );
    original.SetIsFolder( traced.IsFolder() );
    original.SetWithout( traced.GetWithout() );
    link = original;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectEditor::Set( CPackProject& project, const CORE::CString& kind, const CORE::CString& id, const CORE::CString& parent, const CORE::CDataNode& value, CORE::CString& reason )
{GUCEF_TRACE;

    if ( "settings" == kind )
    {
        CORE::CDataNode document( "settings", GUCEF_DATATYPE_OBJECT );
        document.SetAttribute( "name", project.GetName() );
        document.SetAttribute( "titleId", project.GetTitleId() );
        document.SetAttribute( "cacheLimitInBytes", project.GetCacheLimitInBytes() );
        CPackProject::WriteObject( document, "view", project.GetView() );
        project.GetLicence().WriteTo( document );
        CORE::CDataNode present( document );
        MergePatch( document, value );
        for ( CORE::CDataNode::TAttributeMap::const_iterator a = document.AttributeBegin(); a != document.AttributeEnd(); ++a )
            if ( !present.IsAttribute( (*a).first ) )
                reason = "The settings of a project have no member \"" + (*a).first + "\"";
        for ( CORE::CDataNode::const_iterator c = document.ConstBegin(); c != document.ConstEnd(); ++c )
            if ( "view" != (*c)->GetName() && CPackProjectLicence::MemberName != (*c)->GetName() )
                reason = "The settings of a project are the name, the title id, the limit of the cache, the view and the licence";
        CPackProjectLicence licence;
        licence.ReadFrom( document );
        CheckLicence( licence, reason );
        CORE::CDataNode view;
        CPackProject::ReadObject( document, "view", view );
        if ( view.IsAttribute( "pixelSizeAtNearest" ) && !( view.GetAttributeValue( "pixelSizeAtNearest" ).AsFloat32( -1.0f ) >= 0.0f ) )
            reason = "The size of a pixel at the nearest view is a number of metres that is not below 0";
        if ( !reason.IsNULLOrEmpty() )
            return false;
        project.SetName( CPackProject::ReadText( document, "name" ) );
        project.SetTitleId( CPackProject::ReadText( document, "titleId" ) );
        project.SetCacheLimitInBytes( CPackProject::ReadNumber( document, "cacheLimitInBytes", 0 ) );
        project.SetView( view );
        project.GetLicence() = licence;
        if ( project.GetName().IsNULLOrEmpty() )
            reason = "A project needs a name";
        return reason.IsNULLOrEmpty();
    }
    if ( id.IsNULLOrEmpty() )
    {
        reason = "An entry needs an id";
        return false;
    }
    CORE::CString newId;
    if ( "mount" == kind )
    {
        if ( CPackBuildReferenceIndex::PackSource == ( value.IsAttribute( "name" ) ? CPackProject::ReadText( value, "name" ) : id ) + ":/" )
        {
            reason = "\"pack\" stands for the places in the packs and cannot be the name of a mount";
            return false;
        }
        if ( !SetEntry( project.GetMounts(), &CPackProjectMount::GetName, &CPackProjectMount::SetName, "name", id, value, newId, reason ) )
            return false;
        if ( !CheckLicence( project.GetMounts()[ FindEntry( project.GetMounts(), &CPackProjectMount::GetName, newId ) ].GetLicence(), reason ) )
            return false;
        for ( size_t i=0; newId != id && i<project.GetItems().size(); ++i )
            if ( project.GetItems()[ i ].GetLink().GetMount() == id )
                project.GetItems()[ i ].GetLink().SetMount( newId );
        for ( size_t i=0; newId != id && i<project.GetItems().size(); ++i )
            if ( project.GetItems()[ i ].GetLink().GetPickedMount() == id )
                project.GetItems()[ i ].GetLink().SetPickedMount( newId );
        for ( size_t s=0; newId != id && s<project.GetSaved().size(); ++s )
            if ( project.GetSaved()[ s ].GetLink().GetMount() == id )
                project.GetSaved()[ s ].GetLink().SetMount( newId );
        const CORE::CString oldStart = id + ":";
        for ( size_t x=0; newId != id && x<project.GetIndexes().size(); ++x )
            for ( size_t r=0; r<project.GetIndexes()[ x ].GetRoots().size(); ++r )
                if ( project.GetIndexes()[ x ].GetRoots()[ r ].GetSource().StartsWith( oldStart ) )
                    project.GetIndexes()[ x ].GetRoots()[ r ].SetSource( newId + ":" + CORE::CString( project.GetIndexes()[ x ].GetRoots()[ r ].GetSource().C_String() + oldStart.ByteSize() - 1 ) );
        return true;
    }
    if ( "target" == kind )
    {
        if ( !SetEntry( project.GetTargets(), &CPackProjectTarget::GetId, &CPackProjectTarget::SetId, "id", id, value, newId, reason ) )
            return false;
        if ( newId != id )
            RenameVariant( project, id, CORE::CString::Empty, newId, CORE::CString::Empty );
        return true;
    }
    if ( "variant" == kind )
    {
        const Int32 target = FindEntry( project.GetTargets(), &CPackProjectTarget::GetId, parent );
        if ( target < 0 )
        {
            reason = "There is no target \"" + parent + "\"; \"parent\" names the target of a variant";
            return false;
        }
        TPackProjectVariantVector& variants = project.GetTargets()[ target ].GetVariants();
        if ( !SetEntry( variants, &CPackProjectVariant::GetId, &CPackProjectVariant::SetId, "id", id, value, newId, reason ) )
            return false;
        CPackProjectVariant& variant = variants[ FindEntry( variants, &CPackProjectVariant::GetId, newId ) ];
        if ( variant.GetProfileId().IsNULLOrEmpty() )
        {
            reason = "A variant needs a profile";
            return false;
        }
        if ( newId != id )
            RenameVariant( project, parent, id, parent, newId );
        return true;
    }
    if ( "pack" == kind )
    {
        const bool isNew = FindEntry( project.GetPacks(), &CPackProjectPack::GetId, id ) < 0;
        if ( !SetEntry( project.GetPacks(), &CPackProjectPack::GetId, &CPackProjectPack::SetId, "id", id, value, newId, reason ) )
            return false;
        CPackProjectPack& pack = project.GetPacks()[ FindEntry( project.GetPacks(), &CPackProjectPack::GetId, newId ) ];
        if ( isNew && pack.GetVariants().empty() )
            pack.GetVariants().push_back( "*/*" );
        for ( size_t i=0; newId != id && i<project.GetItems().size(); ++i )
            for ( size_t p=0; p<project.GetItems()[ i ].GetPlacements().size(); ++p )
                if ( project.GetItems()[ i ].GetPlacements()[ p ].GetPackId() == id )
                    project.GetItems()[ i ].GetPlacements()[ p ].SetPackId( newId );
        return true;
    }
    if ( "index" == kind )
        return SetEntry( project.GetIndexes(), &CPackProjectIndex::GetId, &CPackProjectIndex::SetId, "id", id, value, newId, reason );
    if ( "diagram" == kind )
    {
        if ( GUCEF_NULL == project.FindItem( id ) )
        {
            reason = "There is no item \"" + id + "\"";
            return false;
        }
        project.GetDiagrams().SetNodeType( GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* diagram = project.GetDiagrams().FindChild( id );
        if ( GUCEF_NULL == diagram )
            diagram = project.GetDiagrams().AddChild( id, GUCEF_DATATYPE_OBJECT );
        MergePatch( *diagram, value );
        return true;
    }
    reason = "Nothing is set in \"" + kind + "\"";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectEditor::Remove( CPackProject& project, const CORE::CString& kind, const CORE::CString& id, const CORE::CString& parent, CORE::CString& reason )
{GUCEF_TRACE;

    Int32 at = -1;
    if ( "mount" == kind && ( at = FindEntry( project.GetMounts(), &CPackProjectMount::GetName, id ) ) >= 0 )
    {
        UInt32 uses = 0;
        for ( size_t i=0; i<project.GetItems().size(); ++i )
            uses += project.GetItems()[ i ].GetLink().IsLinked() && ( project.GetItems()[ i ].GetLink().GetMount() == id || project.GetItems()[ i ].GetLink().GetPickedMount() == id ) ? 1 : 0;
        for ( size_t s=0; s<project.GetSaved().size(); ++s )
            uses += project.GetSaved()[ s ].GetLink().GetMount() == id ? 1 : 0;
        if ( uses > 0 )
        {
            reason = CORE::UInt32ToString( uses ) + " links use the mount \"" + id + "\"";
            return false;
        }
        project.GetMounts().erase( project.GetMounts().begin() + at );
        return true;
    }
    if ( "target" == kind && ( at = FindEntry( project.GetTargets(), &CPackProjectTarget::GetId, id ) ) >= 0 )
    {
        project.GetTargets().erase( project.GetTargets().begin() + at );
        RemoveOutputs( project );
        return true;
    }
    if ( "variant" == kind )
    {
        const Int32 target = FindEntry( project.GetTargets(), &CPackProjectTarget::GetId, parent );
        at = target < 0 ? -1 : FindEntry( project.GetTargets()[ target ].GetVariants(), &CPackProjectVariant::GetId, id );
        if ( at >= 0 )
        {
            project.GetTargets()[ target ].GetVariants().erase( project.GetTargets()[ target ].GetVariants().begin() + at );
            RemoveOutputs( project );
            return true;
        }
    }
    if ( "pack" == kind && ( at = FindEntry( project.GetPacks(), &CPackProjectPack::GetId, id ) ) >= 0 )
    {
        // the items stay on the list, without a place in this pack
        project.GetPacks().erase( project.GetPacks().begin() + at );
        for ( size_t i=0; i<project.GetItems().size(); ++i )
        {
            TPackProjectPlacementVector kept;
            for ( size_t p=0; p<project.GetItems()[ i ].GetPlacements().size(); ++p )
                if ( project.GetItems()[ i ].GetPlacements()[ p ].GetPackId() != id )
                    kept.push_back( project.GetItems()[ i ].GetPlacements()[ p ] );
            project.GetItems()[ i ].GetPlacements().swap( kept );
        }
        return true;
    }
    if ( "index" == kind && ( at = FindEntry( project.GetIndexes(), &CPackProjectIndex::GetId, id ) ) >= 0 )
    {
        project.GetIndexes().erase( project.GetIndexes().begin() + at );
        return true;
    }
    if ( "diagram" == kind && project.GetDiagrams().DelChild( id ) )
        return true;
    reason = "There is no " + kind + " \"" + id + "\"";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectEditor::Edit( const CORE::CDataNode& operation, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    const CORE::CString set = CPackProject::ReadText( operation, "set" );
    const CORE::CString remove = CPackProject::ReadText( operation, "remove" );
    if ( set.IsNULLOrEmpty() == remove.IsNULLOrEmpty() )
        return Fail( problems, CPackProjectProblem::CodeSchema, "A change has either \"set\" or \"remove\"" );
    const CORE::CString id = CPackProject::ReadText( operation, "id" );
    const CORE::CString parent = CPackProject::ReadText( operation, "parent" );
    CPackProject changed( *m_project );
    CORE::CString reason;
    bool success = false;
    if ( !remove.IsNULLOrEmpty() )
        success = Remove( changed, remove, id, parent, reason );
    else
    {
        CORE::CDataNode value;
        CPackProject::ReadObject( operation, "value", value );
        success = Set( changed, set, id, parent, value, reason );
    }
    if ( !success )
        return Fail( problems, CPackProjectProblem::CodeUnknownId, reason );
    *m_project = changed;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectEditor::ChangeItem( CPackProject& project, const CORE::CString& action, const CORE::CDataNode& operation, CORE::CString& itemId, CORE::CString& reason )
{GUCEF_TRACE;

    const CORE::CDataNodeSerializableSettings settings;
    const CORE::CString path = CPackProject::ReadText( operation, "path" );
    CORE::CDataNode given;
    CPackProject::ReadObject( operation, "item", given );
    given.SetNodeType( GUCEF_DATATYPE_OBJECT );

    if ( "add" == action || "change" == action )
    {
        const bool isNew = "add" == action;
        CPackProjectItem* present = isNew ? GUCEF_NULL : project.FindItem( itemId );
        if ( !isNew && GUCEF_NULL == present )
        {
            reason = "There is no item \"" + itemId + "\"";
            return false;
        }
        CORE::CDataNode document( "item", GUCEF_DATATYPE_OBJECT );
        if ( !isNew )
            present->Serialize( document, settings );
        MergePatch( document, given );
        CPackProjectItem item;
        if ( !item.Deserialize( document, settings ) )
        {
            reason = "The item gets a value that is not known";
            return false;
        }
        for ( size_t p=0; p<item.GetPlacements().size(); ++p )
        {
            CPackProjectPlacement& placement = item.GetPlacements()[ p ];
            if ( placement.GetPackId().IsNULLOrEmpty() && !project.GetPacks().empty() )
                placement.SetPackId( project.GetPacks().front().GetId() );
            if ( placement.GetFormat().IsNULLOrEmpty() && !placement.IsExcluded() )
                placement.SetFormat( CPackProjectPlacement::FormatAuto );
            CORE::CString normalised;
            if ( CPackProjectPathRules::Normalise( placement.GetPath(), normalised ) )
                placement.SetPath( normalised );
        }
        if ( isNew )
        {
            if ( !path.IsNULLOrEmpty() && !TraceOperation( operation, item.GetType(), item.GetLink(), reason ) )
                return false;
            if ( item.GetType().IsNULLOrEmpty() && item.GetLink().IsFolder() )
                item.SetType( CPackBuildFolderContent::ItemType );
            if ( item.GetType().IsNULLOrEmpty() && item.GetLink().IsLinked() )
                item.SetType( CAssetKindRegistry::GetKindId( CAssetConverterGlobal::Instance()->GetPluginRegistry().GetKinds().GetKindOfPath( item.GetLink().GetAssetPath() ) ) );
            if ( item.GetId().IsNULLOrEmpty() )
                item.SetId( itemId );
            if ( item.GetId().IsNULLOrEmpty() )
            {
                const CORE::CString base = !item.GetPlacements().empty() ? item.GetPlacements().front().GetPath() : item.GetLink().GetAssetPath();
                if ( base.IsNULLOrEmpty() )
                {
                    reason = "A new item needs an id, a place in a pack or a source";
                    return false;
                }
                CORE::CString::StringSet taken;
                for ( size_t i=0; i<project.GetItems().size(); ++i )
                    taken.insert( project.GetItems()[ i ].GetId() );
                item.SetId( MakeUniqueId( CPackProjectPathRules::MakeItemId( base ), taken ) );
            }
            if ( item.GetPlacements().empty() && item.GetLink().IsLinked() && !project.GetPacks().empty() )
            {
                CPackProjectPlacement placement;
                placement.SetPackId( project.GetPacks().front().GetId() );
                placement.SetPath( item.GetLink().GetAssetPath() );
                placement.SetFormat( CPackProjectPlacement::FormatAuto );
                item.GetPlacements().push_back( placement );
            }
        }
        if ( item.GetType().IsNULLOrEmpty() )
        {
            reason = "An item needs a type";
            return false;
        }
        if ( ( isNew || item.GetId() != itemId ) && GUCEF_NULL != project.FindItem( item.GetId() ) )
        {
            reason = "There is an item \"" + item.GetId() + "\" already";
            return false;
        }
        if ( isNew )
            project.GetItems().push_back( item );
        else
        {
            *present = item;
            for ( size_t x=0; item.GetId() != itemId && x<project.GetIndexes().size(); ++x )
                if ( project.GetIndexes()[ x ].GetItemId() == itemId )
                    project.GetIndexes()[ x ].SetItemId( item.GetId() );
            CORE::CDataNode* diagram = item.GetId() != itemId ? project.GetDiagrams().FindChild( itemId ) : GUCEF_NULL;
            if ( GUCEF_NULL != diagram )
                diagram->SetName( item.GetId() );
        }
        itemId = item.GetId();
        return true;
    }

    CPackProjectItem* item = project.FindItem( itemId );
    if ( GUCEF_NULL == item )
    {
        reason = "There is no item \"" + itemId + "\"";
        return false;
    }
    if ( "remove" == action )
    {
        for ( size_t x=0; x<project.GetIndexes().size(); ++x )
        {
            if ( project.GetIndexes()[ x ].GetItemId() == itemId )
            {
                reason = "The item is the index \"" + project.GetIndexes()[ x ].GetId() + "\"";
                return false;
            }
        }
        project.GetDiagrams().DelChild( itemId );
        for ( size_t i=0; i<project.GetItems().size(); ++i )
        {
            if ( project.GetItems()[ i ].GetId() != itemId )
                continue;
            project.GetItems().erase( project.GetItems().begin() + i );
            break;
        }
        return true;
    }
    if ( "link" == action )
    {
        if ( path.IsNULLOrEmpty() )
        {
            reason = "A link needs a mount and a path";
            return false;
        }
        return TraceOperation( operation, item->GetType(), item->GetLink(), reason );
    }
    if ( "unlink" == action )
    {
        item->SetLink( CPackProjectLink() );
        return true;
    }
    if ( "accept" == action )
    {
        CPackBuildSource source;
        if ( !item->GetLink().IsLinked() || GUCEF_NULL == m_resolver || !m_resolver->Resolve( item->GetLink(), source ) || source.GetOriginalSha256().IsNULLOrEmpty() )
        {
            reason = "The original of the item cannot be read here" + ( source.GetReason().IsNULLOrEmpty() ? CORE::CString::Empty : ": " + source.GetReason() );
            return false;
        }
        item->GetLink().SetSha256( source.GetOriginalSha256() );
        if ( 0 != source.GetLink().GetRevision() )
            item->GetLink().SetRevision( source.GetLink().GetRevision() );
        CPackProjectLink picked;
        if ( item->GetLink().GetPickedLink( picked ) )
        {
            CPackBuildSource content;
            if ( !m_resolver->Resolve( picked, content ) || content.GetOriginalSha256().IsNULLOrEmpty() )
            {
                reason = "What was made from the original cannot be read here" + ( content.GetReason().IsNULLOrEmpty() ? CORE::CString::Empty : ": " + content.GetReason() );
                return false;
            }
            item->GetLink().SetPickedSha256( content.GetOriginalSha256() );
        }
        return true;
    }
    if ( "pin" == action || "unpin" == action )
    {
        const CORE::CString stepId = CPackProject::ReadText( operation, "stepId" );
        const CORE::CString stepOperation = CPackProject::ReadText( operation, "operation" );
        CPackProjectWorkflowStep* step = stepOperation.IsNULLOrEmpty() ? FindWorkflowStep( item->GetWorkflow(), stepId ) : FindWorkflowStepOfOperation( item->GetWorkflow(), stepOperation );
        if ( GUCEF_NULL == step && !stepOperation.IsNULLOrEmpty() && "pin" == action )
        {
            // the workflow is made with a plan: the step gets its place in it then
            CPackProjectWorkflowStep added;
            added.SetOperation( stepOperation );
            added.SetSettings( CORE::CDataNode( "settings", GUCEF_DATATYPE_OBJECT ) );
            UInt32 number = (UInt32) item->GetWorkflow().GetTrunk().size() + 1;
            while ( GUCEF_NULL != FindWorkflowStep( item->GetWorkflow(), "s" + CORE::UInt32ToString( number ) ) )
                ++number;
            added.SetId( "s" + CORE::UInt32ToString( number ) );
            if ( !CAssetConverterGlobal::Instance()->GetPackBuildStepRegistry().Find( stepOperation ).IsNULL() && HasOwnSettings( stepOperation ) )
            {
                item->GetWorkflow().GetTrunk().push_back( added );
                step = &item->GetWorkflow().GetTrunk().back();
            }
        }
        if ( GUCEF_NULL == step )
        {
            reason = stepOperation.IsNULLOrEmpty() ? "The workflow of the item has no step \"" + stepId + "\"" : "There is no step \"" + stepOperation + "\" with settings of its own";
            return false;
        }
        if ( "unpin" == action )
        {
            step->SetIsPinned( false );
            return true;
        }
        if ( !HasOwnSettings( step->GetOperation() ) )
        {
            reason = "A step \"" + step->GetOperation() + "\" has no settings of its own";
            return false;
        }
        CORE::CDataNode values;
        CPackProject::ReadObject( operation, "settings", values );
        step->GetSettings().SetNodeType( GUCEF_DATATYPE_OBJECT );
        MergePatch( step->GetSettings(), values );
        step->SetIsPinned( true );
        return true;
    }
    reason = "\"" + action + "\" is no change of an item";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectEditor::EditItem( const CORE::CDataNode& operation, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    // only the item and the indexes change: a copy of a long list for each of many changes would take most of the time
    const CORE::CString action = CPackProject::ReadText( operation, "action" );
    CORE::CString itemId = CPackProject::ReadText( operation, "id" );
    CORE::CString reason;
    if ( ChangeItem( *m_project, action, operation, itemId, reason ) )
        return true;
    return Fail( problems, "link" == action || "accept" == action || "add" == action ? CPackProjectProblem::CodeItemUnavailable : CPackProjectProblem::CodeUnknownId, reason, itemId );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectEditor::EditSaved( const CORE::CDataNode& arguments, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    const CORE::CString action = CPackProject::ReadText( arguments, "action" );
    const CORE::CString id = CPackProject::ReadText( arguments, "id" );
    if ( "remove" == action )
    {
        const Int32 at = FindEntry( m_project->GetSaved(), &CPackProjectSavedLink::GetId, id );
        if ( at < 0 )
            return Fail( problems, CPackProjectProblem::CodeUnknownId, "Nothing is saved with the id \"" + id + "\"" );
        m_project->GetSaved().erase( m_project->GetSaved().begin() + at );
        return true;
    }
    if ( "add" != action )
        return Fail( problems, CPackProjectProblem::CodeSchema, "\"" + action + "\" is no change of the saved links" );

    CPackProjectSavedLink saved;
    CORE::CString reason;
    if ( !Trace( CPackProject::ReadText( arguments, "mount" ), CPackProject::ReadText( arguments, "path" ), false, CORE::CString::Empty, saved.GetLink(), reason ) )
        return Fail( problems, CPackProjectProblem::CodeItemUnavailable, reason );
    saved.SetNote( CPackProject::ReadText( arguments, "note" ) );
    CPackProject::ReadTextList( arguments, "types", saved.GetTypes() );
    CORE::CString::StringSet taken;
    for ( size_t s=0; s<m_project->GetSaved().size(); ++s )
        taken.insert( m_project->GetSaved()[ s ].GetId() );
    if ( !id.IsNULLOrEmpty() && taken.end() != taken.find( id ) )
        return Fail( problems, CPackProjectProblem::CodeDuplicateId, "There is a saved link \"" + id + "\" already" );
    saved.SetId( !id.IsNULLOrEmpty() ? id : MakeUniqueId( CPackProjectPathRules::MakeItemId( CVfsPaths::NameOf( saved.GetLink().GetAssetPath() ) ), taken ) );
    m_project->GetSaved().push_back( saved );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPackProjectEditor::DescribeChanges( const CPackProject& before, const CPackProject& after, CORE::CDataNode& changes, CORE::CString::StringVector& itemIds, bool& structureChanged )
{GUCEF_TRACE;

    changes = CORE::CDataNode( "changes", GUCEF_DATATYPE_ARRAY );
    itemIds.clear();
    CChangeList list( changes );
    const CPackProject* const projects[] = { &before, &after };
    TDocumentMap settings[ 2 ];
    TDocumentMap mounts[ 2 ];
    TDocumentMap targets[ 2 ];
    TDocumentMap packs[ 2 ];
    TDocumentMap indexes[ 2 ];
    TDocumentMap saved[ 2 ];
    TDocumentMap items[ 2 ];
    TDocumentMap diagrams[ 2 ];
    for ( size_t p=0; p<2; ++p )
    {
        MakeSettingsDocument( *projects[ p ], settings[ p ] );
        MakeDocuments( projects[ p ]->GetMounts(), &CPackProjectMount::GetName, CORE::CString::Empty, mounts[ p ] );
        MakeDocuments( projects[ p ]->GetTargets(), &CPackProjectTarget::GetId, CORE::CString::Empty, targets[ p ] );
        MakeDocuments( projects[ p ]->GetPacks(), &CPackProjectPack::GetId, CORE::CString::Empty, packs[ p ] );
        MakeDocuments( projects[ p ]->GetIndexes(), &CPackProjectIndex::GetId, CORE::CString::Empty, indexes[ p ] );
        MakeDocuments( projects[ p ]->GetSaved(), &CPackProjectSavedLink::GetId, CORE::CString::Empty, saved[ p ] );
        MakeDocuments( projects[ p ]->GetItems(), &CPackProjectItem::GetId, CORE::CString::Empty, items[ p ] );
        MakeDiagramDocuments( *projects[ p ], diagrams[ p ] );
    }
    list.Compare( "settings", settings[ 0 ], settings[ 1 ], GUCEF_NULL );
    list.Compare( "mount", mounts[ 0 ], mounts[ 1 ], GUCEF_NULL );
    structureChanged = list.Compare( "target", targets[ 0 ], targets[ 1 ], GUCEF_NULL );
    structureChanged = list.Compare( "pack", packs[ 0 ], packs[ 1 ], GUCEF_NULL ) || structureChanged;
    structureChanged = list.Compare( "index", indexes[ 0 ], indexes[ 1 ], GUCEF_NULL ) || structureChanged;
    list.Compare( "saved", saved[ 0 ], saved[ 1 ], GUCEF_NULL );
    list.Compare( "item", items[ 0 ], items[ 1 ], &itemIds );
    list.Compare( "diagram", diagrams[ 0 ], diagrams[ 1 ], GUCEF_NULL );
    list.Finish();
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectEditor::HasNewFaults( const CPackProject& before, const CPackProject& after, TPackProjectProblemVector& faults )
{GUCEF_TRACE;

    TPackProjectProblemVector present;
    TPackProjectProblemVector found;
    before.Validate( present );
    after.Validate( found );
    CORE::CString::StringSet known;
    for ( size_t p=0; p<present.size(); ++p )
        known.insert( present[ p ].GetCode() + "\n" + present[ p ].GetItemId() + "\n" + present[ p ].GetText() );
    const size_t count = faults.size();
    for ( size_t p=0; p<found.size(); ++p )
    {
        const CORE::CString& code = found[ p ].GetCode();
        if ( PACKPROBLEMSEVERITY_ERROR == found[ p ].GetSeverity() && ( CPackProjectProblem::CodeDuplicateId == code || CPackProjectProblem::CodeUnknownId == code || CPackProjectProblem::CodePath == code ) &&
             known.end() == known.find( code + "\n" + found[ p ].GetItemId() + "\n" + found[ p ].GetText() ) )
            faults.push_back( found[ p ] );
    }
    return faults.size() != count;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
