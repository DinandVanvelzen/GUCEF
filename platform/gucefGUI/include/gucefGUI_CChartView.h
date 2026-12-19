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

#ifndef GUCEF_GUI_CCHARTVIEW_H
#define GUCEF_GUI_CCHARTVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CDRAWSURFACE_H
#include "gucefGUI_CDrawSurface.h"
#define GUCEF_GUI_CDRAWSURFACE_H
#endif /* GUCEF_GUI_CDRAWSURFACE_H ? */

#ifndef GUCEF_GUI_CCHARTSERIES_H
#include "gucefGUI_CChartSeries.h"
#define GUCEF_GUI_CCHARTSERIES_H
#endif /* GUCEF_GUI_CCHARTSERIES_H ? */

#ifndef GUCEF_GUI_CCHARTAXIS_H
#include "gucefGUI_CChartAxis.h"
#define GUCEF_GUI_CCHARTAXIS_H
#endif /* GUCEF_GUI_CCHARTAXIS_H ? */

#ifndef GUCEF_GUI_CCHARTDECIMATOR_H
#include "gucefGUI_CChartDecimator.h"
#define GUCEF_GUI_CCHARTDECIMATOR_H
#endif /* GUCEF_GUI_CCHARTDECIMATOR_H ? */

#ifndef GUCEF_GUI_CCHARTMARKER_H
#include "gucefGUI_CChartMarker.h"
#define GUCEF_GUI_CCHARTMARKER_H
#endif /* GUCEF_GUI_CCHARTMARKER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A chart of series over a time axis (milliseconds since the Unix epoch, UTC) or a numeric x axis: lines,
 *  filled areas, bars (stacked per stack group) and candles (open, high, low, close), a value axis with chosen
 *  ticks (linear or log) on the left or the right, a legend, and a crosshair with a tooltip that follows the
 *  pointer. The chart draws itself with the commands of a draw surface, so every driver that shows a draw surface
 *  shows it.
 *
 *  The drawing is rebuilt only when something changed (data, settings, properties, theme values, size, x view);
 *  large series are reduced to at most four points per pixel column (CChartDecimator), and the buffers of a
 *  rebuild are reused. The crosshair, its tags and tooltip, the tooltips of markers and the ring of the selected
 *  marker are the overlay of the draw surface: a move of the pointer redraws the overlay only, the commands of the
 *  plot stay. Lookups (GetNearestPoints()) work on the data alone, without a window.
 *
 *  Candles whose slot would be narrower than CChartDecimator::MinCandlePixels merge: adjacent points form groups
 *  of a fixed span of x counted from the first x of the candle series, one candle per group (the open of the
 *  first point, the close of the last, the highest high, the lowest low), and bar series are summed per group.
 *  Lookups then report the group (SSeriesPoint::fromX, toX).
 *
 *  Series in a band (CChartSeries::SetBand()) have a scale of their own at the bottom of the plot (volumes under
 *  prices). A series with a last value tag shows its last value in the x range on the value axis.
 *
 *  The x view (SetXView()) shows a part of the x range of the data, the value range follows it; with XPanZoom the
 *  wheel zooms it around the pointer, a drag pans it and keys move it. It applies to an x axis with an auto range.
 *
 *  Markers (CChartMarker) annotate points in time, on a series or in a lane at the bottom of the plot: they are
 *  drawn with the chart, hit tested, have a tooltip, are activated by a click or by Enter (MarkerActivatedEvent)
 *  and are selected with the arrow keys, Home and End while a chart with Focusable set has the keyboard focus.
 *
 *  A range of x is chosen by a drag with the left button over the plot while RangeSelectable is set: the band of
 *  the drag is drawn while the button is held and while the range stays chosen; the release raises
 *  RangeSelectedEvent (GetSelectedRange()). A drag shorter than RangeDragThreshold pixels is a click, so a marker
 *  under it is still activated; a drag that chose a range activates no marker. Escape or a lost capture ends a drag
 *  without a range. What a range does (zoom the x axis, filter data) is up to the application.
 *
 *  Properties (beyond those of DrawSurface): Title, Font, TextColour, AxisTextColour, BackgroundColour,
 *  AxisColour, GridColour, CrosshairColour, TooltipColour, SeriesColours, CrosshairVisible, CrosshairTags,
 *  CrosshairTooltip, LegendVisible, LegendPosition, XAxisType, LogScale, IncludeZero, ValuePrefix, ValueSuffix,
 *  Decimals, EmphasisColour (markers without a colour), SelectionColour (the selected marker, the frame of the
 *  focus, the band of a range), RangeSelectable, XPanZoom, ValueAxisSide, RiseColour, FallColour, EmptyText.
 *
 *  A chart with no point in any visible series and no marker shows the EmptyText in the middle of the plot instead of
 *  axes, grid lines and ticks that would mean nothing. XAxisType Date is a time axis whose ticks are never finer than a day.
 */
