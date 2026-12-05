/*
 *  gucefPRODMANGUI: GUCEF module providing the product forms of a launcher and updater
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

#ifndef GUCEF_PRODMANGUI_CPRODUCTLISTFORM_H
#define GUCEF_PRODMANGUI_CPRODUCTLISTFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTMANAGER_H
#include "gucefPRODMAN_CProductManager.h"
#define GUCEF_PRODMAN_CPRODUCTMANAGER_H
#endif /* GUCEF_PRODMAN_CPRODUCTMANAGER_H ? */

#ifndef GUCEF_PRODMAN_CICONTENTFEED_H
#include "gucefPRODMAN_CIContentFeed.h"
#define GUCEF_PRODMAN_CICONTENTFEED_H
#endif /* GUCEF_PRODMAN_CICONTENTFEED_H ? */

#ifndef GUCEF_PRODMANGUI_CPRODUCTTEXTS_H
#include "gucefPRODMANGUI_CProductTexts.h"
#define GUCEF_PRODMANGUI_CPRODUCTTEXTS_H
#endif /* GUCEF_PRODMANGUI_CPRODUCTTEXTS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMANGUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The products of a catalogue and their children (expansions, add-ons, mods) as a list or a tree: an icon (a gucefGUI image
 *  by VFS path or alias), the name, and a badge for the state of the product, with selection.
 *
 *  Two looks: STYLE_LIST has a row per product (icon, name, the badge as a word on a coloured pill, a thin progress bar while
 *  the product transfers), STYLE_RAIL is the narrow vertical column of a launcher (the icon, a small badge with a symbol on its
 *  corner, the name and the state as tooltip). In tree mode (the default) a product with children has a button that opens or
 *  closes them, and the children are indented below it; with SetTreeMode( false ) every product is a row of the same level.
 *
 *  Badges: every state of CProductStatus has its own (CProductListForm::EBadge): not installed, update available, queued,
 *  downloading, verifying, applying, repairing, ready, running, failed, unavailable, paused, and for a product that is not owned
 *  purchasable (for sale) and locked. The state is carried by the word or symbol of the badge and by its colour, never by the
 *  colour alone; the text on a badge is the black or white with the higher contrast with it. A product with children takes the
 *  state of the family (the aggregate state) when something in it needs attention.
 *
 *  Input: a row is a button, so Tab, the arrow keys and a controller reach every product through the spatial navigation of the
 *  context and a click, Enter or Accept activates it; Right opens the children of a product and Left closes them or goes to the
 *  parent. A row that gets the keyboard focus is selected (SetSelectOnFocus( false ) turns that off) and shows a focus ring that
 *  does not depend on the theme. SelectionChangedEvent and ProductActivatedEvent carry the product id.
 *
 *  Updates: with a CProductManager (SetProductManager()) the form follows ProductStatusChangedEvent for the one product that
 *  changed and ProductListChangedEvent for products that came or went; with the application as the source SetProducts(),
 *  UpdateStatus() and RemoveProduct() do the same. A change touches the row of the product that changed: rows are made and
 *  taken away for the products that came and went and the other rows stay as they are.
 *
 *  The sizes follow the font of the theme. The texts come from the table of the module (CProductTexts). The form builds its
 *  layout in code and fills the placeholder it is given (Build( placeholder )) or is a widget of its own (Build()). The
 *  manager and the content feed are not owned and have to outlive the form or be taken away.
 *  The form is for the thread of the GUI.
 */
class GUCEF_PRODMANGUI_PUBLIC_CPP CProductListForm : public GUI::CFormEx
{
    public:

    static const CORE::CString ClassTypeName;

    static const CORE::CEvent SelectionChangedEvent;    /**< TCloneableString: the id of the selected product, empty when the selection was cleared */
    static const CORE::CEvent ProductActivatedEvent;    /**< TCloneableString: the id of the product the player clicked, or chose with Enter or Accept */

    static void RegisterEvents( void );

    enum EStyle
    {
        STYLE_LIST = 0  ,   /**< a row per product with the name and the badge as a word */
        STYLE_RAIL          /**< the vertical rail: icon and symbol badge, the name as tooltip */
    };
    typedef enum EStyle TStyle;

