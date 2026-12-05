///*
// *  guidriverCEGUI: glue module for the CEGUI GUI backend
// *  Copyright (C) 2002 - 2008.  Dinand Vanvelzen
// *
// *  This library is free software; you can redistribute it and/or
// *  modify it under the terms of the GNU Lesser General Public
// *  License as published by the Free Software Foundation; either
// *  version 2.1 of the License, or (at your option) any later version.
// *
// *  This library is distributed in the hope that it will be useful,
// *  but WITHOUT ANY WARRANTY; without even the implied warranty of
// *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
// *  Lesser General Public License for more details.
// *
// *  You should have received a copy of the GNU Lesser General Public
// *  License along with this library; if not, write to the Free Software
// *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 
// */
//
//#ifndef GUCEF_GUIDRIVERCEGUI_CCOMBOBOXIMP_H
//#define GUCEF_GUIDRIVERCEGUI_CCOMBOBOXIMP_H
//
///*-------------------------------------------------------------------------//
////                                                                         //
////      INCLUDES                                                           //
////                                                                         //
////-------------------------------------------------------------------------*/
//
//#ifndef _CEGUICombobox_h_
//#include "elements/CEGUICombobox.h"
//#define _CEGUICombobox_h_
//#endif /* _CEGUICombobox_h_ ? */
//
//#ifndef GUCEF_GUIDRIVERCEGUI_CWIDGETIMP_H
//#include "guceMyGUIOgre_CWidgetImp.h"
//#define GUCEF_GUIDRIVERCEGUI_CWIDGETIMP_H
//#endif /* GUCEF_GUIDRIVERCEGUI_CWIDGETIMP_H ? */
//
//#ifndef GUCEF_GUI_CCOMBOBOX_H
//#include "gucefGUI_CCombobox.h"
//#define GUCEF_GUI_CCOMBOBOX_H
//#endif /* GUCEF_GUI_CCOMBOBOX_H ? */
//
///*-------------------------------------------------------------------------//
////                                                                         //
////      NAMESPACE                                                          //
////                                                                         //
////-------------------------------------------------------------------------*/
//
//namespace GUCEF {
//namespace GUIDRIVERCEGUI {
//
///*-------------------------------------------------------------------------//
////                                                                         //
////      CLASSES                                                            //
////                                                                         //
////-------------------------------------------------------------------------*/
//
//class GUCEF_GUIDRIVERCEGUI_EXPORT_CPP CComboboxImp : public CWidgetImp< GUCEF::GUI::CCombobox >
//{
//    public:
//       
//    CComboboxImp( void );
//    
//    virtual ~CComboboxImp();
//    
//    virtual bool SetText( const CString& text );
//    
//    virtual bool GetText( CString& text ) const;
//    
//    virtual bool SetListItems( const TStringVector& items );
//    
//    virtual bool GetListItems( TStringVector& items ) const;
//    
//    virtual void Hook( CEGUI::Combobox* combobox );   
//    
//    private:
//    
//    CComboboxImp( const CComboboxImp& src );
//    CComboboxImp& operator=( const CComboboxImp& src );
//    
//    private:
//    
//    CEGUI::Combobox* m_combobox;
//};
//
///*-------------------------------------------------------------------------//
////                                                                         //
////      NAMESPACE                                                          //
////                                                                         //
////-------------------------------------------------------------------------*/
//
//}; /* namespace GUIDRIVERCEGUI */
//}; /* namespace GUCEF */
//
///*-------------------------------------------------------------------------*/
//          
//#endif /* GUCEF_GUIDRIVERCEGUI_CCOMBOBOXIMP_H ? */
//
