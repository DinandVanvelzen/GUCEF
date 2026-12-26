/*
 *  AssetConverterLib: a build plan as documents for people and tools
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#include "AssetConverterLib_CPackBuildPlan.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDRECORD_H
#include "AssetConverterLib_CPackBuildRecord.h"
#define ASSETCONVERTERLIB_CPACKBUILDRECORD_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDRECORD_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CPackBuildPlanView.h"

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

typedef GUCEF::map< CORE::CString, CORE::CDataNode > TEntryMap;
typedef GUCEF::map< CORE::CString, CORE::CString > TTextMap;

/*-------------------------------------------------------------------------*/

CORE::CString
ReadSetting( const CPackBuildStep& step, const char* name )
{GUCEF_TRACE;

    return CPackProject::ReadText( step.GetSettings(), name );
}

/*-------------------------------------------------------------------------*/

/** What a person calls the step, and what tells it from another one of its kind */
void
DescribeStep( const CPackBuildStep& step, CORE::CString& title, CORE::CString& detail )
{GUCEF_TRACE;

    const CORE::CString format = ReadSetting( step, "format" );
    if ( CPackBuildStep::OperationSource == step.GetOperation() )
    {
        title = "Original";
        detail = CVfsPaths::NameOf( !step.GetInputFiles().empty() ? step.GetInputFiles().front() : ReadSetting( step, "path" ) );
    }
    else
    if ( CPackBuildStep::OperationFetch == step.GetOperation() )
    {
        title = "Fetch";
        detail = CVfsPaths::NameOf( ReadSetting( step, "path" ) );
    }
    else
    if ( CPackBuildStep::OperationConvert == step.GetOperation() )
    {
        title = "Convert";
        detail = ReadSetting( step, "to" );
    }
    else
    if ( CPackBuildStep::OperationCook == step.GetOperation() )
    {
        title = "Cook";
        detail = ReadSetting( step, "engine" );
    }
    else
    if ( CPackBuildStep::OperationRewrite == step.GetOperation() )
        title = "Rewrite references";
    else
    if ( CPackBuildStep::OperationCopy == step.GetOperation() )
        title = "Copy";
    else
    {
        title = CPackBuildStep::OperationTexture == step.GetOperation() ? "Texture" : CPackBuildStep::OperationImage == step.GetOperation() ? "Image" :
                CPackBuildStep::OperationAudio == step.GetOperation() ? "Audio" : CPackBuildStep::OperationVideo == step.GetOperation() ? "Video" : step.GetOperation().C_String();
        detail = format;
    }
}

/*-------------------------------------------------------------------------*/

