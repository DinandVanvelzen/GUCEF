/*
 *  AssetConverterLib: the light distribution of a luminaire (IES profile)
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

#ifndef ASSETCONVERTERLIB_CASSETLIGHTPROFILE_H
#define ASSETCONVERTERLIB_CASSETLIGHTPROFILE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The distribution of the light of a luminaire over the directions (an IES profile, a TextureLightProfile of Unreal):
 *  the relative intensity per angle from the forward axis of the light. The vertical angle runs from 0 (along the
 *  forward axis of the light) to 180 degrees (backwards); the horizontal angle is the angle about the forward axis in
 *  0 .. 360 degrees. 'candela' holds the intensity relative to the largest one ( 1 at the maximum ) at
 *  candela[ h * verticalAngles.size() + v ] for the horizontal angle h and the vertical angle v; a profile without
 *  horizontal angles (or with one) is symmetric about the forward axis and has one column. Outside the range of the vertical
 *  angles the profile gives 0. 'maxCandela' is the largest intensity in candela with the multiplier of the source applied,
 *  'lumens' the luminous flux of the source (0 when it is not known) and 'multiplier' the factor of the source that
 *  maxCandela includes (the candela multiplier of an IES file with the ballast factors, the TextureMultiplier of Unreal).
 *  A value type; the cooked ".gupies" file is the object that Serialize() writes with "format": "gupies" and "version": 1.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetLightProfile
{
    public:

    typedef GUCEF::vector< CAssetLightProfile > TLightProfileVector;

    CORE::CString name;
    CORE::CString source;                           /**< "ies", "unreal" or empty */
    GUCEF::vector< Float32 > verticalAngles;        /**< degrees, ascending */
    GUCEF::vector< Float32 > horizontalAngles;      /**< degrees, ascending, within 0 .. 360; empty: symmetric */
    GUCEF::vector< Float32 > candela;
    Float32 maxCandela;
    Float32 lumens;
    Float32 multiplier;

    CAssetLightProfile( void );

    /** The number of horizontal columns of 'candela': at least 1 */
    UInt32 GetColumnCount( void ) const;

    /** The relative intensity ( 0 .. 1 ) at the angles in degrees, interpolated linearly in both angles; the horizontal angle wraps around */
    Float32 Evaluate( Float32 vertical, Float32 horizontal ) const;

    /** Whether the lists fit each other: ascending angles, horizontal angles within 0 .. 360, one value per angle pair, no negative intensity */
    bool IsValid( CORE::CString& problem ) const;

    /** Writes every member */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; a member that is not there is the default */
    bool Deserialize( const CORE::CDataNode& node );

    private:

    Float32 EvaluateColumn( UInt32 column, Float32 vertical ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETLIGHTPROFILE_H ? */
