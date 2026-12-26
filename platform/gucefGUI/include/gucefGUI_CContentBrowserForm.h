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
#ifndef GUCEF_GUI_CCONTENTBROWSERFORM_H
#define GUCEF_GUI_CCONTENTBROWSERFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_IFILESYSTEMACCESS_H
#include "gucefCORE_IFileSystemAccess.h"
#define GUCEF_CORE_IFILESYSTEMACCESS_H
#endif /* GUCEF_CORE_IFILESYSTEMACCESS_H ? */

#ifndef GUCEF_CORE_CGLOBPATTERN_H
#include "gucefCORE_CGlobPattern.h"
#define GUCEF_CORE_CGLOBPATTERN_H
#endif /* GUCEF_CORE_CGLOBPATTERN_H ? */

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_GUI_CITHUMBNAILPROVIDER_H
#include "gucefGUI_CIThumbnailProvider.h"
#define GUCEF_GUI_CITHUMBNAILPROVIDER_H
#endif /* GUCEF_GUI_CITHUMBNAILPROVIDER_H ? */

#ifndef GUCEF_GUI_CICONTENTITEMORDER_H
#include "gucefGUI_CIContentItemOrder.h"
#define GUCEF_GUI_CICONTENTITEMORDER_H
#endif /* GUCEF_GUI_CICONTENTITEMORDER_H ? */

#ifndef GUCEF_GUI_CICONTENTTYPERESOLVER_H
#include "gucefGUI_CIContentTypeResolver.h"
#define GUCEF_GUI_CICONTENTTYPERESOLVER_H
#endif /* GUCEF_GUI_CICONTENTTYPERESOLVER_H ? */

#ifndef GUCEF_GUI_CICONTENTITEMDECORATOR_H
#include "gucefGUI_CIContentItemDecorator.h"
#define GUCEF_GUI_CICONTENTITEMDECORATOR_H
#endif /* GUCEF_GUI_CICONTENTITEMDECORATOR_H ? */

#ifndef GUCEF_GUI_CBREADCRUMBBAR_H
#include "gucefGUI_CBreadcrumbBar.h"
#define GUCEF_GUI_CBREADCRUMBBAR_H
#endif /* GUCEF_GUI_CBREADCRUMBBAR_H ? */

#ifndef GUCEF_GUI_CIGRIDCONTEXTMENUPROVIDER_H
#include "gucefGUI_CIGridContextMenuProvider.h"
#define GUCEF_GUI_CIGRIDCONTEXTMENUPROVIDER_H
#endif /* GUCEF_GUI_CIGRIDCONTEXTMENUPROVIDER_H ? */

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

class CGridView;
class CTreeview;
class CScrollPanel;
class CPopupMenu;

