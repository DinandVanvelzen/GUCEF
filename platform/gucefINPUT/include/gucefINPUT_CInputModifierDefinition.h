/*
 *  gucefINPUT: GUCEF module providing input device interaction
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

#ifndef GUCEF_INPUT_CINPUTMODIFIERDEFINITION_H
#define GUCEF_INPUT_CINPUTMODIFIERDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_INPUT_CINPUTVALUE_H
#include "gucefINPUT_CInputValue.h"
#define GUCEF_INPUT_CINPUTVALUE_H
#endif /* GUCEF_INPUT_CINPUTVALUE_H ? */

#ifndef GUCEF_INPUT_CSTICKRESPONSE_H
#include "gucefINPUT_CStickResponse.h"
#define GUCEF_INPUT_CSTICKRESPONSE_H
#endif /* GUCEF_INPUT_CSTICKRESPONSE_H ? */

#ifndef GUCEF_INPUT_MACROS_H
#include "gucefINPUT_macros.h"
#define GUCEF_INPUT_MACROS_H
#endif /* GUCEF_INPUT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace INPUT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The stock modifiers, they change a value on its way from a control to an action */
enum EInputModifierType
{
    INPUTMODIFIER_DEADZONE = 0          ,   /**< "deadZone": values below the lower threshold become zero, the range up to the upper threshold is stretched */
    INPUTMODIFIER_NEGATE                ,   /**< "negate": flips the sign of the selected axes */
    INPUTMODIFIER_SCALAR                ,   /**< "scalar": multiplies each axis */
    INPUTMODIFIER_SWIZZLE_AXIS          ,   /**< "swizzleAxis": reorders the axes, a one dimensional value in x moves to y with YXZ */
    INPUTMODIFIER_SMOOTH                ,   /**< "smooth": follows the input over a smoothing time */
    INPUTMODIFIER_SCALE_BY_DELTA_TIME   ,   /**< "scaleByDeltaTime": multiplies with the seconds of the update */
    INPUTMODIFIER_RESPONSE_CURVE_EXPONENTIAL ,  /**< "responseCurveExponential": raises the magnitude of each axis to a power */
    INPUTMODIFIER_RESPONSE_CURVE_USER   ,   /**< "responseCurveUser": maps each axis through a curve of points */
    INPUTMODIFIER_FOV_SCALING           ,   /**< "fovScaling": scales with the field of view relative to 90 degrees */
    INPUTMODIFIER_TO_WORLD_SPACE        ,   /**< "toWorldSpace": input space to world space, swaps x and y */
    INPUTMODIFIER_STICK_RESPONSE        ,   /**< "stickResponse": scaled radial dead zone, outer saturation, exponent and anti-snapback of a stick, see CStickResponse */

    INPUTMODIFIER_COUNT                     /**< not a modifier, the number of entries */
};
typedef enum EInputModifierType TInputModifierType;

enum EInputDeadZoneType
{
    INPUTDEADZONE_AXIAL = 0     ,   /**< each axis on its own */
    INPUTDEADZONE_RADIAL        ,   /**< the length of the vector, direction kept */
    INPUTDEADZONE_UNSCALED_RADIAL   /**< the length of the vector, values above the dead zone are not stretched */
};
typedef enum EInputDeadZoneType TInputDeadZoneType;

/** The order in which the axes of the input end up, read as the source of the new x, y and z */
enum EInputSwizzleOrder
{
    INPUTSWIZZLE_YXZ = 0 ,
    INPUTSWIZZLE_ZYX     ,
    INPUTSWIZZLE_XZY     ,
    INPUTSWIZZLE_YZX     ,
    INPUTSWIZZLE_ZXY
};
typedef enum EInputSwizzleOrder TInputSwizzleOrder;

