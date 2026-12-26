/*
 *  gucefVECTORGFX: edits texts in place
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

#ifndef GUCEF_VECTORGFX_CBOARDTEXTTOOL_H
#define GUCEF_VECTORGFX_CBOARDTEXTTOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_VECTORGFX_CIBOARDTOOL_H
#include "gucefVECTORGFX_CIBoardTool.h"
#define GUCEF_VECTORGFX_CIBOARDTOOL_H
#endif /* GUCEF_VECTORGFX_CIBOARDTOOL_H ? */

#ifndef GUCEF_VECTORGFX_CSCENERECT_H
#include "gucefVECTORGFX_CSceneRect.h"
#define GUCEF_VECTORGFX_CSCENERECT_H
#endif /* GUCEF_VECTORGFX_CSCENERECT_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CBoardController;
class CBoardInputEvent;

/*-------------------------------------------------------------------------*/

/** Starts the editing of a title, a text or a value of an attachment; the view shows the text field. */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardTextTool : public CIBoardTool
{
    public:

    static const CORE::CString ToolId;

    CBoardTextTool( void );

    virtual ~CBoardTextTool() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetId( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnEvent( CBoardController& controller, const CBoardInputEvent& event ) GUCEF_VIRTUAL_OVERRIDE;

    /** False when the element does not allow it. The property ConnectionOrder is edited as its number */
    bool Begin( CBoardController& controller, UInt64 elementId, const CORE::CString& property );

    /** What a double click edits: the title, or for one that shows no title of its own its first text */
    bool BeginDefault( CBoardController& controller, UInt64 elementId );

    bool IsEditing( void ) const;
    UInt64 GetElementId( void ) const;
    const CORE::CString& GetProperty( void ) const;

    /** The text to start with */
    const CORE::CString& GetText( void ) const;
    void SetText( const CORE::CString& text );

    /** Rises when another editing starts or ends */
    UInt32 GetSession( void ) const;

    /** Where the text field belongs, in the scene */
    bool GetEditRect( const CBoardController& controller, CSceneRect& rect ) const;

    /** Proposes the text as the value. False, with the editing going on, for a text that is no value of the property */
    bool Commit( CBoardController& controller, const CORE::CString& text );
    void Cancel( void );

    private:

    UInt64 m_elementId;
    CORE::CString m_property;
    CORE::CString m_text;
    UInt32 m_session;

    CBoardTextTool( const CBoardTextTool& src );              /**< not implemented */
    CBoardTextTool& operator=( const CBoardTextTool& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDTEXTTOOL_H ? */
