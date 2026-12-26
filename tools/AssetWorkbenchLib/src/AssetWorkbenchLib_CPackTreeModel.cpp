/*
 *  AssetWorkbenchLib: the content of a pack as a table with folders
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

#ifndef GUCEF_GUI_CTABLEEDITRESULT_H
#include "gucefGUI_CTableEditResult.h"
#define GUCEF_GUI_CTABLEEDITRESULT_H
#endif /* GUCEF_GUI_CTABLEEDITRESULT_H ? */

#ifndef GUCEF_GUI_CTABLECELLFORMATTER_H
#include "gucefGUI_CTableCellFormatter.h"
#define GUCEF_GUI_CTABLECELLFORMATTER_H
#endif /* GUCEF_GUI_CTABLECELLFORMATTER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#include "AssetConverterLib_CPackProjectItem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTITEM_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#include "AssetConverterLib_CPackProjectPathRules.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETPACKSUMMARY_H
#include "AssetWorkbenchLib_CAssetPackSummary.h"
#define ASSETWORKBENCHLIB_CASSETPACKSUMMARY_H
#endif /* ASSETWORKBENCHLIB_CASSETPACKSUMMARY_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKITEMTABLEMODEL_H
#include "AssetWorkbenchLib_CPackItemTableModel.h"
#define ASSETWORKBENCHLIB_CPACKITEMTABLEMODEL_H
#endif /* ASSETWORKBENCHLIB_CPACKITEMTABLEMODEL_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#include "AssetWorkbenchLib_CPackProjectSession.h"
#define ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H
#endif /* ASSETWORKBENCHLIB_CPACKPROJECTSESSION_H ? */

#include "AssetWorkbenchLib_CPackTreeModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

using namespace ASSETCONVERTER;

/*-------------------------------------------------------------------------*/

CPackTreeModel::CPackTreeModel( CPackProjectSession& session )
    : GUI::CITableViewModel()
    , m_session( &session )
    , m_preview()
    , m_columns()
    , m_rows()
    , m_folded()
    , m_isShown( false )
{GUCEF_TRACE;

    static const struct { const char* name; const char* title; Int32 width; Int32 maxWidth; } columns[ COLUMN_COUNT ] = {
        { "name", "File", 220, 0 },
        { "item", "Item", 110, 220 },
        { "status", "Status", 74, 110 },
        { "format", "Format", 70, 120 },
        { "files", "Files", 50, 70 },
        { "size", "Size", 70, 100 },
        { "difference", "Built pack", 74, 100 } };
    for ( UInt32 c=0; c<COLUMN_COUNT; ++c )
    {
        GUI::CTableViewColumn column( columns[ c ].title, CORE::DATATABLE_TYPE_UTF8, columns[ c ].width, COLUMN_NAME != c );
        column.name = columns[ c ].name;
        column.required = COLUMN_NAME == c;
        column.fit = GUI::CGridColumnFit( GUI::CGridColumnFit::MODE_FILL, columns[ c ].width, columns[ c ].maxWidth, COLUMN_NAME == c ? 2 : 1 );
        if ( COLUMN_FILES == c || COLUMN_SIZE == c )
            column.alignment = "Right";
        m_columns.push_back( column );
    }
}
/*-------------------------------------------------------------------------*/

CPackTreeModel::~CPackTreeModel()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/

bool
CPackTreeModel::Show( const CORE::CString& packId, const CORE::CString& variant )
{GUCEF_TRACE;

    m_isShown = m_session->IsOpen() && m_preview.Build( m_session->GetProject(), m_session->GetPlan(), packId, variant );
    MakeRows();
    NotifyObservers( ModelResetEvent );
    return m_isShown;
}
/*-------------------------------------------------------------------------*/