class GUCEF_GUI_PUBLIC_CPP CChartView : public CDrawSurface
{
    public:

    /** The crosshair moved to another x, or went away; not routed, no data: read GetCrosshairPoints() */
    static const CORE::CEvent CrosshairChangedEvent;

    /** A marker was clicked, or Enter was pressed while a marker is selected; routed, CItemEventData: the index and the id of the marker */
    static const CORE::CEvent MarkerActivatedEvent;

    /** The selected marker changed; not routed, no data: read GetSelectedMarker() */
    static const CORE::CEvent MarkerSelectionChangedEvent;

    /** A drag over the plot (RangeSelectable) or SelectRange() chose a range of x; not routed, no data: read GetSelectedRange() */
    static const CORE::CEvent RangeSelectedEvent;

    /** The x view changed: SetXView(), ResetXView(), a pan or a zoom; not routed, no data: read GetXView() */
    static const CORE::CEvent XViewChangedEvent;

    /** The pixels a drag over the plot moves before it chooses a range; a shorter one is a click */
    static const Int32 RangeDragThreshold;

    /** The width and height of a marker shape, and the pixels around it that still hit it */
    static const Int32 MarkerSize;
    static const Int32 MarkerHitSlop;

    static void RegisterEvents( void );

    /** What a lookup finds for one series; a record of values handed to the caller */
    struct SSeriesPoint
    {
        UInt32 seriesIndex;
        UInt32 pointIndex;
        Int64 x;
        Float64 value;          /**< the value of the point; of a merged group the close of a candle series, the sum of a bar series */
        Float64 plotValue;      /**< where it is drawn: the top of its segment for a stacked bar, else the value */
        UInt32 firstIndex;      /**< the first and the last point of the group the point is drawn in: the point itself unless points merge */
        UInt32 lastIndex;
        Int64 fromX;            /**< the x of the first and of the last point of the group */
        Int64 toX;
        Float64 open;           /**< the open, high and low of the group of a candle series, else the value */
        Float64 high;
        Float64 low;
        UInt32 flags;           /**< the point flags (CChartSeries::EPointFlag) of the points of the group, or-ed */
    };
    typedef struct SSeriesPoint TSeriesPoint;
    typedef GUCEF::vector< TSeriesPoint > TSeriesPointVector;
    typedef GUCEF::vector< CChartSeries > TSeriesVector;
    typedef GUCEF::vector< CChartMarker > TMarkerVector;

    CChartView( void );

    virtual ~CChartView();

    /** Adds a series at the end; returns its index, which is its place in the legend and in the palette */
    UInt32 AddSeries( const CString& name, CChartSeries::TSeriesType type );

    UInt32 GetSeriesCount( void ) const;

    /** NULL for a bad index; the pointer is good until the next AddSeries() or RemoveSeries() */
    CChartSeries* GetSeries( UInt32 index );

    const CChartSeries* GetSeries( UInt32 index ) const;

    /** -1 when there is none */
    Int32 FindSeries( const CString& name ) const;

    bool RemoveSeries( UInt32 index );

    void RemoveAllSeries( void );

    /** CChartSeries::SetData() of the series with that index */
    bool SetSeriesData( UInt32 index, const Int64* x, const Float64* values, UInt32 count );

