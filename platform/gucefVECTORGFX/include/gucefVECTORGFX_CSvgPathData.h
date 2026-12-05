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

#ifndef GUCEF_VECTORGFX_CSVGPATHDATA_H
#define GUCEF_VECTORGFX_CSVGPATHDATA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CSHAPEPATH_H
#include "gucefVECTORGFX_CShapePath.h"
#define GUCEF_VECTORGFX_CSHAPEPATH_H
#endif /* GUCEF_VECTORGFX_CSHAPEPATH_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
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

/**
 *  Reads and writes the path data notation of SVG (the 'd' of a path: "M 10 10 L 20 10 h 5 C ... Z").
 *
 *  - Reading takes all commands (M L H V C S Q T A Z, in capitals for absolute and lower case for relative coordinates), implicit
 *    repeats of a command, numbers with or without separators ("1-2", "1.5.5", "1e-3") and arc flags without a separator.
 *    Everything is turned into the commands of CShapePath (arcs are cut into cubics).
 *  - On an error the path keeps everything that was read before it (as SVG asks for) and the call returns false.
 *  - Writing gives absolute commands only and rounds to the number of decimals asked for, with the decimal point always a '.'.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CSvgPathData
{
    public:

    /** Appends the path described by the text to 'path'. 'length' is the number of bytes of 'text' */
    static bool Parse( const char* text, UInt32 length, CShapePath& path );

    static bool Parse( const CORE::CString& text, CShapePath& path );

    /** The notation of the path, with 'decimals' digits behind the point at most (trailing zeros are left out) */
    static CORE::CString Write( const CShapePath& path, UInt32 decimals = 3 );

    /** Formats a number as Write() does */
    static CORE::CString FormatNumber( Float64 value, UInt32 decimals = 3 );

    /** Reads a number in the notation of path data; the whole text must be the number (spaces around it are fine) */
    static bool ParseNumber( const CORE::CString& text, Float64& value );

    /** Reads numbers separated by spaces and or commas, appending them to 'values'; false when something else is in the text */
    static bool ParseNumberList( const CORE::CString& text, GUCEF::vector< Float64 >& values );

    private:

    CSvgPathData( void );
    ~CSvgPathData();
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSVGPATHDATA_H ? */
