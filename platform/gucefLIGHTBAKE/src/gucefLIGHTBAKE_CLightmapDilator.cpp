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

#include "gucefLIGHTBAKE_CLightmapDilator.h"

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

CLightmapDilator::CLightmapDilator( void )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

UInt32
CLightmapDilator::Dilate( CLightmapPage& page, UInt32 passes ) const
{GUCEF_TRACE;

    const Int32 width = (Int32) page.GetWidth();
    const Int32 height = (Int32) page.GetHeight();
    UInt32 filledTotal = 0;

    for ( UInt32 pass=0; pass<passes; ++pass )
    {
        // the texels of this pass are collected first so that a pass grows the charts by one texel only
        GUCEF::vector< UInt32 > filled;
        GUCEF::vector< TVector3 > radiance;
        GUCEF::vector< Float32 > direction;
        GUCEF::vector< Float32 > shadowMask;

        for ( Int32 y=0; y<height; ++y )
        {
            for ( Int32 x=0; x<width; ++x )
            {
                const UInt32 texel = (UInt32) ( y * width + x );
                if ( page.IsCovered( texel ) )
                    continue;

                TVector3 sum( 0.0f, 0.0f, 0.0f );
                Float32 directionSum[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
                Float32 maskSum[ CLightmapPage::MaxShadowMaskChannels ] = { 0.0f, 0.0f, 0.0f, 0.0f };
                UInt32 count = 0;
                for ( Int32 dy=-1; dy<=1; ++dy )
                {
                    for ( Int32 dx=-1; dx<=1; ++dx )
                    {
                        const Int32 nx = x + dx;
                        const Int32 ny = y + dy;
                        if ( ( 0 == dx && 0 == dy ) || nx < 0 || ny < 0 || nx >= width || ny >= height )
                            continue;
                        const UInt32 neighbour = (UInt32) ( ny * width + nx );
                        if ( !page.IsCovered( neighbour ) )
                            continue;
                        sum = sum + page.GetRadiance( neighbour );
                        if ( page.HasDirection() )
                        {
                            Float32 d[ 4 ];
                            page.GetDirection( neighbour, d );
                            for ( UInt32 c=0; c<4; ++c )
                                directionSum[ c ] += d[ c ];
                        }
                        if ( page.HasShadowMask() )
                        {
                            for ( UInt32 c=0; c<CLightmapPage::MaxShadowMaskChannels; ++c )
                                maskSum[ c ] += page.GetShadowMask( neighbour, c );
                        }
                        ++count;
                    }
                }
                if ( 0 == count )
                    continue;

                const Float32 inverse = 1.0f / (Float32) count;
                filled.push_back( texel );
                radiance.push_back( sum * inverse );
                for ( UInt32 c=0; c<4 && page.HasDirection(); ++c )
                    direction.push_back( directionSum[ c ] * inverse );
                for ( UInt32 c=0; c<CLightmapPage::MaxShadowMaskChannels && page.HasShadowMask(); ++c )
                    shadowMask.push_back( maskSum[ c ] * inverse );
            }
        }

        if ( filled.empty() )
            break;
        for ( size_t i=0; i<filled.size(); ++i )
        {
            const UInt32 texel = filled[ i ];
            page.SetRadiance( texel, radiance[ i ] );
            if ( page.HasDirection() )
            {
                const Float32 d[ 4 ] = { direction[ i * 4 ], direction[ i * 4 + 1 ], direction[ i * 4 + 2 ], direction[ i * 4 + 3 ] };
                page.SetDirection( texel, d );
            }
            if ( page.HasShadowMask() )
            {
                for ( UInt32 c=0; c<CLightmapPage::MaxShadowMaskChannels; ++c )
                    page.SetShadowMask( texel, c, shadowMask[ i * CLightmapPage::MaxShadowMaskChannels + c ] );
            }
            page.SetCoverage( texel, 3 );
        }
        filledTotal += (UInt32) filled.size();
    }
    return filledTotal;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace LIGHTBAKE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
