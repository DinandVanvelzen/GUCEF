/*
 *  Launcher: product launcher and updater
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

#ifndef LAUNCHER_CHEROPANELFORM_H
#define LAUNCHER_CHEROPANELFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_PRODMAN_CICONTENTFEED_H
#include "gucefPRODMAN_CIContentFeed.h"
#define GUCEF_PRODMAN_CICONTENTFEED_H
#endif /* GUCEF_PRODMAN_CICONTENTFEED_H ? */

#ifndef GUCEF_PRODMAN_CCONTENTHEROIMAGE_H
#include "gucefPRODMAN_CContentHeroImage.h"
#define GUCEF_PRODMAN_CCONTENTHEROIMAGE_H
#endif /* GUCEF_PRODMAN_CCONTENTHEROIMAGE_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The hero panel of the launcher shell (PatcherLauncher design sections 3.1, 6.1 and 6.2): the artwork of the selected product
 *  with its logo, name and description, the accent bar in the accent colour of the product, a badge when a store manages the
 *  product and a line of notice (loading, offline). The art comes from the content feed (PRODMAN::CIContentFeed), never
 *  from the binary: the hero image whose aspect ratio is nearest to the panel is chosen again whenever the panel changes shape
 *  (the window follows the real resolution, ultrawide too), covers the panel without stretching (CHeroArtPlacement keeps the
 *  focal point of the image visible), and the logo and the text go in the safe area of the image, moved along with the crop.
 *
 *  An image that is missing, cannot be decoded or is oversized is skipped (the panel then shows its plain surface) and logged,
 *  never an error to the player; a pack refresh (ContentChangedEvent of the feed) shows the new art in place. Without art the
 *  panel is the plain theme with the name of the product.
 *
 *  The paths of the pack are relative to the art mount (SetArtBasePath(), a VFS folder). For the thread of the GUI.
 */
class CHeroPanelForm : public GUI::CFormEx
{
    public:

    /** The tint of the accent bar when the product has no accent colour of its own */
    static const char* const DefaultAccentColour;

    CHeroPanelForm( void );

    explicit CHeroPanelForm( GUI::CIGUIContext* context );

    virtual ~CHeroPanelForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    /** The content feed the art comes from (shared, may be empty for none); the panel follows its ContentChangedEvent */
    void SetContentFeed( const PRODMAN::CContentFeedPtr& feed );

    /** The VFS folder the paths of the pack are relative to */
    void SetArtBasePath( const CORE::CString& vfsFolder );

    /** The product shown: its id (for the art), its name and description (for the text) */
    void SetProduct( const CORE::CString& productId, const CORE::CString& name, const CORE::CString& description );

    const CORE::CString& GetProductId( void ) const;

    /** The text of the badge of a store-managed product ("Managed by Steam"); empty for no badge */
    void SetStoreBadge( const CORE::CString& text );

    /** A line of notice at the lower left (loading, offline); empty for none. 'failure' makes it the colour of a failure */
    void SetNotice( const CORE::CString& text, bool failure );

    /** The height of a line of text of the theme: the heights of the texts follow it */
    void SetLineHeight( Int32 lineHeight );

    /** Looks at the panel again: the art for the shape it has now. The form does this by itself on a change of size, product and art */
    void Refresh( void );

    // ---- what is shown, for the shell and the tests --------------------------------------------------------------

    /** The VFS path of the hero image that is shown, empty for none */
    const CORE::CString& GetShownHeroPath( void ) const;

    bool IsHeroShown( void ) const;

    /** The crop of the image that covers the panel, in image pixels */
    bool GetCrop( Int32& x, Int32& y, UInt32& width, UInt32& height ) const;

    /** The safe area in panel pixels: where the logo and the text are */
    void GetSafeArea( Int32& x, Int32& y, UInt32& width, UInt32& height ) const;

    bool IsLogoShown( void ) const;

    /** The accent colour of the product ("#RRGGBB"), empty without art */
    const CORE::CString& GetAccentColourText( void ) const;

    /** How many images were skipped because they could not be used */
    UInt32 GetSkippedImageCount( void ) const;

    /** How often the placement was worked out */
    UInt32 GetLayoutCount( void ) const;

    CORE::CString GetNameText( void );

    CORE::CString GetNoticeText( void );

    CORE::CString GetBadgeText( void );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CHeroPanelForm > TEventCallback;

    void OnFeedChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFrameStarted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void Initialize( void );
    void BuildLayout( CORE::CDataNode& layout );
    void ApplyLayout( UInt32 panelWidth, UInt32 panelHeight );
    bool LoadImagePath( const CORE::CString& path, UInt32& width, UInt32& height );
    CORE::CString MakePath( const CORE::CString& relativePath ) const;
    void SetPlacement( const char* widgetName, Int32 x, Int32 y, Int32 width, Int32 height );
    void SetLabel( const char* widgetName, const CORE::CString& text, bool shown );

    CHeroPanelForm( const CHeroPanelForm& src );                /**< not implemented */
    CHeroPanelForm& operator=( const CHeroPanelForm& src );     /**< not implemented */

    PRODMAN::CContentFeedPtr m_feed;
    CORE::CString m_artBasePath;
    CORE::CString m_productId;
    CORE::CString m_name;
    CORE::CString m_description;
    CORE::CString m_storeBadge;
    CORE::CString m_notice;
    bool m_noticeFailure;
    Int32 m_lineHeight;
    CORE::CString m_shownHeroPath;
    CORE::CString m_brokenPath;
    bool m_heroShown;
    bool m_logoShown;
    CORE::CString m_shownLogoPath;
    CORE::CString m_accent;
    Int32 m_cropX;
    Int32 m_cropY;
    UInt32 m_cropWidth;
    UInt32 m_cropHeight;
    Int32 m_safeX;
    Int32 m_safeY;
    UInt32 m_safeWidth;
    UInt32 m_safeHeight;
    UInt32 m_lastPanelWidth;
    UInt32 m_lastPanelHeight;
    UInt64 m_lastRevision;
    bool m_dirty;
    bool m_frameSubscribed;
    UInt32 m_skipped;
    UInt32 m_layoutCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_CHEROPANELFORM_H ? */
