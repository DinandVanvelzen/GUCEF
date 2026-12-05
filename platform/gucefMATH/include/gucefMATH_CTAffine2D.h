/*
 *  gucefMATH: GUCEF module providing math: scalar, vector, matrix and numeric classes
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

#ifndef GUCEF_MATH_CTAFFINE2D_H
#define GUCEF_MATH_CTAFFINE2D_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTNUMERICTRAITS_H
#include "gucefMATH_CTNumericTraits.h"
#define GUCEF_MATH_CTNUMERICTRAITS_H
#endif /* GUCEF_MATH_CTNUMERICTRAITS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A two dimensional affine transform: translation, rotation, scale and shear. A point is transformed as
 *  x' = a * x + c * y + e and y' = b * x + d * y + f (the form of SVG matrices). Unlike CTTransform2D it can express
 *  shear and any chain of non uniform scales and rotations exactly.
 *
 *  Kind: T needs a division and transcendentals (floats and fixed point).
 */
template < typename T >
class CTAffine2D
{
    public:

    typedef T TValue;
    typedef CTNumericTraits< T > TTraits;

    T a;
    T b;
    T c;
    T d;
    T e;
    T f;

    CTAffine2D( void )
        : a( TTraits::One() ), b( TTraits::Zero() ), c( TTraits::Zero() ), d( TTraits::One() ), e( TTraits::Zero() ), f( TTraits::Zero() )
    {
    }

    CTAffine2D( const T& aa, const T& bb, const T& cc, const T& dd, const T& ee, const T& ff )
        : a( aa ), b( bb ), c( cc ), d( dd ), e( ee ), f( ff )
    {
    }

    static CTAffine2D Translation( const T& tx, const T& ty )
    {
        return CTAffine2D( TTraits::One(), TTraits::Zero(), TTraits::Zero(), TTraits::One(), tx, ty );
    }

    static CTAffine2D Scaling( const T& sx, const T& sy )
    {
        return CTAffine2D( sx, TTraits::Zero(), TTraits::Zero(), sy, TTraits::Zero(), TTraits::Zero() );
    }

    /** A rotation by an angle in radians, in the direction of increasing y (clockwise on a screen with y down) */
    static CTAffine2D Rotation( const T& radians )
    {
        const T sine = TTraits::Sin( radians );
        const T cosine = TTraits::Cos( radians );
        return CTAffine2D( cosine, sine, -sine, cosine, TTraits::Zero(), TTraits::Zero() );
    }

    /** The transform that applies 'rhs' first, then this one */
    CTAffine2D Multiply( const CTAffine2D& rhs ) const
    {
        return CTAffine2D( a * rhs.a + c * rhs.b, b * rhs.a + d * rhs.b,
                           a * rhs.c + c * rhs.d, b * rhs.c + d * rhs.d,
                           a * rhs.e + c * rhs.f + e, b * rhs.e + d * rhs.f + f );
    }

    /** Transforms a point */
    void Apply( const T& x, const T& y, T& tx, T& ty ) const
    {
        tx = a * x + c * y + e;
        ty = b * x + d * y + f;
    }

    /** Transforms a direction: the translation is left out */
    void ApplyVector( const T& x, const T& y, T& tx, T& ty ) const
    {
        tx = a * x + c * y;
        ty = b * x + d * y;
    }

    T GetDeterminant( void ) const { return a * d - b * c; }

    /** The inverse transform; false, with the identity as result, when the transform cannot be inverted */
    bool Invert( CTAffine2D& result ) const
    {
        const T determinant = GetDeterminant();
        // a determinant that is not a number does not equal itself
        if ( determinant == TTraits::Zero() || !( determinant == determinant ) )
        {
            result = CTAffine2D();
            return false;
        }
        const T inverse = TTraits::One() / determinant;
        result = CTAffine2D( d * inverse, -b * inverse, -c * inverse, a * inverse, ( c * f - d * e ) * inverse, ( b * e - a * f ) * inverse );
        return true;
    }

    bool IsIdentity( void ) const
    {
        return TTraits::One() == a && TTraits::Zero() == b && TTraits::Zero() == c && TTraits::One() == d &&
               TTraits::Zero() == e && TTraits::Zero() == f;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATH_CTAFFINE2D_H ? */