    bool SetSeriesData( UInt32 index, const UInt64* x, const Float64* values, UInt32 count );

    /** CChartSeries::SetOhlcData() of the series with that index */
    bool SetSeriesOhlcData( UInt32 index, const Int64* x, const Float64* open, const Float64* high, const Float64* low, const Float64* close, UInt32 count );

    /** The colour a series is drawn in: its own colour, else the palette (SeriesColours) colour of its index */
    CColour GetSeriesColour( UInt32 index ) const;

    /** The colours of the rising and the falling candles of a series: its own, else RiseColour and FallColour */
    CColour GetRiseColour( UInt32 index ) const;

    CColour GetFallColour( UInt32 index ) const;

    CChartAxis& GetXAxis( void );

    const CChartAxis& GetXAxis( void ) const;

    CChartAxis& GetValueAxis( void );

    const CChartAxis& GetValueAxis( void ) const;

    /** The drawing is out of date: it is rebuilt before the next frame is drawn */
    void Invalidate( void );

    /** The drawing or its overlay is out of date */
    bool IsDirty( void ) const;

    /** Goes up with every rebuild of the plot; a move of the crosshair, the hover and the selection of markers redraw the overlay only */
    UInt32 GetPlotRevision( void ) const;

    /** Goes up with every drawing of the overlay, with a rebuild of the plot too */
    UInt32 GetOverlayRevision( void ) const;

    /** Rebuilds the drawing now for the size of the widget */
    void Rebuild( void );

    /** Rebuilds the drawing now for a given size, for a chart that has no context or layout */
    void Rebuild( Int32 width, Int32 height );

    /** The plot area of the last rebuild, relative to the widget */
    const CRect& GetPlotRect( void ) const;

    /** Whether the last rebuild drew the empty state: no visible series has a point and there is no marker, so the EmptyText is shown instead of axes and ticks */
    bool IsShowingEmptyState( void ) const;

    /** The pixel column of x in the last rebuild, relative to the widget */
    Int32 XToPixel( Int64 x ) const;

    Int64 PixelToX( Int32 localX ) const;

    /** The pixel row of a value in the last rebuild, relative to the widget; a value a log scale cannot show gives the bottom of the plot */
    Int32 ValueToPixel( Float64 value ) const;

    Float64 PixelToValue( Int32 localY ) const;

    /** The pixel row of a value of a series in the last rebuild: a series in a band on the scale of the bands, else ValueToPixel() */
    Int32 SeriesValueToPixel( UInt32 seriesIndex, Float64 value ) const;

    /** The value at the top of the bands in the last rebuild: the largest value of the band series in the x range, 0 without one */
    Float64 GetBandMax( void ) const;

    /**
     *  Whether the bands have the bottom of the plot to themselves: the value axis takes the height above the tallest band
     *  and a gap with a line, so no series covers a band. Off by default: the bands are drawn behind the series
     */
    void SetReserveBands( bool reserveBands );

    bool GetReserveBands( void ) const;

    /** Whether the last rebuild merged adjacent points into groups (candles narrower than CChartDecimator::MinCandlePixels) */
    bool IsMergingPoints( void ) const;

    /** The span of x of a group of merged points in the last rebuild, 0 when points do not merge */
    Float64 GetMergeSpan( void ) const;

    /**
     *  Shows the x range from 'fromX' to 'toX' (the x of the first and the last point to show; with bars or candles half a
     *  slot more on each side) and raises XViewChangedEvent when it changed. The span is at least GetMinXViewSpan(); a view
     *  is moved into the x range of the data, and one as wide as the data or wider is all of it. Returns false for
     *  ends that are not in order after a swap (never); the ends may come in any order
     */
    bool SetXView( Int64 fromX, Int64 toX );

    /** The x view, or without one the x range of the visible series; false when there is neither */
    bool GetXView( Int64& fromX, Int64& toX ) const;

    bool HasXView( void ) const;

    /** Shows the whole x range of the data again; XViewChangedEvent when there was a view */
    void ResetXView( void );

