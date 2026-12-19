/*
 *  pluginglueOGRE: The frame layout and the view dependent frame blend of an impostor atlas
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CIMPOSTORMATH_H
#define GUCEF_PLUGINGLUE_OGRE_CIMPOSTORMATH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATH_CTVECTOR3D_H
#include "gucefMATH_CTVector3D.h"
#define GUCEF_MATH_CTVECTOR3D_H
#endif /* GUCEF_MATH_CTVECTOR3D_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The engine neutral rules of an impostor: the directions of the frames of the atlas, the frame space, the place of a
 *  frame in the atlas and the blend of the three frames nearest to a view direction. The baker (cooker) and the runtime
 *  (GUCEF_Impostor sub render state, data/GucefImpostor.glsl, a line for line copy of these functions) follow them.
 *  All directions are in the space of the mesh, +Y up; a direction points from the centre of the impostor to the viewer.
 *
 *  - Grid: frame (x, y) of n x n frames sits at the grid point g = ( 2x / (n-1) - 1, 2y / (n-1) - 1 ) of the square
 *    [-1, 1]^2 (n = 1: the single frame at g = (0, 0)); the corner frames lie on the edges of the square.
 *  - Hemi-octahedral mapping (the upper hemisphere, y >= 0): p.x = (g.x + g.y) / 2, p.z = (g.x - g.y) / 2,
 *    p.y = 1 - |p.x| - |p.z|, direction = normalize( p ); the inverse folds y < 0 onto the horizon.
 *    The centre frame of an odd n looks from (0, 1, 0).
 *  - Octahedral mapping (the full sphere): MATH::COctahedralEncoding with its z axis as +Y here: the direction is
 *    ( o.x, o.z, o.y ) of the octahedral direction o of the components ( g.x, g.y ).
 *  - Frame space: right = normalize( (0, 1, 0) x d ), or (1, 0, 0) when that cross product is shorter than 1e-4;
 *    up = d x right. The frame shows the orthographic view along -d of the square centre +- radius * right +- radius * up;
 *    frame coordinate s = 0.5 + dot( p - centre, right ) / (2 radius) and t = 0.5 + dot( p - centre, up ) / (2 radius)
 *    (t = 1 is the top of the frame).
 *  - Atlas: frame (x, y) covers the texture coordinates u in [x / n, (x+1) / n] and v in [y / n, (y+1) / n], v = 0 at the
 *    first row of the image (the top): u = (x + s) / n, v = (y + 1 - t) / n.
 *  - Texels: albedo atlas RGBA = base colour (not premultiplied) and coverage; normal atlas RGB = 0.5 + 0.5 n of the
 *    normal in the space of the mesh, A = 0.5 + 0.5 dot( p - centre, d ) / radius (the depth towards the viewer).
 *  - Blend: the view direction gives the grid point c = (g + 1) / 2 (n - 1) in [0, n-1]^2, its cell (b = min( floor( c ),
 *    n - 2 )) and the fraction f = c - b. Frames and weights: f.x + f.y <= 1: (b) 1 - f.x - f.y, (b + (1,0)) f.x,
 *    (b + (0,1)) f.y; else (b + (1,1)) f.x + f.y - 1, (b + (1,0)) 1 - f.y, (b + (0,1)) 1 - f.x.
 *  - Pixel: the ray of the pixel (a point P on it and its direction r) meets the plane of each of the three frames (through
 *    the centre, normal d_i) at X = P + r dot( centre - P, d_i ) / dot( r, d_i ); X gives (s, t) in that frame; a frame
 *    whose plane the ray does not cross (|dot( r, d_i )| < 1e-6) or whose (s, t) is outside [0, 1]^2 adds nothing.
 *    Each frame is sampled bilinearly in the atlas; coverage a = sum w_i a_i; colour = sum w_i a_i c_i / a (0 when a is 0);
 *    normal = normalize( sum w_i a_i (2 n_i - 1) ) (the view direction when that sum is 0).
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CImpostorMath
{
    public:

    typedef MATH::CTVector3D< Float32 > TVector3;

    enum TMapping
    {
        MAPPING_HEMI_OCTAHEDRAL = 0,
        MAPPING_OCTAHEDRAL      = 1
    };

    /** A sampler of the atlas: the bilinear RGBA (0..1) at the texture coordinates (u, v) */
    typedef void (*TAtlasSampler)( void* user, Float32 u, Float32 v, Float32 rgba[ 4 ] );

    /** The name of a mapping as the data and the scripts write it ("hemiOctahedral", "octahedral") and back */
    static const char* GetMappingName( TMapping mapping );
    static bool ParseMapping( const CORE::CString& name, TMapping& mapping );

    /** The unit direction of the grid point g ([-1, 1]^2) */
    static TVector3 GridToDirection( TMapping mapping, Float32 gx, Float32 gy );

    /** The grid point of a direction (need not be normalised); the zero vector gives (0, 0) */
    static void DirectionToGrid( TMapping mapping, const TVector3& direction, Float32& gx, Float32& gy );

    /** The direction of frame (x, y) of n x n frames */
    static TVector3 FrameDirection( TMapping mapping, UInt32 x, UInt32 y, UInt32 framesPerSide );

    /** The right and up axes of the frame that looks from 'direction' (unit) */
    static void FrameBasis( const TVector3& direction, TVector3& right, TVector3& up );

    /**
     *  The three frames and weights for a view direction (need not be normalised): frame i is (frameX[i], frameY[i]),
     *  the weights add up to 1. One frame per side gives frame (0, 0) three times with weights 1, 0, 0.
     */
    static void SelectFrames( TMapping mapping, UInt32 framesPerSide, const TVector3& viewDirection, UInt32 frameX[ 3 ], UInt32 frameY[ 3 ], Float32 weight[ 3 ] );

    /**
     *  The frame coordinates (s, t) where the ray through 'point' along 'ray' meets the plane of the frame that looks from
     *  'frameDirection'; false when the ray does not cross that plane or the point is outside the frame
     */
    static bool FrameCoordinates( const TVector3& centre, Float32 radius, const TVector3& frameDirection, const TVector3& point,
                                  const TVector3& ray, Float32& s, Float32& t );

    /** The atlas texture coordinates of the frame coordinates (s, t) of frame (x, y) */
    static void AtlasCoordinates( UInt32 framesPerSide, UInt32 x, UInt32 y, Float32 s, Float32 t, Float32& u, Float32& v );

    /**
     *  The pixel of the impostor seen along the ray through 'point' with direction 'ray' (the space of the mesh) by the
     *  blend rule: colour and coverage in 'albedo' (RGBA), and the unit normal in the space of the mesh in 'normal' when
     *  'normalSampler' is not NULL
     */
    static void EvaluateRay( TMapping mapping, UInt32 framesPerSide, const TVector3& centre, Float32 radius, const TVector3& viewDirection,
                             const TVector3& point, const TVector3& ray, TAtlasSampler albedoSampler, void* albedoUser,
                             TAtlasSampler normalSampler, void* normalUser, Float32 albedo[ 4 ], TVector3& normal );

    /**
     *  The half size of the camera facing square through the centre that covers the sphere of 'radius' around it seen from
     *  'distance' away in a perspective view: radius / sqrt( max( 1 - (radius / distance)^2, 1e-4 ) )
     */
    static Float32 BillboardHalfSize( Float32 radius, Float32 distance );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CIMPOSTORMATH_H ? */
