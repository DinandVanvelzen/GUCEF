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

#ifndef GUCEF_VECTORGFX_SAFFINE2D_H
#define GUCEF_VECTORGFX_SAFFINE2D_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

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
 *  A two dimensional affine transform: translation, rotation, scale and shear. A point is transformed as
 *  'x' = a * x + c * y + e' and 'y' = b * x + d * y + f' (the form of SVG matrices).
 */
struct SAffine2D
{
    Float64 a;
    Float64 b;
    Float64 c;
    Float64 d;
    Float64 e;
    Float64 f;

    SAffine2D( void ) : a( 1.0 ), b( 0.0 ), c( 0.0 ), d( 1.0 ), e( 0.0 ), f( 0.0 ) {}

    SAffine2D( Float64 aa, Float64 bb, Float64 cc, Float64 dd, Float64 ee, Float64 ff ) : a( aa ), b( bb ), c( cc ), d( dd ), e( ee ), f( ff ) {}

    static SAffine2D Translation( Float64 tx, Float64 ty ) { return SAffine2D( 1.0, 0.0, 0.0, 1.0, tx, ty ); }

    static SAffine2D Scaling( Float64 sx, Float64 sy ) { return SAffine2D( sx, 0.0, 0.0, sy, 0.0, 0.0 ); }

    /** A rotation by an angle in radians, in the direction of increasing y (clockwise on a screen with y down) */
    static SAffine2D Rotation( Float64 radians ) { const Float64 s = sin( radians ), co = cos( radians ); return SAffine2D( co, s, -s, co, 0.0, 0.0 ); }

    /** The transform that applies 'rhs' first, then this one */
    SAffine2D Multiply( const SAffine2D& rhs ) const
    {
        return SAffine2D( a * rhs.a + c * rhs.b, b * rhs.a + d * rhs.b,
                          a * rhs.c + c * rhs.d, b * rhs.c + d * rhs.d,
                          a * rhs.e + c * rhs.f + e, b * rhs.e + d * rhs.f + f );
    }

    void Apply( Float64 x, Float64 y, Float64& tx, Float64& ty ) const { tx = a * x + c * y + e; ty = b * x + d * y + f; }

    /** Transforms a direction: the translation is left out */
    void ApplyVector( Float64 x, Float64 y, Float64& tx, Float64& ty ) const { tx = a * x + c * y; ty = b * x + d * y; }

    Float64 GetDeterminant( void ) const { return a * d - b * c; }

    /** The inverse transform; false (and the identity) when the transform cannot be inverted */
    bool Invert( SAffine2D& result ) const
    {
        const Float64 det = GetDeterminant();
        if ( det == 0.0 || det != det )
        {
            result = SAffine2D();
            return false;
        }
        const Float64 inv = 1.0 / det;
        result = SAffine2D( d * inv, -b * inv, -c * inv, a * inv, ( c * f - d * e ) * inv, ( b * e - a * f ) * inv );
        return true;
    }

    bool IsIdentity( void ) const { return 1.0 == a && 0.0 == b && 0.0 == c && 1.0 == d && 0.0 == e && 0.0 == f; }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_SAFFINE2D_H ? */