/**
 *  A browser of folders and what is in them: a tree of the folders of the roots beside a list of the items of the folder
 *  that is open, shown as details (name, type, size, modified, sortable by its columns) or as thumbnails, with a filter line,
 *  a type filter, and back, forward and up.
 *
 *  The roots are file systems (CORE::IFileSystemAccess, AddRoot(), as in the file system dialogs: the VFS for the viewer,
 *  the file system of the computer, ...). The folders of the tree are read when they are opened. What the items are is the
 *  application's: an optional CIContentTypeResolver names the type of a path and a picture for it, an optional
 *  CIThumbnailProvider makes the thumbnails of the thumbnail view. The form asks for the thumbnails of the tiles in view
 *  only, and shows each when it arrives (ThumbnailReadyEvent of the provider): the GUI thread never waits for a thumbnail.
 *
 *  The filter line is a glob (CORE::CGlobPattern): letters in any case, and a text without wildcards finds the names that
 *  have it. The type filter lists the types of the files of the folder; choosing one shows the files of that type (and the
 *  folders). Folders come first, then the files, each by name, or by the column that was clicked.
 *
 *  Events: SelectionChangedEvent (no data, read GetSelection()), ItemActivatedEvent (TCloneableString with the path of the
 *  file: a double click or Enter on a file; on a folder these open it) and FolderChangedEvent (TCloneableString with the new
 *  folder). The thumbnail view realizes a tile for the items in view and a few more; Update() does it after the view scrolled
 *  or changed size, and the form calls it on every FrameStartedEvent of its context.
 *
 *  Keys: the list has the keys of a grid (arrows, Home, End, type to find, Enter); in the thumbnail view the arrows move
 *  the selection a tile (Up and Down a row), Home and End go to the first and the last, Enter opens, and Ctrl and Shift with a
 *  click add to the selection and extend it. Backspace goes up and Alt+Left and Alt+Right go back and forward.
 *
 *  Actions of the items (SetItemActions()): what the application offers for the files of a folder, as a context menu of the
 *  items: a right click on a row of the list or a tile (it selects the item when it was not selected), or the menu key and
 *  Shift+F10 in the list. Choosing one notifies ItemActionEvent with the id of the action; the items are the selection
 *  (GetSelectedPaths()). Without actions there is no menu.
 *
 *  Item state (SetItemDecorator()): what the application knows of the items beyond their type, from an optional
 *  CIContentItemDecorator: a disclosure chevron for an item that can be browsed into (at the end of the row of the details, in
 *  the corner of the tile), a spinner in its place while the item is busy, a warning over the icon of an item that failed, the
 *  accent colour, a small badge over the icon, a short label (a column of the details, under the thumbnail) and a status text
 *  (the tooltip). The form asks for the items in view only: when the folder is read, when the view scrolls to new items and
 *  when the decorator announces a change (CIContentItemDecorator::ItemsChangedEvent). The spinner turns on the frames of the
 *  context, and only while an item in view is busy. Without a decorator the form is what it is without this.
 *
 *  The form builds its layout in code, as a window (Build()) or in the place of a widget of another form (Build( placeholder )).
 */
