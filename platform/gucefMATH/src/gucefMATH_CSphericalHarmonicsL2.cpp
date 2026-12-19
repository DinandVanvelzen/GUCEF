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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>
#include <string.h>

#ifndef GUCEF_MATH_COMPONENTFUNCTIONS_H
#include "gucefMATH_ComponentFunctions.h"
#define GUCEF_MATH_COMPONENTFUNCTIONS_H
#endif /* GUCEF_MATH_COMPONENTFUNCTIONS_H ? */

#ifndef GUCEF_MATH_CTSPHERICALHARMONICS_H
#include "gucefMATH_CTSphericalHarmonics.h"
#define GUCEF_MATH_CTSPHERICALHARMONICS_H
#endif /* GUCEF_MATH_CTSPHERICALHARMONICS_H ? */

#ifndef GUCEF_MATH_CTSPHERICALHARMONICSROTATION_H
#include "gucefMATH_CTSphericalHarmonicsRotation.h"
#define GUCEF_MATH_CTSPHERICALHARMONICSROTATION_H
#endif /* GUCEF_MATH_CTSPHERICALHARMONICSROTATION_H ? */

#include "gucefMATH_CSphericalHarmonicsL2.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CTSphericalHarmonicsBasis< Float32 > TBasis;
typedef CTSphericalHarmonics< Float32, 2 > TBand2;
typedef CTSphericalHarmonicsRotation< Float32, 2 > TRotation2;

/** The cosine lobe factors A_l / pi of the bands 0, 1 and 2 */
const Float32 IrradianceFactors[ 3 ] = { 1.0f, 2.0f / 3.0f, 0.25f };

/** The band of the coefficient index 0 ... 8 */
const UInt32 BandOfIndex[ 9 ] = { 0, 1, 1, 1, 2, 2, 2, 2, 2 };

/** Normalises (x, y, z) and evaluates the basis; false for a direction of length 0 */
bool
EvaluateOrthonormalBasis( Float32 x, Float32 y, Float32 z, Float32 ( &basis )[ 9 ] )
{GUCEF_TRACE;

    const Float64 length = sqrt( (Float64) x * x + (Float64) y * y + (Float64) z * z );
    if ( !( length > 0.0 ) || length != length )
        return false;
    const Float32 nx = (Float32) ( x / length );
    const Float32 ny = (Float32) ( y / length );
    const Float32 nz = (Float32) ( z / length );
    TBasis::Evaluate( nx, ny, nz, 2, SHNORM_ORTHONORMAL, basis );
    return true;
}

/*-------------------------------------------------------------------------*/

void
PutFloat32LittleEndian( Float32 value, UInt8* out )
{GUCEF_TRACE;

    UInt32 bits = 0;
    memcpy( &bits, &value, sizeof( bits ) );
    out[ 0 ] = (UInt8) ( bits & 0xFF );
    out[ 1 ] = (UInt8) ( ( bits >> 8 ) & 0xFF );
    out[ 2 ] = (UInt8) ( ( bits >> 16 ) & 0xFF );
    out[ 3 ] = (UInt8) ( ( bits >> 24 ) & 0xFF );
}

/*-------------------------------------------------------------------------*/

Float32
GetFloat32LittleEndian( const UInt8* in )
{GUCEF_TRACE;

    const UInt32 bits = (UInt32) in[ 0 ] | ( (UInt32) in[ 1 ] << 8 ) | ( (UInt32) in[ 2 ] << 16 ) | ( (UInt32) in[ 3 ] << 24 );
    Float32 value = 0;
    memcpy( &value, &bits, sizeof( value ) );
    return value;
}

/*-------------------------------------------------------------------------*/

