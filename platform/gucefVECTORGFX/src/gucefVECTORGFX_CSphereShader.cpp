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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>
#include <stdio.h>
#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_CSPLITMIX64_H
#include "gucefMATH_CSplitMix64.h"
#define GUCEF_MATH_CSPLITMIX64_H
#endif /* GUCEF_MATH_CSPLITMIX64_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGVALUE_H
#include "gucefVECTORGFX_CDrawingValue.h"
#define GUCEF_VECTORGFX_CDRAWINGVALUE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGVALUE_H ? */

#ifndef GUCEF_VECTORGFX_SPHEREFUNCTIONS_H
#include "gucefVECTORGFX_SphereFunctions.h"
#define GUCEF_VECTORGFX_SPHEREFUNCTIONS_H
#endif /* GUCEF_VECTORGFX_SPHEREFUNCTIONS_H ? */

#ifndef GUCEF_VECTORGFX_CSPHERECHANNELSOURCE_H
#include "gucefVECTORGFX_CSphereChannelSource.h"
#define GUCEF_VECTORGFX_CSPHERECHANNELSOURCE_H
#endif /* GUCEF_VECTORGFX_CSPHERECHANNELSOURCE_H ? */

#ifndef GUCEF_VECTORGFX_CSPHEREHUESHIFT_H
#include "gucefVECTORGFX_CSphereHueShift.h"
#define GUCEF_VECTORGFX_CSPHEREHUESHIFT_H
#endif /* GUCEF_VECTORGFX_CSPHEREHUESHIFT_H ? */

#ifndef GUCEF_VECTORGFX_CSPHERESHADINGSETTINGS_H
#include "gucefVECTORGFX_CSphereShadingSettings.h"
#define GUCEF_VECTORGFX_CSPHERESHADINGSETTINGS_H
#endif /* GUCEF_VECTORGFX_CSPHERESHADINGSETTINGS_H ? */

#ifndef GUCEF_VECTORGFX_CSPHEREGPULAYOUT_H
#include "gucefVECTORGFX_CSphereGpuLayout.h"
#define GUCEF_VECTORGFX_CSPHEREGPULAYOUT_H
#endif /* GUCEF_VECTORGFX_CSPHEREGPULAYOUT_H ? */

#ifndef GUCEF_VECTORGFX_CSPHEREROWWORK_H
#include "gucefVECTORGFX_CSphereRowWork.h"
#define GUCEF_VECTORGFX_CSPHEREROWWORK_H
#endif /* GUCEF_VECTORGFX_CSPHEREROWWORK_H ? */

#ifndef GUCEF_MATH_SCALARFUNCTIONS_H
#include "gucefMATH_ScalarFunctions.h"
#define GUCEF_MATH_SCALARFUNCTIONS_H
#endif /* GUCEF_MATH_SCALARFUNCTIONS_H ? */

#include "gucefVECTORGFX_DrawingIo.h"
#include "gucefVECTORGFX_CSphereShader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CSphereShader                                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