    /** The badge of a product: one per state, and the two ways a product can be out of reach */
    enum EBadge
    {
        BADGE_NOT_INSTALLED = 0 ,
        BADGE_UPDATE_AVAILABLE  ,
        BADGE_QUEUED            ,
        BADGE_DOWNLOADING       ,
        BADGE_VERIFYING         ,
        BADGE_APPLYING          ,
        BADGE_REPAIRING         ,
        BADGE_READY             ,
        BADGE_RUNNING           ,
        BADGE_FAILED            ,
        BADGE_UNAVAILABLE       ,
        BADGE_PAUSED            ,
        BADGE_PURCHASABLE       ,
        BADGE_LOCKED            ,
        BADGE_COUNT
    };
    typedef enum EBadge TBadge;

    CProductListForm( void );

    explicit CProductListForm( GUI::CIGUIContext* context );

    virtual ~CProductListForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form as a widget of its own in the context; false when it has no context */
    bool Build( void );

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    // ---- the products ---------------------------------------------------------------------------------------------

    /** Follows the products of the manager (not owned, NULL for none); the products are read at once */
    void SetProductManager( PRODMAN::CProductManager* manager );

    PRODMAN::CProductManager* GetProductManager( void ) const;

    /**
     *  Takes all products, in the order of the catalogue: the parent of a child is the one its status names. Products that were
     *  shown and are not in the list go, the products that are new come, the others keep their row and take the new status
     */
    void SetProducts( const PRODMAN::CProductStatus::TVector& statuses );

    /** Takes the status of one product; a product that is not shown yet comes (after its parent, else at the end). True when the row changed */
    bool UpdateStatus( const PRODMAN::CProductStatus& status );

    /** Takes a product and its children away */
    bool RemoveProduct( const CORE::CString& productId );

    void Clear( void );

    UInt32 GetProductCount( void ) const;

    bool HasProduct( const CORE::CString& productId ) const;

    bool GetProductStatus( const CORE::CString& productId, PRODMAN::CProductStatus& status ) const;

    /** The products that are in view (all of them in a flat list, those below open parents in a tree), top to bottom */
    UInt32 GetVisibleProductCount( void ) const;

    /** The id of the product at the place in view, empty beyond the end */
    CORE::CString GetVisibleProductId( UInt32 index ) const;

    // ---- icons ----------------------------------------------------------------------------------------------------

    /** The image of a product: the name of an image of the context or a VFS path; empty for none */
    void SetIconPath( const CORE::CString& productId, const CORE::CString& imageNameOrPath );

    CORE::CString GetIconPath( const CORE::CString& productId ) const;

    /**
     *  Takes the icons of the products from the content feed (the art of the content pack; its paths are relative to the
     *  folder of the pack, which is 'iconBasePath', a VFS path). The icons follow the feed when it changes. An icon set with
     *  SetIconPath() wins over the feed
     */
    void SetContentFeed( const PRODMAN::CContentFeedPtr& feed, const CORE::CString& iconBasePath );

    // ---- look and navigation --------------------------------------------------------------------------------------

    void SetStyle( TStyle style );

    TStyle GetStyle( void ) const;

    /** Children under their parent with buttons that open and close them (the default), or every product a row of one level */
    void SetTreeMode( bool tree );

    bool GetTreeMode( void ) const;

    /** Whether a product that gets the keyboard focus is selected (the default) */
    void SetSelectOnFocus( bool selectOnFocus );

    bool GetSelectOnFocus( void ) const;

    /** Opens or closes the children of a product; children are open at first */
    bool SetExpanded( const CORE::CString& productId, bool expanded );

    bool IsExpanded( const CORE::CString& productId ) const;

    // ---- selection ------------------------------------------------------------------------------------------------

    const CORE::CString& GetSelectedProductId( void ) const;

    /** Selects a product (its parents are opened so it is in view); an empty id clears the selection. False for a product that is not there */
    bool SelectProduct( const CORE::CString& productId );

    // ---- badges, as shown -----------------------------------------------------------------------------------------

    /** The badge of the status: the state, the aggregate state of a family that needs attention, the purchase state of a product that is not owned */
    static TBadge ComputeBadge( const PRODMAN::CProductStatus& status );

    /** The word of the badge */
    static CORE::CString GetBadgeText( TBadge badge, const CProductTexts& texts );

    /** The symbol of the badge: one or two characters of ASCII that stand for it where the word does not fit */
    static const char* GetBadgeSymbol( TBadge badge );