enum EInputFovScalingType
{
    INPUTFOVSCALING_STANDARD = 0 ,  /**< scale * fieldOfView / 90 */
    INPUTFOVSCALING_UNSCALED        /**< scale only */
};
typedef enum EInputFovScalingType TInputFovScalingType;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One modifier of an action or of a mapping: its type and the parameters of that type.
 *  Modifiers always work on the three components of a value, a control of fewer dimensions has zero in the others.
 *  A mapping or action holds a list of them that is applied in order.
 */
class GUCEF_INPUT_PUBLIC_CPP CInputModifierDefinition
{
    public:

    struct GUCEF_INPUT_PUBLIC_CPP SCurvePoint
    {
        Float32 input;
        Float32 output;

        SCurvePoint( void );
        SCurvePoint( const Float32 input, const Float32 output );
    };

    typedef GUCEF::vector< SCurvePoint > TCurvePoints;

    /** What a modifier remembers between updates */
    struct GUCEF_INPUT_PUBLIC_CPP SState
    {
        CInputValue smoothed;
        bool isSmoothInitialized;
        CStickResponse stickResponse;   /**< stickResponse: the release detection of the stick */
        UInt64 stickTimeInMicroseconds; /**< stickResponse: the time of the updates added up */

        SState( void );
    };

    explicit CInputModifierDefinition( const TInputModifierType type = INPUTMODIFIER_DEADZONE );

    /** The parameters that apply to the type are read from the node, the others keep their default */
    bool Deserialize( const CORE::CDataNode& node );

    /** Writes the type and its parameters into the node */
    bool Serialize( CORE::CDataNode& node ) const;

    /** Changes the value as the modifier does, deltaSeconds is the time of the update, fieldOfView in degrees */
    CInputValue Apply( const CInputValue& value, const Float32 deltaSeconds, const Float32 fieldOfView, SState& state ) const;

    /** The result of the curve for an input, the input itself when the curve has no points */
    static Float32 EvaluateCurve( const TCurvePoints& curve, const Float32 input );

    static CString TypeToString( const TInputModifierType type );

    static bool StringToType( const CString& text, TInputModifierType& type );

    bool operator==( const CInputModifierDefinition& other ) const;

    bool operator!=( const CInputModifierDefinition& other ) const;

    TInputModifierType type;

    Float32 lowerThreshold;                 /**< deadZone, 0.2 */
    Float32 upperThreshold;                 /**< deadZone, 1.0 */
    TInputDeadZoneType deadZoneType;        /**< deadZone, radial */

    bool negateX;                           /**< negate, true */
    bool negateY;                           /**< negate, true */
    bool negateZ;                           /**< negate, true */

    Float32 scalarX;                        /**< scalar, 1 */
    Float32 scalarY;                        /**< scalar, 1 */
    Float32 scalarZ;                        /**< scalar, 1 */

    TInputSwizzleOrder swizzleOrder;        /**< swizzleAxis, YXZ */

    Float32 smoothTime;                     /**< smooth, seconds to follow the input, 0.1 */

    Float32 exponentX;                      /**< responseCurveExponential, 1 */
    Float32 exponentY;                      /**< responseCurveExponential, 1 */
    Float32 exponentZ;                      /**< responseCurveExponential, 1 */

    TCurvePoints curveX;                    /**< responseCurveUser, points sorted by input */
    TCurvePoints curveY;                    /**< responseCurveUser */
    TCurvePoints curveZ;                    /**< responseCurveUser */

    Float32 fovScale;                       /**< fovScaling, 1 */
    TInputFovScalingType fovScalingType;    /**< fovScaling, standard */
    Float32 releaseSpeed;                   /**< stickResponse: throws per second of falling magnitude that mark a release, 6; lowerThreshold 0.12 and upperThreshold 0.95 are its dead zones, exponentX its curve */
    Float32 releaseFreeze;                  /**< stickResponse: seconds the output stays zero after a release, 0.05 */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace INPUT */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_INPUT_CINPUTMODIFIERDEFINITION_H ? */