void
CPackTreeModel::MakeRows( void )
{GUCEF_TRACE;

    m_rows.clear();
    if ( !m_isShown )
        return;
    const TPackTreeEntryVector& entries = m_preview.GetEntries();
    m_rows.reserve( entries.size() );
    UInt32 hiddenBelow = GUCEF_UINT32MAX;
    for ( size_t e=0; e<entries.size(); ++e )
    {
        if ( hiddenBelow != GUCEF_UINT32MAX && entries[ e ].GetLevel() > hiddenBelow )
            continue;
        hiddenBelow = entries[ e ].IsFolder() && m_folded.end() != m_folded.find( entries[ e ].GetPath() ) ? entries[ e ].GetLevel() : GUCEF_UINT32MAX;
        m_rows.push_back( (UInt32) e );
    }
}
/*-------------------------------------------------------------------------*/

CPackTreePreview&
CPackTreeModel::GetPreview( void )
{GUCEF_TRACE;

    return m_preview;
}
/*-------------------------------------------------------------------------*/

const CPackTreeEntry*
CPackTreeModel::GetEntry( UInt32 row ) const
{GUCEF_TRACE;

    return row > 0 && row <= m_rows.size() ? &m_preview.GetEntries()[ m_rows[ row - 1 ] ] : GUCEF_NULL;
}
/*-------------------------------------------------------------------------*/

Int32
CPackTreeModel::RevealItem( const CORE::CString& itemId )
{GUCEF_TRACE;

    const TPackTreeEntryVector& entries = m_preview.GetEntries();
    for ( size_t e=0; m_isShown && e<entries.size(); ++e )
    {
        if ( entries[ e ].IsFolder() || entries[ e ].GetItemId() != itemId || !entries[ e ].GetOwnerItemId().IsNULLOrEmpty() )
            continue;
        bool isChanged = false;
        for ( CORE::CString folder = CVfsPaths::FolderOf( entries[ e ].GetPath() ); !folder.IsNULLOrEmpty(); folder = CVfsPaths::FolderOf( folder ) )
            isChanged = m_folded.erase( folder ) > 0 || isChanged;
        if ( isChanged )
        {
            MakeRows();
            NotifyObservers( ModelResetEvent );
        }
        for ( size_t r=0; r<m_rows.size(); ++r )
            if ( m_rows[ r ] == (UInt32) e )
                return (Int32) r + 1;
    }
    return -1;
}
/*-------------------------------------------------------------------------*/

bool
CPackTreeModel::Move( const CORE::CString& path, const CORE::CString& newPath, CORE::CString& message )
{GUCEF_TRACE;

    CORE::CString target;
    if ( !CPackProjectPathRules::Normalise( newPath, target ) || !CPackProjectPathRules::IsValid( target, message ) )
    {
        if ( message.IsNULLOrEmpty() )
            message = "This is no path in a pack";
        return false;
    }
    if ( target == path )
        return true;
    CORE::CDataNode operations( "operations", GUCEF_DATATYPE_ARRAY );
    const TPackTreeEntryVector& entries = m_preview.GetEntries();
    CORE::CString::StringSet moved;
    UInt32 count = 0;
    for ( size_t e=0; e<entries.size(); ++e )
    {
        const CPackTreeEntry& entry = entries[ e ];
        CORE::CString below;
        if ( entry.IsFolder() || !entry.GetOwnerItemId().IsNULLOrEmpty() || ( entry.GetPath() != path && !CVfsPaths::MakeRelative( path, entry.GetPath(), below ) ) || !moved.insert( entry.GetItemId() ).second )
            continue;
        const CPackProjectItem* item = m_session->GetProject().FindItem( entry.GetItemId() );
        if ( GUCEF_NULL == item )
            continue;
        // in all variants that have it at this path
        CPackProjectItem changed( *item );
        for ( size_t p=0; p<changed.GetPlacements().size(); ++p )
            if ( changed.GetPlacements()[ p ].GetPackId() == m_preview.GetPackId() && changed.GetPlacements()[ p ].GetPath() == entry.GetPath() )
                changed.GetPlacements()[ p ].SetPath( entry.GetPath() == path ? target : target + "/" + below );
        if ( CPackItemTableModel::AddItemChange( *item, changed, operations ) )
            ++count;
    }
    if ( 0 == count )
    {
        message = "Nothing at \"" + path + "\" can be moved: its files come with other items";
        return false;
    }
    return m_session->EditItems( operations, message );
}
/*-------------------------------------------------------------------------*/