    /** The colour of the pill of the badge; every badge has its own */
    static GUI::CColour GetBadgeColour( TBadge badge );

    TBadge GetBadge( const CORE::CString& productId ) const;

    /** The text of the badge of the row as it is shown (the word, or the symbol in the rail) */
    CORE::CString GetBadgeShownText( const CORE::CString& productId );

    CORE::CString GetNameShownText( const CORE::CString& productId );

    /** The tooltip of the row: the name and the state */
    CORE::CString GetRowTooltip( const CORE::CString& productId );

    // ---- what is shown, for the shell and the tests ---------------------------------------------------------------

    /** The button of the row of a product, NULL for a product that is not in view */
    GUI::CWidget* GetRowWidget( const CORE::CString& productId );

    bool IsRowShown( const CORE::CString& productId );

    bool IsProgressShown( const CORE::CString& productId );

    bool IsEmptyStateShown( void );

    bool IsFocusRingShown( const CORE::CString& productId );

    /** The height of a row in pixels with the font of the theme and the style in use */
    Int32 GetRowHeight( void );

    /** How many rows were made, changed (their content brought in line) and taken away so far */
    UInt32 GetRowCreateCount( void ) const;

    UInt32 GetRowUpdateCount( void ) const;

    UInt32 GetRowRemoveCount( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    /** The destruction of the manager: the form lets go of it */
    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventId               ,
                           CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CProductListForm > TEventCallback;

    /** What the form keeps of one product (internal record): its status and the widgets of its row */
    struct SItem
    {
        PRODMAN::CProductStatus status;
        CORE::CString iconPath;
        CORE::CString feedIconPath;
        Int32 depth;
        bool expanded;
        bool hasChildren;
        bool visible;
        TBadge badge;
        GUI::CWidget* row;
        GUI::CWidget* ring;
        GUI::CWidget* icon;
        GUI::CWidget* name;
        GUI::CWidget* badgeBox;
        GUI::CWidget* badgeText;
        GUI::CWidget* expander;
        GUI::CWidget* progress;
        CORE::CString placedPosition;

        SItem( void );
    };
    typedef GUCEF::vector< SItem > TItemVector;

    void OnProductStatusChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnProductListChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnContentChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTextsChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void SubscribeToTexts( void );
    void OnRowActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRowInteraction( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRowNavigation( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnExpanderActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void BuildLayout( CORE::CDataNode& layout, bool asRoot );
    void PullProducts( void );
    Int32 FindItem( const CORE::CString& productId ) const;
    Int32 FindItemByWidget( const CORE::CNotifier* widget ) const;
    void Arrange( void );
    void ComputeTreeState( void );
    void MakeRow( SItem& item, UInt32 serial );
    void DestroyRow( SItem& item );
    void ApplyRow( SItem& item );
    void ApplyRowColours( SItem& item );
    void PlaceRow( SItem& item, Int32 y );
    void UpdateMetrics( void );
    void RefreshFeedIcons( void );
    CORE::CString IconPathFor( const SItem& item ) const;
    bool SelectItem( Int32 index, bool notify );
    CORE::CString GetRowTooltipFor( const SItem& item ) const;
    Int32 TextWidth( GUI::CWidget* widget, const CORE::CString& text ) const;
    bool IsSelected( const SItem& item ) const;

    CProductListForm( const CProductListForm& src );                /**< not implemented */
    CProductListForm& operator=( const CProductListForm& src );     /**< not implemented */

    PRODMAN::CProductManager* m_manager;
    PRODMAN::CContentFeedPtr m_feed;
    CORE::CString m_feedIconBase;
    TItemVector m_items;
    TStyle m_style;
    bool m_treeMode;
    bool m_selectOnFocus;
    CORE::CString m_selectedId;
    CORE::CString m_hoveredId;
    CORE::CString m_focusedId;
    UInt32 m_serial;
    Int32 m_fontLineHeight;
    Int32 m_iconSize;
    Int32 m_rowHeight;
    Int32 m_lineHeight;
    Int32 m_indentStep;
    bool m_layoutLoaded;
    UInt32 m_rowCreateCount;
    UInt32 m_rowUpdateCount;
    UInt32 m_rowRemoveCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMANGUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANGUI_CPRODUCTLISTFORM_H ? */