    /** Moves the x view by 'deltaX' (within the data); false when there is no x range */
    bool PanXView( Int64 deltaX );

    /** Scales the span of the x view by 'factor' (below 1 zooms in) keeping 'aroundX' at its place; false when there is no x range or the factor is not above 0 */
    bool ZoomXView( Float64 factor, Int64 aroundX );

    /** The narrowest x view, in x units (0 by default: one unit) */
    void SetMinXViewSpan( Int64 span );

    Int64 GetMinXViewSpan( void ) const;

    /**
     *  The point of every visible, non empty series nearest to x, in series order; 'points' is cleared first.
     *  Points without a value (NaN) are skipped. Needs no window, no context and no rebuild. Returns the number of points.
     */
    UInt32 GetNearestPoints( Int64 x, TSeriesPointVector& points ) const;

    /** The same for a pixel column of the last rebuild */
    UInt32 GetNearestPointsAtPixel( Int32 localX, TSeriesPointVector& points ) const;

    /** Puts the crosshair at the x of the point nearest to 'x' over all visible series; false when there are no points */
    bool SetCrosshairX( Int64 x );

    /** The same for a pixel column of the last rebuild; false outside the plot or without points */
    bool SetCrosshairPixel( Int32 localX );

    void ClearCrosshair( void );

    bool HasCrosshair( void ) const;

    Int64 GetCrosshairX( void ) const;

    /** The nearest points at the crosshair */
    const TSeriesPointVector& GetCrosshairPoints( void ) const;

    /** Adds a marker at the end; returns its index, good until the next AddMarker(), SetMarkers() or RemoveMarker() */
    UInt32 AddMarker( const CChartMarker& marker );

    /** Replaces every marker; the selection stays on a marker with the id of the selected one, if there is one */
    void SetMarkers( const TMarkerVector& markers );

    UInt32 GetMarkerCount( void ) const;

    /** NULL for a bad index */
    const CChartMarker* GetMarker( UInt32 index ) const;

    /** The index of the first marker with the id, -1 when there is none */
    Int32 FindMarker( const CString& id ) const;

    bool RemoveMarker( UInt32 index );

    void RemoveAllMarkers( void );

    /** The shape and colour of the markers of a style class that have none of their own */
    void SetMarkerStyle( const CString& styleClass, CChartMarker::TShape shape, const CColour& colour );

    bool GetMarkerStyle( const CString& styleClass, CChartMarker::TShape& shape, CColour& colour ) const;

    void RemoveMarkerStyle( const CString& styleClass );

    /** The markers of a hidden layer are not drawn, not hit and not reachable by keys; every layer is visible until it is hidden */
    void SetMarkerLayerVisible( const CString& layer, bool visible );

    bool IsMarkerLayerVisible( const CString& layer ) const;

    /** The shape a marker is drawn with: its own, else that of its style class, else a diamond */
    CChartMarker::TShape GetMarkerShape( UInt32 index ) const;

    /** The colour a marker is drawn in: its own, else that of its style class, else EmphasisColour */
    CColour GetMarkerColour( UInt32 index ) const;

    /** Whether the last rebuild drew the marker (its layer visible, inside the x range, its series visible and with points) */
    bool IsMarkerShown( UInt32 index ) const;

    /** The rectangle of the shape of a shown marker in the last rebuild, relative to the widget */
    bool GetMarkerRect( UInt32 index, CRect& rect ) const;

    /** The shown marker under a point of the widget (its rectangle widened by MarkerHitSlop), the one whose centre is nearest when several are; -1 when none */
    Int32 HitTestMarker( Int32 localX, Int32 localY ) const;

    /** Selects a shown marker, or none with -1; false for a marker that is not shown */
    bool SelectMarker( Int32 index );

    bool SelectMarkerById( const CString& id );

    /** The selected marker, -1 when none */
    Int32 GetSelectedMarker( void ) const;

    /** Selects the shown marker after (or before) the selected one in the order of x; the first (or last) when none is selected. False when there is none */
    bool SelectNextMarker( bool forward );

