/*
 *  gucefVECTORGFX: the place that a layout gives an element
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

#ifndef GUCEF_VECTORGFX_CBOARDLAYOUTPOSITION_H
#define GUCEF_VECTORGFX_CBOARDLAYOUTPOSITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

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

/** the place that a layout gives an element */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardLayoutPosition
{
    public:

    CBoardLayoutPosition( void );

    UInt64 GetElementId( void ) const { return m_elementId; }
    void SetElementId( UInt64 value ) { m_elementId = value; }

    Float64 GetX( void ) const { return m_x; }
    void SetX( Float64 value ) { m_x = value; }

    Float64 GetY( void ) const { return m_y; }
    void SetY( Float64 value ) { m_y = value; }

    private:

    UInt64 m_elementId;
    Float64 m_x;
    Float64 m_y;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CBoardLayoutPosition > TBoardLayoutPositionVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDLAYOUTPOSITION_H ? */
