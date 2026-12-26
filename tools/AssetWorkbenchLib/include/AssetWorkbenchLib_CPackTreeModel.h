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

#ifndef ASSETWORKBENCHLIB_CPACKTREEMODEL_H
#define ASSETWORKBENCHLIB_CPACKTREEMODEL_H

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

#ifndef ASSETWORKBENCHLIB_CPACKTREEPREVIEW_H
#include "AssetWorkbenchLib_CPackTreePreview.h"
#define ASSETWORKBENCHLIB_CPACKTREEPREVIEW_H
#endif /* ASSETWORKBENCHLIB_CPACKTREEPREVIEW_H ? */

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
 *  The entries of a CPackTreePreview as rows that fold. The name of an entry can be edited: a name with folders moves the
 *  file or the folder there, which changes the placements of the items by one operation of the session.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackTreeModel : public GUI::CITableViewModel
{
    public:

    enum EColumn
    {
        COLUMN_NAME = 0     ,
        COLUMN_ITEM         ,
        COLUMN_STATUS       ,
        COLUMN_FORMAT       ,
        COLUMN_FILES        ,
        COLUMN_SIZE         ,
        COLUMN_DIFFERENCE   ,
        COLUMN_COUNT
    };

    explicit CPackTreeModel( CPackProjectSession& session );

    virtual ~CPackTreeModel() GUCEF_VIRTUAL_OVERRIDE;

    /** Shows the output of the plan of the session. Empty for the first one */
    bool Show( const CORE::CString& packId, const CORE::CString& variant );

    CPackTreePreview& GetPreview( void );

    /** NULL for the row of the pack itself, which is the first */
    const CPackTreeEntry* GetEntry( UInt32 row ) const;

    /** The row of the file of an item, its folders opened; -1 for none */
    Int32 RevealItem( const CORE::CString& itemId );

    /** Moves a file or a folder with all below it. 'newPath' is a path in the pack */
    bool Move( const CORE::CString& path, const CORE::CString& newPath, CORE::CString& message );

    virtual UInt32 GetRowCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetColumnCount( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const GUI::CTableViewColumn& GetColumn( UInt32 column ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetCellValue( UInt32 row, UInt32 column, CORE::CVariant& value ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetCellContent( UInt32 row, UInt32 column, GUI::SCellContent& content ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetRowKey( UInt32 row, CORE::CVariant& key ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HasRowHierarchy( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetRowLevel( UInt32 row ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsRowExpandable( UInt32 row ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsRowExpanded( UInt32 row ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SetRowExpanded( UInt32 row, bool expanded ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsCellReadOnly( UInt32 row, UInt32 column ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual GUI::CTableEditResult SetCellValue( UInt32 row, UInt32 column, const CORE::CVariant& value ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CPackTreeModel( const CPackTreeModel& src );              /**< not implemented */
    CPackTreeModel& operator=( const CPackTreeModel& src );   /**< not implemented */

    void MakeRows( void );

    CPackProjectSession* m_session;
    CPackTreePreview m_preview;
    GUCEF::vector< GUI::CTableViewColumn > m_columns;
    GUCEF::vector< UInt32 > m_rows;         /**< the entries that are shown, in their order */
    CORE::CString::StringSet m_folded;
    bool m_isShown;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPACKTREEMODEL_H ? */
