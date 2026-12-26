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

#ifndef GUCEF_GUI_CDRAWSURFACE_H
#define GUCEF_GUI_CDRAWSURFACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CGUIEFFECT_H
#include "gucefGUI_CGuiEffect.h"
#define GUCEF_GUI_CGUIEFFECT_H
#endif /* GUCEF_GUI_CGUIEFFECT_H ? */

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
 *  A widget the application draws on with simple 2D commands: rectangles, lines, (parts of) images,
 *  text, points and clipping. The commands are kept as a list; every driver turns the list into its own
 *  drawing, so the same code draws on every backend. Coordinates are relative to the widget.
 *
 *  Typical use, every frame or when something changes: Clear(), the drawing calls, Commit().
 *
 *  An overlay is drawn over the committed commands and replaced on its own: BeginOverlay(), the drawing calls,
 *  CommitOverlay() hands the committed commands with the new overlay after them to the driver, without drawing the
 *  commands under it again (a crosshair or a hover that follows the pointer over a drawing that stays). A Commit()
 *  after a BeginOverlay() hands both over at once; a Commit() without one has no overlay.
 *  Properties: BackgroundColour, Clip (true: nothing is drawn outside the widget).
 */
class GUCEF_GUI_PUBLIC_CPP CDrawSurface : public CWidget
{
    public:

    enum ECommandType
    {
        COMMAND_FILLRECT    = 0 ,
        COMMAND_STROKERECT  = 1 ,
        COMMAND_LINE        = 2 ,
        COMMAND_IMAGE       = 3 ,
        COMMAND_TEXT        = 4 ,
        COMMAND_POINTS      = 5 ,
        COMMAND_PUSHCLIP    = 6 ,
        COMMAND_POPCLIP     = 7 ,
        COMMAND_VECTOR      = 8 ,
        COMMAND_EFFECT      = 9
    };

    /** How the units of a drawing are placed in the rectangle of a vector command */
    enum EVectorFit
    {
        VECTORFIT_UNITS     = 0 ,   /**< a unit of the drawing is a logical pixel of the rectangle (drawings that take their size as parameters) */
        VECTORFIT_STRETCH   = 1 ,   /**< the drawing fills the rectangle, each direction scaled on its own */
        VECTORFIT_CONTAIN   = 2     /**< the drawing keeps its proportions and is centred in the rectangle */
    };

    struct SPoint
    {
        Int32 x;
        Int32 y;
    };
    typedef GUCEF::vector< struct SPoint > TPointVector;

    /**
     *  What a painter says about a text command, for checkers such as CLayoutLint; drivers ignore them.
     *  Elided: the text was shortened to its room with "..." (the cut is visible). Scrollable: the text is in a view
     *  that scrolls on that axis, so a cut at the edge of the view is not silent. Numeric: the text is a number,
     *  which must never be elided or clipped
     */
    enum ETextFlags
    {
        TEXTFLAG_NONE           = 0 ,
        TEXTFLAG_ELIDED         = 1 ,
        TEXTFLAG_SCROLLABLE_X   = 2 ,
        TEXTFLAG_SCROLLABLE_Y   = 4 ,
        TEXTFLAG_SCROLLABLE     = 6 ,   /**< both axes */
        TEXTFLAG_NUMERIC        = 8
    };

    class GUCEF_GUI_PUBLIC_CPP SCommand
    {
        public:

        ECommandType type;
        CRect rect;             /**< fill, stroke, the target of an image, the clip */
        CRect source;           /**< the part of the image, empty for all of it */
        Int32 x0;               /**< a line from (x0,y0) to (x1,y1); the pen position of text; the fit of a vector (EVectorFit) */
        Int32 y0;               /**< for a vector: the vector revision of the context (CGUIContext::GetVectorRevision()) when it was painted */
        Int32 x1;
        Int32 y1;
        Int32 thickness;
        CColour colour;         /**< colour of fills, lines, points and text; the tint of an image */
        CString image;          /**< image name (registered with the context, or a VFS path); the name of the drawing of a vector; the name of an effect */
        CString font;
        CString text;           /**< the text; the parameters of a vector ('name=value' pairs joined with ';') */
        TPointVector points;
        UInt32 textFlags;       /**< ETextFlags of a text command */
        CRect textArea;         /**< the room a text was fitted to (the label, the cell, the row); empty when not said */
        CEffectParameters effect;   /**< the textures and numbers of an effect command */

