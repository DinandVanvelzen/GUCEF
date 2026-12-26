/*
 *  AssetWorkbenchLib: named values with where they come from as a table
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GUI_CTABLEEDITRESULT_H
#include "gucefGUI_CTableEditResult.h"
#define GUCEF_GUI_CTABLEEDITRESULT_H
#endif /* GUCEF_GUI_CTABLEEDITRESULT_H ? */

#ifndef ASSETWORKBENCHLIB_CIPACKVALUEEDITOR_H
#include "AssetWorkbenchLib_CIPackValueEditor.h"
#define ASSETWORKBENCHLIB_CIPACKVALUEEDITOR_H
#endif /* ASSETWORKBENCHLIB_CIPACKVALUEEDITOR_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#include "AssetWorkbenchLib_CPackValueTableModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

CPackValueTableModel::CRow::CRow( void )
    : m_key()
    , m_choices()
    , m_status( GUI::SCellContent::STATUS_NORMAL )
    , m_isGroup( false )
    , m_isEditable( false )
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/

bool
CPackValueTableModel::CRow::operator==( const CRow& other ) const
{GUCEF_TRACE;

    for ( UInt32 c=0; c<COLUMN_COUNT; ++c )
        if ( m_texts[ c ] != other.m_texts[ c ] )
            return false;
    return m_key == other.m_key && m_status == other.m_status && m_isGroup == other.m_isGroup && m_isEditable == other.m_isEditable && m_choices == other.m_choices;
}
/*-------------------------------------------------------------------------*/

CPackValueTableModel::CPackValueTableModel( CIPackValueEditor* editor, const CORE::CString& nameTitle, const CORE::CString& valueTitle, const CORE::CString& originTitle, const CORE::CString& remarkTitle )
    : GUI::CITableViewModel()
    , m_editor( editor )
    , m_columns()
    , m_cellColumn()
    , m_rows()
    , m_next()
{GUCEF_TRACE;

    const CORE::CString* const titles[ COLUMN_COUNT ] = { &nameTitle, &valueTitle, &originTitle, &remarkTitle };
    static const char* const names[ COLUMN_COUNT ] = { "name", "value", "origin", "remark" };
    static const Int32 widths[ COLUMN_COUNT ] = { 120, 90, 90, 80 };
    for ( UInt32 c=0; c<COLUMN_COUNT && !titles[ c ]->IsNULLOrEmpty(); ++c )
    {
        GUI::CTableViewColumn column( *titles[ c ], CORE::DATATABLE_TYPE_UTF8, widths[ c ], COLUMN_VALUE != c );
        column.name = names[ c ];
        column.fit = GUI::CGridColumnFit( GUI::CGridColumnFit::MODE_FILL, widths[ c ], 0, COLUMN_NAME == c ? 2 : 1 );
        m_columns.push_back( column );
    }
}
/*-------------------------------------------------------------------------*/

CPackValueTableModel::~CPackValueTableModel()
{GUCEF_TRACE;

}
/*-------------------------------------------------------------------------*/

void
CPackValueTableModel::SetEditor( CIPackValueEditor* editor )
{GUCEF_TRACE;

    m_editor = editor;
}

/*-------------------------------------------------------------------------*/

void
CPackValueTableModel::SetPatchValue( CORE::CDataNode& document, const CORE::CString& path, const CORE::CString& text, bool isText )
{GUCEF_TRACE;

    CORE::CDataNode* object = &document;
    const CORE::CString::StringVector names = path.ParseElements( '.', false );
    for ( size_t n=0; n+1<names.size(); ++n )
    {
        CORE::CDataNode* child = object->FindChild( names[ n ] );
        object = GUCEF_NULL != child ? child : object->AddChild( names[ n ], GUCEF_DATATYPE_OBJECT );
    }
    if ( names.empty() )
        return;
    const CORE::CString& name = names.back();
    if ( text.IsNULLOrEmpty() )
    {
        object->AddChild( name, GUCEF_DATATYPE_NULL );
        return;
    }
    if ( isText )
    {
        object->SetAttribute( name, text );
        return;
    }
    // "true", "12" and "[...]" are JSON; anything else is a text
    CORE::CDataNode parsed;
    if ( ASSETCONVERTER::CCanonicalJson::Parse( "{\"value\":" + text + "}", parsed ) )
    {
        const CORE::CDataNode* list = parsed.FindChild( "value" );
        const CORE::CDataNode::TKeyValuePair* single = parsed.GetAttribute( "value" );
        if ( GUCEF_NULL != single )
        {
            object->SetAttribute( name, single->second );
            return;
        }
        if ( GUCEF_NULL != list )
        {
            CORE::CDataNode* copy = object->AddChild( name, list->GetNodeType() );
            *copy = *list;
            copy->SetName( name );
            return;
        }
    }
    object->SetAttribute( name, text );
}

