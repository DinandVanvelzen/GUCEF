/*
 *  AssetWorkbenchLib: the dialog that picks an item of the project for an asset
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

#ifndef ASSETWORKBENCHLIB_CPACKITEMPICKERFORM_H
#define ASSETWORKBENCHLIB_CPACKITEMPICKERFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_GUI_CITABLEVIEWMODEL_H
#include "gucefGUI_CITableViewModel.h"
#define GUCEF_GUI_CITABLEVIEWMODEL_H
#endif /* GUCEF_GUI_CITABLEVIEWMODEL_H ? */

#ifndef ASSETCONVERTERLIB_EPACKTYPES_H
#include "AssetConverterLib_EPackTypes.h"
#define ASSETCONVERTERLIB_EPACKTYPES_H
#endif /* ASSETCONVERTERLIB_EPACKTYPES_H ? */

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
namespace GUI { class CGridView; class CWidget; }
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPackProjectSession;
class CPackValueTableModel;
/*-------------------------------------------------------------------------*/

/**
 *  "Link to item...": the items of the open project, those without a source and of a kind that fits the asset first, with a filter.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPackItemPickerForm : public GUI::CFormEx
{
    public:

    static const CORE::CEvent ItemChosenEvent;    /**< TCloneableString: the id of the item; GetAsset() has the asset */

    static void RegisterEvents( void );

    CPackItemPickerForm( GUI::CIGUIContext* context, CPackProjectSession& session );
    virtual ~CPackItemPickerForm() GUCEF_VIRTUAL_OVERRIDE;

    /** For an asset that the workbench shows, or an entry of the tray; 'types' are the kinds of items that fit, those come first */
    bool Open( const CORE::CString& asset, const CORE::CString::StringVector& types );
    void Close( void );
    bool IsOpen( void ) const;

    const CORE::CString& GetAsset( void ) const;

    void SetFilter( const CORE::CString& words );

    /** The items as they are listed */
    void GetItems( CORE::CString::StringVector& itemIds ) const;

    /** Picks the item as "Link" does; false when it is not listed */
    bool Choose( const CORE::CString& itemId );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CPackItemPickerForm > TEventCallback;

    CPackItemPickerForm( const CPackItemPickerForm& src );              /**< not implemented */
    CPackItemPickerForm& operator=( const CPackItemPickerForm& src );   /**< not implemented */

    bool Build( void );
    void ShowItems( void );
    void OnButton( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFilterChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnItemActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CPackProjectSession* m_session;
    GUI::CGridView* m_grid;
    CPackValueTableModel* m_model;      /**< the grid has it */
    GUI::TTableViewModelPtr m_modelPtr;
    CORE::CString m_asset;
    CORE::CString::StringVector m_types;
    CORE::CString m_filter;
    bool m_open;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPACKITEMPICKERFORM_H ? */
