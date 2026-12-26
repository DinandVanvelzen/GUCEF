/*
 *  assetpluginBLEND: Evaluation of Blender text objects to meshes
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

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_MATH_CTNUMERICTRAITS_H
#include "gucefMATH_CTNumericTraits.h"
#define GUCEF_MATH_CTNUMERICTRAITS_H
#endif /* GUCEF_MATH_CTNUMERICTRAITS_H ? */

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VECTORGFX_CGFXGLOBAL_H
#include "gucefVECTORGFX_CGfxGlobal.h"
#define GUCEF_VECTORGFX_CGFXGLOBAL_H
#endif /* GUCEF_VECTORGFX_CGFXGLOBAL_H ? */

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H
#include "gucefVECTORGFX_CGlyphOutlineRegistry.h"
#define GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H
#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEREGISTRY_H ? */

#ifndef GUCEF_VECTORGFX_CPATHFLATTENER_H
#include "gucefVECTORGFX_CPathFlattener.h"
#define GUCEF_VECTORGFX_CPATHFLATTENER_H
#endif /* GUCEF_VECTORGFX_CPATHFLATTENER_H ? */

#ifndef GUCEF_GEOMETRY_POLYGONTRIANGULATION_H
#include "gucefGEOMETRY_PolygonTriangulation.h"
#define GUCEF_GEOMETRY_POLYGONTRIANGULATION_H
#endif /* GUCEF_GEOMETRY_POLYGONTRIANGULATION_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHEDITOR_H
#include "assetpluginBLEND_CBlendMeshEditor.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHEDITOR_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDMESHEDITOR_H ? */

#include "assetpluginBLEND_CBlendTextMesher.h"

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

/** Curve.flag: fill the front, fill the back */
static const Int64 CurveFlagFront = 1 << 1;
static const Int64 CurveFlagBack = 1 << 2;

/** CharInfo.flag: bold, italic, underline, small caps */
static const Int64 CharBold = 1 << 0;
static const Int64 CharItalic = 1 << 1;
static const Int64 CharUnderline = 1 << 2;
static const Int64 CharSmallCaps = 1 << 3;

/** Curve.spacemode: left, middle, right, justify, flush */
static const Int64 AlignMiddle = 1;
static const Int64 AlignRight = 2;

/** Curve.align_y: top baseline, top, centre, bottom baseline, bottom */
static const Int64 AlignYTop = 1;
static const Int64 AlignYCenter = 2;
static const Int64 AlignYBottomBaseline = 3;
static const Int64 AlignYBottom = 4;

/** The outlines are flattened in thousandths of an em with this tolerance */
static const Float64 OutlineScale = 1000.0;
static const Float64 OutlineTolerance = 0.05;

/** The largest factor by which a miter lengthens the offset of a contour vertex */
static const Float32 MaxMiter = 4.0f;

typedef MATH::CTPoint2D< Float32 > TPoint;
typedef GUCEF::vector< TPoint > TRing;

/** One glyph: its contours in ems (Y up) as outer rings (counter-clockwise) with their holes (clockwise), and the advance */
class CGlyph
{
    public:

    CGlyph( void ) : m_outers(), m_holes(), m_advance( 0.0 ), m_isValid( false ) {}

    GUCEF::vector< TRing >& Outers( void ) { return m_outers; }
    const GUCEF::vector< TRing >& Outers( void ) const { return m_outers; }
    GUCEF::vector< GUCEF::vector< TRing > >& Holes( void ) { return m_holes; }
    const GUCEF::vector< GUCEF::vector< TRing > >& Holes( void ) const { return m_holes; }
    Float64 GetAdvance( void ) const { return m_advance; }
    Float64& AdvanceRef( void ) { return m_advance; }
    bool IsValid( void ) const { return m_isValid; }
    void SetValid( bool isValid ) { m_isValid = isValid; }

    private:

    GUCEF::vector< TRing > m_outers;
    GUCEF::vector< GUCEF::vector< TRing > > m_holes;
    Float64 m_advance;
    bool m_isValid;
};