    /** Selects the first (or the last) shown marker in the order of x; false when none is shown */
    bool SelectFirstMarker( bool first );

    /** Selects a shown marker and routes MarkerActivatedEvent for it; false for a marker that is not shown */
    bool ActivateMarker( UInt32 index );

    /** The marker under the pointer, -1 when none */
    Int32 GetHoveredMarker( void ) const;

    /**
     *  The range of x of the drag in progress, else the range chosen last, low to high; false when there is neither.
     *  The ends of a drag are the x of its pixel columns (PixelToX()), within the x range of the last rebuild
     */
    bool GetSelectedRange( Int64& fromX, Int64& toX ) const;

    /** Whether a drag over the plot is choosing a range now */
    bool IsSelectingRange( void ) const;

    /** Chooses a range of x as a drag does and raises RangeSelectedEvent; the ends in any order, false when they are equal */
    bool SelectRange( Int64 fromX, Int64 toX );

    /** Forgets the chosen range and ends a drag in progress, without an event */
    void ClearSelectedRange( void );

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name this widget type is registered under: what GetType() of the widgets of this class says */
    static const char* GetRegisteredTypeName( void ) { return "ChartView"; }

    static CWidget* Create( void );

    protected:

    virtual void OnPropertyChanged( EWidgetProperty property, const CString& oldValue, const CString& newValue ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnDefaultAction( const CORE::CEvent& eventId, CRoutedEventData& eventData ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool NeedsUpdate( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnUpdate( UInt32 deltaInMs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void AdjustPlacement( CRect& rect, const CRect& area, bool sizeFromArea ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** The values of the look a rebuild used, to see whether the theme changed them; a record of the class */
    struct SLook
    {
        CColour riseColour;
        CColour fallColour;
        CString valueAxisSide;
        bool crosshairTags;
        bool crosshairTooltip;
        CColour textColour;
        CColour axisTextColour;
        CColour axisColour;
        CColour gridColour;
        CColour crosshairColour;
        CColour tooltipColour;
        CColour markerColour;
        CColour selectionColour;
        CString font;
        CString title;
        CString seriesColours;
        CString valuePrefix;
        CString valueSuffix;
        CString xAxisType;
        CString legendPosition;
        CString emptyText;
        Int32 decimals;
        bool logScale;
        bool includeZero;
        bool legendVisible;
        bool crosshairVisible;
    };

    /** Totals of one stack group per x */
    struct SStackColumn
    {
        Int64 x;
        Float64 positive;
        Float64 negative;
    };
    typedef GUCEF::vector< SStackColumn > TStackColumnVector;
    typedef GUCEF::vector< Int32 > TInt32Vector;
    typedef GUCEF::vector< CColour > TColourVector;

    bool LookChanged( void ) const;
    void CaptureLook( void );
    UInt32 SeriesRevisionSum( void ) const;

    /** The properties onto the axes and the palette */
    void ApplyProperties( void );

    Int32 LineHeight( void ) const;
    Int32 TextWidth( const CString& text ) const;

    /** The x range of the visible series (with half a bar slot on each side when there are bars or candles) */
    bool GetDataXRange( Float64& minX, Float64& maxX, Float64& barSlot ) const;

    /** The smallest and largest x of the visible series (of the visible candle series only with 'candlesOnly'); false when there is none */
    bool GetDataXExtent( Int64& minX, Int64& maxX, bool candlesOnly ) const;

    /** The value range of the visible series outside the bands in the x range, stacked totals, lows and highs included */
    bool GetDataValueRange( Float64 minX, Float64 maxX, Float64& minValue, Float64& maxValue );

    /** The largest value of the band series in the x range, stacked totals included; 0 when there is none */
    Float64 ComputeBandMax( Float64 minX, Float64 maxX );

    /** Adds the stacked totals of the bar series of one kind (in bands or not) in the x range to a value range */
    void AddStackedRange( bool band, Int64 lowX, Int64 highX, bool logScale, bool& found, Float64& minValue, Float64& maxValue );

    /** The index of the stack group of a bar series among the visible bar series in bands (or not) and the number of groups */
    UInt32 GetBarGroup( UInt32 seriesIndex, UInt32& groupCount, bool band ) const;

    /** Collects the x where the bars of a group stand (GroupKeyX()) into m_stack, totals zeroed */
    void PrepareStack( UInt32 group, bool band );

    /** Where a point is drawn: for a stacked bar the top of its segment */
    Float64 GetPlotValue( UInt32 seriesIndex, UInt32 pointIndex ) const;

    /** The x where the group of a point is drawn while points merge (the middle of the span of the group), else the x */
    Int64 GroupKeyX( Int64 x ) const;

    /** The points of a series in the group of an x: the points with that x, or while points merge those in its span */
    void GroupIndexRange( const CChartSeries& series, Int64 x, UInt32& first, UInt32& last ) const;

    /** The value of the points [first, last) of a series: the value of one point, the sum of a merged group of a bar series */
    Float64 ItemValue( const CChartSeries& series, UInt32 first, UInt32 last ) const;

    /** The groups of the points of a series in the x range of the last rebuild into m_groupStarts; returns the end of the last group */
    UInt32 CollectGroups( const CChartSeries& series, bool wholeRange );

    /** Fills a lookup result for a point of a series */
    void FillSeriesPoint( UInt32 seriesIndex, UInt32 pointIndex, TSeriesPoint& point ) const;

    /** Whether any visible series is a candle series with points */
    bool HasCandleSeries( void ) const;

    /** Puts the effective view into the data range */
    void ClampXView( Int64& fromX, Int64& toX ) const;

    void DrawSeriesArea( UInt32 seriesIndex, const CColour& colour, Int32 baselineY );
    void DrawSeriesLine( UInt32 seriesIndex, const CColour& colour );
    void DrawBars( Float64 barSlot, bool band );
    void DrawCandles( UInt32 seriesIndex, Float64 barSlot );
    void DrawLastValueLines( void );
    void DrawLastValueTags( Int32 width );

    /** The last value of a series in the x range of the last rebuild; false when it has none there */
    bool GetLastShownValue( UInt32 seriesIndex, Float64& value ) const;

    void DrawLegend( Int32 top, Int32 width );
    void DrawCrosshair( void );

    /** A dashed horizontal or vertical line */
    void DrawDashedLine( Int32 x0, Int32 y0, Int32 x1, Int32 y1, const CColour& colour );

    /** A box with a line of text in a text colour that stands out on it */
    void DrawTag( const CRect& box, const CString& text, const CColour& colour );

    /** The overlay: the crosshair, the ring of the selected marker and the tooltips */
    void DrawOverlay( void );

    /** Draws the overlay again over the plot of the last rebuild */
    void RebuildOverlay( void );

    /** The overlay is out of date: it is drawn again before the next frame */
    void InvalidateOverlay( void );

    /** Whether the plot is out of date */
    bool IsPlotDirty( void ) const;

    /** The pixel row of the bottom of the value axis in the last rebuild: the bottom of the plot, or above the bands when they are reserved */
    Int32 ValueBottom( void ) const;

    /** Ends a pan in progress; true when there was one */
    bool CancelPanDrag( bool restoreView );

    /** The keys of the x view while XPanZoom is set; true when the key was used */
    bool OnXViewKey( UInt32 keyCode, UInt32 modifiers );
    void DrawMarkers( void );
    void DrawMarkerShape( CChartMarker::TShape shape, Int32 left, Int32 top, Int32 size, const CColour& colour );
    void DrawMarkerTooltip( UInt32 index );

    /** Rebuilds now when the drawing is out of date and the widget has a size, so the geometry of the markers is current */
    void EnsureBuilt( void );

    /** The shown markers in the order of x (then of their index) into m_markerOrder */
    void OrderShownMarkers( void );

    /** Takes the selection and the hover away from markers that are not shown any more */
    void DropHiddenSelection( void );

    void SetHoveredMarker( Int32 index );

    /** The pixel column of a drag kept inside the plot of the last rebuild */
    Int32 ClampToPlot( Int32 localX ) const;

    /** Ends a drag in progress without choosing a range; true when there was one */
    bool CancelRangeDrag( void );

    /** The band of the chosen range or of the drag in progress, inside the plot */
    void DrawSelectedRange( void );

    /** Fills m_keep with the indexes of a series to draw: the visible ones, reduced when there are many */
    void CollectDrawnPoints( const CChartSeries& series );

    Int32 LegendHeight( Int32 width ) const;
    UInt32 VisibleSeriesCount( void ) const;

    void UpdateCrosshairPoints( void );

    CChartView( const CChartView& src );
    CChartView& operator=( const CChartView& src );

    private:

    /** The style of a style class of markers */
    struct SMarkerStyle
    {
        CChartMarker::TShape shape;
        CColour colour;
    };
    typedef GUCEF::map< CString, SMarkerStyle > TMarkerStyleMap;
    typedef GUCEF::set< CString > TStringSet;
    typedef GUCEF::vector< CRect > TRectVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    TSeriesVector m_series;
    CChartAxis m_xAxis;
    CChartAxis m_valueAxis;
    bool m_dirty;
    bool m_overlayDirty;
    UInt32 m_plotRevision;
    UInt32 m_overlayRevision;
    bool m_hasXView;
    Int64 m_xViewFrom;
    Int64 m_xViewTo;
    Int64 m_minXViewSpan;
    bool m_merging;                         /**< the last rebuild merged points into groups */
    Float64 m_mergeOrigin;
    Float64 m_mergeSpan;
    Float64 m_bandMax;
    bool m_reserveBands;
    Int32 m_valueHeight;                    /**< the rows of the plot the value axis has */
    CChartDecimator::TIndexVector m_groupStarts;
    GUCEF::vector< CString > m_tooltipTexts;    /**< the lines of the crosshair tooltip, kept between moves */
    CString m_tagText;
    bool m_panPressed;                      /**< the left button went down on the plot, XPanZoom set and RangeSelectable not */
    bool m_panDragging;
    Int32 m_panAnchorPixel;
    Int64 m_panAnchorFrom;
    Int64 m_panAnchorTo;
    Float64 m_panUnitsPerPixel;
    Int32 m_builtWidth;
    Int32 m_builtHeight;
    UInt32 m_builtSeriesRevision;
    CRect m_plotRect;
    Float64 m_barSlot;
    bool m_hasCrosshair;
    Int64 m_crosshairX;
    TSeriesPointVector m_crosshairPoints;
    SLook m_look;
    TColourVector m_palette;
    CString m_paletteText;
    CChartDecimator::TIndexVector m_keep;
    TStackColumnVector m_stack;
    TInt32Vector m_columnTop;
    TInt32Vector m_columnBottom;
    Int32 m_lineHeight;
    TMarkerVector m_markers;
    TRectVector m_markerRects;              /**< per marker the rectangle of the last rebuild, empty when it was not shown */
    TUInt32Vector m_markerOrder;            /**< the shown markers in the order of x */
    TMarkerStyleMap m_markerStyles;
    TStringSet m_hiddenMarkerLayers;
    Int32 m_selectedMarker;
    Int32 m_hoveredMarker;
    bool m_focused;
    bool m_showingEmpty;                    /**< the last rebuild drew the empty state */
    bool m_rangePressed;                   /**< the left button went down on the plot, RangeSelectable set */
    bool m_rangeDragging;                   /**< that press moved RangeDragThreshold pixels or more: a drag that chooses a range */
    bool m_rangeSwallowClick;               /**< the click after the release of a drag (or of an Escape) activates no marker */
    Int32 m_rangeAnchorPixel;               /**< the pixel column of the press, inside the plot */
    Int32 m_rangeCurrentPixel;              /**< the pixel column of the pointer during the drag, inside the plot */
    bool m_hasSelectedRange;
    Int64 m_selectedRangeFrom;
    Int64 m_selectedRangeTo;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CCHARTVIEW_H ? */
