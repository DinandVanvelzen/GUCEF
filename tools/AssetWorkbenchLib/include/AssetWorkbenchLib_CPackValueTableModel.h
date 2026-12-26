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

#ifndef ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H
#define ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CVARIANT_H
#include "gucefCORE_CVariant.h"
#define GUCEF_CORE_CVARIANT_H
#endif /* GUCEF_CORE_CVARIANT_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_GUI_CITABLEVIEWMODEL_H
#include "gucefGUI_CITableViewModel.h"
#define GUCEF_GUI_CITABLEVIEWMODEL_H
#endif /* GUCEF_GUI_CITABLEVIEWMODEL_H ? */

#ifndef GUCEF_GUI_CTABLEVIEWCOLUMN_H
#include "gucefGUI_CTableViewColumn.h"
#define GUCEF_GUI_CTABLEVIEWCOLUMN_H
#endif /* GUCEF_GUI_CTABLEVIEWCOLUMN_H ? */

#ifndef GUCEF_GUI_CTABLECELLFORMATTER_H
#include "gucefGUI_CTableCellFormatter.h"
#define GUCEF_GUI_CTABLECELLFORMATTER_H
#endif /* GUCEF_GUI_CTABLECELLFORMATTER_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIPackValueEditor;

/*-------------------------------------------------------------------------*/

/**
 *  Named values as rows: name, value, where the value comes from and a remark. The rows are made with Begin(), AddGroup(),
 *  AddRow() and End(); End() tells the table only when something differs. Values that can be edited go to a CIPackValueEditor.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackValueTableModel : public GUI::CITableViewModel
{
    public:

    enum EColumn
    {
        COLUMN_NAME = 0 ,
        COLUMN_VALUE    ,
        COLUMN_ORIGIN   ,
        COLUMN_REMARK   ,
        COLUMN_COUNT
    };

    /** 'editor' may be NULL and has to outlive the model. An empty title leaves out the column and those after it */
    CPackValueTableModel( CIPackValueEditor* editor, const CORE::CString& nameTitle, const CORE::CString& valueTitle, const CORE::CString& originTitle, const CORE::CString& remarkTitle );

    virtual ~CPackValueTableModel() GUCEF_VIRTUAL_OVERRIDE;

    /** NULL when the editor goes before the model */
    void SetEditor( CIPackValueEditor* editor );

    /**
     *  Puts a value at "image.maxSize" of a document that is merged over another one: numbers, true and false, and lists in JSON as
     *  such, unless 'isText'. An empty text puts "null" there, which removes the value.
     */
    static void SetPatchValue( CORE::CDataNode& document, const CORE::CString& path, const CORE::CString& text, bool isText );

    void Begin( void );

    /** A row that heads the ones after it */
    void AddGroup( const CORE::CString& title );

    /** A number as people write it: 0.5 */
    static CORE::CString GetValueText( const CORE::CVariant& value );

    void AddRow( const CORE::CString& key, const CORE::CString& name, const CORE::CString& value, const CORE::CString& origin = CORE::CString::Empty, const CORE::CString& remark = CORE::CString::Empty );

    /** Of the row that was added last: its value can be edited, to one of the choices when there are some */
    void SetEditable( const GUCEF::vector< CORE::CString >& choices );

    /** Of the row that was added last */
    void SetStatus( GUI::SCellContent::EStatus status );

    void End( void );

    /** Empty for a group */
    CORE::CString GetKey( UInt32 row ) const;

    Int32 FindRow( const CORE::CString& key ) const;

    CORE::CString GetValue( const CORE::CString& key ) const;

    CORE::CString GetOrigin( const CORE::CString& key ) const;

    virtual UInt32 GetRowCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetColumnCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const GUI::CTableViewColumn& GetColumn( UInt32 column ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const GUI::CTableViewColumn& GetCellColumn( UInt32 row, UInt32 column ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetCellValue( UInt32 row, UInt32 column, CORE::CVariant& value ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetCellContent( UInt32 row, UInt32 column, GUI::SCellContent& content ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetRowKey( UInt32 row, CORE::CVariant& key ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsRowEmphasized( UInt32 row ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsCellReadOnly( UInt32 row, UInt32 column ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual GUI::CTableEditResult SetCellValue( UInt32 row, UInt32 column, const CORE::CVariant& value ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    class CRow
    {
        public:

        CRow( void );

        const CORE::CString& GetKey( void ) const { return m_key; }
        void SetKey( const CORE::CString& value ) { m_key = value; }

        const CORE::CString& GetText( size_t index ) const { return m_texts[ index ]; }
        CORE::CString& GetText( size_t index ) { return m_texts[ index ]; }

        const GUCEF::vector< CORE::CString >& GetChoices( void ) const { return m_choices; }
        void SetChoices( const GUCEF::vector< CORE::CString >& value ) { m_choices = value; }

        GUI::SCellContent::EStatus GetStatus( void ) const { return m_status; }
        void SetStatus( GUI::SCellContent::EStatus value ) { m_status = value; }

        bool IsGroup( void ) const { return m_isGroup; }
        void SetIsGroup( bool value ) { m_isGroup = value; }

        bool IsEditable( void ) const { return m_isEditable; }
        void SetIsEditable( bool value ) { m_isEditable = value; }

        bool operator==( const CRow& other ) const;

        private:

        CORE::CString m_key;
        CORE::CString m_texts[ COLUMN_COUNT ];
        GUCEF::vector< CORE::CString > m_choices;
        GUI::SCellContent::EStatus m_status;
        bool m_isGroup;
        bool m_isEditable;
    };
    typedef GUCEF::vector< CRow > TRowVector;

    CPackValueTableModel( const CPackValueTableModel& src );              /**< not implemented */
    CPackValueTableModel& operator=( const CPackValueTableModel& src );   /**< not implemented */

    CIPackValueEditor* m_editor;
    GUCEF::vector< GUI::CTableViewColumn > m_columns;
    mutable GUI::CTableViewColumn m_cellColumn;
    TRowVector m_rows;
    TRowVector m_next;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPACKVALUETABLEMODEL_H ? */
