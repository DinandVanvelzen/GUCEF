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
#include <math.h>

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_CTNUMERICTRAITS_H
#include "gucefMATH_CTNumericTraits.h"
#define GUCEF_MATH_CTNUMERICTRAITS_H
#endif /* GUCEF_MATH_CTNUMERICTRAITS_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHEDITOR_H
#include "assetpluginBLEND_CBlendMeshEditor.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHEDITOR_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHEDITOR_H ? */

#include "assetpluginBLEND_CBlendCurveReader.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

static const char* const SourceName = "blend";

/** The highest resolution of a curve: the limit of the Blender property */
static const Int64 MaxResolution = 1024;

/** Curve.flag: the curve is a 3D curve; Nurb.flagu: the spline is cyclic, end point clamped, Bezier knots */
static const Int64 CurveFlag3D = 1 << 0;
static const Int64 NurbCyclic = 1 << 0;
static const Int64 NurbEndPoint = 1 << 1;
static const Int64 NurbBezierKnots = 1 << 2;

/** Nurb.type */
static const Int64 NurbTypePoly = 0;
static const Int64 NurbTypeCardinal = 3;
static const Int64 NurbTypeNurbs = 4;

/** Curve.twist_mode, Curve.taper_radius_mode, Curve.bevel_mode */
static const Int64 TwistMinimum = 1;
static const Int64 TwistTangent = 2;
static const Int64 TaperOverride = 0;
static const Int64 TaperMultiply = 1;
static const Int64 BevelModeObject = 1;
static const Int64 BevelModeProfile = 2;

Int64
ClampResolution( Int64 value )
{
    return value < 1 ? 1 : ( value > MaxResolution ? MaxResolution : value );
}

Float32
TiltOf( const CBlendStructView& point )
{
    return (Float32) point.GetFloat( point.Has( "tilt" ) ? "tilt" : "alfa", 0.0 );
}

/** The basis functions of degree 'p' that are not zero at 'u' in the knot span 'span' (The NURBS Book, A2.2) */
void
BasisFunctions( Int32 span, Float64 u, Int32 p, const GUCEF::vector< Float64 >& knots, GUCEF::vector< Float64 >& basis )
{
    GUCEF::vector< Float64 > left( (size_t) p + 1, 0.0 ), right( (size_t) p + 1, 0.0 );
    basis.assign( (size_t) p + 1, 0.0 );
    basis[ 0 ] = 1.0;
    for ( Int32 j=1; j<=p; ++j )
    {
        left[ (size_t) j ] = u - knots[ (size_t) ( span + 1 - j ) ];
        right[ (size_t) j ] = knots[ (size_t) ( span + j ) ] - u;
        Float64 saved = 0.0;
        for ( Int32 r=0; r<j; ++r )
        {
            const Float64 denominator = right[ (size_t) r + 1 ] + left[ (size_t) ( j - r ) ];
            const Float64 temp = 0.0 != denominator ? basis[ (size_t) r ] / denominator : 0.0;
            basis[ (size_t) r ] = saved + right[ (size_t) r + 1 ] * temp;
            saved = left[ (size_t) ( j - r ) ] * temp;
        }
        basis[ (size_t) j ] = saved;
    }
}

MATH::TFloat32Vector3D
Point( const CBlendCurvePath& path, UInt32 index )
{
    Float32 x = 0.0f, y = 0.0f, z = 0.0f;
    path.GetPosition( index, x, y, z );
    return MATH::TFloat32Vector3D( x, y, z );
}

/** The value of a taper at a fraction of the length: the height of the taper polyline at the same fraction of its width */
Float32
TaperAt( const CBlendCurvePath& taper, Float32 fraction )
{
    const UInt32 count = taper.GetPointCount();
    if ( 0 == count )
        return 1.0f;
    Float32 minX = Point( taper, 0 ).x, maxX = minX;
    for ( UInt32 i=1; i<count; ++i )
    {
        const Float32 x = Point( taper, i ).x;
        minX = x < minX ? x : minX;
        maxX = x > maxX ? x : maxX;
    }
    const Float32 target = minX + fraction * ( maxX - minX );
    for ( UInt32 i=0; i+1<count; ++i )
    {
        const MATH::TFloat32Vector3D a = Point( taper, i ), b = Point( taper, i + 1 );
        const Float32 low = a.x < b.x ? a.x : b.x, high = a.x < b.x ? b.x : a.x;
        if ( target >= low && target <= high )
            return high > low ? a.y + ( b.y - a.y ) * ( ( target - a.x ) / ( b.x - a.x ) ) : a.y;
    }
    return Point( taper, count - 1 ).y;
}

}