Float64
SignedArea( const TRing& ring )
{
    Float64 area = 0.0;
    for ( size_t i=0; i<ring.size(); ++i )
    {
        const TPoint& a = ring[ i ];
        const TPoint& b = ring[ ( i + 1 ) % ring.size() ];
        area += (Float64) a.x * b.y - (Float64) b.x * a.y;
    }
    return area * 0.5;
}

bool
Contains( const TRing& ring, const TPoint& p )
{
    bool inside = false;
    for ( size_t i=0, j=ring.size()-1; i<ring.size(); j=i++ )
        if ( ( ring[ i ].y > p.y ) != ( ring[ j ].y > p.y ) && p.x < ( ring[ j ].x - ring[ i ].x ) * ( p.y - ring[ i ].y ) / ( ring[ j ].y - ring[ i ].y ) + ring[ i ].x )
            inside = !inside;
    return inside;
}

/** The glyph of a font: flattened, Y up, contours sorted into outer rings and the holes inside them */
void
MakeGlyph( const VECTORGFX::CGlyphOutlineFont& font, UInt32 codePoint, CGlyph& glyph )
{GUCEF_TRACE;

    glyph.AdvanceRef() = 0.0;
    glyph.SetValid( false );
    VECTORGFX::CShapePath outline;
    if ( !font.GetGlyph( codePoint, outline, glyph.AdvanceRef() ) )
        return;
    glyph.SetValid( true );
    VECTORGFX::CFlattenedPath flat;
    VECTORGFX::CPathFlattener::Flatten( outline, VECTORGFX::CAffine2D::Scaling( OutlineScale, -OutlineScale ), OutlineTolerance, flat );

    GUCEF::vector< TRing > rings;
    for ( UInt32 c=0; c<flat.GetContourCount(); ++c )
    {
        TRing ring;
        const Float64* points = flat.GetPoints() + (size_t) flat.GetContourStart( c ) * 2;
        for ( UInt32 p=0; p<flat.GetContourPointCount( c ); ++p )
        {
            const TPoint point( (Float32) ( points[ p * 2 ] / OutlineScale ), (Float32) ( points[ p * 2 + 1 ] / OutlineScale ) );
            if ( ring.empty() || ring.back().x != point.x || ring.back().y != point.y )
                ring.push_back( point );
        }
        if ( ring.size() > 1 && ring.front().x == ring.back().x && ring.front().y == ring.back().y )
            ring.pop_back();
        if ( ring.size() >= 3 && 0.0 != SignedArea( ring ) )
            rings.push_back( ring );
    }

    // the orientation of the contour with the largest area is the orientation of the outer contours
    Float64 largest = 0.0;
    for ( size_t r=0; r<rings.size(); ++r )
        if ( fabs( SignedArea( rings[ r ] ) ) > fabs( largest ) )
            largest = SignedArea( rings[ r ] );
    GUCEF::vector< size_t > outerOf;
    for ( size_t r=0; r<rings.size(); ++r )
        if ( ( SignedArea( rings[ r ] ) > 0.0 ) == ( largest > 0.0 ) )
        {
            if ( largest < 0.0 )
                std::reverse( rings[ r ].begin(), rings[ r ].end() );
            glyph.Outers().push_back( rings[ r ] );
            outerOf.push_back( r );
        }
    glyph.Holes().resize( glyph.Outers().size() );
    for ( size_t r=0; r<rings.size(); ++r )
    {
        if ( ( SignedArea( rings[ r ] ) > 0.0 ) == ( largest > 0.0 ) )
            continue;
        if ( largest > 0.0 )
            std::reverse( rings[ r ].begin(), rings[ r ].end() );
        // the smallest outer ring that contains the hole
        size_t best = glyph.Outers().size();
        for ( size_t o=0; o<glyph.Outers().size(); ++o )
            if ( Contains( glyph.Outers()[ o ], rings[ r ][ 0 ] ) && ( best == glyph.Outers().size() || fabs( SignedArea( glyph.Outers()[ o ] ) ) < fabs( SignedArea( glyph.Outers()[ best ] ) ) ) )
                best = o;
        if ( best < glyph.Outers().size() )
            glyph.Holes()[ best ].push_back( rings[ r ] );
    }
}

