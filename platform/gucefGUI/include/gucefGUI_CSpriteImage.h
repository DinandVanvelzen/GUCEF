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

#ifndef GUCEF_GUI_CSPRITEIMAGE_H
#define GUCEF_GUI_CSPRITEIMAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_IMAGE_CSPRITEPLAYER_H
#include "gucefIMAGE_CSpritePlayer.h"
#define GUCEF_IMAGE_CSPRITEPLAYER_H
#endif /* GUCEF_IMAGE_CSPRITEPLAYER_H ? */

#ifndef GUCEF_IMAGE_CSPRITESHEETSET_H
#include "gucefIMAGE_CSpriteSheetSet.h"
#define GUCEF_IMAGE_CSPRITESHEETSET_H
#endif /* GUCEF_IMAGE_CSPRITESHEETSET_H ? */

#ifndef GUCEF_GUI_CIMAGEFRAME_H
#include "gucefGUI_CImageFrame.h"
#define GUCEF_GUI_CIMAGEFRAME_H
#endif /* GUCEF_GUI_CIMAGEFRAME_H ? */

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
 *  A picture that plays an animated sprite sheet (IMAGE::CSpriteSheet). Registered as "SpriteImage". Source is the VFS path of the
 *  sidecar of any size of the sprite; the other sizes beside it are found by their names.
 *
 *  The widget shows the smallest size that has the pixels it covers on the screen, as far as the budget of the context goes
 *  (CGUIContext::GetSpriteImages()), and reads only the pages it draws from. A sprite that is not visible stands still and leaves
 *  its memory to the others. Its frames are trimmed: they are drawn where they were in the whole frame, so nothing moves that
 *  should not. The edges of a frame are at whole logical pixels, so at another size than its own a trimmed edge can be half a pixel off.
 *
 *  Time starts with the first picture. AnimationEndedEvent comes when a sprite that plays once has shown its last frame, and
 *  SpriteEventPassedEvent for every event of the sprite (GetSheets()->GetAnimation().AddEvent(), before the first picture or a
 *  Restart()) that was passed.
 *
 *  Properties: Source, PlayMode (Auto: as the sheet says; Once, Loop, PingPong), Angle (degrees the subject is turned counter clockwise,
 *  seen from above; the nearest direction shows), Speed (1 is as it was made), Paused, ReducedMotion (the first frame, as a still), ScaleMode
 *  (Fit, Stretch, None, Integer, Center; a picture that is not scaled has the size of the largest sheet), Tint, BackgroundColour. The fills
 *  and the tiles of an ImageFrame are not for sprites. Runtime: Image and SubRect say where the frame is. A driver that draws
 *  an ImageFrame with a widget of its own, not with CWidgetPainter, has only these: it shows the trimmed frame without its margin.
 */
class GUCEF_GUI_PUBLIC_CPP CSpriteImage : public CImageFrame
{
    public:

    static const CORE::CEvent SpriteEventPassedEvent;
    typedef CORE::TCloneableString TSpriteEventPassedEventData;     /**< the name of the event */

    static void RegisterEvents( void );

    public:

    CSpriteImage( void );

    virtual ~CSpriteImage();

    /** The sprite in all its sizes, NULL without one; shared by all widgets of the context that show it */
    IMAGE::TSpriteSheetSetPtr GetSheets( void ) const;

    /** Why there is no picture, empty when nothing is wrong */
    const CString& GetProblem( void ) const;

    /** Plays from the start */
    void Restart( void );

    /** The frame, the direction and whether it is done */
    const IMAGE::CSpritePlayer& GetPlayer( void ) const;

    /** The sheet that shows, NULL while there is no picture */
    const IMAGE::CSpriteSheet* GetShownSheet( void ) const;

    /**
     *  What to draw in 'area': the image, the part of it and where that goes. False while there is no picture
     */
    bool GetPicture( const CRect& area, CString& image, CRect& source, CRect& target ) const;

    /** The size of a whole frame of the largest sheet */
    virtual bool GetNaturalSize( Int32& width, Int32& height ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name this widget type is registered under: what GetType() of the widgets of this class says */
    static const char* GetRegisteredTypeName( void ) { return "SpriteImage"; }

    static CWidget* Create( void );

    protected:

    virtual void OnPropertyChanged( EWidgetProperty property, const CString& oldValue, const CString& newValue ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnUpdate( UInt32 deltaInMs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool NeedsUpdate( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CSpriteImage( const CSpriteImage& src );
    CSpriteImage& operator=( const CSpriteImage& src );

    void Open( const CString& path );
    void ApplyPlayMode( void );

    /** Picks the size that suits the room of the widget and holds it; false while there is no room */
    bool HoldTier( void );

    /** Gives the page and the size back */
    void LetGoOfPage( void );
    void LetGo( void );

    void Advance( UInt32 deltaInMs );

    /** Locks the page of the frame of the player and says that it changed */
    void ShowFrame( void );

    /** Where the whole frame goes in 'area' */
    CRect GetWholeRect( const CRect& area ) const;

    void Report( const CString& problem );

    private:

    IMAGE::TSpriteSheetSetPtr m_sheets;
    IMAGE::CSpritePlayer m_player;
    const IMAGE::CSpriteSheet* m_sheet;         /**< of m_sheets, held; NULL for none */
    const IMAGE::CSpriteSheet::SFrame* m_shown; /**< of m_sheet, its page is locked; NULL for none */
    CString m_shownImage;                       /**< the image of that page */
    UInt32 m_wantedWidth;                       /**< in pixels of the screen, what m_sheet was chosen for */
    UInt32 m_wantedHeight;
    UInt64 m_wantedBudget;
    UInt64 m_heldBytes;                         /**< what all sprites held when m_sheet was chosen */
    bool m_isSmaller;                           /**< the budget had no room for the size that was wanted */
    Float64 m_timeRest;                         /**< the part of a millisecond that Speed left */
    CString m_problem;
    bool m_reported;                            /**< the log has a problem of this sprite */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CSPRITEIMAGE_H ? */