CSphereShader::CSphereShader( void )
    : m_settings( GUCEF_NEW CSphereShadingSettings() ) ,
      m_graph() ,
      m_setup( false ) ,
      m_generation( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSphereShader::~CSphereShader()
{GUCEF_TRACE;

    GUCEF_DELETE m_settings;
}

/*-------------------------------------------------------------------------*/

bool
CSphereShader::Setup( const CSphereRecipe& recipe, const CDrawingParameters& caller )
{GUCEF_TRACE;

    m_setup = false;
    ++m_generation;
    if ( !recipe.IsValid() )
        return false;
    CDrawingParameters parameters;
    recipe.ResolveParameters( caller, parameters );
    const CORE::CDataNode& sp = recipe.GetSphereNode();
    const CORE::CDataNode* field = sp.FindChild( "field" );
    if ( GUCEF_NULL == field || !m_graph.Read( *field, parameters ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SphereShader: the field of the sphere is missing or not valid" );
        return false;
    }

    if ( !m_settings->Read( sp, parameters, m_graph ) )
        return false;
    m_setup = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSphereShader::IsSetup( void ) const
{GUCEF_TRACE;

    return m_setup;
}

/*-------------------------------------------------------------------------*/

const CFieldGraph&
CSphereShader::GetGraph( void ) const
{GUCEF_TRACE;

    return m_graph;
}

/*-------------------------------------------------------------------------*/

void
CSphereShader::GetMapChannels( GUCEF::vector< CORE::CString >& channels ) const
{GUCEF_TRACE;

    channels.clear();
    for ( UInt32 c=0; c<CH_COUNT; ++c )
        if ( m_settings->HasChannel( c ) )
            channels.push_back( GetSphereChannelName( c ) );
}

/*-------------------------------------------------------------------------*/

bool
CSphereShader::IsLuminous( void ) const
{GUCEF_TRACE;

    return m_settings->IsLuminous();
}

/*-------------------------------------------------------------------------*/

void
CSphereShader::MakeInstance( UInt32 seed, CSphereInstance& instance ) const
{GUCEF_TRACE;

    // the order of the draws is part of the format
    const CSphereShadingSettings& s = *m_settings;
    MATH::CSplitMix64 rng( (UInt64) seed );
    const CVector3D unitX( 1.0, 0.0, 0.0 ), unitY( 0.0, 1.0, 0.0 ), unitZ( 0.0, 0.0, 1.0 );
    const CMatrix3D base = s.IsBanded() ? RotationAboutAxis( unitY, DrawUnit( rng ) * 2.0 * SPHERE_PI ) : DrawRotation( rng );
    const CMatrix3D overlay = s.IsBanded() ? RotationAboutAxis( unitY, DrawUnit( rng ) * 2.0 * SPHERE_PI ) : DrawRotation( rng );
    const CMatrix3D cloud = DrawRotation( rng );
    const CMatrix3D tz = RotationAboutAxis( unitZ, ( DrawUnit( rng ) - 0.5 ) * 0.6 );
    const CMatrix3D tx = RotationAboutAxis( unitX, 0.25 + ( DrawUnit( rng ) - 0.5 ) * 0.3 );
    const CMatrix3D tilt = tz * tx;
    instance.SetBaseRotation( base );
    instance.SetOverlayRotation( overlay );
    instance.SetCloudRotation( cloud );
    instance.SetAxisTilt( tilt );
    instance.SetLiquidShift( DrawSigned( rng ) * s.GetVarLiquid() );
    instance.SetPolarCapShift( DrawSigned( rng ) * s.GetVarPolarCap() );
    instance.SetHueShift( DrawSigned( rng ) * s.GetVarHue() );
    instance.SetSaturationScale( 1.0 + DrawSigned( rng ) * s.GetVarSaturation() );
    instance.SetRampShift( DrawSigned( rng ) * s.GetVarRampShift() );
    instance.SetRampScale( 1.0 + DrawSigned( rng ) * s.GetVarRampScale() );
    instance.SetCloudSpeed( 0.6 + 0.8 * DrawUnit( rng ) );
    instance.SetPhase( DrawUnit( rng ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereShader::GetAutoSupersampling( Float64 radius )
{GUCEF_TRACE;

    return radius < 12.0 ? 3 : ( radius < 80.0 ? 2 : 1 );
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereShader::GetMapSizeFor( Float64 radius )
{GUCEF_TRACE;

    // a face of N texels has N / 2 texels per unit of the radius in its middle; supersampled pixels count. A few pixels per texel
    // less than that are not seen (bilinear), so the next size up is taken only past 10 percent more.
    const Float64 needed = 2.0 * radius * GetAutoSupersampling( radius ) / 1.1;
    UInt32 size = 32;
    while ( size < needed && size < MaxMapSize )
        size *= 2;
    return size;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereShader::GetPictureSize( Float64 radius, UInt32 supersampling ) const
{GUCEF_TRACE;

    if ( !m_setup || !( radius > 0.0 ) || radius > 8192.0 )
        return 0;
    const UInt32 ss = 0 == supersampling ? GetAutoSupersampling( radius ) : supersampling;
    return GetFineSize( radius * ss ) / ss;
}

/*-------------------------------------------------------------------------*/

UInt32
CSphereShader::GetFineSize( Float64 fineRadius ) const
{GUCEF_TRACE;

    // room for the aura or the halo of the atmosphere around the disc
    const CSphereShadingSettings& s = *m_settings;
    const Float64 halo = s.IsLuminous() ? s.GetAuraSize() : ( s.HasAtmosphere() ? s.GetHalo() : 0.0 );
    const Float64 margin = 1.0 + ( halo > 0.02 ? halo : 0.02 ) * 1.05;
    return (UInt32) ceil( 2.0 * fineRadius * margin ) + 2;
}

/*-------------------------------------------------------------------------*/

bool
CSphereShader::Prepare( const CSphereInstance& inst, Float64 radius, Float64 turn, bool lightsOn, UInt32 supersampling, CSphereFrame& frame ) const
{GUCEF_TRACE;

    if ( !m_setup || !( radius > 0.0 ) || radius > 8192.0 )
        return false;
    const CSphereShadingSettings& s = *m_settings;
    frame.m_instance = inst;
    frame.m_turn = turn;
    frame.m_lightsOn = lightsOn;
    frame.m_supersampling = 0 == supersampling ? GetAutoSupersampling( radius ) : supersampling;
    frame.m_r = radius * frame.m_supersampling;
    frame.m_fineSize = GetFineSize( frame.m_r );
    frame.m_size = frame.m_fineSize / frame.m_supersampling;
    frame.m_half = frame.m_fineSize / 2.0;
    frame.m_maxFrequency = 0.5 * frame.m_r * s.GetDetail();

    const CVector3D unitY( 0.0, 1.0, 0.0 );
    const CMatrix3D spin = RotationAboutAxis( unitY, ( turn + inst.GetPhase() ) * 2.0 * SPHERE_PI );
    frame.m_view = inst.GetAxisTilt() * spin;                               // sphere -> view
    frame.m_lightOnSphere = frame.m_view.Transposed() * s.GetLight();
    const CMatrix3D cspin = RotationAboutAxis( unitY, turn * 2.0 * SPHERE_PI * ( inst.GetCloudSpeed() - 1.0 ) * s.GetCloudDrift() );
    frame.m_cloudFrame = inst.GetCloudRotation() * cspin;
    frame.m_hueShift = CSphereHueShift( inst.GetHueShift(), inst.GetSaturationScale() ).GetMatrix();
    if ( frame.m_geometryOf != this || frame.m_geometryGeneration != m_generation || frame.m_geometryR != frame.m_r || frame.m_geometryFine != frame.m_fineSize ||
         frame.m_geometrySupersampling != frame.m_supersampling )
        BuildGeometry( frame );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSphereShader::BuildGeometry( CSphereFrame& frame ) const
{GUCEF_TRACE;

    const CSphereShadingSettings& s = *m_settings;
    const Float64 R = frame.m_r;
    const Float64 half = frame.m_half;
    const UInt32 S2 = frame.m_size * frame.m_supersampling;
    const CVector3D& L = s.GetLight();
    const CVector3D H = CVector3D( L.x, L.y, L.z + 1.0 ).Normalized();
    frame.m_pixelStart.assign( (size_t) S2 + 1, 0 );
    frame.m_glowStart.assign( (size_t) S2 + 1, 0 );
    frame.m_pixels.clear();
    frame.m_glow.clear();
    for ( UInt32 yy=0; yy<S2; ++yy )
    {
        const Float64 Y = -( yy + 0.5 - half ) / R;
        frame.m_pixelStart[ yy ] = (UInt32) frame.m_pixels.size();
        frame.m_glowStart[ yy ] = (UInt32) frame.m_glow.size();
        for ( UInt32 xx=0; xx<S2; ++xx )
        {
            const Float64 X = ( xx + 0.5 - half ) / R;
            const Float64 d = sqrt( X * X + Y * Y );
            const Float64 cover = Clamp( ( 1.0 - d ) * R + 0.5, 0.0, 1.0 );
            if ( d < 1.0 + 1.0 / R )
            {
                Float64 x = X, y = Y;
                if ( d > 0.9999 )
                {
                    const Float64 sc = 0.9999 / ( d > 1e-9 ? d : 1e-9 );
                    x *= sc; y *= sc;
                }
                const Float64 nz2 = 1.0 - x * x - y * y;
                const Float64 nz = sqrt( nz2 > 0.0 ? nz2 : 0.0 );
                const Float64 geo = CVector3D( x, y, nz ).Dot( L );
                const Float64 day = Smooth( -0.10, 0.22, geo );
                const Float64 tt = ( geo - 0.03 ) / 0.10;
                CSphereFrame::CPixel p;
                p.SetColumn( xx );
                p.SetNormalZ( nz );
                p.SetLightFacing( (Float32) geo );
                p.SetDaylight( (Float32) day );
                p.SetTerminatorGlow( (Float32) ( exp( -( tt * tt ) ) * s.GetTerminatorStrength() ) );
                p.SetSpecular( 0.0f );
                if ( s.HasSpecular() )
                {
                    const Float64 nh = CVector3D( x, y, nz ).Dot( H );
                    p.SetSpecular( (Float32) ( nh > 0.0 && day > 0.0 ? pow( nh, s.GetSpecPower() ) * s.GetSpecStrength() * day : 0.0 ) );
                }
                p.SetRim( 0.0f );
                if ( s.HasAtmosphere() )
                {
                    const Float64 lm = Smooth( -0.35, 0.55, geo );
                    p.SetRim( (Float32) ( lm > 0.0 ? pow( 1.0 - nz, s.GetAtmospherePower() ) * lm * s.GetAtmosphereStrength() : 0.0 ) );
                }
                const Float64 night = 1.0 - Smooth( -0.25, 0.05, geo );
                p.SetEmissiveVisibility( (Float32) ( s.IsNightOnly() ? night : s.GetDayLevel() + ( 1.0 - s.GetDayLevel() ) * night ) );
                p.SetCloudLight( (Float32) ( s.GetAmbient() + Clamp( ( geo + 0.1 ) / 1.1, 0.0, 1.0 ) * day ) );
                p.SetCover( (Float32) cover );
                p.SetLimb( (Float32) ( s.IsLuminous() ? Clamp( pow( nz, s.GetLimb() ), 0.45, 1.0 ) : 1.0 ) );
                frame.m_pixels.push_back( p );
            }
            if ( s.IsLuminous() )
            {
                // the aura: wherever the disc does not cover all of the pixel
                if ( cover >= 1.0 )
                    continue;
                const Float64 dd = d > 1e-9 ? d : 1e-9;
                const Float64 dout = d - 1.0 > 0.0 ? d - 1.0 : 0.0;
                CSphereFrame::CGlow g;
                g.SetColumn( xx );
                g.SetDistance( (Float32) Clamp( ( d - 1.0 ) / s.GetAuraSize(), 0.0, 1.0 ) );
                g.SetDirectionX( X / dd );
                g.SetDirectionY( Y / dd );
                g.SetAlpha( (Float32) ( pow( exp( -dout / ( s.GetAuraSize() * 0.35 ) ), 1.5 ) * s.GetAuraBloom() * 0.42 ) );
                g.SetEdge( (Float32) Clamp( ( d - 1.0 ) * R + 1.0, 0.0, 1.0 ) );
                frame.m_glow.push_back( g );
            }
            else if ( s.HasAtmosphere() && s.GetHalo() > 0.0 && d > 1.0 - 1.0 / R )
            {
                // the halo: the same every frame
                const Float64 t = Clamp( ( d - 1.0 ) / s.GetHalo(), 0.0, 1.0 );
                if ( t >= 1.0 )
                    continue;
                const Float64 dd = d > 1e-9 ? d : 1e-9;
                const Float64 lm = Smooth( -0.4, 0.6, X / dd * L.x + Y / dd * L.y + 0.3 );
                const Float64 a = exp( -t * 4.5 ) * ( 1.0 - t ) * lm * s.GetHaloStrength() * Clamp( ( d - 1.0 ) * R + 0.5, 0.0, 1.0 );
                if ( a <= 0.0 )
                    continue;
                CSphereFrame::CGlow g;
                g.SetColumn( xx );
                g.SetAlpha( (Float32) a );
                g.SetDistance( 1.0f );
                g.SetDirectionX( 0.0 );
                g.SetDirectionY( 0.0 );
                g.SetEdge( 1.0f );
                frame.m_glow.push_back( g );
            }
        }
    }
    frame.m_pixelStart[ S2 ] = (UInt32) frame.m_pixels.size();
    frame.m_glowStart[ S2 ] = (UInt32) frame.m_glow.size();
    frame.m_geometryOf = this;
    frame.m_geometryGeneration = m_generation;
    frame.m_geometryR = frame.m_r;
    frame.m_geometryFine = frame.m_fineSize;
    frame.m_geometrySupersampling = frame.m_supersampling;
    ++frame.m_geometryBuilds;
}

/*-------------------------------------------------------------------------*/

namespace {

/** The surface colour of a glowing sphere at a point from its grain and spots, before the light of its edge */
void
LuminousSurfaceColour( const CSphereShadingSettings& s, Float64 grain, Float64 spots, Float64* rgb )
{
    const Float64 heat = Clamp( grain, 0.0, 1.0 );
    const Float64 k = s.GetGrain();
    const Float64 lane = 1.0 - 0.35 * k * ( 1.0 - heat );
    const Float64 top = k * heat * heat;
    const TSphereColour c = MakeSphereColour( s.GetLuminousColour().r * lane + ( s.GetLuminousCore().r - s.GetLuminousColour().r ) * top,
                     s.GetLuminousColour().g * lane + ( s.GetLuminousCore().g - s.GetLuminousColour().g ) * top,
                     s.GetLuminousColour().b * lane + ( s.GetLuminousCore().b - s.GetLuminousColour().b ) * top );
    const Float64 sm = Clamp( spots, 0.0, 1.0 ) * s.GetSpotAmount();
    const Float64 umbra = Smooth( 0.45, 0.9, sm );
    const Float64 dark = ( 1.0 - 0.45 * sm ) * ( 1.0 - 0.6 * umbra );
    rgb[ 0 ] = c.r * dark; rgb[ 1 ] = c.g * dark; rgb[ 2 ] = c.b * dark;
}

/** Premultiplied floats to bytes that are not premultiplied */
void
ConvertRow( const Float32* row, UInt32 size, UInt8* target )
{
    for ( UInt32 x=0; x<size; ++x )
    {
        const Float64 a = Clamp( row[ 4 * x + 3 ], 0.0, 1.0 );
        UInt8* t = &target[ 4 * x ];
        if ( a <= 0.0 )
        {
            t[ 0 ] = t[ 1 ] = t[ 2 ] = t[ 3 ] = 0;
            continue;
        }
        for ( UInt32 k=0; k<3; ++k )
            t[ k ] = (UInt8) ( Clamp( row[ 4 * x + k ] / a, 0.0, 1.0 ) * 255.0 + 0.5 );
        t[ 3 ] = (UInt8) ( a * 255.0 + 0.5 );
    }
}

/** Samples what the surface at the points ( w.GetSphereNormals(), and w.GetBasePoints() in the frame of the maps ) decides: the five channels, the elevation at two
 *  neighbours along the surface (the relief, with the overlay) and the tangents of those; 'eps' is the distance to the neighbours */
void
SampleSurface( CSphereChannelSource& source, const CSphereShadingSettings& s, const CSphereInstance& inst, Float64 eps, UInt32 n, CSphereRowWork& w )
{
    const UInt32 wanted[ 5 ] = { CH_ELEVATION, CH_HUMIDITY, CH_EMISSIVE, CH_TINT, CH_SHADE };
    source.Sample( wanted, 5, s.GetChannelPresence(), &w.GetBasePoints()[ 0 ], n, w.GetChannelValues() );

    // the relief: the elevation at two neighbours along the surface, in the frame of the surface (and of the overlay)
    const bool overlay = s.GetOverlayElevation() != 0.0 && s.HasChannel( CH_OVERLAY );
    w.GetReliefPoints1().resize( 3 * n ); w.GetReliefPoints2().resize( 3 * n ); w.GetTangents1().resize( 3 * n ); w.GetTangents2().resize( 3 * n ); w.GetReliefBasePoints().resize( 3 * n );
    w.GetReliefElevations1().assign( n, 0.0 ); w.GetReliefElevations2().assign( n, 0.0 );
    for ( UInt32 i=0; i<n; ++i )
    {
        const CVector3D p = LoadPoint( &w.GetSphereNormals()[ 3 * i ] );
        // t1 = up x p, t2 = p x t1
        const CVector3D t1 = TangentAround( p );
        const CVector3D t2 = p.Cross( t1 );
        StorePoint( t1, &w.GetTangents1()[ 3 * i ] );
        StorePoint( t2, &w.GetTangents2()[ 3 * i ] );
        StorePoint( ( p + eps * t1 ).Normalized(), &w.GetReliefPoints1()[ 3 * i ] );
        StorePoint( ( p + eps * t2 ).Normalized(), &w.GetReliefPoints2()[ 3 * i ] );
    }
    const UInt32 elevation[ 1 ] = { CH_ELEVATION };
    const UInt32 overlayChannel[ 1 ] = { CH_OVERLAY };
    GUCEF::vector< Float64 >* one[ CH_COUNT ];
    for ( UInt32 i=0; i<n; ++i )
        StorePoint( inst.GetBaseRotation() * LoadPoint( &w.GetReliefPoints1()[ 3 * i ] ), &w.GetReliefBasePoints()[ 3 * i ] );
    one[ CH_ELEVATION ] = &w.GetReliefElevations1();
    source.SampleInto( elevation, 1, s.GetChannelPresence(), &w.GetReliefBasePoints()[ 0 ], n, one );
    for ( UInt32 i=0; i<n; ++i )
        StorePoint( inst.GetBaseRotation() * LoadPoint( &w.GetReliefPoints2()[ 3 * i ] ), &w.GetReliefBasePoints()[ 3 * i ] );
    one[ CH_ELEVATION ] = &w.GetReliefElevations2();
    source.SampleInto( elevation, 1, s.GetChannelPresence(), &w.GetReliefBasePoints()[ 0 ], n, one );
    if ( overlay )
    {
        w.GetOverlayPoints().resize( 3 * n );
        w.GetOverlayValues().assign( n, 0.0 ); w.GetOverlayValues1().assign( n, 0.0 ); w.GetOverlayValues2().assign( n, 0.0 );
        for ( UInt32 i=0; i<n; ++i )
            StorePoint( inst.GetOverlayRotation() * LoadPoint( &w.GetReliefPoints1()[ 3 * i ] ), &w.GetOverlayPoints()[ 3 * i ] );
        one[ CH_OVERLAY ] = &w.GetOverlayValues1();
        source.SampleInto( overlayChannel, 1, s.GetChannelPresence(), &w.GetOverlayPoints()[ 0 ], n, one );
        for ( UInt32 i=0; i<n; ++i )
            StorePoint( inst.GetOverlayRotation() * LoadPoint( &w.GetReliefPoints2()[ 3 * i ] ), &w.GetOverlayPoints()[ 3 * i ] );
        one[ CH_OVERLAY ] = &w.GetOverlayValues2();
        source.SampleInto( overlayChannel, 1, s.GetChannelPresence(), &w.GetOverlayPoints()[ 0 ], n, one );
        for ( UInt32 i=0; i<n; ++i )
            StorePoint( inst.GetOverlayRotation() * LoadPoint( &w.GetSphereNormals()[ 3 * i ] ), &w.GetOverlayPoints()[ 3 * i ] );
        one[ CH_OVERLAY ] = &w.GetOverlayValues();
        source.SampleInto( overlayChannel, 1, s.GetChannelPresence(), &w.GetOverlayPoints()[ 0 ], n, one );
        for ( UInt32 i=0; i<n; ++i )
        {
            w.GetChannelValues()[ CH_ELEVATION ][ i ] += s.GetOverlayElevation() * w.GetOverlayValues()[ i ];
            w.GetReliefElevations1()[ i ] += s.GetOverlayElevation() * w.GetOverlayValues1()[ i ];
            w.GetReliefElevations2()[ i ] += s.GetOverlayElevation() * w.GetOverlayValues2()[ i ];
        }
    }
}

/**
 *  The colour of the surface at a point: 'pv' the values of the channels there, 'e0' its elevation (with the overlay), 'slope' the
 *  steepness of the relief, 'sinLatitude' and 'solid' where it is. Gives the albedo (with the hue shift and the scale of the recipe) and
 *  how much of the point is polar cap
 */
void
ShadeAlbedo( const CSphereShadingSettings& s, const CSphereInstance& inst, const CSphereHueShift& hueShift, Float64 liquid, const Float64* pv, Float64 e0,
             Float64 slope, Float64 sinLatitude, bool solid, TSphereColour& albedo, Float64& polarCap )
{
    if ( s.IsRampMode() )
    {
        Float64 v = s.GetRampChannelIndex() < 0 ? e0 : pv[ s.GetRampChannelIndex() ];
        v = ( v - 0.5 ) * inst.GetRampScale() + 0.5 + inst.GetRampShift();
        albedo = s.GetRampStops().Sample( v );
    }
    else
    {
        const Float64 h = Clamp( ( e0 - liquid ) / ( s.GetSolidRange() > 1e-6 ? s.GetSolidRange() : 1e-6 ), 0.0, 1.0 );
        const Float64 m = Clamp( s.HasChannel( CH_HUMIDITY ) ? pv[ CH_HUMIDITY ] : 0.5, 0.0, 1.0 );
        const Float64 T = s.GetTemperature() - s.GetLatitudeCooling() * ( sinLatitude * sinLatitude );
        TSphereColour land3;
        const size_t count = s.GetSliceCount();
        const Float64 Tc = Clamp( T, s.GetSliceMin(), s.GetSliceMax() );
        for ( size_t k=0; k<count; ++k )
        {
            Float64 weight = 1.0;
            if ( count > 1 )
            {
                const Float64 tk = s.GetSliceTemperature( k );
                const Float64 lo = k > 0 ? s.GetSliceTemperature( k - 1 ) : tk - 1e-6;
                const Float64 hi = k + 1 < count ? s.GetSliceTemperature( k + 1 ) : tk + 1e-6;
                weight = Tc <= tk ? Clamp( ( Tc - lo ) / ( tk - lo > 1e-6 ? tk - lo : 1e-6 ), 0.0, 1.0 )
                                  : Clamp( ( hi - Tc ) / ( hi - tk > 1e-6 ? hi - tk : 1e-6 ), 0.0, 1.0 );
            }
            if ( weight <= 0.0 )
                continue;
            const TSphereColour d = s.GetSliceDry( k ).Sample( h ), wc = s.GetSliceWet( k ).Sample( h );
            land3.r += weight * ( d.r * ( 1.0 - m ) + wc.r * m );
            land3.g += weight * ( d.g * ( 1.0 - m ) + wc.g * m );
            land3.b += weight * ( d.b * ( 1.0 - m ) + wc.b * m );
        }
        if ( s.HasWater() )
        {
            const Float64 depth = Clamp( ( liquid - e0 ) / ( s.GetLiquidDepthRange() > 1e-6 ? s.GetLiquidDepthRange() : 1e-6 ), 0.0, 1.0 );
            const TSphereColour wcol = s.GetLiquidStops().Sample( depth );
            const Float64 shore = Smooth( 0.0, 0.012, e0 - liquid );
            albedo = MakeSphereColour( wcol.r * ( 1.0 - shore ) + land3.r * shore, wcol.g * ( 1.0 - shore ) + land3.g * shore, wcol.b * ( 1.0 - shore ) + land3.b * shore );
        }
        else
            albedo = land3;
    }
    if ( s.HasTint() && s.HasChannel( CH_TINT ) )
    {
        const Float64 t = Clamp( pv[ CH_TINT ], 0.0, 1.0 );
        albedo = MakeSphereColour( albedo.r * ( 1.0 - t ) + s.GetTintColour().r * t, albedo.g * ( 1.0 - t ) + s.GetTintColour().g * t, albedo.b * ( 1.0 - t ) + s.GetTintColour().b * t );
    }
    if ( s.HasRock() )
    {
        const Float64 rw = solid ? Smooth( s.GetRockFrom(), s.GetRockTo(), slope ) : 0.0;
        albedo = MakeSphereColour( albedo.r * ( 1.0 - rw ) + s.GetRockColour().r * rw, albedo.g * ( 1.0 - rw ) + s.GetRockColour().g * rw, albedo.b * ( 1.0 - rw ) + s.GetRockColour().b * rw );
    }
    polarCap = 0.0;
    if ( s.HasPolarCap() )
    {
        const Float64 above = e0 - ( s.HasLiquidLevel() ? liquid : 0.0 );
        const Float64 Tl = s.GetTemperature() - s.GetPolarCapLatitude() * pow( fabs( sinLatitude ), 1.6 ) - s.GetPolarCapHeight() * ( above > 0.0 ? above : 0.0 );
        const Float64 thr = s.GetPolarCapThreshold() + inst.GetPolarCapShift();
        const Float64 jag = s.HasChannel( CH_HUMIDITY ) ? pv[ CH_HUMIDITY ] - 0.5 : 0.0;
        polarCap = Smooth( thr + 0.03, thr - 0.03, Tl + s.GetPolarCapEdgeNoise() * jag );
        albedo = MakeSphereColour( albedo.r * ( 1.0 - polarCap ) + s.GetPolarCapColour().r * polarCap, albedo.g * ( 1.0 - polarCap ) + s.GetPolarCapColour().g * polarCap, albedo.b * ( 1.0 - polarCap ) + s.GetPolarCapColour().b * polarCap );
    }
    albedo = hueShift.Apply( albedo );
    albedo.r *= s.GetAlbedoScale(); albedo.g *= s.GetAlbedoScale(); albedo.b *= s.GetAlbedoScale();
}

}

/*-------------------------------------------------------------------------*/

void
CSphereShader::RenderFineRow( const CSphereMap* map, const CSphereFrame& frame, UInt32 yy, void* work ) const
{
    CSphereRowWork& w = *static_cast< CSphereRowWork* >( work );
    const CSphereShadingSettings& s = *m_settings;
    const CSphereInstance& inst = frame.m_instance;
    const Float64 R = frame.m_r;
    const Float64 half = frame.m_half;
    const UInt32 S2 = frame.m_size * frame.m_supersampling;
    const CVector3D& L = s.GetLight();
    const CMatrix3D& M = frame.m_view;
    const CMatrix3D sphereFromView = M.Transposed();
    const CVector3D& Lp = frame.m_lightOnSphere;
    const CVector3D H = CVector3D( L.x, L.y, L.z + 1.0 ).Normalized();
    const Float64 eps = 1.0 / R;
    CSphereHueShift hueShift;
    hueShift.SetMatrix( frame.m_hueShift );
    CSphereChannelSource& source = *w.GetSource();

    const Float64 Y = -( yy + 0.5 - half ) / R;
    w.GetRow().assign( (size_t) S2 * 4, 0.0f );

    // the pixels of the row on the disc, with what only their place decides (made once per radius by BuildGeometry())
    const UInt32 begin = frame.m_pixelStart[ yy ];
    const UInt32 n = frame.m_pixelStart[ yy + 1 ] - begin;
    const CSphereFrame::CPixel* geometry = n > 0 ? &frame.m_pixels[ begin ] : GUCEF_NULL;
    if ( n > 0 )
    {
        w.GetViewNormals().resize( 3 * n ); w.GetSphereNormals().resize( 3 * n ); w.GetBasePoints().resize( 3 * n );
        for ( UInt32 i=0; i<n; ++i )
        {
            const CSphereFrame::CPixel& g = geometry[ i ];
            Float64 x = ( g.GetColumn() + 0.5 - half ) / R, y = Y;
            const Float64 len = sqrt( x * x + y * y );
            if ( len > 0.9999 )
            {
                const Float64 sc = 0.9999 / ( len > 1e-9 ? len : 1e-9 );
                x *= sc; y *= sc;
            }
            w.GetViewNormals()[ 3 * i ] = x; w.GetViewNormals()[ 3 * i + 1 ] = y; w.GetViewNormals()[ 3 * i + 2 ] = g.GetNormalZ();
            StorePoint( sphereFromView * LoadPoint( &w.GetViewNormals()[ 3 * i ] ), &w.GetSphereNormals()[ 3 * i ] );
            StorePoint( inst.GetBaseRotation() * LoadPoint( &w.GetSphereNormals()[ 3 * i ] ), &w.GetBasePoints()[ 3 * i ] );
        }
        const UInt32 used[ 7 ] = { CH_ELEVATION, CH_HUMIDITY, CH_EMISSIVE, CH_TINT, CH_SHADE, CH_GRAIN, CH_SPOTS };
        for ( UInt32 u=0; u<7; ++u )
            w.GetChannelValues()[ used[ u ] ].assign( n, 0.0 );

        if ( s.IsLuminous() )
        {
            for ( UInt32 i=0; i<n; ++i )
                w.GetChannelValues()[ CH_GRAIN ][ i ] = 0.5;
            const UInt32 wanted[ 2 ] = { CH_GRAIN, CH_SPOTS };
            source.Sample( wanted, 2, s.GetChannelPresence(), &w.GetBasePoints()[ 0 ], n, w.GetChannelValues() );
            for ( UInt32 i=0; i<n; ++i )
            {
                Float64 rgb[ 3 ];
                LuminousSurfaceColour( s, w.GetChannelValues()[ CH_GRAIN ][ i ], w.GetChannelValues()[ CH_SPOTS ][ i ], rgb );
                const Float64 limb = geometry[ i ].GetLimb();
                const Float64 hot[ 3 ] = { s.GetLuminousHot().r, s.GetLuminousHot().g, s.GetLuminousHot().b };
                Float32* p = &w.GetRow()[ 4 * geometry[ i ].GetColumn() ];
                for ( UInt32 k3=0; k3<3; ++k3 )
                {
                    const Float64 tinted = rgb[ k3 ] * limb * ( hot[ k3 ] + ( 1.0 - hot[ k3 ] ) * limb );
                    const Float64 exposed = ( 1.0 - exp( -s.GetExposure() * tinted ) ) * s.GetExposureScale();
                    p[ k3 ] = (Float32) Clamp( exposed, 0.0, 1.0 );
                }
                p[ 3 ] = 1.0f;
            }
        }
        else
        {
            SampleSurface( source, s, inst, eps, n, w );
            GUCEF::vector< Float64 >* one[ CH_COUNT ];

            // clouds and the points of their shadows
            if ( s.HasClouds() )
            {
                w.GetCloudPoints().resize( 3 * n ); w.GetCloudShadowPoints().resize( 3 * n ); w.GetCloudCover().assign( n, 0.0 ); w.GetCloudShadow().assign( n, 0.0 );
                for ( UInt32 i=0; i<n; ++i )
                {
                    const CVector3D p = LoadPoint( &w.GetSphereNormals()[ 3 * i ] );
                    StorePoint( frame.m_cloudFrame * p, &w.GetCloudPoints()[ 3 * i ] );
                    const CVector3D shadow = ( p + s.GetCloudShadowOffset() * ( Lp - p.Dot( Lp ) * p ) ).Normalized();
                    StorePoint( frame.m_cloudFrame * shadow, &w.GetCloudShadowPoints()[ 3 * i ] );
                }
                const UInt32 cloud[ 1 ] = { CH_CLOUD };
                one[ CH_CLOUD ] = &w.GetCloudCover();
                source.SampleInto( cloud, 1, s.GetChannelPresence(), &w.GetCloudPoints()[ 0 ], n, one );
                one[ CH_CLOUD ] = &w.GetCloudShadow();
                source.SampleInto( cloud, 1, s.GetChannelPresence(), &w.GetCloudShadowPoints()[ 0 ], n, one );
                for ( UInt32 i=0; i<n; ++i )
                {
                    w.GetCloudCover()[ i ] = Smooth( s.GetCloudCoverage(), s.GetCloudCoverage() + s.GetCloudSoftness(), w.GetCloudCover()[ i ] ) * s.GetCloudOpacity();
                    w.GetCloudShadow()[ i ] = Smooth( s.GetCloudCoverage(), s.GetCloudCoverage() + s.GetCloudSoftness(), w.GetCloudShadow()[ i ] ) * s.GetCloudOpacity();
                }
            }

            const Float64 liquid = s.GetLiquidLevel() + inst.GetLiquidShift();
            for ( UInt32 i=0; i<n; ++i )
            {
                const CVector3D p = LoadPoint( &w.GetSphereNormals()[ 3 * i ] );
                const CVector3D t1 = LoadPoint( &w.GetTangents1()[ 3 * i ] );
                const CVector3D t2 = LoadPoint( &w.GetTangents2()[ 3 * i ] );
                const Float64 e0 = w.GetChannelValues()[ CH_ELEVATION ][ i ];
                const Float64 gx = ( w.GetReliefElevations1()[ i ] - e0 ) / eps, gy = ( w.GetReliefElevations2()[ i ] - e0 ) / eps;
                const bool solid = e0 > liquid;
                const Float64 gxe = solid ? gx : gx * s.GetLiquidBump(), gye = solid ? gy : gy * s.GetLiquidBump();
                const CVector3D nb = ( p - s.GetBump() * ( gxe * t1 + gye * t2 ) ).Normalized();
                const CVector3D nbv = M * nb;
                const Float64 slope = sqrt( gx * gx + gy * gy ) * s.GetBump();
                const Float64 sinLatitude = Clamp( p.y, -1.0, 1.0 );

                TSphereColour albedo;
                Float64 polarCap = 0.0;
                {
                    Float64 pv[ CH_COUNT ];
                    for ( UInt32 c=0; c<CH_COUNT; ++c )
                        pv[ c ] = (size_t) i < w.GetChannelValues()[ c ].size() ? w.GetChannelValues()[ c ][ i ] : 0.0;
                    ShadeAlbedo( s, inst, hueShift, liquid, pv, e0, slope, sinLatitude, solid, albedo, polarCap );
                }

                // light
                const CSphereFrame::CPixel& place = geometry[ i ];
                const Float64 day = place.GetDaylight();
                const Float64 diff = Clamp( ( nbv.Dot( L ) + s.GetWrap() ) / ( 1.0 + s.GetWrap() ), 0.0, 1.0 ) * day;
                const Float64 term = place.GetTerminatorGlow();
                Float64 rgb[ 3 ] = { albedo.r * ( s.GetAmbient() + diff * s.GetLightColour().r ) + albedo.r * term * s.GetTerminator().r,
                                     albedo.g * ( s.GetAmbient() + diff * s.GetLightColour().g ) + albedo.g * term * s.GetTerminator().g,
                                     albedo.b * ( s.GetAmbient() + diff * s.GetLightColour().b ) + albedo.b * term * s.GetTerminator().b };
                if ( s.HasSpecular() && !solid )
                {
                    const Float64 sp = place.GetSpecular() * ( 1.0 - polarCap );
                    rgb[ 0 ] += sp * s.GetSpecColour().r; rgb[ 1 ] += sp * s.GetSpecColour().g; rgb[ 2 ] += sp * s.GetSpecColour().b;
                }
                if ( s.HasClouds() )
                {
                    const Float64 shadow = 1.0 - s.GetCloudShadow() * w.GetCloudShadow()[ i ];
                    const Float64 cl = place.GetCloudLight();
                    const Float64 a = w.GetCloudCover()[ i ];
                    rgb[ 0 ] = rgb[ 0 ] * shadow * ( 1.0 - a ) + s.GetCloudColour().r * cl * a;
                    rgb[ 1 ] = rgb[ 1 ] * shadow * ( 1.0 - a ) + s.GetCloudColour().g * cl * a;
                    rgb[ 2 ] = rgb[ 2 ] * shadow * ( 1.0 - a ) + s.GetCloudColour().b * cl * a;
                }
                if ( s.HasEmissive() && ( !s.NeedsLightsOn() || frame.m_lightsOn ) )
                {
                    Float64 ev = Clamp( w.GetChannelValues()[ CH_EMISSIVE ][ i ], 0.0, 1.0 );
                    if ( s.IsSolidOnly() && !solid )
                        ev = 0.0;
                    if ( ev > 0.0 )
                    {
                        const Float64 k = place.GetEmissiveVisibility();
                        const TSphereColour ec = s.HasEmissiveRamp() ? s.GetEmissiveRamp().Sample( ev ) : s.GetEmissiveColour();
                        const Float64 e = ev * k * s.GetEmissiveStrength();
                        rgb[ 0 ] += e * ec.r; rgb[ 1 ] += e * ec.g; rgb[ 2 ] += e * ec.b;
                    }
                }
                if ( s.HasAtmosphere() )
                {
                    const Float64 a = place.GetRim();
                    rgb[ 0 ] += s.GetAtmosphereColour().r * a; rgb[ 1 ] += s.GetAtmosphereColour().g * a; rgb[ 2 ] += s.GetAtmosphereColour().b * a;
                }
                Float32* px = &w.GetRow()[ 4 * place.GetColumn() ];
                px[ 0 ] = (Float32) rgb[ 0 ]; px[ 1 ] = (Float32) rgb[ 1 ]; px[ 2 ] = (Float32) rgb[ 2 ]; px[ 3 ] = 1.0f;
            }
        }
        // the edge of the disc: coverage, premultiplied
        for ( UInt32 i=0; i<n; ++i )
        {
            const Float32 cover = geometry[ i ].GetCover();
            Float32* px = &w.GetRow()[ 4 * geometry[ i ].GetColumn() ];
            px[ 0 ] *= cover; px[ 1 ] *= cover; px[ 2 ] *= cover; px[ 3 ] = cover;
        }
    }

    AddGlow( frame, yy, &w.GetRow()[ 0 ] );
}

/*-------------------------------------------------------------------------*/

void
CSphereShader::AddGlow( const CSphereFrame& frame, UInt32 yy, Float32* row ) const
{
    const CSphereShadingSettings& s = *m_settings;
    // the glow around the disc: the halo of the atmosphere or the aura of a glowing sphere
    const UInt32 glowBegin = frame.m_glowStart[ yy ], glowEnd = frame.m_glowStart[ yy + 1 ];
    for ( UInt32 k=glowBegin; k<glowEnd; ++k )
    {
        const CSphereFrame::CGlow& g = frame.m_glow[ k ];
        Float32* px = &row[ 4 * g.GetColumn() ];
        Float64 a;
        TSphereColour colour;
        if ( s.IsLuminous() )
        {
            // nothing shows where the disc covers
            if ( px[ 3 ] >= 1.0f )
                continue;
            Float64 body = 0.0;
            if ( g.GetDistance() < 1.0f )
            {
                // the flares: only within the aura, beyond it their part is 0
                const Float64 dn = g.GetDistance();
                const Float64 p1[ 3 ] = { g.GetDirectionX() * 2.0, g.GetDirectionY() * 2.0, dn * 3.0 - frame.m_turn * 3.0 };
                const Float64 p2[ 3 ] = { g.GetDirectionX() * 3.4, g.GetDirectionY() * 3.4, dn * 4.5 - frame.m_turn * 4.2 };
                Float64 f1, f2;
                s.GetAuraNoise1().Sample( p1, 1, 0.0, &f1 );
                s.GetAuraNoise2().Sample( p2, 1, 0.0, &f2 );
                const Float64 flare = pow( Clamp( 0.5 + 0.5 * f1, 0.0, 1.0 ) * Clamp( 0.5 + 0.5 * f2, 0.0, 1.0 ), 1.5 ) * s.GetAuraFlare();
                body = Clamp( pow( ( 1.0 - dn ) * ( 0.25 + 0.6 * flare ), 2.2 ), 0.0, 1.0 );
            }
            a = Clamp( body * 0.35 + g.GetAlpha(), 0.0, 1.0 ) * g.GetEdge() * ( 1.0 - px[ 3 ] );
            colour = s.GetAuraColour();
        }
        else
        {
            a = g.GetAlpha();
            colour = s.GetAtmosphereColour();
        }
        if ( a <= 0.0 )
            continue;
        px[ 0 ] += (Float32) ( a * colour.r );
        px[ 1 ] += (Float32) ( a * colour.g );
        px[ 2 ] += (Float32) ( a * colour.b );
        px[ 3 ] = (Float32) Clamp( px[ 3 ] + a, 0.0, 1.0 );
    }
}

/*-------------------------------------------------------------------------*/

bool
CSphereShader::RenderRowsFloat( const CSphereMap* map, const CSphereFrame& frame, UInt32 first, UInt32 count, Float32* rgba ) const
{GUCEF_TRACE;

    return RenderRowsFloatFrom( map, GUCEF_NULL, frame, first, count, rgba );
}

/*-------------------------------------------------------------------------*/

bool
CSphereShader::RenderRowsFloatFrom( const CSphereMap* map, const CSphereSurface* surface, const CSphereFrame& frame, UInt32 first, UInt32 count, Float32* rgba ) const
{GUCEF_TRACE;

    if ( !m_setup || 0 == frame.m_size || first + count > frame.m_size || GUCEF_NULL == rgba )
        return false;
    if ( GUCEF_NULL != surface && ( 0 == surface->m_height || frame.m_fastHeight != surface->m_height || frame.m_fast.size() != frame.m_pixels.size() ) )
        return false;
    const UInt32 ss = frame.m_supersampling;
    const UInt32 OS = frame.m_size;
    const Float32 weight = 1.0f / (Float32) ( ss * ss );
    CSphereChannelSource source( m_graph, GUCEF_NULL != surface ? GUCEF_NULL : map, frame.m_maxFrequency );
    CSphereRowWork work;
    work.SetSource( &source );
    GUCEF::vector< Float32 > fine;
    if ( GUCEF_NULL != surface )
        fine.resize( (size_t) OS * ss * 4 );
    for ( UInt32 oy=first; oy<first + count; ++oy )
    {
        // the mean of ss x ss fine pixels
        Float32* target = &rgba[ (size_t) ( oy - first ) * OS * 4 ];
        for ( UInt32 i=0; i<OS * 4; ++i )
            target[ i ] = 0.0f;
        for ( UInt32 j=0; j<ss; ++j )
        {
            const Float32* line = GUCEF_NULL;
            if ( GUCEF_NULL != surface )
            {
                RenderFineRowFast( *surface, frame, oy * ss + j, &fine[ 0 ] );
                line = &fine[ 0 ];
            }
            else
            {
                RenderFineRow( map, frame, oy * ss + j, &work );
                line = &work.GetRow()[ 0 ];
            }
            for ( UInt32 xx=0; xx<OS * ss; ++xx )
            {
                Float32* t = &target[ 4 * ( xx / ss ) ];
                const Float32* px = &line[ 4 * xx ];
                t[ 0 ] += px[ 0 ] * weight; t[ 1 ] += px[ 1 ] * weight; t[ 2 ] += px[ 2 ] * weight; t[ 3 ] += px[ 3 ] * weight;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSphereShader::RenderRows( const CSphereMap* map, const CSphereFrame& frame, UInt32 first, UInt32 count, UInt8* rgba ) const
{GUCEF_TRACE;

    if ( !m_setup || 0 == frame.m_size || first + count > frame.m_size || GUCEF_NULL == rgba )
        return false;
    const UInt32 OS = frame.m_size;
    GUCEF::vector< Float32 > row( (size_t) OS * 4 );
    for ( UInt32 oy=first; oy<first + count; ++oy )
    {
        if ( !RenderRowsFloat( map, frame, oy, 1, &row[ 0 ] ) )
            return false;
        ConvertRow( &row[ 0 ], OS, &rgba[ (size_t) ( oy - first ) * OS * 4 ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSphereShader::Render( const CSphereMap* map, const CSphereInstance& instance, Float64 radius, Float64 turn, bool lightsOn, UInt32 supersampling,
                       GUCEF::vector< UInt8 >& rgba, UInt32& size ) const
{GUCEF_TRACE;

    CSphereFrame frame;
    if ( !Prepare( instance, radius, turn, lightsOn, supersampling, frame ) )
        return false;
    size = frame.GetSize();
    rgba.resize( (size_t) size * size * 4 );
    return RenderRows( map, frame, 0, size, &rgba[ 0 ] );
}

/*-------------------------------------------------------------------------*/

bool
CSphereShader::RenderFloat( const CSphereMap* map, const CSphereInstance& instance, Float64 radius, Float64 turn, bool lightsOn, UInt32 supersampling,
                            GUCEF::vector< Float32 >& rgba, UInt32& size ) const
{GUCEF_TRACE;

    CSphereFrame frame;
    if ( !Prepare( instance, radius, turn, lightsOn, supersampling, frame ) )
        return false;
    size = frame.GetSize();
    rgba.resize( (size_t) size * size * 4 );
    return RenderRowsFloat( map, frame, 0, size, &rgba[ 0 ] );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      THE FAST WAY: A BAKED SURFACE                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Where the direction (unit length, in the frame of the sphere) is on a grid of that height: the row above it, how far past that row, and the column in texels */
void
GridPosition( const CVector3D& v, UInt32 height, UInt32& row, Float32& rowWeight, Float32& column )
{
    const Float64 latitude = asin( Clamp( v.y, -1.0, 1.0 ) );
    Float64 r = ( SPHERE_PI / 2.0 - latitude ) / SPHERE_PI * height - 0.5;
    r = Clamp( r, 0.0, (Float64) ( height - 1 ) );
    UInt32 r0 = (UInt32) r;
    if ( r0 + 1 >= height )
        r0 = height - 2;
    row = r0;
    rowWeight = (Float32) ( r - r0 );
    column = (Float32) ( ( atan2( v.x, v.z ) + SPHERE_PI ) / ( 2.0 * SPHERE_PI ) * 2.0 * height - 0.5 );
}

/** The two columns of the grid around a position in texels (wrapped round the sphere) and the weight of the second */
inline void
WrapColumns( Float32 position, Float32 width, UInt32 w, UInt32& x0, UInt32& x1, Float32& fraction )
{
    Float32 p = position - (Float32) floor( (Float64) ( position / width ) ) * width;
    UInt32 i = p > 0.0f ? (UInt32) p : 0;
    if ( i >= w )
    {
        i = 0;
        p = 0.0f;
    }
    x0 = i;
    x1 = i + 1 >= w ? 0 : i + 1;
    fraction = p - (Float32) i;
}

/** Bilinear mix of the values of a texel of the grid: colour (3), the slope (2), liquid and the light of its own */
template< class T >
inline void
MixTexels( const T* a, const T* b, UInt32 x0, UInt32 x1, Float32 wx, Float32 wy, Float32* out )
{
    const Float32 w00 = ( 1.0f - wx ) * ( 1.0f - wy ), w10 = wx * ( 1.0f - wy ), w01 = ( 1.0f - wx ) * wy, w11 = wx * wy;
    const T& t00 = a[ x0 ]; const T& t10 = a[ x1 ]; const T& t01 = b[ x0 ]; const T& t11 = b[ x1 ];
    out[ 0 ] = w00 * t00.GetRed() + w10 * t10.GetRed() + w01 * t01.GetRed() + w11 * t11.GetRed();
    out[ 1 ] = w00 * t00.GetGreen() + w10 * t10.GetGreen() + w01 * t01.GetGreen() + w11 * t11.GetGreen();
    out[ 2 ] = w00 * t00.GetBlue() + w10 * t10.GetBlue() + w01 * t01.GetBlue() + w11 * t11.GetBlue();
    out[ 3 ] = w00 * t00.GetSlopeAlong() + w10 * t10.GetSlopeAlong() + w01 * t01.GetSlopeAlong() + w11 * t11.GetSlopeAlong();
    out[ 4 ] = w00 * t00.GetSlopeAcross() + w10 * t10.GetSlopeAcross() + w01 * t01.GetSlopeAcross() + w11 * t11.GetSlopeAcross();
    out[ 5 ] = w00 * t00.GetLiquid() + w10 * t10.GetLiquid() + w01 * t01.GetLiquid() + w11 * t11.GetLiquid();
    out[ 6 ] = w00 * t00.GetEmissive() + w10 * t10.GetEmissive() + w01 * t01.GetEmissive() + w11 * t11.GetEmissive();
}

inline Float32
MixBytes( const UInt8* a, const UInt8* b, UInt32 x0, UInt32 x1, Float32 wx, Float32 wy )
{
    return ( 1.0f - wy ) * ( ( 1.0f - wx ) * a[ x0 ] + wx * a[ x1 ] ) + wy * ( ( 1.0f - wx ) * b[ x0 ] + wx * b[ x1 ] );
}

}

/*-------------------------------------------------------------------------*/

UInt32
CSphereShader::GetSurfaceHeightFor( Float64 radius, UInt32 maxHeight )
{GUCEF_TRACE;

    UInt32 cap = maxHeight > CSphereSurface::MaxHeight ? CSphereSurface::MaxHeight : maxHeight;
    if ( cap < CSphereSurface::MinHeight )
        cap = CSphereSurface::MinHeight;
    if ( !( radius > 0.0 ) )
        return CSphereSurface::MinHeight;
    const Float64 wanted = ceil( SPHERE_PI * radius / 16.0 ) * 16.0;
    if ( wanted < (Float64) CSphereSurface::MinHeight )
        return CSphereSurface::MinHeight;
    return wanted > (Float64) cap ? cap : (UInt32) wanted;
}

/*-------------------------------------------------------------------------*/

bool
CSphereShader::SetupSurface( Float64 radius, UInt32 maxHeight, CSphereSurface& surface ) const
{GUCEF_TRACE;

    if ( !m_setup )
        return false;
    return surface.Setup( GetSurfaceHeightFor( radius, maxHeight ), m_settings->HasClouds() && !m_settings->IsLuminous() );
}

/*-------------------------------------------------------------------------*/

bool
CSphereShader::BakeSurfaceRows( const CSphereMap* map, const CSphereInstance& inst, Float64 radius, CSphereSurface& surface, UInt32 first, UInt32 count ) const
{GUCEF_TRACE;

    const UInt32 H = surface.m_height, W = surface.m_width;
    if ( !m_setup || 0 == H || first + count > H || !( radius > 0.0 ) )
        return false;
    const CSphereShadingSettings& s = *m_settings;
    const Float64 eps = 1.0 / radius;
    CSphereChannelSource source( m_graph, map, 0.5 * radius * GetAutoSupersampling( radius ) * s.GetDetail() );
    CSphereRowWork w;
    w.SetSource( &source );
    const CSphereHueShift hueShift( inst.GetHueShift(), inst.GetSaturationScale() );
    const Float64 liquid = s.GetLiquidLevel() + inst.GetLiquidShift();
    const Float64 colourRange = (Float64) CSphereSurface::ColourRange;
    CSphereSurface::CTexel* texels = &surface.m_texels[ 0 ];
    w.GetSphereNormals().resize( 3 * (size_t) W );
    w.GetBasePoints().resize( 3 * (size_t) W );
    for ( UInt32 row=first; row<first + count; ++row )
    {
        const Float64 latitude = SPHERE_PI / 2.0 - ( row + 0.5 ) * SPHERE_PI / H;
        const Float64 y = sin( latitude ), ring = cos( latitude );
        for ( UInt32 i=0; i<W; ++i )
        {
            const Float64 longitude = ( i + 0.5 ) / W * 2.0 * SPHERE_PI - SPHERE_PI;
            Float64* p = &w.GetSphereNormals()[ 3 * i ];
            p[ 0 ] = ring * sin( longitude ); p[ 1 ] = y; p[ 2 ] = ring * cos( longitude );
            StorePoint( inst.GetBaseRotation() * LoadPoint( p ), &w.GetBasePoints()[ 3 * i ] );
        }
        const UInt32 used[ 7 ] = { CH_ELEVATION, CH_HUMIDITY, CH_EMISSIVE, CH_TINT, CH_SHADE, CH_GRAIN, CH_SPOTS };
        for ( UInt32 u=0; u<7; ++u )
            w.GetChannelValues()[ used[ u ] ].assign( W, 0.0 );
        CSphereSurface::CTexel* out = &texels[ (size_t) row * W ];

        if ( s.IsLuminous() )
        {
            for ( UInt32 i=0; i<W; ++i )
                w.GetChannelValues()[ CH_GRAIN ][ i ] = 0.5;
            const UInt32 wanted[ 2 ] = { CH_GRAIN, CH_SPOTS };
            source.Sample( wanted, 2, s.GetChannelPresence(), &w.GetBasePoints()[ 0 ], W, w.GetChannelValues() );
            for ( UInt32 i=0; i<W; ++i )
            {
                Float64 rgb[ 3 ];
                LuminousSurfaceColour( s, w.GetChannelValues()[ CH_GRAIN ][ i ], w.GetChannelValues()[ CH_SPOTS ][ i ], rgb );
                out[ i ].SetRed( (UInt16) ( Clamp( rgb[ 0 ] / colourRange, 0.0, 1.0 ) * 65535.0 + 0.5 ) );
                out[ i ].SetGreen( (UInt16) ( Clamp( rgb[ 1 ] / colourRange, 0.0, 1.0 ) * 65535.0 + 0.5 ) );
                out[ i ].SetBlue( (UInt16) ( Clamp( rgb[ 2 ] / colourRange, 0.0, 1.0 ) * 65535.0 + 0.5 ) );
                out[ i ].SetLiquid( 0 );
                out[ i ].SetEmissive( 0 );
                out[ i ].SetSlopeAlong( 0 );
                out[ i ].SetSlopeAcross( 0 );
            }
            continue;
        }

        SampleSurface( source, s, inst, eps, W, w );
        for ( UInt32 i=0; i<W; ++i )
        {
            const Float64 e0 = w.GetChannelValues()[ CH_ELEVATION ][ i ];
            const Float64 gx = ( w.GetReliefElevations1()[ i ] - e0 ) / eps, gy = ( w.GetReliefElevations2()[ i ] - e0 ) / eps;
            const bool solid = e0 > liquid;
            const Float64 gxe = solid ? gx : gx * s.GetLiquidBump(), gye = solid ? gy : gy * s.GetLiquidBump();
            const Float64 slope = sqrt( gx * gx + gy * gy ) * s.GetBump();
            const Float64 sinLatitude = Clamp( w.GetSphereNormals()[ 3 * i + 1 ], -1.0, 1.0 );
            Float64 pv[ CH_COUNT ];
            for ( UInt32 c=0; c<CH_COUNT; ++c )
                pv[ c ] = (size_t) i < w.GetChannelValues()[ c ].size() ? w.GetChannelValues()[ c ][ i ] : 0.0;
            TSphereColour albedo;
            Float64 polarCap = 0.0;
            ShadeAlbedo( s, inst, hueShift, liquid, pv, e0, slope, sinLatitude, solid, albedo, polarCap );
            out[ i ].SetRed( (UInt16) ( Clamp( albedo.r / colourRange, 0.0, 1.0 ) * 65535.0 + 0.5 ) );
            out[ i ].SetGreen( (UInt16) ( Clamp( albedo.g / colourRange, 0.0, 1.0 ) * 65535.0 + 0.5 ) );
            out[ i ].SetBlue( (UInt16) ( Clamp( albedo.b / colourRange, 0.0, 1.0 ) * 65535.0 + 0.5 ) );
            out[ i ].SetSlopeAlong( (Int16) Clamp( s.GetBump() * gxe * CSphereSurface::SlopeScale, -32767.0, 32767.0 ) );
            out[ i ].SetSlopeAcross( (Int16) Clamp( s.GetBump() * gye * CSphereSurface::SlopeScale, -32767.0, 32767.0 ) );
            out[ i ].SetLiquid( (UInt8) ( solid ? 0.0 : Clamp( 1.0 - polarCap, 0.0, 1.0 ) * 255.0 + 0.5 ) );
            Float64 ev = Clamp( w.GetChannelValues()[ CH_EMISSIVE ][ i ], 0.0, 1.0 );
            if ( s.IsSolidOnly() && !solid )
                ev = 0.0;
            out[ i ].SetEmissive( (UInt8) ( ev * 255.0 + 0.5 ) );
        }

        if ( surface.m_clouds && s.HasClouds() )
        {
            // the clouds in the frame of the clouds: the point of the grid is turned by the rotation of the clouds
            w.GetCloudPoints().resize( 3 * (size_t) W );
            w.GetCloudCover().assign( W, 0.0 );
            for ( UInt32 i=0; i<W; ++i )
                StorePoint( inst.GetCloudRotation() * LoadPoint( &w.GetSphereNormals()[ 3 * i ] ), &w.GetCloudPoints()[ 3 * i ] );
            const UInt32 cloud[ 1 ] = { CH_CLOUD };
            GUCEF::vector< Float64 >* one[ CH_COUNT ];
            one[ CH_CLOUD ] = &w.GetCloudCover();
            source.SampleInto( cloud, 1, s.GetChannelPresence(), &w.GetCloudPoints()[ 0 ], W, one );
            UInt8* cl = &surface.m_cloud[ (size_t) row * W ];
            for ( UInt32 i=0; i<W; ++i )
                cl[ i ] = (UInt8) ( Clamp( Smooth( s.GetCloudCoverage(), s.GetCloudCoverage() + s.GetCloudSoftness(), w.GetCloudCover()[ i ] ) * s.GetCloudOpacity(), 0.0, 1.0 ) * 255.0 + 0.5 );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSphereShader::BuildFastGeometry( CSphereFrame& frame, UInt32 height ) const
{GUCEF_TRACE;

    const CSphereShadingSettings& s = *m_settings;
    const CSphereInstance& inst = frame.m_instance;
    const UInt32 S2 = frame.m_size * frame.m_supersampling;
    const Float64 R = frame.m_r;
    const Float64 half = frame.m_half;
    const CVector3D& L = s.GetLight();
    const CMatrix3D& tilt = inst.GetAxisTilt();
    const CMatrix3D spinFromView = tilt.Transposed();
    frame.m_fast.assign( frame.m_pixels.size(), CSphereFrame::CFast() );
    for ( UInt32 yy=0; yy<S2; ++yy )
    {
        const Float64 Y = -( yy + 0.5 - half ) / R;
        for ( UInt32 k=frame.m_pixelStart[ yy ]; k<frame.m_pixelStart[ yy + 1 ]; ++k )
        {
            const CSphereFrame::CPixel& g = frame.m_pixels[ k ];
            CSphereFrame::CFast& f = frame.m_fast[ k ];
            Float64 x = ( g.GetColumn() + 0.5 - half ) / R, y = Y;
            const Float64 len = sqrt( x * x + y * y );
            if ( len > 0.9999 )
            {
                const Float64 sc = 0.9999 / ( len > 1e-9 ? len : 1e-9 );
                x *= sc; y *= sc;
            }
            const CVector3D nv( x, y, g.GetNormalZ() );
            const CVector3D v = spinFromView * nv;                      // the direction in the frame the sphere spins in
            UInt32 gridRow = 0;
            Float32 gridRowWeight = 0.0f, gridColumn = 0.0f;
            GridPosition( v, height, gridRow, gridRowWeight, gridColumn );
            f.SetRow( gridRow );
            f.SetRowWeight( gridRowWeight );
            f.SetColumn( gridColumn );

            // the two directions of the relief at the pixel, as they stand in the view
            const CVector3D t1 = TangentAround( v );
            const CVector3D t2 = v.Cross( t1 );
            f.SetLightAlong( (Float32) ( tilt * t1 ).Dot( L ) );
            f.SetLightAcross( (Float32) ( tilt * t2 ).Dot( L ) );

            f.SetShadowRow( gridRow );
            f.SetShadowRowWeight( gridRowWeight );
            f.SetShadowColumn( gridColumn );
            if ( s.HasClouds() )
            {
                const CVector3D shadow = ( nv + s.GetCloudShadowOffset() * ( L - nv.Dot( L ) * nv ) ).Normalized();
                GridPosition( spinFromView * shadow, height, gridRow, gridRowWeight, gridColumn );
                f.SetShadowRow( gridRow );
                f.SetShadowRowWeight( gridRowWeight );
                f.SetShadowColumn( gridColumn );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CSphereShader::PrepareFast( const CSphereInstance& inst, Float64 radius, Float64 turn, bool lightsOn, UInt32 supersampling,
                            const CSphereSurface& surface, CSphereFrame& frame ) const
{GUCEF_TRACE;

    if ( 0 == surface.m_height || !Prepare( inst, radius, turn, lightsOn, supersampling, frame ) )
        return false;
    const CSphereShadingSettings& s = *m_settings;
    if ( frame.m_fastBuilds != frame.m_geometryBuilds || frame.m_fastHeight != surface.m_height || frame.m_fast.size() != frame.m_pixels.size() )
    {
        BuildFastGeometry( frame, surface.m_height );
        frame.m_fastBuilds = frame.m_geometryBuilds;
        frame.m_fastHeight = surface.m_height;
    }

    // how far the longitude of the grid moves: the sphere turns one way, the clouds drift on from there
    const CVector3D axis( 0.0, 0.0, 1.0 ), unitY( 0.0, 1.0, 0.0 );
    const CVector3D a = RotationAboutAxis( unitY, ( turn + inst.GetPhase() ) * 2.0 * SPHERE_PI ) * axis;
    const CVector3D b = RotationAboutAxis( unitY, turn * 2.0 * SPHERE_PI * ( inst.GetCloudSpeed() - 1.0 ) * s.GetCloudDrift() ) * axis;
    const Float64 phi = atan2( a.x, a.z ), phiCloud = atan2( b.x, b.z );
    frame.m_surfaceTurns = -phi / ( 2.0 * SPHERE_PI );
    frame.m_cloudTurns = ( phiCloud - phi ) / ( 2.0 * SPHERE_PI );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSphereShader::RenderFineRowFast( const CSphereSurface& surface, const CSphereFrame& frame, UInt32 yy, Float32* row ) const
{
    const CSphereShadingSettings& s = *m_settings;
    const UInt32 S2 = frame.m_size * frame.m_supersampling;
    for ( UInt32 i=0; i<S2 * 4; ++i )
        row[ i ] = 0.0f;

    const UInt32 begin = frame.m_pixelStart[ yy ];
    const UInt32 n = frame.m_pixelStart[ yy + 1 ] - begin;
    if ( n > 0 )
    {
        const CSphereFrame::CPixel* geometry = &frame.m_pixels[ begin ];
        const CSphereFrame::CFast* fast = &frame.m_fast[ begin ];
        const UInt32 W = surface.m_width;
        const Float32 width = (Float32) W;
        const Float32 shift = (Float32) ( frame.m_surfaceTurns * W );
        const Float32 cloudShift = (Float32) ( frame.m_cloudTurns * W );
        const CSphereSurface::CTexel* texels = &surface.m_texels[ 0 ];
        const Float32 colourScale = CSphereSurface::ColourRange / 65535.0f;
        if ( s.IsLuminous() )
        {
            const Float32 hot[ 3 ] = { (Float32) s.GetLuminousHot().r, (Float32) s.GetLuminousHot().g, (Float32) s.GetLuminousHot().b };
            const Float32 exposure = (Float32) s.GetExposure(), exposureScale = (Float32) s.GetExposureScale();
            for ( UInt32 i=0; i<n; ++i )
            {
                const CSphereFrame::CPixel& g = geometry[ i ];
                const CSphereFrame::CFast& f = fast[ i ];
                UInt32 x0, x1;
                Float32 wx;
                WrapColumns( f.GetColumn() + shift, width, W, x0, x1, wx );
                const CSphereSurface::CTexel* ra = texels + (size_t) f.GetRow() * W;
                Float32 v[ 7 ];
                MixTexels( ra, ra + W, x0, x1, wx, f.GetRowWeight(), v );
                Float32* p = &row[ 4 * g.GetColumn() ];
                const Float32 limb = g.GetLimb();
                for ( UInt32 k=0; k<3; ++k )
                {
                    const Float32 tinted = v[ k ] * colourScale * limb * ( hot[ k ] + ( 1.0f - hot[ k ] ) * limb );
                    p[ k ] = MATH::Clamp01( ( 1.0f - (Float32) exp( (Float64) ( -exposure * tinted ) ) ) * exposureScale );
                }
                p[ 3 ] = 1.0f;
            }
        }
        else
        {
            const Float32 wrap = (Float32) s.GetWrap(), invWrap = 1.0f / (Float32) ( 1.0 + s.GetWrap() );
            const Float32 ambient = (Float32) s.GetAmbient();
            const Float32 lightColour[ 3 ] = { (Float32) s.GetLightColour().r, (Float32) s.GetLightColour().g, (Float32) s.GetLightColour().b };
            const Float32 terminator[ 3 ] = { (Float32) s.GetTerminator().r, (Float32) s.GetTerminator().g, (Float32) s.GetTerminator().b };
            const Float32 slopeInv = 1.0f / CSphereSurface::SlopeScale;
            const bool glint = s.HasSpecular();
            const Float32 specColour[ 3 ] = { (Float32) s.GetSpecColour().r, (Float32) s.GetSpecColour().g, (Float32) s.GetSpecColour().b };
            const UInt8* clouds = surface.m_cloud.empty() ? GUCEF_NULL : &surface.m_cloud[ 0 ];
            const bool withClouds = s.HasClouds() && GUCEF_NULL != clouds;
            const Float32 cloudShadow = (Float32) s.GetCloudShadow();
            const Float32 cloudColour[ 3 ] = { (Float32) s.GetCloudColour().r, (Float32) s.GetCloudColour().g, (Float32) s.GetCloudColour().b };
            const bool withEmissive = s.HasEmissive() && ( !s.NeedsLightsOn() || frame.m_lightsOn );
            const Float32 emissiveColour[ 3 ] = { (Float32) s.GetEmissiveColour().r, (Float32) s.GetEmissiveColour().g, (Float32) s.GetEmissiveColour().b };
            const bool lut = s.HasEmissiveRamp() && s.GetEmissiveLut().size() == 256;
            const Float32 emissiveStrength = (Float32) s.GetEmissiveStrength();
            const bool withAtmosphere = s.HasAtmosphere();
            const Float32 atmosphereColour[ 3 ] = { (Float32) s.GetAtmosphereColour().r, (Float32) s.GetAtmosphereColour().g, (Float32) s.GetAtmosphereColour().b };
            for ( UInt32 i=0; i<n; ++i )
            {
                const CSphereFrame::CPixel& g = geometry[ i ];
                const CSphereFrame::CFast& f = fast[ i ];
                UInt32 x0, x1;
                Float32 wx;
                WrapColumns( f.GetColumn() + shift, width, W, x0, x1, wx );
                const CSphereSurface::CTexel* ra = texels + (size_t) f.GetRow() * W;
                Float32 v[ 7 ];
                MixTexels( ra, ra + W, x0, x1, wx, f.GetRowWeight(), v );
                const Float32 albedo[ 3 ] = { v[ 0 ] * colourScale, v[ 1 ] * colourScale, v[ 2 ] * colourScale };

                // light: the relief tilts the normal along the two directions of the surface
                const Float32 ax = v[ 3 ] * slopeInv, ay = v[ 4 ] * slopeInv;
                const Float32 invn = 1.0f / (Float32) sqrt( (Float64) ( 1.0f + ax * ax + ay * ay ) );
                const Float32 dotn = ( g.GetLightFacing() - ax * f.GetLightAlong() - ay * f.GetLightAcross() ) * invn;
                const Float32 diff = MATH::Clamp01( ( dotn + wrap ) * invWrap ) * g.GetDaylight();
                Float32 rgb[ 3 ];
                for ( UInt32 k=0; k<3; ++k )
                    rgb[ k ] = albedo[ k ] * ( ambient + diff * lightColour[ k ] + g.GetTerminatorGlow() * terminator[ k ] );
                if ( glint )
                {
                    const Float32 sp = g.GetSpecular() * v[ 5 ] * ( 1.0f / 255.0f );
                    rgb[ 0 ] += sp * specColour[ 0 ]; rgb[ 1 ] += sp * specColour[ 1 ]; rgb[ 2 ] += sp * specColour[ 2 ];
                }
                if ( withClouds )
                {
                    UInt32 c0, c1, s0, s1;
                    Float32 cx, sx;
                    WrapColumns( f.GetColumn() + cloudShift, width, W, c0, c1, cx );
                    WrapColumns( f.GetShadowColumn() + cloudShift, width, W, s0, s1, sx );
                    const UInt8* ca = clouds + (size_t) f.GetRow() * W;
                    const UInt8* cs = clouds + (size_t) f.GetShadowRow() * W;
                    const Float32 a = MixBytes( ca, ca + W, c0, c1, cx, f.GetRowWeight() ) * ( 1.0f / 255.0f );
                    const Float32 shade = MixBytes( cs, cs + W, s0, s1, sx, f.GetShadowRowWeight() ) * ( 1.0f / 255.0f );
                    const Float32 shadow = 1.0f - cloudShadow * shade;
                    for ( UInt32 k=0; k<3; ++k )
                        rgb[ k ] = rgb[ k ] * shadow * ( 1.0f - a ) + cloudColour[ k ] * g.GetCloudLight() * a;
                }
                if ( withEmissive && v[ 6 ] > 0.0f )
                {
                    const Float32 ev = MATH::Clamp01( v[ 6 ] * ( 1.0f / 255.0f ) );
                    const Float32 e = ev * g.GetEmissiveVisibility() * emissiveStrength;
                    if ( lut )
                    {
                        const TSphereColour& ec = s.GetEmissiveLut()[ (UInt32) ( ev * 255.0f + 0.5f ) ];
                        rgb[ 0 ] += e * (Float32) ec.r; rgb[ 1 ] += e * (Float32) ec.g; rgb[ 2 ] += e * (Float32) ec.b;
                    }
                    else
                    {
                        rgb[ 0 ] += e * emissiveColour[ 0 ]; rgb[ 1 ] += e * emissiveColour[ 1 ]; rgb[ 2 ] += e * emissiveColour[ 2 ];
                    }
                }
                if ( withAtmosphere )
                {
                    rgb[ 0 ] += atmosphereColour[ 0 ] * g.GetRim(); rgb[ 1 ] += atmosphereColour[ 1 ] * g.GetRim(); rgb[ 2 ] += atmosphereColour[ 2 ] * g.GetRim();
                }
                Float32* px = &row[ 4 * g.GetColumn() ];
                px[ 0 ] = rgb[ 0 ]; px[ 1 ] = rgb[ 1 ]; px[ 2 ] = rgb[ 2 ]; px[ 3 ] = 1.0f;
            }
        }
        // the edge of the disc: coverage, premultiplied
        for ( UInt32 i=0; i<n; ++i )
        {
            const Float32 cover = geometry[ i ].GetCover();
            Float32* px = &row[ 4 * geometry[ i ].GetColumn() ];
            px[ 0 ] *= cover; px[ 1 ] *= cover; px[ 2 ] *= cover; px[ 3 ] = cover;
        }
    }
    AddGlow( frame, yy, row );
}

/*-------------------------------------------------------------------------*/

bool
CSphereShader::RenderRowsFloatFast( const CSphereSurface& surface, const CSphereFrame& frame, UInt32 first, UInt32 count, Float32* rgba ) const
{GUCEF_TRACE;

    return RenderRowsFloatFrom( GUCEF_NULL, &surface, frame, first, count, rgba );
}

/*-------------------------------------------------------------------------*/

bool
CSphereShader::RenderRowsFast( const CSphereSurface& surface, const CSphereFrame& frame, UInt32 first, UInt32 count, UInt8* rgba ) const
{GUCEF_TRACE;

    if ( !m_setup || 0 == frame.m_size || first + count > frame.m_size || GUCEF_NULL == rgba )
        return false;
    const UInt32 OS = frame.m_size;
    GUCEF::vector< Float32 > row( (size_t) OS * 4 );
    for ( UInt32 oy=first; oy<first + count; ++oy )
    {
        if ( !RenderRowsFloatFrom( GUCEF_NULL, &surface, frame, oy, 1, &row[ 0 ] ) )
            return false;
        ConvertRow( &row[ 0 ], OS, &rgba[ (size_t) ( oy - first ) * OS * 4 ] );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      GPU                                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/*-------------------------------------------------------------------------*/

/** A number as a GLSL float literal, the same in every locale */
CORE::CString
GlslNumber( Float64 value )
{GUCEF_TRACE;

    if ( !( value == value ) )
        value = 0.0;
    if ( value > 1e30 )
        value = 1e30;
    if ( value < -1e30 )
        value = -1e30;
    CORE::CString text = CORE::Float64ToRoundTripString( value );
    if ( text.IsNULLOrEmpty() )
        return "0.0";
    if ( 0 > text.HasChar( '.' ) && 0 > text.HasChar( 'e' ) && 0 > text.HasChar( 'E' ) )
        text += ".0";
    return text;
}

CORE::CString
GlslColour( const TSphereColour& c )
{
    return "vec3( " + GlslNumber( c.r ) + ", " + GlslNumber( c.g ) + ", " + GlslNumber( c.b ) + " )";
}

/** A function vec3 name( float x ) that gives the colour of the stops as Ramp() does */
void
EmitRamp( CORE::CString& out, const char* name, const CSphereColourRamp& stops )
{
    out += "vec3 " + CORE::CString( name ) + "( float x )\n{\n";
    if ( stops.IsEmpty() )
    {
        out += "    return vec3( 0.0 );\n}\n\n";
        return;
    }
    out += "    if ( x <= " + GlslNumber( stops.GetStopPosition( 0 ) ) + " ) return " + GlslColour( stops.GetStopColour( 0 ) ) + ";\n";
    for ( UInt32 k=1; k<stops.GetStopCount(); ++k )
    {
        const Float64 span = stops.GetStopPosition( k ) - stops.GetStopPosition( k - 1 );
        out += "    if ( x <= " + GlslNumber( stops.GetStopPosition( k ) ) + " ) return ";
        if ( span <= 0.0 )
            out += GlslColour( stops.GetStopColour( k ) ) + ";\n";
        else
            out += "mix( " + GlslColour( stops.GetStopColour( k - 1 ) ) + ", " + GlslColour( stops.GetStopColour( k ) ) + ", ( x - " +
                   GlslNumber( stops.GetStopPosition( k - 1 ) ) + " ) / " + GlslNumber( span ) + " );\n";
    }
    out += "    return " + GlslColour( stops.GetStopColour( stops.GetStopCount() - 1 ) ) + ";\n}\n\n";
}

const char* const g_glslComponents[ 4 ] = { "r", "g", "b", "a" };

/** The GLSL of the value of a channel in a texel of its texture: a call of its decoder (EmitDecoders()) */
CORE::CString
GlslChannel( const CSphereGpuLayout& layout, UInt32 channel, const CORE::CString& texel, const char* fallback )
{
    if ( layout.GetSlot( channel ) < 0 )
        return fallback;
    return "sphere_Channel" + CORE::ToString( channel ) + "( " + texel + " )";
}

/** Per channel the program reads: float sphere_ChannelN( vec4 texel ), its value from the bytes of its texel and its range */
void
EmitDecoders( CORE::CString& out, const CSphereGpuLayout& layout )
{
    for ( UInt32 c=0; c<CH_COUNT; ++c )
    {
        const Int32 slot = layout.GetSlot( c );
        if ( slot < 0 )
            continue;
        const CORE::CString range = "sphere_Range[ " + CORE::ToString( c ) + " ]";
        out += "float sphere_Channel" + CORE::ToString( c ) + "( vec4 t )\n{\n    return " + range + ".x + " + range + ".y * ";
        if ( layout.IsWide( c ) )
            out += "dot( vec2( t." + CORE::CString( g_glslComponents[ slot % 4 ] ) + ", t." + g_glslComponents[ ( slot + 1 ) % 4 ] +
                   " ), vec2( 65280.0 / 65535.0, 255.0 / 65535.0 ) );\n}\n\n";
        else
            out += "t." + CORE::CString( g_glslComponents[ slot % 4 ] ) + ";\n}\n\n";
    }
}

/** The texture of a channel, which the layout must have */
CORE::CString
GlslMapOf( const CSphereGpuLayout& layout, UInt32 channel )
{
    return "sphere_Map" + CORE::ToString( (UInt32) layout.GetSlot( channel ) / 4 );
}

/** The value of a channel in a direction: a texture fetch of its own */
CORE::CString
GlslChannelAt( const CSphereGpuLayout& layout, UInt32 channel, const CORE::CString& direction, const char* fallback )
{
    if ( layout.GetSlot( channel ) < 0 )
        return fallback;
    return GlslChannel( layout, channel, "textureLod( " + GlslMapOf( layout, channel ) + ", " + direction + ", lod )", fallback );
}

/** The value of a channel at the point of the pixel, from the texels m0, m1 .. fetched there */
CORE::CString
GlslChannelHere( const CSphereGpuLayout& layout, UInt32 channel, const char* fallback )
{
    if ( layout.GetSlot( channel ) < 0 )
        return fallback;
    return GlslChannel( layout, channel, "m" + CORE::ToString( (UInt32) layout.GetSlot( channel ) / 4 ), fallback );
}

const char* const g_glslCommon =
    "float sphere_Smooth( float e0, float e1, float x )\n"
    "{\n"
    "    float t = clamp( ( x - e0 ) / ( e1 - e0 ), 0.0, 1.0 );\n"
    "    return t * t * ( 3.0 - 2.0 * t );\n"
    "}\n\n";

/** Gradient noise of integer hashes (no sin(): it is not precise on all GPUs), for the flares of an aura: like, not equal to, the CPU */
const char* const g_glslNoise =
    "uint sphere_Hash( uvec3 v )\n"
    "{\n"
    "    v = v * 1664525u + 1013904223u;\n"
    "    v.x += v.y * v.z; v.y += v.z * v.x; v.z += v.x * v.y;\n"
    "    v ^= v >> 16u;\n"
    "    v.x += v.y * v.z; v.y += v.z * v.x; v.z += v.x * v.y;\n"
    "    return v.x ^ v.y ^ v.z;\n"
    "}\n\n"
    "float sphere_Corner( ivec3 c, vec3 f, uint seed )\n"
    "{\n"
    "    uint h = sphere_Hash( uvec3( c ) + uvec3( seed * 747796405u, seed * 2891336453u, seed * 277803737u ) );\n"
    "    vec3 g = vec3( float( h & 1023u ), float( ( h >> 10u ) & 1023u ), float( ( h >> 20u ) & 1023u ) ) / 511.5 - 1.0;\n"
    "    return dot( g, f );\n"
    "}\n\n"
    "float sphere_Noise( vec3 p, uint seed )\n"
    "{\n"
    "    vec3 i = floor( p );\n"
    "    vec3 f = p - i;\n"
    "    ivec3 c = ivec3( i );\n"
    "    vec3 u = f * f * f * ( f * ( f * 6.0 - 15.0 ) + 10.0 );\n"
    "    float x00 = mix( sphere_Corner( c, f, seed ), sphere_Corner( c + ivec3( 1, 0, 0 ), f - vec3( 1.0, 0.0, 0.0 ), seed ), u.x );\n"
    "    float x10 = mix( sphere_Corner( c + ivec3( 0, 1, 0 ), f - vec3( 0.0, 1.0, 0.0 ), seed ), sphere_Corner( c + ivec3( 1, 1, 0 ), f - vec3( 1.0, 1.0, 0.0 ), seed ), u.x );\n"
    "    float x01 = mix( sphere_Corner( c + ivec3( 0, 0, 1 ), f - vec3( 0.0, 0.0, 1.0 ), seed ), sphere_Corner( c + ivec3( 1, 0, 1 ), f - vec3( 1.0, 0.0, 1.0 ), seed ), u.x );\n"
    "    float x11 = mix( sphere_Corner( c + ivec3( 0, 1, 1 ), f - vec3( 0.0, 1.0, 1.0 ), seed ), sphere_Corner( c + ivec3( 1, 1, 1 ), f - vec3( 1.0, 1.0, 1.0 ), seed ), u.x );\n"
    "    return mix( mix( x00, x10, u.y ), mix( x01, x11, u.y ), u.z );\n"
    "}\n\n"
    "float sphere_Fractal( vec3 p, uint seed )\n"
    "{\n"
    "    float sum = 0.0, amplitude = 1.0;\n"
    "    for ( int o=0; o<4; ++o )\n"
    "    {\n"
    "        sum += amplitude * sphere_Noise( p, seed + uint( o ) );\n"
    "        p *= 2.0;\n"
    "        amplitude *= 0.5;\n"
    "    }\n"
    "    return sum / 1.875;\n"
    "}\n\n";

/**
 *  The supersampled pixel: the mean of ss x ss samples of sphere_Shade(). The full level of the maps up to the face size
 *  GetMapSizeFor() gives for the radius, which may be twice as fine as the pixels, as the CPU samples them; a smaller level of a
 *  map finer than that
 */
const char* const g_glslMain =
    "vec4 SphereColour( vec2 uv, vec2 size )\n"
    "{\n"
    "    float Rpx = sphere_Disc.x * size.x;\n"
    "    if ( !( Rpx > 0.0 ) )\n"
    "        return vec4( 0.0 );\n"
    "    int ss = Rpx + 1e-3 < 12.0 ? 3 : ( Rpx + 1e-3 < 80.0 ? 2 : 1 );\n"
    "    if ( sphere_Disc.w >= 1.0 )\n"
    "        ss = min( ss, int( sphere_Disc.w ) );\n"
    "    float fs = float( ss );\n"
    "    float R = Rpx * fs;\n"
    "    float lod = max( log2( sphere_FaceSize / ( 4.4 * R ) ), 0.0 );\n"
    "    vec2 base = uv * size - sphere_Centre * size - 0.5;\n"
    "    vec4 sum = vec4( 0.0 );\n"
    "    for ( int j=0; j<3; ++j )\n"
    "    {\n"
    "        if ( j >= ss )\n"
    "            break;\n"
    "        for ( int k=0; k<3; ++k )\n"
    "        {\n"
    "            if ( k >= ss )\n"
    "                break;\n"
    "            vec2 f = ( base + ( vec2( float( k ), float( j ) ) + 0.5 ) / fs ) / Rpx;\n"
    "            sum += sphere_Shade( vec2( f.x, -f.y ), R, lod );\n"
    "        }\n"
    "    }\n"
    "    sum /= fs * fs;\n"
    "    return vec4( clamp( sum.rgb, vec3( 0.0 ), vec3( sum.a ) ), sum.a );\n"
    "}\n";

/** The matrix as the 9 numbers of a GLSL mat3 ( column after column ) */
void
PutMatrix( const CMatrix3D& m, GUCEF::vector< Float32 >& values )
{
    for ( UInt32 column=0; column<3; ++column )
        for ( UInt32 row=0; row<3; ++row )
            values.push_back( (Float32) m( row, column ) );
}

void
AddUniform( CSphereGpuProgram& program, const char* name, UInt32 size, UInt32 count )
{
    CSphereGpuUniform u;
    u.SetName( name );
    u.SetValuesPerElement( size );
    u.SetElementCount( count );
    program.GetUniforms().push_back( u );
    program.SetValueCount( program.GetValueCount() + ( size * count ) );
}

/** The direction of the centre of a texel of a face of a GL cube map ( +X, -X, +Y, -Y, +Z, -Z ), row j from t = 0 */
void
GlCubeDirection( UInt32 face, UInt32 i, UInt32 j, UInt32 n, Float64* d )
{
    const Float64 sc = 2.0 * ( i + 0.5 ) / n - 1.0, tc = 2.0 * ( j + 0.5 ) / n - 1.0;
    switch ( face )
    {
        case 0: d[ 0 ] = 1.0; d[ 1 ] = -tc; d[ 2 ] = -sc; break;
        case 1: d[ 0 ] = -1.0; d[ 1 ] = -tc; d[ 2 ] = sc; break;
        case 2: d[ 0 ] = sc; d[ 1 ] = 1.0; d[ 2 ] = tc; break;
        case 3: d[ 0 ] = sc; d[ 1 ] = -1.0; d[ 2 ] = -tc; break;
        case 4: d[ 0 ] = sc; d[ 1 ] = -tc; d[ 2 ] = 1.0; break;
        default: d[ 0 ] = -sc; d[ 1 ] = -tc; d[ 2 ] = -1.0; break;
    }
}

}

/*-------------------------------------------------------------------------*/

bool
CSphereShader::GetGpuProgram( CSphereGpuProgram& program ) const
{GUCEF_TRACE;

    program = CSphereGpuProgram();
    if ( !m_setup )
        return false;
    const CSphereShadingSettings& s = *m_settings;
    CSphereGpuLayout layout;
    layout.Build( s );

    for ( UInt32 t=0; t<layout.GetTextureCount(); ++t )
        program.GetSamplers().push_back( "sphere_Map" + CORE::ToString( t ) );
    AddUniform( program, "sphere_View", 9, 1 );         // sphere -> view
    AddUniform( program, "sphere_Base", 9, 1 );
    AddUniform( program, "sphere_Overlay", 9, 1 );
    AddUniform( program, "sphere_Cloud", 9, 1 );
    AddUniform( program, "sphere_Hue", 9, 1 );
    AddUniform( program, "sphere_Light", 3, 1 );        // in the view
    AddUniform( program, "sphere_Disc", 4, 1 );         // radius / side of the picture, turn, lightsOn, most supersampling
    AddUniform( program, "sphere_Vary", 4, 1 );         // liquid level, threshold of the polar caps, ramp shift, ramp scale
    AddUniform( program, "sphere_FaceSize", 1, 1 );
    AddUniform( program, "sphere_Centre", 1, 1 );       // where the centre is in the picture, 0 .. 1, as Render() puts it
    AddUniform( program, "sphere_Range", 2, CH_COUNT ); // per channel the value of 0 and the span to 1

    CORE::CString& o = program.GetSource();
    o = "// the sphere shader of GUCEF VECTORGFX, made for one recipe with its parameters\n\n";
    o += g_glslCommon;
    EmitDecoders( o, layout );
    CORE::CString fetch;
    for ( UInt32 t=0; t<layout.GetTextureCount(); ++t )
        fetch += "        vec4 m" + CORE::ToString( t ) + " = textureLod( sphere_Map" + CORE::ToString( t ) + ", q, lod );\n";

    const CORE::CString head =
        "vec4 sphere_Shade( vec2 P, float R, float lod )\n"
        "{\n"
        "    vec4 colour = vec4( 0.0 );\n"
        "    float d = length( P );\n"
        "    vec3 L = sphere_Light;\n"
        "    if ( d < 1.0 + 1.0 / R )\n"
        "    {\n"
        "        vec2 xy = d > 0.9999 ? P * ( 0.9999 / max( d, 1e-9 ) ) : P;\n"
        "        float nz = sqrt( max( 1.0 - dot( xy, xy ), 0.0 ) );\n"
        "        vec3 nv = vec3( xy, nz );\n"
        "        float geo = dot( nv, L );\n"
        "        float cover = clamp( ( 1.0 - d ) * R + 0.5, 0.0, 1.0 );\n"
        "        vec3 p = nv * sphere_View;\n"
        "        vec3 q = sphere_Base * p;\n";

    if ( s.IsLuminous() )
    {
        o += g_glslNoise;
        o += head;
        o += fetch;
        o += "        float heat = clamp( " + GlslChannelHere( layout, CH_GRAIN, "0.5" ) + ", 0.0, 1.0 );\n";
        o += "        float lane = 1.0 - 0.35 * " + GlslNumber( s.GetGrain() ) + " * ( 1.0 - heat );\n";
        o += "        float top = " + GlslNumber( s.GetGrain() ) + " * heat * heat;\n";
        o += "        vec3 c = " + GlslColour( s.GetLuminousColour() ) + " * lane + ( " + GlslColour( s.GetLuminousCore() ) + " - " + GlslColour( s.GetLuminousColour() ) + " ) * top;\n";
        o += "        float sm = clamp( " + GlslChannelHere( layout, CH_SPOTS, "0.0" ) + ", 0.0, 1.0 ) * " + GlslNumber( s.GetSpotAmount() ) + ";\n";
        o += "        float umbra = sphere_Smooth( 0.45, 0.9, sm );\n"
             "        float dark = ( 1.0 - 0.45 * sm ) * ( 1.0 - 0.6 * umbra );\n";
        o += "        float limb = clamp( pow( nz, " + GlslNumber( s.GetLimb() ) + " ), 0.45, 1.0 );\n";
        o += "        vec3 hot = " + GlslColour( s.GetLuminousHot() ) + ";\n"
             "        vec3 tinted = c * dark * limb * ( hot + ( 1.0 - hot ) * limb );\n";
        o += "        vec3 rgb = clamp( ( 1.0 - exp( " + GlslNumber( -s.GetExposure() ) + " * tinted ) ) * " + GlslNumber( s.GetExposureScale() ) + ", 0.0, 1.0 );\n";
        o += "        colour = vec4( rgb * cover, cover );\n"
             "    }\n";
        // the aura, wherever the disc does not cover all of the pixel
        o += "    if ( colour.a < 1.0 )\n"
             "    {\n"
             "        float dd = max( d, 1e-9 );\n"
             "        float dout = max( d - 1.0, 0.0 );\n";
        o += "        float dn = clamp( ( d - 1.0 ) / " + GlslNumber( s.GetAuraSize() ) + ", 0.0, 1.0 );\n";
        o += "        vec2 dir = P / dd;\n";
        o += "        float glow = pow( exp( -dout / " + GlslNumber( s.GetAuraSize() * 0.35 ) + " ), 1.5 ) * " + GlslNumber( s.GetAuraBloom() * 0.42 ) + ";\n";
        o += "        float edge = clamp( ( d - 1.0 ) * R + 1.0, 0.0, 1.0 );\n"
             "        float body = 0.0;\n"
             "        if ( dn < 1.0 )\n"
             "        {\n"
             "            float turn = sphere_Disc.y;\n"
             "            float f1 = sphere_Fractal( vec3( dir * 2.0, dn * 3.0 - turn * 3.0 ), 77u );\n"
             "            float f2 = sphere_Fractal( vec3( dir * 3.4, dn * 4.5 - turn * 4.2 ), 78u );\n";
        o += "            float flare = pow( clamp( 0.5 + 0.5 * f1, 0.0, 1.0 ) * clamp( 0.5 + 0.5 * f2, 0.0, 1.0 ), 1.5 ) * " + GlslNumber( s.GetAuraFlare() ) + ";\n";
        o += "            body = clamp( pow( ( 1.0 - dn ) * ( 0.25 + 0.6 * flare ), 2.2 ), 0.0, 1.0 );\n"
             "        }\n"
             "        float a = clamp( body * 0.35 + glow, 0.0, 1.0 ) * edge * ( 1.0 - colour.a );\n";
        o += "        if ( a > 0.0 )\n"
             "        {\n"
             "            colour.rgb += a * " + GlslColour( s.GetAuraColour() ) + ";\n"
             "            colour.a = clamp( colour.a + a, 0.0, 1.0 );\n"
             "        }\n"
             "    }\n"
             "    return colour;\n"
             "}\n\n";
        o += g_glslMain;
        return true;
    }

    // the colours of the surface
    if ( s.IsRampMode() )
    {
        EmitRamp( o, "sphere_Ramp", s.GetRampStops() );
    }
    else
    {
        for ( size_t k=0; k<s.GetSliceCount(); ++k )
        {
            EmitRamp( o, ( "sphere_Dry" + CORE::ToString( (UInt32) k ) ).C_String(), s.GetSliceDry( k ) );
            EmitRamp( o, ( "sphere_Wet" + CORE::ToString( (UInt32) k ) ).C_String(), s.GetSliceWet( k ) );
        }
        o += "vec3 sphere_Land( float h, float m, float T )\n{\n";
        o += "    float Tc = clamp( T, " + GlslNumber( s.GetSliceMin() ) + ", " + GlslNumber( s.GetSliceMax() ) + " );\n";
        o += "    vec3 solid = vec3( 0.0 );\n"
             "    float w;\n";
        const size_t count = s.GetSliceCount();
        for ( size_t k=0; k<count; ++k )
        {
            const CORE::CString index = CORE::ToString( (UInt32) k );
            if ( count > 1 )
            {
                const Float64 tk = s.GetSliceTemperature( k );
                const Float64 lo = k > 0 ? s.GetSliceTemperature( k - 1 ) : tk - 1e-6;
                const Float64 hi = k + 1 < count ? s.GetSliceTemperature( k + 1 ) : tk + 1e-6;
                o += "    w = Tc <= " + GlslNumber( tk ) + " ? clamp( ( Tc - " + GlslNumber( lo ) + " ) / " + GlslNumber( tk - lo > 1e-6 ? tk - lo : 1e-6 ) +
                     ", 0.0, 1.0 ) : clamp( ( " + GlslNumber( hi ) + " - Tc ) / " + GlslNumber( hi - tk > 1e-6 ? hi - tk : 1e-6 ) + ", 0.0, 1.0 );\n";
            }
            else
            {
                o += "    w = 1.0;\n";
            }
            o += "    if ( w > 0.0 )\n"
                 "        solid += w * mix( sphere_Dry" + index + "( h ), sphere_Wet" + index + "( h ), m );\n";
        }
        o += "    return solid;\n}\n\n";
        if ( s.HasWater() )
            EmitRamp( o, "sphere_Water", s.GetLiquidStops() );
    }
    if ( s.HasEmissive() && s.HasEmissiveRamp() )
        EmitRamp( o, "sphere_EmissiveRamp", s.GetEmissiveRamp() );

    o += head;
    o += fetch;
    o += "        float day = sphere_Smooth( -0.10, 0.22, geo );\n";

    // the relief: the elevation at two neighbours along the surface
    o += "        float e0 = " + GlslChannelHere( layout, CH_ELEVATION, "0.0" ) + ";\n"
         "        float eps = 1.0 / R;\n"
         "        vec3 t1 = vec3( p.z, 0.0, -p.x );\n"
         "        float t1n = length( t1.xz );\n"
         "        t1 = t1n > 1e-6 ? t1 / t1n : vec3( 1.0, 0.0, 0.0 );\n"
         "        vec3 t2 = cross( p, t1 );\n"
         "        vec3 q1 = normalize( p + eps * t1 );\n"
         "        vec3 q2 = normalize( p + eps * t2 );\n";
    o += "        float e1 = " + GlslChannelAt( layout, CH_ELEVATION, "sphere_Base * q1", "0.0" ) + ";\n";
    o += "        float e2 = " + GlslChannelAt( layout, CH_ELEVATION, "sphere_Base * q2", "0.0" ) + ";\n";
    if ( layout.GetSlot( CH_OVERLAY ) >= 0 )
    {
        const CORE::CString k = GlslNumber( s.GetOverlayElevation() );
        o += "        e0 += " + k + " * " + GlslChannelAt( layout, CH_OVERLAY, "sphere_Overlay * p", "0.0" ) + ";\n";
        o += "        e1 += " + k + " * " + GlslChannelAt( layout, CH_OVERLAY, "sphere_Overlay * q1", "0.0" ) + ";\n";
        o += "        e2 += " + k + " * " + GlslChannelAt( layout, CH_OVERLAY, "sphere_Overlay * q2", "0.0" ) + ";\n";
    }
    // clouds and the points of their shadows
    if ( s.HasClouds() )
    {
        const CORE::CString from = GlslNumber( s.GetCloudCoverage() ), to = GlslNumber( s.GetCloudCoverage() + s.GetCloudSoftness() ), opacity = GlslNumber( s.GetCloudOpacity() );
        o += "        vec3 Lp = L * sphere_View;\n";
        o += "        vec3 sh = normalize( p + " + GlslNumber( s.GetCloudShadowOffset() ) + " * ( Lp - dot( p, Lp ) * p ) );\n";
        o += "        float ca = sphere_Smooth( " + from + ", " + to + ", " + GlslChannelAt( layout, CH_CLOUD, "sphere_Cloud * p", "0.0" ) + " ) * " + opacity + ";\n";
        o += "        float cs = sphere_Smooth( " + from + ", " + to + ", " + GlslChannelAt( layout, CH_CLOUD, "sphere_Cloud * sh", "0.0" ) + " ) * " + opacity + ";\n";
    }
    o += "        float liquid = sphere_Vary.x;\n"
         "        float gx = ( e1 - e0 ) / eps;\n"
         "        float gy = ( e2 - e0 ) / eps;\n"
         "        bool solid = e0 > liquid;\n";
    o += "        float gxe = solid ? gx : gx * " + GlslNumber( s.GetLiquidBump() ) + ";\n";
    o += "        float gye = solid ? gy : gy * " + GlslNumber( s.GetLiquidBump() ) + ";\n";
    o += "        vec3 nb = normalize( p - " + GlslNumber( s.GetBump() ) + " * ( gxe * t1 + gye * t2 ) );\n";
    o += "        vec3 nbv = sphere_View * nb;\n";
    o += "        float slope = length( vec2( gx, gy ) ) * " + GlslNumber( s.GetBump() ) + ";\n";
    o += "        float sinLatitude = clamp( p.y, -1.0, 1.0 );\n"
         "        vec3 albedo;\n";
    const CORE::CString humidity = GlslChannelHere( layout, CH_HUMIDITY, "0.5" );
    if ( s.IsRampMode() )
    {
        CORE::CString v = "e0";
        if ( s.GetRampChannelIndex() >= 0 )
            v = GlslChannelHere( layout, (UInt32) s.GetRampChannelIndex(), "0.0" );
        o += "        float v = ( " + v + " - 0.5 ) * sphere_Vary.w + 0.5 + sphere_Vary.z;\n"
             "        albedo = sphere_Ramp( v );\n";
    }
    else
    {
        o += "        float h = clamp( ( e0 - liquid ) / " + GlslNumber( s.GetSolidRange() > 1e-6 ? s.GetSolidRange() : 1e-6 ) + ", 0.0, 1.0 );\n";
        o += "        float m = clamp( " + humidity + ", 0.0, 1.0 );\n";
        o += "        float T = " + GlslNumber( s.GetTemperature() ) + " - " + GlslNumber( s.GetLatitudeCooling() ) + " * ( sinLatitude * sinLatitude );\n";
        o += "        vec3 land3 = sphere_Land( h, m, T );\n";
        if ( s.HasWater() )
        {
            o += "        float depth = clamp( ( liquid - e0 ) / " + GlslNumber( s.GetLiquidDepthRange() > 1e-6 ? s.GetLiquidDepthRange() : 1e-6 ) + ", 0.0, 1.0 );\n";
            o += "        albedo = mix( sphere_Water( depth ), land3, sphere_Smooth( 0.0, 0.012, e0 - liquid ) );\n";
        }
        else
        {
            o += "        albedo = land3;\n";
        }
    }
    if ( s.HasTint() && layout.GetSlot( CH_TINT ) >= 0 )
        o += "        albedo = mix( albedo, " + GlslColour( s.GetTintColour() ) + ", clamp( " + GlslChannelHere( layout, CH_TINT, "0.0" ) + ", 0.0, 1.0 ) );\n";
    if ( s.HasRock() )
        o += "        albedo = mix( albedo, " + GlslColour( s.GetRockColour() ) + ", solid ? sphere_Smooth( " + GlslNumber( s.GetRockFrom() ) + ", " + GlslNumber( s.GetRockTo() ) + ", slope ) : 0.0 );\n";
    o += "        float polarCap = 0.0;\n";
    if ( s.HasPolarCap() )
    {
        o += "        float above = e0 - " + CORE::CString( s.HasLiquidLevel() ? "liquid" : "0.0" ) + ";\n";
        o += "        float Tl = " + GlslNumber( s.GetTemperature() ) + " - " + GlslNumber( s.GetPolarCapLatitude() ) + " * pow( abs( sinLatitude ), 1.6 ) - " +
             GlslNumber( s.GetPolarCapHeight() ) + " * max( above, 0.0 );\n";
        o += "        float threshold = sphere_Vary.y;\n";
        o += "        float jag = " + ( layout.GetSlot( CH_HUMIDITY ) >= 0 ? humidity + " - 0.5" : CORE::CString( "0.0" ) ) + ";\n";
        o += "        polarCap = sphere_Smooth( threshold + 0.03, threshold - 0.03, Tl + " + GlslNumber( s.GetPolarCapEdgeNoise() ) + " * jag );\n";
        o += "        albedo = mix( albedo, " + GlslColour( s.GetPolarCapColour() ) + ", polarCap );\n";
    }
    o += "        albedo = clamp( sphere_Hue * albedo, 0.0, 1.0 ) * " + GlslNumber( s.GetAlbedoScale() ) + ";\n";

    // light
    o += "        float diff = clamp( ( dot( nbv, L ) + " + GlslNumber( s.GetWrap() ) + " ) / " + GlslNumber( 1.0 + s.GetWrap() ) + ", 0.0, 1.0 ) * day;\n";
    o += "        float tt = ( geo - 0.03 ) / 0.10;\n";
    o += "        float term = exp( -( tt * tt ) ) * " + GlslNumber( s.GetTerminatorStrength() ) + ";\n";
    o += "        vec3 rgb = albedo * ( " + GlslNumber( s.GetAmbient() ) + " + diff * " + GlslColour( s.GetLightColour() ) + " ) + albedo * term * " + GlslColour( s.GetTerminator() ) + ";\n";
    if ( s.HasSpecular() )
    {
        o += "        vec3 H = normalize( L + vec3( 0.0, 0.0, 1.0 ) );\n"
             "        float nh = dot( nv, H );\n";
        o += "        float spec = nh > 0.0 && day > 0.0 ? pow( nh, " + GlslNumber( s.GetSpecPower() ) + " ) * " + GlslNumber( s.GetSpecStrength() ) + " * day : 0.0;\n";
        o += "        if ( !solid )\n"
             "            rgb += spec * ( 1.0 - polarCap ) * " + GlslColour( s.GetSpecColour() ) + ";\n";
    }
    if ( s.HasClouds() )
    {
        o += "        float cloudLight = " + GlslNumber( s.GetAmbient() ) + " + clamp( ( geo + 0.1 ) / 1.1, 0.0, 1.0 ) * day;\n";
        o += "        rgb = rgb * ( 1.0 - " + GlslNumber( s.GetCloudShadow() ) + " * cs ) * ( 1.0 - ca ) + " + GlslColour( s.GetCloudColour() ) + " * cloudLight * ca;\n";
    }
    if ( s.HasEmissive() )
    {
        o += s.NeedsLightsOn() ? "        if ( sphere_Disc.z > 0.5 )\n" : "        if ( true )\n";
        o += "        {\n";
        o += "            float ev = clamp( " + GlslChannelHere( layout, CH_EMISSIVE, "0.0" ) + ", 0.0, 1.0 );\n";
        if ( s.IsSolidOnly() )
            o += "            if ( !solid )\n"
                 "                ev = 0.0;\n";
        o += "            float night = 1.0 - sphere_Smooth( -0.25, 0.05, geo );\n";
        if ( s.IsNightOnly() )
            o += "            float k = night;\n";
        else
            o += "            float k = " + GlslNumber( s.GetDayLevel() ) + " + " + GlslNumber( 1.0 - s.GetDayLevel() ) + " * night;\n";
        o += "            vec3 ec = " + ( s.HasEmissiveRamp() ? CORE::CString( "sphere_EmissiveRamp( ev )" ) : GlslColour( s.GetEmissiveColour() ) ) + ";\n";
        o += "            rgb += ev * k * " + GlslNumber( s.GetEmissiveStrength() ) + " * ec;\n"
             "        }\n";
    }
    if ( s.HasAtmosphere() )
    {
        o += "        float lm = sphere_Smooth( -0.35, 0.55, geo );\n";
        o += "        float rim = lm > 0.0 ? pow( 1.0 - nz, " + GlslNumber( s.GetAtmospherePower() ) + " ) * lm * " + GlslNumber( s.GetAtmosphereStrength() ) + " : 0.0;\n";
        o += "        rgb += " + GlslColour( s.GetAtmosphereColour() ) + " * rim;\n";
    }
    o += "        colour = vec4( rgb * cover, cover );\n"
         "    }\n";
    if ( s.HasAtmosphere() && s.GetHalo() > 0.0 )
    {
        // the halo around the disc
        o += "    if ( d > 1.0 - 1.0 / R )\n"
             "    {\n";
        o += "        float t = clamp( ( d - 1.0 ) / " + GlslNumber( s.GetHalo() ) + ", 0.0, 1.0 );\n";
        o += "        float dd = max( d, 1e-9 );\n"
             "        float lm = sphere_Smooth( -0.4, 0.6, P.x / dd * L.x + P.y / dd * L.y + 0.3 );\n";
        o += "        float a = t < 1.0 ? exp( -t * 4.5 ) * ( 1.0 - t ) * lm * " + GlslNumber( s.GetHaloStrength() ) + " * clamp( ( d - 1.0 ) * R + 0.5, 0.0, 1.0 ) : 0.0;\n";
        o += "        if ( a > 0.0 )\n"
             "        {\n"
             "            colour.rgb += a * " + GlslColour( s.GetAtmosphereColour() ) + ";\n"
             "            colour.a = clamp( colour.a + a, 0.0, 1.0 );\n"
             "        }\n"
             "    }\n";
    }
    o += "    return colour;\n"
         "}\n\n";
    o += g_glslMain;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSphereShader::PackGpuMaps( const CSphereMap& map, CSphereGpuMaps& maps ) const
{GUCEF_TRACE;

    maps = CSphereGpuMaps();
    if ( !m_setup || 0 == map.GetFaceSize() )
        return false;
    const CSphereShadingSettings& s = *m_settings;
    CSphereGpuLayout layout;
    layout.Build( s );
    const UInt32 N = map.GetFaceSize();
    UInt32 levels = 1;
    while ( ( N >> levels ) > 0 )
        ++levels;

    // the values of the channels the program reads, at the centres of the texels of the full level
    Int32 mapIndex[ CH_COUNT ];
    UInt32 used[ CH_COUNT ];
    UInt32 usedCount = 0;
    for ( UInt32 c=0; c<CH_COUNT; ++c )
    {
        mapIndex[ c ] = map.FindChannel( GetSphereChannelName( c ) );
        if ( layout.GetSlot( c ) >= 0 )
            used[ usedCount++ ] = c;
    }
    const size_t texels = 6 * (size_t) N * N;
    GUCEF::vector< Float32 > values( texels * usedCount, 0.0f );
    GUCEF::vector< Float64 > all( map.GetChannels().size() + 1, 0.0 );
    for ( UInt32 face=0; face<6; ++face )
    {
        for ( UInt32 j=0; j<N; ++j )
        {
            for ( UInt32 i=0; i<N; ++i )
            {
                Float64 d[ 3 ];
                GlCubeDirection( face, i, j, N, d );
                map.SampleAll( d[ 0 ], d[ 1 ], d[ 2 ], &all[ 0 ] );
                const size_t texel = ( (size_t) face * N + j ) * N + i;
                for ( UInt32 u=0; u<usedCount; ++u )
                {
                    const Int32 index = mapIndex[ used[ u ] ];
                    values[ texel * usedCount + u ] = index >= 0 ? (Float32) all[ index ] : 0.0f;
                }
            }
        }
    }

    // the range of each channel: its lowest value is 0, its highest 1
    maps.GetRanges().assign( 2 * CH_COUNT, 0.0f );
    for ( UInt32 u=0; u<usedCount; ++u )
    {
        Float32 lo = values[ u ], hi = values[ u ];
        for ( size_t t=0; t<texels; ++t )
        {
            const Float32 v = values[ t * usedCount + u ];
            lo = v < lo ? v : lo;
            hi = v > hi ? v : hi;
        }
        maps.GetRanges()[ 2 * used[ u ] ] = lo;
        maps.GetRanges()[ 2 * used[ u ] + 1 ] = hi - lo;
    }

    maps.SetFaceSize( N );
    maps.SetLevelCount( levels );
    maps.GetTextures().resize( layout.GetTextureCount() );
    GUCEF::vector< Float32 > level = values, smaller;
    UInt32 n = N;
    for ( UInt32 l=0; l<levels; ++l )
    {
        if ( l > 0 )
        {
            // the mean of the 2 x 2 texels of the level before
            const UInt32 m = n > 1 ? n / 2 : 1;
            smaller.assign( 6 * (size_t) m * m * usedCount, 0.0f );
            for ( UInt32 face=0; face<6; ++face )
                for ( UInt32 j=0; j<m; ++j )
                    for ( UInt32 i=0; i<m; ++i )
                    {
                        const UInt32 i0 = 2 * i < n ? 2 * i : n - 1, i1 = 2 * i + 1 < n ? 2 * i + 1 : n - 1;
                        const UInt32 j0 = 2 * j < n ? 2 * j : n - 1, j1 = 2 * j + 1 < n ? 2 * j + 1 : n - 1;
                        Float32* target = &smaller[ ( ( (size_t) face * m + j ) * m + i ) * usedCount ];
                        const Float32* a = &level[ ( ( (size_t) face * n + j0 ) * n + i0 ) * usedCount ];
                        const Float32* b = &level[ ( ( (size_t) face * n + j0 ) * n + i1 ) * usedCount ];
                        const Float32* c = &level[ ( ( (size_t) face * n + j1 ) * n + i0 ) * usedCount ];
                        const Float32* e = &level[ ( ( (size_t) face * n + j1 ) * n + i1 ) * usedCount ];
                        for ( UInt32 u=0; u<usedCount; ++u )
                            target[ u ] = 0.25f * ( a[ u ] + b[ u ] + c[ u ] + e[ u ] );
                    }
            level.swap( smaller );
            n = m;
        }
        for ( UInt32 t=0; t<layout.GetTextureCount(); ++t )
        {
            for ( UInt32 face=0; face<6; ++face )
            {
                IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, n, n, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
                UInt8* bytes = static_cast< UInt8* >( picture->GetDataPtr() );
                memset( bytes, 0, (size_t) n * n * 4 );
                for ( UInt32 u=0; u<usedCount; ++u )
                {
                    const UInt32 c = used[ u ];
                    const UInt32 slot = (UInt32) layout.GetSlot( c );
                    if ( slot / 4 != t )
                        continue;
                    const Float32 lo = maps.GetRanges()[ 2 * c ], span = maps.GetRanges()[ 2 * c + 1 ];
                    for ( UInt32 texel=0; texel<n * n; ++texel )
                    {
                        const Float32 v = level[ ( (size_t) face * n * n + texel ) * usedCount + u ];
                        const Float64 unit = span > 0.0f ? Clamp( ( v - lo ) / span, 0.0, 1.0 ) : 0.0;
                        UInt8* px = &bytes[ 4 * (size_t) texel ];
                        if ( layout.IsWide( c ) )
                        {
                            const UInt32 q = (UInt32) ( unit * 65535.0 + 0.5 );
                            px[ slot % 4 ] = (UInt8) ( q >> 8 );
                            px[ ( slot + 1 ) % 4 ] = (UInt8) ( q & 255 );
                        }
                        else
                        {
                            px[ slot % 4 ] = (UInt8) ( unit * 255.0 + 0.5 );
                        }
                    }
                }
                maps.GetTextures()[ t ].push_back( picture );
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSphereShader::GetGpuValues( const CSphereGpuMaps& maps, const CSphereInstance& inst, Float64 radius, Float64 turn, bool lightsOn,
                             UInt32 maxSupersampling, const Float64* light, GUCEF::vector< Float32 >& values,
                             Float64 placedSide, Float64 placedCentre ) const
{GUCEF_TRACE;

    values.clear();
    const UInt32 pictureSide = GetPictureSize( radius );
    if ( !m_setup || 0 == pictureSide || maps.GetRanges().size() != 2 * CH_COUNT )
        return false;
    const UInt32 ss = GetAutoSupersampling( radius );
    const Float64 side = placedSide > 0.0 ? placedSide : (Float64) pictureSide;
    const Float64 centre = placedSide > 0.0 ? placedCentre : GetFineSize( radius * ss ) / 2.0 / ss;
    const CSphereShadingSettings& s = *m_settings;

    // as Prepare()
    const CVector3D unitY( 0.0, 1.0, 0.0 );
    const CMatrix3D view = inst.GetAxisTilt() * RotationAboutAxis( unitY, ( turn + inst.GetPhase() ) * 2.0 * SPHERE_PI );
    const CMatrix3D cloudFrame = inst.GetCloudRotation() * RotationAboutAxis( unitY, turn * 2.0 * SPHERE_PI * ( inst.GetCloudSpeed() - 1.0 ) * s.GetCloudDrift() );
    const CSphereHueShift hueShift( inst.GetHueShift(), inst.GetSaturationScale() );
    const CVector3D L = GUCEF_NULL != light ? LoadPoint( light ).Normalized() : s.GetLight();

    values.reserve( 80 );
    PutMatrix( view, values );
    PutMatrix( inst.GetBaseRotation(), values );
    PutMatrix( inst.GetOverlayRotation(), values );
    PutMatrix( cloudFrame, values );
    PutMatrix( hueShift.GetMatrix(), values );
    values.push_back( (Float32) L.x );
    values.push_back( (Float32) L.y );
    values.push_back( (Float32) L.z );
    // the turn of the flares of an aura wraps around: a float on a GPU would lose its fraction
    values.push_back( (Float32) ( radius / side ) );
    values.push_back( (Float32) fmod( turn, 256.0 ) );
    values.push_back( lightsOn ? 1.0f : 0.0f );
    values.push_back( (Float32) maxSupersampling );
    values.push_back( (Float32) ( s.GetLiquidLevel() + inst.GetLiquidShift() ) );
    values.push_back( (Float32) ( s.GetPolarCapThreshold() + inst.GetPolarCapShift() ) );
    values.push_back( (Float32) inst.GetRampShift() );
    values.push_back( (Float32) inst.GetRampScale() );
    values.push_back( (Float32) maps.GetFaceSize() );
    values.push_back( (Float32) ( centre / side ) );
    for ( UInt32 k=0; k<2 * CH_COUNT; ++k )
        values.push_back( maps.GetRanges()[ k ] );
    return true;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
