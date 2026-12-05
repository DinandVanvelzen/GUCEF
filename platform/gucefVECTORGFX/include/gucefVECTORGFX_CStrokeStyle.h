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

#ifndef GUCEF_VECTORGFX_CSTROKESTYLE_H
#define GUCEF_VECTORGFX_CSTROKESTYLE_H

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
 *  How a path is stroked: the width, how corners and ends look, and an optional dash pattern.
 *  Lengths are in the units of the path that is stroked.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CStrokeStyle
{
    public:

    CStrokeStyle( void );

    ~CStrokeStyle();

    void SetWidth( Float64 width );
    Float64 GetWidth( void ) const;

    void SetJoin( TJoinStyle join );
    TJoinStyle GetJoin( void ) const;

    /** The longest miter, as a multiple of half the width, that is drawn; a longer one is bevelled. At least 1 (the default is 4) */
    void SetMiterLimit( Float64 limit );
    Float64 GetMiterLimit( void ) const;

    void SetCap( TCapStyle cap );
    TCapStyle GetCap( void ) const;

    /**
     *  The dash pattern: lengths of a dash, a gap, a dash, ... (an odd number of values is repeated, as in SVG). Values may not be
     *  negative and must not all be 0; an invalid pattern gives a solid line. The offset is how far into the pattern the path starts.
     */
    void SetDashes( const Float64* lengths, UInt32 count, Float64 offset = 0.0 );
    void ClearDashes( void );
    bool IsDashed( void ) const;
    const GUCEF::vector< Float64 >& GetDashes( void ) const;
    Float64 GetDashOffset( void ) const;

    private:

    Float64 m_width;
    TJoinStyle m_join;
    Float64 m_miterLimit;
    TCapStyle m_cap;
    GUCEF::vector< Float64 > m_dashes;
    Float64 m_dashOffset;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSTROKESTYLE_H ? */
