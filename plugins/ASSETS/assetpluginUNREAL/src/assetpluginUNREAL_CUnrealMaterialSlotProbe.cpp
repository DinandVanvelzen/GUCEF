/*
 *  assetpluginUNREAL: Maps the resolved parameters of a material to a metal-roughness material of the scene by a table of rules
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALSLOTPROBE_H
#include "assetpluginUNREAL_CUnrealMaterialSlotProbe.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALSLOTPROBE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALSLOTPROBE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A change of an output below this is none */
static const Float32 MinimumResponse = 0.004f;

/** How much more the response to a texture whose name tells the output counts */
static const Float32 PreferredFactor = 1.5f;

/** Where the graph is evaluated: not on an edge or in the middle of a tile */
static const Float32 ProbeU = 0.37f;
static const Float32 ProbeV = 0.61f;

static bool
IsFiniteValue( Float32 value )
{GUCEF_TRACE;

    return value == value && value < 1e30f && value > -1e30f;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealMaterialSlotProbe::CFlatTextures::CFlatTextures( void )
    : CUnrealMaterialGraphEvaluator::CITextureSampler()
    , others( 0.5f )
    , texture()
{GUCEF_TRACE;

    for ( UInt32 c=0; c<4; ++c )
        texel[ c ] = 0.5f;
}

/*-------------------------------------------------------------------------*/

CUnrealMaterialSlotProbe::CFlatTextures::~CFlatTextures()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialSlotProbe::CFlatTextures::Sample( const CORE::CString& objectPath, Float32 /*u*/, Float32 /*v*/, Float32 rgba[ 4 ] )
{GUCEF_TRACE;

    const bool chosen = objectPath == texture;
    for ( UInt32 c=0; c<4; ++c )
        rgba[ c ] = chosen ? texel[ c ] : others;
    return true;
}

/*-------------------------------------------------------------------------*/

CUnrealMaterialSlotProbe::CUnrealMaterialSlotProbe( const CUnrealResolvedMaterial& material )
    : m_textures()
    , m_evaluator( material, m_textures )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialSlotProbe::HasOutput( const CORE::CString& output ) const
{GUCEF_TRACE;

    return m_evaluator.HasOutput( output );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealMaterialSlotProbe::GetProblem( void ) const
{GUCEF_TRACE;

    const CORE::CString::StringSet& unsupported = m_evaluator.GetUnsupported();
    CORE::CString text;
    for ( CORE::CString::StringSet::const_iterator i = unsupported.begin(); i != unsupported.end(); ++i )
        text += ( text.IsNULLOrEmpty() ? "" : ", " ) + (*i);
    return text;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealMaterialSlotProbe::Evaluate( const CORE::CString& output, const CORE::CString& texture, const Float32 texel[ 4 ], Float32 others, Float32 value[ 3 ] )
{GUCEF_TRACE;

    m_textures.texture = texture;
    m_textures.others = others;
    for ( UInt32 c=0; c<4; ++c )
        m_textures.texel[ c ] = texel[ c ];
    CUnrealMaterialGraphEvaluator::SValue result;
    if ( !m_evaluator.Evaluate( output, ProbeU, ProbeV, result ) )
        return false;
    for ( UInt32 c=0; c<3; ++c )
    {
        value[ c ] = result.Get( c );
        if ( !IsFiniteValue( value[ c ] ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CUnrealMaterialSlot
CUnrealMaterialSlotProbe::Probe( const CORE::CString& output, const CORE::CString::StringSet& preferred )
{GUCEF_TRACE;

    static const Float32 up[ 3 ] = { 0.0f, 0.0f, 1.0f };
    static const Float32 sideways[ 3 ] = { 1.0f, 0.0f, 0.0f };

    CUnrealMaterialSlot slot = ProbeSurface( output, preferred );
    if ( slot.IsKnown() && slot.GetTexture().IsNULLOrEmpty() )
    {
        m_evaluator.SetSurfaceNormal( sideways );
        const CUnrealMaterialSlot side = ProbeSurface( output, preferred );
        m_evaluator.SetSurfaceNormal( up );
        if ( side.IsKnown() && !side.GetTexture().IsNULLOrEmpty() )
            return side;
    }
    return slot;
}

/*-------------------------------------------------------------------------*/

CUnrealMaterialSlot
CUnrealMaterialSlotProbe::ProbeSurface( const CORE::CString& output, const CORE::CString::StringSet& preferred )
{GUCEF_TRACE;

    static const Float32 white[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
    static const Float32 black[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    static const Float32 grey[ 4 ] = { 0.5f, 0.5f, 0.5f, 0.5f };
    static const Float32 levels[ 3 ] = { 1.0f, 0.5f, 0.0f };

    CUnrealMaterialSlot slot;
    if ( !HasOutput( output ) )
        return slot;
    // the textures the output reads: those sampled at any of the levels (a condition may read some of them only)
    CORE::CString::StringSet textures;
    Float32 plain[ 3 ][ 3 ];
    for ( UInt32 l=0; l<3; ++l )
    {
        // the set of the evaluator grows with every evaluation and holds the textures of other outputs too: the response tells
        if ( !Evaluate( output, CORE::CString::Empty, grey, levels[ l ], plain[ l ] ) )
            return slot;
    }
    textures = m_evaluator.GetSampledTextures();
    slot.SetIsKnown( true );
    for ( UInt32 c=0; c<3; ++c )
    {
        slot.SetBlack( c, plain[ 1 ][ c ] );
        slot.SetWhite( c, plain[ 1 ][ c ] );
    }
    if ( textures.size() > MaxTextures )
    {
        slot.SetIsKnown( false );
        return slot;
    }

    const bool isNormal = "Normal" == output;
    Float32 best = 0.0f;
    UInt32 driving = 0;
    for ( CORE::CString::StringSet::const_iterator t = textures.begin(); t != textures.end(); ++t )
    {
        // the level at which the output follows this texture most while it stays a value a texture can have
        Float32 response = 0.0f;
        bool responseInRange = false;
        UInt32 level = 0;
        Float32 high[ 3 ] = { 0.0f, 0.0f, 0.0f };
        Float32 low[ 3 ] = { 0.0f, 0.0f, 0.0f };
        for ( UInt32 l=0; l<3; ++l )
        {
            Float32 atWhite[ 3 ], atBlack[ 3 ];
            if ( !Evaluate( output, *t, white, levels[ l ], atWhite ) || !Evaluate( output, *t, black, levels[ l ], atBlack ) )
            {
                slot.SetIsKnown( false );
                return slot;
            }
            Float32 change = 0.0f;
            bool inRange = true;
            for ( UInt32 c=0; c<3; ++c )
            {
                change += (Float32) fabs( atWhite[ c ] - atBlack[ c ] );
                inRange = inRange && atWhite[ c ] <= 1.001f && atBlack[ c ] <= 1.001f;
            }
            if ( change <= MinimumResponse )
                continue;
            if ( 0.0f == response || ( inRange && !responseInRange ) || ( inRange == responseInRange && change > response * 1.001f ) )
            {
                response = change;
                responseInRange = inRange;
                level = l;
                for ( UInt32 c=0; c<3; ++c )
                {
                    high[ c ] = atWhite[ c ];
                    low[ c ] = atBlack[ c ];
                }
            }
        }
        if ( 0.0f == response )
            continue;
        ++driving;

        // which channels: the colour when each component follows its own channel, else the strongest channel
        Float32 own = 0.0f, perChannel[ 4 ], sum = 0.0f;
        for ( UInt32 c=0; c<4; ++c )
        {
            Float32 without[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
            without[ c ] = 0.0f;
            Float32 value[ 3 ];
            if ( !Evaluate( output, *t, without, levels[ level ], value ) )
            {
                slot.SetIsKnown( false );
                return slot;
            }
            perChannel[ c ] = 0.0f;
            for ( UInt32 o=0; o<3; ++o )
            {
                const Float32 change = (Float32) fabs( high[ o ] - value[ o ] );
                perChannel[ c ] += change;
                if ( o == c )
                    own += change;
            }
            sum += perChannel[ c ];
        }
        UInt32 strongest = 0;
        for ( UInt32 c=1; c<4; ++c )
            if ( perChannel[ c ] > perChannel[ strongest ] )
                strongest = c;
        // a colour follows its own channels (one third of the sum when a grey value of the colour drives all components); a mask
        // that scales the colour of others counts less than a texture that is the colour
        const bool isColour = isNormal || perChannel[ strongest ] < 0.8f * sum || own > 0.8f * sum;
        const bool isScalarOutput = !isNormal && "BaseColor" != output && "EmissiveColor" != output;
        Float32 weight = response * ( isScalarOutput || own > 0.8f * sum ? 1.0f : ( isColour ? 0.5f : 0.25f ) );
        if ( preferred.find( *t ) != preferred.end() )
            weight *= PreferredFactor;
        if ( weight <= best * 1.001f )
            continue;
        best = weight;
        slot.SetTexture( *t );
        slot.SetChannel( isScalarOutput || !isColour ? (Int32) strongest : -1 );
        Float32 middle[ 3 ];
        slot.SetIsLinear( Evaluate( output, *t, grey, levels[ level ], middle ) );
        for ( UInt32 c=0; c<3; ++c )
        {
            slot.SetWhite( c, high[ c ] );
            slot.SetBlack( c, low[ c ] );
            slot.SetIsLinear( slot.IsLinear() && fabs( middle[ c ] - 0.5f * ( high[ c ] + low[ c ] ) ) < 0.05f * ( 1.0f + (Float32) fabs( high[ c ] ) ) );
        }
    }
    slot.SetHasOtherTextures( driving > 1 );
    return slot;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
