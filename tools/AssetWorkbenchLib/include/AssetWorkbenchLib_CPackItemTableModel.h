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

#ifndef ASSETWORKBENCHLIB_CPACKITEMTABLEMODEL_H
#define ASSETWORKBENCHLIB_CPACKITEMTABLEMODEL_H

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

#ifndef GUCEF_GUI_CITABLEVIEWMODEL_H
#include "gucefGUI_CITableViewModel.h"
#define GUCEF_GUI_CITABLEVIEWMODEL_H
#endif /* GUCEF_GUI_CITABLEVIEWMODEL_H ? */

#ifndef GUCEF_GUI_CTABLEVIEWCOLUMN_H
#include "gucefGUI_CTableViewColumn.h"
#define GUCEF_GUI_CTABLEVIEWCOLUMN_H
#endif /* GUCEF_GUI_CTABLEVIEWCOLUMN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#include "AssetConverterLib_CPackProjectItem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTITEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTITEM_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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

class CPackProjectSession;

/*-------------------------------------------------------------------------*/

/**
 *  The items of the open project as rows: type, format, path in the pack and source come first and are always there. The
 *  entries an item brings with it are rows below it that cannot be edited. An edit of a cell is an operation of the
 *  session, and edits of several cells at once (BeginEditGroup()) are one.
 *
 *  Path and format are those of the pack and the variant of the filter. Without a variant, values that differ are told as
 *  "3 different", and an edit sets all of them; with one, an edit is for that variant alone.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackItemTableModel : public GUI::CITableViewModel
{
    public:

    enum EColumn
    {
        COLUMN_TYPE = 0 ,
        COLUMN_FORMAT   ,
        COLUMN_PATH     ,
        COLUMN_SOURCE   ,
        COLUMN_STATUS   ,
        COLUMN_USAGE    ,
        COLUMN_SIZE     ,
        COLUMN_LICENCE  ,
        COLUMN_NOTES    ,
        COLUMN_PACK     ,
        COLUMN_ID       ,
        COLUMN_COUNT
    };

    explicit CPackItemTableModel( CPackProjectSession& session );

    virtual ~CPackItemTableModel() GUCEF_VIRTUAL_OVERRIDE;

    /** Empty texts for all. 'variant' is "<target>/<variant>", 'status' an item status as text */
    void SetFilter( const CORE::CString& packId, const CORE::CString& variant, const CORE::CString& text, const CORE::CString& status );

    /** Of an entry that came with an item: that item */
    CORE::CString GetItemId( UInt32 row ) const;

    /** -1 when the filter leaves it out */
    Int32 FindRow( const CORE::CString& itemId ) const;

    /** Whether the row is an entry that came with an item */
    bool IsDependency( UInt32 row ) const;

    /** The items the filter leaves, without the entries they bring with them */
    UInt32 GetItemCount( void ) const;

    /** The whole path of the picked file and of the original, licence and notes, for a tooltip */
    CORE::CString GetRowTooltip( UInt32 row ) const;

    /** The path or format of an item in a pack and a variant, each empty for all; "3 different" when they are */
    static CORE::CString GetPlacementValue( const ASSETCONVERTER::CPackProject& project, const ASSETCONVERTER::CPackProjectItem& item, const CORE::CString& packId, const CORE::CString& variant, bool isPath );

    /** Sets it in the item. With a variant whose placement is also that of others, the variant gets a placement of its own */
    static void SetPlacementValue( ASSETCONVERTER::CPackProjectItem& item, const CORE::CString& packId, const CORE::CString& variant, bool isPath, const CORE::CString& value );

    /** Adds the change that makes the one of the other to the "operations" of packproject_items_edit; false when they are equal */
    static bool AddItemChange( const ASSETCONVERTER::CPackProjectItem& before, const ASSETCONVERTER::CPackProjectItem& after, CORE::CDataNode& operations );

    /** The formats that can be chosen for a type of item, "auto" first */
    static void GetFormats( const CORE::CString& itemType, GUCEF::vector< CORE::CString >& formats );

    /** The kinds of assets that an item can have */
    static void GetTypes( GUCEF::vector< CORE::CString >& types );

    static void GetUsages( const CORE::CString& itemType, GUCEF::vector< CORE::CString >& usages );

    virtual UInt32 GetRowCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetColumnCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const GUI::CTableViewColumn& GetColumn( UInt32 column ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const GUI::CTableViewColumn& GetCellColumn( UInt32 row, UInt32 column ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetCellValue( UInt32 row, UInt32 column, CORE::CVariant& value ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetCellContent( UInt32 row, UInt32 column, GUI::SCellContent& content ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetRowKey( UInt32 row, CORE::CVariant& key ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool FindRowByKey( const CORE::CVariant& key, UInt32& row ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HasRowHierarchy( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetRowLevel( UInt32 row ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsRowExpandable( UInt32 row ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsRowExpanded( UInt32 row ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SetRowExpanded( UInt32 row, bool expanded ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsSortSupported( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SortByColumn( UInt32 column, bool ascending ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsCellReadOnly( UInt32 row, UInt32 column ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual GUI::CTableEditResult ValidateCellEdit( UInt32 row, UInt32 column, const CORE::CVariant& value ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual GUI::CTableEditResult SetCellValue( UInt32 row, UInt32 column, const CORE::CVariant& value ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void BeginEditGroup( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void EndEditGroup( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CanUndo( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool CanRedo( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Undo( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Redo( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CPackItemTableModel > TEventCallback;

    class CDependency
    {
        public:

        CDependency( void );

        const CORE::CString& GetPath( void ) const { return m_path; }
        void SetPath( const CORE::CString& value ) { m_path = value; }

        const CORE::CString& GetFormat( void ) const { return m_format; }
        void SetFormat( const CORE::CString& value ) { m_format = value; }

        UInt64 GetSize( void ) const { return m_size; }
        void SetSize( UInt64 value ) { m_size = value; }

        private:

        CORE::CString m_path;
        CORE::CString m_format;
        UInt64 m_size;
    };

    class CPlanInfo
    {
        public:

        CPlanInfo( void );

        /** Of the item itself, for "auto" */
        const CORE::CString& GetFormat( void ) const { return m_format; }
        void SetFormat( const CORE::CString& value ) { m_format = value; }

        UInt64 GetSize( void ) const { return m_size; }
        void SetSize( UInt64 value ) { m_size = value; }

        const GUCEF::vector< CDependency >& GetDependencies( void ) const { return m_dependencies; }
        GUCEF::vector< CDependency >& GetDependencies( void ) { return m_dependencies; }

        private:

        CORE::CString m_format;
        UInt64 m_size;
        GUCEF::vector< CDependency > m_dependencies;
    };
    typedef GUCEF::map< CORE::CString, CPlanInfo > TPlanInfoMap;

    class CRow
    {
        public:

        CRow( void );

        UInt32 GetItem( void ) const { return m_item; }
        void SetItem( UInt32 value ) { m_item = value; }

        /** -1 for the item itself */
        Int32 GetDependency( void ) const { return m_dependency; }
        void SetDependency( Int32 value ) { m_dependency = value; }

        private:

        UInt32 m_item;
        Int32 m_dependency;
    };

    CPackItemTableModel( const CPackItemTableModel& src );              /**< not implemented */
    CPackItemTableModel& operator=( const CPackItemTableModel& src );   /**< not implemented */

    void OnProjectChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnPlanChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void ReadPlan( void );
    void MakeRows( void );
    const ASSETCONVERTER::CPackProjectItem* GetItem( UInt32 row ) const;
    CORE::CString MakeText( const ASSETCONVERTER::CPackProjectItem& item, UInt32 column ) const;
    bool Matches( const ASSETCONVERTER::CPackProjectItem& item ) const;
    bool RunEdits( CORE::CString& message );

    CPackProjectSession* m_session;
    GUCEF::vector< GUI::CTableViewColumn > m_columns;
    mutable GUI::CTableViewColumn m_cellColumn;
    GUCEF::vector< CRow > m_rows;
    TPlanInfoMap m_planInfo;
    CORE::CString::StringSet m_expanded;
    CORE::CString m_packId;
    CORE::CString m_variant;
    CORE::CString m_text;
    CORE::CString m_status;
    UInt32 m_itemCount;
    Int32 m_sortColumn;
    bool m_sortAscending;
    UInt32 m_editDepth;
    ASSETCONVERTER::TPackProjectItemVector m_edited;    /**< the items of an edit group as they are to become */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPACKITEMTABLEMODEL_H ? */
