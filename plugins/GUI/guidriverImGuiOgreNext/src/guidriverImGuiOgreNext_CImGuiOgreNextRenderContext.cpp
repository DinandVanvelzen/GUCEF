/*
 *  guidriverImGuiOgreNext: gucefGUI driver ImGuiOgreNext: Dear ImGui drawn through OgreNext over the 3D scene of an OgreNext window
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

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#include "guidriverImGuiOgreNext_CImGuiOgreNextContext.h"
#include "guidriverImGuiOgreNext_CImGuiOgreNextRenderContext.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERIMGUIOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CImGuiOgreNextContext*
GetOgreNextContext( const GUI::CWidget& widget )
{
    GUI::CGUIContext* context = widget.GetContext();
    if ( GUCEF_NULL == context || CImGuiOgreNextContext::ClassTypeName != context->GetClassTypeName() )
        return GUCEF_NULL;
    return static_cast< CImGuiOgreNextContext* >( context );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CImGuiOgreNextRenderContext::GetImageAlias( const GUI::CWidget& widget )
{GUCEF_TRACE;

    return "ImGuiOgreNext/AppTexture/" + CORE::PointerToString( &widget );
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextRenderContext::SetOgreNextTexture( GUI::CDrawSurface& widget       ,
                                                 Ogre::TextureGpu* texture       ,
                                                 const GUI::CRect& target        )
{GUCEF_TRACE;

    CImGuiOgreNextContext* context = GetOgreNextContext( widget );
    if ( GUCEF_NULL == context || GUCEF_NULL == texture )
        return false;
    const CORE::CString alias = GetImageAlias( widget );
    if ( !context->RegisterOgreNextTexture( alias, texture ) )
        return false;
    widget.Clear();
    widget.DrawImage( alias, target, GUI::CRect( 0, 0, 1, 1 ) );
    widget.Commit();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImGuiOgreNextRenderContext::ClearOgreNextTexture( GUI::CDrawSurface& widget )
{GUCEF_TRACE;

    CImGuiOgreNextContext* context = GetOgreNextContext( widget );
    if ( GUCEF_NULL == context )
        return false;
    widget.Clear();
    widget.Commit();
    return context->UnregisterOgreNextTexture( GetImageAlias( widget ) );
}

/*-------------------------------------------------------------------------*/

Ogre::TextureGpu*
CImGuiOgreNextRenderContext::GetOgreNextTexture( const GUI::CDrawSurface& widget )
{GUCEF_TRACE;

    CImGuiOgreNextContext* context = GetOgreNextContext( widget );
    if ( GUCEF_NULL == context )
        return GUCEF_NULL;
    return context->GetRegisteredOgreNextTexture( GetImageAlias( widget ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERIMGUIOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
