/*
 *  AssetWorkbenchLib: the models of a generated showcase in one stage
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#define ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#endif /* ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELVIEW_H
#include "AssetWorkbenchLib_CModelView.h"
#define ASSETWORKBENCHLIB_CMODELVIEW_H
#endif /* ASSETWORKBENCHLIB_CMODELVIEW_H ? */

#ifndef GUCEF_GEOMETRY_CTRAY3D_H
#include "gucefGEOMETRY_CTRay3D.h"
#define GUCEF_GEOMETRY_CTRAY3D_H
#endif /* GUCEF_GEOMETRY_CTRAY3D_H ? */

#include "AssetWorkbenchLib_CShowcaseView.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const LabelLineObjectName = "showcase_labels";

/** The quarter turn about X (-90 degrees) that stands a model of a Z up format on its feet */
MATH::CTTransform3D< Float32 >
GetPrintFormatTurn( void )
{
    MATH::CTTransform3D< Float32 > turn;
    turn.rotation.w = 0.70710678f;
    turn.rotation.x = -0.70710678f;
    turn.rotation.y = 0.0f;
    turn.rotation.z = 0.0f;
    return turn;
}

/** Capitals, digits and a few marks as five dots wide and seven high: one string of five characters per row, 'X' is a dot */
struct SGlyph
{
    char character;
    const char* rows[ 7 ];
};

const SGlyph Glyphs[] = {
    { 'A', { ".XXX.", "X...X", "X...X", "XXXXX", "X...X", "X...X", "X...X" } },
    { 'B', { "XXXX.", "X...X", "X...X", "XXXX.", "X...X", "X...X", "XXXX." } },
    { 'C', { ".XXX.", "X...X", "X....", "X....", "X....", "X...X", ".XXX." } },
    { 'D', { "XXXX.", "X...X", "X...X", "X...X", "X...X", "X...X", "XXXX." } },
    { 'E', { "XXXXX", "X....", "X....", "XXXX.", "X....", "X....", "XXXXX" } },
    { 'F', { "XXXXX", "X....", "X....", "XXXX.", "X....", "X....", "X...." } },
    { 'G', { ".XXX.", "X...X", "X....", "X.XXX", "X...X", "X...X", ".XXXX" } },
    { 'H', { "X...X", "X...X", "X...X", "XXXXX", "X...X", "X...X", "X...X" } },
    { 'I', { ".XXX.", "..X..", "..X..", "..X..", "..X..", "..X..", ".XXX." } },
    { 'J', { "..XXX", "...X.", "...X.", "...X.", "...X.", "X..X.", ".XX.." } },
    { 'K', { "X...X", "X..X.", "X.X..", "XX...", "X.X..", "X..X.", "X...X" } },
    { 'L', { "X....", "X....", "X....", "X....", "X....", "X....", "XXXXX" } },
    { 'M', { "X...X", "XX.XX", "X.X.X", "X.X.X", "X...X", "X...X", "X...X" } },
    { 'N', { "X...X", "XX..X", "X.X.X", "X..XX", "X...X", "X...X", "X...X" } },
    { 'O', { ".XXX.", "X...X", "X...X", "X...X", "X...X", "X...X", ".XXX." } },
    { 'P', { "XXXX.", "X...X", "X...X", "XXXX.", "X....", "X....", "X...." } },
    { 'Q', { ".XXX.", "X...X", "X...X", "X...X", "X.X.X", "X..X.", ".XX.X" } },
    { 'R', { "XXXX.", "X...X", "X...X", "XXXX.", "X.X..", "X..X.", "X...X" } },
    { 'S', { ".XXXX", "X....", "X....", ".XXX.", "....X", "....X", "XXXX." } },
    { 'T', { "XXXXX", "..X..", "..X..", "..X..", "..X..", "..X..", "..X.." } },
    { 'U', { "X...X", "X...X", "X...X", "X...X", "X...X", "X...X", ".XXX." } },
    { 'V', { "X...X", "X...X", "X...X", "X...X", "X...X", ".X.X.", "..X.." } },
    { 'W', { "X...X", "X...X", "X...X", "X.X.X", "X.X.X", "XX.XX", "X...X" } },
    { 'X', { "X...X", "X...X", ".X.X.", "..X..", ".X.X.", "X...X", "X...X" } },
    { 'Y', { "X...X", "X...X", ".X.X.", "..X..", "..X..", "..X..", "..X.." } },
    { 'Z', { "XXXXX", "....X", "...X.", "..X..", ".X...", "X....", "XXXXX" } },
    { '0', { ".XXX.", "X...X", "X..XX", "X.X.X", "XX..X", "X...X", ".XXX." } },
    { '1', { "..X..", ".XX..", "..X..", "..X..", "..X..", "..X..", ".XXX." } },
    { '2', { ".XXX.", "X...X", "....X", "...X.", "..X..", ".X...", "XXXXX" } },
    { '3', { "XXXX.", "....X", "....X", ".XXX.", "....X", "....X", "XXXX." } },
    { '4', { "...X.", "..XX.", ".X.X.", "X..X.", "XXXXX", "...X.", "...X." } },
    { '5', { "XXXXX", "X....", "XXXX.", "....X", "....X", "X...X", ".XXX." } },
    { '6', { "..XX.", ".X...", "X....", "XXXX.", "X...X", "X...X", ".XXX." } },
    { '7', { "XXXXX", "....X", "...X.", "..X..", ".X...", ".X...", ".X..." } },
    { '8', { ".XXX.", "X...X", "X...X", ".XXX.", "X...X", "X...X", ".XXX." } },
    { '9', { ".XXX.", "X...X", "X...X", ".XXXX", "....X", "...X.", ".XX.." } },
    { '_', { ".....", ".....", ".....", ".....", ".....", ".....", "XXXXX" } },
    { '-', { ".....", ".....", ".....", "XXXXX", ".....", ".....", "....." } },
    { '.', { ".....", ".....", ".....", ".....", ".....", ".XX..", ".XX.." } }
};