UInt32
CPackTreeModel::GetRowCount( void ) const
{GUCEF_TRACE;

    return m_isShown ? (UInt32) m_rows.size() + 1 : 0;
}
/*-------------------------------------------------------------------------*/

UInt32
CPackTreeModel::GetColumnCount( void ) const
{GUCEF_TRACE;

    return m_preview.IsComparing() ? (UInt32) COLUMN_COUNT : (UInt32) COLUMN_DIFFERENCE;
}
/*-------------------------------------------------------------------------*/

const GUI::CTableViewColumn&
CPackTreeModel::GetColumn( UInt32 column ) const
{GUCEF_TRACE;

    return m_columns[ column < m_columns.size() ? column : 0 ];
}
/*-------------------------------------------------------------------------*/

bool
CPackTreeModel::GetCellValue( UInt32 row, UInt32 column, CORE::CVariant& value ) const
{GUCEF_TRACE;

    if ( row >= GetRowCount() || column >= GetColumnCount() )
        return false;
    const CPackTreeEntry* entry = GetEntry( row );
    CORE::CString text;
    if ( GUCEF_NULL == entry )
    {
        if ( COLUMN_NAME == column )
            text = m_preview.GetPackId() + " / " + m_preview.GetVariant();
        else
        if ( COLUMN_SIZE == column )
            text = CAssetPackSummary::FormatSize( m_preview.GetSize() );
        value = CORE::CVariant( text );
        return true;
    }
    switch ( column )
    {
        case COLUMN_NAME: text = entry->GetName(); break;
        case COLUMN_ITEM: text = entry->IsFolder() ? CORE::CString() : ( !entry->GetConflictItemId().IsNULLOrEmpty() ? entry->GetItemId() + ", also " + entry->GetConflictItemId() : ( entry->GetOwnerItemId().IsNULLOrEmpty() ? entry->GetItemId() : "dependency of " + entry->GetOwnerItemId() ) ); break;
        case COLUMN_STATUS: text = entry->IsFolder() ? CORE::CString() : ( !entry->GetConflictItemId().IsNULLOrEmpty() ? CORE::CString( "conflict" ) : CORE::CString( PackItemStatusToString( entry->GetStatus() ) ) ); break;
        case COLUMN_FORMAT: text = entry->GetFormat(); break;
        case COLUMN_FILES: text = entry->IsFolder() ? CORE::UInt32ToString( entry->GetFileCount() ) : CORE::CString(); break;
        case COLUMN_SIZE: text = entry->GetSize() > 0 ? ( entry->IsSizeKnown() ? CORE::CString() : CORE::CString( "> " ) ) + CAssetPackSummary::FormatSize( entry->GetSize() ) : CORE::CString(); break;
        case COLUMN_DIFFERENCE: text = entry->GetDifference(); break;
        default: break;
    }
    value = CORE::CVariant( text );
    return true;
}
/*-------------------------------------------------------------------------*/

bool
CPackTreeModel::GetCellContent( UInt32 row, UInt32 column, GUI::SCellContent& content ) const
{GUCEF_TRACE;

    CORE::CVariant value;
    if ( !GetCellValue( row, column, value ) )
        return false;
    content = GUI::SCellContent();
    content.text = value.AsString();
    const CPackTreeEntry* entry = GetEntry( row );
    if ( GUCEF_NULL == entry )
        return true;
    if ( !entry->GetConflictItemId().IsNULLOrEmpty() )
        content.status = GUI::SCellContent::STATUS_NEGATIVE;
    else
    if ( entry->IsGap() )
        content.status = GUI::SCellContent::STATUS_ATTENTION;
    else
    if ( !entry->GetOwnerItemId().IsNULLOrEmpty() )
        content.status = GUI::SCellContent::STATUS_MUTED;
    if ( COLUMN_DIFFERENCE == column )
        content.status = "added" == entry->GetDifference() ? GUI::SCellContent::STATUS_POSITIVE : ( "missing" == entry->GetDifference() ? GUI::SCellContent::STATUS_NEGATIVE : GUI::SCellContent::STATUS_ATTENTION );
    return true;
}
/*-------------------------------------------------------------------------*/