/*-------------------------------------------------------------------------*/

void
CPackValueTableModel::Begin( void )
{GUCEF_TRACE;

    m_next.clear();
}
/*-------------------------------------------------------------------------*/

void
CPackValueTableModel::AddGroup( const CORE::CString& title )
{GUCEF_TRACE;

    m_next.push_back( CRow() );
    m_next.back().SetIsGroup( true );
    m_next.back().GetText( COLUMN_NAME ) = title;
}
/*-------------------------------------------------------------------------*/

CORE::CString
CPackValueTableModel::GetValueText( const CORE::CVariant& value )
{GUCEF_TRACE;

    const bool isFraction = GUCEF_DATATYPE_FLOAT64 == value.GetTypeId() || GUCEF_DATATYPE_FLOAT32 == value.GetTypeId();
    if ( !isFraction )
        return value.AsString();
    // the shortest text of 50 is 5e+01
    const Float64 number = value.AsFloat64();
    if ( number > -1.0e+15 && number < 1.0e+15 && number == (Float64) (Int64) number )
        return CORE::Int64ToString( (Int64) number );
    return ASSETCONVERTER::CCanonicalJson::FormatValue( value );
}
/*-------------------------------------------------------------------------*/

void
CPackValueTableModel::AddRow( const CORE::CString& key, const CORE::CString& name, const CORE::CString& value, const CORE::CString& origin, const CORE::CString& remark )
{GUCEF_TRACE;

    m_next.push_back( CRow() );
    CRow& row = m_next.back();
    row.SetKey( key );
    row.GetText( COLUMN_NAME ) = name;
    row.GetText( COLUMN_VALUE ) = value;
    row.GetText( COLUMN_ORIGIN ) = origin;
    row.GetText( COLUMN_REMARK ) = remark;
}
/*-------------------------------------------------------------------------*/

void
CPackValueTableModel::SetEditable( const GUCEF::vector< CORE::CString >& choices )
{GUCEF_TRACE;

    if ( m_next.empty() )
        return;
    m_next.back().SetIsEditable( true );
    m_next.back().SetChoices( choices );
}
/*-------------------------------------------------------------------------*/

void
CPackValueTableModel::SetStatus( GUI::SCellContent::EStatus status )
{GUCEF_TRACE;

    if ( !m_next.empty() )
        m_next.back().SetStatus( status );
}
/*-------------------------------------------------------------------------*/

void
CPackValueTableModel::End( void )
{GUCEF_TRACE;

    if ( m_next == m_rows )
        return;
    m_rows.swap( m_next );
    m_next.clear();
    NotifyObservers( ModelResetEvent );
}
/*-------------------------------------------------------------------------*/

CORE::CString
CPackValueTableModel::GetKey( UInt32 row ) const
{GUCEF_TRACE;

    return row < m_rows.size() ? m_rows[ row ].GetKey() : CORE::CString();
}
/*-------------------------------------------------------------------------*/

Int32
CPackValueTableModel::FindRow( const CORE::CString& key ) const
{GUCEF_TRACE;

    for ( size_t r=0; r<m_rows.size(); ++r )
        if ( !m_rows[ r ].IsGroup() && m_rows[ r ].GetKey() == key )
            return (Int32) r;
    return -1;
}
/*-------------------------------------------------------------------------*/

CORE::CString
CPackValueTableModel::GetValue( const CORE::CString& key ) const
{GUCEF_TRACE;

    const Int32 row = FindRow( key );
    return row >= 0 ? m_rows[ (size_t) row ].GetText( COLUMN_VALUE ) : CORE::CString();
}
/*-------------------------------------------------------------------------*/