/** The step of the stored workflow for an operation in one of the variants */
CORE::CString
FindWorkflowStep( const CPackProjectWorkflow& workflow, const CPackBuildStep& step )
{GUCEF_TRACE;

    for ( size_t s=0; s<workflow.GetTrunk().size(); ++s )
        if ( workflow.GetTrunk()[ s ].GetOperation() == step.GetOperation() )
            return workflow.GetTrunk()[ s ].GetId();
    for ( size_t b=0; b<workflow.GetBranches().size(); ++b )
    {
        bool applies = false;
        for ( size_t w=0; w<workflow.GetBranches()[ b ].GetVariants().size(); ++w )
        {
            for ( size_t v=0; v<step.GetVariants().size(); ++v )
            {
                CORE::CString target;
                CORE::CString variant;
                CPackProjectVariantSelector::SplitVariantName( step.GetVariants()[ v ], target, variant );
                applies = applies || CPackProjectVariantSelector( workflow.GetBranches()[ b ].GetVariants()[ w ] ).Matches( target, variant );
            }
        }
        for ( size_t s=0; applies && s<workflow.GetBranches()[ b ].GetSteps().size(); ++s )
            if ( workflow.GetBranches()[ b ].GetSteps()[ s ].GetOperation() == step.GetOperation() )
                return workflow.GetBranches()[ b ].GetSteps()[ s ].GetId();
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
AddConnection( CORE::CDataNode& connections, CORE::CString::StringSet& known, const CORE::CString& from, const CORE::CString& to )
{GUCEF_TRACE;

    if ( !known.insert( from + "\n" + to ).second )
        return;
    CORE::CDataNode* connection = connections.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    connection->SetAttribute( "from", from );
    connection->SetAttribute( "to", to );
}

/*-------------------------------------------------------------------------*/

void
AddVariant( CORE::CString::StringVector& variants, const CORE::CString& variant )
{GUCEF_TRACE;

    if ( variants.end() == std::find( variants.begin(), variants.end(), variant ) )
        variants.push_back( variant );
}

/*-------------------------------------------------------------------------*/

/** A place of an item in the packs, for the variants that share it */
class CFlowPlace
{
    public:

    const CORE::CString& GetId( void ) const { return m_id; }
    void SetId( const CORE::CString& value ) { m_id = value; }

    const CORE::CString& GetStepId( void ) const { return m_stepId; }
    void SetStepId( const CORE::CString& value ) { m_stepId = value; }

    const CORE::CString& GetPackId( void ) const { return m_packId; }
    void SetPackId( const CORE::CString& value ) { m_packId = value; }

    const CORE::CString& GetPath( void ) const { return m_path; }
    void SetPath( const CORE::CString& value ) { m_path = value; }

    const CORE::CString& GetFormat( void ) const { return m_format; }
    void SetFormat( const CORE::CString& value ) { m_format = value; }

    const CORE::CString& GetState( void ) const { return m_state; }
    void SetState( const CORE::CString& value ) { m_state = value; }

    const CORE::CString::StringVector& GetVariants( void ) const { return m_variants; }
    CORE::CString::StringVector& GetVariants( void ) { return m_variants; }

    UInt32 GetCompanions( void ) const { return m_companions; }
    void SetCompanions( UInt32 value ) { m_companions = value; }

    UInt64 GetSize( void ) const { return m_size; }
    void SetSize( UInt64 value ) { m_size = value; }

    CFlowPlace( void )
        : m_id()
        , m_stepId()
        , m_packId()
        , m_path()
        , m_format()
        , m_state()
        , m_variants()
        , m_companions( 0 )
        , m_size( 0 )
    {GUCEF_TRACE;

    }

    private:

    CORE::CString m_id;
    CORE::CString m_stepId;
    CORE::CString m_packId;
    CORE::CString m_path;
    CORE::CString m_format;
    CORE::CString m_state;
    CORE::CString::StringVector m_variants;
    UInt32 m_companions;
    UInt64 m_size;
};
typedef GUCEF::vector< CFlowPlace > TFlowPlaceVector;

/*-------------------------------------------------------------------------*/

/** Whether the build of the record made the file with this step and key */
CORE::CString
GetMark( const CORE::CDataNode* recordItem, const CPackBuildStep* step )
{GUCEF_TRACE;

    if ( GUCEF_NULL == step || step->GetKey().IsNULLOrEmpty() )
        return "unknown";
    const CORE::CDataNode* steps = GUCEF_NULL != recordItem ? recordItem->FindChild( "steps" ) : GUCEF_NULL;
    if ( GUCEF_NULL == steps )
        return "changed";
    for ( CORE::CDataNode::const_iterator s = steps->ConstBegin(); s != steps->ConstEnd(); ++s )
        if ( CPackProject::ReadText( *(*s), "key" ) == step->GetKey() )
            return "same";
    return "changed";
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CPackBuildPlanView::GetStateText( const CORE::CString& state )
{GUCEF_TRACE;

    EPackBuildStepState value = PACKBUILDSTEPSTATE_EXISTS;
    if ( !PackBuildStepStateFromString( state, value ) )
        return state;
    if ( PACKBUILDSTEPSTATE_WILL_RUN == value )
        return "will run";
    if ( PACKBUILDSTEPSTATE_MISSING_SOURCE == value )
        return "missing source";
    return state;
}

/*-------------------------------------------------------------------------*/

bool
CPackBuildPlanView::DescribeFlow( const CPackProject& project, const CPackBuildPlan& plan, const CORE::CString& itemId, CORE::CDataNode& document )
{GUCEF_TRACE;

    const CPackProjectItem* item = project.FindItem( itemId );
    if ( GUCEF_NULL == item )
        return false;
    document.SetNodeType( GUCEF_DATATYPE_OBJECT );
    document.SetAttribute( "item", itemId );
    CORE::CDataNode* nodes = document.AddChild( "nodes", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* connections = document.AddChild( "connections", GUCEF_DATATYPE_ARRAY );

    // the places, the same place of several variants once
    TFlowPlaceVector places;
    CORE::CString::StringVector queue;
    for ( size_t o=0; o<plan.GetOutputs().size(); ++o )
    {
        const CPackBuildPlanOutput& output = plan.GetOutputs()[ o ];
        for ( size_t e=0; e<output.GetEntries().size(); ++e )
        {
            const CPackBuildPlanEntry& entry = output.GetEntries()[ e ];
            if ( entry.GetItemId() != itemId )
                continue;
            const bool isMain = entry.GetFile().IsNULLOrEmpty() && ( entry.GetOwnerItemId().IsNULLOrEmpty() || entry.GetOwnerItemId() == entry.GetItemId() );
            size_t p = 0;
            while ( p < places.size() && !( places[ p ].GetStepId() == entry.GetStepId() && places[ p ].GetPackId() == output.GetPackId() && ( !isMain || places[ p ].GetPath() == entry.GetPackPath() ) ) )
                ++p;
            if ( !isMain )
            {
                if ( p < places.size() && places[ p ].GetVariants().front() == output.GetVariant() )
                    places[ p ].SetCompanions( places[ p ].GetCompanions() + 1 );
                continue;
            }
            if ( p == places.size() )
            {
                CFlowPlace place;
                place.SetId( "place/" + CORE::UInt32ToString( (UInt32) p + 1 ) );
                place.SetStepId( entry.GetStepId() );
                place.SetPackId( output.GetPackId() );
                place.SetPath( entry.GetPackPath() );
                place.SetFormat( entry.GetFormat() );
                place.SetState( PackItemStatusToString( entry.GetStatus() ) );
                place.SetSize( entry.GetSize() );
                places.push_back( place );
                queue.push_back( entry.GetStepId() );
            }
            AddVariant( places[ p ].GetVariants(), output.GetVariant() );
        }
    }

    // a place without a file yet
    const bool isEmpty = places.empty();
    for ( size_t o=0; isEmpty && o<plan.GetOutputs().size(); ++o )
    {
        CORE::CString target;
        CORE::CString variant;
        CPackProjectVariantSelector::SplitVariantName( plan.GetOutputs()[ o ].GetVariant(), target, variant );
        const CPackProjectPlacement* placement = item->FindPlacement( plan.GetOutputs()[ o ].GetPackId(), target, variant );
        if ( GUCEF_NULL == placement )
            continue;
        size_t p = 0;
        while ( p < places.size() && !( places[ p ].GetPackId() == placement->GetPackId() && places[ p ].GetPath() == placement->GetPath() ) )
            ++p;
        if ( p == places.size() )
        {
            CFlowPlace place;
            place.SetId( "place/" + CORE::UInt32ToString( (UInt32) p + 1 ) );
            place.SetPackId( placement->GetPackId() );
            place.SetPath( placement->GetPath() );
            place.SetFormat( placement->GetFormat() );
            place.SetState( CPackProject::ReadText( plan.GetItemStates(), itemId ) );
            places.push_back( place );
        }
        AddVariant( places[ p ].GetVariants(), plan.GetOutputs()[ o ].GetVariant() );
    }

    // the steps that lead to them, those that are first of all in front
    CORE::CString::StringSet needed;
    for ( size_t q=0; q<queue.size(); ++q )
    {
        const CPackBuildStep* step = plan.FindStep( queue[ q ] );
        if ( GUCEF_NULL != step && needed.insert( step->GetId() ).second )
            queue.insert( queue.end(), step->GetInputSteps().begin(), step->GetInputSteps().end() );
    }
    CORE::CString::StringSet connected;
    if ( needed.empty() )
    {
        CORE::CDataNode* node = nodes->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "id", CORE::CString( "source" ) );
        node->SetAttribute( "kind", CORE::CString( "source" ) );
        node->SetAttribute( "title", CORE::CString( "Original" ) );
        node->SetAttribute( "detail", item->GetLink().IsLinked() ? CVfsPaths::NameOf( item->GetLink().GetAssetPath() ) : CORE::CString( "no source is chosen" ) );
        node->SetAttribute( "state", CORE::CString( PackBuildStepStateToString( PACKBUILDSTEPSTATE_MISSING_SOURCE ) ) );
        for ( size_t p=0; p<places.size(); ++p )
            AddConnection( *connections, connected, "source", places[ p ].GetId() );
    }
    for ( size_t s=0; s<plan.GetSteps().size(); ++s )
    {
        const CPackBuildStep& step = plan.GetSteps()[ s ];
        if ( needed.end() == needed.find( step.GetId() ) )
            continue;
        CORE::CString title;
        CORE::CString detail;
        DescribeStep( step, title, detail );
        CORE::CDataNode* node = nodes->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "id", step.GetId() );
        node->SetAttribute( "kind", CORE::CString( CPackBuildStep::OperationSource == step.GetOperation() ? "source" : "step" ) );
        node->SetAttribute( "op", step.GetOperation() );
        node->SetAttribute( "title", title );
        CPackProject::WriteText( *node, "detail", detail );
        node->SetAttribute( "state", CORE::CString( PackBuildStepStateToString( step.GetState() ) ) );
        CPackProject::WriteText( *node, "reason", step.GetReason() );
        CPackProject::WriteTextList( *node, "variants", step.GetVariants() );
        CPackProject::WriteObject( *node, "settings", step.GetSettings() );
        CPackProject::WriteText( *node, "itemOfStep", step.GetItemId() != itemId ? step.GetItemId() : CORE::CString::Empty );
        CPackProject::WriteText( *node, "workflowStep", step.GetItemId() == itemId ? FindWorkflowStep( item->GetWorkflow(), step ) : CORE::CString::Empty );
        CPackProject::WriteText( *node, "resultFolder", step.GetResultVfsFolder() );
        CPackProject::WriteTextList( *node, "resultFiles", step.GetResultFiles() );
        if ( step.IsPinned() )
            node->SetAttribute( "pinned", true );
        if ( step.GetEstimatedSize() > 0 )
            node->SetAttribute( "size", step.GetEstimatedSize() );
        if ( step.GetDurationInMs() > 0 )
            node->SetAttribute( "durationInMs", step.GetDurationInMs() );
        for ( size_t i=0; i<step.GetInputSteps().size(); ++i )
            AddConnection( *connections, connected, step.GetInputSteps()[ i ], step.GetId() );
    }
    for ( size_t p=0; p<places.size(); ++p )
    {
        const CFlowPlace& place = places[ p ];
        CORE::CDataNode* node = nodes->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "id", place.GetId() );
        node->SetAttribute( "kind", CORE::CString( "place" ) );
        node->SetAttribute( "title", "In pack " + place.GetPackId() );
        node->SetAttribute( "detail", place.GetPath() );
        node->SetAttribute( "pack", place.GetPackId() );
        node->SetAttribute( "path", place.GetPath() );
        CPackProject::WriteText( *node, "format", place.GetFormat() );
        node->SetAttribute( "state", place.GetState() );
        CPackProject::WriteTextList( *node, "variants", place.GetVariants() );
        node->SetAttribute( "companions", place.GetCompanions() );
        if ( place.GetSize() > 0 )
            node->SetAttribute( "size", place.GetSize() );
        if ( !place.GetStepId().IsNULLOrEmpty() )
            AddConnection( *connections, connected, place.GetStepId(), place.GetId() );
    }
    const CORE::CDataNode* diagram = project.GetDiagrams().FindChild( itemId );
    if ( GUCEF_NULL != diagram )
        CPackProject::WriteObject( document, "diagram", *diagram );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPackBuildPlanView::DescribeTree( const CPackProject& project, const CPackBuildPlan& plan, const CPackBuildPlanOutput& output, const CPackBuildRecord* record, CORE::CDataNode& entries, CORE::CDataNode& marks )
{GUCEF_TRACE;

    entries = CORE::CDataNode( "entries", GUCEF_DATATYPE_ARRAY );
    marks = CORE::CDataNode( "marks", GUCEF_DATATYPE_OBJECT );
    GUCEF::map< CORE::CString, const CPackBuildStep* > steps;
    for ( size_t s=0; s<plan.GetSteps().size(); ++s )
        steps[ plan.GetSteps()[ s ].GetId() ] = &plan.GetSteps()[ s ];

    // what the finished output has
    GUCEF::map< CORE::CString, const CORE::CDataNode* > recordItems;
    GUCEF::map< CORE::CString, const CORE::CDataNode* > recordFiles;
    TTextMap recordOwners;
    for ( CORE::CDataNode::const_iterator i = GUCEF_NULL != record ? record->GetItems().ConstBegin() : entries.ConstEnd(); GUCEF_NULL != record && i != record->GetItems().ConstEnd(); ++i )
    {
        const CORE::CString id = CPackProject::ReadText( *(*i), "id" );
        recordItems[ id ] = *i;
        const CORE::CDataNode* files = (*i)->FindChild( "files" );
        if ( GUCEF_NULL == files )
            continue;
        for ( CORE::CDataNode::const_iterator f = files->ConstBegin(); f != files->ConstEnd(); ++f )
        {
            const CORE::CString path = CPackProject::ReadText( *(*f), "path" );
            recordFiles[ path ] = *f;
            recordOwners[ path ] = id;
        }
    }

    TEntryMap byPath;
    CORE::CString::StringSet placed;
    for ( size_t e=0; e<output.GetEntries().size(); ++e )
    {
        const CPackBuildPlanEntry& entry = output.GetEntries()[ e ];
        CORE::CDataNode node( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        entry.Serialize( node );
        placed.insert( entry.GetItemId() );
        const TEntryMap::iterator same = byPath.find( entry.GetPackPath() );
        if ( same != byPath.end() && CPackProject::ReadText( (*same).second, "step" ) != entry.GetStepId() )
            (*same).second.SetAttribute( "conflict", entry.GetItemId() );
        if ( same != byPath.end() )
            continue;
        if ( GUCEF_NULL != record )
        {
            const GUCEF::map< CORE::CString, const CPackBuildStep* >::const_iterator step = steps.find( entry.GetStepId() );
            const GUCEF::map< CORE::CString, const CORE::CDataNode* >::const_iterator recordItem = recordItems.find( entry.GetItemId() );
            const CORE::CString mark = recordFiles.end() == recordFiles.find( entry.GetPackPath() ) ? CORE::CString( "added" ) :
                                       GetMark( recordItem != recordItems.end() ? (*recordItem).second : GUCEF_NULL, step != steps.end() ? (*step).second : GUCEF_NULL );
            node.SetAttribute( "mark", mark );
        }
        byPath[ entry.GetPackPath() ] = node;
    }

    CORE::CString target;
    CORE::CString variant;
    CPackProjectVariantSelector::SplitVariantName( output.GetVariant(), target, variant );
    for ( size_t i=0; i<project.GetItems().size(); ++i )
    {
        const CPackProjectItem& item = project.GetItems()[ i ];
        const CPackProjectPlacement* placement = placed.end() == placed.find( item.GetId() ) ? item.FindPlacement( output.GetPackId(), target, variant ) : GUCEF_NULL;
        if ( GUCEF_NULL == placement )
            continue;
        const TEntryMap::iterator taken = byPath.find( placement->GetPath() );
        if ( taken != byPath.end() )
        {
            // an item without a source wants the path of another one
            (*taken).second.SetAttribute( "conflict", item.GetId() );
            continue;
        }
        CORE::CDataNode node( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        node.SetAttribute( "path", placement->GetPath() );
        node.SetAttribute( "item", item.GetId() );
        CPackProject::WriteText( node, "format", placement->GetFormat() );
        const CORE::CString status = CPackProject::ReadText( plan.GetItemStates(), item.GetId() );
        node.SetAttribute( "status", status.IsNULLOrEmpty() ? CORE::CString( PackItemStatusToString( PACKITEMSTATUS_OPEN ) ) : status );
        node.SetAttribute( "gap", true );
        node.SetAttribute( "required", item.IsRequired() );
        if ( GUCEF_NULL != record )
            node.SetAttribute( "mark", CORE::CString( recordFiles.end() == recordFiles.find( placement->GetPath() ) ? "same" : "missing" ) );
        byPath[ placement->GetPath() ] = node;
    }
    for ( GUCEF::map< CORE::CString, const CORE::CDataNode* >::const_iterator f = recordFiles.begin(); f != recordFiles.end(); ++f )
    {
        if ( byPath.end() != byPath.find( (*f).first ) )
            continue;
        // what comes with a model is not known before it is cooked
        const bool isKnown = output.AreDependenciesKnown() || placed.end() == placed.find( recordOwners[ (*f).first ] );
        CORE::CDataNode node( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        node.SetAttribute( "path", (*f).first );
        CPackProject::WriteText( node, "item", recordOwners[ (*f).first ] );
        node.SetAttribute( "size", CPackProject::ReadNumber( *(*f).second, "size", 0 ) );
        node.SetAttribute( "mark", CORE::CString( isKnown ? "missing" : "unknown" ) );
        byPath[ (*f).first ] = node;
    }

    GUCEF::map< CORE::CString, UInt32 > counts;
    for ( TEntryMap::const_iterator e = byPath.begin(); e != byPath.end(); ++e )
    {
        entries.AddChild( (*e).second );
        const CORE::CString mark = CPackProject::ReadText( (*e).second, "mark" );
        if ( !mark.IsNULLOrEmpty() )
            ++counts[ mark ];
    }
    for ( GUCEF::map< CORE::CString, UInt32 >::const_iterator c = counts.begin(); c != counts.end(); ++c )
        marks.SetAttribute( (*c).first, (*c).second );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
