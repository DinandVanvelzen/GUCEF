/*
 *  gucefGEOMETRY: GUCEF module providing geometry: shapes, spaces and spatial queries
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

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACECELLINDEX_H
#define GUCEF_GEOMETRY_CSTEPPEDSURFACECELLINDEX_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GEOMETRY_MACROS_H
#include "gucefGEOMETRY_macros.h"
#define GUCEF_GEOMETRY_MACROS_H
#endif /* GUCEF_GEOMETRY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GEOMETRY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A cell of a CSteppedSurfaceShape by its indices */
class GUCEF_GEOMETRY_PUBLIC_CPP CSteppedSurfaceCellIndex
{
    public:

    CSteppedSurfaceCellIndex( void )
        : m_i( 0 )
        , m_j( 0 )
    {
    }

    CSteppedSurfaceCellIndex( Int32 i, Int32 j )
        : m_i( i )
        , m_j( j )
    {
    }

    GUCEF_GEOMETRY_FORCE_INLINE Int32 GetI( void ) const { return m_i; }
    GUCEF_GEOMETRY_FORCE_INLINE Int32 GetJ( void ) const { return m_j; }

    GUCEF_GEOMETRY_FORCE_INLINE void Set( Int32 i, Int32 j )
    {
        m_i = i;
        m_j = j;
    }

    private:

    Int32 m_i;
    Int32 m_j;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACECELLINDEX_H ? */
