/*
 *  assetpluginMAYA: CMayaAnimCurve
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAANIMCURVE_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAANIMCURVE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#include "assetpluginMAYA_macros.h"
#define GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The keys of an animation curve of Maya: frame, value and the types of the in and out tangents. The numbers of the tangent
 *  types are those of MFnAnimCurve::TangentType. Between two keys the curve is a step when the out tangent of the first is a
 *  step, a line when both tangents at the segment are linear, and else a cubic Hermite segment: flat tangents have the slope 0,
 *  linear tangents the slope of their segment, the others the slope of the neighbours (0 at an extreme for the clamped,
 *  plateau, auto and global types). The values before the first and after the last key are those of the key.
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaAnimCurve
{
    public:

    static const Int32 TangentLinear = 2;
    static const Int32 TangentFlat = 3;
    static const Int32 TangentStep = 5;
    static const Int32 TangentStepNext = 10;
    static const Int32 TangentAuto = 11;

    CMayaAnimCurve( void );

    ~CMayaAnimCurve();

    void AddKey( Float64 frame, Float64 value, Int32 inTangent, Int32 outTangent );

    UInt32 GetKeyCount( void ) const;

    Float64 GetFrame( UInt32 key ) const;

    Float64 GetValue( UInt32 key ) const;

    /** Whether a segment is a step or a Hermite segment: such a curve has to be sampled between its keys */
    bool IsSmooth( void ) const;

    /** Whether the curve continues before its first key or after its last key in another way than holding the value */
    bool HasInfinity( void ) const;

    void SetInfinity( bool hasInfinity );

    /** The value at a frame; 0 for a curve without keys */
    Float64 Evaluate( Float64 frame ) const;

    private:

    Float64 Slope( UInt32 key, bool outgoing ) const;

    GUCEF::vector< Float64 > m_frames;
    GUCEF::vector< Float64 > m_values;
    GUCEF::vector< Int32 > m_inTangents;
    GUCEF::vector< Int32 > m_outTangents;
    bool m_infinity;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAANIMCURVE_H ? */