/** A character of the text with its place: the code point, its font and slot, its offset on the line (in ems, before alignment) and its line */
class CPlacedChar
{
    public:

    CPlacedChar( void ) : m_codePoint( 0 ), m_fontIndex( 0 ), m_x( 0.0 ), m_line( 0 ), m_slot( 0 ) {}

    UInt32 GetCodePoint( void ) const { return m_codePoint; }
    void SetCodePoint( UInt32 codePoint ) { m_codePoint = codePoint; }
    Int32 GetFontIndex( void ) const { return m_fontIndex; }
    void SetFontIndex( Int32 fontIndex ) { m_fontIndex = fontIndex; }
    Float64 GetX( void ) const { return m_x; }
    void SetX( Float64 x ) { m_x = x; }
    Int32 GetLine( void ) const { return m_line; }
    void SetLine( Int32 line ) { m_line = line; }
    Int32 GetSlot( void ) const { return m_slot; }
    void SetSlot( Int32 slot ) { m_slot = slot; }

    private:

    UInt32 m_codePoint;
    Int32 m_fontIndex;
    Float64 m_x;
    Int32 m_line;
    Int32 m_slot;
};

/** A cross section point of the side walls: x is the offset along the contour normal, y the height */
typedef TPoint TProfilePoint;

UInt32
Index( ASSETCONVERTER::CAssetSubMesh& sub, Float32 x, Float32 y, Float32 z )
{
    const UInt32 index = sub.GetVertexCount();
    sub.m_positions.push_back( x ); sub.m_positions.push_back( y ); sub.m_positions.push_back( z );
    return index;
}

}

/*-------------------------------------------------------------------------*/

CBlendTextMesher::CBlendTextMesher( ASSETCONVERTER::CConversionReport& report, CBlendPathResolver& resolver )
    : m_report( report )
    , m_resolver( resolver )
    , m_fonts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBlendTextMesher::IsText( const CBlendStructView& curve )
{GUCEF_TRACE;

    return curve.IsValid() && curve.Has( "len_wchar" ) && curve.Has( "strinfo" ) && curve.GetInt( "len_wchar" ) > 0 && curve.GetPointer( "str" ) != 0;
}

/*-------------------------------------------------------------------------*/

VECTORGFX::TGlyphOutlineFontPtr
CBlendTextMesher::LoadFont( const CBlendStructView& vfont, const CORE::CString& name )
{GUCEF_TRACE;

    const UInt64 key = ( (UInt64) reinterpret_cast< size_t >( vfont.GetFile() ) << 1 ) ^ vfont.GetOffset();
    TFontMap::const_iterator known = m_fonts.find( key );
    if ( known != m_fonts.end() )
        return (*known).second;

    VECTORGFX::TGlyphOutlineFontPtr font;
    const CORE::CString fontName = vfont.GetString( "name" );
    CORE::CDynamicBuffer data;
    const CBlendStructView packed = vfont.Deref( "packedfile" );
    UInt64 dataOffset = 0, available = 0;
    const Int64 size = packed.IsValid() ? packed.GetInt( "size" ) : 0;
    if ( size > 0 && packed.GetData( "data", dataOffset, available ) && (UInt64) size <= available )
        data.CopyFrom( (UInt32) size, vfont.GetFile()->GetBytes( dataOffset, (UInt64) size ) );
    else
    if ( !fontName.IsNULLOrEmpty() && fontName != "<builtin>" )
    {
        const CORE::CString path = m_resolver.Resolve( fontName );
        if ( path.IsNULLOrEmpty() || !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( data, path, "rb" ) )
            m_report.AddWarning( SourceName, name, "the font file " + fontName + " is not in the pack: the text that uses it has no mesh" );
    }
    else
        m_report.AddSkipped( SourceName, name, "the text uses the built-in font of Blender, which has no data in the file and cannot be reproduced: the text has no mesh" );

    if ( data.GetDataSize() > 0 )
    {
        font = VECTORGFX::CGfxGlobal::Instance()->GetGlyphOutlineRegistry().OpenFont( data );
        if ( font.IsNULL() )
            m_report.AddWarning( SourceName, name, "no glyph outline extractor reads the font " + fontName + " (the font plug-in is not loaded or the data is not a font): the text has no mesh" );
    }
    m_fonts[ key ] = font;
    return font;
}

