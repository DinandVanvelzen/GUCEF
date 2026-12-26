/*
 *  AssetConverterLib: a curve of keys over time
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

#ifndef ASSETCONVERTERLIB_CASSETCURVE_H
#define ASSETCONVERTERLIB_CASSETCURVE_H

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
 *  A curve of one to four channels over time (an Unreal CurveFloat, CurveVector or CurveLinearColor; a gradient of a
 *  curve atlas), as keys with the interpolation of the key and the tangents of the cubic ones, and what happens before
 *  the first and after the last key. A value type; the cooked ".gupcurve" file is the object that Serialize() writes with
 *  "format": "gupcurve" and "version": 1.
 *
 *  Evaluation of a channel at a time t:
 *  - no keys: 'defaultValue'; one key: its value, with the extrapolation outside;
 *  - between key a and the next key b the interpolation of a: 'constant' holds the value of a, 'linear' blends the two
 *    values, 'cubic' follows the Bezier segment with the control points ( ta, va ), ( ta + wl dt, va + wl dt ma ),
 *    ( tb - wa dt, vb - wa dt mb ), ( tb, vb ) with dt = tb - ta, ma the leave tangent of a and mb the arrive tangent of b.
 *    The weights wl and wa are the leave weight of a when its weight mode is 'leave' or 'both' and the arrive weight of b
 *    when its mode is 'arrive' or 'both'; every other weight is 1/3, which is the cubic Hermite segment;
 *  - before the first key 'preInfinity' applies and after the last one 'postInfinity': 'constant' holds the end value,
 *    'linear' continues with the slope of the end key (the leave tangent of the first key, the arrive tangent of the
 *    last one; a first key with 'constant' interpolation holds), 'cycle' repeats the keys, 'cycleWithOffset' repeats
 *    them and adds the rise of one cycle for every cycle, 'oscillate' runs the keys back and forth, 'none' gives 'defaultValue'.
 *
 *  A curve of linear colours has the four channels red, green, blue and alpha; EvaluateColour() applies 'adjust' after the
 *  evaluation: the colour is converted to HSV, the hue turns by 'hue' degrees, the saturation s becomes
 *  s * saturation + vibrance * s * ( 1 - s ) * saturation, the value is multiplied by 'brightness' and by the brightness
 *  curve when there is one, and the alpha is clamped to 'minAlpha' .. 'maxAlpha'.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CAssetCurve
{
    public:

    typedef GUCEF::vector< CAssetCurve > TCurveVector;

    enum EInterpolation
    {
        INTERPOLATION_LINEAR = 0,
        INTERPOLATION_CONSTANT,
        INTERPOLATION_CUBIC,

        INTERPOLATION_COUNT
    };

    /** How the tangents of a key came about; the evaluation uses the stored tangents whatever the mode */
    enum ETangentMode
    {
        TANGENTMODE_AUTO = 0,
        TANGENTMODE_USER,
        TANGENTMODE_BREAK,
        TANGENTMODE_NONE,

        TANGENTMODE_COUNT
    };

    enum EWeightMode
    {
        WEIGHTMODE_NONE = 0,
        WEIGHTMODE_ARRIVE,
        WEIGHTMODE_LEAVE,
        WEIGHTMODE_BOTH,

        WEIGHTMODE_COUNT
    };

    enum EExtrapolation
    {
        EXTRAPOLATION_CONSTANT = 0,
        EXTRAPOLATION_CYCLE,
        EXTRAPOLATION_CYCLEWITHOFFSET,
        EXTRAPOLATION_OSCILLATE,
        EXTRAPOLATION_LINEAR,
        EXTRAPOLATION_NONE,

        EXTRAPOLATION_COUNT
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SKey
    {
        public:

        Float32 time;
        Float32 value;
        EInterpolation interpolation;
        ETangentMode tangentMode;
        EWeightMode weightMode;
        Float32 arriveTangent;
        Float32 leaveTangent;
        Float32 arriveWeight;       /**< the horizontal extent of the arrive handle as a fraction of the segment, with the weight mode 'arrive' or 'both' */
        Float32 leaveWeight;

        SKey( void );
        SKey( Float32 keyTime, Float32 keyValue );
    };

    class ASSETCONVERTERLIB_PUBLIC_CPP SChannel
    {
        public:

        GUCEF::vector< SKey > keys;     /**< ascending in time */
        EExtrapolation preInfinity;
        EExtrapolation postInfinity;
        Float32 defaultValue;

        SChannel( void );

        Float32 Evaluate( Float32 t ) const;
        bool IsValid( CORE::CString& problem ) const;
    };

    /** The adjustments of a curve of colours, applied by EvaluateColour() */
    class ASSETCONVERTERLIB_PUBLIC_CPP SColourAdjust
    {
        public:

        Float32 hue;                    /**< degrees */
        Float32 saturation;
        Float32 brightness;
        Float32 vibrance;
        Float32 minAlpha;
        Float32 maxAlpha;
        SChannel brightnessCurve;       /**< multiplies the brightness over time when it has keys */

        SColourAdjust( void );
        bool IsDefault( void ) const;
    };

    CORE::CString name;
    CORE::CString source;               /**< "unreal" or empty */
    GUCEF::vector< SChannel > channels; /**< 1 (float), 3 (vector) or 4 (linear colour) */
    SColourAdjust adjust;

    CAssetCurve( void );

    /** The value of a channel; 0 for a channel that is not there */
    Float32 Evaluate( UInt32 channel, Float32 t ) const;

    /** The colour at t: the four channels with the adjustments ( alpha 1 for a curve with fewer than four channels, 0 for the colour channels it lacks ) */
    void EvaluateColour( Float32 t, Float32 rgba[ 4 ] ) const;

    static const char* GetInterpolationName( EInterpolation value );
    static const char* GetTangentModeName( ETangentMode value );
    static const char* GetWeightModeName( EWeightMode value );
    static const char* GetExtrapolationName( EExtrapolation value );

    /** Whether the channel count is 1, 3 or 4 and every channel is valid ( ascending key times ) */
    bool IsValid( CORE::CString& problem ) const;

    bool Serialize( CORE::CDataNode& node ) const;

    /** Reads what Serialize() writes; false when a name of an interpolation, tangent mode, weight mode or extrapolation is not known */
    bool Deserialize( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CASSETCURVE_H ? */