const SGlyph*
FindGlyph( char character )
{
    char upper = character;
    if ( upper >= 'a' && upper <= 'z' )
        upper = (char) ( upper - 'a' + 'A' );
    for ( size_t i=0; i<sizeof( Glyphs ) / sizeof( Glyphs[ 0 ] ); ++i )
        if ( Glyphs[ i ].character == upper )
            return &Glyphs[ i ];
    return GUCEF_NULL;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CShowcaseView::CEntry::CEntry( void )
    : m_path(), m_label(), m_model( GUCEF_NULL ), m_size(), m_centre(), m_bottom( 0.0f ), m_triangleCount( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CShowcaseView::CShowcaseView( CIWorkbenchStage& stage )
    : m_stage( stage ), m_entries(), m_layout(), m_sortedPaths(), m_sortedToEntry(), m_skipped( 0 ), m_arranged( false ), m_selected( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CShowcaseView::~CShowcaseView()
{GUCEF_TRACE;

    Unload();
}

/*-------------------------------------------------------------------------*/

Float32
CShowcaseView::GetLabelHeight( Float32 pitch, UInt32 length, UInt32& keptLength )
{GUCEF_TRACE;

    // a letter with its gap is 6 dots wide and the height of a letter is 7 dots
    const Float32 widest = 0.95f * pitch;
    keptLength = length;
    Float32 height = 0.2f * pitch;
    if ( 0 == length )
        return height;
    const Float32 minimum = 0.08f * pitch;
    if ( 6.0f * (Float32) length * height / 7.0f > widest )
    {
        height = widest * 7.0f / ( 6.0f * (Float32) length );
        if ( height < minimum )
        {
            height = minimum;
            keptLength = (UInt32) ( widest * 7.0f / ( 6.0f * height ) );
            if ( keptLength < 1 )
                keptLength = 1;
        }
    }
    return height;
}

/*-------------------------------------------------------------------------*/

Float32
CShowcaseView::GetLabelPixelHeight( Float32 letterHeight, Float32 distance, Float32 fieldOfViewDegrees, UInt32 viewHeightInPixels )
{GUCEF_TRACE;

    if ( distance <= 1e-6f || fieldOfViewDegrees <= 0.0f )
        return 0.0f;
    const Float32 half = 0.5f * fieldOfViewDegrees * 3.14159265f / 180.0f;
    return letterHeight / ( 2.0f * distance * tanf( half ) ) * (Float32) viewHeightInPixels;
}

/*-------------------------------------------------------------------------*/

bool
CShowcaseView::IsLabelReadable( Float32 pixelHeight )
{GUCEF_TRACE;

    // the letters are seven dots high: below this each dot is smaller than a pixel and the text is a smear
    return pixelHeight >= 10.0f;
}

/*-------------------------------------------------------------------------*/

void
CShowcaseView::AddUprightTextLines( TStageLineVertexVector& lines, const CORE::CString& text, Float32 x, Float32 y, Float32 z, Float32 height, Float32 red, Float32 green, Float32 blue )
{GUCEF_TRACE;

    // the letters of the ground text, turned up: the rows run down from the top of the letters
    TStageLineVertexVector ground;
    AddTextLines( ground, text, x, 0.0f, height, red, green, blue );
    for ( size_t i=0; i<ground.size(); ++i )
    {
        SStageLineVertex v = ground[ i ];
        // ground z is the row (0 at the top of the letter), the height of the letter is the other way up
        v.y = y + height - ( v.z );
        v.z = z;
        lines.push_back( v );
    }
}

/*-------------------------------------------------------------------------*/

void
CShowcaseView::AddTextLines( TStageLineVertexVector& lines, const CORE::CString& text, Float32 x, Float32 z, Float32 height, Float32 red, Float32 green, Float32 blue )
{GUCEF_TRACE;

    const Float32 dot = height / 7.0f;
    Float32 penX = x;
    for ( UInt32 c=0; c<text.Length(); ++c )
    {
        const SGlyph* glyph = FindGlyph( text[ c ] );
        if ( GUCEF_NULL != glyph )
        {
            for ( UInt32 row=0; row<7; ++row )
            {
                const char* dots = glyph->rows[ row ];
                UInt32 column = 0;
                while ( column < 5 )
                {
                    if ( 'X' != dots[ column ] )
                    {
                        ++column;
                        continue;
                    }
                    UInt32 end = column;
                    while ( end + 1 < 5 && 'X' == dots[ end + 1 ] )
                        ++end;
                    // two lines per row make the stroke as thick as a dot
                    for ( UInt32 pass=0; pass<2; ++pass )
                    {
                        const Float32 lineZ = z + ( (Float32) row + 0.25f + 0.5f * (Float32) pass ) * dot;
                        SStageLineVertex a = { penX + (Float32) column * dot, 0.002f, lineZ, red, green, blue };
                        SStageLineVertex b = { penX + (Float32) ( end + 1 ) * dot, 0.002f, lineZ, red, green, blue };
                        lines.push_back( a );
                        lines.push_back( b );
                    }
                    column = end + 1;
                }
            }
        }
        penX += 6.0f * dot;
    }
}

/*-------------------------------------------------------------------------*/

bool
CShowcaseView::AddModel( const CORE::CString& groupName, const CORE::CString& meshName, const CORE::CString& path, CIStagePreparedModel* prepared, const ASSETCONVERTER::CAssetScene* scene )
{GUCEF_TRACE;

    if ( !m_stage.IsInitialized() )
        return false;
    CEntry entry;
    entry.m_model = m_stage.CreateModel();
    CORE::CString problem;
    bool loaded = false;
    if ( GUCEF_NULL != scene )
    {
        // the names of what is built are unique in the process
        static UInt32 serial = 0;
        CORE::CDataNode options;
        options.SetName( "options" );
        options.SetAttribute( "name", "showcase" + CORE::UInt32ToString( ++serial ) );
        loaded = entry.m_model->LoadBuilt( *scene, options, problem );
    }
    else
        loaded = entry.m_model->Load( groupName, meshName, prepared, problem );
    if ( !loaded )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CShowcaseView: The model " << path << " cannot be loaded: " << problem );
        DestroyEntry( entry );
        ++m_skipped;
        return false;
    }
    SMeshStatistics statistics;
    entry.m_model->GetStatistics( statistics );
    entry.m_triangleCount = statistics.triangleCount;
    entry.m_path = path;
    const Int32 slash = path.HasChar( '/', false );
    CORE::CString name = slash >= 0 ? path.SubstrFromRange( (UInt32) slash + 1, path.Length() ) : path;
    const Int32 dot = name.HasChar( '.', false );
    entry.m_label = dot > 0 ? name.SubstrFromRange( 0, (UInt32) dot ) : name;

    // the bounds as the model stands: the formats made for printing are Z up, which the placement turns a quarter turn about X (y' = z, z' = -y)
    GEOMETRY::CTAxisAlignedBox3D< Float32 > bounds;
    const bool turn = CModelView::IsPrintFormat( CAssetTypeResolver::GetExtension( meshName ) );
    if ( entry.m_model->GetGeometryBounds( bounds, GUCEF_NULL, GUCEF_NULL ) && !bounds.IsEmpty() )
    {
        if ( turn )
        {
            entry.m_size = MATH::CTVector3D< Float32 >( bounds.max.x - bounds.min.x, bounds.max.z - bounds.min.z, bounds.max.y - bounds.min.y );
            entry.m_centre = MATH::CTVector3D< Float32 >( 0.5f * ( bounds.min.x + bounds.max.x ), 0.5f * ( bounds.min.z + bounds.max.z ), -0.5f * ( bounds.min.y + bounds.max.y ) );
            entry.m_bottom = bounds.min.z;
        }
        else
        {
            entry.m_size = MATH::CTVector3D< Float32 >( bounds.max.x - bounds.min.x, bounds.max.y - bounds.min.y, bounds.max.z - bounds.min.z );
            entry.m_centre = MATH::CTVector3D< Float32 >( 0.5f * ( bounds.min.x + bounds.max.x ), 0.5f * ( bounds.min.y + bounds.max.y ), 0.5f * ( bounds.min.z + bounds.max.z ) );
            entry.m_bottom = bounds.min.y;
        }
    }
    else
    {
        entry.m_size = MATH::CTVector3D< Float32 >( 1.0f, 1.0f, 1.0f );
        entry.m_centre = MATH::CTVector3D< Float32 >( 0.0f, 0.5f, 0.0f );
        entry.m_bottom = 0.0f;
    }
    if ( turn )
        entry.m_model->SetOwnTransform( GetPrintFormatTurn(), 1.0f );
    m_entries.push_back( entry );
    m_arranged = false;
    m_stage.MarkDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CShowcaseView::Arrange( const CPackShowcaseLayout::SOptions& options )
{GUCEF_TRACE;

    if ( m_entries.empty() )
        return false;
    CPackShowcaseLayout::TItemVector items;
    for ( size_t i=0; i<m_entries.size(); ++i )
    {
        CPackShowcaseLayout::SItem item;
        item.path = m_entries[ i ].m_path;
        item.group = CPackShowcaseLayout::GetGroupOfPath( m_entries[ i ].m_path );
        item.sizeX = m_entries[ i ].m_size.x;
        item.sizeY = m_entries[ i ].m_size.y;
        item.sizeZ = m_entries[ i ].m_size.z;
        items.push_back( item );
    }
    if ( !m_layout.Compute( items, options ) )
        return false;
    m_sortedPaths.clear();
    m_sortedToEntry.clear();
    TStageLineVertexVector labels;
    Float32 letterHeight = 0.2f * m_layout.GetPitch();
    const CPackShowcaseLayout::TCellVector& cells = m_layout.GetCells();
    const Float32 pitch = m_layout.GetPitch();
    for ( size_t c=0; c<cells.size(); ++c )
    {
        const CPackShowcaseLayout::SCell& cell = cells[ c ];
        m_sortedPaths.push_back( items[ cell.item ].path );
        UInt32 entryIndex = 0;
        for ( size_t e=0; e<m_entries.size(); ++e )
            if ( m_entries[ e ].m_path == items[ cell.item ].path )
                entryIndex = (UInt32) e;
        m_sortedToEntry.push_back( entryIndex );
        CEntry& entry = m_entries[ entryIndex ];
        // the models of the formats made for printing stand a quarter turn about X, as their bounds in AddModel() were taken
        MATH::CTTransform3D< Float32 > placement;
        if ( CModelView::IsPrintFormat( CAssetTypeResolver::GetExtension( entry.m_path ) ) )
            placement = GetPrintFormatTurn();
        placement.position.x = cell.x - entry.m_centre.x * cell.scale;
        placement.position.y = -entry.m_bottom * cell.scale;
        placement.position.z = cell.z - entry.m_centre.z * cell.scale;
        entry.m_model->SetOwnTransform( placement, cell.scale );

        // the name standing in front of the model, as big as its cell allows (see GetLabelHeight()); a long name is cut where its letters would be too small
        CORE::CString text = entry.m_label;
        UInt32 kept = text.Length();
        const Float32 height = GetLabelHeight( pitch, text.Length(), kept );
        if ( kept < text.Length() )
            text = text.SubstrFromRange( 0, kept );
        letterHeight = height;
        const Float32 width = 6.0f * (Float32) text.Length() * height / 7.0f;
        const Float32 footprint = ( entry.m_size.x > entry.m_size.z ? entry.m_size.x : entry.m_size.z ) * cell.scale;
        AddUprightTextLines( labels, text, cell.x - 0.5f * width, 0.0f, cell.z + 0.5f * footprint + 0.1f * height, height, 0.85f, 0.88f, 0.95f );
    }
    CIStageLineSet* lineSet = m_stage.GetLineSet( LabelLineObjectName );
    if ( GUCEF_NULL != lineSet )
    {
        lineSet->SetLines( labels );
        // the names are drawn only while their letters can be read: the camera of the stage tells before every drawing
        lineSet->SetLetterFade( letterHeight );
    }
    m_arranged = true;
    m_stage.SetGridUnit( pitch * 0.25f );
    m_stage.MarkDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CShowcaseView::DestroyEntry( CEntry& entry )
{GUCEF_TRACE;

    if ( GUCEF_NULL == entry.m_model )
        return;
    entry.m_model->Unload();
    m_stage.DestroyObject( entry.m_model );
    entry.m_model = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CShowcaseView::Unload( void )
{GUCEF_TRACE;

    if ( m_stage.IsInitialized() )
    {
        // the labels stop fading and go
        if ( m_arranged )
        {
            CIStageLineSet* lineSet = m_stage.GetLineSet( LabelLineObjectName );
            if ( GUCEF_NULL != lineSet )
                lineSet->SetLetterFade( 0.0f );
        }
        m_stage.ClearLineSets();
    }
    for ( size_t i=0; i<m_entries.size(); ++i )
        DestroyEntry( m_entries[ i ] );
    if ( !m_entries.empty() )
        m_stage.MarkDirty();
    m_entries.clear();
    m_sortedPaths.clear();
    m_sortedToEntry.clear();
    m_layout = CPackShowcaseLayout();
    m_skipped = 0;
    m_arranged = false;
    m_selected = -1;
}

/*-------------------------------------------------------------------------*/

bool CShowcaseView::IsLoaded( void ) const { return !m_entries.empty(); }
UInt32 CShowcaseView::GetModelCount( void ) const { return (UInt32) m_entries.size(); }
UInt32 CShowcaseView::GetSkippedCount( void ) const { return m_skipped; }
const CPackShowcaseLayout& CShowcaseView::GetLayout( void ) const { return m_layout; }

/*-------------------------------------------------------------------------*/

const CORE::CString&
CShowcaseView::GetModelPath( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_entries.size() ? m_entries[ index ].m_path : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CIStageModel*
CShowcaseView::GetModel( UInt32 index ) const
{GUCEF_TRACE;

    return index < m_entries.size() ? m_entries[ index ].m_model : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CShowcaseView::GetModelCell( UInt32 index, CPackShowcaseLayout::SCell& cell ) const
{GUCEF_TRACE;

    if ( !m_arranged )
        return false;
    for ( size_t i=0; i<m_sortedToEntry.size(); ++i )
    {
        if ( m_sortedToEntry[ i ] == index )
        {
            cell = m_layout.GetCells()[ i ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

Int32
CShowcaseView::FindModelAtGroundPoint( Float32 x, Float32 z ) const
{GUCEF_TRACE;

    if ( !m_arranged )
        return -1;
    const Float32 half = 0.5f * m_layout.GetPitch();
    const CPackShowcaseLayout::TCellVector& cells = m_layout.GetCells();
    for ( size_t i=0; i<cells.size(); ++i )
        if ( fabsf( x - cells[ i ].x ) <= half && fabsf( z - cells[ i ].z ) <= half )
            return (Int32) m_sortedToEntry[ i ];
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CShowcaseView::FindModelAtRay( const GEOMETRY::CTRay3D< Float32 >& ray ) const
{GUCEF_TRACE;

    if ( !m_arranged )
        return -1;
    // the ground of the arrangement is y = 0 of the content node of the stage, which stands where the stage starts
    const Float32 directionX = ray.direction.GetX(), directionY = ray.direction.GetY(), directionZ = ray.direction.GetZ();
    if ( fabsf( directionY ) < 1e-6f )
        return -1;
    const Float32 along = -ray.origin.y / directionY;
    if ( along < 0.0f )
        return -1;
    return FindModelAtGroundPoint( ray.origin.x + along * directionX, ray.origin.z + along * directionZ );
}

/*-------------------------------------------------------------------------*/

bool
CShowcaseView::SetSelectedModel( Int32 index )
{GUCEF_TRACE;

    if ( index < -1 || index >= (Int32) m_entries.size() )
        return false;
    m_selected = index;
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CShowcaseView::GetSelectedModel( void ) const
{GUCEF_TRACE;

    return m_selected;
}

/*-------------------------------------------------------------------------*/

void
CShowcaseView::GetBoundingSphere( COrbitController::SVector3& center, Float32& radius ) const
{GUCEF_TRACE;

    center = COrbitController::SVector3();
    radius = 1.0f;
    if ( !m_arranged )
        return;
    Float32 x = 0.0f, y = 0.0f, z = 0.0f;
    m_layout.GetBoundingSphere( x, y, z, radius );
    center = COrbitController::SVector3( x, y, z );
}

/*-------------------------------------------------------------------------*/

void
CShowcaseView::WriteInspectorData( CORE::CDataNode& root ) const
{GUCEF_TRACE;

    CORE::CDataNode* node = root.AddChild( "Showcase" );
    node->SetAttribute( "Models", (UInt32) m_entries.size() );
    node->SetAttribute( "Skipped", m_skipped );
    node->SetAttribute( "Folders", m_layout.GetGroupCount() );
    node->SetAttribute( "Rows", m_layout.GetRowCount() );
    UInt32 triangles = 0;
    for ( size_t i=0; i<m_entries.size(); ++i )
        triangles += m_entries[ i ].m_triangleCount;
    node->SetAttribute( "Triangles", triangles );
    if ( m_selected >= 0 && (size_t) m_selected < m_entries.size() )
    {
        const CEntry& entry = m_entries[ m_selected ];
        CORE::CDataNode* selected = node->AddChild( "Selected" );
        selected->SetAttribute( "Name", entry.m_label );
        selected->SetAttribute( "Path", entry.m_path );
        selected->SetAttribute( "Folder", CPackShowcaseLayout::GetGroupOfPath( entry.m_path ) );
        selected->SetAttribute( "Triangles", entry.m_triangleCount );
    }

    // the names in the order of the arrangement: the letters in the view are small when many models are in it
    CORE::CDataNode* names = node->AddChild( "Names" );
    for ( size_t i=0; i<m_sortedToEntry.size() && i<m_entries.size(); ++i )
        names->SetAttribute( CORE::UInt32ToString( (UInt32) i + 1 ), m_entries[ m_sortedToEntry[ i ] ].m_label );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