/*-------------------------------------------------------------------------*/

bool
CBlendTextMesher::BuildMesh( const CBlendStructView& curve, const CORE::CString& name, ASSETCONVERTER::CAssetMesh& mesh )
{GUCEF_TRACE;

    // the string: UTF-8 in the file
    UInt64 stringOffset = 0, stringAvailable = 0;
    const Int64 byteCount = curve.GetInt( "len" );
    if ( byteCount <= 0 || !curve.GetData( "str", stringOffset, stringAvailable ) )
        return false;
    const UInt8* bytes = curve.GetFile()->GetBytes( stringOffset, (UInt64) byteCount < stringAvailable ? (UInt64) byteCount : stringAvailable );
    GUCEF::vector< UInt32 > codePoints;
    const UInt32 usable = (UInt32) ( (UInt64) byteCount < stringAvailable ? (UInt64) byteCount : stringAvailable );
    for ( UInt32 offset=0; offset<usable; )
    {
        UInt32 codePoint = 0, size = 0;
        if ( !CORE::CString::TryDecodeCodepoint( reinterpret_cast< const char* >( bytes ) + offset, usable - offset, codePoint, size ) || 0 == size )
        {
            m_report.AddWarning( SourceName, name, "the text holds bytes that are not UTF-8: the text ends there" );
            break;
        }
        codePoints.push_back( codePoint );
        offset += size;
    }
    if ( codePoints.empty() )
        return false;

    // the fonts of the four styles; a style without a font uses the regular one
    VECTORGFX::TGlyphOutlineFontPtr fonts[ 4 ];
    const char* const fontFields[ 4 ] = { "vfont", "vfontb", "vfonti", "vfontbi" };
    for ( UInt32 f=0; f<4; ++f )
    {
        const CBlendStructView vfont = curve.Deref( fontFields[ f ] );
        if ( vfont.IsValid() && ( 0 == f || vfont.GetOffset() != curve.Deref( "vfont" ).GetOffset() ) )
            fonts[ f ] = LoadFont( vfont, name );
    }
    if ( fonts[ 0 ].IsNULL() )
        return false;

    if ( curve.Deref( "textoncurve" ).IsValid() )
        m_report.AddWarning( SourceName, name, "the text follows a curve (text on curve): the text is laid out in a straight line" );
    if ( curve.Deref( "bevobj" ).IsValid() || curve.Deref( "taperobj" ).IsValid() )
        m_report.AddWarning( SourceName, name, "a bevel object or taper object on text is not applied: the round bevel of the depth is used" );
    const CBlendStructView boxes = curve.Deref( "tb" );
    if ( boxes.IsValid() && ( boxes.GetFloat( "w" ) > 0.0 || curve.GetInt( "totbox" ) > 1 ) )
        m_report.AddWarning( SourceName, name, "the text frames (wrapping inside a width, text flowing over several frames, justify and flush against the frame width) are not evaluated: the text is laid out without wrapping" );

    const Float64 fontSize = curve.GetFloat( "fsize", 1.0 );
    const Float64 spacing = curve.GetFloat( "spacing", 1.0 ), wordSpace = curve.GetFloat( "wordspace", 1.0 ), lineDistance = curve.GetFloat( "linedist", 1.0 );
    const Float64 shear = curve.GetFloat( "shear" );
    const Int64 align = curve.GetInt( "spacemode" ), alignY = curve.GetInt( "align_y" );
    const CBlendStructView infos = curve.Deref( "strinfo" );
    const bool isMaterialOneBased = curve.GetFile()->GetVersion() < 290;

    // the placement of the characters, line by line
    GUCEF::vector< CPlacedChar > placed;
    GUCEF::vector< Float64 > lineWidths;
    Float64 x = 0.0;
    Int32 line = 0;
    bool hasUnderline = false, hasSmallCaps = false;
    for ( size_t i=0; i<codePoints.size(); ++i )
    {
        const CBlendStructView info = infos.IsValid() ? infos.Element( (UInt32) i ) : CBlendStructView();
        const Int64 flags = info.IsValid() ? info.GetInt( "flag" ) : 0;
        hasUnderline = hasUnderline || 0 != ( flags & CharUnderline );
        hasSmallCaps = hasSmallCaps || 0 != ( flags & CharSmallCaps );
        if ( 10 == codePoints[ i ] || 13 == codePoints[ i ] )
        {
            lineWidths.push_back( x );
            x = 0.0;
            ++line;
            continue;
        }
        Int32 fontIndex = ( 0 != ( flags & CharBold ) ? 1 : 0 ) + ( 0 != ( flags & CharItalic ) ? 2 : 0 );
        if ( fonts[ fontIndex ].IsNULL() )
            fontIndex = 0;
        CGlyph glyph;
        MakeGlyph( *fonts[ fontIndex ], codePoints[ i ], glyph );
        CPlacedChar item;
        item.SetCodePoint( codePoints[ i ] );
        item.SetFontIndex( fontIndex );
        item.SetX( x );
        item.SetLine( line );
        Int64 slot = info.IsValid() ? info.GetInt( "mat_nr" ) : 0;
        if ( isMaterialOneBased && slot > 0 )
            --slot;
        item.SetSlot( (Int32) ( slot < 0 ? 0 : slot ) );
        placed.push_back( item );
        x += glyph.GetAdvance() * spacing * ( 32 == codePoints[ i ] ? wordSpace : 1.0 ) * ( 1.0 + ( info.IsValid() ? info.GetFloat( "kern" ) : 0.0 ) / 40.0 );
    }
    lineWidths.push_back( x );
    if ( hasUnderline )
        m_report.AddWarning( SourceName, name, "the underline of characters is not evaluated" );
    if ( hasSmallCaps )
        m_report.AddWarning( SourceName, name, "small caps are not evaluated: the characters have their own size" );
    if ( align > AlignRight )
        m_report.AddInfo( SourceName, name, "justify and flush alignment need a text frame width: the lines are aligned left" );
    if ( alignY == AlignYTop || alignY == AlignYCenter || alignY == AlignYBottom )
        m_report.AddApproximation( SourceName, name, "the vertical alignment uses the ascent and descent of the font; Blender uses the extent of the text" );

    const VECTORGFX::CGlyphFontMetrics metrics = fonts[ 0 ]->GetMetrics();
    const Float64 totalHeight = metrics.GetAscent() + metrics.GetDescent() + (Float64) ( lineWidths.size() - 1 ) * lineDistance;
    Float64 shiftY = 0.0;
    if ( AlignYTop == alignY )
        shiftY = -metrics.GetAscent();
    else
    if ( AlignYCenter == alignY )
        shiftY = totalHeight * 0.5 - metrics.GetAscent();
    else
    if ( AlignYBottomBaseline == alignY )
        shiftY = (Float64) ( lineWidths.size() - 1 ) * lineDistance;
    else
    if ( AlignYBottom == alignY )
        shiftY = (Float64) ( lineWidths.size() - 1 ) * lineDistance + metrics.GetDescent();

    // the shape of the sides: the profile from the lowest to the highest point along the outside
    const Float32 extrude = (Float32) curve.GetFloat( "ext1" ), depth = (Float32) curve.GetFloat( "ext2" );
    const Int64 flag = curve.GetInt( "flag" );
    GUCEF::vector< TProfilePoint > profile;
    if ( depth > 0.0f )
    {
        const Int64 resolution = curve.GetInt( "bevresol" );
        const UInt32 steps = (UInt32) ( 2 + ( resolution < 0 ? 0 : ( resolution > 1024 ? 1024 : resolution ) ) );
        for ( UInt32 k=0; k<=steps; ++k )
        {
            const Float32 angle = MATH::CTMathConstants< Float32 >::Pi() * ( (Float32) k / (Float32) steps - 0.5f );
            TProfilePoint point;
            point.x = k == 0 || k == steps ? 0.0f : depth * MATH::CTNumericTraits< Float32 >::Cos( angle );
            const Float32 rise = depth * MATH::CTNumericTraits< Float32 >::Sin( angle );
            if ( k == 0 || k == steps )
                point.y = rise + ( k == 0 ? -extrude : extrude );
            else
            if ( rise > 1e-6f * depth )
                point.y = rise + extrude;
            else
            if ( rise < -1e-6f * depth )
                point.y = rise - extrude;
            else
            {
                point.y = -extrude;
                profile.push_back( point );
                point.y = extrude;
            }
            profile.push_back( point );
        }
    }
    else
    if ( extrude > 0.0f )
    {
        const TProfilePoint low( 0.0f, -extrude ), high( 0.0f, extrude );
        profile.push_back( low ); profile.push_back( high );
    }
    const bool hasFront = 0 != ( flag & CurveFlagFront ), hasBack = 0 != ( flag & CurveFlagBack );
    if ( !hasFront && !hasBack && profile.empty() )
    {
        m_report.AddWarning( SourceName, name, "the text has no fill and no extrusion or bevel: it has no mesh" );
        return false;
    }
    const Float32 top = profile.empty() ? 0.0f : profile.back().y, bottom = profile.empty() ? 0.0f : profile.front().y;

    GEOMETRY::CTPolygonTriangulator< Float32 > triangulator;
    GUCEF::map< Int32, size_t > subMeshOfSlot;
    for ( size_t c=0; c<placed.size(); ++c )
    {
        const CPlacedChar& item = placed[ c ];
        CGlyph glyph;
        MakeGlyph( *fonts[ item.GetFontIndex() ], item.GetCodePoint(), glyph );
        if ( glyph.Outers().empty() )
            continue;
        GUCEF::map< Int32, size_t >::const_iterator known = subMeshOfSlot.find( item.GetSlot() );
        if ( known == subMeshOfSlot.end() )
        {
            ASSETCONVERTER::CAssetSubMesh created;
            created.m_materialIndex = item.GetSlot();
            mesh.subMeshes.push_back( created );
            known = subMeshOfSlot.insert( std::make_pair( item.GetSlot(), mesh.subMeshes.size() - 1 ) ).first;
        }
        ASSETCONVERTER::CAssetSubMesh& sub = mesh.subMeshes[ (*known).second ];

        Float64 lineOffset = 0.0;
        if ( AlignMiddle == align )
            lineOffset = -lineWidths[ (size_t) item.GetLine() ] * 0.5;
        else
        if ( AlignRight == align )
            lineOffset = -lineWidths[ (size_t) item.GetLine() ];
        const Float64 originX = ( item.GetX() + lineOffset ) * fontSize + curve.GetFloat( "xof" );
        const Float64 originY = ( shiftY - (Float64) item.GetLine() * lineDistance ) * fontSize + curve.GetFloat( "yof" );

        for ( size_t o=0; o<glyph.Outers().size(); ++o )
        {
            // the rings in the space of the text: outer counter-clockwise, then the holes clockwise
            GUCEF::vector< TRing > rings;
            rings.push_back( glyph.Outers()[ o ] );
            for ( size_t h=0; h<glyph.Holes()[ o ].size(); ++h )
                rings.push_back( glyph.Holes()[ o ][ h ] );
            for ( size_t r=0; r<rings.size(); ++r )
                for ( size_t p=0; p<rings[ r ].size(); ++p )
                {
                    const Float64 gy = (Float64) rings[ r ][ p ].y * fontSize;
                    rings[ r ][ p ] = TPoint( (Float32) ( originX + (Float64) rings[ r ][ p ].x * fontSize + shear * gy ), (Float32) ( originY + gy ) );
                }

            // the caps
            GUCEF::vector< TPoint > points;
            GUCEF::vector< UInt32 > holeCounts;
            for ( size_t r=0; r<rings.size(); ++r )
            {
                points.insert( points.end(), rings[ r ].begin(), rings[ r ].end() );
                if ( r > 0 )
                    holeCounts.push_back( (UInt32) rings[ r ].size() );
            }
            GEOMETRY::CTPolygonTriangulator< Float32 >::TIndexVector triangles;
            triangulator.Triangulate( &points[ 0 ], (UInt32) rings[ 0 ].size(), holeCounts.empty() ? GUCEF_NULL : &holeCounts[ 0 ], (UInt32) holeCounts.size(), triangles );
            for ( UInt32 side=0; side<2; ++side )
            {
                if ( ( 0 == side && !hasFront ) || ( 1 == side && ( !hasBack || profile.empty() ) ) )
                    continue;
                const UInt32 base = sub.GetVertexCount();
                for ( size_t p=0; p<points.size(); ++p )
                    Index( sub, points[ p ].x, points[ p ].y, 0 == side ? top : bottom );
                for ( size_t t=0; t+2<triangles.size(); t+=3 )
                {
                    sub.m_indices.push_back( base + triangles[ t ] );
                    sub.m_indices.push_back( base + triangles[ t + ( 0 == side ? 1 : 2 ) ] );
                    sub.m_indices.push_back( base + triangles[ t + ( 0 == side ? 2 : 1 ) ] );
                }
            }

            // the sides, swept along every ring with the miter normals
            if ( profile.size() < 2 )
                continue;
            for ( size_t r=0; r<rings.size(); ++r )
            {
                const TRing& ring = rings[ r ];
                const size_t n = ring.size();
                GUCEF::vector< TPoint > normals( n );
                for ( size_t i=0; i<n; ++i )
                {
                    const TPoint& before = ring[ ( i + n - 1 ) % n ], &at = ring[ i ], &after = ring[ ( i + 1 ) % n ];
                    Float32 e1x = at.x - before.x, e1y = at.y - before.y, e2x = after.x - at.x, e2y = after.y - at.y;
                    const Float32 l1 = sqrtf( e1x * e1x + e1y * e1y ), l2 = sqrtf( e2x * e2x + e2y * e2y );
                    if ( l1 > 0.0f ) { e1x /= l1; e1y /= l1; }
                    if ( l2 > 0.0f ) { e2x /= l2; e2y /= l2; }
                    Float32 nx = e1y + e2y, ny = -( e1x + e2x );
                    const Float32 nl = sqrtf( nx * nx + ny * ny );
                    if ( nl > 1e-12f ) { nx /= nl; ny /= nl; }
                    const Float32 along = nx * e2y - ny * e2x;
                    const Float32 factor = along > 1.0f / MaxMiter ? 1.0f / along : MaxMiter;
                    normals[ i ] = TPoint( nx * factor, ny * factor );
                }
                const UInt32 base = sub.GetVertexCount();
                const UInt32 count = (UInt32) profile.size();
                for ( size_t j=0; j<profile.size(); ++j )
                    for ( size_t i=0; i<n; ++i )
                        Index( sub, ring[ i ].x + normals[ i ].x * profile[ j ].x, ring[ i ].y + normals[ i ].y * profile[ j ].x, profile[ j ].y );
                for ( UInt32 j=0; j+1<count; ++j )
                    for ( UInt32 i=0; i<(UInt32) n; ++i )
                    {
                        const UInt32 a = base + j * (UInt32) n + i, b = base + j * (UInt32) n + ( i + 1 ) % (UInt32) n;
                        const UInt32 d = base + ( j + 1 ) * (UInt32) n + i, e = base + ( j + 1 ) * (UInt32) n + ( i + 1 ) % (UInt32) n;
                        sub.m_indices.push_back( a ); sub.m_indices.push_back( b ); sub.m_indices.push_back( d );
                        sub.m_indices.push_back( b ); sub.m_indices.push_back( e ); sub.m_indices.push_back( d );
                    }
            }
        }
    }
    for ( size_t s=0; s<mesh.subMeshes.size(); ++s )
        CBlendMeshEditor::ComputeSurfaceNormals( mesh.subMeshes[ s ], mesh.subMeshes[ s ].m_normals );
    return !mesh.subMeshes.empty();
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
