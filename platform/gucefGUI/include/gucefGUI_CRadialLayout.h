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

#ifndef GUCEF_GUI_CRADIALLAYOUT_H
#define GUCEF_GUI_CRADIALLAYOUT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTVECTOR2D_H
#include "gucefMATH_CTVector2D.h"
#define GUCEF_MATH_CTVECTOR2D_H
#endif /* GUCEF_MATH_CTVECTOR2D_H ? */

#ifndef GUCEF_GUI_CMENUMETRICS_H
#include "gucefGUI_CMenuMetrics.h"
#define GUCEF_GUI_CMENUMETRICS_H
#endif /* GUCEF_GUI_CMENUMETRICS_H ? */

#ifndef GUCEF_GUI_CMENUMODEL_H
#include "gucefGUI_CMenuModel.h"
#define GUCEF_GUI_CMENUMODEL_H
#endif /* GUCEF_GUI_CMENUMODEL_H ? */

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
 *  The geometry of a radial menu: where the hub, the items, their labels and the wedges are, in logical pixels of the GUI
 *  context. A value class without allocation after construction, apart from the path data of the wedge outlines, which is
 *  made once per Place().
 *
 *  The ring has sectors: the eight compass directions (compass placement) or N equal ones from north clockwise (even
 *  placement, 2 to 12 items). Angles are in radians, 0 is north and they grow clockwise. Items are named by their index in
 *  the model; models of more than MAX_ITEMS items show the first MAX_ITEMS.
 *
 *  Labels: in landscape the label of N is above its item, of S below, of the items of the east half to the right (left
 *  aligned), of the west half to the left (right aligned); in portrait the labels of NW, N and NE are above their items and
 *  all others below, centred. Wedge labels sit outside the outer radius along the sector's direction.
 *
 *  Labels that would touch each other (two-line or wide labels of neighbouring directions) are moved apart: the label of
 *  the item nearer to the vertical axis moves outward along its direction until LabelSpacing separates them.
 *
 *  Place() puts the hub on the subject point and moves the whole ring by the least distance that brings it (labels
 *  included) into the safe area less a margin, keeping its shape and its directions. A ring that does not fit is made
 *  smaller down to MIN_FIT_SCALE of its size; IsNoRoom() says when even that does not fit.
 */
class GUCEF_GUI_PUBLIC_CPP CRadialLayout
{
    public:

    typedef MATH::CTVector2D< Float32 > TPoint;

    enum
    {
        MAX_ITEMS = 12      /**< the most items and sectors of a ring */
    };

    static const Float32 SafeAreaMargin;        /**< logical pixels kept free inside the safe area */
    static const Float32 OuterLimitMargin;      /**< logical pixels beyond the outermost item edge where a press still counts as on the ring */
    static const Float32 WedgeGap;              /**< logical pixels between two wedges, on each side */
    static const Float32 LabelGap;              /**< logical pixels between an item and its label */
    static const Float32 LabelSpacing;          /**< logical pixels kept between the text rectangles of two labels: their plates and a gap */
    static const Float32 MinFitScale;           /**< the smallest scale a ring is given to fit a small safe area */

    CRadialLayout( void );

    void SetGeometry( const CMenuMetrics::CSizes& sizes, TRadialMenuStyle style, TRadialMenuPlacement placement );

    /**
     *  Takes the items of the model: their directions, which are enabled. With 'withCloseItem' the item with ROLE_CLOSE is placed
     *  at 'closeItemDirection' (a CMenuItem::ECompassDirection), or the next free direction clockwise when that is taken; without
     *  it items with ROLE_CLOSE are left out. Items without a direction take the next free direction clockwise from north
     */
    void SetItems( const CMenuModel& model, UInt32 closeItemDirection, bool withCloseItem );

    /** The size of the measured label text of an item (two lines at most); a label has an estimated size until this is set */
    void SetLabelSizes( UInt32 index, Float32 width, Float32 height );

    /** Lays the ring out around the subject point and moves it into the safe area. 'hasSubject' false: a ring without a subject point (no tether) */
    void Place( const TPoint& subjectPoint, const CRect& safeArea, bool portraitLabels, bool hasSubject = true );

    TRadialMenuStyle GetStyle( void ) const;
    TRadialMenuPlacement GetPlacement( void ) const;

    /** The number of items of the model the layout took (at most MAX_ITEMS) */
    UInt32 GetItemCount( void ) const;

    /** Whether the item of the index is on the ring */
    bool IsItemPlaced( UInt32 index ) const;

