/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_CWIDGETPATHLOCATOR_H
#define GUCEF_GUI_CWIDGETPATHLOCATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CIGUITARGETLOCATOR_H
#include "gucefGUI_CIGuiTargetLocator.h"
#define GUCEF_GUI_CIGUITARGETLOCATOR_H
#endif /* GUCEF_GUI_CIGUITARGETLOCATOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CGUIContext;
class CWidget;

/**
 *  Default locator resolving widget path targets (and "widget:" locator keys)
 *  against the roots and popup of a CGUIContext.
 */
class GUCEF_GUI_PUBLIC_CPP CWidgetPathLocator : public CIGuiTargetLocator
{
    public:

    CWidgetPathLocator( void );

    explicit CWidgetPathLocator( CGUIContext* context );

    virtual ~CWidgetPathLocator();

    void SetContext( CGUIContext* context );

    CGUIContext* GetContext( void ) const;

    CWidget* ResolveWidget( const CGuiTarget& target ) const;

    virtual bool CanLocate( const CORE::CString& scheme ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Locate( const CGuiTarget& target, CRect& rectOut, bool& visibleOut ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    static CWidget* FindInRoot( CWidget* root, const CString& path );

    CGUIContext* m_context;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CWIDGETPATHLOCATOR_H ? */
