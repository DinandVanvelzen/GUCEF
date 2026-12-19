/*
 *  assetpluginBLEND: Evaluation of Blender curves to polylines and meshes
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
#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDCURVEREADER_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDCURVEREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDCURVEPATH_H
#include "assetpluginBLEND_CBlendCurvePath.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDCURVEPATH_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDCURVEPATH_H ? */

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
 *  Evaluates the curve data of a curve object (Blender "Curve": poly, Bezier and NURBS splines) the way a render does and
 *  sweeps it to a mesh.
 *
 *  Splines: a poly spline is its points; a Bezier spline is cubic segments between the handles, 'resolution' points per
 *  segment (Curve.resolu_ren when set, else the resolution of the spline; at most 1024, the limit of the Blender property); a NURBS
 *  spline is evaluated with Cox - de Boor on the knot vector that its flags make (uniform, end point clamped; cyclic splines wrap
 *  their control points), rational with the weights, at resolution * points samples. The radius and the tilt of the points are
 *  interpolated with the same basis. A NURBS surface (more than one row of points) is not evaluated; a spline of the cardinal
 *  kind and the Bezier knot flag are evaluated as the nearest kind and reported.
 *
 *  Mesh: a curve has geometry when it has a bevel depth, an extrude depth or a bevel object. The profile is the circle of the
 *  bevel depth (4 + 2 * resolution points: Curve.bevresol), a bevel object (its first spline in the XY plane) or the segment
 *  of the extrude depth; with both a depth and an extrude the two halves of the circle move apart by the extrude depth. It is swept
 *  along every spline in a frame that follows the tangent with Z up (twist mode Z up, and always for 2D curves) or by
 *  parallel transport (twist mode minimum; the tangent mode is evaluated as minimum and reported), rotated by the tilt and scaled by
 *  the radius, which a taper object replaces, multiplies or adds to as Curve.taper_radius_mode says. Every material slot of
 *  the splines is a submesh. What is not evaluated (filled 2D curves, end caps, the profile curve, the start and end of the bevel
 *  factor, surfaces) is named in the report.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendCurveReader
{
    public:

    typedef GUCEF::vector< CBlendCurvePath > TPathVector;

    CBlendCurveReader( ASSETCONVERTER::CConversionReport& report );

    /** The splines of the Curve evaluated to polylines; 'name' is the subject of the report items */
    void ReadPaths( const CBlendStructView& curve, const CORE::CString& name, TPathVector& paths ) const;

    /** True when the curve has a bevel depth, an extrude depth or a bevel object */
    bool HasGeometry( const CBlendStructView& curve ) const;

    /** The mesh of a curve that has geometry; the material index of a submesh is the material slot. False when nothing was made */
    bool BuildMesh( const CBlendStructView& curve, const CORE::CString& name, ASSETCONVERTER::CAssetMesh& mesh ) const;

    /** The splines as the facts of the source in the child "curve" of 'extras': kind, cyclic, order, the points and the handles */
    void WriteExtras( const CBlendStructView& curve, const CORE::CString& name, const TPathVector& paths, CORE::CDataNode& extras ) const;

    private:

    CBlendCurveReader( const CBlendCurveReader& src );                /**< not implemented */
    CBlendCurveReader& operator=( const CBlendCurveReader& src );     /**< not implemented */

    void EvaluateNurbs( const CBlendStructView& spline, UInt32 resolution, const CORE::CString& name, CBlendCurvePath& path ) const;
    void EvaluateBezier( const CBlendStructView& spline, UInt32 resolution, CBlendCurvePath& path ) const;
    bool ReadProfile( const CBlendStructView& curve, const CORE::CString& name, GUCEF::vector< Float32 >& profile, bool& isClosed ) const;
    bool ReadTaper( const CBlendStructView& curve, const CORE::CString& name, TPathVector& taper ) const;

    private:

    ASSETCONVERTER::CConversionReport& m_report;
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

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDCURVEREADER_H ? */