    /** The number of sectors: 8 for compass placement, the number of items for even placement */
    UInt32 GetSectorCount( void ) const;

    /** The item of a sector, -1 for an empty sector */
    Int32 GetSectorItem( UInt32 sector ) const;

    /** The sector of an item, -1 when it is not placed */
    Int32 GetItemSector( UInt32 index ) const;

    /** The angle of the middle of a sector */
    Float32 GetSectorAngle( UInt32 sector ) const;

    /** Half the angular width of a sector */
    Float32 GetSectorHalfWidth( void ) const;

    TPoint GetHubCentre( void ) const;
    Float32 GetHubRadius( void ) const;

    TPoint GetSubjectPoint( void ) const;
    bool HasSubject( void ) const;

    /** The hub is not on the subject point */
    bool IsMoved( void ) const;

    /** Whether a tether is drawn: the ring moved and it has a subject */
    bool HasTether( void ) const;

    /** On the hub rim towards the subject */
    TPoint GetTetherStart( void ) const;

    /** The drawn body of the item: the tile, the circle, or for a wedge the square around its icon */
    CRect GetItemRect( UInt32 index ) const;

    CRect GetLabelRect( UInt32 index ) const;

    /** The alignment of the label text in its rectangle: -1 left, 0 centre, 1 right */
    Int32 GetLabelAlignment( UInt32 index ) const;

    Float32 GetItemAngle( UInt32 index ) const;

    /** Path data of the annular sector of an item, in the units of the wedge drawing (GetWedgeRect()); empty when the item is not placed */
    void GetWedgeOutline( UInt32 index, CString& pathData ) const;

    /** Path data of a sector (also an empty one): its outline, the inset outline of its well and the band of its outer rim */
    const CString& GetSectorOutline( UInt32 sector ) const;
    const CString& GetSectorWell( UInt32 sector ) const;
    const CString& GetSectorEdge( UInt32 sector ) const;

    /** The rectangle the wedge drawings are drawn in with VECTORFIT_UNITS: the square around the outer circle */
    CRect GetWedgeRect( void ) const;

    /** Inner and outer radius of the wedges after the fit */
    Float32 GetWedgeInner( void ) const;
    Float32 GetWedgeOuter( void ) const;

    /** Everything, labels included */
    CRect GetBounds( void ) const;

    /** The radius beyond which a press is outside (apart from the label rectangles) */
    Float32 GetOuterLimit( void ) const;

    /** The scale the ring was given to fit the safe area: 1 when it fits as it is */
    Float32 GetFitScale( void ) const;

    /** Even the smallest ring does not fit the safe area */
    bool IsNoRoom( void ) const;

    /** The unit vector of an angle in screen coordinates (y down) */
    static TPoint DirectionOf( Float32 angle );

    /** The angle of a vector in screen coordinates, 0 is north, clockwise, in [0, 2 pi) */
    static Float32 AngleOf( Float32 dx, Float32 dy );

    private:

    void Compute( const TPoint& hub, Float32 scale );
    void ComputeBounds( void );
    void Translate( Float32 dx, Float32 dy );
    void MakeSectorPaths( void );
    void PlaceLabel( UInt32 index );
    void SeparateLabels( void );

    private:

    CMenuMetrics::CSizes m_sizes;
    TRadialMenuStyle m_style;
    TRadialMenuPlacement m_placement;
    UInt32 m_itemCount;
    UInt32 m_sectorCount;
    Int32 m_sectorItem[ MAX_ITEMS ];
    Int32 m_itemSector[ MAX_ITEMS ];
    Float32 m_labelWidth[ MAX_ITEMS ];
    Float32 m_labelHeight[ MAX_ITEMS ];
    CRect m_itemRect[ MAX_ITEMS ];
    CRect m_labelRect[ MAX_ITEMS ];
    Int32 m_labelAlign[ MAX_ITEMS ];
    CString m_sectorOutline[ MAX_ITEMS ];
    CString m_sectorWell[ MAX_ITEMS ];
    CString m_sectorEdge[ MAX_ITEMS ];
    CRect m_bounds;
    TPoint m_hub;
    TPoint m_subject;
    Float32 m_scale;
    Float32 m_ringRadius;
    Float32 m_itemSide;
    Float32 m_hubRadius;
    Float32 m_wedgeInner;
    Float32 m_wedgeOuter;
    Float32 m_outerLimit;
    bool m_portraitLabels;
    bool m_hasSubject;
    bool m_moved;
    bool m_noRoom;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CRADIALLAYOUT_H ? */
