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

#ifndef GUCEF_GEOMETRY_CSTEPPEDSURFACELIQUIDRANGE_H
#define GUCEF_GEOMETRY_CSTEPPEDSURFACELIQUIDRANGE_H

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

/** The triangles of one type of liquid in the liquid mesh of a CSteppedSurfaceMesh */
class GUCEF_GEOMETRY_PUBLIC_CPP CSteppedSurfaceLiquidRange
{
    public:

    CSteppedSurfaceLiquidRange( void )
        : m_firstIndex( 0 )
        , m_indexCount( 0 )
        , m_liquidType( 0 )
    {
    }

    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetFirstIndex( void ) const { return m_firstIndex; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetFirstIndex( UInt32 value ) { m_firstIndex = value; }

    GUCEF_GEOMETRY_FORCE_INLINE UInt32 GetIndexCount( void ) const { return m_indexCount; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetIndexCount( UInt32 value ) { m_indexCount = value; }

    GUCEF_GEOMETRY_FORCE_INLINE UInt8 GetLiquidType( void ) const { return m_liquidType; }
    GUCEF_GEOMETRY_FORCE_INLINE void SetLiquidType( UInt8 value ) { m_liquidType = value; }

    private:

    UInt32 m_firstIndex;
    UInt32 m_indexCount;
    UInt8 m_liquidType;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GEOMETRY */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GEOMETRY_CSTEPPEDSURFACELIQUIDRANGE_H ? */