CORE::CString
CPackValueTableModel::GetOrigin( const CORE::CString& key ) const
{GUCEF_TRACE;

    const Int32 row = FindRow( key );
    return row >= 0 ? m_rows[ (size_t) row ].GetText( COLUMN_ORIGIN ) : CORE::CString();
}
/*-------------------------------------------------------------------------*/

UInt32
CPackValueTableModel::GetRowCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_rows.size();
}
/*-------------------------------------------------------------------------*/

UInt32
CPackValueTableModel::GetColumnCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_columns.size();
}
/*-------------------------------------------------------------------------*/

const GUI::CTableViewColumn&
CPackValueTableModel::GetColumn( UInt32 column ) const
{GUCEF_TRACE;

    return m_columns[ column < m_columns.size() ? column : 0 ];
}
/*-------------------------------------------------------------------------*/

const GUI::CTableViewColumn&
CPackValueTableModel::GetCellColumn( UInt32 row, UInt32 column ) const
{GUCEF_TRACE;

    if ( COLUMN_VALUE != column || row >= m_rows.size() || m_rows[ row ].GetChoices().empty() )
        return GetColumn( column );
    m_cellColumn = m_columns[ column ];
    m_cellColumn.choices = m_rows[ row ].GetChoices();
    return m_cellColumn;
}
/*-------------------------------------------------------------------------*/

bool
CPackValueTableModel::GetCellValue( UInt32 row, UInt32 column, CORE::CVariant& value ) const
{GUCEF_TRACE;

    if ( row >= m_rows.size() || column >= m_columns.size() )
        return false;
    value = CORE::CVariant( m_rows[ row ].GetText( column ) );
    return true;
}
/*-------------------------------------------------------------------------*/

bool
CPackValueTableModel::GetCellContent( UInt32 row, UInt32 column, GUI::SCellContent& content ) const
{GUCEF_TRACE;

    CORE::CVariant value;
    if ( !GetCellValue( row, column, value ) )
        return false;
    content = GUI::SCellContent();
    content.text = value.AsString();
    content.status = COLUMN_REMARK == column && GUI::SCellContent::STATUS_NORMAL == m_rows[ row ].GetStatus() ? GUI::SCellContent::STATUS_MUTED : m_rows[ row ].GetStatus();
    return true;
}
/*-------------------------------------------------------------------------*/

bool
CPackValueTableModel::GetRowKey( UInt32 row, CORE::CVariant& key ) const
{GUCEF_TRACE;

    if ( row >= m_rows.size() )
        return false;
    key = CORE::CVariant( m_rows[ row ].IsGroup() ? "group:" + m_rows[ row ].GetText( COLUMN_NAME ) : m_rows[ row ].GetKey() );
    return true;
}
/*-------------------------------------------------------------------------*/

bool
CPackValueTableModel::IsRowEmphasized( UInt32 row ) const
{GUCEF_TRACE;

    return row < m_rows.size() && m_rows[ row ].IsGroup();
}
/*-------------------------------------------------------------------------*/

bool
CPackValueTableModel::IsCellReadOnly( UInt32 row, UInt32 column ) const
{GUCEF_TRACE;

    return COLUMN_VALUE != column || row >= m_rows.size() || !m_rows[ row ].IsEditable() || GUCEF_NULL == m_editor;
}
/*-------------------------------------------------------------------------*/

GUI::CTableEditResult
CPackValueTableModel::SetCellValue( UInt32 row, UInt32 column, const CORE::CVariant& value )
{GUCEF_TRACE;

    if ( IsCellReadOnly( row, column ) )
        return GUI::CTableEditResult::ReadOnly();
    const CORE::CString key = m_rows[ row ].GetKey();
    CORE::CString message;
    if ( m_editor->OnValueEdited( *this, key, value.AsString().Trim( true ).Trim( false ), message ) )
        return GUI::CTableEditResult::Accepted();
    return GUI::CTableEditResult::Refused( message );
}
/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackValueTableModel::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CPackValueTableModel";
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