class GUCEF_GUI_PUBLIC_CPP CContentBrowserForm : public CFormEx ,
                                                 private CIGridContextMenuProvider
{
    public:

    static const CORE::CEvent SelectionChangedEvent;
    static const CORE::CEvent ItemActivatedEvent;
    static const CORE::CEvent FolderChangedEvent;
    static const CORE::CEvent FolderActivatedEvent;     /**< TCloneableString with the path of a folder that was opened as an item: a double click or Enter on it (the folder is entered as well) */
    static const CORE::CEvent FilterChangedEvent;       /**< no data: the text of the filter line changed, read GetFilter() */
    static const CORE::CEvent ViewSwitchedEvent;        /**< no data: the person chose the other view with the switch, read IsAlternateViewActive() */
    static const CORE::CEvent ItemActionEvent;          /**< TCloneableString with the id of the action of SetItemActions() that was chosen for the selected items */

    static void RegisterEvents( void );

    enum EViewMode
    {
        VIEWMODE_DETAILS = 0    ,
        VIEWMODE_THUMBNAILS
    };

    /** What the thumbnail view uses */
    enum EThumbnailLayout
    {
        DEFAULT_THUMBNAIL_SIZE = 96     ,
        MIN_THUMBNAIL_SIZE = 32         ,
        MAX_THUMBNAIL_SIZE = 256        ,
        TILE_PADDING = 6                ,
        TILE_LABEL_HEIGHT = 24          ,
        TILE_BADGE_HEIGHT = 16          /**< the least height of the line under the name of a tile for the badge text; only while the form has an item decorator */
    };

    /** How the spinner of a busy item turns: the steps of a turn and the time of a step */
    enum ESpinnerLayout
    {
        SPINNER_FRAME_COUNT = 8     ,
        SPINNER_FRAME_TIME_IN_MS = 90
    };

    /** An item of the folder that is open */
    class GUCEF_GUI_PUBLIC_CPP SItem
    {
        public:

        CString name;
        CString path;               /**< a path of the file system of its root */
        bool isDirectory;
        bool hasSize;
        UInt64 size;
        bool hasModified;
        CORE::CDateTime modified;
        bool hidden;
        bool sidecar;               /**< a metadata file of another file (CIContentTypeResolver::IsSidecar()): listed only when sidecars are shown */
        Int32 rank;                 /**< the rank the order of the root gives it (CIContentItemOrder): lower first */
        CString typeName;
        CString iconName;
        UInt32 flags;               /**< CIContentItemDecorator::EItemFlags bits, as the decorator last said */
        CString badgeIconName;      /**< a small badge over the icon (a registered image, CIContentItemDecorator::BadgeCheck, BadgeCircle), empty for none */
        CString badgeText;          /**< a short label: a column of the details, under the thumbnail (cut with "..." when it does not fit) */
        CString statusText;         /**< the tooltip of the item */
        bool decorated;             /**< the decorator was asked for the item since its state last changed */

        SItem( void );

        bool operator==( const SItem& other ) const;
        bool operator!=( const SItem& other ) const;
    };
    typedef class SItem TItem;
    typedef GUCEF::vector< TItem > TItemVector;
    typedef GUCEF::vector< Int32 > TInt32Vector;

    CContentBrowserForm( void );

    explicit CContentBrowserForm( CIGUIContext* context );

    virtual ~CContentBrowserForm();

    /** Makes the form as a window of the context; false when it has no context */
    bool Build( const CString& title = "Content" );

    /** Makes the form in the place of 'placeholder', which it fills (as a settings page is built in its pane) */
    bool Build( CWidget* placeholder );

    /*
     *  What it browses
     */

    /** A file system to browse, with the folder it opens in (empty: its own start); the first root added is where the form starts */
    bool AddRoot( const CString& displayName, CORE::TFileSystemAccessPtr access, const CString& initialDirectory = CString::Empty );

    /** How many file systems the form browses and the display name of each, in the order they were added */
    UInt32 GetRootCount( void ) const;

    const CString& GetRootName( UInt32 index ) const;

    /** The maker of the thumbnails (not owned, NULL for none: the tiles show their type); it has to be there while the form has it */
    void SetThumbnailProvider( CIThumbnailProvider* provider );

    CIThumbnailProvider* GetThumbnailProvider( void ) const;

    /** The namer of the types (not owned, NULL for none: folders and the extensions of the files) */
    void SetContentTypeResolver( CIContentTypeResolver* resolver );

    CIContentTypeResolver* GetContentTypeResolver( void ) const;

    /**
     *  The decorator of the state of the items (not owned, NULL for none: nothing more than the type is shown); it has to be there
     *  while the form has it. The form subscribes to its ItemsChangedEvent and asks again for the items in view.
     */
    void SetItemDecorator( CIContentItemDecorator* decorator );

    CIContentItemDecorator* GetItemDecorator( void ) const;

    /**
     *  The width in pixels that the Name column of the details keeps in a narrow pane: a dozen characters of the font of the list.
     *  When the room is too small for the columns, Modified leaves the list first, then Size, then Type; the label of the decorations
     *  is never narrower than its longest word. The columns come back when the pane is wider.
     */
    Int32 GetNameMinimumWidth( void );

    /** How many items were asked of the decorator since the form was made (an item is asked again after a change) */
    UInt32 GetDecorationRequestCount( void ) const;

    /** Whether the spinner turns now: an item in view is busy; it is still while none is */
    bool IsSpinnerAnimating( void ) const;

    /** The step of the turn the spinners show, 0 to SPINNER_FRAME_COUNT - 1, and the time the spinners turned in total */
    UInt32 GetSpinnerFrame( void ) const;

    UInt32 GetSpinnerTimeInMs( void ) const;

    /**
     *  The segments of the folder that is open, from the root: its id is the path of the folder the segment names, its icon
     *  the one the decorator names for it (CIContentItemDecorator::GetSegmentIconName(); none without a decorator). For a
     *  CBreadcrumbBar of the application
     */
    CBreadcrumbBar::TItemVector GetBreadcrumbItems( void ) const;

    /*
     *  Navigation
     */

    /** Goes to a folder of a root (by its display name, empty for the current root; an empty directory is the start of the root); false when it is not a folder */
    bool NavigateTo( const CString& rootName, const CString& directory );

    bool GoBack( void );

    bool GoForward( void );

    bool GoUp( void );

    /*
     *  A second view of the same content: one root named as the alternate view. The tool bar then has a switch of two choices
     *  (the labels are those given: "Files" and "Resources" in the workbench), the form remembers the folder of the files view,
     *  and the switch takes the person between the two. The roots stay what they are; the alternate root is a file system like the rest.
     */

    /** Names the root (by its display name) as the alternate view and shows the switch; false when there is no such root */
    bool SetAlternateRoot( const CString& rootName, const CString& normalLabel, const CString& alternateLabel );
    const CString& GetAlternateRootName( void ) const;
    bool IsAlternateViewActive( void ) const;
    /** Gives a root (by its display name) an order of its own for the items that are listed by name: NULL for none; the order is not owned */
    bool SetRootOrder( const CString& rootName, CIContentItemOrder* order );
    /** Goes to the alternate root (its start) or back to where the files view was; the switch follows. No event: the caller asked */
    void SetAlternateViewActive( bool active );

    /**
     *  The part of the width the tree of the folders takes beside the items (0.25 by default; the alternate view has its own).
     *  A browser in a narrow panel whose folders are the subject (a tree of joints) gives the tree more. Clamped to 0.1 .. 0.9;
     *  0 is the default
     */
    void SetFolderShare( Float32 share );
    Float32 GetFolderShare( void ) const;

    /** Reads the folder again */
    void Refresh( void );

    const CString& GetCurrentRootName( void ) const;

    const CString& GetCurrentDirectory( void ) const;

    /*
     *  The view
     */

    void SetViewMode( EViewMode mode );

    EViewMode GetViewMode( void ) const;

    /** The longest side of the thumbnails in pixels, kept between MIN_THUMBNAIL_SIZE and MAX_THUMBNAIL_SIZE; thumbnails of another size are asked for again */
    void SetThumbnailSize( UInt32 size );

    UInt32 GetThumbnailSize( void ) const;

    /** The filter line: a glob; empty for everything */
    void SetFilter( const CString& glob );

    const CString& GetFilter( void ) const;

    /** Applies the filters again, for a decorator that answers CIContentItemDecorator::IsItemListed() differently from now on */
    void RefreshFilter( void );

    /** Only the files of the type (and the folders); empty for all types */
    void SetTypeFilter( const CString& typeName );

    const CString& GetTypeFilter( void ) const;

    /** The types the type filter offers: those of the files of the folder, ordered */
    const CString::StringVector& GetTypeFilterChoices( void ) const;

    void SetShowHidden( bool showHidden );

    bool GetShowHidden( void ) const;

    /** Shows the sidecars (the metadata files that belong to an asset: Unity .meta, Godot .import) or hides them; they are hidden at first */
    void SetShowSidecars( bool showSidecars );

    bool GetShowSidecars( void ) const;

    /** How many sidecars the open folder holds that the listing leaves out now */
    UInt32 GetHiddenSidecarCount( void ) const;

    /** Brings the thumbnail tiles up to date after the view scrolled or changed size; only the tiles in view and a row more are made */
    void Update( UInt32 deltaInMs );

    /*
     *  What is listed and chosen
     */

    /** The items that pass the filters, in the order of the list */
    UInt32 GetListedCount( void ) const;

    const TItem& GetListedItem( UInt32 index ) const;

    /** The names of the listed items in order, with "/" after the folders */
    CString::StringVector GetListedNames( void ) const;

    /** The selected items, as indices of the listed items in ascending order */
    TInt32Vector GetSelection( void ) const;

    bool SelectItems( const TInt32Vector& items );

    /** Selects the listed items with these names (as GetListedNames() gives them) */
    bool SelectNames( const CString::StringVector& names );

    /** The paths of the selected items */
    CString::StringVector GetSelectedPaths( void ) const;

    /** Opens an item as a double click does: a folder is entered, for a file ItemActivatedEvent is notified */
    bool ActivateItem( UInt32 index );

    /** The actions of the context menu of the files ("Open", ...); empty (the default): no menu */
    void SetItemActions( const TContextMenuItemVector& actions );
    const TContextMenuItemVector& GetItemActions( void ) const;

    /** Opens the context menu of the selected items at a position of the context, as a right click does; false without actions, selection or files */
    bool OpenItemActions( Int32 x, Int32 y );

    /** Whether the context menu of the items is open */
    bool IsItemActionsOpen( void ) const;

    /** Chooses an action for the selected items as the menu does: ItemActionEvent; false for an action that is not offered or not enabled */
    bool ChooseItemAction( const CString& actionId );

    /** The thumbnail view: how many tiles are made now, and the picture of a tile (NULL while it has none) */
    UInt32 GetRealizedTileCount( void ) const;

    /** Whether a thumbnail arrived for the path at the current size */
    bool HasThumbnail( const CString& path ) const;

    /** How many thumbnails were asked of the provider, and how many were answered with a picture, since the form was made */
    UInt32 GetThumbnailRequestCount( void ) const;

    /** The room of a tile of the current size and the number of tiles in a row of the thumbnail view as it is laid out now */
    UInt32 GetTilesPerRow( void ) const;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    class SRoot
    {
        public:

        CString name;
        CORE::TFileSystemAccessPtr access;
        CString initialDirectory;
        CString topDirectory;
        CIContentItemOrder* order;   /**< not owned, NULL for none */

        SRoot( void )
            : name()
            , access()
            , initialDirectory()
            , topDirectory()
            , order( GUCEF_NULL )
        {}
    };
    typedef GUCEF::vector< SRoot > TRootVector;

    struct SLocation
    {
        UInt32 root;
        CString directory;
    };
    typedef GUCEF::vector< SLocation > TLocationVector;

    /** A folder in the tree */
    class STreeNode
    {
        public:

        CString treePath;           /**< the path of the item in the tree widget */
        CString label;
        Int32 parent;               /**< index in m_tree, -1 for the node of a root */
        bool isPlaceholder;         /**< the "..." that makes the arrow of a folder that was not read yet */
        bool loaded;
        bool removed;               /**< a placeholder that was replaced by the folders that were read */
        SLocation location;

        STreeNode( void )
            : treePath()
            , label()
            , parent( 0 )
            , isPlaceholder( false )
            , loaded( false )
            , removed( false )
            , location()
        {}
    };
    typedef GUCEF::vector< STreeNode > TTreeNodeVector;

    /** A tile of the thumbnail view */
    struct STile
    {
        CWidget* panel;
        Int32 item;                 /**< the listed item it shows, -1 for none */
    };
    typedef GUCEF::vector< STile > TTileVector;

    typedef CORE::CTEventHandlerFunctor< CContentBrowserForm > TEventCallback;

    void OnBackActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnForwardActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnUpActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFilterTextChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnViewSwitchValueChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void UpdateViewSwitch( void );
    void OnTypeFilterValueChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnThumbnailsChecked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnThumbnailsUnchecked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTreeValueChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTreePropertyChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSidecarsChecked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSidecarsUnchecked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnItemsSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnItemsColumnClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnItemsItemActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTilesMouseClick( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnTilesKeyDown( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnRootKeyDown( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnThumbnailReady( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFrameStarted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnItemMenuActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnItemsDecorationChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    /** The context menu of the list of the details view (CIGridContextMenuProvider) */
    virtual bool GetContextMenuItems( const CGridView& grid, Int32 row, Int32 column, TContextMenuItemVector& items ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnContextMenuItem( CGridView& grid, Int32 row, Int32 column, const CString& itemId ) GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the selection has a file, which the actions are for */
    bool SelectionHasFile( void ) const;

    /** Puts the tool bar in one, two or three rows by the width the form has; nothing happens until the form was laid out */
    void UpdateToolbarLayout( void );

    void BuildLayout( CORE::CDataNode& layout, bool asWindow, const CString& title );
    CORE::IFileSystemAccess* GetCurrentAccess( void ) const;
    void GoTo( UInt32 root, const CString& directory, bool remember );
    void ReadDirectory( void );
    void SortItems( void );
    void ApplyFilters( void );
    void UpdateTypeFilterChoices( void );
    void ShowItems( void );
    void ShowDetails( void );
    void ShowViewMode( void );
    void UpdateButtons( void );
    void RealizeTiles( void );
    void BindTile( UInt32 slot, Int32 item );
    void ShowTileSelection( void );
    void RequestThumbnails( void );
    CWidget* MakeTile( UInt32 slot );
    void SetSelectionRows( const TInt32Vector& items, bool notify );
    void SelectByTile( Int32 item, UInt32 modifiers );
    void MoveTileSelection( Int32 step, bool absolute );
    void NotifySelectionChanged( void );
    CString TypeNameOf( const TItem& item ) const;

    /** The state of the items */
    bool AskDecorator( UInt32 firstListed, UInt32 endListed );
    void RefreshDetailsDecorations( bool force );
    void PlaceDetailsDecorations( UInt32 firstListed, UInt32 endListed );
    void ApplyRowTooltip( CGridView& grid, UInt32 listed );
    void MakeDecorationWidgets( CWidget* container, bool withBadgeText );
    void ShowDecoration( CWidget* container, const TItem& item, Int32 width, Int32 height, bool tile );
    void HideDecoration( CWidget* container );
    void DestroyDecorationWidgets( void );
    void InvalidateDecorations( void );
    void UpdateSpinnerState( void );
    void AdvanceSpinner( UInt32 deltaInMs );
    void PaintSpinners( void );
    Int32 TileCellHeight( void );
    Int32 TileLabelHeight( void );
    Int32 BadgeLineHeight( void );

    /** The tree */
    void ResetTree( void );
    Int32 FindTreeNode( const CString& treePath ) const;
    Int32 AddTreeNode( Int32 parent, const CString& label, UInt32 root, const CString& directory );
    void LoadTreeChildren( Int32 node );
    void RevealInTree( UInt32 root, const CString& directory );
    void ShowTree( void );

    CContentBrowserForm( const CContentBrowserForm& src );
    CContentBrowserForm& operator=( const CContentBrowserForm& src );

    private:

    TRootVector m_roots;
    UInt32 m_currentRoot;
    CString m_currentDirectory;
    TLocationVector m_back;
    TLocationVector m_forward;
    TItemVector m_items;                    /**< what the folder has */
    GUCEF::vector< UInt32 > m_listed;       /**< the items that pass the filters, in the order of the list */
    Int32 m_sortColumn;
    bool m_sortAscending;
    CString m_filter;
    CORE::CGlobPattern m_filterPattern;
    CString m_typeFilter;
    CString::StringVector m_typeChoices;
    bool m_showHidden;
    bool m_showSidecars;
    EViewMode m_viewMode;
    UInt32 m_thumbnailSize;
    TInt32Vector m_selection;               /**< the selected listed items, ascending */
    Int32 m_anchorItem;
    TTreeNodeVector m_tree;
    TTileVector m_tiles;
    GUCEF::map< CString, IMAGE::TPixelMapPtr > m_thumbnails;     /**< by path, for the current size */
    GUCEF::set< CString > m_requested;
    UInt32 m_requestCount;
    CIThumbnailProvider* m_provider;
    CIContentTypeResolver* m_resolver;
    CIContentItemDecorator* m_decorator;
    CIContentItemDecorator::TDecoratedItemVector m_decorateScratch;     /**< the items of one ask, kept to ask again without allocating */
    GUCEF::vector< UInt32 > m_decorateListed;                           /**< the listed indices of the items of the ask */
    UInt32 m_decorationRequestCount;
    bool m_decorationsDirty;
    bool m_detailsDecorated;                /**< the list has the columns of the decorations */
    GUCEF::vector< CWidget* > m_detailDecor;
    Int32 m_lastDetailsFirstRow;
    Int32 m_lastDetailsRowCount;
    Int32 m_lastDetailsWidth;
    Int32 m_lastDetailsHeight;
    bool m_spinnerActive;
    UInt32 m_spinnerTimeInMs;
    UInt32 m_spinnerFrame;
    Int32 m_lastScroll;
    Int32 m_lastViewportWidth;
    Int32 m_lastViewportHeight;
    UInt32 m_tilesPerRow;
    bool m_tilesDirty;
    bool m_updatingWidgets;
    bool m_frameSubscribed;
    Int32 m_toolbarMode;
    Int32 m_toolbarRowHeight;                /**< 0: one row, 1: two rows, 2: three rows, -1: not decided yet (see UpdateToolbarLayout()) */
    Int32 m_alternateRoot;                   /**< index of the root of the alternate view, -1 for none */
    Float32 m_folderShare;                   /**< the part of the width of the tree of the folders; 0: the default */
    UInt32 m_normalRoot;                     /**< the root the files view was in when the alternate view was entered */
    CString m_normalDirectory;
    CString m_normalLabel;
    CString m_alternateLabel;
    TContextMenuItemVector m_itemActions;
    CPopupMenu* m_itemMenu;                  /**< the context menu of the tiles, made when it is first opened */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CCONTENTBROWSERFORM_H ? */
