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


/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#include "gucefLIGHTBAKE_CLightmapDenoiser.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LIGHTBAKE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLightmapDenoiser::CLightmapDenoiser( void )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

void
CLightmapDenoiser::Denoise( CLightmapPage& page, UInt32 iterations, Float32 texelSize ) const
{GUCEF_TRACE;

    // the B3 spline kernel of the a-trous wavelet transform
    static const Float32 kernel[ 5 ] = { 1.0f / 16.0f, 1.0f / 4.0f, 3.0f / 8.0f, 1.0f / 4.0f, 1.0f / 16.0f };

    const Int32 width = (Int32) page.GetWidth();
    const Int32 height = (Int32) page.GetHeight();
    GUCEF::vector< TVector3 > source( page.GetTexelCount() );
    GUCEF::vector< TVector3 > target( page.GetTexelCount() );
    for ( UInt32 t=0; t<page.GetTexelCount(); ++t )
        source[ t ] = page.GetRadiance( t );

    for ( UInt32 pass=0; pass<iterations; ++pass )
    {
        const Int32 step = (Int32) 1 << pass;
        const Float32 sigmaPosition = 2.0f * texelSize * (Float32) step;
        const Float32 inverseTwoSigmaSquared = 1.0f / ( 2.0f * sigmaPosition * sigmaPosition );

        for ( Int32 y=0; y<height; ++y )
        {
            for ( Int32 x=0; x<width; ++x )
            {
                const UInt32 centre = (UInt32) ( y * width + x );
                if ( !page.IsCovered( centre ) )
                {
                    target[ centre ] = source[ centre ];
                    continue;
                }
                const TVector3 centrePosition = page.GetPosition( centre );
                const TVector3 centreNormal = page.GetNormal( centre );

                TVector3 sum( 0.0f, 0.0f, 0.0f );
                Float32 weightSum = 0.0f;
                for ( Int32 dy=-2; dy<=2; ++dy )
                {
                    const Int32 ny = y + dy * step;
                    if ( ny < 0 || ny >= height )
                        continue;
                    for ( Int32 dx=-2; dx<=2; ++dx )
                    {
                        const Int32 nx = x + dx * step;
                        if ( nx < 0 || nx >= width )
                            continue;
                        const UInt32 neighbour = (UInt32) ( ny * width + nx );
                        if ( !page.IsCovered( neighbour ) )
                            continue;

                        const TVector3 delta = page.GetPosition( neighbour ) - centrePosition;
                        const Float32 positionWeight = expf( -delta.GetSquaredLength() * inverseTwoSigmaSquared );
                        Float32 cosine = page.GetNormal( neighbour ).Dot( centreNormal );
                        if ( cosine < 0.0f )
                            cosine = 0.0f;
                        const Float32 normalWeight = cosine * cosine * cosine * cosine * cosine * cosine * cosine * cosine;
                        const Float32 weight = kernel[ dx + 2 ] * kernel[ dy + 2 ] * positionWeight * normalWeight;
                        sum = sum + source[ neighbour ] * weight;
                        weightSum += weight;
                    }
                }
                target[ centre ] = weightSum > 0.0f ? sum * ( 1.0f / weightSum ) : source[ centre ];
            }
        }
        source.swap( target );
    }

    for ( UInt32 t=0; t<page.GetTexelCount(); ++t )
        page.SetRadiance( t, source[ t ] );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
