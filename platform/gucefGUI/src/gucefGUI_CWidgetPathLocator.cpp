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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#include "gucefGUI_CWidgetPathLocator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWidget*
CWidgetPathLocator::FindInRoot( CWidget* root, const CString& path )
{GUCEF_TRACE;

    if ( GUCEF_NULL == root || path.IsNULLOrEmpty() )
        return GUCEF_NULL;

    const CString rootName = root->GetName();
    if ( rootName == path )
        return root;

    if ( !rootName.IsNULLOrEmpty() )
    {
        const CString prefix = rootName + "/";
        if ( path.Length() > prefix.Length() && path.HasSubstr( prefix, true ) == 0 )
        {
            return root->FindWidget( path.CutChars( prefix.Length(), true, 0 ) );
        }
    }

    return root->FindWidget( path );
}

/*-------------------------------------------------------------------------*/

CWidgetPathLocator::CWidgetPathLocator( void )
    : CIGuiTargetLocator()
    , m_context( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWidgetPathLocator::CWidgetPathLocator( CGUIContext* context )
    : CIGuiTargetLocator()
    , m_context( context )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWidgetPathLocator::~CWidgetPathLocator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CWidgetPathLocator::SetContext( CGUIContext* context )
{GUCEF_TRACE;

    m_context = context;
}

/*-------------------------------------------------------------------------*/

CGUIContext*
CWidgetPathLocator::GetContext( void ) const
{GUCEF_TRACE;

    return m_context;
}

/*-------------------------------------------------------------------------*/

CWidget*
CWidgetPathLocator::ResolveWidget( const CGuiTarget& target ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_context )
        return GUCEF_NULL;

    CString path;
    if ( target.GetKind() == CGuiTarget::TARGETKIND_WIDGET_PATH )
        path = target.GetWidgetPath();
    else if ( target.GetKind() == CGuiTarget::TARGETKIND_LOCATOR_KEY && target.GetScheme() == "widget" )
        path = target.GetKey();
    else
        return GUCEF_NULL;

    if ( path.IsNULLOrEmpty() )
        return GUCEF_NULL;

    CWidget* popup = m_context->GetPopup();
    if ( GUCEF_NULL != popup )
    {
        CWidget* found = FindInRoot( popup, path );
        if ( GUCEF_NULL != found )
            return found;
    }

    const CGUIContext::TWidgetVector& roots = m_context->GetRootWidgets();
    for ( Int32 i = (Int32) roots.size() - 1; i >= 0; --i )
    {
        CWidget* found = FindInRoot( roots[ i ], path );
        if ( GUCEF_NULL != found )
            return found;
    }

    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CWidgetPathLocator::CanLocate( const CORE::CString& scheme ) const
{GUCEF_TRACE;

    return scheme.IsNULLOrEmpty() || scheme == "widget";
}

/*-------------------------------------------------------------------------*/

bool
CWidgetPathLocator::Locate( const CGuiTarget& target, CRect& rectOut, bool& visibleOut ) const
{GUCEF_TRACE;

    visibleOut = false;
    rectOut = CRect();

    CWidget* widget = ResolveWidget( target );
    if ( GUCEF_NULL == widget )
        return false;

    if ( GUCEF_NULL != m_context )
        m_context->FlushChanges();

    rectOut = widget->GetRect();
    visibleOut = widget->IsEffectivelyVisible();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