/*-------------------------------------------------------------------------*/

CBlendCurveReader::CBlendCurveReader( ASSETCONVERTER::CConversionReport& report )
    : m_report( report )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBlendCurveReader::EvaluateBezier( const CBlendStructView& spline, UInt32 resolution, CBlendCurvePath& path ) const
{GUCEF_TRACE;

    const CBlendStructView first = spline.Deref( "bezt" );
    const Int64 count = spline.GetInt( "pntsu" );
    const bool isCyclic = 0 != ( spline.GetInt( "flagu" ) & NurbCyclic );
    path.SetKind( "bezier" );
    path.SetCyclic( isCyclic && count > 1 );
    if ( !first.IsValid() || count < 1 )
        return;
    const Int64 segments = isCyclic ? count : count - 1;
    for ( Int64 s=0; s<segments; ++s )
    {
        const CBlendStructView a = first.Element( (UInt32) s ), b = first.Element( (UInt32) ( ( s + 1 ) % count ) );
        if ( !a.IsValid() || !b.IsValid() )
            break;
        Float32 va[ 9 ] = { 0 }, vb[ 9 ] = { 0 };
        a.GetFloats( "vec", va, 9 );
        b.GetFloats( "vec", vb, 9 );
        const Float32 radiusA = (Float32) a.GetFloat( "radius", 1.0 ), radiusB = (Float32) b.GetFloat( "radius", 1.0 );
        const Float32 tiltA = TiltOf( a ), tiltB = TiltOf( b );
        for ( UInt32 k=0; k<resolution; ++k )
        {
            const Float32 t = (Float32) k / (Float32) resolution, u = 1.0f - t;
            const Float32 w0 = u * u * u, w1 = 3.0f * u * u * t, w2 = 3.0f * u * t * t, w3 = t * t * t;
            Float32 p[ 3 ];
            for ( UInt32 c=0; c<3; ++c )
                p[ c ] = w0 * va[ 3 + c ] + w1 * va[ 6 + c ] + w2 * vb[ c ] + w3 * vb[ 3 + c ];
            path.AddPoint( p[ 0 ], p[ 1 ], p[ 2 ], radiusA + ( radiusB - radiusA ) * t, tiltA + ( tiltB - tiltA ) * t );
        }
    }
    if ( !isCyclic || 1 == count )
    {
        const CBlendStructView last = first.Element( (UInt32) ( count - 1 ) );
        Float32 v[ 9 ] = { 0 };
        if ( last.IsValid() && last.GetFloats( "vec", v, 9 ) >= 9 )
            path.AddPoint( v[ 3 ], v[ 4 ], v[ 5 ], (Float32) last.GetFloat( "radius", 1.0 ), TiltOf( last ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CBlendCurveReader::EvaluateNurbs( const CBlendStructView& spline, UInt32 resolution, const CORE::CString& name, CBlendCurvePath& path ) const
{GUCEF_TRACE;

    const CBlendStructView first = spline.Deref( "bp" );
    const Int64 type = spline.GetInt( "type" );
    const Int64 flags = spline.GetInt( "flagu" );
    const Int64 count = first.IsValid() ? spline.GetInt( "pntsu" ) : 0;
    const bool isCyclic = 0 != ( flags & NurbCyclic );
    path.SetKind( NurbTypePoly == type ? "poly" : "nurbs" );
    path.SetCyclic( isCyclic && count > 1 );
    if ( count < 1 )
        return;

    GUCEF::vector< Float64 > x, y, z, w, radius, tilt;
    for ( Int64 i=0; i<count; ++i )
    {
        const CBlendStructView point = first.Element( (UInt32) i );
        Float32 v[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
        if ( !point.IsValid() || point.GetFloats( "vec", v, 4 ) < 3 )
            break;
        x.push_back( v[ 0 ] ); y.push_back( v[ 1 ] ); z.push_back( v[ 2 ] ); w.push_back( v[ 3 ] > 0.0f ? v[ 3 ] : 1.0f );
        radius.push_back( point.GetFloat( "radius", 1.0 ) ); tilt.push_back( TiltOf( point ) );
    }
    const Int32 n = (Int32) x.size();
    if ( NurbTypePoly == type || NurbTypeNurbs != type )
    {
        if ( NurbTypePoly != type )
            m_report.AddApproximation( SourceName, name, "a spline of the kind " + CORE::Int64ToString( type ) + " is read as a poly spline through its control points" );
        for ( Int32 i=0; i<n; ++i )
            path.AddPoint( (Float32) x[ (size_t) i ], (Float32) y[ (size_t) i ], (Float32) z[ (size_t) i ], (Float32) radius[ (size_t) i ], (Float32) tilt[ (size_t) i ] );
        return;
    }

    Int32 order = (Int32) spline.GetInt( "orderu", 4 );
    if ( order < 2 )
        order = 4;
    if ( order > n )
        order = n;
    if ( order < 2 )
    {
        path.AddPoint( (Float32) x[ 0 ], (Float32) y[ 0 ], (Float32) z[ 0 ], (Float32) radius[ 0 ], (Float32) tilt[ 0 ] );
        return;
    }
    const bool isClamped = 0 != ( flags & ( NurbEndPoint | NurbBezierKnots ) );
    if ( 0 != ( flags & NurbBezierKnots ) )
        m_report.AddApproximation( SourceName, name, "a NURBS spline with Bezier knots is evaluated with end point clamped knots" );

    // a cyclic spline without clamped knots wraps its control points
    const Int32 total = isCyclic && !isClamped ? n + order - 1 : n;
    GUCEF::vector< Float64 > knots( (size_t) ( total + order ), 0.0 );
    for ( Int32 i=0; i<total+order; ++i )
        knots[ (size_t) i ] = isClamped ? ( i < order ? 0.0 : ( i >= total ? (Float64) ( total - order + 1 ) : (Float64) ( i - order + 1 ) ) ) : (Float64) i;
    const Float64 uMin = knots[ (size_t) order - 1 ], uMax = knots[ (size_t) total ];

    const Int32 samples = (Int32) ( (Int64) resolution * n > 1 ? (Int64) resolution * n : 2 );
    GUCEF::vector< Float64 > basis;
    for ( Int32 j=0; j<samples; ++j )
    {
        const Float64 fraction = isCyclic ? (Float64) j / samples : (Float64) j / ( samples - 1 );
        const Float64 u = uMin + ( uMax - uMin ) * fraction;
        Int32 span = order - 1;
        while ( span < total - 1 && knots[ (size_t) span + 1 ] <= u )
            ++span;
        BasisFunctions( span, u, order - 1, knots, basis );
        Float64 px = 0.0, py = 0.0, pz = 0.0, pw = 0.0, pr = 0.0, pt = 0.0, pb = 0.0;
        for ( Int32 r=0; r<order; ++r )
        {
            const size_t c = (size_t) ( ( span - ( order - 1 ) + r ) % n );
            const Float64 b = basis[ (size_t) r ], bw = b * w[ c ];
            px += bw * x[ c ]; py += bw * y[ c ]; pz += bw * z[ c ]; pw += bw;
            pr += b * radius[ c ]; pt += b * tilt[ c ]; pb += b;
        }
        if ( 0.0 == pw || 0.0 == pb )
            continue;
        path.AddPoint( (Float32) ( px / pw ), (Float32) ( py / pw ), (Float32) ( pz / pw ), (Float32) ( pr / pb ), (Float32) ( pt / pb ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CBlendCurveReader::ReadPaths( const CBlendStructView& curve, const CORE::CString& name, TPathVector& paths ) const
{GUCEF_TRACE;

    CBlendStructView::TViewVector splines;
    if ( !curve.GetList( "nurb", splines ) )
        return;
    const Int64 renderResolution = curve.GetInt( "resolu_ren", 0 );
    for ( size_t s=0; s<splines.size(); ++s )
    {
        if ( splines[ s ].GetInt( "pntsv" ) > 1 )
        {
            m_report.AddSkipped( SourceName, name, "a NURBS surface patch of the curve is not evaluated" );
            continue;
        }
        const UInt32 resolution = (UInt32) ClampResolution( renderResolution > 0 ? renderResolution : splines[ s ].GetInt( "resolu", 12 ) );
        CBlendCurvePath path;
        path.SetMaterialSlot( (Int32) splines[ s ].GetInt( "mat_nr" ) );
        if ( 0 != splines[ s ].GetPointer( "bezt" ) )
            EvaluateBezier( splines[ s ], resolution, path );
        else
        if ( 0 != splines[ s ].GetPointer( "bp" ) )
            EvaluateNurbs( splines[ s ], resolution, name, path );
        if ( path.GetPointCount() > 0 )
            paths.push_back( path );
    }
}

/*-------------------------------------------------------------------------*/

bool
CBlendCurveReader::HasGeometry( const CBlendStructView& curve ) const
{GUCEF_TRACE;

    return curve.GetFloat( "ext1" ) > 0.0 || curve.GetFloat( "ext2" ) > 0.0 || curve.Deref( "bevobj" ).IsValid();
}

/*-------------------------------------------------------------------------*/

bool
CBlendCurveReader::ReadProfile( const CBlendStructView& curve, const CORE::CString& name, GUCEF::vector< Float32 >& profile, bool& isClosed ) const
{GUCEF_TRACE;

    const Float32 extrude = (Float32) curve.GetFloat( "ext1" ), depth = (Float32) curve.GetFloat( "ext2" );
    const Int64 mode = curve.Has( "bevel_mode" ) ? curve.GetInt( "bevel_mode" ) : -1;
    const CBlendStructView bevelObject = curve.Deref( "bevobj" );
    if ( BevelModeProfile == mode )
        m_report.AddApproximation( SourceName, name, "the bevel uses a profile curve: it is evaluated as a round bevel" );
    if ( BevelModeObject == mode && !bevelObject.IsValid() )
        m_report.AddWarning( SourceName, name, "the bevel mode is object but the curve has no bevel object: it is evaluated as a round bevel" );

    profile.clear();
    if ( bevelObject.IsValid() && ( mode < 0 || BevelModeObject == mode ) )
    {
        TPathVector shapes;
        ReadPaths( bevelObject.Deref( "data" ), name, shapes );
        if ( shapes.empty() || shapes[ 0 ].GetPointCount() < 2 )
        {
            m_report.AddWarning( SourceName, name, "the bevel object has no spline with two points: the bevel is not made" );
            return false;
        }
        for ( UInt32 i=0; i<shapes[ 0 ].GetPointCount(); ++i )
        {
            const MATH::TFloat32Vector3D p = Point( shapes[ 0 ], i );
            profile.push_back( p.x ); profile.push_back( p.y );
        }
        isClosed = shapes[ 0 ].IsCyclic();
        return true;
    }
    if ( depth > 0.0f )
    {
        const Int64 resolution = curve.GetInt( "bevresol" );
        const UInt32 ring = (UInt32) ( 4 + 2 * ( resolution < 0 ? 0 : ( resolution > MaxResolution ? MaxResolution : resolution ) ) );
        for ( UInt32 j=0; j<ring; ++j )
        {
            const Float32 angle = MATH::CTMathConstants< Float32 >::TwoPi() * (Float32) j / (Float32) ring;
            Float32 px = depth * MATH::CTNumericTraits< Float32 >::Cos( angle ), py = depth * MATH::CTNumericTraits< Float32 >::Sin( angle );
            py += py > 1e-6f * depth ? extrude : ( py < -1e-6f * depth ? -extrude : 0.0f );
            profile.push_back( px ); profile.push_back( py );
        }
        isClosed = true;
        return true;
    }
    if ( extrude > 0.0f )
    {
        profile.push_back( 0.0f ); profile.push_back( -extrude );
        profile.push_back( 0.0f ); profile.push_back( extrude );
        isClosed = false;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CBlendCurveReader::ReadTaper( const CBlendStructView& curve, const CORE::CString& name, TPathVector& taper ) const
{GUCEF_TRACE;

    const CBlendStructView taperObject = curve.Deref( "taperobj" );
    if ( !taperObject.IsValid() )
        return false;
    ReadPaths( taperObject.Deref( "data" ), name, taper );
    if ( taper.empty() || taper[ 0 ].GetPointCount() < 2 )
    {
        m_report.AddWarning( SourceName, name, "the taper object has no spline with two points: the taper is not applied" );
        taper.clear();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBlendCurveReader::BuildMesh( const CBlendStructView& curve, const CORE::CString& name, ASSETCONVERTER::CAssetMesh& mesh ) const
{GUCEF_TRACE;

    GUCEF::vector< Float32 > profile;
    bool isProfileClosed = false;
    if ( !ReadProfile( curve, name, profile, isProfileClosed ) )
        return false;
    TPathVector paths;
    ReadPaths( curve, name, paths );
    TPathVector taper;
    const bool hasTaper = ReadTaper( curve, name, taper );
    const Int64 radiusMode = curve.GetInt( "taper_radius_mode", TaperOverride );

    const Int64 twist = curve.GetInt( "twist_mode", 0 );
    const bool isMinimumTwist = ( TwistMinimum == twist || TwistTangent == twist ) && 0 != ( curve.GetInt( "flag" ) & CurveFlag3D );
    if ( TwistTangent == twist )
        m_report.AddApproximation( SourceName, name, "the twist mode tangent is evaluated as minimum twist" );
    if ( curve.Has( "bevfac1" ) && ( fabs( curve.GetFloat( "bevfac1" ) ) > 1e-6 || fabs( curve.GetFloat( "bevfac2", 1.0 ) - 1.0 ) > 1e-6 ) )
        m_report.AddApproximation( SourceName, name, "the bevel factors (start and end of the bevel along the curve) are not applied: the whole curve is swept" );
    m_report.AddInfo( SourceName, name, "the ends of the swept curve are open: the fill of the caps is not made" );

    const UInt32 profileCount = (UInt32) ( profile.size() / 2 );
    GUCEF::map< Int32, size_t > subMeshOfSlot;
    for ( size_t p=0; p<paths.size(); ++p )
    {
        const CBlendCurvePath& path = paths[ p ];
        const UInt32 count = path.GetPointCount();
        if ( count < 2 )
            continue;
        GUCEF::map< Int32, size_t >::const_iterator known = subMeshOfSlot.find( path.GetMaterialSlot() );
        if ( known == subMeshOfSlot.end() )
        {
            ASSETCONVERTER::CAssetSubMesh sub;
            sub.m_materialIndex = path.GetMaterialSlot();
            mesh.subMeshes.push_back( sub );
            known = subMeshOfSlot.insert( std::make_pair( path.GetMaterialSlot(), mesh.subMeshes.size() - 1 ) ).first;
        }
        ASSETCONVERTER::CAssetSubMesh& sub = mesh.subMeshes[ (*known).second ];
        const UInt32 base = sub.GetVertexCount();

        const Float32 total = path.GetLength();
        Float32 travelled = 0.0f;
        MATH::TFloat32Vector3D previousUp( 0.0f, 0.0f, 1.0f );
        for ( UInt32 i=0; i<count; ++i )
        {
            // the tangent: central difference, one sided at the ends of an open path
            const UInt32 before = i > 0 ? i - 1 : ( path.IsCyclic() ? count - 1 : 0 );
            const UInt32 after = i + 1 < count ? i + 1 : ( path.IsCyclic() ? 0 : count - 1 );
            MATH::TFloat32Vector3D tangent = Point( path, after ) - Point( path, before );
            if ( !tangent.TryNormalize( tangent, 1e-12f ) )
                tangent = MATH::TFloat32Vector3D( 1.0f, 0.0f, 0.0f );

            MATH::TFloat32Vector3D up = isMinimumTwist && i > 0 ? previousUp : MATH::TFloat32Vector3D( 0.0f, 0.0f, 1.0f );
            up = up - tangent * tangent.Dot( up );
            if ( !up.TryNormalize( up, 1e-6f ) )
            {
                up = MATH::TFloat32Vector3D( 1.0f, 0.0f, 0.0f ) - tangent * tangent.x;
                up = up.Normalized();
            }
            previousUp = up;
            MATH::TFloat32Vector3D side = up.Cross( tangent );
            const Float32 tilt = path.GetTilt( i );
            if ( 0.0f != tilt )
            {
                const Float32 c = MATH::CTNumericTraits< Float32 >::Cos( tilt ), s = MATH::CTNumericTraits< Float32 >::Sin( tilt );
                const MATH::TFloat32Vector3D rotatedSide = side * c + up * s;
                up = up * c - side * s;
                side = rotatedSide;
            }

            Float32 radius = path.GetRadius( i );
            if ( hasTaper )
            {
                const Float32 taperValue = TaperAt( taper[ 0 ], total > 0.0f ? travelled / total : 0.0f );
                radius = TaperOverride == radiusMode ? taperValue : ( TaperMultiply == radiusMode ? radius * taperValue : radius + taperValue );
            }
            const MATH::TFloat32Vector3D origin = Point( path, i );
            for ( UInt32 j=0; j<profileCount; ++j )
            {
                const MATH::TFloat32Vector3D p = origin + side * ( profile[ (size_t) j * 2 ] * radius ) + up * ( profile[ (size_t) j * 2 + 1 ] * radius );
                sub.m_positions.push_back( p.x ); sub.m_positions.push_back( p.y ); sub.m_positions.push_back( p.z );
            }
            if ( i + 1 < count || path.IsCyclic() )
            {
                const MATH::TFloat32Vector3D next = Point( path, after );
                travelled += ( next - origin ).GetLength();
            }
        }

        const UInt32 rings = path.IsCyclic() ? count : count - 1;
        const UInt32 columns = isProfileClosed ? profileCount : profileCount - 1;
        for ( UInt32 r=0; r<rings; ++r )
            for ( UInt32 c=0; c<columns; ++c )
            {
                const UInt32 a = base + r * profileCount + c, b = base + r * profileCount + ( c + 1 ) % profileCount;
                const UInt32 nextRing = ( r + 1 ) % count;
                const UInt32 d = base + nextRing * profileCount + c, e = base + nextRing * profileCount + ( c + 1 ) % profileCount;
                sub.m_indices.push_back( a ); sub.m_indices.push_back( b ); sub.m_indices.push_back( d );
                sub.m_indices.push_back( b ); sub.m_indices.push_back( e ); sub.m_indices.push_back( d );
            }
    }
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        CBlendMeshEditor::ComputeSurfaceNormals( mesh.subMeshes[ s ], mesh.subMeshes[ s ].m_normals );
    return !mesh.subMeshes.empty();
}

/*-------------------------------------------------------------------------*/

void
CBlendCurveReader::WriteExtras( const CBlendStructView& curve, const CORE::CString& name, const TPathVector& paths, CORE::CDataNode& extras ) const
{GUCEF_TRACE;

    CORE::CDataNode* facts = extras.AddChild( "curve", GUCEF_DATATYPE_OBJECT );
    const bool is3D = 0 != ( curve.GetInt( "flag" ) & CurveFlag3D );
    facts->SetAttribute( "is3D", is3D );
    CBlendStructView::TViewVector splines;
    curve.GetList( "nurb", splines );
    for ( size_t s=0; s<splines.size(); ++s )
    {
        CORE::CDataNode* item = facts->AddChild( "spline", GUCEF_DATATYPE_OBJECT );
        const bool isBezier = 0 != splines[ s ].GetPointer( "bezt" );
        const Int64 count = splines[ s ].GetInt( "pntsu" );
        item->SetAttribute( "type", isBezier ? "bezier" : ( NurbTypePoly == splines[ s ].GetInt( "type" ) ? "poly" : ( NurbTypeCardinal == splines[ s ].GetInt( "type" ) ? "cardinal" : "nurbs" ) ) );
        item->SetAttribute( "cyclic", 0 != ( splines[ s ].GetInt( "flagu" ) & NurbCyclic ) );
        item->SetAttribute( "order", (Int32) splines[ s ].GetInt( "orderu" ) );
        const CBlendStructView first = splines[ s ].Deref( isBezier ? "bezt" : "bp" );
        for ( Int64 i=0; i<count && first.IsValid(); ++i )
        {
            const CBlendStructView point = first.Element( (UInt32) i );
            Float32 v[ 9 ] = { 0 };
            if ( !point.IsValid() || point.GetFloats( "vec", v, isBezier ? 9 : 4 ) < 3 )
                break;
            CORE::CDataNode* entry = item->AddChild( "point", GUCEF_DATATYPE_OBJECT );
            entry->SetAttribute( "x", v[ isBezier ? 3 : 0 ] ); entry->SetAttribute( "y", v[ isBezier ? 4 : 1 ] ); entry->SetAttribute( "z", v[ isBezier ? 5 : 2 ] );
            if ( isBezier )
            {
                entry->SetAttribute( "leftX", v[ 0 ] ); entry->SetAttribute( "leftY", v[ 1 ] ); entry->SetAttribute( "leftZ", v[ 2 ] );
                entry->SetAttribute( "rightX", v[ 6 ] ); entry->SetAttribute( "rightY", v[ 7 ] ); entry->SetAttribute( "rightZ", v[ 8 ] );
            }
            else
                entry->SetAttribute( "w", v[ 3 ] );
            entry->SetAttribute( "radius", (Float32) point.GetFloat( "radius", 1.0 ) );
            entry->SetAttribute( "tilt", TiltOf( point ) );
        }
    }
    if ( !HasGeometry( curve ) )
        for ( size_t p=0; p<paths.size(); ++p )
            if ( paths[ p ].IsCyclic() && !is3D )
            {
                m_report.AddSkipped( SourceName, name, "a closed spline of a 2D curve is filled in Blender: the fill is not made, the curve is in the node extras" );
                break;
            }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
