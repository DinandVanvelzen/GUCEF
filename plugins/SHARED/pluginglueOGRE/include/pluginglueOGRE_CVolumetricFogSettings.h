/*
 *  pluginglueOGRE: the parameters of the froxel volumetric fog of a scene look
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CVOLUMETRICFOGSETTINGS_H
#define GUCEF_PLUGINGLUE_OGRE_CVOLUMETRICFOGSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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
 *  The participating medium and the grid of the froxel volumetric fog (CVolumetricFogCompositor; Wronski 2014, "Volumetric
 *  fog: unified compute shader based solution to atmospheric scattering"; Hillaire 2015, "Physically based and unified
 *  volumetric rendering in Frostbite"). The medium has the scattering coefficient, the absorption coefficient and the
 *  Henyey-Greenstein anisotropy g; its density scales by exp( -heightFalloff ( h - height ) ) along the up axis (+Y) when
 *  'heightFalloff' is above 0. The fog is on when a scattering or absorption coefficient is above 0. Lengths are metres,
 *  coefficients are per metre, colours are linear.
 *
 *  The grid is 'gridWidth' x 'gridHeight' froxels over the picture and 'gridDepth' slices over the view depths from 0 to
 *  'range', the slice k beginning at start ( range / start )^( k / gridDepth ) for k above 0 (slice 0 begins at the camera): Hillaire's
 *  exponential distribution; 160 x 90 x 64 is the size of that paper. The lights of the scene (directional, point and
 *  spot, the 'maxLights' strongest) are injected with their light colour times their power scale, the exposure of the
 *  look and the phase function; 'ambient' is the radiance that is scattered in from all sides.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CVolumetricFogSettings
{
    public:

    Float32 scattering[ 3 ];            /**< per metre; the fog is off when all of scattering and absorption are 0 */
    Float32 absorption[ 3 ];            /**< per metre */
    Float32 anisotropy;                 /**< g of the Henyey-Greenstein phase function, -1 < g < 1; 0 is isotropic */
    Float32 height;                     /**< metres along the up axis where the density is the coefficients */
    Float32 heightFalloff;              /**< per metre, natural exponent; 0: homogeneous */
    Float32 ambient[ 3 ];               /**< linear radiance scattered in from every direction, before the exposure */
    Float32 start;                      /**< metres, the origin of the exponential slice distribution; required when on */
    Float32 range;                      /**< metres, the far end of the grid; required when on. Pixels without geometry fog over the whole range */
    UInt32 gridWidth;                   /**< 160 (Hillaire 2015) */
    UInt32 gridHeight;                  /**< 90 */
    UInt32 gridDepth;                   /**< 64 */
    UInt32 maxLights;                   /**< the lights that are injected: 8; a scene with more injects the ones with the highest power scale */

    CVolumetricFogSettings( void );

    bool IsOn( void ) const;

    bool IsEmpty( void ) const;

    /** Finite non negative coefficients, |g| < 1, 0 < start < range and a grid of 1 to 512 by 1 to 512 by 1 to 256 froxels when on */
    bool Validate( CORE::CString& problem ) const;

    bool HasSameValues( const CVolumetricFogSettings& other ) const;

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node, CORE::CString& problem );

    /** The view depth where slice 'slice' begins, 0 <= slice <= gridDepth: 0 for slice 0, start ( range / start )^( slice / gridDepth ) else; gridDepth gives 'range', the end of the last slice */
    Float64 SliceStart( UInt32 slice ) const;

    /** The slice that holds the view depth 'depth' (clamped to the grid): the largest k below gridDepth with SliceStart( k ) <= depth */
    UInt32 SliceOf( Float64 depth ) const;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CVOLUMETRICFOGSETTINGS_H ? */
