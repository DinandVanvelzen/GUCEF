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

#ifndef GUCEF_VECTORGFX_CSPHEREINSTANCE_H
#define GUCEF_VECTORGFX_CSPHEREINSTANCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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
 *  What makes one sphere of a kind different from another of the same recipe: rotations of the shared maps, a liquid level, the extent
 *  of the polar caps, a shift of the colours. Made from a 32 bit seed (an application takes a hash of what names the sphere), the same on every
 *  machine.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CSphereInstance
{
    public:

    CSphereInstance( void );

    /** The rotation of the surface */
    void SetBaseRotation( const CMatrix3D& baseRotation );

    const CMatrix3D& GetBaseRotation( void ) const;

    /** The rotation of the overlay channel */
    void SetOverlayRotation( const CMatrix3D& overlayRotation );

    const CMatrix3D& GetOverlayRotation( void ) const;

    /** The rotation of the clouds */
    void SetCloudRotation( const CMatrix3D& cloudRotation );

    const CMatrix3D& GetCloudRotation( void ) const;

    /** The tilt of the axis toward the viewer */
    void SetAxisTilt( const CMatrix3D& axisTilt );

    const CMatrix3D& GetAxisTilt( void ) const;

    /** The shift of the liquid level */
    void SetLiquidShift( Float64 liquidShift );

    Float64 GetLiquidShift( void ) const;

    /** The shift of the extent of the polar caps */
    void SetPolarCapShift( Float64 polarCapShift );

    Float64 GetPolarCapShift( void ) const;

    /** The shift of the hue in degrees */
    void SetHueShift( Float64 hueShift );

    Float64 GetHueShift( void ) const;

    /** The scale of the saturation */
    void SetSaturationScale( Float64 saturationScale );

    Float64 GetSaturationScale( void ) const;

    /** The shift of the colour ramp */
    void SetRampShift( Float64 rampShift );

    Float64 GetRampShift( void ) const;

    /** The scale of the colour ramp */
    void SetRampScale( Float64 rampScale );

    Float64 GetRampScale( void ) const;

    /** The speed of the clouds relative to the surface */
    void SetCloudSpeed( Float64 cloudSpeed );

    Float64 GetCloudSpeed( void ) const;

    /** 0 .. 1 of a turn */
    void SetPhase( Float64 phase );

    Float64 GetPhase( void ) const;

    private:

    CMatrix3D m_baseRotation;
    CMatrix3D m_overlayRotation;
    CMatrix3D m_cloudRotation;
    CMatrix3D m_axisTilt;
    Float64 m_liquidShift;
    Float64 m_polarCapShift;
    Float64 m_hueShift;
    Float64 m_saturationScale;
    Float64 m_rampShift;
    Float64 m_rampScale;
    Float64 m_cloudSpeed;
    Float64 m_phase;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSPHEREINSTANCE_H ? */
