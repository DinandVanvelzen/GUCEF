/*
 *  guidriverRmlUI: GUI backend using RmlUi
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

#ifndef GUCEF_GUIDRIVERRMLUI_CRMLUIEFFECTDRAW_H
#define GUCEF_GUIDRIVERRMLUI_CRMLUIEFFECTDRAW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CEFFECTPARAMETERS_H
#include "gucefGUI_CEffectParameters.h"
#define GUCEF_GUI_CEFFECTPARAMETERS_H
#endif /* GUCEF_GUI_CEFFECTPARAMETERS_H ? */

#ifndef GUCEF_guidriverRmlUI_MACROS_H
#include "guidriverRmlUI_macros.h"
#define GUCEF_guidriverRmlUI_MACROS_H
#endif /* GUCEF_guidriverRmlUI_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI { class CGUIContext; }
namespace guidriverRmlUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  How a GUI effect (GUI::CGuiEffect) travels through RmlUi to the render interface of a driver: the widget element compiles
 *  an RmlUi shader of the name RmlUIEffectShaderName with one parameter, RmlUIEffectDrawParameter, a pointer to one of these.
 *  The render interface reads the record in CompileShader() and keeps its own copy, which is the compiled shader; the one given need not outlive that call.
 *  RmlUi itself is not changed: it passes the name and the pointer along. A render interface that does not know the name
 *  returns no shader, and the element then draws nothing for the effect.
 *
 *  The geometry of the draw is a quad (possibly cut by the clip) whose texture coordinates are the uv of the effect: 0..1 over
 *  the whole rectangle of the command. The colour of the vertices is the tint, premultiplied (its alpha is the opacity).
 */
class GUCEF_guidriverRmlUI_PUBLIC_CPP CRmlUIEffectDraw
{
    public:

    CRmlUIEffectDraw( void );

    /** The context the effect and its textures are registered with */
    void SetContext( GUI::CGUIContext* context );

    GUI::CGUIContext* GetContext( void ) const;

    /** The name of the effect */
    void SetEffect( const CORE::CString& effect );

    const CORE::CString& GetEffect( void ) const;

    /** Its textures and numbers */
    void SetParameters( const GUI::CEffectParameters& parameters );

    const GUI::CEffectParameters& GetParameters( void ) const;

    /** gucef_Size: the size of the rectangle in pixels of the frame */
    void SetWidth( Float32 width );

    Float32 GetWidth( void ) const;

    void SetHeight( Float32 height );

    Float32 GetHeight( void ) const;

    /** gucef_Scale: the render scale */
    void SetScale( Float32 scale );

    Float32 GetScale( void ) const;

    private:

    GUI::CGUIContext* m_context;
    CORE::CString m_effect;
    GUI::CEffectParameters m_parameters;
    Float32 m_width;
    Float32 m_height;
    Float32 m_scale;
};

/*-------------------------------------------------------------------------*/

/** The name of the RmlUi shader that draws a GUI effect */
static const char* const RmlUIEffectShaderName = "gucef-effect";

/** The parameter of that shader that points to the CRmlUIEffectDraw */
static const char* const RmlUIEffectDrawParameter = "gucef-effect-draw";

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace guidriverRmlUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUIDRIVERRMLUI_CRMLUIEFFECTDRAW_H ? */
