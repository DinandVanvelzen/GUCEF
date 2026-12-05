/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CJOINTLIMIT_H
#define GUCEF_ANIMATION_CJOINTLIMIT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDATANODESERIALIZABLESETTINGS_H
#include "gucefCORE_CDataNodeSerializableSettings.h"
#define GUCEF_CORE_CDATANODESERIALIZABLESETTINGS_H
#endif /* GUCEF_CORE_CDATANODESERIALIZABLESETTINGS_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The range of rotation of a joint: an elliptical swing cone around a twist axis and a range of twist about that
 *  axis. The axis is not part of the limit, it belongs to the thing that is limited (see CSwingTwist).
 *
 *  A value type without virtual functions, so limits can be stored in arrays per bone. Angles are in radians.
 *  The DataNode form is in degrees: { "enabled": true, "swing": [ first, second ], "twist": [ minimum, maximum ] }.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CJointLimit
{
    public:

    Float32 swingFirst;     /**< half-angle of the swing cone towards the first swing direction, in [0, pi] */
    Float32 swingSecond;    /**< half-angle of the swing cone towards the second swing direction, in [0, pi] */
    Float32 twistMinimum;   /**< lowest twist angle, in [-pi, pi], at most twistMaximum */
    Float32 twistMaximum;   /**< highest twist angle, in [-pi, pi] */
    bool enabled;           /**< a limit that is not enabled limits nothing */

    /** Not enabled, with the full ranges */
    CJointLimit( void );

    /** An enabled limit with the given angles in radians */
    CJointLimit( Float32 swingFirstAngle, Float32 swingSecondAngle, Float32 twistMinimumAngle, Float32 twistMaximumAngle );

    /** An enabled limit with the given angles in degrees */
    static CJointLimit FromDegrees( Float32 swingFirstAngle, Float32 swingSecondAngle, Float32 twistMinimumAngle, Float32 twistMaximumAngle );

    /** True when every angle is finite and in its range, and the twist minimum is not above the maximum */
    bool IsValid( void ) const;

    /** Exact comparison of the members */
    bool operator==( const CJointLimit& other ) const;

    bool operator!=( const CJointLimit& other ) const;

    /** Writes the attribute enabled and the arrays swing and twist into 'node'. False when the limit is not valid */
    bool Serialize( CORE::CDataNode& node, const CORE::CDataNodeSerializableSettings& settings ) const;

    /**
     *  Reads a limit. Every member is optional: enabled defaults to true, swing and twist to the full ranges. Angles
     *  that are outside their range, or arrays without exactly two numbers, fail and leave this limit unchanged.
     */
    bool Deserialize( const CORE::CDataNode& node, const CORE::CDataNodeSerializableSettings& settings );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CJOINTLIMIT_H ? */
