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

#ifndef GUCEF_GUI_CCHARTSERIES_H
#define GUCEF_GUI_CCHARTSERIES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_TYPES_H
#include "gucefGUI_Types.h"
#define GUCEF_GUI_TYPES_H
#endif /* GUCEF_GUI_TYPES_H ? */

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
 *  One series of a chart (CChartView): its name, how it is drawn, its colour, its stack group and its
 *  points as two parallel arrays, x (Int64: milliseconds since the Unix epoch in UTC on a time axis, plain
 *  integers on a numeric axis) and values (Float64). The x values are kept ascending; a NaN value is a gap.
 *  The data is copied in, so the chart does not depend on the lifetime of the caller's buffers; replacing
 *  the data reuses the storage of the previous data.
 *
 *  A candle series (SERIESTYPE_CANDLE) has an open, a high and a low per point besides the value, which is the
 *  close (SetOhlcData()): lookups, the crosshair and the legend use the close as the value of any series. A
 *  series in a band (SetBand()) has a scale of its own at the bottom of the plot instead of the value axis.
 */
class GUCEF_GUI_PUBLIC_CPP CChartSeries
{
    public:

    enum ESeriesType
    {
        SERIESTYPE_LINE = 0 ,   /**< a polyline through the points; NaN values break the line */
        SERIESTYPE_AREA = 1 ,   /**< the line with the area between it and the baseline filled */
        SERIESTYPE_BAR  = 2 ,   /**< one bar per point; bars of the same stack group are stacked */
        SERIESTYPE_CANDLE = 3   /**< one candle per point from its open, high, low and close (the value), in the candle style of the series */
    };
    typedef enum ESeriesType TSeriesType;

    /** How a candle series draws a point */
    enum ECandleStyle
    {
        CANDLESTYLE_CANDLE  = 0 ,   /**< a body from the open to the close and a wick from the low to the high; an equal open and close is a horizontal tick */
        CANDLESTYLE_COLUMN  = 1 ,   /**< a column from the bottom of the plot to the close with the wick from the low to the high over it */
        CANDLESTYLE_OHLC    = 2     /**< a line from the low to the high, a tick to the left at the open and one to the right at the close */
    };
    typedef enum ECandleStyle TCandleStyle;

    /** Flags of a point (SetPointFlags()) */
    enum EPointFlag
    {
        POINTFLAG_NONE      = 0 ,
        POINTFLAG_DIMMED    = 1     /**< the point is drawn at half opacity (candles and bars) */
    };

    typedef GUCEF::vector< UInt8 > TUInt8Vector;

    typedef GUCEF::vector< Int64 > TInt64Vector;
    typedef GUCEF::vector< Float64 > TFloat64Vector;

    CChartSeries( void );

    CChartSeries( const CString& name, TSeriesType type );

    CChartSeries( const CChartSeries& src );

    CChartSeries& operator=( const CChartSeries& src );

    ~CChartSeries();

    void SetName( const CString& name );

    const CString& GetName( void ) const;

    void SetType( TSeriesType type );

    TSeriesType GetType( void ) const;

    /** An explicit colour; without one the series takes the palette colour of its index */
    void SetColour( const CColour& colour );

    void ResetColour( void );

    bool HasColour( void ) const;

    const CColour& GetColour( void ) const;

    /** Bar series with the same non-empty stack group are stacked; empty: the series is a group of its own */
    void SetStackGroup( const CString& stackGroup );

    const CString& GetStackGroup( void ) const;

    void SetVisible( bool visible );

    bool IsVisible( void ) const;

    /** Width of the line of line and area series in logical pixels, default 2, at least 1 */
    void SetLineWidth( Int32 width );

    Int32 GetLineWidth( void ) const;

    /** How a candle series draws its points, CANDLESTYLE_CANDLE by default */
    void SetCandleStyle( TCandleStyle style );

    TCandleStyle GetCandleStyle( void ) const;

    /**
     *  The colours of the points of a candle series that rise and that fall (IsRising()); without one of its own
     *  the series takes the chart's RiseColour or FallColour
     */
    void SetRiseColour( const CColour& colour );

    void ResetRiseColour( void );

    bool HasRiseColour( void ) const;

    const CColour& GetRiseColour( void ) const;

    void SetFallColour( const CColour& colour );

    void ResetFallColour( void );

    bool HasFallColour( void ) const;

    const CColour& GetFallColour( void ) const;

    /** Rising candles and columns are drawn as an outline (falling ones stay filled); off by default */
    void SetHollowRise( bool hollowRise );

    bool IsHollowRise( void ) const;