bool
CPackTreeModel::GetRowKey( UInt32 row, CORE::CVariant& key ) const
{GUCEF_TRACE;

    if ( row >= GetRowCount() )
        return false;
    const CPackTreeEntry* entry = GetEntry( row );
    key = CORE::CVariant( GUCEF_NULL != entry ? entry->GetPath() : CORE::CString() );
    return true;
}
/*-------------------------------------------------------------------------*/

bool
CPackTreeModel::HasRowHierarchy( void ) const
{GUCEF_TRACE;

    return true;
}
/*-------------------------------------------------------------------------*/

UInt32
CPackTreeModel::GetRowLevel( UInt32 row ) const
{GUCEF_TRACE;

    const CPackTreeEntry* entry = GetEntry( row );
    return GUCEF_NULL != entry ? entry->GetLevel() + 1 : 0;
}
/*-------------------------------------------------------------------------*/

bool
CPackTreeModel::IsRowExpandable( UInt32 row ) const
{GUCEF_TRACE;

    const CPackTreeEntry* entry = GetEntry( row );
    return GUCEF_NULL != entry && entry->IsFolder();
}
/*-------------------------------------------------------------------------*/

bool
CPackTreeModel::IsRowExpanded( UInt32 row ) const
{GUCEF_TRACE;

    const CPackTreeEntry* entry = GetEntry( row );
    return GUCEF_NULL != entry && entry->IsFolder() && m_folded.end() == m_folded.find( entry->GetPath() );
}
/*-------------------------------------------------------------------------*/

bool
CPackTreeModel::SetRowExpanded( UInt32 row, bool expanded )
{GUCEF_TRACE;

    if ( !IsRowExpandable( row ) || expanded == IsRowExpanded( row ) )
        return false;
    const CORE::CString path = GetEntry( row )->GetPath();
    if ( expanded )
        m_folded.erase( path );
    else
        m_folded.insert( path );
    MakeRows();
    NotifyObservers( ModelResetEvent );
    return true;
}
/*-------------------------------------------------------------------------*/

bool
CPackTreeModel::IsCellReadOnly( UInt32 row, UInt32 column ) const
{GUCEF_TRACE;

    const CPackTreeEntry* entry = GetEntry( row );
    return COLUMN_NAME != column || GUCEF_NULL == entry || !entry->GetOwnerItemId().IsNULLOrEmpty();
}
/*-------------------------------------------------------------------------*/

GUI::CTableEditResult
CPackTreeModel::SetCellValue( UInt32 row, UInt32 column, const CORE::CVariant& value )
{GUCEF_TRACE;

    if ( IsCellReadOnly( row, column ) )
        return GUI::CTableEditResult::ReadOnly();
    const CORE::CString path = GetEntry( row )->GetPath();
    const CORE::CString text = value.AsString().Trim( true ).Trim( false );
    // a name alone stays in its folder, one with folders is a place in the pack
    CORE::CString target = text;
    if ( text.HasChar( '/', true ) < 0 )
    {
        const CORE::CString folder = CVfsPaths::FolderOf( path );
        target = folder.IsNULLOrEmpty() ? text : folder + "/" + text;
    }
    CORE::CString message;
    return Move( path, target, message ) ? GUI::CTableEditResult::Accepted() : GUI::CTableEditResult::Refused( message );
}
/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackTreeModel::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CPackTreeModel";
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
