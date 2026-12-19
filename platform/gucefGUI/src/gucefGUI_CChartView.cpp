/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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
#include <algorithm>

#include "gucefGUI_CGUIContext.h"
#include "gucefGUI_CChartPalette.h"

#include "gucefGUI_CChartView.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

inline bool IsNaN( Float64 value ) { return value != value; }

inline bool IsFinite( Float64 value ) { return value == value && ( value - value ) == 0.0; }

/** Space around everything */
const Int32 Padding = 8;

/** Space between the value labels and the plot, and between the plot and the x labels */
const Int32 LabelGap = 6;

/** Assumed text metrics when there is no context or font to measure with */
const Int32 FallbackCharWidth = 7;
const Int32 FallbackLineHeight = 14;

/** Legend: the swatch, the gap after it and the gap after an entry */
const Int32 SwatchSize = 10;
const Int32 SwatchGap = 4;
const Int32 LegendEntryGap = 16;

/** Alpha of the fill of an area series */
const UInt8 AreaAlpha = 72;

/** Alpha of the band of a chosen range */
const UInt8 RangeBandAlpha = 48;

/** Part of its share of the bar slot a bar fills */
const Float64 BarFill = 0.8;

/** Alpha of the line across the plot at a last value tag */
const UInt8 LastValueLineAlpha = 96;

/** Between the values and reserved bands */
const Int32 BandGap = 6;

/** The dashes of a dashed line: drawn, then left out, in pixels */
const Int32 DashLength = 4;
const Int32 DashGap = 3;

/** The zoom of one notch of the wheel and of one press of + */
const Float64 ZoomStep = 0.8;

/** Half the alpha: a dimmed point */
inline CColour
Dimmed( const CColour& colour )
{GUCEF_TRACE;

    return CColour( colour.r, colour.g, colour.b, (UInt8) ( colour.a / 2 ) );
}

/** A text colour that stands out on a box of the colour: dark on light colours, white on dark ones */
inline CColour
TextColourOn( const CColour& colour )
{GUCEF_TRACE;

    const UInt32 luminance = ( 299u * colour.r + 587u * colour.g + 114u * colour.b ) / 1000u;
    return luminance > 140u ? CColour( 16, 16, 16, 255 ) : CColour( 255, 255, 255, 255 );
}

const Int64 MsPerDay = 86400000;

/** Rounds to the nearest integer, halves away from zero */
inline Int32
RoundToInt( Float64 value )
{
    if ( value > 1e9 )
        return 1000000000;
    if ( value < -1e9 )
        return -1000000000;
    return (Int32) floor( value + 0.5 );
}

/**
 *  Cuts a line to a rectangle (Liang-Barsky); false when nothing of it is inside. Only lines that leave the rectangle
 *  are changed, so the lines inside keep their exact end points.
 */
