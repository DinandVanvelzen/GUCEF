/*
 *  assetpluginBLEND: One animation curve of an action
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDFCURVE_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDFCURVE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One animation curve of a Blender action (an FCurve): the property it drives (the RNA path and the array index, such
 *  as pose.bones["Arm"].location and 1), its keys with their handles, how it continues before and after its keys and
 *  whether a Cycles modifier repeats it. A curve that has baked points (FPoint) instead of keys of Bezier triples is
 *  read as keys with linear interpolation. Frames are the frames of the Blender timeline.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendFCurve
{
    public:

    /** How a segment between two keys is interpolated */
    enum EInterpolation
    {
        INTERPOLATION_CONSTANT = 0,
        INTERPOLATION_LINEAR,
        INTERPOLATION_BEZIER,
        INTERPOLATION_EASING            /**< the easing modes (sine, quad, back, bounce ...): evaluated as linear */
    };

    /** What a Cycles modifier does outside the keys (FCM_EXTRAPOLATE_*) */
    enum ECycleMode
    {
        CYCLE_NONE = 0,
        CYCLE_REPEAT,
        CYCLE_REPEAT_OFFSET,
        CYCLE_MIRROR
    };

    /** A key: its frame and value, the handles (as frame and value) and the interpolation of the segment that starts at the key */
    class CKey
    {
        public:

        CKey( void );
        CKey( Float32 frame, Float32 value, Float32 leftFrame, Float32 leftValue, Float32 rightFrame, Float32 rightValue, EInterpolation interpolation );

        Float32 GetFrame( void ) const;
        Float32 GetValue( void ) const;
        Float32 GetLeftFrame( void ) const;
        Float32 GetLeftValue( void ) const;
        Float32 GetRightFrame( void ) const;
        Float32 GetRightValue( void ) const;
        EInterpolation GetInterpolation( void ) const;

        private:

        Float32 m_frame;
        Float32 m_value;
        Float32 m_leftFrame;
        Float32 m_leftValue;
        Float32 m_rightFrame;
        Float32 m_rightValue;
        EInterpolation m_interpolation;
    };

    CBlendFCurve( void );

    /** Reads the curve; false when it has no keys */
    bool Read( const CBlendStructView& fcurve );

    const CORE::CString& GetDataPath( void ) const;
    Int32 GetArrayIndex( void ) const;
    const CORE::CString& GetGroupName( void ) const;

    UInt32 GetKeyCount( void ) const;
    const CKey& GetKey( UInt32 index ) const;
    Float32 GetFirstFrame( void ) const;
    Float32 GetLastFrame( void ) const;

    /** The value at the frame: the segment interpolation inside the keys, the extrapolation or the cycles outside them */
    Float32 Evaluate( Float32 frame ) const;

    /** The interpolation that every segment has; INTERPOLATION_EASING when the segments differ or are easing modes */
    EInterpolation GetCommonInterpolation( void ) const;

    /** Whether the handles of every Bezier segment are at a third of the segment in time, which makes the segment a cubic Hermite spline of the keys */
    bool HasThirdTimeHandles( void ) const;

    /** The slope of the curve at a key coming from the left and going to the right, in value per frame, from the handles */
    Float32 GetInSlope( UInt32 key ) const;
    Float32 GetOutSlope( UInt32 key ) const;

    /** Whether the curve continues as a straight line along its last segments (FCURVE_EXTRAPOLATE_LINEAR) */
    bool IsLinearExtrapolated( void ) const;

    ECycleMode GetCycleBefore( void ) const;
    ECycleMode GetCycleAfter( void ) const;

    /** Whether a Cycles modifier repeats the curve in both directions */
    bool IsRepeating( void ) const;

    private:

    Float32 EvaluateSegment( UInt32 key, Float32 frame ) const;
    Float32 EvaluateInside( Float32 frame ) const;

    private:

    CORE::CString m_dataPath;
    Int32 m_arrayIndex;
    CORE::CString m_groupName;
    GUCEF::vector< CKey > m_keys;
    bool m_isLinearExtrapolated;
    ECycleMode m_cycleBefore;
    ECycleMode m_cycleAfter;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDFCURVE_H ? */
