/*
 *  assetpluginBLEND: One evaluated spline of a Blender curve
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDCURVEPATH_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDCURVEPATH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One spline of a curve, evaluated to a polyline: a position, a radius and a tilt (radians) per point, whether the polyline
 *  closes on itself, and the material slot of the spline. A value type.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendCurvePath
{
    public:

    CBlendCurvePath( void );

    void AddPoint( Float32 x, Float32 y, Float32 z, Float32 radius, Float32 tilt );

    UInt32 GetPointCount( void ) const;

    /** The position of point 'index'; the outputs are left alone for an index out of range */
    void GetPosition( UInt32 index, Float32& x, Float32& y, Float32& z ) const;

    Float32 GetRadius( UInt32 index ) const;

    Float32 GetTilt( UInt32 index ) const;

    bool IsCyclic( void ) const;

    void SetCyclic( bool isCyclic );

    Int32 GetMaterialSlot( void ) const;

    void SetMaterialSlot( Int32 slot );

    /** The name of the kind of spline that it came from: "poly", "bezier" or "nurbs" */
    const CORE::CString& GetKind( void ) const;

    void SetKind( const CORE::CString& kind );

    /** The length of the polyline, including the closing segment of a cyclic one */
    Float32 GetLength( void ) const;

    private:

    typedef GUCEF::vector< Float32 > TFloatVector;

    TFloatVector m_positions;
    TFloatVector m_radii;
    TFloatVector m_tilts;
    bool m_isCyclic;
    Int32 m_materialSlot;
    CORE::CString m_kind;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDCURVEPATH_H ? */
