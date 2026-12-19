/*
 *  gucefLIGHTBAKE: GUCEF module providing baked lighting: UV atlas generation, path traced lightmaps, light probes and reflection probes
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


#ifndef GUCEF_LIGHTBAKE_CBAKEHIT_H
#define GUCEF_LIGHTBAKE_CBAKEHIT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_LIGHTBAKE_MACROS_H
#include "gucefLIGHTBAKE_macros.h"
#define GUCEF_LIGHTBAKE_MACROS_H
#endif /* GUCEF_LIGHTBAKE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The surface point a ray found in the bake geometry. The normals face against the ray.
 */
class GUCEF_LIGHTBAKE_PUBLIC_CPP CBakeHit
{
    public:

    CBakeHit( void )
        : m_triangle( 0 ), m_meshIndex( 0 ), m_materialIndex( 0 ), m_distance( 0.0f )
        , m_position(), m_geometricNormal(), m_shadingNormal(), m_surfaceUv(), m_isFrontFace( true ) {}

    void Set( UInt32 triangle, UInt32 meshIndex, UInt32 materialIndex, Float32 distance, const TVector3& position,
              const TVector3& geometricNormal, const TVector3& shadingNormal, const TVector2& surfaceUv, bool isFrontFace )
    {
        m_triangle = triangle; m_meshIndex = meshIndex; m_materialIndex = materialIndex; m_distance = distance;
        m_position = position; m_geometricNormal = geometricNormal; m_shadingNormal = shadingNormal;
        m_surfaceUv = surfaceUv; m_isFrontFace = isFrontFace;
    }

    /** The triangle in the order of the bake geometry */
    UInt32 GetTriangle( void ) const                                        { return m_triangle; }
    UInt32 GetMeshIndex( void ) const                                       { return m_meshIndex; }
    UInt32 GetMaterialIndex( void ) const                                   { return m_materialIndex; }
    Float32 GetDistance( void ) const                                       { return m_distance; }
    const TVector3& GetPosition( void ) const                               { return m_position; }
    const TVector3& GetGeometricNormal( void ) const                        { return m_geometricNormal; }
    const TVector3& GetShadingNormal( void ) const                          { return m_shadingNormal; }
    const TVector2& GetSurfaceUv( void ) const                              { return m_surfaceUv; }

    /** True when the ray hit the side the counter clockwise winding faces */
    bool IsFrontFace( void ) const                                          { return m_isFrontFace; }

    private:

    UInt32 m_triangle;
    UInt32 m_meshIndex;
    UInt32 m_materialIndex;
    Float32 m_distance;
    TVector3 m_position;
    TVector3 m_geometricNormal;
    TVector3 m_shadingNormal;
    TVector2 m_surfaceUv;
    bool m_isFrontFace;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_LIGHTBAKE_CBAKEHIT_H ? */
