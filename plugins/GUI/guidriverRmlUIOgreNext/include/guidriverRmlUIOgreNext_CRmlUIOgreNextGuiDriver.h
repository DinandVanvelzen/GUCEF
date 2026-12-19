/*
 *  guidriverRmlUIOgreNext: gucefGUI driver drawing RmlUi through OgreNext, over the 3D scene of an OgreNext window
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

#ifndef GUIDRIVERRMLUIOGRENEXT_CRMLUIOGRENEXTGUIDRIVER_H
#define GUIDRIVERRMLUIOGRENEXT_CRMLUIOGRENEXTGUIDRIVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "guidriverRmlUI_CRmlUIDriver.h"

#ifndef GUIDRIVERRMLUIOGRENEXT_MACROS_H
#include "guidriverRmlUIOgreNext_macros.h"
#define GUIDRIVERRMLUIOGRENEXT_MACROS_H
#endif /* GUIDRIVERRMLUIOGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUIDRIVERRMLUIOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The GUI driver "RmlUiOgreNext": contexts of RmlUi in the windows of the window backend OgreNext. The name the driver
 *  gives to layouts (GetDriverName()) is "RmlUi", as the drivers of RmlUi of the other renderers. RmlUi itself is
 *  started and stopped by guidriverRmlUI, which counts its users: the drivers of the Ogre 1.x line and of OgreNext in
 *  one process share one RmlUi, and each context draws through the render interface of its own line.
 */
class GUIDRIVERRMLUIOGRENEXT_PUBLIC_CPP CRmlUIOgreNextGuiDriver : public guidriverRmlUI::CRmlUIDriver
{
    public:

    /** "RmlUiOgreNext" */
    static const char* RegistrationName;

    CRmlUIOgreNextGuiDriver( void );

    virtual ~CRmlUIOgreNextGuiDriver();

    /** Only windows of the window backend OgreNext get a context; a window of another backend, or none, gives a NULL pointer */
    virtual GUI::TGuiContextPtr CreateGUIContext( GUI::TWindowContextPtr windowContext ) GUCEF_VIRTUAL_OVERRIDE;

    /** Those of RmlUi, and CaptureFrame */
    virtual TStringSet GetCapabilities( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** "Renderer": OgreNext and its render system, after the first context */
    virtual CORE::CString GetDriverProperty( const CORE::CString& propertyName ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CRmlUIOgreNextGuiDriver( const CRmlUIOgreNextGuiDriver& src );              /**< not implemented */
    CRmlUIOgreNextGuiDriver& operator=( const CRmlUIOgreNextGuiDriver& src );   /**< not implemented */

    private:

    CORE::CString m_rendererDescription;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUIDRIVERRMLUIOGRENEXT */
}; /* namespace GUCEF */


#endif /* GUIDRIVERRMLUIOGRENEXT_CRMLUIOGRENEXTGUIDRIVER_H ? */