    /**
     *  A series in a band has its own scale: 0 at the bottom of the plot, its largest value in the shown x range at
     *  'heightFraction' of the height of the plot. It is drawn behind the other series and is not part of the range of
     *  the value axis; bars of the same stack group in bands are stacked. All band series share one scale.
     *  0 (the default) takes the series out of the band; the fraction is kept within [0, 1]
     */
    void SetBand( Float64 heightFraction );

    Float64 GetBandFraction( void ) const;

    bool IsBand( void ) const;

    /** A tag with the last value in the shown x range on the value axis, with a faint line across the plot; off by default */
    void SetLastValueTag( bool lastValueTag );

    bool HasLastValueTag( void ) const;

    /**
     *  Copies the points. The x values must be ascending; when they are not, the points are sorted
     *  by x (stable). False for a NULL array with a count above 0.
     */
    bool SetData( const Int64* x, const Float64* values, UInt32 count );

    /** The same for unsigned x values; false (and nothing changed) when an x is above the Int64 range */
    bool SetData( const UInt64* x, const Float64* values, UInt32 count );

    /**
     *  Copies the points of a candle series: per point an open, a high, a low and a close; the close is the value
     *  (GetValue()). The x values are sorted as by SetData(); the storage of the previous data is reused. False for a
     *  NULL array with a count above 0. Point flags are cleared
     */
    bool SetOhlcData( const Int64* x, const Float64* open, const Float64* high, const Float64* low, const Float64* close, UInt32 count );

    /** Whether the series has an open, a high and a low per point (SetOhlcData()); without them they equal the value */
    bool HasOhlc( void ) const;

    /** The open of a point, the value when the series has no open, high and low */
    Float64 GetOpen( UInt32 index ) const;

    Float64 GetHigh( UInt32 index ) const;

    Float64 GetLow( UInt32 index ) const;

    /** The opens, highs and lows; NULL when the series has none (HasOhlc()) */
    const Float64* GetOpenData( void ) const;

    const Float64* GetHighData( void ) const;

    const Float64* GetLowData( void ) const;

    /**
     *  Whether a point rises: its close above its open, or equal to its open and not below the close of the point
     *  before it (the first point with an equal open and close rises)
     */
    bool IsRising( UInt32 index ) const;

    /** Flags of a point (EPointFlag values); false for a bad index */
    bool SetPointFlags( UInt32 index, UInt32 flags );

    /** 0 for a bad index or a point without flags */
    UInt32 GetPointFlags( UInt32 index ) const;

    /** Takes the flags of every point away */
    void ClearPointFlags( void );

    /** Adds a point at the end; false when x is below the last x. A series with an open, high and low gets the value for all three */
    bool Append( Int64 x, Float64 value );

    void Reserve( UInt32 count );

    void Clear( void );

    UInt32 GetCount( void ) const;

    Int64 GetX( UInt32 index ) const;

    Float64 GetValue( UInt32 index ) const;

    /** NULL when empty */
    const Int64* GetXData( void ) const;

    /** NULL when empty */
    const Float64* GetValueData( void ) const;

    /** The index of the point with the x nearest to 'x' (the lower one on a tie), GetCount() when empty */
    UInt32 FindNearestIndex( Int64 x ) const;

    /** The same, skipping points whose value is NaN; GetCount() when no point has a value */
    UInt32 FindNearestValidIndex( Int64 x ) const;

    /** The first index whose x is at or above 'x' (GetCount() when none is) */
    UInt32 LowerBound( Int64 x ) const;

    /** The first index whose x is above 'x' (GetCount() when none is) */
    UInt32 UpperBound( Int64 x ) const;

    /** The smallest and largest x; false when empty */
    bool GetXRange( Int64& minX, Int64& maxX ) const;

    /** The smallest and largest finite value, the lows and highs of a series with them included; false when there is none */
    bool GetValueRange( Float64& minValue, Float64& maxValue ) const;

    /** Goes up with every change of the data or the look */
    UInt32 GetRevision( void ) const;

    private:

    /** Sorts the points by x, equal x values keep their order */
    void SortByX( void );

    void Changed( void );

    private:

    CString m_name;
    TSeriesType m_type;
    CColour m_colour;
    bool m_hasColour;
    CString m_stackGroup;
    bool m_visible;
    Int32 m_lineWidth;
    TCandleStyle m_candleStyle;
    CColour m_riseColour;
    bool m_hasRiseColour;
    CColour m_fallColour;
    bool m_hasFallColour;
    bool m_hollowRise;
    Float64 m_bandFraction;
    bool m_lastValueTag;
    TInt64Vector m_x;
    TFloat64Vector m_values;
    TFloat64Vector m_open;          /**< empty, or one per point */
    TFloat64Vector m_high;
    TFloat64Vector m_low;
    TUInt8Vector m_flags;           /**< empty while no point has flags, else one per point */
    UInt32 m_revision;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CCHARTSERIES_H ? */