bool
ClipLine( Float64& x0, Float64& y0, Float64& x1, Float64& y1, Float64 left, Float64 top, Float64 right, Float64 bottom )
{
    Float64 t0 = 0.0, t1 = 1.0;
    const Float64 dx = x1 - x0, dy = y1 - y0;
    const Float64 p[ 4 ] = { -dx, dx, -dy, dy };
    const Float64 q[ 4 ] = { x0 - left, right - x0, y0 - top, bottom - y0 };
    for ( UInt32 i=0; i<4; ++i )
    {
        if ( 0.0 == p[ i ] )
        {
            if ( q[ i ] < 0.0 )
                return false;
            continue;
        }
        Float64 r = q[ i ] / p[ i ];
        if ( p[ i ] < 0.0 )
        {
            if ( r > t1 )
                return false;
            if ( r > t0 )
                t0 = r;
        }
        else
        {
            if ( r < t0 )
                return false;
            if ( r < t1 )
                t1 = r;
        }
    }
    const Float64 nx0 = x0 + t0 * dx, ny0 = y0 + t0 * dy;
    const Float64 nx1 = x0 + t1 * dx, ny1 = y0 + t1 * dy;
    x0 = nx0; y0 = ny0; x1 = nx1; y1 = ny1;
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CChartView::CrosshairChangedEvent = "GUCEF::GUI::CChartView::CrosshairChangedEvent";
const CORE::CEvent CChartView::MarkerActivatedEvent = "GUCEF::GUI::CChartView::MarkerActivatedEvent";
const CORE::CEvent CChartView::MarkerSelectionChangedEvent = "GUCEF::GUI::CChartView::MarkerSelectionChangedEvent";
const CORE::CEvent CChartView::RangeSelectedEvent = "GUCEF::GUI::CChartView::RangeSelectedEvent";
const CORE::CEvent CChartView::XViewChangedEvent = "GUCEF::GUI::CChartView::XViewChangedEvent";

const Int32 CChartView::MarkerSize = 11;
const Int32 CChartView::MarkerHitSlop = 4;
const Int32 CChartView::RangeDragThreshold = 4;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CChartView::RegisterEvents( void )
{GUCEF_TRACE;

    CrosshairChangedEvent.Initialize();
    MarkerActivatedEvent.Initialize();
    MarkerSelectionChangedEvent.Initialize();
    RangeSelectedEvent.Initialize();
    XViewChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CChartView::CChartView( void )
    : CDrawSurface( "ChartView" )
    , m_series()
    , m_xAxis()
    , m_valueAxis()
    , m_dirty( true )
    , m_overlayDirty( false )
    , m_plotRevision( 0 )
    , m_overlayRevision( 0 )
    , m_hasXView( false )
    , m_xViewFrom( 0 )
    , m_xViewTo( 0 )
    , m_minXViewSpan( 0 )
    , m_merging( false )
    , m_mergeOrigin( 0.0 )
    , m_mergeSpan( 0.0 )
    , m_bandMax( 0.0 )
    , m_reserveBands( false )
    , m_valueHeight( 0 )
    , m_groupStarts()
    , m_tooltipTexts()
    , m_tagText()
    , m_panPressed( false )
    , m_panDragging( false )
    , m_panAnchorPixel( 0 )
    , m_panAnchorFrom( 0 )
    , m_panAnchorTo( 0 )
    , m_panUnitsPerPixel( 0.0 )
    , m_builtWidth( -1 )
    , m_builtHeight( -1 )
    , m_builtSeriesRevision( 0 )
    , m_plotRect()
    , m_barSlot( 0.0 )
    , m_hasCrosshair( false )
    , m_crosshairX( 0 )
    , m_crosshairPoints()
    , m_look()
    , m_palette()
    , m_paletteText()
    , m_keep()
    , m_stack()
    , m_columnTop()
    , m_columnBottom()
    , m_lineHeight( FallbackLineHeight )
    , m_markers()
    , m_markerRects()
    , m_markerOrder()
    , m_markerStyles()
    , m_hiddenMarkerLayers()
    , m_selectedMarker( -1 )
    , m_hoveredMarker( -1 )
    , m_focused( false )
    , m_showingEmpty( false )
    , m_rangePressed( false )
    , m_rangeDragging( false )
    , m_rangeSwallowClick( false )
    , m_rangeAnchorPixel( 0 )
    , m_rangeCurrentPixel( 0 )
    , m_hasSelectedRange( false )
    , m_selectedRangeFrom( 0 )
    , m_selectedRangeTo( 0 )
{GUCEF_TRACE;

    RegisterEvents();
    m_xAxis.SetKind( CChartAxis::AXISKIND_TIME );
    m_xAxis.SetIncludeZero( false );
    m_xAxis.SetExtendToTicks( false );
    m_look.decimals = -1;
    m_look.logScale = false;
    m_look.includeZero = true;
    m_look.legendVisible = true;
    m_look.crosshairVisible = true;
    m_look.crosshairTags = false;
    m_look.crosshairTooltip = true;
}

/*-------------------------------------------------------------------------*/

CChartView::~CChartView()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWidget*
CChartView::Create( void )
{GUCEF_TRACE;

    return GUCEF_NEW CChartView();
}

/*-------------------------------------------------------------------------*/

const CString&
CChartView::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CChartView";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

UInt32
CChartView::AddSeries( const CString& name, CChartSeries::TSeriesType type )
{GUCEF_TRACE;

    m_series.push_back( CChartSeries( name, type ) );
    Invalidate();
    return (UInt32) m_series.size() - 1;
}

/*-------------------------------------------------------------------------*/

UInt32
CChartView::GetSeriesCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_series.size();
}

/*-------------------------------------------------------------------------*/

CChartSeries*
CChartView::GetSeries( UInt32 index )
{GUCEF_TRACE;

    return index < (UInt32) m_series.size() ? &m_series[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CChartSeries*
CChartView::GetSeries( UInt32 index ) const
{GUCEF_TRACE;

    return index < (UInt32) m_series.size() ? &m_series[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Int32
CChartView::FindSeries( const CString& name ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
        if ( m_series[ i ].GetName() == name )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::RemoveSeries( UInt32 index )
{GUCEF_TRACE;

    if ( index >= (UInt32) m_series.size() )
        return false;
    m_series.erase( m_series.begin() + index );
    UpdateCrosshairPoints();
    Invalidate();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CChartView::RemoveAllSeries( void )
{GUCEF_TRACE;

    m_series.clear();
    if ( m_hasCrosshair )
        ClearCrosshair();
    Invalidate();
}

/*-------------------------------------------------------------------------*/

bool
CChartView::SetSeriesData( UInt32 index, const Int64* x, const Float64* values, UInt32 count )
{GUCEF_TRACE;

    if ( index >= (UInt32) m_series.size() || !m_series[ index ].SetData( x, values, count ) )
        return false;
    UpdateCrosshairPoints();
    Invalidate();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::SetSeriesData( UInt32 index, const UInt64* x, const Float64* values, UInt32 count )
{GUCEF_TRACE;

    if ( index >= (UInt32) m_series.size() || !m_series[ index ].SetData( x, values, count ) )
        return false;
    UpdateCrosshairPoints();
    Invalidate();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::SetSeriesOhlcData( UInt32 index, const Int64* x, const Float64* open, const Float64* high, const Float64* low, const Float64* close, UInt32 count )
{GUCEF_TRACE;

    if ( index >= (UInt32) m_series.size() || !m_series[ index ].SetOhlcData( x, open, high, low, close, count ) )
        return false;
    UpdateCrosshairPoints();
    Invalidate();
    return true;
}

/*-------------------------------------------------------------------------*/

CColour
CChartView::GetSeriesColour( UInt32 index ) const
{GUCEF_TRACE;

    if ( index < (UInt32) m_series.size() && m_series[ index ].HasColour() )
        return m_series[ index ].GetColour();

    // the palette of the property; parsed again only when its text changed
    const CString& text = GetPropertyRef( EWidgetProperty_SeriesColours );
    if ( text != m_paletteText || m_palette.empty() )
    {
        CChartView* self = const_cast< CChartView* >( this );
        self->m_palette.clear();
        CChartPalette::FromStringList( GetStringListProperty( EWidgetProperty_SeriesColours ), self->m_palette );
        self->m_paletteText = text;
    }
    const TColourVector& palette = m_palette.empty() ? CChartPalette::GetDarkPalette() : m_palette;
    return palette[ index % (UInt32) palette.size() ];
}

/*-------------------------------------------------------------------------*/

CColour
CChartView::GetRiseColour( UInt32 index ) const
{GUCEF_TRACE;

    if ( index < (UInt32) m_series.size() && m_series[ index ].HasRiseColour() )
        return m_series[ index ].GetRiseColour();
    return GetColourProperty( EWidgetProperty_RiseColour );
}

/*-------------------------------------------------------------------------*/

CColour
CChartView::GetFallColour( UInt32 index ) const
{GUCEF_TRACE;

    if ( index < (UInt32) m_series.size() && m_series[ index ].HasFallColour() )
        return m_series[ index ].GetFallColour();
    return GetColourProperty( EWidgetProperty_FallColour );
}

/*-------------------------------------------------------------------------*/

CChartAxis&
CChartView::GetXAxis( void )
{GUCEF_TRACE;

    return m_xAxis;
}

/*-------------------------------------------------------------------------*/

const CChartAxis&
CChartView::GetXAxis( void ) const
{GUCEF_TRACE;

    return m_xAxis;
}

/*-------------------------------------------------------------------------*/

CChartAxis&
CChartView::GetValueAxis( void )
{GUCEF_TRACE;

    return m_valueAxis;
}

/*-------------------------------------------------------------------------*/

const CChartAxis&
CChartView::GetValueAxis( void ) const
{GUCEF_TRACE;

    return m_valueAxis;
}

/*-------------------------------------------------------------------------*/

void
CChartView::Invalidate( void )
{GUCEF_TRACE;

    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::IsDirty( void ) const
{GUCEF_TRACE;

    return IsPlotDirty() || m_overlayDirty;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::IsPlotDirty( void ) const
{GUCEF_TRACE;

    return m_dirty || SeriesRevisionSum() != m_builtSeriesRevision;
}

/*-------------------------------------------------------------------------*/

void
CChartView::InvalidateOverlay( void )
{GUCEF_TRACE;

    m_overlayDirty = true;
}

/*-------------------------------------------------------------------------*/

UInt32
CChartView::GetPlotRevision( void ) const
{GUCEF_TRACE;

    return m_plotRevision;
}

/*-------------------------------------------------------------------------*/

UInt32
CChartView::GetOverlayRevision( void ) const
{GUCEF_TRACE;

    return m_overlayRevision;
}

/*-------------------------------------------------------------------------*/

UInt32
CChartView::SeriesRevisionSum( void ) const
{GUCEF_TRACE;

    // the count is in it, so taking a series away is a change too
    UInt32 sum = (UInt32) m_series.size() * 2654435761u;
    for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
        sum += m_series[ i ].GetRevision() * ( 2 * i + 1 );
    return sum;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::LookChanged( void ) const
{GUCEF_TRACE;

    // compares in place: no text is copied
    return GetColourProperty( EWidgetProperty_RiseColour ) != m_look.riseColour ||
           GetColourProperty( EWidgetProperty_FallColour ) != m_look.fallColour ||
           GetPropertyRef( EWidgetProperty_ValueAxisSide ) != m_look.valueAxisSide ||
           GetBoolProperty( EWidgetProperty_CrosshairTags ) != m_look.crosshairTags ||
           GetBoolProperty( EWidgetProperty_CrosshairTooltip ) != m_look.crosshairTooltip ||
           GetColourProperty( EWidgetProperty_TextColour ) != m_look.textColour ||
           GetColourProperty( EWidgetProperty_AxisTextColour ) != m_look.axisTextColour ||
           GetColourProperty( EWidgetProperty_AxisColour ) != m_look.axisColour ||
           GetColourProperty( EWidgetProperty_GridColour ) != m_look.gridColour ||
           GetColourProperty( EWidgetProperty_CrosshairColour ) != m_look.crosshairColour ||
           GetColourProperty( EWidgetProperty_TooltipColour ) != m_look.tooltipColour ||
           GetColourProperty( EWidgetProperty_EmphasisColour ) != m_look.markerColour ||
           GetColourProperty( EWidgetProperty_SelectionColour ) != m_look.selectionColour ||
           GetPropertyRef( EWidgetProperty_Font ) != m_look.font ||
           GetPropertyRef( EWidgetProperty_Title ) != m_look.title ||
           GetPropertyRef( EWidgetProperty_SeriesColours ) != m_look.seriesColours ||
           GetPropertyRef( EWidgetProperty_ValuePrefix ) != m_look.valuePrefix ||
           GetPropertyRef( EWidgetProperty_ValueSuffix ) != m_look.valueSuffix ||
           GetPropertyRef( EWidgetProperty_XAxisType ) != m_look.xAxisType ||
           GetPropertyRef( EWidgetProperty_LegendPosition ) != m_look.legendPosition ||
           GetPropertyRef( EWidgetProperty_EmptyText ) != m_look.emptyText ||
           GetIntProperty( EWidgetProperty_Decimals ) != m_look.decimals ||
           GetBoolProperty( EWidgetProperty_LogScale ) != m_look.logScale ||
           GetBoolProperty( EWidgetProperty_IncludeZero ) != m_look.includeZero ||
           GetBoolProperty( EWidgetProperty_LegendVisible ) != m_look.legendVisible ||
           GetBoolProperty( EWidgetProperty_CrosshairVisible ) != m_look.crosshairVisible;
}

/*-------------------------------------------------------------------------*/

void
CChartView::CaptureLook( void )
{GUCEF_TRACE;

    m_look.riseColour = GetColourProperty( EWidgetProperty_RiseColour );
    m_look.fallColour = GetColourProperty( EWidgetProperty_FallColour );
    if ( GetPropertyRef( EWidgetProperty_ValueAxisSide ) != m_look.valueAxisSide )
        m_look.valueAxisSide = GetPropertyRef( EWidgetProperty_ValueAxisSide );
    m_look.crosshairTags = GetBoolProperty( EWidgetProperty_CrosshairTags );
    m_look.crosshairTooltip = GetBoolProperty( EWidgetProperty_CrosshairTooltip );
    m_look.textColour = GetColourProperty( EWidgetProperty_TextColour );
    m_look.axisTextColour = GetColourProperty( EWidgetProperty_AxisTextColour );
    m_look.axisColour = GetColourProperty( EWidgetProperty_AxisColour );
    m_look.gridColour = GetColourProperty( EWidgetProperty_GridColour );
    m_look.crosshairColour = GetColourProperty( EWidgetProperty_CrosshairColour );
    m_look.tooltipColour = GetColourProperty( EWidgetProperty_TooltipColour );
    m_look.markerColour = GetColourProperty( EWidgetProperty_EmphasisColour );
    m_look.selectionColour = GetColourProperty( EWidgetProperty_SelectionColour );
    // assigned only when different, so a steady rebuild copies no text
    if ( GetPropertyRef( EWidgetProperty_Font ) != m_look.font )
        m_look.font = GetPropertyRef( EWidgetProperty_Font );
    if ( GetPropertyRef( EWidgetProperty_Title ) != m_look.title )
        m_look.title = GetPropertyRef( EWidgetProperty_Title );
    if ( GetPropertyRef( EWidgetProperty_SeriesColours ) != m_look.seriesColours )
        m_look.seriesColours = GetPropertyRef( EWidgetProperty_SeriesColours );
    if ( GetPropertyRef( EWidgetProperty_ValuePrefix ) != m_look.valuePrefix )
        m_look.valuePrefix = GetPropertyRef( EWidgetProperty_ValuePrefix );
    if ( GetPropertyRef( EWidgetProperty_ValueSuffix ) != m_look.valueSuffix )
        m_look.valueSuffix = GetPropertyRef( EWidgetProperty_ValueSuffix );
    if ( GetPropertyRef( EWidgetProperty_XAxisType ) != m_look.xAxisType )
        m_look.xAxisType = GetPropertyRef( EWidgetProperty_XAxisType );
    if ( GetPropertyRef( EWidgetProperty_LegendPosition ) != m_look.legendPosition )
        m_look.legendPosition = GetPropertyRef( EWidgetProperty_LegendPosition );
    if ( GetPropertyRef( EWidgetProperty_EmptyText ) != m_look.emptyText )
        m_look.emptyText = GetPropertyRef( EWidgetProperty_EmptyText );
    m_look.decimals = GetIntProperty( EWidgetProperty_Decimals );
    m_look.logScale = GetBoolProperty( EWidgetProperty_LogScale );
    m_look.includeZero = GetBoolProperty( EWidgetProperty_IncludeZero );
    m_look.legendVisible = GetBoolProperty( EWidgetProperty_LegendVisible );
    m_look.crosshairVisible = GetBoolProperty( EWidgetProperty_CrosshairVisible );
}

/*-------------------------------------------------------------------------*/

void
CChartView::ApplyProperties( void )
{GUCEF_TRACE;

    m_xAxis.SetKind( GetPropertyRef( EWidgetProperty_XAxisType ) == "Numeric" ? CChartAxis::AXISKIND_NUMERIC : CChartAxis::AXISKIND_TIME );
    m_xAxis.SetMinimumTimeUnit( GetPropertyRef( EWidgetProperty_XAxisType ) == "Date" ? CChartAxis::TIMEUNIT_DAY : CChartAxis::TIMEUNIT_SECOND );
    m_xAxis.SetScale( CChartAxis::SCALE_LINEAR );
    m_valueAxis.SetKind( CChartAxis::AXISKIND_NUMERIC );
    m_valueAxis.SetScale( GetBoolProperty( EWidgetProperty_LogScale ) ? CChartAxis::SCALE_LOG : CChartAxis::SCALE_LINEAR );
    m_valueAxis.SetIncludeZero( GetBoolProperty( EWidgetProperty_IncludeZero ) );
    m_valueAxis.SetValuePrefix( GetPropertyRef( EWidgetProperty_ValuePrefix ) );
    m_valueAxis.SetValueSuffix( GetPropertyRef( EWidgetProperty_ValueSuffix ) );
    m_valueAxis.SetDecimals( GetIntProperty( EWidgetProperty_Decimals ) );
}

/*-------------------------------------------------------------------------*/

Int32
CChartView::LineHeight( void ) const
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context )
        return FallbackLineHeight;
    const CString& font = GetPropertyRef( EWidgetProperty_Font );
    if ( context->GetBitmapFont( font ).IsNULL() )
        return FallbackLineHeight;
    Int32 height = context->GetLineHeight( font );
    return height > 0 ? height : FallbackLineHeight;
}

/*-------------------------------------------------------------------------*/

Int32
CChartView::TextWidth( const CString& text ) const
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    Int32 width = 0, height = 0;
    if ( GUCEF_NULL != context && context->MeasureText( GetPropertyRef( EWidgetProperty_Font ), text, 0, width, height ) )
        return width;
    return (Int32) text.Length() * FallbackCharWidth;
}

/*-------------------------------------------------------------------------*/

UInt32
CChartView::VisibleSeriesCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
        if ( m_series[ i ].IsVisible() )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CChartView::GetBarGroup( UInt32 seriesIndex, UInt32& groupCount, bool band ) const
{GUCEF_TRACE;

    // groups in the order of their first visible bar series; a series without a stack group is a group of its own.
    // Bars in bands and bars outside them are grouped apart
    UInt32 group = 0;
    groupCount = 0;
    for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
    {
        const CChartSeries& series = m_series[ i ];
        if ( !series.IsVisible() || CChartSeries::SERIESTYPE_BAR != series.GetType() || series.IsBand() != band )
            continue;
        bool firstOfGroup = true;
        if ( !series.GetStackGroup().IsNULLOrEmpty() )
        {
            for ( UInt32 j=0; j<i; ++j )
            {
                const CChartSeries& earlier = m_series[ j ];
                if ( earlier.IsVisible() && CChartSeries::SERIESTYPE_BAR == earlier.GetType() && earlier.IsBand() == band && earlier.GetStackGroup() == series.GetStackGroup() )
                {
                    firstOfGroup = false;
                    break;
                }
            }
        }
        if ( firstOfGroup )
            ++groupCount;
        if ( i == seriesIndex )
            group = groupCount - 1;
        if ( i == seriesIndex && !firstOfGroup )
        {
            // the group of the first series with the same stack group
            for ( UInt32 j=0; j<i; ++j )
            {
                const CChartSeries& earlier = m_series[ j ];
                if ( earlier.IsVisible() && CChartSeries::SERIESTYPE_BAR == earlier.GetType() && earlier.IsBand() == band && earlier.GetStackGroup() == series.GetStackGroup() )
                {
                    UInt32 ignored = 0;
                    group = GetBarGroup( j, ignored, band );
                    break;
                }
            }
        }
    }
    return group;
}

/*-------------------------------------------------------------------------*/

void
CChartView::PrepareStack( UInt32 group, bool band )
{GUCEF_TRACE;

    // m_stack holds every x where a bar of the group stands once, sorted, with zero totals; the vector keeps its capacity
    m_stack.clear();
    UInt32 groupCount = 0;
    for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
    {
        const CChartSeries& series = m_series[ i ];
        if ( !series.IsVisible() || CChartSeries::SERIESTYPE_BAR != series.GetType() || series.IsBand() != band || GetBarGroup( i, groupCount, band ) != group )
            continue;
        for ( UInt32 p=0; p<series.GetCount(); ++p )
        {
            SStackColumn column;
            column.x = GroupKeyX( series.GetX( p ) );
            column.positive = 0.0;
            column.negative = 0.0;
            if ( !m_stack.empty() && m_stack.back().x == column.x )
                continue;
            m_stack.push_back( column );
        }
    }
    class CColumnOrder
    {
        public:
        static bool Less( const SStackColumn& a, const SStackColumn& b ) { return a.x < b.x; }
        static bool Equal( const SStackColumn& a, const SStackColumn& b ) { return a.x == b.x; }
    };
    std::sort( m_stack.begin(), m_stack.end(), &CColumnOrder::Less );
    m_stack.erase( std::unique( m_stack.begin(), m_stack.end(), &CColumnOrder::Equal ), m_stack.end() );
}

/*-------------------------------------------------------------------------*/

Int64
CChartView::GroupKeyX( Int64 x ) const
{GUCEF_TRACE;

    if ( !m_merging )
        return x;
    const Int64 group = CChartDecimator::GroupOf( x, m_mergeOrigin, m_mergeSpan );
    return (Int64) floor( m_mergeOrigin + ( (Float64) group + 0.5 ) * m_mergeSpan + 0.5 );
}

/*-------------------------------------------------------------------------*/

void
CChartView::GroupIndexRange( const CChartSeries& series, Int64 x, UInt32& first, UInt32& last ) const
{GUCEF_TRACE;

    if ( !m_merging )
    {
        first = series.LowerBound( x );
        last = series.UpperBound( x );
        return;
    }
    // the x of the span of the group, [low, high)
    const Int64 group = CChartDecimator::GroupOf( x, m_mergeOrigin, m_mergeSpan );
    first = series.GetCount();
    last = first;
    UInt32 p = series.LowerBound( (Int64) floor( m_mergeOrigin + (Float64) group * m_mergeSpan ) );
    if ( p > 0 )
        --p;
    const Int64* xs = series.GetXData();
    const UInt32 count = series.GetCount();
    for ( ; p<count; ++p )
    {
        const Int64 g = CChartDecimator::GroupOf( xs[ p ], m_mergeOrigin, m_mergeSpan );
        if ( g < group )
            continue;
        if ( g > group )
            break;
        if ( first == count )
            first = p;
        last = p + 1;
    }
    if ( first == count )
    {
        first = series.LowerBound( x );
        last = first;
    }
}

/*-------------------------------------------------------------------------*/

Float64
CChartView::ItemValue( const CChartSeries& series, UInt32 first, UInt32 last ) const
{GUCEF_TRACE;

    if ( last <= first + 1 )
        return series.GetValue( first );
    return CChartDecimator::SumValues( series.GetValueData(), first, last );
}

/*-------------------------------------------------------------------------*/

UInt32
CChartView::CollectGroups( const CChartSeries& series, bool wholeRange )
{GUCEF_TRACE;

    m_groupStarts.clear();
    const UInt32 count = series.GetCount();
    if ( 0 == count )
        return 0;
    UInt32 first = 0, last = count;
    if ( !wholeRange )
    {
        // the points in the x range and one more on each side, so a bar or candle cut by the edge is drawn
        first = series.LowerBound( (Int64) floor( m_xAxis.GetMin() ) );
        last = series.UpperBound( (Int64) ceil( m_xAxis.GetMax() ) );
        if ( first > 0 )
            --first;
        if ( last < count )
            ++last;
    }
    const Int64* x = series.GetXData();
    if ( m_merging )
    {
        // whole groups only
        while ( first > 0 && CChartDecimator::GroupOf( x[ first-1 ], m_mergeOrigin, m_mergeSpan ) == CChartDecimator::GroupOf( x[ first ], m_mergeOrigin, m_mergeSpan ) )
            --first;
        while ( last < count && last > 0 && CChartDecimator::GroupOf( x[ last ], m_mergeOrigin, m_mergeSpan ) == CChartDecimator::GroupOf( x[ last-1 ], m_mergeOrigin, m_mergeSpan ) )
            ++last;
    }
    CChartDecimator::GroupBySpan( x, first, last, m_mergeOrigin, m_merging ? m_mergeSpan : 0.0, m_groupStarts );
    return last;
}

/*-------------------------------------------------------------------------*/

Float64
CChartView::GetPlotValue( UInt32 seriesIndex, UInt32 pointIndex ) const
{GUCEF_TRACE;

    const CChartSeries& series = m_series[ seriesIndex ];
    if ( CChartSeries::SERIESTYPE_BAR != series.GetType() )
        return series.GetValue( pointIndex );
    const Int64 x = series.GetX( pointIndex );
    UInt32 ownFirst = pointIndex, ownLast = pointIndex + 1;
    if ( m_merging )
        GroupIndexRange( series, x, ownFirst, ownLast );
    const Float64 value = ItemValue( series, ownFirst, ownLast );
    if ( series.GetStackGroup().IsNULLOrEmpty() || !IsFinite( value ) )
        return value;

    // the values of the earlier series of the stack with the same sign at the same x (or group) are below this one
    Float64 base = 0.0;
    for ( UInt32 i=0; i<seriesIndex; ++i )
    {
        const CChartSeries& earlier = m_series[ i ];
        if ( !earlier.IsVisible() || CChartSeries::SERIESTYPE_BAR != earlier.GetType() || earlier.IsBand() != series.IsBand() || earlier.GetStackGroup() != series.GetStackGroup() )
            continue;
        UInt32 first = 0, last = 0;
        GroupIndexRange( earlier, x, first, last );
        if ( m_merging )
        {
            const Float64 other = first < last ? ItemValue( earlier, first, last ) : 0.0;
            if ( IsFinite( other ) && ( other >= 0.0 ) == ( value >= 0.0 ) )
                base += other;
            continue;
        }
        for ( UInt32 p=first; p<last; ++p )
        {
            Float64 other = earlier.GetValue( p );
            if ( IsFinite( other ) && ( other >= 0.0 ) == ( value >= 0.0 ) )
                base += other;
        }
    }
    // equal x values earlier in the same series stack too
    if ( !m_merging )
    {
        for ( UInt32 p=series.LowerBound( x ); p<pointIndex; ++p )
        {
            Float64 other = series.GetValue( p );
            if ( IsFinite( other ) && ( other >= 0.0 ) == ( value >= 0.0 ) )
                base += other;
        }
    }
    return base + value;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::GetDataXRange( Float64& minX, Float64& maxX, Float64& barSlot ) const
{GUCEF_TRACE;

    bool found = false;
    bool bars = false;
    Int64 smallestStep = 0;
    for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
    {
        const CChartSeries& series = m_series[ i ];
        Int64 low = 0, high = 0;
        if ( !series.IsVisible() || !series.GetXRange( low, high ) )
            continue;
        if ( !found || (Float64) low < minX )
            minX = (Float64) low;
        if ( !found || (Float64) high > maxX )
            maxX = (Float64) high;
        found = true;
        if ( CChartSeries::SERIESTYPE_BAR == series.GetType() || CChartSeries::SERIESTYPE_CANDLE == series.GetType() )
        {
            bars = true;
            const Int64* x = series.GetXData();
            for ( UInt32 p=1; p<series.GetCount(); ++p )
            {
                Int64 step = x[ p ] - x[ p-1 ];
                if ( step > 0 && ( 0 == smallestStep || step < smallestStep ) )
                    smallestStep = step;
            }
        }
    }
    barSlot = 0.0;
    if ( bars )
    {
        if ( 0 == smallestStep )
            smallestStep = CChartAxis::AXISKIND_TIME == m_xAxis.GetKind() ? MsPerDay : 1;
        barSlot = (Float64) smallestStep;
        if ( m_xAxis.IsAutoRange() )
        {
            minX -= barSlot / 2.0;
            maxX += barSlot / 2.0;
        }
    }
    return found;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::GetDataXExtent( Int64& minX, Int64& maxX, bool candlesOnly ) const
{GUCEF_TRACE;

    bool found = false;
    for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
    {
        const CChartSeries& series = m_series[ i ];
        Int64 low = 0, high = 0;
        if ( !series.IsVisible() || ( candlesOnly && CChartSeries::SERIESTYPE_CANDLE != series.GetType() ) || !series.GetXRange( low, high ) )
            continue;
        if ( !found || low < minX )
            minX = low;
        if ( !found || high > maxX )
            maxX = high;
        found = true;
    }
    return found;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::HasCandleSeries( void ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
        if ( m_series[ i ].IsVisible() && CChartSeries::SERIESTYPE_CANDLE == m_series[ i ].GetType() && m_series[ i ].GetCount() > 0 )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CChartView::AddStackedRange( bool band, Int64 lowX, Int64 highX, bool logScale, bool& found, Float64& minValue, Float64& maxValue )
{GUCEF_TRACE;

    UInt32 groupCount = 0;
    GetBarGroup( 0, groupCount, band );
    for ( UInt32 group=0; group<groupCount; ++group )
    {
        PrepareStack( group, band );
        for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
        {
            const CChartSeries& series = m_series[ i ];
            UInt32 ignored = 0;
            if ( !series.IsVisible() || CChartSeries::SERIESTYPE_BAR != series.GetType() || series.IsBand() != band || GetBarGroup( i, ignored, band ) != group )
                continue;
            const UInt32 count = series.GetCount();
            if ( 0 == count )
                continue;
            UInt32 first = series.LowerBound( lowX );
            UInt32 last = series.UpperBound( highX );
            if ( first >= last )
                continue;
            const Int64* x = series.GetXData();
            CChartDecimator::GroupBySpan( x, first, last, m_mergeOrigin, m_merging ? m_mergeSpan : 0.0, m_groupStarts );
            for ( UInt32 k=0; k<(UInt32)m_groupStarts.size(); ++k )
            {
                const UInt32 itemFirst = m_groupStarts[ k ];
                const UInt32 itemLast = k + 1 < (UInt32) m_groupStarts.size() ? m_groupStarts[ k+1 ] : last;
                Float64 value = ItemValue( series, itemFirst, itemLast );
                if ( !IsFinite( value ) )
                    continue;
                SStackColumn key;
                key.x = GroupKeyX( x[ itemFirst ] );
                class CColumnOrder { public: static bool Less( const SStackColumn& a, const SStackColumn& b ) { return a.x < b.x; } };
                TStackColumnVector::iterator column = std::lower_bound( m_stack.begin(), m_stack.end(), key, &CColumnOrder::Less );
                if ( column == m_stack.end() )
                    continue;
                if ( value >= 0.0 )
                    (*column).positive += value;
                else
                    (*column).negative += value;
                Float64 top = value >= 0.0 ? (*column).positive : (*column).negative;
                if ( logScale && top <= 0.0 )
                    continue;
                if ( !found || top < minValue )
                    minValue = top;
                if ( !found || top > maxValue )
                    maxValue = top;
                found = true;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CChartView::GetDataValueRange( Float64 minX, Float64 maxX, Float64& minValue, Float64& maxValue )
{GUCEF_TRACE;

    const bool logScale = CChartAxis::SCALE_LOG == m_valueAxis.GetScale();
    const Int64 lowX = (Int64) floor( minX );
    const Int64 highX = (Int64) ceil( maxX );
    bool found = false;
    bool bars = false;

    for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
    {
        const CChartSeries& series = m_series[ i ];
        if ( !series.IsVisible() || series.IsBand() )
            continue;
        if ( CChartSeries::SERIESTYPE_BAR == series.GetType() )
        {
            bars = true;
            continue;
        }
        const bool ohlc = CChartSeries::SERIESTYPE_CANDLE == series.GetType() && series.HasOhlc();
        const Float64* values = series.GetValueData();
        UInt32 first = series.LowerBound( lowX );
        UInt32 last = series.UpperBound( highX );
        for ( UInt32 p=first; p<last; ++p )
        {
            Float64 value = values[ p ];
            if ( !IsFinite( value ) || ( logScale && value <= 0.0 ) )
                continue;
            Float64 low = value, high = value;
            if ( ohlc )
            {
                // the wick: the low and the high of the candle, as far as the scale can show them
                const Float64 pointLow = series.GetLow( p );
                const Float64 pointHigh = series.GetHigh( p );
                if ( IsFinite( pointLow ) && pointLow < low && !( logScale && pointLow <= 0.0 ) )
                    low = pointLow;
                if ( IsFinite( pointHigh ) && pointHigh > high )
                    high = pointHigh;
            }
            if ( !found || low < minValue )
                minValue = low;
            if ( !found || high > maxValue )
                maxValue = high;
            found = true;
        }
    }

    if ( bars )
    {
        AddStackedRange( false, lowX, highX, logScale, found, minValue, maxValue );
        // bars stand on 0
        if ( !logScale )
        {
            if ( !found || minValue > 0.0 )
                minValue = 0.0;
            if ( !found || maxValue < 0.0 )
                maxValue = 0.0;
            found = true;
        }
    }
    return found;
}

/*-------------------------------------------------------------------------*/

Float64
CChartView::ComputeBandMax( Float64 minX, Float64 maxX )
{GUCEF_TRACE;

    const Int64 lowX = (Int64) floor( minX );
    const Int64 highX = (Int64) ceil( maxX );
    bool found = false;
    bool bars = false;
    Float64 minValue = 0.0, maxValue = 0.0;
    for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
    {
        const CChartSeries& series = m_series[ i ];
        if ( !series.IsVisible() || !series.IsBand() )
            continue;
        if ( CChartSeries::SERIESTYPE_BAR == series.GetType() )
        {
            bars = true;
            continue;
        }
        UInt32 first = series.LowerBound( lowX );
        UInt32 last = series.UpperBound( highX );
        for ( UInt32 p=first; p<last; ++p )
        {
            Float64 value = CChartSeries::SERIESTYPE_CANDLE == series.GetType() ? series.GetHigh( p ) : series.GetValue( p );
            if ( !IsFinite( value ) )
                value = series.GetValue( p );
            if ( !IsFinite( value ) )
                continue;
            if ( !found || value > maxValue )
                maxValue = value;
            found = true;
        }
    }
    if ( bars )
        AddStackedRange( true, lowX, highX, false, found, minValue, maxValue );
    return found && maxValue > 0.0 ? maxValue : 0.0;
}

/*-------------------------------------------------------------------------*/

Int32
CChartView::LegendHeight( Int32 width ) const
{GUCEF_TRACE;

    if ( !GetBoolProperty( EWidgetProperty_LegendVisible ) || VisibleSeriesCount() < 2 )
        return 0;
    const Int32 lineHeight = m_lineHeight;
    Int32 rows = 1;
    Int32 x = Padding;
    for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
    {
        if ( !m_series[ i ].IsVisible() )
            continue;
        Int32 entryWidth = SwatchSize + SwatchGap + TextWidth( m_series[ i ].GetName() );
        if ( x > Padding && x + entryWidth > width - Padding )
        {
            ++rows;
            x = Padding;
        }
        x += entryWidth + LegendEntryGap;
    }
    return rows * ( lineHeight + 2 );
}

/*-------------------------------------------------------------------------*/

void
CChartView::DrawLegend( Int32 top, Int32 width )
{GUCEF_TRACE;

    const Int32 lineHeight = m_lineHeight;
    const CColour textColour = GetColourProperty( EWidgetProperty_TextColour );
    const CString& font = GetPropertyRef( EWidgetProperty_Font );
    Int32 x = Padding;
    Int32 y = top;
    for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
    {
        if ( !m_series[ i ].IsVisible() )
            continue;
        const CString& name = m_series[ i ].GetName();
        Int32 entryWidth = SwatchSize + SwatchGap + TextWidth( name );
        if ( x > Padding && x + entryWidth > width - Padding )
        {
            y += lineHeight + 2;
            x = Padding;
        }
        FillRect( CRect( x, y + ( lineHeight - SwatchSize ) / 2, SwatchSize, SwatchSize ), GetSeriesColour( i ) );
        DrawString( font, name, x + SwatchSize + SwatchGap, y, textColour );
        x += entryWidth + LegendEntryGap;
    }
}

/*-------------------------------------------------------------------------*/

const CRect&
CChartView::GetPlotRect( void ) const
{GUCEF_TRACE;

    return m_plotRect;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::IsShowingEmptyState( void ) const
{GUCEF_TRACE;

    return m_showingEmpty;
}

/*-------------------------------------------------------------------------*/

Int32
CChartView::XToPixel( Int64 x ) const
{GUCEF_TRACE;

    return m_plotRect.left + CChartDecimator::ColumnOf( x, m_xAxis.GetMin(), m_xAxis.GetMax(), m_plotRect.width );
}

/*-------------------------------------------------------------------------*/

Int64
CChartView::PixelToX( Int32 localX ) const
{GUCEF_TRACE;

    if ( m_plotRect.width < 2 )
        return (Int64) m_xAxis.GetMin();
    Float64 unit = (Float64) ( localX - m_plotRect.left ) / (Float64) ( m_plotRect.width - 1 );
    return (Int64) floor( m_xAxis.GetMin() + unit * ( m_xAxis.GetMax() - m_xAxis.GetMin() ) + 0.5 );
}

/*-------------------------------------------------------------------------*/

Int32
CChartView::ValueToPixel( Float64 value ) const
{GUCEF_TRACE;

    const Int32 bottom = ValueBottom();
    Float64 unit = m_valueAxis.ToUnit( value );
    if ( IsNaN( unit ) )
        return bottom;
    if ( unit < -1000.0 )
        unit = -1000.0;
    if ( unit > 1000.0 )
        unit = 1000.0;
    return bottom - RoundToInt( unit * (Float64) ( m_valueHeight - 1 ) );
}

/*-------------------------------------------------------------------------*/

Int32
CChartView::ValueBottom( void ) const
{GUCEF_TRACE;

    return m_plotRect.top + m_valueHeight - 1;
}

/*-------------------------------------------------------------------------*/

void
CChartView::SetReserveBands( bool reserveBands )
{GUCEF_TRACE;

    if ( m_reserveBands == reserveBands )
        return;
    m_reserveBands = reserveBands;
    Invalidate();
}

/*-------------------------------------------------------------------------*/

bool
CChartView::GetReserveBands( void ) const
{GUCEF_TRACE;

    return m_reserveBands;
}

/*-------------------------------------------------------------------------*/

Float64
CChartView::PixelToValue( Int32 localY ) const
{GUCEF_TRACE;

    if ( m_valueHeight < 2 )
        return m_valueAxis.GetMin();
    return m_valueAxis.FromUnit( (Float64) ( ValueBottom() - localY ) / (Float64) ( m_valueHeight - 1 ) );
}

/*-------------------------------------------------------------------------*/

Int32
CChartView::SeriesValueToPixel( UInt32 seriesIndex, Float64 value ) const
{GUCEF_TRACE;

    if ( seriesIndex >= (UInt32) m_series.size() || !m_series[ seriesIndex ].IsBand() )
        return ValueToPixel( value );
    // the band: 0 at the bottom of the plot, the band maximum at the fraction of the height of the series
    const Int32 bottom = m_plotRect.top + m_plotRect.height - 1;
    if ( !IsFinite( value ) )
        return bottom;
    const Float64 top = m_bandMax > 0.0 ? m_bandMax : 1.0;
    Float64 unit = value / top;
    if ( unit < -1000.0 )
        unit = -1000.0;
    if ( unit > 1000.0 )
        unit = 1000.0;
    return bottom - RoundToInt( unit * m_series[ seriesIndex ].GetBandFraction() * (Float64) ( m_plotRect.height - 1 ) );
}

/*-------------------------------------------------------------------------*/

Float64
CChartView::GetBandMax( void ) const
{GUCEF_TRACE;

    return m_bandMax;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::IsMergingPoints( void ) const
{GUCEF_TRACE;

    return m_merging;
}

/*-------------------------------------------------------------------------*/

Float64
CChartView::GetMergeSpan( void ) const
{GUCEF_TRACE;

    return m_merging ? m_mergeSpan : 0.0;
}

/*-------------------------------------------------------------------------*/

UInt32
CChartView::GetNearestPoints( Int64 x, TSeriesPointVector& points ) const
{GUCEF_TRACE;

    points.clear();
    for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
    {
        const CChartSeries& series = m_series[ i ];
        if ( !series.IsVisible() )
            continue;
        UInt32 index = series.FindNearestValidIndex( x );
        if ( index >= series.GetCount() )
            continue;
        TSeriesPoint point;
        FillSeriesPoint( i, index, point );
        points.push_back( point );
    }
    return (UInt32) points.size();
}

/*-------------------------------------------------------------------------*/

void
CChartView::FillSeriesPoint( UInt32 seriesIndex, UInt32 pointIndex, TSeriesPoint& point ) const
{GUCEF_TRACE;

    const CChartSeries& series = m_series[ seriesIndex ];
    point.seriesIndex = seriesIndex;
    point.pointIndex = pointIndex;
    point.x = series.GetX( pointIndex );
    point.value = series.GetValue( pointIndex );
    point.firstIndex = pointIndex;
    point.lastIndex = pointIndex;
    point.flags = series.GetPointFlags( pointIndex );
    const bool candle = CChartSeries::SERIESTYPE_CANDLE == series.GetType();
    const bool bar = CChartSeries::SERIESTYPE_BAR == series.GetType();
    if ( m_merging && ( candle || bar ) )
    {
        UInt32 first = pointIndex, last = pointIndex + 1;
        GroupIndexRange( series, point.x, first, last );
        if ( first < last )
        {
            point.firstIndex = first;
            point.lastIndex = last - 1;
            point.flags = 0;
            for ( UInt32 p=first; p<last; ++p )
                point.flags |= series.GetPointFlags( p );
        }
    }
    point.fromX = series.GetX( point.firstIndex );
    point.toX = series.GetX( point.lastIndex );
    point.open = point.high = point.low = point.value;
    if ( candle )
    {
        point.open = series.GetOpen( pointIndex );
        point.high = series.GetHigh( pointIndex );
        point.low = series.GetLow( pointIndex );
        if ( point.lastIndex > point.firstIndex )
        {
            Float64 open = 0.0, high = 0.0, low = 0.0, close = 0.0;
            if ( CChartDecimator::MergeOhlc( series.GetOpenData(), series.GetHighData(), series.GetLowData(), series.GetValueData(),
                                             point.firstIndex, point.lastIndex + 1, open, high, low, close ) )
            {
                point.open = open;
                point.high = high;
                point.low = low;
                point.value = close;
            }
        }
    }
    point.plotValue = candle ? point.value : GetPlotValue( seriesIndex, pointIndex );
    if ( bar && point.lastIndex > point.firstIndex )
        point.value = ItemValue( series, point.firstIndex, point.lastIndex + 1 );
    if ( !candle )
        point.open = point.high = point.low = point.value;
}

/*-------------------------------------------------------------------------*/

UInt32
CChartView::GetNearestPointsAtPixel( Int32 localX, TSeriesPointVector& points ) const
{GUCEF_TRACE;

    return GetNearestPoints( PixelToX( localX ), points );
}

/*-------------------------------------------------------------------------*/

void
CChartView::UpdateCrosshairPoints( void )
{GUCEF_TRACE;

    if ( !m_hasCrosshair )
        return;
    GetNearestPoints( m_crosshairX, m_crosshairPoints );
    if ( m_crosshairPoints.empty() )
    {
        m_hasCrosshair = false;
        NotifyObservers( CrosshairChangedEvent );
    }
}

/*-------------------------------------------------------------------------*/

bool
CChartView::SetCrosshairX( Int64 x )
{GUCEF_TRACE;

    // snap to the x of the nearest point over all series
    bool found = false;
    Int64 snapped = 0;
    UInt64 bestDistance = 0;
    for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
    {
        const CChartSeries& series = m_series[ i ];
        if ( !series.IsVisible() )
            continue;
        UInt32 index = series.FindNearestValidIndex( x );
        if ( index >= series.GetCount() )
            continue;
        Int64 candidate = series.GetX( index );
        UInt64 distance = candidate >= x ? (UInt64) candidate - (UInt64) x : (UInt64) x - (UInt64) candidate;
        if ( m_merging && ( CChartSeries::SERIESTYPE_CANDLE == series.GetType() || CChartSeries::SERIESTYPE_BAR == series.GetType() ) )
        {
            // merged points: the crosshair is on the first point of the group, wherever the pointer is in it
            UInt32 first = 0, last = 0;
            GroupIndexRange( series, candidate, first, last );
            if ( first < last )
                candidate = series.GetX( first );
        }
        if ( !found || distance < bestDistance || ( distance == bestDistance && candidate < snapped ) )
        {
            found = true;
            snapped = candidate;
            bestDistance = distance;
        }
    }
    if ( !found )
    {
        ClearCrosshair();
        return false;
    }
    if ( m_hasCrosshair && snapped == m_crosshairX )
        return true;

    m_hasCrosshair = true;
    m_crosshairX = snapped;
    GetNearestPoints( snapped, m_crosshairPoints );
    InvalidateOverlay();
    NotifyObservers( CrosshairChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::SetCrosshairPixel( Int32 localX )
{GUCEF_TRACE;

    if ( localX < m_plotRect.left || localX >= m_plotRect.Right() )
    {
        ClearCrosshair();
        return false;
    }
    return SetCrosshairX( PixelToX( localX ) );
}

/*-------------------------------------------------------------------------*/

void
CChartView::ClearCrosshair( void )
{GUCEF_TRACE;

    if ( !m_hasCrosshair )
        return;
    m_hasCrosshair = false;
    m_crosshairPoints.clear();
    InvalidateOverlay();
    NotifyObservers( CrosshairChangedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CChartView::HasCrosshair( void ) const
{GUCEF_TRACE;

    return m_hasCrosshair;
}

/*-------------------------------------------------------------------------*/

Int64
CChartView::GetCrosshairX( void ) const
{GUCEF_TRACE;

    return m_crosshairX;
}

/*-------------------------------------------------------------------------*/

const CChartView::TSeriesPointVector&
CChartView::GetCrosshairPoints( void ) const
{GUCEF_TRACE;

    return m_crosshairPoints;
}

/*-------------------------------------------------------------------------*/

void
CChartView::OnPropertyChanged( EWidgetProperty property, const CString& oldValue, const CString& newValue )
{GUCEF_TRACE;

    CDrawSurface::OnPropertyChanged( property, oldValue, newValue );
    switch ( property )
    {
        case EWidgetProperty_CrosshairVisible:
        {
            if ( !GetBoolProperty( EWidgetProperty_CrosshairVisible ) )
                ClearCrosshair();
            Invalidate();
            break;
        }
        case EWidgetProperty_RangeSelectable:
        {
            if ( !GetBoolProperty( EWidgetProperty_RangeSelectable ) )
                ClearSelectedRange();
            break;
        }
        case EWidgetProperty_XPanZoom:
        {
            if ( !GetBoolProperty( EWidgetProperty_XPanZoom ) )
                CancelPanDrag( false );
            break;
        }
        case EWidgetProperty_CrosshairTags:
        case EWidgetProperty_CrosshairTooltip:
        case EWidgetProperty_RiseColour:
        case EWidgetProperty_FallColour:
        case EWidgetProperty_ValueAxisSide:
        case EWidgetProperty_Title:
        case EWidgetProperty_Font:
        case EWidgetProperty_TextColour:
        case EWidgetProperty_AxisTextColour:
        case EWidgetProperty_AxisColour:
        case EWidgetProperty_GridColour:
        case EWidgetProperty_CrosshairColour:
        case EWidgetProperty_TooltipColour:
        case EWidgetProperty_EmphasisColour:
        case EWidgetProperty_SelectionColour:
        case EWidgetProperty_SeriesColours:
        case EWidgetProperty_LegendVisible:
        case EWidgetProperty_LegendPosition:
        case EWidgetProperty_XAxisType:
        case EWidgetProperty_EmptyText:
        case EWidgetProperty_LogScale:
        case EWidgetProperty_IncludeZero:
        case EWidgetProperty_ValuePrefix:
        case EWidgetProperty_ValueSuffix:
        case EWidgetProperty_Decimals:
        {
            Invalidate();
            break;
        }
        default:
            break;
    }
}

/*-------------------------------------------------------------------------*/

bool
CChartView::OnDefaultAction( const CORE::CEvent& eventId, CRoutedEventData& eventData )
{GUCEF_TRACE;

    if ( MouseDownEvent == eventId )
    {
        // a press of the left button on the plot may start the drag of a range, or a pan of the x view
        const CPointerEventData* pointer = static_cast< const CPointerEventData* >( &eventData );
        m_rangeSwallowClick = false;
        if ( MOUSEBUTTON_LEFT != pointer->button )
            return false;
        const bool rangeSelectable = GetBoolProperty( EWidgetProperty_RangeSelectable );
        if ( !rangeSelectable && !GetBoolProperty( EWidgetProperty_XPanZoom ) )
            return false;
        EnsureBuilt();
        if ( !m_plotRect.Contains( pointer->localX, pointer->localY ) )
            return false;
        if ( rangeSelectable )
        {
            m_rangePressed = true;
            m_rangeDragging = false;
            m_rangeAnchorPixel = ClampToPlot( pointer->localX );
            m_rangeCurrentPixel = m_rangeAnchorPixel;
            return true;
        }
        Int64 from = 0, to = 0;
        if ( !GetXView( from, to ) || m_plotRect.width < 2 )
            return false;
        m_panPressed = true;
        m_panDragging = false;
        m_panAnchorPixel = pointer->localX;
        m_panAnchorFrom = from;
        m_panAnchorTo = to;
        m_panUnitsPerPixel = ( m_xAxis.GetMax() - m_xAxis.GetMin() ) / (Float64) ( m_plotRect.width - 1 );
        return true;
    }
    if ( MouseUpEvent == eventId )
    {
        const CPointerEventData* pointer = static_cast< const CPointerEventData* >( &eventData );
        if ( MOUSEBUTTON_LEFT != pointer->button )
            return false;
        if ( m_panPressed )
        {
            const bool panned = m_panDragging;
            m_panPressed = false;
            m_panDragging = false;
            // the click that follows the release of a pan is not one on a marker
            m_rangeSwallowClick = panned;
            return panned;
        }
        if ( !m_rangePressed )
            return false;
        const bool dragged = m_rangeDragging;
        m_rangePressed = false;
        m_rangeDragging = false;
        if ( !dragged )
            return false;
        // the drag chose a range: the click that follows the release is not one on a marker
        m_rangeSwallowClick = true;
        const Int32 low = m_rangeAnchorPixel < m_rangeCurrentPixel ? m_rangeAnchorPixel : m_rangeCurrentPixel;
        const Int32 high = m_rangeAnchorPixel < m_rangeCurrentPixel ? m_rangeCurrentPixel : m_rangeAnchorPixel;
        m_hasSelectedRange = true;
        m_selectedRangeFrom = PixelToX( low );
        m_selectedRangeTo = PixelToX( high );
        Invalidate();
        NotifyObservers( RangeSelectedEvent );
        return true;
    }
    if ( MouseCaptureLostEvent == eventId )
    {
        CancelRangeDrag();
        CancelPanDrag( false );
        return false;
    }
    if ( MouseMoveEvent == eventId )
    {
        const CPointerEventData* pointer = static_cast< const CPointerEventData* >( &eventData );
        if ( m_rangePressed )
        {
            const Int32 pixel = ClampToPlot( pointer->localX );
            const Int32 distance = pixel > m_rangeAnchorPixel ? pixel - m_rangeAnchorPixel : m_rangeAnchorPixel - pixel;
            if ( !m_rangeDragging && distance >= RangeDragThreshold )
                m_rangeDragging = true;
            if ( m_rangeDragging && pixel != m_rangeCurrentPixel )
            {
                m_rangeCurrentPixel = pixel;
                Invalidate();
            }
        }
        if ( m_panPressed )
        {
            const Int32 moved = pointer->localX - m_panAnchorPixel;
            if ( !m_panDragging && ( moved >= RangeDragThreshold || -moved >= RangeDragThreshold ) )
                m_panDragging = true;
            if ( m_panDragging )
            {
                // the x under the pointer stays under it: the view moves against the pointer
                const Int64 delta = (Int64) floor( -(Float64) moved * m_panUnitsPerPixel + 0.5 );
                SetXView( m_panAnchorFrom + delta, m_panAnchorTo + delta );
            }
        }
        const bool dragging = m_rangeDragging || m_panDragging;
        SetHoveredMarker( dragging ? -1 : HitTestMarker( pointer->localX, pointer->localY ) );
        if ( !GetBoolProperty( EWidgetProperty_CrosshairVisible ) )
            return m_hoveredMarker >= 0 || m_panDragging;
        if ( m_plotRect.Contains( pointer->localX, pointer->localY ) )
            SetCrosshairPixel( pointer->localX );
        else
            ClearCrosshair();
        return true;
    }
    if ( MouseWheelEvent == eventId )
    {
        // the wheel zooms the x view around the pointer; up (away from the user) zooms in
        const CWheelEventData* wheel = static_cast< const CWheelEventData* >( &eventData );
        if ( !GetBoolProperty( EWidgetProperty_XPanZoom ) || 0 == wheel->delta )
            return false;
        EnsureBuilt();
        if ( !m_plotRect.Contains( wheel->localX, wheel->localY ) )
            return false;
        ZoomXView( pow( ZoomStep, (Float64) wheel->delta ), PixelToX( wheel->localX ) );
        return true;
    }
    if ( MouseFocusLostEvent == eventId )
    {
        SetHoveredMarker( -1 );
        ClearCrosshair();
        return true;
    }
    if ( MouseClickEvent == eventId )
    {
        const CPointerEventData* pointer = static_cast< const CPointerEventData* >( &eventData );
        if ( MOUSEBUTTON_LEFT != pointer->button )
            return false;
        if ( m_rangeSwallowClick )
        {
            m_rangeSwallowClick = false;
            return true;
        }
        const Int32 hit = HitTestMarker( pointer->localX, pointer->localY );
        return hit >= 0 && ActivateMarker( (UInt32) hit );
    }
    if ( KeyboardFocusReceivedEvent == eventId || KeyboardFocusLostEvent == eventId )
    {
        Invalidate();
        return false;
    }
    if ( KeyDownEvent == eventId )
    {
        // the keys of the markers and of the x view, before the context makes navigation or scrolling of them
        const CKeyEventData* key = static_cast< const CKeyEventData* >( &eventData );
        // Escape ends a drag without a range; the release that follows is no click either
        if ( INPUT::KEYCODE_ESCAPE == key->keyCode && m_rangePressed )
        {
            m_rangeSwallowClick = m_rangeDragging;
            CancelRangeDrag();
            return true;
        }
        // Escape ends a pan and puts the view back
        if ( INPUT::KEYCODE_ESCAPE == key->keyCode && m_panPressed )
        {
            m_rangeSwallowClick = m_panDragging;
            CancelPanDrag( true );
            return true;
        }
        UInt32 modifiers = key->modifiers;
        if ( GetBoolProperty( EWidgetProperty_XPanZoom ) )
        {
            if ( 0 == ( modifiers & ( INPUT::KEYMOD_CTRL | INPUT::KEYMOD_ALT | INPUT::KEYMOD_META ) ) && OnXViewKey( (UInt32) key->keyCode, modifiers ) )
                return true;
            // the markers take Ctrl with their keys
            if ( 0 == ( modifiers & INPUT::KEYMOD_CTRL ) && INPUT::KEYCODE_RETURN != key->keyCode && INPUT::KEYCODE_NUMPADENTER != key->keyCode )
                return false;
            modifiers &= ~(UInt32) INPUT::KEYMOD_CTRL;
        }
        if ( 0 != ( modifiers & ( INPUT::KEYMOD_CTRL | INPUT::KEYMOD_ALT | INPUT::KEYMOD_META | INPUT::KEYMOD_SHIFT ) ) )
            return false;
        EnsureBuilt();
        if ( m_markerOrder.empty() )
            return false;
        switch ( key->keyCode )
        {
            case INPUT::KEYCODE_RIGHT: SelectNextMarker( true ); return true;
            case INPUT::KEYCODE_LEFT: SelectNextMarker( false ); return true;
            case INPUT::KEYCODE_HOME: SelectFirstMarker( true ); return true;
            case INPUT::KEYCODE_END: SelectFirstMarker( false ); return true;
            case INPUT::KEYCODE_RETURN:
            case INPUT::KEYCODE_NUMPADENTER: return m_selectedMarker >= 0 && ActivateMarker( (UInt32) m_selectedMarker );
            default: return false;
        }
    }
    if ( NavigationEvent == eventId )
    {
        // a gamepad, or navigation the application injects
        const CNavigationEventData* navigation = static_cast< const CNavigationEventData* >( &eventData );
        EnsureBuilt();
        if ( m_markerOrder.empty() )
            return false;
        if ( NAVIGATION_RIGHT == navigation->direction || NAVIGATION_LEFT == navigation->direction )
        {
            SelectNextMarker( NAVIGATION_RIGHT == navigation->direction );
            return true;
        }
        if ( NAVIGATION_ACCEPT == navigation->direction && m_selectedMarker >= 0 )
            return ActivateMarker( (UInt32) m_selectedMarker );
        return false;
    }
    return CDrawSurface::OnDefaultAction( eventId, eventData );
}

/*-------------------------------------------------------------------------*/

bool
CChartView::OnXViewKey( UInt32 keyCode, UInt32 modifiers )
{GUCEF_TRACE;

    Int64 from = 0, to = 0;
    if ( !GetXView( from, to ) )
        return false;
    const Int64 span = to - from;
    // a step of one slot of bars or candles (of a tenth of the view without them), ten with Shift
    EnsureBuilt();
    Int64 step = m_barSlot > 0.0 ? (Int64) floor( m_barSlot + 0.5 ) : span / 10;
    if ( step < 1 )
        step = 1;
    if ( 0 != ( modifiers & INPUT::KEYMOD_SHIFT ) )
        step *= 10;
    Int64 dataFrom = 0, dataTo = 0;
    const bool hasData = GetDataXExtent( dataFrom, dataTo, false );
    switch ( keyCode )
    {
        case INPUT::KEYCODE_LEFT: PanXView( -step ); return true;
        case INPUT::KEYCODE_RIGHT: PanXView( step ); return true;
        case INPUT::KEYCODE_HOME:
        {
            if ( hasData )
                SetXView( dataFrom, dataFrom + span );
            return true;
        }
        case INPUT::KEYCODE_END:
        {
            if ( hasData )
                SetXView( dataTo - span, dataTo );
            return true;
        }
        case INPUT::KEYCODE_EQUALS:
        case INPUT::KEYCODE_ADD:
        {
            ZoomXView( ZoomStep, from + span / 2 );
            return true;
        }
        case INPUT::KEYCODE_MINUS:
        case INPUT::KEYCODE_SUBTRACT:
        {
            ZoomXView( 1.0 / ZoomStep, from + span / 2 );
            return true;
        }
        default:
            return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CChartView::CancelPanDrag( bool restoreView )
{GUCEF_TRACE;

    if ( !m_panPressed )
        return false;
    const bool dragged = m_panDragging;
    m_panPressed = false;
    m_panDragging = false;
    if ( dragged && restoreView )
        SetXView( m_panAnchorFrom, m_panAnchorTo );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::SetXView( Int64 fromX, Int64 toX )
{GUCEF_TRACE;

    if ( toX < fromX )
    {
        const Int64 swap = fromX;
        fromX = toX;
        toX = swap;
    }
    ClampXView( fromX, toX );
    const bool changed = !m_hasXView || fromX != m_xViewFrom || toX != m_xViewTo;
    m_hasXView = true;
    m_xViewFrom = fromX;
    m_xViewTo = toX;
    if ( changed )
    {
        Invalidate();
        NotifyObservers( XViewChangedEvent );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CChartView::ClampXView( Int64& fromX, Int64& toX ) const
{GUCEF_TRACE;

    // at least the narrowest view, around its middle
    const Int64 minSpan = m_minXViewSpan > 1 ? m_minXViewSpan : 1;
    if ( toX - fromX < minSpan )
    {
        const Int64 middle = fromX + ( toX - fromX ) / 2;
        fromX = middle - minSpan / 2;
        toX = fromX + minSpan;
    }
    Int64 dataFrom = 0, dataTo = 0;
    if ( !GetDataXExtent( dataFrom, dataTo, false ) )
        return;
    // as wide as the data or wider: all of it; else moved inside the data
    if ( toX - fromX >= dataTo - dataFrom )
    {
        fromX = dataFrom;
        toX = dataTo;
        return;
    }
    if ( fromX < dataFrom )
    {
        toX += dataFrom - fromX;
        fromX = dataFrom;
    }
    if ( toX > dataTo )
    {
        fromX -= toX - dataTo;
        toX = dataTo;
    }
}

/*-------------------------------------------------------------------------*/

bool
CChartView::GetXView( Int64& fromX, Int64& toX ) const
{GUCEF_TRACE;

    if ( m_hasXView )
    {
        fromX = m_xViewFrom;
        toX = m_xViewTo;
        return true;
    }
    return GetDataXExtent( fromX, toX, false );
}

/*-------------------------------------------------------------------------*/

bool
CChartView::HasXView( void ) const
{GUCEF_TRACE;

    return m_hasXView;
}

/*-------------------------------------------------------------------------*/

void
CChartView::ResetXView( void )
{GUCEF_TRACE;

    if ( !m_hasXView )
        return;
    m_hasXView = false;
    Invalidate();
    NotifyObservers( XViewChangedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CChartView::PanXView( Int64 deltaX )
{GUCEF_TRACE;

    Int64 from = 0, to = 0;
    if ( !GetXView( from, to ) )
        return false;
    return SetXView( from + deltaX, to + deltaX );
}

/*-------------------------------------------------------------------------*/

bool
CChartView::ZoomXView( Float64 factor, Int64 aroundX )
{GUCEF_TRACE;

    Int64 from = 0, to = 0;
    if ( !( factor > 0.0 ) || !IsFinite( factor ) || !GetXView( from, to ) )
        return false;
    const Float64 span = (Float64) ( to - from );
    Int64 newSpan = (Int64) floor( span * factor + 0.5 );
    if ( newSpan < 1 )
        newSpan = 1;
    // the x under the pointer keeps its place in the view
    const Int64 newFrom = aroundX - (Int64) floor( (Float64) ( aroundX - from ) * (Float64) newSpan / ( span > 0.0 ? span : 1.0 ) + 0.5 );
    return SetXView( newFrom, newFrom + newSpan );
}

/*-------------------------------------------------------------------------*/

void
CChartView::SetMinXViewSpan( Int64 span )
{GUCEF_TRACE;

    m_minXViewSpan = span > 0 ? span : 0;
    if ( m_hasXView )
        SetXView( m_xViewFrom, m_xViewTo );
}

/*-------------------------------------------------------------------------*/

Int64
CChartView::GetMinXViewSpan( void ) const
{GUCEF_TRACE;

    return m_minXViewSpan;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::NeedsUpdate( void ) const
{GUCEF_TRACE;

    // a hidden chart does no work; it catches up when it is shown
    return IsEffectivelyVisible();
}

/*-------------------------------------------------------------------------*/

void
CChartView::OnUpdate( UInt32 deltaInMs )
{GUCEF_TRACE;

    CDrawSurface::OnUpdate( deltaInMs );
    const CRect& rect = GetRect();
    if ( rect.IsEmpty() )
        return;
    if ( !IsPlotDirty() && !LookChanged() && rect.width == m_builtWidth && rect.height == m_builtHeight && HasFocus() == m_focused )
    {
        // the plot stays: only the crosshair, the hover or the selection moved
        if ( m_overlayDirty )
            RebuildOverlay();
        return;
    }
    Rebuild( rect.width, rect.height );
}

/*-------------------------------------------------------------------------*/

void
CChartView::AdjustPlacement( CRect& rect, const CRect& area, bool sizeFromArea )
{GUCEF_TRACE;

    CDrawSurface::AdjustPlacement( rect, area, sizeFromArea );
    // a new size is drawn in the same layout pass, before the frame shows the old drawing stretched
    if ( !rect.IsEmpty() && ( rect.width != m_builtWidth || rect.height != m_builtHeight ) )
        Rebuild( rect.width, rect.height );
}

/*-------------------------------------------------------------------------*/

void
CChartView::Rebuild( void )
{GUCEF_TRACE;

    const CRect& rect = GetRect();
    Rebuild( rect.width, rect.height );
}

/*-------------------------------------------------------------------------*/

void
CChartView::CollectDrawnPoints( const CChartSeries& series )
{GUCEF_TRACE;

    m_keep.clear();
    const UInt32 count = series.GetCount();
    if ( 0 == count )
        return;

    // the points in the x range and one more on each side, so the line runs to the edge of the plot
    UInt32 first = series.LowerBound( (Int64) floor( m_xAxis.GetMin() ) );
    UInt32 last = series.UpperBound( (Int64) ceil( m_xAxis.GetMax() ) );
    if ( first > 0 )
        --first;
    if ( last < count )
        ++last;

    if ( last - first > (UInt32) ( 2 * m_plotRect.width ) )
    {
        CChartDecimator::Decimate( series.GetXData(), series.GetValueData(), first, last, m_xAxis.GetMin(), m_xAxis.GetMax(),
                                   m_plotRect.width, m_keep );
    }
    else
    {
        for ( UInt32 i=first; i<last; ++i )
            m_keep.push_back( i );
    }
}

/*-------------------------------------------------------------------------*/

void
CChartView::DrawSeriesArea( UInt32 seriesIndex, const CColour& colour, Int32 baselineY )
{GUCEF_TRACE;

    const CChartSeries& series = m_series[ seriesIndex ];
    const Int32 width = m_plotRect.width;
    if ( width <= 0 )
        return;
    const bool logScale = !series.IsBand() && CChartAxis::SCALE_LOG == m_valueAxis.GetScale();
    const Int32 none = 0x7fffffff;
    m_columnTop.assign( (size_t) width, none );
    m_columnBottom.assign( (size_t) width, -none );

    // per column the extent of the line, the segments between columns interpolated
    Int32 previousColumn = 0, previousY = 0;
    bool havePrevious = false;
    for ( UInt32 k=0; k<(UInt32)m_keep.size(); ++k )
    {
        const UInt32 p = m_keep[ k ];
        const Float64 value = series.GetValue( p );
        if ( !IsFinite( value ) || ( logScale && value <= 0.0 ) )
        {
            havePrevious = false;
            continue;
        }
        const Int32 column = XToPixel( series.GetX( p ) ) - m_plotRect.left;
        const Int32 y = SeriesValueToPixel( seriesIndex, value );
        Int32 from = havePrevious ? previousColumn : column;
        Int32 to = column;
        Int32 c0 = from < 0 ? 0 : from;
        Int32 c1 = to >= width ? width - 1 : to;
        for ( Int32 c=c0; c<=c1; ++c )
        {
            Int32 cy = y;
            if ( havePrevious && to != from )
                cy = previousY + RoundToInt( (Float64) ( y - previousY ) * (Float64) ( c - from ) / (Float64) ( to - from ) );
            if ( cy < m_columnTop[ c ] )
                m_columnTop[ c ] = cy;
            if ( cy > m_columnBottom[ c ] )
                m_columnBottom[ c ] = cy;
            if ( havePrevious && c == from && previousY < m_columnTop[ c ] )
                m_columnTop[ c ] = previousY;
            if ( havePrevious && c == from && previousY > m_columnBottom[ c ] )
                m_columnBottom[ c ] = previousY;
        }
        previousColumn = column;
        previousY = y;
        havePrevious = true;
    }

    // one rectangle per run of columns with the same extent
    CColour fill( colour.r, colour.g, colour.b, AreaAlpha );
    Int32 runStart = -1, runTop = 0, runBottom = 0;
    for ( Int32 c=0; c<=width; ++c )
    {
        bool has = c < width && m_columnTop[ c ] != none;
        Int32 top = 0, bottom = 0;
        if ( has )
        {
            top = m_columnTop[ c ] < baselineY ? m_columnTop[ c ] : baselineY;
            bottom = m_columnBottom[ c ] > baselineY ? m_columnBottom[ c ] : baselineY;
        }
        if ( runStart >= 0 && ( !has || top != runTop || bottom != runBottom ) )
        {
            FillRect( CRect( m_plotRect.left + runStart, runTop, c - runStart, runBottom - runTop + 1 ), fill );
            runStart = -1;
        }
        if ( has && runStart < 0 )
        {
            runStart = c;
            runTop = top;
            runBottom = bottom;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CChartView::DrawSeriesLine( UInt32 seriesIndex, const CColour& colour )
{GUCEF_TRACE;

    const CChartSeries& series = m_series[ seriesIndex ];
    const bool logScale = !series.IsBand() && CChartAxis::SCALE_LOG == m_valueAxis.GetScale();
    const Int32 lineWidth = series.GetLineWidth();
    // lines that end far outside the plot are cut, so no driver draws long invisible lines
    const Float64 margin = (Float64) ( lineWidth + 2 );
    const Float64 left = (Float64) m_plotRect.left - margin;
    const Float64 top = (Float64) m_plotRect.top - margin;
    const Float64 right = (Float64) m_plotRect.Right() + margin;
    const Float64 bottom = (Float64) m_plotRect.Bottom() + margin;

    Int32 previousX = 0, previousY = 0;
    bool havePrevious = false;
    bool previousAlone = false;
    for ( UInt32 k=0; k<(UInt32)m_keep.size(); ++k )
    {
        const UInt32 p = m_keep[ k ];
        const Float64 value = series.GetValue( p );
        if ( !IsFinite( value ) || ( logScale && value <= 0.0 ) )
        {
            if ( havePrevious && previousAlone )
                FillRect( CRect( previousX - lineWidth / 2 - 1, previousY - lineWidth / 2 - 1, lineWidth + 2, lineWidth + 2 ), colour );
            havePrevious = false;
            continue;
        }
        const Int32 x = XToPixel( series.GetX( p ) );
        const Int32 y = SeriesValueToPixel( seriesIndex, value );
        if ( havePrevious )
        {
            if ( previousX >= left && previousX <= right && previousY >= top && previousY <= bottom &&
                 x >= left && x <= right && y >= top && y <= bottom )
            {
                DrawLine( previousX, previousY, x, y, colour, lineWidth );
            }
            else
            {
                Float64 x0 = previousX, y0 = previousY, x1 = x, y1 = y;
                if ( ClipLine( x0, y0, x1, y1, left, top, right, bottom ) )
                    DrawLine( RoundToInt( x0 ), RoundToInt( y0 ), RoundToInt( x1 ), RoundToInt( y1 ), colour, lineWidth );
            }
            previousAlone = false;
        }
        else
        {
            previousAlone = true;
        }
        previousX = x;
        previousY = y;
        havePrevious = true;
    }
    // a single point between gaps is shown as a dot
    if ( havePrevious && previousAlone )
        FillRect( CRect( previousX - lineWidth / 2 - 1, previousY - lineWidth / 2 - 1, lineWidth + 2, lineWidth + 2 ), colour );
}

/*-------------------------------------------------------------------------*/

void
CChartView::DrawBars( Float64 barSlot, bool band )
{GUCEF_TRACE;

    UInt32 groupCount = 0;
    GetBarGroup( 0, groupCount, band );
    if ( 0 == groupCount || !( barSlot > 0.0 ) )
        return;

    const Float64 span = m_xAxis.GetMax() - m_xAxis.GetMin();
    // merged bars stand in the slot of their group
    const Float64 slot = m_merging ? m_mergeSpan : barSlot;
    const Float64 slotPixels = span > 0.0 ? slot * (Float64) ( m_plotRect.width - 1 ) / span : (Float64) m_plotRect.width;
    const Float64 share = slotPixels / (Float64) groupCount;
    Int32 barWidth = (Int32) floor( share * BarFill );
    if ( barWidth < 1 )
        barWidth = 1;
    const bool logScale = !band && CChartAxis::SCALE_LOG == m_valueAxis.GetScale();

    for ( UInt32 group=0; group<groupCount; ++group )
    {
        PrepareStack( group, band );
        // the left edge of this group's share within the slot, relative to the centre of the slot
        const Float64 shareLeft = -slotPixels / 2.0 + share * (Float64) group + ( share - (Float64) barWidth ) / 2.0;
        for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
        {
            const CChartSeries& series = m_series[ i ];
            UInt32 ignored = 0;
            if ( !series.IsVisible() || CChartSeries::SERIESTYPE_BAR != series.GetType() || series.IsBand() != band || GetBarGroup( i, ignored, band ) != group )
                continue;
            const CColour colour = GetSeriesColour( i );
            const UInt32 last = CollectGroups( series, false );
            const Int64* x = series.GetXData();
            for ( UInt32 k=0; k<(UInt32)m_groupStarts.size(); ++k )
            {
                const UInt32 itemFirst = m_groupStarts[ k ];
                const UInt32 itemLast = k + 1 < (UInt32) m_groupStarts.size() ? m_groupStarts[ k+1 ] : last;
                const Float64 value = ItemValue( series, itemFirst, itemLast );
                if ( !IsFinite( value ) )
                    continue;
                SStackColumn key;
                key.x = GroupKeyX( x[ itemFirst ] );
                class CColumnOrder { public: static bool Less( const SStackColumn& a, const SStackColumn& b ) { return a.x < b.x; } };
                TStackColumnVector::iterator column = std::lower_bound( m_stack.begin(), m_stack.end(), key, &CColumnOrder::Less );
                if ( column == m_stack.end() || (*column).x != key.x )
                    continue;
                Float64& total = value >= 0.0 ? (*column).positive : (*column).negative;
                const Float64 base = total;
                total += value;

                // on a log scale a bar without a positive base starts below the values
                const Int32 baseY = ( logScale && base <= 0.0 ) ? ValueBottom() + 1 : SeriesValueToPixel( i, base );
                if ( logScale && total <= 0.0 )
                    continue;
                const Int32 topY = SeriesValueToPixel( i, total );
                // a bar covers the rows from its value up to its base, the row of the base excluded (it belongs to the axis or the segment below)
                Int32 top = topY < baseY ? topY : baseY + 1;
                Int32 height = topY < baseY ? baseY - topY : topY - baseY;
                // a segment on another one keeps a line of the surface between them
                if ( 0.0 != base && height > 2 )
                {
                    if ( value >= 0.0 )
                        height -= 1;
                    else
                    {
                        top += 1;
                        height -= 1;
                    }
                }
                if ( height <= 0 )
                    continue;
                UInt32 flags = 0;
                for ( UInt32 p=itemFirst; p<itemLast; ++p )
                    flags |= series.GetPointFlags( p );
                const Int32 centre = XToPixel( key.x );
                const Int32 left = centre + RoundToInt( shareLeft );
                FillRect( CRect( left, top, barWidth, height ), 0 != ( flags & CChartSeries::POINTFLAG_DIMMED ) ? Dimmed( colour ) : colour );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CChartView::DrawCandles( UInt32 seriesIndex, Float64 barSlot )
{GUCEF_TRACE;

    const CChartSeries& series = m_series[ seriesIndex ];
    if ( 0 == series.GetCount() || m_plotRect.width <= 0 )
        return;
    const Float64 span = m_xAxis.GetMax() - m_xAxis.GetMin();
    const Float64 slot = m_merging ? m_mergeSpan : ( barSlot > 0.0 ? barSlot : 1.0 );
    const Float64 slotPixels = span > 0.0 ? slot * (Float64) ( m_plotRect.width - 1 ) / span : (Float64) m_plotRect.width;
    // an odd body width keeps the wick in the middle
    Int32 bodyWidth = (Int32) floor( slotPixels * BarFill );
    if ( bodyWidth < 1 )
        bodyWidth = 1;
    if ( bodyWidth > 2 && 0 == bodyWidth % 2 )
        --bodyWidth;
    const bool logScale = !series.IsBand() && CChartAxis::SCALE_LOG == m_valueAxis.GetScale();
    const CColour riseColour = GetRiseColour( seriesIndex );
    const CColour fallColour = GetFallColour( seriesIndex );
    const CChartSeries::TCandleStyle style = series.GetCandleStyle();
    // an outline needs room inside it
    const bool hollowRise = series.IsHollowRise() && bodyWidth > 2;
    const Int32 floorY = series.IsBand() ? m_plotRect.Bottom() - 1 : ( logScale ? ValueBottom() : ValueToPixel( m_valueAxis.GetMin() ) );
    const Float64* open = series.GetOpenData();
    const Float64* high = series.GetHighData();
    const Float64* low = series.GetLowData();
    const Float64* close = series.GetValueData();
    const Int64* x = series.GetXData();

    const UInt32 last = CollectGroups( series, false );
    if ( m_groupStarts.empty() )
        return;
    // the close before the first group drawn: the direction of a candle with an equal open and close
    bool hasPrevious = false;
    Float64 previousClose = 0.0;
    for ( UInt32 p=m_groupStarts[ 0 ]; p>0; --p )
    {
        if ( IsFinite( close[ p-1 ] ) )
        {
            previousClose = close[ p-1 ];
            hasPrevious = true;
            break;
        }
    }

    for ( UInt32 k=0; k<(UInt32)m_groupStarts.size(); ++k )
    {
        const UInt32 itemFirst = m_groupStarts[ k ];
        const UInt32 itemLast = k + 1 < (UInt32) m_groupStarts.size() ? m_groupStarts[ k+1 ] : last;
        Float64 o = 0.0, h = 0.0, l = 0.0, c = 0.0;
        if ( !CChartDecimator::MergeOhlc( open, high, low, close, itemFirst, itemLast, o, h, l, c ) || !IsFinite( c ) )
            continue;
        const bool rising = c > o || ( c == o && !( hasPrevious && c < previousClose ) );
        previousClose = c;
        hasPrevious = true;
        if ( logScale && c <= 0.0 )
            continue;
        UInt32 flags = 0;
        for ( UInt32 p=itemFirst; p<itemLast; ++p )
            flags |= series.GetPointFlags( p );
        CColour colour = rising ? riseColour : fallColour;
        if ( 0 != ( flags & CChartSeries::POINTFLAG_DIMMED ) )
            colour = Dimmed( colour );

        const Int32 centre = XToPixel( GroupKeyX( x[ itemFirst ] ) );
        const Int32 left = centre - bodyWidth / 2;
        Int32 yHigh = SeriesValueToPixel( seriesIndex, h > c ? h : c );
        Int32 yLow = SeriesValueToPixel( seriesIndex, l < c ? l : c );
        if ( yHigh > yLow )
        {
            const Int32 swap = yHigh;
            yHigh = yLow;
            yLow = swap;
        }
        const Int32 yOpen = SeriesValueToPixel( seriesIndex, o );
        const Int32 yClose = SeriesValueToPixel( seriesIndex, c );

        if ( CChartSeries::CANDLESTYLE_OHLC == style )
        {
            const Int32 tick = bodyWidth / 2 >= 1 ? bodyWidth / 2 : 1;
            FillRect( CRect( centre, yHigh, 1, yLow - yHigh + 1 ), colour );
            FillRect( CRect( centre - tick, yOpen, tick, 1 ), colour );
            FillRect( CRect( centre + 1, yClose, tick, 1 ), colour );
            continue;
        }

        Int32 bodyTop = 0, bodyBottom = 0;
        if ( CChartSeries::CANDLESTYLE_COLUMN == style )
        {
            // from the bottom of the value range to the close
            bodyTop = yClose < floorY ? yClose : floorY;
            bodyBottom = floorY;
        }
        else
        {
            bodyTop = yOpen < yClose ? yOpen : yClose;
            bodyBottom = yOpen < yClose ? yClose : yOpen;
        }
        // the wick above and below the body only, so a translucent colour is not drawn twice
        if ( yHigh < bodyTop )
            FillRect( CRect( centre, yHigh, 1, bodyTop - yHigh ), colour );
        if ( yLow > bodyBottom )
            FillRect( CRect( centre, bodyBottom + 1, 1, yLow - bodyBottom ), colour );
        const CRect body( left, bodyTop, bodyWidth, bodyBottom - bodyTop + 1 );
        if ( rising && hollowRise && bodyBottom - bodyTop >= 2 )
            StrokeRect( body, colour, 1 );
        else
            FillRect( body, colour );
    }
}

/*-------------------------------------------------------------------------*/

bool
CChartView::GetLastShownValue( UInt32 seriesIndex, Float64& value ) const
{GUCEF_TRACE;

    const CChartSeries& series = m_series[ seriesIndex ];
    const UInt32 first = series.LowerBound( (Int64) floor( m_xAxis.GetMin() ) );
    UInt32 p = series.UpperBound( (Int64) floor( m_xAxis.GetMax() ) );
    while ( p > first )
    {
        --p;
        const Float64 candidate = series.GetValue( p );
        if ( IsFinite( candidate ) )
        {
            value = candidate;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CChartView::DrawLastValueLines( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
    {
        const CChartSeries& series = m_series[ i ];
        Float64 value = 0.0;
        if ( !series.IsVisible() || !series.HasLastValueTag() || !GetLastShownValue( i, value ) )
            continue;
        const Int32 y = SeriesValueToPixel( i, value );
        if ( y < m_plotRect.top || y > ( series.IsBand() ? m_plotRect.Bottom() - 1 : ValueBottom() ) )
            continue;
        CColour colour = GetSeriesColour( i );
        colour.a = LastValueLineAlpha;
        DrawLine( m_plotRect.left, y, m_plotRect.Right() - 1, y, colour, 1 );
    }
}

/*-------------------------------------------------------------------------*/

void
CChartView::DrawLastValueTags( Int32 width )
{GUCEF_TRACE;

    const bool right = m_look.valueAxisSide == "Right";
    const Int32 decimals = m_valueAxis.GetLabelDecimals();
    for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
    {
        const CChartSeries& series = m_series[ i ];
        Float64 value = 0.0;
        if ( !series.IsVisible() || !series.HasLastValueTag() || !GetLastShownValue( i, value ) )
            continue;
        Int32 y = SeriesValueToPixel( i, value );
        // a value outside the plot is shown at its edge
        if ( y < m_plotRect.top )
            y = m_plotRect.top;
        const Int32 lowest = series.IsBand() ? m_plotRect.Bottom() - 1 : ValueBottom();
        if ( y > lowest )
            y = lowest;
        m_tagText = m_valueAxis.FormatValue( value, decimals );
        const Int32 boxWidth = TextWidth( m_tagText ) + 6;
        const Int32 boxHeight = m_lineHeight + 2;
        Int32 left = right ? m_plotRect.Right() + 1 : m_plotRect.left - 1 - boxWidth;
        if ( left + boxWidth > width )
            left = width - boxWidth;
        if ( left < 0 )
            left = 0;
        DrawTag( CRect( left, y - boxHeight / 2, boxWidth, boxHeight ), m_tagText, GetSeriesColour( i ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CChartView::DrawDashedLine( Int32 x0, Int32 y0, Int32 x1, Int32 y1, const CColour& colour )
{GUCEF_TRACE;

    if ( y0 == y1 )
    {
        const Int32 from = x0 < x1 ? x0 : x1;
        const Int32 to = x0 < x1 ? x1 : x0;
        for ( Int32 x=from; x<=to; x+=DashLength+DashGap )
            FillRect( CRect( x, y0, x + DashLength - 1 <= to ? DashLength : to - x + 1, 1 ), colour );
        return;
    }
    const Int32 from = y0 < y1 ? y0 : y1;
    const Int32 to = y0 < y1 ? y1 : y0;
    for ( Int32 y=from; y<=to; y+=DashLength+DashGap )
        FillRect( CRect( x0, y, 1, y + DashLength - 1 <= to ? DashLength : to - y + 1 ), colour );
}

/*-------------------------------------------------------------------------*/

void
CChartView::DrawTag( const CRect& box, const CString& text, const CColour& colour )
{GUCEF_TRACE;

    FillRect( box, colour );
    DrawString( GetPropertyRef( EWidgetProperty_Font ), text, box.left + 3, box.top + 1, TextColourOn( colour ) );
}

/*-------------------------------------------------------------------------*/

void
CChartView::DrawCrosshair( void )
{GUCEF_TRACE;

    if ( !m_hasCrosshair || m_crosshairPoints.empty() )
        return;
    // while points merge the line is in the middle of the group
    const Int32 x = XToPixel( GroupKeyX( m_crosshairX ) );
    if ( x < m_plotRect.left || x >= m_plotRect.Right() )
        return;

    const CColour crosshairColour = GetColourProperty( EWidgetProperty_CrosshairColour );
    const bool tags = GetBoolProperty( EWidgetProperty_CrosshairTags );
    if ( tags )
        DrawDashedLine( x, m_plotRect.top, x, m_plotRect.Bottom() - 1, crosshairColour );
    else
        DrawLine( x, m_plotRect.top, x, m_plotRect.Bottom() - 1, crosshairColour, 1 );
    for ( UInt32 i=0; i<(UInt32)m_crosshairPoints.size(); ++i )
    {
        const TSeriesPoint& point = m_crosshairPoints[ i ];
        const CChartSeries::TSeriesType type = m_series[ point.seriesIndex ].GetType();
        if ( CChartSeries::SERIESTYPE_BAR == type || CChartSeries::SERIESTYPE_CANDLE == type )
            continue;
        const Int32 y = SeriesValueToPixel( point.seriesIndex, point.plotValue );
        FillRect( CRect( XToPixel( point.x ) - 2, y - 2, 5, 5 ), GetSeriesColour( point.seriesIndex ) );
    }

    const CString& font = GetPropertyRef( EWidgetProperty_Font );
    const Int32 lineHeight = m_lineHeight;
    if ( tags )
    {
        // the value of the first candle series, else of the first series outside the bands that is not a bar series
        const TSeriesPoint* main = GUCEF_NULL;
        for ( UInt32 i=0; i<(UInt32)m_crosshairPoints.size(); ++i )
        {
            const CChartSeries& series = m_series[ m_crosshairPoints[ i ].seriesIndex ];
            if ( series.IsBand() )
                continue;
            if ( CChartSeries::SERIESTYPE_CANDLE == series.GetType() )
            {
                main = &m_crosshairPoints[ i ];
                break;
            }
            if ( GUCEF_NULL == main && CChartSeries::SERIESTYPE_BAR != series.GetType() )
                main = &m_crosshairPoints[ i ];
        }
        const Int32 boxHeight = lineHeight + 2;
        if ( GUCEF_NULL != main )
        {
            const Int32 y = ValueToPixel( main->value );
            if ( y >= m_plotRect.top && y <= ValueBottom() )
            {
                DrawDashedLine( m_plotRect.left, y, m_plotRect.Right() - 1, y, crosshairColour );
                m_tagText = m_valueAxis.FormatValue( main->value, m_valueAxis.GetLabelDecimals() );
                const Int32 boxWidth = TextWidth( m_tagText ) + 6;
                Int32 left = m_look.valueAxisSide == "Right" ? m_plotRect.Right() + 1 : m_plotRect.left - 1 - boxWidth;
                if ( left + boxWidth > m_builtWidth )
                    left = m_builtWidth - boxWidth;
                if ( left < 0 )
                    left = 0;
                DrawTag( CRect( left, y - boxHeight / 2, boxWidth, boxHeight ), m_tagText, crosshairColour );
            }
        }
        // the x on the x axis; the first and the last x of a merged group
        const TSeriesPoint& first = GUCEF_NULL != main ? *main : m_crosshairPoints[ 0 ];
        const bool time = CChartAxis::AXISKIND_TIME == m_xAxis.GetKind();
        m_tagText = time ? CChartAxis::FormatUnixEpochMilliseconds( first.fromX ) : m_xAxis.FormatValue( (Float64) first.fromX, 0 );
        if ( first.toX != first.fromX )
        {
            m_tagText += " - ";
            m_tagText += time ? CChartAxis::FormatUnixEpochMilliseconds( first.toX ) : m_xAxis.FormatValue( (Float64) first.toX, 0 );
        }
        const Int32 boxWidth = TextWidth( m_tagText ) + 6;
        Int32 left = x - boxWidth / 2;
        if ( left + boxWidth > m_builtWidth )
            left = m_builtWidth - boxWidth;
        if ( left < 0 )
            left = 0;
        DrawTag( CRect( left, m_plotRect.Bottom() + 1, boxWidth, boxHeight ), m_tagText, crosshairColour );
    }

    // a hovered marker shows its own tooltip in place of this one
    if ( m_hoveredMarker >= 0 || !GetBoolProperty( EWidgetProperty_CrosshairTooltip ) )
        return;

    // the tooltip: the x, then a line per series; the lines keep their strings between moves
    const Int32 decimals = GetIntProperty( EWidgetProperty_Decimals ) >= 0 ? GetIntProperty( EWidgetProperty_Decimals ) : 2;
    m_tagText = CChartAxis::AXISKIND_TIME == m_xAxis.GetKind() ? CChartAxis::FormatUnixEpochMilliseconds( m_crosshairX ) : m_xAxis.FormatValue( (Float64) m_crosshairX, 0 );
    Int32 textWidth = TextWidth( m_tagText );
    const UInt32 lines = (UInt32) m_crosshairPoints.size();
    if ( m_tooltipTexts.size() < (size_t) lines )
        m_tooltipTexts.resize( lines );
    for ( UInt32 i=0; i<lines; ++i )
    {
        const TSeriesPoint& point = m_crosshairPoints[ i ];
        CString& text = m_tooltipTexts[ i ];
        text = m_series[ point.seriesIndex ].GetName();
        if ( CChartSeries::SERIESTYPE_CANDLE == m_series[ point.seriesIndex ].GetType() )
        {
            text += ": O ";
            text += m_valueAxis.FormatValue( point.open, decimals );
            text += " H ";
            text += m_valueAxis.FormatValue( point.high, decimals );
            text += " L ";
            text += m_valueAxis.FormatValue( point.low, decimals );
            text += " C ";
        }
        else
        {
            text += ": ";
        }
        text += m_valueAxis.FormatValue( point.value, decimals );
        Int32 width = SwatchSize + SwatchGap + TextWidth( text );
        if ( width > textWidth )
            textWidth = width;
    }
    const Int32 boxWidth = textWidth + 12;
    const Int32 boxHeight = (Int32) ( lines + 1 ) * ( lineHeight + 2 ) + 8;
    Int32 boxLeft = x + 12;
    if ( boxLeft + boxWidth > m_plotRect.Right() )
        boxLeft = x - 12 - boxWidth;
    if ( boxLeft < 0 )
        boxLeft = 0;
    Int32 boxTop = m_plotRect.top + 4;
    CRect box( boxLeft, boxTop, boxWidth, boxHeight );
    FillRect( box, GetColourProperty( EWidgetProperty_TooltipColour ) );
    StrokeRect( box, GetColourProperty( EWidgetProperty_AxisColour ), 1 );
    const CColour textColour = GetColourProperty( EWidgetProperty_TextColour );
    Int32 y = boxTop + 4;
    DrawString( font, m_tagText, boxLeft + 6, y, textColour );
    for ( UInt32 i=0; i<lines; ++i )
    {
        y += lineHeight + 2;
        FillRect( CRect( boxLeft + 6, y + ( lineHeight - SwatchSize ) / 2, SwatchSize, SwatchSize ), GetSeriesColour( m_crosshairPoints[ i ].seriesIndex ) );
        DrawString( font, m_tooltipTexts[ i ], boxLeft + 6 + SwatchSize + SwatchGap, y, textColour );
    }
}

/*-------------------------------------------------------------------------*/

void
CChartView::DrawOverlay( void )
{GUCEF_TRACE;

    // the crosshair follows the data: its points are looked up again for the current data
    if ( m_hasCrosshair )
        GetNearestPoints( m_crosshairX, m_crosshairPoints );
    DrawCrosshair();

    // the selected marker: a ring, and its tooltip while the keys are on the chart and the pointer is on no marker
    if ( m_selectedMarker >= 0 && m_selectedMarker < (Int32) m_markerRects.size() && !m_markerRects[ (size_t) m_selectedMarker ].IsEmpty() )
    {
        const CRect& shape = m_markerRects[ (size_t) m_selectedMarker ];
        StrokeRect( CRect( shape.left - 3, shape.top - 3, shape.width + 6, shape.height + 6 ), GetColourProperty( EWidgetProperty_SelectionColour ), 2 );
        if ( m_focused && m_hoveredMarker < 0 )
            DrawMarkerTooltip( (UInt32) m_selectedMarker );
    }
    if ( m_hoveredMarker >= 0 && m_hoveredMarker < (Int32) m_markerRects.size() && !m_markerRects[ (size_t) m_hoveredMarker ].IsEmpty() )
        DrawMarkerTooltip( (UInt32) m_hoveredMarker );
}

/*-------------------------------------------------------------------------*/

void
CChartView::RebuildOverlay( void )
{GUCEF_TRACE;

    m_overlayDirty = false;
    ++m_overlayRevision;
    BeginOverlay();
    if ( !m_showingEmpty && m_builtWidth > 0 && m_builtHeight > 0 )
        DrawOverlay();
    CommitOverlay();
}

/*-------------------------------------------------------------------------*/

void
CChartView::Rebuild( Int32 width, Int32 height )
{GUCEF_TRACE;

    m_dirty = false;
    m_overlayDirty = false;
    ++m_plotRevision;
    ++m_overlayRevision;
    m_builtWidth = width;
    m_builtHeight = height;
    m_builtSeriesRevision = SeriesRevisionSum();
    CaptureLook();
    ApplyProperties();
    m_lineHeight = LineHeight();
    m_merging = false;
    m_mergeSpan = 0.0;
    m_bandMax = 0.0;

    Clear();
    if ( width <= 0 || height <= 0 )
    {
        m_plotRect = CRect();
        m_valueHeight = 0;
        m_markerRects.assign( m_markers.size(), CRect() );
        m_markerOrder.clear();
        Commit();
        DropHiddenSelection();
        return;
    }

    const Int32 lineHeight = m_lineHeight;
    const CString& font = GetPropertyRef( EWidgetProperty_Font );
    const CColour textColour = GetColourProperty( EWidgetProperty_TextColour );
    const CColour axisTextColour = GetColourProperty( EWidgetProperty_AxisTextColour );
    const CColour axisColour = GetColourProperty( EWidgetProperty_AxisColour );
    const CColour gridColour = GetColourProperty( EWidgetProperty_GridColour );
    const CString& title = GetPropertyRef( EWidgetProperty_Title );
    const bool rightAxis = m_look.valueAxisSide == "Right";

    // the bands from the outside in: padding, title, legend, x labels, value labels
    Int32 top = Padding;
    const Int32 titleTop = top;
    if ( !title.IsNULLOrEmpty() )
        top += lineHeight + 4;
    const Int32 legendHeight = LegendHeight( width );
    const bool legendAtBottom = GetPropertyRef( EWidgetProperty_LegendPosition ) == "Bottom";
    const Int32 legendTop = legendAtBottom ? height - Padding - legendHeight : top;
    if ( legendHeight > 0 && !legendAtBottom )
        top += legendHeight + 4;
    Int32 bottom = height - Padding - lineHeight - LabelGap;
    if ( legendHeight > 0 && legendAtBottom )
        bottom -= legendHeight + 4;

    // the x range first: the value range depends on the points in it
    Float64 minX = 0.0, maxX = 1.0;
    Float64 barSlot = 0.0;
    const bool hasData = GetDataXRange( minX, maxX, barSlot );
    if ( !hasData )
    {
        minX = 0.0;
        maxX = CChartAxis::AXISKIND_TIME == m_xAxis.GetKind() ? (Float64) MsPerDay : 1.0;
    }
    m_barSlot = barSlot;
    if ( hasData && m_hasXView && m_xAxis.IsAutoRange() )
    {
        // the view with half a slot around the bars and candles at its ends, inside the data
        Int64 from = m_xViewFrom, to = m_xViewTo;
        ClampXView( from, to );
        Float64 viewLow = (Float64) from - barSlot / 2.0;
        Float64 viewHigh = (Float64) to + barSlot / 2.0;
        if ( viewLow < minX )
            viewLow = minX;
        if ( viewHigh > maxX )
            viewHigh = maxX;
        if ( viewHigh > viewLow )
        {
            minX = viewLow;
            maxX = viewHigh;
        }
    }
    Float64 rangeLowX = m_xAxis.IsAutoRange() ? minX : m_xAxis.GetMin();
    Float64 rangeHighX = m_xAxis.IsAutoRange() ? maxX : m_xAxis.GetMax();
    if ( !m_xAxis.IsAutoRange() )
    {
        // the fixed range: compute once so GetMin()/GetMax() hold it
        m_xAxis.Compute( minX, maxX, 2 );
        rangeLowX = m_xAxis.GetMin();
        rangeHighX = m_xAxis.GetMax();
    }

    Int32 plotHeight = bottom - top;
    if ( plotHeight < 1 )
        plotHeight = 1;
    // reserved bands: the value axis above the tallest one and a gap
    Float64 bandFraction = 0.0;
    for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
        if ( m_series[ i ].IsVisible() && m_series[ i ].GetCount() > 0 && m_series[ i ].GetBandFraction() > bandFraction )
            bandFraction = m_series[ i ].GetBandFraction();
    m_valueHeight = plotHeight;
    const bool reserved = m_reserveBands && bandFraction > 0.0;
    if ( reserved )
    {
        m_valueHeight = plotHeight - RoundToInt( bandFraction * (Float64) ( plotHeight - 1 ) ) - BandGap;
        if ( m_valueHeight < 2 )
            m_valueHeight = plotHeight > 1 ? 2 : 1;
    }

    // value ticks at least 2.5 lines apart
    UInt32 valueTicks = (UInt32) ( (Float64) m_valueHeight / ( (Float64) lineHeight * 2.5 ) );
    if ( valueTicks < 2 )
        valueTicks = 2;
    if ( valueTicks > 12 )
        valueTicks = 12;

    // the layout: the value range, the width of its labels, the plot and the x ticks. Candles narrower than the minimum
    // merge into groups, which changes the totals of the bars: then it is laid out once more
    const bool candles = HasCandleSeries();
    bool mainBars = false;
    for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
        if ( m_series[ i ].IsVisible() && !m_series[ i ].IsBand() && CChartSeries::SERIESTYPE_BAR == m_series[ i ].GetType() )
            mainBars = true;
    for ( UInt32 pass=0; pass<2; ++pass )
    {
        Float64 minValue = 0.0, maxValue = 1.0;
        if ( !GetDataValueRange( rangeLowX, rangeHighX, minValue, maxValue ) )
        {
            minValue = CChartAxis::SCALE_LOG == m_valueAxis.GetScale() ? 1.0 : 0.0;
            maxValue = CChartAxis::SCALE_LOG == m_valueAxis.GetScale() ? 10.0 : 1.0;
        }
        m_valueAxis.Compute( minValue, maxValue, valueTicks );
        Int32 labelWidth = 0;
        const CChartAxis::TTickVector& ticks = m_valueAxis.GetTicks();
        for ( UInt32 i=0; i<(UInt32)ticks.size(); ++i )
        {
            Int32 w = TextWidth( ticks[ i ].label );
            if ( w > labelWidth )
                labelWidth = w;
        }
        // the last value tags fit in the column of the labels
        for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
        {
            const CChartSeries& series = m_series[ i ];
            if ( !series.IsVisible() || !series.HasLastValueTag() )
                continue;
            const UInt32 lastIndex = series.UpperBound( (Int64) floor( rangeHighX ) );
            if ( 0 == lastIndex )
                continue;
            const Int32 w = TextWidth( m_valueAxis.FormatValue( series.GetValue( lastIndex - 1 ), m_valueAxis.GetLabelDecimals() ) ) + 6 - LabelGap;
            if ( w > labelWidth )
                labelWidth = w;
        }
        const Int32 left = rightAxis ? Padding : Padding + labelWidth + LabelGap;
        const Int32 right = rightAxis ? width - Padding - labelWidth - LabelGap : width - Padding;
        m_plotRect = CRect( left, top, right - left > 1 ? right - left : 1, plotHeight );

        // x ticks at least the widest label plus 16 pixels apart: estimate, then measure and fit
        Int32 xLabelWidth = TextWidth( CChartAxis::AXISKIND_TIME == m_xAxis.GetKind() ? "Mar 2024" : "0000" );
        for ( UInt32 attempt=0; attempt<3; ++attempt )
        {
            UInt32 xTicks = (UInt32) ( m_plotRect.width / ( xLabelWidth + 16 ) );
            if ( xTicks < 2 )
                xTicks = 2;
            m_xAxis.Compute( minX, maxX, xTicks );
            Int32 widest = 0;
            const CChartAxis::TTickVector& xTicksList = m_xAxis.GetTicks();
            for ( UInt32 i=0; i<(UInt32)xTicksList.size(); ++i )
            {
                Int32 w = TextWidth( xTicksList[ i ].label );
                if ( w > widest )
                    widest = w;
            }
            if ( widest <= xLabelWidth || xTicksList.size() <= 2 )
                break;
            xLabelWidth = widest;
        }

        if ( 0 != pass || !candles || !( barSlot > 0.0 ) || m_plotRect.width < 2 )
            break;
        const Float64 span = m_xAxis.GetMax() - m_xAxis.GetMin();
        if ( !( span > 0.0 ) || barSlot * (Float64) ( m_plotRect.width - 1 ) / span >= (Float64) CChartDecimator::MinCandlePixels )
            break;
        // groups of a fixed span of x from the first x of the candles: they stay the same while the view pans
        Int64 candleFrom = 0, candleTo = 0;
        GetDataXExtent( candleFrom, candleTo, true );
        m_merging = true;
        m_mergeOrigin = (Float64) candleFrom;
        m_mergeSpan = (Float64) CChartDecimator::MinCandlePixels * span / (Float64) ( m_plotRect.width - 1 );
        if ( !mainBars )
            break;
    }
    m_bandMax = ComputeBandMax( rangeLowX, rangeHighX );
    const CChartAxis::TTickVector& valueTickList = m_valueAxis.GetTicks();

    // nothing to show: the text of the empty state in the middle of the plot, no axes and no ticks that would mean nothing
    m_showingEmpty = !hasData && m_markers.empty();
    if ( m_showingEmpty )
    {
        m_markerRects.assign( m_markers.size(), CRect() );
        m_markerOrder.clear();
        m_crosshairPoints.clear();
        const CString& emptyText = GetPropertyRef( EWidgetProperty_EmptyText );
        if ( !emptyText.IsNULLOrEmpty() )
        {
            const Int32 textWidth = TextWidth( emptyText );
            Int32 textLeft = m_plotRect.left + ( m_plotRect.width - textWidth ) / 2;
            if ( textLeft < Padding )
                textLeft = Padding;
            DrawString( font, emptyText, textLeft, m_plotRect.top + ( m_plotRect.height - lineHeight ) / 2, axisTextColour );
        }
        if ( legendHeight > 0 )
            DrawLegend( legendTop, width );
        if ( !title.IsNULLOrEmpty() )
            DrawString( font, title, Padding, titleTop, textColour );
        m_focused = HasFocus();
        if ( m_focused )
            StrokeRect( CRect( m_plotRect.left - 1, m_plotRect.top - 1, m_plotRect.width + 2, m_plotRect.height + 2 ), GetColourProperty( EWidgetProperty_SelectionColour ), 1 );
        Commit();
        DropHiddenSelection();
        return;
    }

    // grid lines at the value ticks; a line between the values and reserved bands
    const Int32 valueBottom = ValueBottom();
    for ( UInt32 i=0; i<(UInt32)valueTickList.size(); ++i )
    {
        Int32 y = ValueToPixel( valueTickList[ i ].value );
        if ( y >= m_plotRect.top && y <= valueBottom && y < m_plotRect.Bottom() )
            DrawLine( m_plotRect.left, y, m_plotRect.Right() - 1, y, gridColour, 1 );
    }
    if ( reserved )
        DrawLine( m_plotRect.left, valueBottom + BandGap / 2, m_plotRect.Right() - 1, valueBottom + BandGap / 2, gridColour, 1 );

    // the marks, inside the plot: the series in bands first, behind the others
    PushClip( m_plotRect );
    const bool logScale = CChartAxis::SCALE_LOG == m_valueAxis.GetScale();
    const Int32 plotBottom = m_plotRect.Bottom() - 1;
    Int32 baselineY = valueBottom;
    if ( !logScale && m_valueAxis.GetMin() <= 0.0 && m_valueAxis.GetMax() >= 0.0 )
        baselineY = ValueToPixel( 0.0 );
    else
    if ( !logScale && m_valueAxis.GetMin() > 0.0 )
        baselineY = valueBottom;
    else
    if ( !logScale )
        baselineY = m_plotRect.top;
    for ( UInt32 layer=0; layer<2; ++layer )
    {
        const bool band = 0 == layer;
        for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
        {
            const CChartSeries& series = m_series[ i ];
            if ( series.IsVisible() && series.IsBand() == band && CChartSeries::SERIESTYPE_AREA == series.GetType() )
            {
                CollectDrawnPoints( series );
                DrawSeriesArea( i, GetSeriesColour( i ), band ? plotBottom : baselineY );
            }
        }
        DrawBars( barSlot, band );
        for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
        {
            const CChartSeries& series = m_series[ i ];
            if ( series.IsVisible() && series.IsBand() == band && CChartSeries::SERIESTYPE_CANDLE == series.GetType() )
                DrawCandles( i, barSlot );
        }
        for ( UInt32 i=0; i<(UInt32)m_series.size(); ++i )
        {
            const CChartSeries& series = m_series[ i ];
            if ( series.IsVisible() && series.IsBand() == band && CChartSeries::SERIESTYPE_BAR != series.GetType() && CChartSeries::SERIESTYPE_CANDLE != series.GetType() )
            {
                CollectDrawnPoints( series );
                DrawSeriesLine( i, GetSeriesColour( i ) );
            }
        }
    }
    DrawLastValueLines();
    DrawSelectedRange();
    DrawMarkers();
    PopClip();

    // the axes: the bottom line, the line at 0 when it is inside, tick marks and labels
    DrawLine( m_plotRect.left, plotBottom, m_plotRect.Right() - 1, plotBottom, axisColour, 1 );
    if ( baselineY != plotBottom && baselineY > m_plotRect.top && baselineY < plotBottom )
        DrawLine( m_plotRect.left, baselineY, m_plotRect.Right() - 1, baselineY, axisColour, 1 );
    for ( UInt32 i=0; i<(UInt32)valueTickList.size(); ++i )
    {
        Int32 y = ValueToPixel( valueTickList[ i ].value );
        if ( y < m_plotRect.top - 1 || y > valueBottom + 1 )
            continue;
        Int32 w = TextWidth( valueTickList[ i ].label );
        const Int32 labelLeft = rightAxis ? m_plotRect.Right() + LabelGap : m_plotRect.left - LabelGap - w;
        DrawString( font, valueTickList[ i ].label, labelLeft, y - lineHeight / 2, axisTextColour );
    }
    const CChartAxis::TTickVector& xTickList = m_xAxis.GetTicks();
    for ( UInt32 i=0; i<(UInt32)xTickList.size(); ++i )
    {
        Int32 x = XToPixel( (Int64) xTickList[ i ].value );
        if ( x < m_plotRect.left || x >= m_plotRect.Right() )
            continue;
        DrawLine( x, plotBottom + 1, x, plotBottom + 4, axisColour, 1 );
        Int32 w = TextWidth( xTickList[ i ].label );
        Int32 labelLeft = x - w / 2;
        if ( labelLeft + w > width - 1 )
            labelLeft = width - 1 - w;
        if ( labelLeft < 0 )
            labelLeft = 0;
        DrawString( font, xTickList[ i ].label, labelLeft, plotBottom + LabelGap, axisTextColour );
    }
    DrawLastValueTags( width );

    if ( legendHeight > 0 )
        DrawLegend( legendTop, width );
    if ( !title.IsNULLOrEmpty() )
        DrawString( font, title, Padding, titleTop, textColour );

    // the keyboard focus: a frame around the plot
    m_focused = HasFocus();
    if ( m_focused )
        StrokeRect( CRect( m_plotRect.left - 1, m_plotRect.top - 1, m_plotRect.width + 2, m_plotRect.height + 2 ), GetColourProperty( EWidgetProperty_SelectionColour ), 1 );

    // the crosshair, the ring of the selected marker and the tooltips are the overlay, handed over with the plot
    BeginOverlay();
    DrawOverlay();
    Commit();
    // after the drawing, so an observer that changes the chart starts a new one
    DropHiddenSelection();
}

/*-------------------------------------------------------------------------*/

UInt32
CChartView::AddMarker( const CChartMarker& marker )
{GUCEF_TRACE;

    m_markers.push_back( marker );
    m_markerRects.push_back( CRect() );
    m_markerOrder.clear();
    Invalidate();
    return (UInt32) m_markers.size() - 1;
}

/*-------------------------------------------------------------------------*/

void
CChartView::SetMarkers( const TMarkerVector& markers )
{GUCEF_TRACE;

    const CString selectedId = m_selectedMarker >= 0 ? m_markers[ (size_t) m_selectedMarker ].GetId() : CString::Empty;
    const Int32 previous = m_selectedMarker;
    m_markers = markers;
    m_markerRects.assign( m_markers.size(), CRect() );
    m_markerOrder.clear();
    m_hoveredMarker = -1;
    m_selectedMarker = selectedId.IsNULLOrEmpty() ? -1 : FindMarker( selectedId );
    Invalidate();
    if ( previous != m_selectedMarker || ( previous >= 0 && m_selectedMarker < 0 ) )
        NotifyObservers( MarkerSelectionChangedEvent );
}

/*-------------------------------------------------------------------------*/

UInt32
CChartView::GetMarkerCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_markers.size();
}

/*-------------------------------------------------------------------------*/

const CChartMarker*
CChartView::GetMarker( UInt32 index ) const
{GUCEF_TRACE;

    return index < (UInt32) m_markers.size() ? &m_markers[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Int32
CChartView::FindMarker( const CString& id ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)m_markers.size(); ++i )
        if ( m_markers[ i ].GetId() == id )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::RemoveMarker( UInt32 index )
{GUCEF_TRACE;

    if ( index >= (UInt32) m_markers.size() )
        return false;
    m_markers.erase( m_markers.begin() + index );
    m_markerRects.erase( m_markerRects.begin() + index );
    m_markerOrder.clear();
    if ( m_hoveredMarker == (Int32) index )
        m_hoveredMarker = -1;
    else
    if ( m_hoveredMarker > (Int32) index )
        --m_hoveredMarker;
    bool selectionChanged = false;
    if ( m_selectedMarker == (Int32) index )
    {
        m_selectedMarker = -1;
        selectionChanged = true;
    }
    else
    if ( m_selectedMarker > (Int32) index )
        --m_selectedMarker;
    Invalidate();
    if ( selectionChanged )
        NotifyObservers( MarkerSelectionChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CChartView::RemoveAllMarkers( void )
{GUCEF_TRACE;

    const bool selectionChanged = m_selectedMarker >= 0;
    m_markers.clear();
    m_markerRects.clear();
    m_markerOrder.clear();
    m_selectedMarker = -1;
    m_hoveredMarker = -1;
    Invalidate();
    if ( selectionChanged )
        NotifyObservers( MarkerSelectionChangedEvent );
}

/*-------------------------------------------------------------------------*/

void
CChartView::SetMarkerStyle( const CString& styleClass, CChartMarker::TShape shape, const CColour& colour )
{GUCEF_TRACE;

    SMarkerStyle style;
    style.shape = shape;
    style.colour = colour;
    m_markerStyles[ styleClass ] = style;
    Invalidate();
}

/*-------------------------------------------------------------------------*/

bool
CChartView::GetMarkerStyle( const CString& styleClass, CChartMarker::TShape& shape, CColour& colour ) const
{GUCEF_TRACE;

    TMarkerStyleMap::const_iterator i = m_markerStyles.find( styleClass );
    if ( i == m_markerStyles.end() )
        return false;
    shape = (*i).second.shape;
    colour = (*i).second.colour;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CChartView::RemoveMarkerStyle( const CString& styleClass )
{GUCEF_TRACE;

    if ( 0 < m_markerStyles.erase( styleClass ) )
        Invalidate();
}

/*-------------------------------------------------------------------------*/

void
CChartView::SetMarkerLayerVisible( const CString& layer, bool visible )
{GUCEF_TRACE;

    if ( visible == IsMarkerLayerVisible( layer ) )
        return;
    if ( visible )
        m_hiddenMarkerLayers.erase( layer );
    else
        m_hiddenMarkerLayers.insert( layer );
    Invalidate();
    // what is hidden cannot stay selected; the geometry follows at the next rebuild
    if ( !visible )
    {
        if ( m_hoveredMarker >= 0 && m_markers[ (size_t) m_hoveredMarker ].GetLayer() == layer )
            m_hoveredMarker = -1;
        if ( m_selectedMarker >= 0 && m_markers[ (size_t) m_selectedMarker ].GetLayer() == layer )
        {
            m_selectedMarker = -1;
            NotifyObservers( MarkerSelectionChangedEvent );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CChartView::IsMarkerLayerVisible( const CString& layer ) const
{GUCEF_TRACE;

    return m_hiddenMarkerLayers.end() == m_hiddenMarkerLayers.find( layer );
}

/*-------------------------------------------------------------------------*/

CChartMarker::TShape
CChartView::GetMarkerShape( UInt32 index ) const
{GUCEF_TRACE;

    if ( index >= (UInt32) m_markers.size() )
        return CChartMarker::SHAPE_DIAMOND;
    const CChartMarker& marker = m_markers[ index ];
    if ( CChartMarker::SHAPE_DEFAULT != marker.GetShape() )
        return marker.GetShape();
    TMarkerStyleMap::const_iterator i = m_markerStyles.find( marker.GetStyleClass() );
    if ( i != m_markerStyles.end() && CChartMarker::SHAPE_DEFAULT != (*i).second.shape )
        return (*i).second.shape;
    return CChartMarker::SHAPE_DIAMOND;
}

/*-------------------------------------------------------------------------*/

CColour
CChartView::GetMarkerColour( UInt32 index ) const
{GUCEF_TRACE;

    if ( index < (UInt32) m_markers.size() )
    {
        const CChartMarker& marker = m_markers[ index ];
        if ( marker.HasColour() )
            return marker.GetColour();
        TMarkerStyleMap::const_iterator i = m_markerStyles.find( marker.GetStyleClass() );
        if ( i != m_markerStyles.end() )
            return (*i).second.colour;
    }
    return GetColourProperty( EWidgetProperty_EmphasisColour );
}

/*-------------------------------------------------------------------------*/

bool
CChartView::IsMarkerShown( UInt32 index ) const
{GUCEF_TRACE;

    return index < (UInt32) m_markerRects.size() && !m_markerRects[ index ].IsEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CChartView::GetMarkerRect( UInt32 index, CRect& rect ) const
{GUCEF_TRACE;

    if ( !IsMarkerShown( index ) )
        return false;
    rect = m_markerRects[ index ];
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CChartView::HitTestMarker( Int32 localX, Int32 localY ) const
{GUCEF_TRACE;

    Int32 best = -1;
    Int64 bestDistance = 0;
    for ( UInt32 i=0; i<(UInt32)m_markerRects.size(); ++i )
    {
        const CRect& rect = m_markerRects[ i ];
        if ( rect.IsEmpty() )
            continue;
        if ( localX < rect.left - MarkerHitSlop || localX >= rect.Right() + MarkerHitSlop ||
             localY < rect.top - MarkerHitSlop || localY >= rect.Bottom() + MarkerHitSlop )
            continue;
        // the nearest centre wins, the later marker (drawn on top) on a tie
        const Int64 dx = (Int64) localX - (Int64) ( rect.left + rect.width / 2 );
        const Int64 dy = (Int64) localY - (Int64) ( rect.top + rect.height / 2 );
        const Int64 distance = dx * dx + dy * dy;
        if ( best < 0 || distance <= bestDistance )
        {
            best = (Int32) i;
            bestDistance = distance;
        }
    }
    return best;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::SelectMarker( Int32 index )
{GUCEF_TRACE;

    if ( index >= 0 )
    {
        EnsureBuilt();
        if ( !IsMarkerShown( (UInt32) index ) )
            return false;
    }
    else
    {
        index = -1;
    }
    if ( index == m_selectedMarker )
        return true;
    m_selectedMarker = index;
    InvalidateOverlay();
    NotifyObservers( MarkerSelectionChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::SelectMarkerById( const CString& id )
{GUCEF_TRACE;

    const Int32 index = FindMarker( id );
    return index >= 0 && SelectMarker( index );
}

/*-------------------------------------------------------------------------*/

Int32
CChartView::GetSelectedMarker( void ) const
{GUCEF_TRACE;

    return m_selectedMarker;
}

/*-------------------------------------------------------------------------*/

void
CChartView::OrderShownMarkers( void )
{GUCEF_TRACE;

    m_markerOrder.clear();
    for ( UInt32 i=0; i<(UInt32)m_markerRects.size(); ++i )
        if ( !m_markerRects[ i ].IsEmpty() )
            m_markerOrder.push_back( i );
    // by x, then by index: a stable insertion sort, the list is short and mostly in order already
    for ( size_t i=1; i<m_markerOrder.size(); ++i )
    {
        const UInt32 index = m_markerOrder[ i ];
        const Int64 x = m_markers[ index ].GetX();
        size_t j = i;
        while ( j > 0 && m_markers[ m_markerOrder[ j-1 ] ].GetX() > x )
        {
            m_markerOrder[ j ] = m_markerOrder[ j-1 ];
            --j;
        }
        m_markerOrder[ j ] = index;
    }
}

/*-------------------------------------------------------------------------*/

bool
CChartView::SelectNextMarker( bool forward )
{GUCEF_TRACE;

    EnsureBuilt();
    if ( m_markerOrder.empty() )
        return false;
    Int32 place = -1;
    for ( size_t i=0; i<m_markerOrder.size(); ++i )
        if ( (Int32) m_markerOrder[ i ] == m_selectedMarker )
            place = (Int32) i;
    if ( place < 0 )
        return SelectFirstMarker( forward );
    const Int32 next = place + ( forward ? 1 : -1 );
    if ( next < 0 || next >= (Int32) m_markerOrder.size() )
        return false;
    return SelectMarker( (Int32) m_markerOrder[ (size_t) next ] );
}

/*-------------------------------------------------------------------------*/

bool
CChartView::SelectFirstMarker( bool first )
{GUCEF_TRACE;

    EnsureBuilt();
    if ( m_markerOrder.empty() )
        return false;
    return SelectMarker( (Int32) ( first ? m_markerOrder.front() : m_markerOrder.back() ) );
}

/*-------------------------------------------------------------------------*/

bool
CChartView::ActivateMarker( UInt32 index )
{GUCEF_TRACE;

    if ( !SelectMarker( (Int32) index ) )
        return false;
    CItemEventData eventData;
    eventData.index = (Int32) index;
    eventData.item = m_markers[ index ].GetId();
    if ( !DispatchEvent( MarkerActivatedEvent, eventData ) )
        OnDefaultAction( MarkerActivatedEvent, eventData );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CChartView::GetHoveredMarker( void ) const
{GUCEF_TRACE;

    return m_hoveredMarker;
}

/*-------------------------------------------------------------------------*/

void
CChartView::SetHoveredMarker( Int32 index )
{GUCEF_TRACE;

    if ( index == m_hoveredMarker )
        return;
    m_hoveredMarker = index;
    InvalidateOverlay();
}

/*-------------------------------------------------------------------------*/

Int32
CChartView::ClampToPlot( Int32 localX ) const
{GUCEF_TRACE;

    if ( localX < m_plotRect.left )
        return m_plotRect.left;
    if ( localX >= m_plotRect.Right() )
        return m_plotRect.Right() - 1;
    return localX;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::CancelRangeDrag( void )
{GUCEF_TRACE;

    if ( !m_rangePressed )
        return false;
    const bool dragged = m_rangeDragging;
    m_rangePressed = false;
    m_rangeDragging = false;
    if ( dragged )
        Invalidate();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::GetSelectedRange( Int64& fromX, Int64& toX ) const
{GUCEF_TRACE;

    if ( m_rangeDragging )
    {
        const Int32 low = m_rangeAnchorPixel < m_rangeCurrentPixel ? m_rangeAnchorPixel : m_rangeCurrentPixel;
        const Int32 high = m_rangeAnchorPixel < m_rangeCurrentPixel ? m_rangeCurrentPixel : m_rangeAnchorPixel;
        fromX = PixelToX( low );
        toX = PixelToX( high );
        return true;
    }
    if ( !m_hasSelectedRange )
        return false;
    fromX = m_selectedRangeFrom;
    toX = m_selectedRangeTo;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::IsSelectingRange( void ) const
{GUCEF_TRACE;

    return m_rangeDragging;
}

/*-------------------------------------------------------------------------*/

bool
CChartView::SelectRange( Int64 fromX, Int64 toX )
{GUCEF_TRACE;

    if ( fromX == toX )
        return false;
    CancelRangeDrag();
    m_hasSelectedRange = true;
    m_selectedRangeFrom = fromX < toX ? fromX : toX;
    m_selectedRangeTo = fromX < toX ? toX : fromX;
    Invalidate();
    NotifyObservers( RangeSelectedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CChartView::ClearSelectedRange( void )
{GUCEF_TRACE;

    const bool shown = m_hasSelectedRange || m_rangeDragging;
    CancelRangeDrag();
    m_hasSelectedRange = false;
    if ( shown )
        Invalidate();
}

/*-------------------------------------------------------------------------*/

void
CChartView::DrawSelectedRange( void )
{GUCEF_TRACE;

    Int32 left = 0, right = 0;
    if ( m_rangeDragging )
    {
        left = m_rangeAnchorPixel < m_rangeCurrentPixel ? m_rangeAnchorPixel : m_rangeCurrentPixel;
        right = m_rangeAnchorPixel < m_rangeCurrentPixel ? m_rangeCurrentPixel : m_rangeAnchorPixel;
    }
    else
    if ( m_hasSelectedRange )
    {
        // the chosen range in the x range of this rebuild; nothing when it lies outside
        if ( (Float64) m_selectedRangeTo < m_xAxis.GetMin() || (Float64) m_selectedRangeFrom > m_xAxis.GetMax() )
            return;
        left = ClampToPlot( XToPixel( m_selectedRangeFrom ) );
        right = ClampToPlot( XToPixel( m_selectedRangeTo ) );
    }
    else
    {
        return;
    }
    CColour band = GetColourProperty( EWidgetProperty_SelectionColour );
    const CColour edge = band;
    band.a = RangeBandAlpha;
    FillRect( CRect( left, m_plotRect.top, right - left + 1, m_plotRect.height ), band );
    DrawLine( left, m_plotRect.top, left, m_plotRect.Bottom() - 1, edge, 1 );
    DrawLine( right, m_plotRect.top, right, m_plotRect.Bottom() - 1, edge, 1 );
}

/*-------------------------------------------------------------------------*/

void
CChartView::EnsureBuilt( void )
{GUCEF_TRACE;

    const CRect& rect = GetRect();
    if ( !rect.IsEmpty() && ( IsPlotDirty() || rect.width != m_builtWidth || rect.height != m_builtHeight ) )
        Rebuild( rect.width, rect.height );
}

/*-------------------------------------------------------------------------*/

void
CChartView::DropHiddenSelection( void )
{GUCEF_TRACE;

    if ( m_hoveredMarker >= 0 && !IsMarkerShown( (UInt32) m_hoveredMarker ) )
        m_hoveredMarker = -1;
    if ( m_selectedMarker >= 0 && !IsMarkerShown( (UInt32) m_selectedMarker ) )
    {
        m_selectedMarker = -1;
        NotifyObservers( MarkerSelectionChangedEvent );
    }
}

/*-------------------------------------------------------------------------*/

void
CChartView::DrawMarkerShape( CChartMarker::TShape shape, Int32 left, Int32 top, Int32 size, const CColour& colour )
{GUCEF_TRACE;

    // one fill rectangle per row, so every driver draws the same pixels
    const Int32 half = size / 2;
    switch ( shape )
    {
        case CChartMarker::SHAPE_SQUARE:
        {
            FillRect( CRect( left, top, size, size ), colour );
            break;
        }
        case CChartMarker::SHAPE_TRIANGLE_UP:
        case CChartMarker::SHAPE_TRIANGLE_DOWN:
        {
            for ( Int32 r=0; r<size; ++r )
            {
                const Int32 step = CChartMarker::SHAPE_TRIANGLE_UP == shape ? r : size - 1 - r;
                const Int32 halfWidth = size > 1 ? ( step * half + ( size - 1 ) / 2 ) / ( size - 1 ) : 0;
                FillRect( CRect( left + half - halfWidth, top + r, 2 * halfWidth + 1, 1 ), colour );
            }
            break;
        }
        case CChartMarker::SHAPE_CIRCLE:
        {
            const Float64 radius = (Float64) half + 0.5;
            for ( Int32 r=0; r<size; ++r )
            {
                const Float64 dy = (Float64) ( r - half );
                const Int32 halfWidth = (Int32) floor( sqrt( radius * radius - dy * dy ) );
                FillRect( CRect( left + half - halfWidth, top + r, 2 * halfWidth + 1, 1 ), colour );
            }
            break;
        }
        case CChartMarker::SHAPE_FLAG:
        {
            FillRect( CRect( left + 1, top, 2, size ), colour );
            for ( Int32 r=0; r<=half; ++r )
            {
                // a pennant that narrows towards its tip
                const Int32 width = ( size - 3 ) - ( r > half / 2 ? ( r - half / 2 ) * 2 : ( half / 2 - r ) * 2 );
                if ( width > 0 )
                    FillRect( CRect( left + 3, top + r, width, 1 ), colour );
            }
            break;
        }
        case CChartMarker::SHAPE_DIAMOND:
        case CChartMarker::SHAPE_DEFAULT:
        default:
        {
            for ( Int32 r=0; r<size; ++r )
            {
                const Int32 distance = r > half ? r - half : half - r;
                const Int32 halfWidth = half - distance;
                FillRect( CRect( left + half - halfWidth, top + r, 2 * halfWidth + 1, 1 ), colour );
            }
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CChartView::DrawMarkers( void )
{GUCEF_TRACE;

    m_markerRects.assign( m_markers.size(), CRect() );
    const CString& font = GetPropertyRef( EWidgetProperty_Font );
    const CColour textColour = GetColourProperty( EWidgetProperty_TextColour );
    const bool logScale = CChartAxis::SCALE_LOG == m_valueAxis.GetScale();
    const Float64 xMin = m_xAxis.GetMin();
    const Float64 xMax = m_xAxis.GetMax();
    const Int32 plotBottom = m_plotRect.Bottom() - 1;
    for ( UInt32 i=0; i<(UInt32)m_markers.size(); ++i )
    {
        const CChartMarker& marker = m_markers[ i ];
        if ( !IsMarkerLayerVisible( marker.GetLayer() ) )
            continue;
        const Int64 x = marker.GetX();
        if ( (Float64) x < xMin || (Float64) x > xMax )
            continue;
        Int32 centreX = XToPixel( x );
        Int32 centreY = plotBottom - MarkerSize;
        const Int32 seriesIndex = marker.GetSeriesIndex();
        if ( seriesIndex >= 0 )
        {
            // on the series: above the point nearest the time of the marker, below it when there is no room above;
            // above the high and below the low of a candle, over the middle of a merged group
            if ( seriesIndex >= (Int32) m_series.size() || !m_series[ (size_t) seriesIndex ].IsVisible() )
                continue;
            const CChartSeries& series = m_series[ (size_t) seriesIndex ];
            const UInt32 point = series.FindNearestValidIndex( x );
            if ( point >= series.GetCount() )
                continue;
            TSeriesPoint found;
            FillSeriesPoint( (UInt32) seriesIndex, point, found );
            const bool candle = CChartSeries::SERIESTYPE_CANDLE == series.GetType();
            const Float64 value = found.plotValue;
            if ( !IsFinite( value ) || ( logScale && !series.IsBand() && value <= 0.0 ) )
                continue;
            if ( m_merging && ( candle || CChartSeries::SERIESTYPE_BAR == series.GetType() ) )
                centreX = XToPixel( GroupKeyX( found.x ) );
            const Int32 aboveY = SeriesValueToPixel( (UInt32) seriesIndex, candle && IsFinite( found.high ) ? found.high : value );
            const Int32 belowY = SeriesValueToPixel( (UInt32) seriesIndex, candle && IsFinite( found.low ) ? found.low : value );
            centreY = aboveY - MarkerSize;
            if ( centreY - MarkerSize / 2 < m_plotRect.top )
                centreY = belowY + MarkerSize;
        }
        const CRect rect( centreX - MarkerSize / 2, centreY - MarkerSize / 2, MarkerSize, MarkerSize );
        m_markerRects[ i ] = rect;
        DrawMarkerShape( GetMarkerShape( i ), rect.left, rect.top, MarkerSize, GetMarkerColour( i ) );
        const CString& label = marker.GetLabel();
        if ( !label.IsNULLOrEmpty() )
        {
            const Int32 width = TextWidth( label );
            Int32 labelTop = rect.top - m_lineHeight - 1;
            if ( labelTop < m_plotRect.top )
                labelTop = rect.Bottom() + 1;
            DrawString( font, label, centreX - width / 2, labelTop, textColour );
        }
    }
    OrderShownMarkers();
}

/*-------------------------------------------------------------------------*/

void
CChartView::DrawMarkerTooltip( UInt32 index )
{GUCEF_TRACE;

    const CChartMarker& marker = m_markers[ index ];
    const CRect& rect = m_markerRects[ index ];
    const CString& font = GetPropertyRef( EWidgetProperty_Font );
    const Int32 lineHeight = m_lineHeight;
    const CString header = CChartAxis::AXISKIND_TIME == m_xAxis.GetKind() ? CChartAxis::FormatUnixEpochMilliseconds( marker.GetX() ) : m_xAxis.FormatValue( (Float64) marker.GetX(), 0 );
    const CString::StringVector lines = marker.GetTooltip().ParseElements( '\n', true );
    Int32 textWidth = TextWidth( header );
    for ( size_t i=0; i<lines.size(); ++i )
    {
        const Int32 width = TextWidth( lines[ i ] );
        if ( width > textWidth )
            textWidth = width;
    }
    const Int32 boxWidth = textWidth + 12;
    const Int32 boxHeight = (Int32) ( lines.size() + 1 ) * ( lineHeight + 2 ) + 8;
    Int32 boxLeft = rect.Right() + 8;
    if ( boxLeft + boxWidth > m_plotRect.Right() )
        boxLeft = rect.left - 8 - boxWidth;
    if ( boxLeft < 0 )
        boxLeft = 0;
    // inside the plot vertically when it fits there, else inside the widget: a tooltip of many lines on a low chart stays whole
    Int32 boxTop = rect.top - 4;
    const Int32 lowest = boxHeight <= m_plotRect.height ? m_plotRect.Bottom() : m_builtHeight;
    const Int32 highest = boxHeight <= m_plotRect.height ? m_plotRect.top : 0;
    if ( boxTop + boxHeight > lowest )
        boxTop = lowest - boxHeight;
    if ( boxTop < highest )
        boxTop = highest;
    const CRect box( boxLeft, boxTop, boxWidth, boxHeight );
    FillRect( box, GetColourProperty( EWidgetProperty_TooltipColour ) );
    StrokeRect( box, GetColourProperty( EWidgetProperty_AxisColour ), 1 );
    const CColour textColour = GetColourProperty( EWidgetProperty_TextColour );
    Int32 y = boxTop + 4;
    DrawString( font, header, boxLeft + 6, y, textColour );
    for ( size_t i=0; i<lines.size(); ++i )
    {
        y += lineHeight + 2;
        DrawString( font, lines[ i ], boxLeft + 6, y, textColour );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
