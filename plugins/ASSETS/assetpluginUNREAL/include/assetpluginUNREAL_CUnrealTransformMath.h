/*
 *  assetpluginUNREAL: Rotator, quaternion and node transform helpers of the Unreal converters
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef ASSETCONVERTERLIB_CASSETNODE_H
#include "AssetConverterLib_CAssetNode.h"
#define ASSETCONVERTERLIB_CASSETNODE_H
#endif /* ASSETCONVERTERLIB_CASSETNODE_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The Unreal rotations and transforms in the form the intermediate wants. Rotators are in degrees and become quaternions with the
 *  formula of FRotator::Quaternion: half angles SP, CP of Pitch, SY, CY of Yaw and SR, CR of Roll,
 *  X = CR*SP*SY - SR*CP*CY, Y = -CR*SP*CY - SR*CP*SY, Z = CR*CP*SY - SR*SP*CY, W = CR*CP*CY + SR*SP*SY. Quaternions are stored as
 *  x, y, z, w. The values stay in the axes of Unreal, like those of CUnrealSkeletalMeshConverter::SetBindPose: the normaliser
 *  converts the frame of the scene.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealTransformMath
{
    public:

    /** The quaternion (x, y, z, w) of a rotator in degrees */
    static void RotatorToQuat( Float64 pitch, Float64 yaw, Float64 roll, Float64 quat[ 4 ] );

    /** The Hamilton product a * b of two quaternions (x, y, z, w); out may be the same array as a or b */
    static void QuatMultiply( const Float64 a[ 4 ], const Float64 b[ 4 ], Float64 out[ 4 ] );

    /** Puts translation, rotation (x, y, z, w) and scale into the transform of the node */
    static void SetNodeTransform( ASSETCONVERTER::CAssetNode& node, const Float64 translation[ 3 ], const Float64 quat[ 4 ], const Float64 scale[ 3 ] );

    /**
     *  Reads the vector struct (x, y, z) at the path of the properties. When the path is absent out holds the defaults (zeros when
     *  defaults is NULL) and false is returned; a component that the struct lacks takes the default.
     */
    static bool ReadVector( const CUnrealObjectProperties& properties, const CORE::CString& path, Float64 out[ 3 ], const Float64 defaults[ 3 ] );

    /** Reads the Rotator struct (attributes pitch, yaw, roll) at the path as a quaternion; the identity and false when the path is absent */
    static bool ReadRotatorAsQuat( const CUnrealObjectProperties& properties, const CORE::CString& path, Float64 quat[ 4 ] );

    /** Reads the Quat struct (x, y, z, w) at the path; the identity and false when the path is absent */
    static bool ReadQuat( const CUnrealObjectProperties& properties, const CORE::CString& path, Float64 quat[ 4 ] );

    /**
     *  Reads the Transform struct at the path: the translation (x, y, z), rotation (x, y, z, w) and scale (x, y, z). The tagged form
     *  names its members "Translation", "Rotation" and "Scale3D", the native form "translation", "rotation" and "scale3D". A member
     *  that is absent holds its default (zero translation, identity rotation, unit scale). False when the path is absent.
     */
    static bool ReadTransform( const CUnrealObjectProperties& properties, const CORE::CString& path, Float64 translation[ 3 ], Float64 quat[ 4 ], Float64 scale[ 3 ] );

    /**
     *  Reads the array of Transform structs at the path, as elements or as the packed block of the long arrays (single or double
     *  precision members, rotation then translation then scale). 'values' gets 10 numbers per transform: translation (x, y, z),
     *  rotation (x, y, z, w) and scale (x, y, z). Empty and true for an absent path; false for a block of a layout that is not
     *  known.
     */
    static bool ReadTransformList( const CUnrealObjectProperties& properties, const CORE::CString& path, GUCEF::vector< Float64 >& values );

    private:
    CUnrealTransformMath( void );   /**< only static members */
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H ? */