void
MakeAttributeNames( char ( &storage )[ 27 ][ 4 ], const char* ( &names )[ 27 ] )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<27; ++i )
    {
        char* name = storage[ i ];
        name[ 0 ] = 'c';
        if ( i < 10 )
        {
            name[ 1 ] = (char) ( '0' + i );
            name[ 2 ] = '\0';
        }
        else
        {
            name[ 1 ] = (char) ( '0' + i / 10 );
            name[ 2 ] = (char) ( '0' + i % 10 );
            name[ 3 ] = '\0';
        }
        names[ i ] = name;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSphericalHarmonicsL2::CSphericalHarmonicsL2( void )
{GUCEF_TRACE;

    SetZero();
}

/*-------------------------------------------------------------------------*/

void
CSphericalHarmonicsL2::SetZero( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<CoefficientCount; ++i )
        coefficients[ i ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CSphericalHarmonicsL2::AddRadiance( Float32 x, Float32 y, Float32 z, Float32 red, Float32 green, Float32 blue, Float32 weight )
{GUCEF_TRACE;

    Float32 basis[ 9 ];
    if ( !EvaluateOrthonormalBasis( x, y, z, basis ) )
        return false;

    const Float32 radiance[ 3 ] = { red * weight, green * weight, blue * weight };
    for ( UInt32 c=0; c<ChannelCount; ++c )
        for ( UInt32 i=0; i<CoefficientsPerChannel; ++i )
            coefficients[ c * CoefficientsPerChannel + i ] += radiance[ c ] * basis[ i ];
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSphericalHarmonicsL2::EvaluateRadiance( Float32 x, Float32 y, Float32 z, Float32 ( &rgb )[ 3 ] ) const
{GUCEF_TRACE;

    rgb[ 0 ] = rgb[ 1 ] = rgb[ 2 ] = 0.0f;
    Float32 basis[ 9 ];
    if ( !EvaluateOrthonormalBasis( x, y, z, basis ) )
        return;
    for ( UInt32 c=0; c<ChannelCount; ++c )
    {
        Float32 sum = 0.0f;
        for ( UInt32 i=0; i<CoefficientsPerChannel; ++i )
            sum += coefficients[ c * CoefficientsPerChannel + i ] * basis[ i ];
        rgb[ c ] = sum;
    }
}

/*-------------------------------------------------------------------------*/

void
CSphericalHarmonicsL2::EvaluateIrradiance( Float32 x, Float32 y, Float32 z, Float32 ( &rgb )[ 3 ] ) const
{GUCEF_TRACE;

    rgb[ 0 ] = rgb[ 1 ] = rgb[ 2 ] = 0.0f;
    Float32 basis[ 9 ];
    if ( !EvaluateOrthonormalBasis( x, y, z, basis ) )
        return;
    for ( UInt32 c=0; c<ChannelCount; ++c )
    {
        Float32 sum = 0.0f;
        for ( UInt32 i=0; i<CoefficientsPerChannel; ++i )
            sum += coefficients[ c * CoefficientsPerChannel + i ] * basis[ i ] * IrradianceFactors[ BandOfIndex[ i ] ];
        rgb[ c ] = sum;
    }
}

/*-------------------------------------------------------------------------*/

void
CSphericalHarmonicsL2::GetIrradiancePolynomial( Float32 constants[ 7 ][ 4 ] ) const
{GUCEF_TRACE;

    // the factors of the basis functions with those of the cosine lobe. On the unit sphere 3 z z - 1 is all that band 2 has beside the mixed terms
    static const Float32 Band0 = 0.28209479f;
    static const Float32 Band1 = 0.48860251f * 2.0f / 3.0f;
    static const Float32 Band2Mixed = 1.09254843f * 0.25f;
    static const Float32 Band2Axis = 0.31539157f * 0.25f;
    static const Float32 Band2Square = 0.54627422f * 0.25f;
    for ( UInt32 c=0; c<ChannelCount; ++c )
    {
        const Float32* sh = coefficients + c * CoefficientsPerChannel;
        constants[ c ][ 0 ] = sh[ 3 ] * Band1;
        constants[ c ][ 1 ] = sh[ 1 ] * Band1;
        constants[ c ][ 2 ] = sh[ 2 ] * Band1;
        constants[ c ][ 3 ] = sh[ 0 ] * Band0 - sh[ 6 ] * Band2Axis;
        constants[ 3 + c ][ 0 ] = sh[ 4 ] * Band2Mixed;
        constants[ 3 + c ][ 1 ] = sh[ 5 ] * Band2Mixed;
        constants[ 3 + c ][ 2 ] = sh[ 6 ] * Band2Axis * 3.0f;
        constants[ 3 + c ][ 3 ] = sh[ 7 ] * Band2Mixed;
        constants[ 6 ][ c ] = sh[ 8 ] * Band2Square;
    }
    constants[ 6 ][ 3 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
CSphericalHarmonicsL2::ChangeBasis( const CTMatrix3D< Float32 >& matrix )
{GUCEF_TRACE;

    // M M^T has to be the identity
    for ( UInt32 r=0; r<3; ++r )
    {
        for ( UInt32 c=0; c<3; ++c )
        {
            Float32 dot = 0.0f;
            for ( UInt32 k=0; k<3; ++k )
                dot += matrix( r, k ) * matrix( c, k );
            const Float32 expected = r == c ? 1.0f : 0.0f;
            const Float32 difference = dot - expected;
            if ( !( difference < 1e-3f && difference > -1e-3f ) )
                return false;
        }
    }

    const bool isMirroring = matrix.GetDeterminant() < 0.0f;
    CTMatrix3D< Float32 > rotation;
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 c=0; c<3; ++c )
            rotation( r, c ) = isMirroring ? -matrix( r, c ) : matrix( r, c );

    const TRotation2 rotationOfBands( rotation );
    for ( UInt32 c=0; c<ChannelCount; ++c )
    {
        TBand2 in;
        for ( UInt32 i=0; i<CoefficientsPerChannel; ++i )
            in.coefficients[ i ] = coefficients[ c * CoefficientsPerChannel + i ];
        TBand2 out;
        rotationOfBands.Apply( in, out );
        for ( UInt32 i=0; i<CoefficientsPerChannel; ++i )
        {
            // the point reflection negates the odd bands
            const bool isOddBand = 1 == BandOfIndex[ i ];
            coefficients[ c * CoefficientsPerChannel + i ] = isMirroring && isOddBand ? -out.coefficients[ i ] : out.coefficients[ i ];
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSphericalHarmonicsL2::ChangeBasis( const Float32 ( &rowMajor )[ 9 ] )
{GUCEF_TRACE;

    CTMatrix3D< Float32 > matrix;
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 c=0; c<3; ++c )
            matrix( r, c ) = rowMajor[ r * 3 + c ];
    return ChangeBasis( matrix );
}

/*-------------------------------------------------------------------------*/

void
CSphericalHarmonicsL2::Add( const CSphericalHarmonicsL2& other )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<CoefficientCount; ++i )
        coefficients[ i ] += other.coefficients[ i ];
}

/*-------------------------------------------------------------------------*/

void
CSphericalHarmonicsL2::Scale( Float32 factor )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<CoefficientCount; ++i )
        coefficients[ i ] *= factor;
}

/*-------------------------------------------------------------------------*/

bool
CSphericalHarmonicsL2::Equals( const CSphericalHarmonicsL2& other, Float32 absolute, Float32 relative ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<CoefficientCount; ++i )
    {
        const Float32 a = coefficients[ i ];
        const Float32 b = other.coefficients[ i ];
        const Float32 magnitude = fabsf( a ) > fabsf( b ) ? fabsf( a ) : fabsf( b );
        const Float32 tolerance = absolute > relative * magnitude ? absolute : relative * magnitude;
        if ( !( fabsf( a - b ) <= tolerance ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSphericalHarmonicsL2::Serialize( CORE::CDataNode& node, const CORE::CDataNodeSerializableSettings& /*settings*/ ) const
{GUCEF_TRACE;

    char storage[ 27 ][ 4 ];
    const char* names[ 27 ];
    MakeAttributeNames( storage, names );
    return SerializeComponents( node, names, coefficients );
}

/*-------------------------------------------------------------------------*/

bool
CSphericalHarmonicsL2::Deserialize( const CORE::CDataNode& node, const CORE::CDataNodeSerializableSettings& /*settings*/ )
{GUCEF_TRACE;

    char storage[ 27 ][ 4 ];
    const char* names[ 27 ];
    MakeAttributeNames( storage, names );
    return DeserializeComponents( node, names, coefficients );
}

/*-------------------------------------------------------------------------*/

void
CSphericalHarmonicsL2::ToBytes( UInt8 ( &out )[ 108 ] ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<CoefficientCount; ++i )
        PutFloat32LittleEndian( coefficients[ i ], out + i * 4 );
}

/*-------------------------------------------------------------------------*/

void
CSphericalHarmonicsL2::FromBytes( const UInt8 ( &in )[ 108 ] )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<CoefficientCount; ++i )
        coefficients[ i ] = GetFloat32LittleEndian( in + i * 4 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace MATH */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
