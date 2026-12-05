/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#ifndef GUCEF_VECTORGFX_CDRAWINGVALUE_H
#define GUCEF_VECTORGFX_CDRAWINGVALUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#include "gucefVECTORGFX_CDrawingParameters.h"
#define GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#endif /* GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H ? */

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


/**
 *  A value in a drawing that is either written out ("12.5", "#1ec8e1") or taken from a named parameter ("$caption", "$state-colour").
 *  The same drawing then serves all states of a button and all captions.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CDrawingValue
{
    public:

    /** An empty value */
    CDrawingValue( void );

    /** From the text of a file: a text that starts with a '$' (and has a name behind it) is a parameter */
    explicit CDrawingValue( const CORE::CString& text );

    static CDrawingValue FromNumber( Float64 number );

    static CDrawingValue FromColour( const SRgba8& colour );

    static CDrawingValue FromParameter( const CORE::CString& name );

    bool IsEmpty( void ) const;

    bool IsParameter( void ) const;

    /** The text itself, or the name of the parameter (without the '$') */
    const CORE::CString& GetText( void ) const;

    /** The text as written in a file: "$name" for a parameter */
    CORE::CString ToString( void ) const;

    bool operator==( const CDrawingValue& other ) const;

    /** The text of the value; false when it is a parameter that the set does not have */
    bool ResolveText( const CDrawingParameters& parameters, CORE::CString& text ) const;

    /** The number; 'fallback' for an empty value, a missing parameter or text that is not a number */
    Float64 ResolveNumber( const CDrawingParameters& parameters, Float64 fallback ) const;

    /** The colour; false for an empty value, a missing parameter or text that is not a colour */
    bool ResolveColour( const CDrawingParameters& parameters, SRgba8& colour ) const;

    /** "#rgb", "#rgba", "#rrggbb" and "#rrggbbaa", and the word "transparent" */
    static bool ParseColour( const CORE::CString& text, SRgba8& colour );

    /** "#rrggbb", with the alpha ("#rrggbbaa") when it is not 255 */
    static CORE::CString FormatColour( const SRgba8& colour );

    private:

    bool m_isParameter;
    CORE::CString m_text;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CDRAWINGVALUE_H ? */
