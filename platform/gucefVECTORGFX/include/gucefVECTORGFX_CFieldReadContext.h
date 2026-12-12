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

#ifndef GUCEF_VECTORGFX_CFIELDREADCONTEXT_H
#define GUCEF_VECTORGFX_CFIELDREADCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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
 *  Reads the settings of a field node: a number is written out ("2.5"), names a parameter ("$frequency") or is an expression of
 *  parameters ("=-$canyons", "=0.8-$wet"); a vector is a text of such numbers separated by spaces ("0 $latitude 1") or one parameter
 *  that holds such a text ("$stretch"); a list is a text of words separated by spaces or an array of texts.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CFieldReadContext
{
    public:

    explicit CFieldReadContext( const CDrawingParameters& parameters );

    const CDrawingParameters& GetParameters( void ) const;

    /** The text of the attribute with a parameter ("$name") replaced by its value; 'fallback' when the node does not have it */
    CORE::CString Text( const CORE::CDataNode& node, const char* name, const CORE::CString& fallback ) const;

    /** A number; false (and a logged error) when the value is there and is not a number */
    bool Number( const CORE::CDataNode& node, const char* name, Float64 fallback, Float64& value ) const;

    /** A number from a text as above */
    bool NumberFromText( const CORE::CString& text, Float64& value ) const;

    /** A vector of 'count' numbers ("x y z"); 'fallback' is the text used when the node does not have the attribute */
    bool Vector( const CORE::CDataNode& node, const char* name, const char* fallback, UInt32 count, Float64* values ) const;

    /** The words of a list: an attribute with words separated by spaces, or a child with the values of an array */
    bool List( const CORE::CDataNode& node, const char* name, GUCEF::vector< CORE::CString >& words ) const;

    private:

    const CDrawingParameters& m_parameters;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CFIELDREADCONTEXT_H ? */
