/*
 *  AssetWorkbenchLib: the items of a pack project as a table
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

#include <algorithm>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CTABLEEDITRESULT_H
#include "gucefGUI_CTableEditResult.h"
#define GUCEF_GUI_CTABLEEDITRESULT_H
#endif /* GUCEF_GUI_CTABLEEDITRESULT_H ? */

#ifndef GUCEF_GUI_CTABLECELLFORMATTER_H
#include "gucefGUI_CTableCellFormatter.h"
#define GUCEF_GUI_CTABLECELLFORMATTER_H
#endif /* GUCEF_GUI_CTABLECELLFORMATTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#include "AssetConverterLib_CAssetKindRegistry.h"
#define ASSETCONVERTERLIB_CASSETKINDREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETKINDREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#include "AssetConverterLib_CPackBuildPlan.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLANENTRY_H
#include "AssetConverterLib_CPackBuildPlanEntry.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLANENTRY_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLANENTRY_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#include "AssetConverterLib_CPackProjectOperationResult.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H
#include "AssetConverterLib_CPackProjectOperations.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#include "AssetConverterLib_CPackProjectPathRules.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H
#include "AssetConverterLib_CPackProjectVariantSelector.h"
#define ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTVARIANTSELECTOR_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETPACKSUMMARY_H
#include "AssetWorkbenchLib_CAssetPackSummary.h"
#define ASSETWORKBENCHLIB_CASSETPACKSUMMARY_H
#endif /* ASSETWORKBENCHLIB_CASSETPACKSUMMARY_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#include "AssetWorkbenchLib_CPackProjectSession.h"
#define ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#endif /* ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H ? */

#include "AssetWorkbenchLib_CPackItemTableModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

using namespace ASSETCONVERTER;

/*-------------------------------------------------------------------------*/

namespace {

/** Sorts the rows of items by the text of a column */
class CRowOrder
{
    public:

    void SetTexts( const GUCEF::vector< CORE::CString >* value ) { m_texts = value; }

    void SetIsAscending( bool value ) { m_isAscending = value; }

    bool operator()( UInt32 a, UInt32 b ) const
    {GUCEF_TRACE;

        return m_isAscending ? (*m_texts)[ a ] < (*m_texts)[ b ] : (*m_texts)[ b ] < (*m_texts)[ a ];
    }

    private:

    const GUCEF::vector< CORE::CString >* m_texts;
    bool m_isAscending;
};

/*-------------------------------------------------------------------------*/

CORE::CString
GetSizeKey( UInt64 size )
{GUCEF_TRACE;

    CORE::CString key = CORE::UInt64ToString( size );
    while ( key.Length() < 20 )
        key = "0" + key;
    return key;
}

/*-------------------------------------------------------------------------*/

void
WriteNull( CORE::CDataNode& node, const CORE::CString& name )
{GUCEF_TRACE;

    node.AddChild( name, GUCEF_DATATYPE_NULL );
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

CPackItemTableModel::CDependency::CDependency( void )
    : m_path()
    , m_format()
    , m_size( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackItemTableModel::CPlanInfo::CPlanInfo( void )
    : m_format()
    , m_size( 0 )
    , m_dependencies()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackItemTableModel::CRow::CRow( void )
    : m_item( 0 )
    , m_dependency( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackItemTableModel::CPackItemTableModel( CPackProjectSession& session )
    : GUI::CITableViewModel()
    , m_session( &session )
    , m_columns()
    , m_cellColumn()
    , m_rows()
    , m_planInfo()
    , m_expanded()
    , m_packId()
    , m_variant()
    , m_text()
    , m_status()
    , m_itemCount( 0 )
    , m_sortColumn( -1 )
    , m_sortAscending( true )
    , m_editDepth( 0 )
    , m_edited()
{GUCEF_TRACE;

    static const struct { const char* name; const char* title; Int32 width; Int32 maxWidth; bool isRequired; bool isHidden; } columns[ COLUMN_COUNT ] = {
        { "type", "Type", 70, 110, true, false },
        { "format", "Format", 70, 130, true, false },
        { "path", "Path in the pack", 170, 0, true, false },
        { "source", "Source", 150, 0, true, false },
        { "status", "Status", 74, 110, false, false },
        { "usage", "Usage", 64, 100, false, true },
        { "size", "Size", 64, 90, false, false },
        { "licence", "Licence", 90, 200, false, true },
        { "notes", "Notes", 110, 0, false, false },
        { "pack", "Pack", 70, 130, false, true },
        { "id", "Item", 90, 220, false, true } };
    for ( UInt32 c=0; c<COLUMN_COUNT; ++c )
    {
        GUI::CTableViewColumn column( columns[ c ].title, CORE::DATATABLE_TYPE_UTF8, columns[ c ].width, true );
        column.name = columns[ c ].name;
        column.required = columns[ c ].isRequired;
        column.hiddenByDefault = columns[ c ].isHidden;
        column.fit = GUI::CGridColumnFit( GUI::CGridColumnFit::MODE_FILL, columns[ c ].width, columns[ c ].maxWidth, COLUMN_PATH == c || COLUMN_SOURCE == c ? 2 : 1 );
        m_columns.push_back( column );
    }
    m_columns[ COLUMN_SIZE ].alignment = "Right";
    m_columns[ COLUMN_TYPE ].readOnly = false;
    m_columns[ COLUMN_FORMAT ].readOnly = false;
    m_columns[ COLUMN_PATH ].readOnly = false;
    m_columns[ COLUMN_USAGE ].readOnly = false;
    m_columns[ COLUMN_NOTES ].readOnly = false;
    TEventCallback projectCallback( this, &CPackItemTableModel::OnProjectChanged );
    SubscribeTo( m_session, CPackProjectSession::ProjectChangedEvent, projectCallback );
    TEventCallback planCallback( this, &CPackItemTableModel::OnPlanChanged );
    SubscribeTo( m_session, CPackProjectSession::PlanChangedEvent, planCallback );
    ReadPlan();
    MakeRows();
}
/*-------------------------------------------------------------------------*/

CPackItemTableModel::~CPackItemTableModel()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
}
/*-------------------------------------------------------------------------*/

void
CPackItemTableModel::OnProjectChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    ReadPlan();
    MakeRows();
    NotifyObservers( ModelResetEvent );
}
/*-------------------------------------------------------------------------*/

void
CPackItemTableModel::OnPlanChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    ReadPlan();
    MakeRows();
    NotifyObservers( ModelResetEvent );
}
/*-------------------------------------------------------------------------*/

void
CPackItemTableModel::ReadPlan( void )
{GUCEF_TRACE;

    m_planInfo.clear();
    const CPackBuildPlan& plan = m_session->GetPlan();
    CORE::CString::StringSet seen;
    for ( size_t o=0; o<plan.GetOutputs().size(); ++o )
    {
        const CPackBuildPlanOutput& output = plan.GetOutputs()[ o ];
        if ( ( !m_packId.IsNULLOrEmpty() && output.GetPackId() != m_packId ) || ( !m_variant.IsNULLOrEmpty() && output.GetVariant() != m_variant ) )
            continue;
        for ( size_t e=0; e<output.GetEntries().size(); ++e )
        {
            const CPackBuildPlanEntry& entry = output.GetEntries()[ e ];
            const bool isMain = entry.GetFile().IsNULLOrEmpty() && ( entry.GetOwnerItemId().IsNULLOrEmpty() || entry.GetOwnerItemId() == entry.GetItemId() );
            CPlanInfo& info = m_planInfo[ entry.GetOwnerItemId().IsNULLOrEmpty() ? entry.GetItemId() : entry.GetOwnerItemId() ];
            // a file that several variants have is told once
            if ( !seen.insert( output.GetPackId() + "\n" + entry.GetPackPath() ).second )
                continue;
            info.SetSize( info.GetSize() + entry.GetSize() );
            if ( isMain )
            {
                info.SetFormat( entry.GetFormat() );
                continue;
            }
            CDependency dependency;
            dependency.SetPath( entry.GetPackPath() );
            dependency.SetFormat( entry.GetFormat() );
            dependency.SetSize( entry.GetSize() );
            info.GetDependencies().push_back( dependency );
        }
    }
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::Matches( const CPackProjectItem& item ) const
{GUCEF_TRACE;

    if ( !m_packId.IsNULLOrEmpty() || !m_variant.IsNULLOrEmpty() )
    {
        CORE::CString target;
        CORE::CString variant;
        if ( !m_variant.IsNULLOrEmpty() )
            CPackProjectVariantSelector::SplitVariantName( m_variant, target, variant );
        bool isThere = false;
        for ( size_t p=0; !isThere && p<item.GetPlacements().size(); ++p )
        {
            const CPackProjectPlacement& placement = item.GetPlacements()[ p ];
            if ( !placement.IsExcluded() && ( m_packId.IsNULLOrEmpty() || placement.GetPackId() == m_packId ) )
                isThere = m_variant.IsNULLOrEmpty() || GUCEF_NULL != item.FindPlacement( placement.GetPackId(), target, variant );
        }
        if ( !isThere )
            return false;
    }
    if ( !m_status.IsNULLOrEmpty() && m_status != PackItemStatusToString( m_session->GetItemStatus( item.GetId() ) ) )
        return false;
    if ( m_text.IsNULLOrEmpty() )
        return true;
    // every word has to be somewhere
    CORE::CString all = item.GetId() + "\n" + item.GetType() + "\n" + item.GetUsage() + "\n" + item.GetNotes() + "\n" + item.GetLink().GetPickedPath() + "\n" + item.GetLink().GetAssetPath() + "\n" + item.GetLink().GetSourcePack() + "\n" + item.GetLink().GetLicence();
    for ( size_t p=0; p<item.GetPlacements().size(); ++p )
        all += "\n" + item.GetPlacements()[ p ].GetPath() + "\n" + item.GetPlacements()[ p ].GetFormat();
    const CORE::CString::StringVector words = m_text.ParseElements( ' ', false );
    all = all.Lowercase();
    for ( size_t w=0; w<words.size(); ++w )
        if ( all.HasSubstr( words[ w ].Lowercase(), true ) < 0 )
            return false;
    return true;
}
/*-------------------------------------------------------------------------*/

void
CPackItemTableModel::MakeRows( void )
{GUCEF_TRACE;

    m_rows.clear();
    m_itemCount = 0;
    if ( !m_session->IsOpen() )
        return;
    const TPackProjectItemVector& items = m_session->GetProject().GetItems();
    GUCEF::vector< UInt32 > order;
    for ( UInt32 i=0; i<(UInt32) items.size(); ++i )
        if ( Matches( items[ i ] ) )
            order.push_back( i );
    m_itemCount = (UInt32) order.size();
    if ( m_sortColumn >= 0 )
    {
        GUCEF::vector< CORE::CString > texts( items.size() );
        for ( size_t o=0; o<order.size(); ++o )
        {
            const CPackProjectItem& item = items[ order[ o ] ];
            const TPlanInfoMap::const_iterator info = m_planInfo.find( item.GetId() );
            texts[ order[ o ] ] = COLUMN_SIZE == m_sortColumn ? GetSizeKey( info != m_planInfo.end() ? (*info).second.GetSize() : 0 ) : MakeText( item, (UInt32) m_sortColumn ).Lowercase();
        }
        CRowOrder rowOrder;
        rowOrder.SetTexts( &texts );
        rowOrder.SetIsAscending( m_sortAscending );
        std::stable_sort( order.begin(), order.end(), rowOrder );
    }
    m_rows.reserve( order.size() );
    for ( size_t o=0; o<order.size(); ++o )
    {
        CRow row;
        row.SetItem( order[ o ] );
        row.SetDependency( -1 );
        m_rows.push_back( row );
        const CORE::CString& id = items[ order[ o ] ].GetId();
        if ( m_expanded.end() == m_expanded.find( id ) )
            continue;
        const TPlanInfoMap::const_iterator info = m_planInfo.find( id );
        for ( size_t d=0; info != m_planInfo.end() && d<(*info).second.GetDependencies().size(); ++d )
        {
            row.SetDependency( (Int32) d );
            m_rows.push_back( row );
        }
    }
}
/*-------------------------------------------------------------------------*/

void
CPackItemTableModel::SetFilter( const CORE::CString& packId, const CORE::CString& variant, const CORE::CString& text, const CORE::CString& status )
{GUCEF_TRACE;

    if ( packId == m_packId && variant == m_variant && text == m_text && status == m_status )
        return;
    const bool isPlanAffected = packId != m_packId || variant != m_variant;
    m_packId = packId;
    m_variant = variant;
    m_text = text;
    m_status = status;
    if ( isPlanAffected )
        ReadPlan();
    MakeRows();
    NotifyObservers( ModelResetEvent );
}
/*-------------------------------------------------------------------------*/

const CPackProjectItem*
CPackItemTableModel::GetItem( UInt32 row ) const
{GUCEF_TRACE;

    const TPackProjectItemVector& items = m_session->GetProject().GetItems();
    return row < m_rows.size() && m_rows[ row ].GetItem() < items.size() ? &items[ m_rows[ row ].GetItem() ] : GUCEF_NULL;
}
/*-------------------------------------------------------------------------*/

CORE::CString
CPackItemTableModel::GetItemId( UInt32 row ) const
{GUCEF_TRACE;

    const CPackProjectItem* item = GetItem( row );
    return GUCEF_NULL != item ? item->GetId() : CORE::CString();
}
/*-------------------------------------------------------------------------*/

Int32
CPackItemTableModel::FindRow( const CORE::CString& itemId ) const
{GUCEF_TRACE;

    const TPackProjectItemVector& items = m_session->GetProject().GetItems();
    for ( size_t r=0; r<m_rows.size(); ++r )
        if ( m_rows[ r ].GetDependency() < 0 && m_rows[ r ].GetItem() < items.size() && items[ m_rows[ r ].GetItem() ].GetId() == itemId )
            return (Int32) r;
    return -1;
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::IsDependency( UInt32 row ) const
{GUCEF_TRACE;

    return row < m_rows.size() && m_rows[ row ].GetDependency() >= 0;
}
/*-------------------------------------------------------------------------*/

UInt32
CPackItemTableModel::GetItemCount( void ) const
{GUCEF_TRACE;

    return m_itemCount;
}
/*-------------------------------------------------------------------------*/

CORE::CString
CPackItemTableModel::GetRowTooltip( UInt32 row ) const
{GUCEF_TRACE;

    const CPackProjectItem* item = GetItem( row );
    if ( GUCEF_NULL == item )
        return CORE::CString::Empty;
    if ( IsDependency( row ) )
        return "Comes with \"" + item->GetId() + "\"";
    CORE::CString text = item->GetId();
    if ( item->GetLink().IsLinked() )
    {
        text += "\nPicked: " + item->GetLink().GetPickedPath() + "\nOriginal: " + item->GetLink().GetAssetPath();
        if ( !item->GetLink().GetSourcePack().IsNULLOrEmpty() )
            text += " (" + item->GetLink().GetSourcePack() + ")";
        if ( !item->GetLink().GetLicence().IsNULLOrEmpty() )
            text += "\nLicence: " + item->GetLink().GetLicence();
    }
    else
    if ( !item->GetLink().GetUnresolvedPath().IsNULLOrEmpty() )
        text += "\nNot found on this machine: " + item->GetLink().GetUnresolvedPath();
    if ( !item->GetNotes().IsNULLOrEmpty() )
        text += "\n" + item->GetNotes();
    return text;
}
/*-------------------------------------------------------------------------*/

CORE::CString
CPackItemTableModel::GetPlacementValue( const CPackProject& project, const CPackProjectItem& item, const CORE::CString& packId, const CORE::CString& variant, bool isPath )
{GUCEF_TRACE;

    CORE::CString first;
    CORE::CString::StringSet values;
    CORE::CString target;
    CORE::CString variantId;
    if ( !variant.IsNULLOrEmpty() )
        CPackProjectVariantSelector::SplitVariantName( variant, target, variantId );
    for ( size_t p=0; p<item.GetPlacements().size(); ++p )
    {
        const CPackProjectPlacement& any = item.GetPlacements()[ p ];
        if ( any.IsExcluded() || ( !packId.IsNULLOrEmpty() && any.GetPackId() != packId ) )
            continue;
        if ( !variant.IsNULLOrEmpty() )
        {
            const CPackProjectPlacement* placement = item.FindPlacement( any.GetPackId(), target, variantId );
            if ( GUCEF_NULL == placement )
                continue;
            return isPath ? placement->GetPath() : placement->GetFormat();
        }
        const CORE::CString& value = isPath ? any.GetPath() : any.GetFormat();
        if ( values.empty() )
            first = value;
        values.insert( value );
    }
    return values.size() > 1 ? CORE::UInt32ToString( (UInt32) values.size() ) + " different" : first;
}
/*-------------------------------------------------------------------------*/

void
CPackItemTableModel::SetPlacementValue( CPackProjectItem& item, const CORE::CString& packId, const CORE::CString& variant, bool isPath, const CORE::CString& value )
{GUCEF_TRACE;

    CORE::CString target;
    CORE::CString variantId;
    const bool hasVariant = !variant.IsNULLOrEmpty() && CPackProjectVariantSelector::SplitVariantName( variant, target, variantId );
    if ( hasVariant )
    {
        CORE::CString pack = packId;
        for ( size_t p=0; pack.IsNULLOrEmpty() && p<item.GetPlacements().size(); ++p )
            if ( !item.GetPlacements()[ p ].IsExcluded() && GUCEF_NULL != item.FindPlacement( item.GetPlacements()[ p ].GetPackId(), target, variantId ) )
                pack = item.GetPlacements()[ p ].GetPackId();
        const CPackProjectPlacement* present = item.FindPlacement( pack, target, variantId );
        if ( GUCEF_NULL == present || ( isPath ? present->GetPath() : present->GetFormat() ) == value )
            return;
        if ( present->GetVariants().GetText() != variant )
        {
            CPackProjectPlacement own( *present );
            own.GetVariants().SetText( variant );
            own.SetIsPrimary( false );
            ( isPath ? own.GetPath() : own.GetFormat() ) = value;
            item.GetPlacements().push_back( own );
            return;
        }
        for ( size_t p=0; p<item.GetPlacements().size(); ++p )
            if ( &item.GetPlacements()[ p ] == present )
                ( isPath ? item.GetPlacements()[ p ].GetPath() : item.GetPlacements()[ p ].GetFormat() ) = value;
        return;
    }
    for ( size_t p=0; p<item.GetPlacements().size(); ++p )
        if ( packId.IsNULLOrEmpty() || item.GetPlacements()[ p ].GetPackId() == packId )
            ( isPath ? item.GetPlacements()[ p ].GetPath() : item.GetPlacements()[ p ].GetFormat() ) = value;
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::AddItemChange( const CPackProjectItem& before, const CPackProjectItem& after, CORE::CDataNode& operations )
{GUCEF_TRACE;

    CORE::CDataNode members( "item", GUCEF_DATATYPE_OBJECT );
    bool isChanged = false;
    if ( before.GetType() != after.GetType() )
    {
        members.SetAttribute( "type", after.GetType() );
        isChanged = true;
    }
    if ( before.IsRequired() != after.IsRequired() )
    {
        members.SetAttribute( "required", after.IsRequired() );
        isChanged = true;
    }
    const CORE::CString* const textsBefore[] = { &before.GetUsage(), &before.GetNotes() };
    const CORE::CString* const textsAfter[] = { &after.GetUsage(), &after.GetNotes() };
    const char* const names[] = { "usage", "notes" };
    for ( UInt32 t=0; t<2; ++t )
    {
        if ( *textsBefore[ t ] == *textsAfter[ t ] )
            continue;
        if ( textsAfter[ t ]->IsNULLOrEmpty() )
            WriteNull( members, names[ t ] );
        else
            members.SetAttribute( names[ t ], *textsAfter[ t ] );
        isChanged = true;
    }
    bool isPlacedElsewhere = before.GetPlacements().size() != after.GetPlacements().size();
    for ( size_t p=0; !isPlacedElsewhere && p<before.GetPlacements().size(); ++p )
    {
        const CPackProjectPlacement& a = before.GetPlacements()[ p ];
        const CPackProjectPlacement& b = after.GetPlacements()[ p ];
        isPlacedElsewhere = a.GetPackId() != b.GetPackId() || a.GetPath() != b.GetPath() || a.GetFormat() != b.GetFormat() || a.GetVariants().GetText() != b.GetVariants().GetText() || a.IsExcluded() != b.IsExcluded() || a.IsPrimary() != b.IsPrimary();
    }
    if ( isPlacedElsewhere )
    {
        CPackProject::WriteArray( members, "placements", after.GetPlacements(), CORE::CDataNodeSerializableSettings() );
        isChanged = true;
    }
    if ( !isChanged )
        return false;
    CORE::CDataNode* change = operations.AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
    change->SetAttribute( "action", CORE::CString( "change" ) );
    change->SetAttribute( "id", before.GetId() );
    change->AddChild( members );
    return true;
}
/*-------------------------------------------------------------------------*/

void
CPackItemTableModel::GetFormats( const CORE::CString& itemType, GUCEF::vector< CORE::CString >& formats )
{GUCEF_TRACE;

    static const char* const pictures[] = { "auto", "copy", "dds", "dds:bc7", "dds:bc3", "dds:bc1", "ktx:astc_6x6", "ktx:etc2", "png", "webp", "jpg", "gupimg", "webm:vp9", GUCEF_NULL };
    static const char* const sounds[] = { "auto", "copy", "ogg", "opus", "flac", "wav", GUCEF_NULL };
    static const char* const clips[] = { "auto", "copy", "webm", "webm:vp9", "webm:av1", "webp", "gupimg", GUCEF_NULL };
    static const char* const engines[] = { "auto", "engine", "copy", GUCEF_NULL };
    static const char* const others[] = { "auto", "copy", GUCEF_NULL };
    const char* const* names = others;
    if ( "image" == itemType || "texture" == itemType )
        names = pictures;
    else
    if ( "audio" == itemType )
        names = sounds;
    else
    if ( "video" == itemType )
        names = clips;
    else
    if ( "model" == itemType || "material" == itemType || "scene" == itemType || "prefab" == itemType || "animation" == itemType || "skeleton" == itemType || "particle" == itemType )
        names = engines;
    formats.clear();
    for ( ; GUCEF_NULL != *names; ++names )
        formats.push_back( *names );
}
/*-------------------------------------------------------------------------*/

void
CPackItemTableModel::GetTypes( GUCEF::vector< CORE::CString >& types )
{GUCEF_TRACE;

    types.clear();
    for ( Int32 kind=0; kind<(Int32) ASSETKIND_COUNT; ++kind )
    {
        const CORE::CString id = CAssetKindRegistry::GetKindId( (EAssetKind) kind );
        if ( !id.IsNULLOrEmpty() && "other" != id && "folder" != id && "package" != id && "metadata" != id )
            types.push_back( id );
    }
    std::sort( types.begin(), types.end() );
}
/*-------------------------------------------------------------------------*/

void
CPackItemTableModel::GetUsages( const CORE::CString& itemType, GUCEF::vector< CORE::CString >& usages )
{GUCEF_TRACE;

    usages.clear();
    usages.push_back( CORE::CString() );
    if ( "audio" == itemType )
    {
        usages.push_back( "music" );
        usages.push_back( "effect" );
        usages.push_back( "speech" );
    }
    else
    if ( "image" == itemType || "texture" == itemType )
    {
        usages.push_back( "ui" );
        usages.push_back( "normalmap" );
    }
}
/*-------------------------------------------------------------------------*/

UInt32
CPackItemTableModel::GetRowCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_rows.size();
}
/*-------------------------------------------------------------------------*/

UInt32
CPackItemTableModel::GetColumnCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_columns.size();
}
/*-------------------------------------------------------------------------*/

const GUI::CTableViewColumn&
CPackItemTableModel::GetColumn( UInt32 column ) const
{GUCEF_TRACE;

    return m_columns[ column < m_columns.size() ? column : 0 ];
}
/*-------------------------------------------------------------------------*/

const GUI::CTableViewColumn&
CPackItemTableModel::GetCellColumn( UInt32 row, UInt32 column ) const
{GUCEF_TRACE;

    const CPackProjectItem* item = GetItem( row );
    if ( GUCEF_NULL == item || ( COLUMN_TYPE != column && COLUMN_FORMAT != column && COLUMN_USAGE != column ) )
        return GetColumn( column );
    m_cellColumn = m_columns[ column ];
    if ( COLUMN_TYPE == column )
        GetTypes( m_cellColumn.choices );
    else
    if ( COLUMN_FORMAT == column )
        GetFormats( item->GetType(), m_cellColumn.choices );
    else
        GetUsages( item->GetType(), m_cellColumn.choices );
    return m_cellColumn;
}
/*-------------------------------------------------------------------------*/

CORE::CString
CPackItemTableModel::MakeText( const CPackProjectItem& item, UInt32 column ) const
{GUCEF_TRACE;

    switch ( column )
    {
        case COLUMN_TYPE: return item.GetType();
        case COLUMN_FORMAT: return GetPlacementValue( m_session->GetProject(), item, m_packId, m_variant, false );
        case COLUMN_PATH: return GetPlacementValue( m_session->GetProject(), item, m_packId, m_variant, true );
        case COLUMN_SOURCE:
        {
            if ( !item.GetLink().IsLinked() )
                return "(find a source)";
            return item.GetLink().GetSourcePack().IsNULLOrEmpty() ? item.GetLink().GetAssetPath() : item.GetLink().GetSourcePack() + "/" + item.GetLink().GetAssetPath();
        }
        case COLUMN_STATUS: return PackItemStatusToString( m_session->GetItemStatus( item.GetId() ) );
        case COLUMN_USAGE: return item.GetUsage();
        case COLUMN_SIZE:
        {
            const TPlanInfoMap::const_iterator info = m_planInfo.find( item.GetId() );
            return info != m_planInfo.end() && (*info).second.GetSize() > 0 ? CAssetPackSummary::FormatSize( (*info).second.GetSize() ) : CORE::CString();
        }
        case COLUMN_LICENCE: return item.GetLink().GetLicence();
        case COLUMN_NOTES: return item.GetNotes();
        case COLUMN_PACK: return item.GetPlacements().empty() ? CORE::CString() : item.GetPlacements()[ 0 ].GetPackId();
        case COLUMN_ID: return item.GetId();
        default: return CORE::CString();
    }
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::GetCellValue( UInt32 row, UInt32 column, CORE::CVariant& value ) const
{GUCEF_TRACE;

    const CPackProjectItem* item = GetItem( row );
    if ( GUCEF_NULL == item || column >= m_columns.size() )
        return false;
    if ( !IsDependency( row ) )
    {
        value = CORE::CVariant( MakeText( *item, column ) );
        return true;
    }
    const TPlanInfoMap::const_iterator info = m_planInfo.find( item->GetId() );
    if ( info == m_planInfo.end() || (size_t) m_rows[ row ].GetDependency() >= (*info).second.GetDependencies().size() )
        return false;
    const CDependency& dependency = (*info).second.GetDependencies()[ (size_t) m_rows[ row ].GetDependency() ];
    CORE::CString text;
    if ( COLUMN_FORMAT == column )
        text = dependency.GetFormat();
    else
    if ( COLUMN_PATH == column )
        text = dependency.GetPath();
    else
    if ( COLUMN_SOURCE == column )
        text = "comes with it";
    else
    if ( COLUMN_SIZE == column && dependency.GetSize() > 0 )
        text = CAssetPackSummary::FormatSize( dependency.GetSize() );
    value = CORE::CVariant( text );
    return true;
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::GetCellContent( UInt32 row, UInt32 column, GUI::SCellContent& content ) const
{GUCEF_TRACE;

    CORE::CVariant value;
    if ( !GetCellValue( row, column, value ) )
        return false;
    content = GUI::SCellContent();
    content.text = value.AsString();
    const CPackProjectItem* item = GetItem( row );
    if ( IsDependency( row ) )
    {
        content.status = GUI::SCellContent::STATUS_MUTED;
        return true;
    }
    if ( COLUMN_SOURCE == column )
    {
        if ( !item->GetLink().IsLinked() )
            content.status = GUI::SCellContent::STATUS_LINK;
        else
        if ( PACKASSETSTAGE_ORIGINAL != item->GetLink().GetPickedStage() )
            content.marker = PackAssetStageToString( item->GetLink().GetPickedStage() );
    }
    else
    if ( COLUMN_PATH == column )
    {
        const TPlanInfoMap::const_iterator info = m_planInfo.find( item->GetId() );
        if ( info != m_planInfo.end() && !(*info).second.GetDependencies().empty() )
        {
            content.marker = "+ " + CORE::UInt32ToString( (UInt32) (*info).second.GetDependencies().size() );
            content.status = GUI::SCellContent::STATUS_NORMAL;
        }
    }
    else
    if ( COLUMN_FORMAT == column && CPackProjectPlacement::FormatAuto == content.text )
    {
        const TPlanInfoMap::const_iterator info = m_planInfo.find( item->GetId() );
        if ( info != m_planInfo.end() && !(*info).second.GetFormat().IsNULLOrEmpty() )
            content.text += " (" + (*info).second.GetFormat() + ")";
    }
    else
    if ( COLUMN_STATUS == column )
    {
        switch ( m_session->GetItemStatus( item->GetId() ) )
        {
            case PACKITEMSTATUS_READY: content.status = GUI::SCellContent::STATUS_POSITIVE; break;
            case PACKITEMSTATUS_LINKED: content.status = GUI::SCellContent::STATUS_NORMAL; break;
            case PACKITEMSTATUS_OPEN: content.status = item->IsRequired() ? GUI::SCellContent::STATUS_ATTENTION : GUI::SCellContent::STATUS_MUTED; break;
            default: content.status = GUI::SCellContent::STATUS_NEGATIVE; break;
        }
    }
    return true;
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::GetRowKey( UInt32 row, CORE::CVariant& key ) const
{GUCEF_TRACE;

    const CPackProjectItem* item = GetItem( row );
    if ( GUCEF_NULL == item )
        return false;
    key = CORE::CVariant( IsDependency( row ) ? item->GetId() + "\n" + CORE::Int32ToString( m_rows[ row ].GetDependency() ) : item->GetId() );
    return true;
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::FindRowByKey( const CORE::CVariant& key, UInt32& row ) const
{GUCEF_TRACE;

    const CORE::CString text = key.AsString();
    CORE::CVariant candidate;
    const Int32 separator = text.HasChar( '\n', true );
    const Int32 first = FindRow( separator < 0 ? text : text.SubstrFromRange( 0, (UInt32) separator ) );
    if ( first < 0 )
        return false;
    for ( UInt32 r = (UInt32) first; r<m_rows.size() && m_rows[ r ].GetItem() == m_rows[ (size_t) first ].GetItem(); ++r )
    {
        if ( !GetRowKey( r, candidate ) || candidate.AsString() != text )
            continue;
        row = r;
        return true;
    }
    return false;
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::HasRowHierarchy( void ) const
{GUCEF_TRACE;

    return true;
}
/*-------------------------------------------------------------------------*/

UInt32
CPackItemTableModel::GetRowLevel( UInt32 row ) const
{GUCEF_TRACE;

    return IsDependency( row ) ? 1 : 0;
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::IsRowExpandable( UInt32 row ) const
{GUCEF_TRACE;

    const CPackProjectItem* item = GetItem( row );
    if ( GUCEF_NULL == item || IsDependency( row ) )
        return false;
    const TPlanInfoMap::const_iterator info = m_planInfo.find( item->GetId() );
    return info != m_planInfo.end() && !(*info).second.GetDependencies().empty();
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::IsRowExpanded( UInt32 row ) const
{GUCEF_TRACE;

    return IsRowExpandable( row ) && m_expanded.end() != m_expanded.find( GetItemId( row ) );
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::SetRowExpanded( UInt32 row, bool expanded )
{GUCEF_TRACE;

    if ( !IsRowExpandable( row ) || expanded == IsRowExpanded( row ) )
        return false;
    if ( expanded )
        m_expanded.insert( GetItemId( row ) );
    else
        m_expanded.erase( GetItemId( row ) );
    MakeRows();
    NotifyObservers( ModelResetEvent );
    return true;
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::IsSortSupported( void ) const
{GUCEF_TRACE;

    return true;
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::SortByColumn( UInt32 column, bool ascending )
{GUCEF_TRACE;

    if ( column >= m_columns.size() )
        return false;
    m_sortColumn = (Int32) column;
    m_sortAscending = ascending;
    MakeRows();
    NotifyObservers( ModelResetEvent );
    return true;
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::IsCellReadOnly( UInt32 row, UInt32 column ) const
{GUCEF_TRACE;

    return row >= m_rows.size() || column >= m_columns.size() || IsDependency( row ) || m_columns[ column ].readOnly;
}
/*-------------------------------------------------------------------------*/

GUI::CTableEditResult
CPackItemTableModel::ValidateCellEdit( UInt32 row, UInt32 column, const CORE::CVariant& value ) const
{GUCEF_TRACE;

    if ( IsCellReadOnly( row, column ) )
        return GUI::CTableEditResult::ReadOnly();
    const CORE::CString text = value.AsString().Trim( true ).Trim( false );
    if ( COLUMN_PATH == column )
    {
        CORE::CString reason;
        CORE::CString normalised;
        if ( !CPackProjectPathRules::Normalise( text, normalised ) || !CPackProjectPathRules::IsValid( normalised, reason ) )
            return GUI::CTableEditResult::Refused( reason.IsNULLOrEmpty() ? CORE::CString( "This is no path in a pack" ) : reason );
    }
    else
    if ( COLUMN_FORMAT == column && text.IsNULLOrEmpty() )
        return GUI::CTableEditResult::Refused( "An item needs a format; \"auto\" is that of the profile" );
    else
    if ( COLUMN_TYPE == column )
    {
        GUCEF::vector< CORE::CString > types;
        GetTypes( types );
        if ( types.end() == std::find( types.begin(), types.end(), text ) )
            return GUI::CTableEditResult::Refused( "There is no type \"" + text + "\"" );
    }
    return GUI::CTableEditResult::Accepted();
}
/*-------------------------------------------------------------------------*/

GUI::CTableEditResult
CPackItemTableModel::SetCellValue( UInt32 row, UInt32 column, const CORE::CVariant& value )
{GUCEF_TRACE;

    const GUI::CTableEditResult checked = ValidateCellEdit( row, column, value );
    if ( !checked.IsAccepted() )
        return checked;
    const CPackProjectItem* item = GetItem( row );
    CPackProjectItem* edited = GUCEF_NULL;
    for ( size_t e=0; e<m_edited.size(); ++e )
        if ( m_edited[ e ].GetId() == item->GetId() )
            edited = &m_edited[ e ];
    if ( GUCEF_NULL == edited )
    {
        m_edited.push_back( *item );
        edited = &m_edited.back();
    }
    CORE::CString text = value.AsString().Trim( true ).Trim( false );
    // the text of a cell with "auto" also has the format that it is
    if ( COLUMN_FORMAT == column && 0 == text.HasSubstr( "auto (", true ) )
        text = CPackProjectPlacement::FormatAuto;
    switch ( column )
    {
        case COLUMN_TYPE: edited->SetType( text ); break;
        case COLUMN_USAGE: edited->SetUsage( text ); break;
        case COLUMN_NOTES: edited->SetNotes( text ); break;
        case COLUMN_FORMAT: SetPlacementValue( *edited, m_packId, m_variant, false, text ); break;
        case COLUMN_PATH:
        {
            CORE::CString normalised;
            CPackProjectPathRules::Normalise( text, normalised );
            SetPlacementValue( *edited, m_packId, m_variant, true, normalised );
            break;
        }
        default: break;
    }
    if ( m_editDepth > 0 )
        return GUI::CTableEditResult::Accepted();
    CORE::CString message;
    return RunEdits( message ) ? GUI::CTableEditResult::Accepted() : GUI::CTableEditResult::Refused( message );
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::RunEdits( CORE::CString& message )
{GUCEF_TRACE;

    CORE::CDataNode operations( "operations", GUCEF_DATATYPE_ARRAY );
    bool isChanged = false;
    for ( size_t e=0; e<m_edited.size(); ++e )
    {
        const CPackProjectItem* before = m_session->GetProject().FindItem( m_edited[ e ].GetId() );
        if ( GUCEF_NULL != before && AddItemChange( *before, m_edited[ e ], operations ) )
            isChanged = true;
    }
    m_edited.clear();
    return !isChanged || m_session->EditItems( operations, message );
}
/*-------------------------------------------------------------------------*/

void
CPackItemTableModel::BeginEditGroup( void )
{GUCEF_TRACE;

    ++m_editDepth;
}
/*-------------------------------------------------------------------------*/

void
CPackItemTableModel::EndEditGroup( void )
{GUCEF_TRACE;

    if ( 0 == m_editDepth || --m_editDepth > 0 || m_edited.empty() )
        return;
    CORE::CString message;
    if ( !RunEdits( message ) )
        m_session->Tell( message );
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::CanUndo( void ) const
{GUCEF_TRACE;

    return m_session->CanUndo();
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::CanRedo( void ) const
{GUCEF_TRACE;

    return m_session->CanRedo();
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::Undo( void )
{GUCEF_TRACE;

    return m_session->Undo();
}
/*-------------------------------------------------------------------------*/

bool
CPackItemTableModel::Redo( void )
{GUCEF_TRACE;

    return m_session->Redo();
}
/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackItemTableModel::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CPackItemTableModel";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
