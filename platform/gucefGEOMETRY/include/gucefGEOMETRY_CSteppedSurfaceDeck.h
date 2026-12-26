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

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACEDECK_H
#define GUCEF_GEOMETRY_CSTEPPEDSURFACEDECK_H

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

/** A deck cell of a CSteppedSurfaceMesh, by its indices in the chunk, with the heights of its walkable corners */
class GUCEF_GEOMETRY_PUBLIC_CPP CSteppedSurfaceDeck
{
    public:

    CSteppedSurfaceDeck( void )
        : m_i( 0 )
        , m_j( 0 )
    {
        for ( UInt32 n=0; n<4; ++n )
            m_height[ n ] = 0.0f;
    }

    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetI( void ) const { return m_i; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetI( UInt32 value ) { m_i = value; }

    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetJ( void ) const { return m_j; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetJ( UInt32 value ) { m_j = value; }

    GUCEF_GEOMETRY_FORCE_INLINE Float32 GetHeight( UInt32 index ) const { return m_height[ index ]; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetHeight( UInt32 index, Float32 value ) { m_height[ index ] = value; }
    GUCEF_GEOMETRY_FORCE_INLINE const Float32* GetHeights( void ) const { return m_height; }

    private:

    UInt32 m_i;
    UInt32 m_j;
    Float32 m_height[ 4 ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACEDECK_H ? */