        SCommand( void );
    };
    typedef SCommand TCommand;
    typedef GUCEF::vector< TCommand > TCommandVector;

    CDrawSurface( void );

    CDrawSurface( const CString& widgetTypeName );

    virtual ~CDrawSurface();

    /** Starts a new drawing */
    void Clear( void );

    void FillRect( const CRect& rect, const CColour& colour );

    void StrokeRect( const CRect& rect, const CColour& colour, Int32 thickness = 1 );

    void DrawLine( Int32 x0, Int32 y0, Int32 x1, Int32 y1, const CColour& colour, Int32 thickness = 1 );

    /** Draws the 'source' part of the image (all of it when empty) into 'target', scaled to fit, multiplied by 'tint' */
    void DrawImage( const CString& image, const CRect& target, const CRect& source = CRect(), const CColour& tint = CColour( 255, 255, 255, 255 ) );

    /**
     *  Draws a vector drawing registered with the context (CGUIContext::RegisterVectorDrawing()) in 'target': the drawing is made into a
     *  mesh of triangles at the real pixel size of the target and never becomes a picture. 'parameters' are 'name=value' pairs joined with ';'
     *  that the drawing reads (state, size, colours); 'tint' multiplies the colours of the drawing
     */
    void DrawVector( const CString& drawing, const CRect& target, const CString& parameters = CString::Empty, EVectorFit fit = VECTORFIT_UNITS, const CColour& tint = CColour( 255, 255, 255, 255 ) );

    /**
     *  Draws a GPU effect registered with the context (CGUIContext::RegisterEffect()) over 'target': the fragment program of the
     *  effect computes every pixel of the rectangle, with the textures and numbers of 'parameters' (CGuiEffect::MakeParameters()).
     *  The alpha of 'tint' is the opacity. Nothing is drawn where the effect is not available (CGUIContext::IsEffectAvailable()):
     *  check that first and draw another way otherwise
     */
    void DrawEffect( const CString& effect, const CRect& target, const CEffectParameters& parameters, const CColour& tint = CColour( 255, 255, 255, 255 ) );

    /** Draws one line of text with its top left at (x,y) */
    void DrawString( const CString& font, const CString& text, Int32 x, Int32 y, const CColour& colour );

    /** Single pixels in one colour */
    void DrawPoints( const TPointVector& points, const CColour& colour );

    void PushClip( const CRect& rect );

    void PopClip( void );

    /** Hands the drawing to the driver, with the overlay drawn since a BeginOverlay() after the Clear(); until then the previous one stays */
    void Commit( void );

    /** The drawing calls that follow, up to CommitOverlay() or Commit(), draw the overlay */
    void BeginOverlay( void );

    /** Hands the committed commands with the overlay drawn since BeginOverlay() after them to the driver; the commands under it stay as they are */
    void CommitOverlay( void );

    /** Whether the drawing calls draw the overlay (between BeginOverlay() and CommitOverlay() or Commit()) */
    bool IsDrawingOverlay( void ) const;

    /** The number of committed commands under the overlay: the overlay is the rest of GetCommands() */
    UInt32 GetOverlayStart( void ) const;

    /** The committed drawing */
    const TCommandVector& GetCommands( void ) const;

    /** Goes up with every Commit() and CommitOverlay() */
    UInt32 GetRevision( void ) const;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    static CWidget* Create( void );

    private:

    CDrawSurface( const CDrawSurface& src );
    CDrawSurface& operator=( const CDrawSurface& src );

    /** Where the drawing calls add their command: the drawing or the overlay */
    void AddCommand( const TCommand& command );

    void CommitRevision( void );

    private:

    TCommandVector m_building;
    TCommandVector m_overlay;       /**< the overlay drawn since BeginOverlay(); its capacity is kept */
    TCommandVector m_committed;     /**< the committed drawing, then the committed overlay */
    UInt32 m_overlayStart;          /**< the commands of m_committed before the overlay */
    bool m_drawingOverlay;
    bool m_overlayBegun;            /**< BeginOverlay() was called since the last Clear() or commit */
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

#endif /* GUCEF_GUI_CDRAWSURFACE_H ? */
