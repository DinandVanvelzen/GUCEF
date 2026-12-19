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

#ifndef GUIDRIVERIMGUIOGRENEXT_CIMGUIOGRENEXTDRIVER_H
#define GUIDRIVERIMGUIOGRENEXT_CIMGUIOGRENEXTDRIVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUIDRIVERIMGUI_CIMGUIDRIVER_H
#include "guidriverImGui_CImGuiDriver.h"
#define GUIDRIVERIMGUI_CIMGUIDRIVER_H
#endif /* GUIDRIVERIMGUI_CIMGUIDRIVER_H ? */

#ifndef GUIDRIVERIMGUIOGRENEXT_MACROS_H
#include "guidriverImGuiOgreNext_macros.h"
#define GUIDRIVERIMGUIOGRENEXT_MACROS_H
#endif /* GUIDRIVERIMGUIOGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERIMGUIOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The GUI driver "ImGuiOgreNext": Dear ImGui drawn through OgreNext, as overlays of the windows of the window backend
 *  OgreNext (guidriverOgreNext), over the 3D scene. A window of another window backend is refused with an error log entry.
 *  Property "Renderer": the render system of OgreNext.
 */
class GUIDRIVERIMGUIOGRENEXT_PUBLIC_CPP CImGuiOgreNextDriver : public GUIDRIVERIMGUI::CImGuiDriver
{
    public:

    /** The name the driver registers under and reports: "ImGuiOgreNext" */
    static const char* RegistrationName;

    CImGuiOgreNextDriver( void );

    virtual ~CImGuiOgreNextDriver();

    virtual GUI::TGuiContextPtr CreateGUIContext( GUI::TWindowContextPtr windowContext ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetDriverName( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetDriverProperty( const CORE::CString& propertyName ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CImGuiOgreNextDriver( const CImGuiOgreNextDriver& src );
    CImGuiOgreNextDriver& operator=( const CImGuiOgreNextDriver& src );

    private:

    CORE::CString m_rendererDescription;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERIMGUIOGRENEXT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUIDRIVERIMGUIOGRENEXT_CIMGUIOGRENEXTDRIVER_H ? */
