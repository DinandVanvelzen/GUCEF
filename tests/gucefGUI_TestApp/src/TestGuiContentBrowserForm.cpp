/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#include "gucefGUI_TestAssetFormSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

using namespace GUITEST;

/** A small tree of folders and files, and a folder with many */
CORE::TFileSystemAccessPtr
MakeContent( UInt32 bigCount = 0 )
{
    CTestContentFileSystem* fs = GUCEF_NEW CTestContentFileSystem();
    fs->AddDirectory( "/textures" );
    fs->AddDirectory( "/textures/detail" );
    fs->AddDirectory( "/meshes" );
    fs->AddDirectory( "/empty" );
    fs->AddFile( "/textures/rock.png", 100 );
    fs->AddFile( "/textures/sand.png", 2000 );
    fs->AddFile( "/textures/moss.tga", 300000 );
    fs->AddFile( "/textures/readme.txt", 10 );
    fs->AddFile( "/textures/.secret.png", 5 );
    fs->AddFile( "/textures/detail/one.png", 1 );
    fs->AddFile( "/meshes/tree.obj", 500 );
    fs->AddFile( "/meshes/rock.obj", 600 );
    fs->AddFile( "/a.png", 10 );
    fs->AddFile( "/b.txt", 20 );
    fs->AddFile( "/c.dat", 30 );
    if ( bigCount > 0 )
    {
        fs->AddDirectory( "/big" );
        for ( UInt32 i=0; i<bigCount; ++i )
        {
            CORE::CString number = CORE::UInt32ToString( i );
            while ( number.Length() < 4 )
                number = "0" + number;
            fs->AddFile( "/big/f" + number + ".png", 100 + i );
        }
    }
    return fs->CreateSharedPtr();
}

bool
Contains( const CORE::CString::StringVector& names, const CORE::CString& name )
{
    for ( size_t i=0; i<names.size(); ++i )
        if ( names[ i ] == name )
            return true;
    return false;
}

/** The names of the tree items the folders widget has */
CORE::CString::StringVector
TreeItems( GUI::CForm& form )
{
    CORE::CString::StringVector items;
    GUI::CWidget* tree = form.GetWidget( "Folders" );
    if ( GUCEF_NULL != tree )
    {
        const GUI::CWidget::TStringVector list = tree->GetStringListProperty( GUI::EWidgetProperty_Items );
        for ( size_t i=0; i<list.size(); ++i )
            items.push_back( list[ i ] );
    }
    return items;
}

/** A file system whose folder "/pending" is one that a remote place has not told yet, and whose folder "/broken" cannot be read */
class CPendingContentFileSystem : public CTestContentFileSystem
{
    public:

    virtual CORE::TFileSystemAccessResult TryGetFileSystemIterator( const CORE::CString& dirPath, CORE::TFileSystemIteratorPtr& iterator ) const GUCEF_VIRTUAL_OVERRIDE
    {
        if ( "/pending" == dirPath )
            return CORE::FILESYSTEMACCESS_REMOTE_NOT_YET_AVAILABLE;
        if ( "/broken" == dirPath )
            return CORE::FILESYSTEMACCESS_FAILED;
        return CTestContentFileSystem::TryGetFileSystemIterator( dirPath, iterator );
    }
};

/** Counts the warnings that say a folder cannot be read */
class CCannotReadCounter : public CORE::CILogger
{
    public:

    UInt32 count;
    MT::CMutex lock;

    CCannotReadCounter( void ) : CORE::CILogger(), count( 0 ), lock()
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().AddLogger( this );
    }

    virtual ~CCannotReadCounter() GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().RemoveLogger( this );
    }

    UInt32 GetCount( void )
    {
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
        MT::CScopeMutex scope( lock );
        return count;
    }

    virtual void Log( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CString& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex scope( lock );
        if ( CORE::LOG_WARNING == logMsgType && logMessage.HasSubstr( "cannot be read" ) >= 0 )
            ++count;
    }

    virtual void Log( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CVariantStream& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage.ToString(), threadId, timestamp );
    }

    virtual void LogWithoutFormatting( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CString& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage, threadId, timestamp );
    }

    virtual void LogWithoutFormatting( const CORE::TLogMsgType logMsgType, const Int32 logLevel, const CORE::CVariantStream& logMessage, const TSystemThreadId threadId, const CORE::CTimestamp& timestamp ) GUCEF_VIRTUAL_OVERRIDE
    {
        Log( logMsgType, logLevel, logMessage.ToString(), threadId, timestamp );
    }

    virtual void FlushLog( void ) GUCEF_VIRTUAL_OVERRIDE {}

    virtual void SetMinimalLogLevel( const Int32 logLevel ) GUCEF_VIRTUAL_OVERRIDE {}

    virtual Int32 GetMinimalLogLevel( void ) const GUCEF_VIRTUAL_OVERRIDE { return CORE::LOGLEVEL_EVERYTHING; }
};

/** A folder of packs in the states the decorator shows, and as many other files as asked for after them */
CORE::TFileSystemAccessPtr
MakePackContent( UInt32 fillerCount = 0 )
{
    CTestContentFileSystem* fs = GUCEF_NEW CTestContentFileSystem();
    fs->AddDirectory( "/packs" );
    fs->AddDirectory( "/packs/sub" );
    fs->AddFile( "/packs/a_remarkably_long_descriptive_name_of_the_kind_that_big_games_ship_in_their_packs.zip", 5000000 );
    fs->AddFile( "/packs/b_open.zip", 100 );
    fs->AddFile( "/packs/c_busy.zip", 200 );
    fs->AddFile( "/packs/d_broken.zip", 300 );
    fs->AddFile( "/packs/e_checked.zip", 400 );
    fs->AddFile( "/packs/plain.png", 500 );
    for ( UInt32 i=0; i<fillerCount; ++i )
    {
        CORE::CString number = CORE::UInt32ToString( i );
        while ( number.Length() < 4 )
            number = "0" + number;
        fs->AddFile( "/packs/z" + number + ".dat", 10 + i );
    }
    return fs->CreateSharedPtr();
}

/** A decorator that answers from a table by file name, and keeps what it was asked */
class CTestItemDecorator : public GUI::CIContentItemDecorator
{
    public:

    struct SSpec
    {
        UInt32 flags;
        CORE::CString badgeIcon;
        CORE::CString badgeText;
        CORE::CString status;

        SSpec( void ) : flags( 0 ), badgeIcon(), badgeText(), status() {}
    };

    GUCEF::map< CORE::CString, SSpec > specs;
    CORE::CString::StringVector askedPaths;
    UInt32 calls;
    CORE::CString lastFolder;
    CORE::CString segmentIconPath;
    CORE::CString unlistedName;

    CTestItemDecorator( void ) : GUI::CIContentItemDecorator(), specs(), askedPaths(), calls( 0 ), lastFolder(), segmentIconPath(), unlistedName() {}

    virtual bool IsItemListed( const CORE::CString& path ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return unlistedName.IsNULLOrEmpty() || path.HasSubstr( unlistedName, false ) < 0;
    }

    SSpec& Spec( const CORE::CString& name ) { return specs[ name ]; }

    virtual void DecorateItems( const CORE::CString& folderPath, TDecoratedItemVector& items ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++calls;
        lastFolder = folderPath;
        for ( size_t i=0; i<items.size(); ++i )
        {
            askedPaths.push_back( items[ i ].path );
            GUCEF::map< CORE::CString, SSpec >::const_iterator spec = specs.find( items[ i ].name );
            if ( spec != specs.end() )
            {
                items[ i ].flags = (*spec).second.flags;
                items[ i ].badgeIconName = (*spec).second.badgeIcon;
                items[ i ].badgeText = (*spec).second.badgeText;
                items[ i ].statusText = (*spec).second.status;
            }
            else
            {
                items[ i ].flags = 0;
                items[ i ].badgeIconName.Clear();
                items[ i ].badgeText.Clear();
                items[ i ].statusText.Clear();
            }
        }
    }

    virtual CORE::CString GetSegmentIconName( const CORE::CString& folderPath, const CORE::CString& segmentPath ) GUCEF_VIRTUAL_OVERRIDE
    {
        return segmentPath == segmentIconPath ? CORE::CString( "pack_glyph" ) : CORE::CString::Empty;
    }

    void Changed( void ) { NotifyObservers( ItemsChangedEvent ); }

    UInt32 CountAsked( const CORE::CString& path ) const
    {
        UInt32 count = 0;
        for ( size_t i=0; i<askedPaths.size(); ++i )
            if ( askedPaths[ i ] == path )
                ++count;
        return count;
    }
};

/** What a widget and everything below it is, as text: names, whether it is shown, and the properties the form sets; for comparing two forms */
void
Describe( GUI::CWidget* widget, CORE::CString& text )
{
    if ( GUCEF_NULL == widget )
        return;
    text += widget->GetName() + "|" + ( widget->GetBoolProperty( GUI::EWidgetProperty_Visible ) ? "v" : "h" ) + "|" + widget->GetProperty( GUI::EWidgetProperty_Text ) + "|" +
            widget->GetProperty( GUI::EWidgetProperty_Tooltip ) + "|" + widget->GetProperty( GUI::EWidgetProperty_Position ) + "|" + widget->GetProperty( GUI::EWidgetProperty_Size ) + "\n";
    GUI::CWidget::TWidgetSet children;
    widget->GetChildWidgetSet( children );
    GUCEF::map< CORE::CString, GUI::CWidget* > byName;
    for ( GUI::CWidget::TWidgetSet::const_iterator i = children.begin(); i != children.end(); ++i )
        byName[ (*i)->GetName() ] = *i;
    for ( GUCEF::map< CORE::CString, GUI::CWidget* >::const_iterator i = byName.begin(); i != byName.end(); ++i )
        Describe( (*i).second, text );
}

/** The widget of the decoration of a row of the details (the rows start at the first row in view) or of a tile: below the container, by name */
GUI::CWidget*
DetailsDecor( GUI::CGridView* grid, Int32 row, const char* part )
{
    GUI::CWidget* container = grid->GetChildWidget( "RowDecor_" + CORE::Int32ToString( row - grid->GetFirstScrolledRow() ) );
    return GUCEF_NULL != container ? container->GetChildWidget( part ) : GUCEF_NULL;
}

GUI::CWidget*
TileDecor( GUI::CContentBrowserForm& form, UInt32 slot, const char* part )
{
    GUI::CWidget* tile = form.GetWidget( "Thumbs" )->GetChildWidget( "Tile_" + CORE::UInt32ToString( slot ) );
    GUI::CWidget* decor = GUCEF_NULL != tile ? tile->GetChildWidget( "Decor" ) : GUCEF_NULL;
    return GUCEF_NULL != decor ? decor->GetChildWidget( part ) : GUCEF_NULL;
}

bool
IsShown( GUI::CWidget* widget )
{
    return GUCEF_NULL != widget && widget->GetBoolProperty( GUI::EWidgetProperty_Visible );
}

GUI::CDrawSurface*
AsSurface( GUI::CWidget* widget )
{
    return GUCEF_NULL != widget && widget->IsRegisteredAs( "DrawSurface" ) ? static_cast< GUI::CDrawSurface* >( widget ) : GUCEF_NULL;
}

/** The commands a draw surface holds, as text, to see that a drawing changed */
CORE::CString
CommandsOf( GUI::CWidget* widget )
{
    CORE::CString text;
    GUI::CDrawSurface* surface = AsSurface( widget );
    if ( GUCEF_NULL == surface )
        return text;
    const GUI::CDrawSurface::TCommandVector& commands = surface->GetCommands();
    for ( size_t i=0; i<commands.size(); ++i )
        text += CORE::Int32ToString( commands[ i ].type ) + ":" + CORE::Int32ToString( commands[ i ].x0 ) + "," + CORE::Int32ToString( commands[ i ].y0 ) + "," +
                CORE::Int32ToString( commands[ i ].x1 ) + "," + CORE::Int32ToString( commands[ i ].y1 ) + "," + CORE::UInt32ToString( commands[ i ].colour.a ) + ";";
    return text;
}

UInt32
CommandCount( GUI::CWidget* widget )
{
    GUI::CDrawSurface* surface = AsSurface( widget );
    return GUCEF_NULL != surface ? (UInt32) surface->GetCommands().size() : 0;
}

/** The colour of the first command of a draw surface */
GUI::CColour
FirstColour( GUI::CWidget* widget )
{
    GUI::CDrawSurface* surface = AsSurface( widget );
    return GUCEF_NULL != surface && !surface->GetCommands().empty() ? surface->GetCommands()[ 0 ].colour : GUI::CColour( 0, 0, 0, 0 );
}

/** A form of the packs folder in a context, laid out */
class CPackScene
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUI::CContentBrowserForm form;
    CTestItemDecorator decorator;

    /** glyphWidth: the width of the characters of the test font in pixels, 0 for the font of the context as it is */
    explicit CPackScene( UInt32 fillerCount, bool decorate = true, Int32 glyphWidth = 0 )
        : contextPtr( CreateFormContext() )
        , context( static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() ) )
        , form( context )
        , decorator()
    {
        if ( glyphWidth > 0 )
            context->RegisterFont( "Test", MakeTestFont( glyphWidth, glyphWidth * 3 / 2 ) );
        context->RegisterImage( "icon_folder", MakeSolidImage( 8, 8, 200, 170, 60, 255 ) );
        context->RegisterImage( "pack_glyph", MakeSolidImage( 8, 8, 120, 120, 220, 255 ) );
        form.Build( "Content" );
        form.AddRoot( "Content", MakePackContent( fillerCount ) );
        if ( decorate )
            form.SetItemDecorator( &decorator );
        form.NavigateTo( "Content", "/packs" );
        Frame( 16 );
        Frame( 16 );
    }

    ~CPackScene()
    {
        form.SetItemDecorator( GUCEF_NULL );
    }

    /** A frame: the form follows the frames of the context, so its Update() runs with the time of the frame */
    void Frame( UInt32 deltaInMs )
    {
        context->RenderFrame( deltaInMs );
    }

    GUI::CGridView* Grid( void ) { return form.GetWidgetAs< GUI::CGridView >( "Items" ); }
};

class CContentScene : public CFormScene
{
    public:

    GUI::CContentBrowserForm form;
    CTestThumbnailProvider provider;
    CTestTypeResolver resolver;

    explicit CContentScene( GUI::CGUIContext* context ) : CFormScene(), form( context ), provider(), resolver()
    {
        context->RegisterImage( "icon_folder", MakeSolidImage( 8, 8, 200, 170, 60, 255 ) );
        GUI::CWidget* screen = MakeScreen( context );
        form.Build( screen );
        provider.answerAtOnce = true;
        form.SetThumbnailProvider( &provider );
        form.SetContentTypeResolver( &resolver );
        form.AddRoot( "Content", MakeContent() );
        form.SetThumbnailSize( 64 );
        form.NavigateTo( "Content", "/textures" );
        form.SetViewMode( GUI::CContentBrowserForm::VIEWMODE_THUMBNAILS );
        context->RenderFrame( 16 );
        form.Update( 0 );
        CORE::CString::StringVector names;
        names.push_back( "sand.png" );
        form.SelectNames( names );
    }
};

CFormScene*
BuildContentScene( GUI::CGUIContext* context )
{
    return new CContentScene( context );
}

/** The browser of the packs folder with the state of the packs shown, in the details or as tiles */
class CDecoratedContentScene : public CFormScene
{
    public:

    GUI::CContentBrowserForm form;
    CTestItemDecorator decorator;

    CDecoratedContentScene( GUI::CGUIContext* context, bool thumbnails ) : CFormScene(), form( context ), decorator()
    {
        context->RegisterImage( "icon_folder", MakeSolidImage( 8, 8, 200, 170, 60, 255 ) );
        context->RegisterImage( "pack_glyph", MakeSolidImage( 8, 8, 120, 120, 220, 255 ) );
        GUI::CWidget* screen = MakeScreen( context );
        form.Build( screen );
        form.AddRoot( "Content", MakePackContent( 5 ) );
        const CORE::CString longName = "a_remarkably_long_descriptive_name_of_the_kind_that_big_games_ship_in_their_packs.zip";
        decorator.Spec( longName ).flags = GUI::CIContentItemDecorator::ITEMFLAG_BROWSABLE | GUI::CIContentItemDecorator::ITEMFLAG_ACCENT;
        decorator.Spec( longName ).badgeIcon = GUI::CIContentItemDecorator::BadgeCheck;
        decorator.Spec( longName ).badgeText = "Converted for this site";
        decorator.Spec( longName ).status = "Open on the server";
        decorator.Spec( "b_open.zip" ).flags = GUI::CIContentItemDecorator::ITEMFLAG_BUSY;
        decorator.Spec( "c_busy.zip" ).flags = GUI::CIContentItemDecorator::ITEMFLAG_BROWSABLE | GUI::CIContentItemDecorator::ITEMFLAG_ERROR;
        decorator.Spec( "c_busy.zip" ).badgeIcon = "pack_glyph";
        form.SetItemDecorator( &decorator );
        form.NavigateTo( "Content", "/packs" );
        if ( thumbnails )
            form.SetViewMode( GUI::CContentBrowserForm::VIEWMODE_THUMBNAILS );
        context->RenderFrame( 16 );
        form.Update( 0 );
        context->RenderFrame( 16 );
    }

    virtual ~CDecoratedContentScene()
    {
        form.SetItemDecorator( GUCEF_NULL );
    }
};

CFormScene*
BuildDecoratedDetailsScene( GUI::CGUIContext* context )
{
    return new CDecoratedContentScene( context, false );
}

CFormScene*
BuildDecoratedThumbnailsScene( GUI::CGUIContext* context )
{
    return new CDecoratedContentScene( context, true );
}

/**
 *  The browser in a host of a fixed width at the left of the screen, as the workbench has it in its left panel: 448 pixels at 1600 wide,
 *  280 at 1000 wide. The tool bar has to put its controls in one, two or three rows so that none is drawn over another
 */
class CHostedContentScene : public CFormScene
{
    public:

    GUI::CContentBrowserForm form;
    CTestThumbnailProvider provider;
    CTestTypeResolver resolver;

    CHostedContentScene( GUI::CGUIContext* context, UInt32 hostWidth ) : CFormScene(), form( context ), provider(), resolver()
    {
        context->RegisterImage( "icon_folder", MakeSolidImage( 8, 8, 200, 170, 60, 255 ) );
        GUI::CWidget* screen = MakeScreen( context );
        GUI::CWidget* host = context->CreateWidget( "Panel", "Host", screen );
        host->SetProperty( "Position", "0,0 0,0" );
        host->SetProperty( "Size", "0," + CORE::UInt32ToString( hostWidth ) + " 1,0" );
        form.Build( host );
        provider.answerAtOnce = true;
        form.SetThumbnailProvider( &provider );
        form.SetContentTypeResolver( &resolver );
        form.AddRoot( "Content", MakeContent() );
        form.NavigateTo( "Content", "/textures" );
        context->RenderFrame( 16 );
        form.Update( 0 );
    }
};

CFormScene*
BuildContentHost448Scene( GUI::CGUIContext* context )
{
    return new CHostedContentScene( context, 448 );
}

CFormScene*
BuildContentHost280Scene( GUI::CGUIContext* context )
{
    return new CHostedContentScene( context, 280 );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiContentBrowserFormTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.ContentBrowserForm" );

    GUCEF_TESTFW_TESTCASE( "Content browser: The form builds as a window and in the place of a widget, lists the folder of a root and its tree, folders first" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != context );
        GUI::CContentBrowserForm form( context );
        ASSERT_FALSE( form.AddRoot( "", MakeContent() ) );
        ASSERT_TRUE( form.AddRoot( "Content", MakeContent() ) );        // before the form is built
        ASSERT_FALSE( form.AddRoot( "Content", MakeContent() ) );       // a name once
        ASSERT_TRUE( form.Build( "Content" ) && form.IsVisible() );
        const char* names[] = { "Back", "Forward", "Up", "Filter", "TypeFilter", "Thumbnails", "Folders", "Items", "Thumbs" };
        for ( UInt32 i=0; i<sizeof( names ) / sizeof( names[ 0 ] ); ++i )
            ASSERT_TRUE( HasWidget( form, names[ i ] ) );

        ASSERT_TRUE( "Content" == form.GetCurrentRootName() && "/" == form.GetCurrentDirectory() );
        ASSERT_TRUE( 6 == form.GetListedCount() );
        CORE::CString::StringVector listed = form.GetListedNames();
        ASSERT_TRUE( "empty/" == listed[ 0 ] && "meshes/" == listed[ 1 ] && "textures/" == listed[ 2 ] && "a.png" == listed[ 3 ] && "b.txt" == listed[ 4 ] && "c.dat" == listed[ 5 ] );
        ASSERT_TRUE( form.GetListedItem( 2 ).isDirectory && "/textures" == form.GetListedItem( 2 ).path && 10 == form.GetListedItem( 3 ).size );
        ASSERT_TRUE( "Folder" == form.GetListedItem( 0 ).typeName && "PNG file" == form.GetListedItem( 3 ).typeName && "DAT file" == form.GetListedItem( 5 ).typeName );

        // the details in a grid: name, type, size
        GUI::CGridView* grid = form.GetWidgetAs< GUI::CGridView >( "Items" );
        ASSERT_TRUE( 6 == grid->GetRowCount() && 4 == grid->GetColumnCount() && "Modified" == grid->GetColumnTitle( 3 ) );
        ASSERT_TRUE( "textures/" == grid->GetText( 0, 2 ) && "a.png" == grid->GetText( 0, 3 ) && "PNG file" == grid->GetText( 1, 3 ) && "10 B" == grid->GetText( 2, 3 ) );

        // the tree has the root and its folders, in a form that opens
        const CORE::CString::StringVector tree = TreeItems( form );
        ASSERT_TRUE( Contains( tree, "Content" ) && Contains( tree, "Content/textures" ) && Contains( tree, "Content/meshes" ) && Contains( tree, "Content/empty" ) );
        ASSERT_TRUE( "Content" == form.GetWidgetAs< GUI::CTreeview >( "Folders" )->GetSelectedItem() );
        ASSERT_FALSE( form.GetWidget( "Back" )->IsEnabled() || form.GetWidget( "Forward" )->IsEnabled() || form.GetWidget( "Up" )->IsEnabled() );

        // in the place of a widget of another form
        GUI::CWidget* screen = MakeScreen( context );
        GUI::CWidget* placeholder = context->CreateWidget( "Panel", "Place", screen );
        placeholder->SetProperty( "Size", "0,500 0,400" );
        GUI::CContentBrowserForm inPlace;
        ASSERT_FALSE( inPlace.Build( static_cast< GUI::CWidget* >( GUCEF_NULL ) ) );
        ASSERT_TRUE( inPlace.Build( placeholder ) && placeholder == inPlace.GetRootWidget()->GetParentWidget() );
        ASSERT_TRUE( inPlace.AddRoot( "Other", MakeContent() ) && 6 == inPlace.GetListedCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser: The list and the tiles stay inside the form at every width (the parts of the width are rounded each)" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != context );
        GUI::CWidget* host = context->CreateWidget( "Panel", "BrowserWidthHost", GUCEF_NULL );
        ASSERT_TRUE( GUCEF_NULL != host && context->ShowRoot( host, false ) );
        GUI::CContentBrowserForm form( context );
        ASSERT_TRUE( form.AddRoot( "Content", MakeContent() ) && form.Build( host ) );
        for ( UInt32 width=438; width<=446; ++width )
        {
            host->SetProperty( GUI::EWidgetProperty_Size, "0," + CORE::UInt32ToString( width ) + " 0,400" );
            context->RenderFrame( 16 );
            const char* const bodies[ 2 ] = { "Items", "Thumbs" };
            for ( UInt32 b=0; b<2; ++b )
            {
                GUI::CWidget* body = form.GetWidget( bodies[ b ] );
                ASSERT_TRUE( GUCEF_NULL != body && GUCEF_NULL != body->GetParentWidget() );
                if ( GUCEF_NULL == body || GUCEF_NULL == body->GetParentWidget() )
                    continue;
                const GUI::CRect inner = body->GetRect();
                const GUI::CRect outer = body->GetParentWidget()->GetRect();
                ASSERT_TRUE( inner.left + inner.width <= outer.left + outer.width );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser: A folder that a remote place has not told yet is read again when it arrives and is no warning, a folder that cannot be read is one" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CContentBrowserForm form( context );
        ASSERT_TRUE( form.Build() );
        CPendingContentFileSystem* pending = GUCEF_NEW CPendingContentFileSystem();
        pending->AddDirectory( "/pending" );
        pending->AddDirectory( "/broken" );
        pending->AddFile( "/a.png", 10 );
        ASSERT_TRUE( form.AddRoot( "Content", pending->CreateSharedPtr() ) );
        context->RenderFrame( 16 );
        CCannotReadCounter counter;
        ASSERT_TRUE( form.NavigateTo( "", "/pending" ) );
        form.Update( 0 );
        ASSERT_TRUE( 0 == counter.GetCount() && 0 == form.GetListedCount() );
        ASSERT_TRUE( form.NavigateTo( "", "/broken" ) );
        form.Update( 0 );
        ASSERT_TRUE( 1 == counter.GetCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser: Back, forward and up, entering folders and the tree move through the folders, with FolderChangedEvent" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CContentBrowserForm form( context );
        ASSERT_TRUE( form.Build() );
        ASSERT_TRUE( form.AddRoot( "Content", MakeContent() ) );
        context->RenderFrame( 16 );
        CEventRecorder folderChanged( &form, GUI::CContentBrowserForm::FolderChangedEvent );

        ASSERT_TRUE( form.NavigateTo( "", "/textures" ) );
        ASSERT_TRUE( 1 == folderChanged.count && "/textures" == static_cast< CORE::TCloneableString* >( folderChanged.data[ 0 ] )->GetData() );
        ASSERT_TRUE( "/textures" == form.GetCurrentDirectory() && 5 == form.GetListedCount() );
        ASSERT_FALSE( form.NavigateTo( "", "/textures/rock.png" ) );        // a file is no folder
        ASSERT_FALSE( form.NavigateTo( "", "/nothing" ) );
        ASSERT_FALSE( form.NavigateTo( "Unknown", "/" ) );
        ASSERT_TRUE( 1 == folderChanged.count );
        ASSERT_TRUE( form.GetWidget( "Back" )->IsEnabled() && form.GetWidget( "Up" )->IsEnabled() && !form.GetWidget( "Forward" )->IsEnabled() );

        // up, back, forward
        ASSERT_TRUE( form.GoUp() && "/" == form.GetCurrentDirectory() );
        ASSERT_FALSE( form.GoUp() );                                       // the top
        ASSERT_TRUE( form.GoBack() && "/textures" == form.GetCurrentDirectory() );
        ASSERT_TRUE( form.GetWidget( "Forward" )->IsEnabled() );
        ASSERT_TRUE( form.GoBack() && "/" == form.GetCurrentDirectory() );
        ASSERT_FALSE( form.GoBack() );
        ASSERT_TRUE( form.GoForward() && "/textures" == form.GetCurrentDirectory() );
        ASSERT_TRUE( form.GoForward() && "/" == form.GetCurrentDirectory() );
        ASSERT_FALSE( form.GoForward() );

        // the buttons
        form.NavigateTo( "", "/textures/detail" );
        ClickWidget( context, form.GetWidget( "Up" ) );
        ASSERT_TRUE( "/textures" == form.GetCurrentDirectory() );
        ClickWidget( context, form.GetWidget( "Back" ) );
        ASSERT_TRUE( "/textures/detail" == form.GetCurrentDirectory() );
        ClickWidget( context, form.GetWidget( "Back" ) );
        ASSERT_TRUE( "/" == form.GetCurrentDirectory() );
        ClickWidget( context, form.GetWidget( "Forward" ) );
        ASSERT_TRUE( "/textures/detail" == form.GetCurrentDirectory() );
        folderChanged.Reset();

        // a double click on a folder enters it, a double click on a file notifies ItemActivatedEvent with its path
        form.NavigateTo( "", "/" );
        context->RenderFrame( 16 );
        GUI::CGridView* grid = form.GetWidgetAs< GUI::CGridView >( "Items" );
        CEventRecorder activated( &form, GUI::CContentBrowserForm::ItemActivatedEvent );
        folderChanged.Reset();
        DoubleClickRow( context, grid, 2 );
        ASSERT_TRUE( "/textures" == form.GetCurrentDirectory() && 1 == folderChanged.count && 0 == activated.count );
        context->RenderFrame( 16 );
        CORE::CString::StringVector listed = form.GetListedNames();
        ASSERT_TRUE( 5 == listed.size() && "detail/" == listed[ 0 ] && "rock.png" == listed[ 3 ] );
        DoubleClickRow( context, grid, 3 );
        ASSERT_TRUE( 1 == activated.count && "/textures/rock.png" == static_cast< CORE::TCloneableString* >( activated.data[ 0 ] )->GetData() );
        ASSERT_TRUE( form.ActivateItem( 0 ) && "/textures/detail" == form.GetCurrentDirectory() );
        ASSERT_FALSE( form.ActivateItem( 99 ) );

        // Enter on a file, and the keys that go up and back
        form.NavigateTo( "", "/meshes" );
        context->RenderFrame( 16 );
        context->SetFocus( grid );
        PressKey( context, INPUT::KEYCODE_HOME );
        activated.Reset();
        PressKey( context, INPUT::KEYCODE_RETURN );
        ASSERT_TRUE( 1 == activated.count && "/meshes/rock.obj" == static_cast< CORE::TCloneableString* >( activated.data[ 0 ] )->GetData() );
        PressKey( context, INPUT::KEYCODE_BACK );
        ASSERT_TRUE( "/" == form.GetCurrentDirectory() );
        PressKey( context, INPUT::KEYCODE_LEFT, INPUT::KEYMOD_ALT );
        ASSERT_TRUE( "/meshes" == form.GetCurrentDirectory() );
        PressKey( context, INPUT::KEYCODE_RIGHT, INPUT::KEYMOD_ALT );
        ASSERT_TRUE( "/" == form.GetCurrentDirectory() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser: The tree opens folders when they are opened, goes to a folder that is chosen, and follows the folder that is open" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CContentBrowserForm form( context );
        ASSERT_TRUE( form.Build() );
        ASSERT_TRUE( form.AddRoot( "Content", MakeContent() ) );
        context->RenderFrame( 16 );
        GUI::CTreeview* tree = form.GetWidgetAs< GUI::CTreeview >( "Folders" );
        CEventRecorder folderChanged( &form, GUI::CContentBrowserForm::FolderChangedEvent );

        // a folder that was not read has an arrow, and its folders are there when it opens
        CORE::CString::StringVector items = TreeItems( form );
        ASSERT_TRUE( Contains( items, "Content/textures/..." ) && !Contains( items, "Content/textures/detail" ) );
        tree->SetExpanded( "Content/textures", true );
        items = TreeItems( form );
        ASSERT_TRUE( Contains( items, "Content/textures/detail" ) && !Contains( items, "Content/textures/..." ) );
        ASSERT_TRUE( 0 == folderChanged.count );

        // the user chooses a folder in the tree
        tree->ChangeValueByUser( GUI::EWidgetProperty_SelectedItem, "Content/textures/detail" );
        ASSERT_TRUE( "/textures/detail" == form.GetCurrentDirectory() && 1 == folderChanged.count );
        ASSERT_TRUE( 1 == form.GetListedCount() && "one.png" == form.GetListedNames()[ 0 ] );
        tree->ChangeValueByUser( GUI::EWidgetProperty_SelectedItem, "Content/textures/..." );        // the arrow's place holder is no folder
        ASSERT_TRUE( 1 == folderChanged.count );
        tree->ChangeValueByUser( GUI::EWidgetProperty_SelectedItem, "Content/textures/detail" );     // where it is: nothing changes
        ASSERT_TRUE( 1 == folderChanged.count );

        // a folder that is opened with the functions is in the tree, with the folders on its way
        ASSERT_TRUE( form.NavigateTo( "", "/meshes" ) );
        ASSERT_TRUE( "Content/meshes" == tree->GetSelectedItem() );
        ASSERT_TRUE( form.NavigateTo( "", "/textures/detail" ) && "Content/textures/detail" == tree->GetSelectedItem() );
        ASSERT_TRUE( tree->IsExpanded( "Content" ) && tree->IsExpanded( "Content/textures" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser: A folder deep in a large file system (twenty thousand folders beside the way to it) is shown in the tree in tree order, in a time that grows with the size of the tree and not with its square" )
    try
    {
        // a scratch folder of the tests next to thousands of others, as /tmp of a busy machine is
        CTestContentFileSystem* fs = GUCEF_NEW CTestContentFileSystem();
        const UInt32 folderCount = 20000;
        for ( UInt32 i=0; i<folderCount; ++i )
        {
            CORE::CString number = CORE::UInt32ToString( i );
            while ( number.Length() < 5 )
                number = "0" + number;
            fs->AddDirectory( "/tmp/d" + number );
        }
        fs->AddDirectory( "/tmp" );
        fs->AddDirectory( "/tmp/d10000/scratch" );
        fs->AddDirectory( "/tmp/d10000/scratch/model" );
        fs->AddFile( "/tmp/d10000/scratch/model/worm.glb", 100 );
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CContentBrowserForm form( context );
        ASSERT_TRUE( form.Build() );
        ASSERT_TRUE( form.AddRoot( "Content", fs->CreateSharedPtr() ) );
        const UInt64 start = MT::PrecisionTickCount();
        ASSERT_TRUE( form.NavigateTo( "", "/tmp/d10000/scratch/model" ) );
        const UInt64 resolution = MT::PrecisionTimerResolution();
        const UInt64 elapsedInMs = 0 == resolution ? 0 : ( MT::PrecisionTickCount() - start ) * 1000 / resolution;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Content browser: the way to a folder beside " << folderCount << " others was shown in " << elapsedInMs << " ms" );
        // the bound requires that building the text of the tree takes a time linear in its size
        ASSERT_TRUE( elapsedInMs < 5000 );
        const CORE::CString::StringVector items = TreeItems( form );
        ASSERT_TRUE( items.size() >= (size_t) folderCount + 3 );
        // tree order: a folder, what is below it, then the folder after it
        size_t before = items.size(), way = items.size(), after = items.size(), deepest = items.size();
        for ( size_t i=0; i<items.size(); ++i )
        {
            if ( "Content/tmp/d09999" == items[ i ] ) before = i;
            if ( "Content/tmp/d10000" == items[ i ] ) way = i;
            if ( "Content/tmp/d10000/scratch/model" == items[ i ] ) deepest = i;
            if ( "Content/tmp/d10001" == items[ i ] ) after = i;
        }
        ASSERT_TRUE( before < way && way < deepest && deepest < after && after < items.size() );
        ASSERT_TRUE( "Content/tmp/d10000/scratch/model" == form.GetWidgetAs< GUI::CTreeview >( "Folders" )->GetSelectedItem() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser: The filter line (a glob, or a part of a name), the type filter and the hidden items choose what is listed" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CContentBrowserForm form( context );
        ASSERT_TRUE( form.Build() );
        ASSERT_TRUE( form.AddRoot( "Content", MakeContent(), "/textures" ) );
        context->RenderFrame( 16 );
        ASSERT_TRUE( "/textures" == form.GetCurrentDirectory() && 5 == form.GetListedCount() && !form.GetShowHidden() );     // detail/, moss, readme, rock, sand
        GUI::CGridView* grid = form.GetWidgetAs< GUI::CGridView >( "Items" );

        // a glob, in any letter case; the folders stay
        form.SetFilter( "*.PNG" );
        ASSERT_TRUE( "*.PNG" == form.GetFilter() && 3 == form.GetListedCount() && 3 == grid->GetRowCount() );
        CORE::CString::StringVector listed = form.GetListedNames();
        ASSERT_TRUE( "detail/" == listed[ 0 ] && "rock.png" == listed[ 1 ] && "sand.png" == listed[ 2 ] );

        // a text without wildcards finds names that have it
        form.SetFilter( "oc" );
        ASSERT_TRUE( 2 == form.GetListedCount() && "rock.png" == form.GetListedNames()[ 1 ] );
        form.SetFilter( "" );
        ASSERT_TRUE( 5 == form.GetListedCount() );

        // typed in the line by the user
        TypeInto( context, form.GetWidget( "Filter" ), "r*", false );
        ASSERT_TRUE( "r*" == form.GetFilter() && 3 == form.GetListedCount() );        // detail/, readme.txt, rock.png
        form.SetFilter( "" );

        // the type filter: the types of the files of the folder
        const CORE::CString::StringVector choices = form.GetTypeFilterChoices();
        ASSERT_TRUE( 3 == choices.size() && Contains( choices, "PNG file" ) && Contains( choices, "TGA file" ) && Contains( choices, "TXT file" ) );
        form.SetTypeFilter( "PNG file" );
        ASSERT_TRUE( 3 == form.GetListedCount() && "PNG file" == form.GetTypeFilter() );
        GUI::CCombobox* types = form.GetWidgetAs< GUI::CCombobox >( "TypeFilter" );
        ASSERT_TRUE( 1 == types->GetSelectedIndex() );
        types->ChangeValueByUser( GUI::EWidgetProperty_SelectedIndex, "0" );
        ASSERT_TRUE( form.GetTypeFilter().IsNULLOrEmpty() && 5 == form.GetListedCount() );
        types->ChangeValueByUser( GUI::EWidgetProperty_SelectedIndex, "3" );
        ASSERT_TRUE( 2 == form.GetListedCount() && "TXT file" == form.GetTypeFilter() );          // detail/ and readme.txt
        form.SetTypeFilter( "" );

        // a type that is not in the next folder is let go
        form.SetTypeFilter( "TGA file" );
        form.NavigateTo( "", "/meshes" );
        ASSERT_TRUE( form.GetTypeFilter().IsNULLOrEmpty() && 2 == form.GetListedCount() );
        form.NavigateTo( "", "/textures" );

        // hidden items
        form.SetShowHidden( true );
        ASSERT_TRUE( form.GetShowHidden() && 6 == form.GetListedCount() && Contains( form.GetListedNames(), ".secret.png" ) );
        form.SetShowHidden( false );
        ASSERT_TRUE( 5 == form.GetListedCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser: A content type resolver names the types and the pictures of what is listed, and the type filter offers its types" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CContentBrowserForm form( context );
        ASSERT_TRUE( form.Build() );
        ASSERT_TRUE( form.AddRoot( "Content", MakeContent() ) );
        CTestTypeResolver resolver;
        form.SetContentTypeResolver( &resolver );
        ASSERT_TRUE( &resolver == form.GetContentTypeResolver() && resolver.asked >= 6 );
        ASSERT_TRUE( "Folder" == form.GetListedItem( 0 ).typeName && "icon_folder" == form.GetListedItem( 0 ).iconName );
        ASSERT_TRUE( "Texture" == form.GetListedItem( 3 ).typeName && "Text" == form.GetListedItem( 4 ).typeName && "DAT file" == form.GetListedItem( 5 ).typeName );
        ASSERT_TRUE( form.GetListedItem( 3 ).iconName.IsNULLOrEmpty() );
        GUI::CGridView* grid = form.GetWidgetAs< GUI::CGridView >( "Items" );
        ASSERT_TRUE( "Texture" == grid->GetText( 1, 3 ) );
        const CORE::CString::StringVector choices = form.GetTypeFilterChoices();
        ASSERT_TRUE( 3 == choices.size() && "DAT file" == choices[ 0 ] && "Text" == choices[ 1 ] && "Texture" == choices[ 2 ] );
        form.SetTypeFilter( "Texture" );
        ASSERT_TRUE( 4 == form.GetListedCount() && "a.png" == form.GetListedNames()[ 3 ] );

        // the details sort by the type column
        form.SetTypeFilter( "" );
        context->RenderFrame( 16 );
        const GUI::CRect& rect = grid->GetRect();
        ClickAt( context, rect.left + rect.width * 55 / 100, rect.top + 4 );        // the title of the type column
        ASSERT_TRUE( "c.dat" == form.GetListedNames()[ 3 ] && "a.png" == form.GetListedNames()[ 5 ] );
        context->RenderFrame( 300 );
        ClickAt( context, rect.left + rect.width * 55 / 100, rect.top + 4 );
        ASSERT_TRUE( "a.png" == form.GetListedNames()[ 3 ] && "c.dat" == form.GetListedNames()[ 5 ] );
        form.SetContentTypeResolver( GUCEF_NULL );
        bool foundPng = false;
        for ( UInt32 i=0; i<form.GetListedCount(); ++i )
            foundPng = foundPng || "PNG file" == form.GetListedItem( i ).typeName;
        ASSERT_TRUE( foundPng );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser: Selecting items in the list is notified, by clicks, keys and functions, and the names and paths follow" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CContentBrowserForm form( context );
        ASSERT_TRUE( form.Build() );
        ASSERT_TRUE( form.AddRoot( "Content", MakeContent(), "/textures" ) );
        context->RenderFrame( 16 );
        GUI::CGridView* grid = form.GetWidgetAs< GUI::CGridView >( "Items" );
        CEventRecorder selection( &form, GUI::CContentBrowserForm::SelectionChangedEvent );

        ClickRow( context, grid, 2 );
        ASSERT_TRUE( 1 == selection.count && 1 == form.GetSelection().size() && 2 == form.GetSelection()[ 0 ] );
        ASSERT_TRUE( 1 == form.GetSelectedPaths().size() && "/textures/readme.txt" == form.GetSelectedPaths()[ 0 ] );
        ClickRow( context, grid, 4, 0, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( 2 == selection.count && 2 == form.GetSelection().size() && 4 == form.GetSelection()[ 1 ] );
        ClickRow( context, grid, 1, 0, INPUT::KEYMOD_SHIFT );
        ASSERT_TRUE( form.GetSelection().size() >= 2 );
        context->SetFocus( grid );
        PressKey( context, INPUT::KEYCODE_END );
        ASSERT_TRUE( 1 == form.GetSelection().size() && 4 == form.GetSelection()[ 0 ] );

        // by the functions: no change, no event; names that are not there are refused
        const UInt32 count = selection.count;
        CORE::CString::StringVector names;
        names.push_back( "rock.png" );
        names.push_back( "detail/" );
        ASSERT_TRUE( form.SelectNames( names ) && count + 1 == selection.count );
        ASSERT_TRUE( 2 == form.GetSelection().size() && 0 == form.GetSelection()[ 0 ] );
        ASSERT_TRUE( form.SelectNames( names ) && count + 1 == selection.count );
        names.push_back( "nothing.png" );
        ASSERT_FALSE( form.SelectNames( names ) );
        GUI::CContentBrowserForm::TInt32Vector rows;
        rows.push_back( 9 );
        ASSERT_FALSE( form.SelectItems( rows ) );
        rows[ 0 ] = 3;
        ASSERT_TRUE( form.SelectItems( rows ) && 1 == form.GetSelection().size() );
        ASSERT_TRUE( "/textures/rock.png" == form.GetSelectedPaths()[ 0 ] );

        // a change of the folder or of the filters ends the selection
        const UInt32 before = selection.count;
        form.SetFilter( "zzz" );
        ASSERT_TRUE( form.GetSelection().empty() && before + 1 == selection.count );
        form.SetFilter( "" );
        form.NavigateTo( "", "/meshes" );
        ASSERT_TRUE( form.GetSelection().empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser: The thumbnail view makes tiles for the items in view, asks the provider for the files only, and shows a thumbnail that arrives later" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CContentBrowserForm form( context );
        ASSERT_TRUE( form.Build() );
        ASSERT_TRUE( form.AddRoot( "Content", MakeContent() ) );
        CTestThumbnailProvider provider;
        form.SetThumbnailProvider( &provider );
        ASSERT_TRUE( &provider == form.GetThumbnailProvider() );
        ASSERT_TRUE( 96 == form.GetThumbnailSize() && GUI::CContentBrowserForm::VIEWMODE_DETAILS == form.GetViewMode() );
        context->RenderFrame( 16 );
        ASSERT_TRUE( 0 == provider.requests.size() && 0 == form.GetRealizedTileCount() );      // nothing is asked for while the list is shown

        // the check box of the tool bar changes the view
        ClickWidget( context, form.GetWidget( "Thumbnails" ) );
        ASSERT_TRUE( GUI::CContentBrowserForm::VIEWMODE_THUMBNAILS == form.GetViewMode() );
        ASSERT_FALSE( form.GetWidget( "Items" )->IsVisible() );
        ASSERT_TRUE( form.GetWidget( "Thumbs" )->IsVisible() );
        context->RenderFrame( 16 );
        form.Update( 0 );
        ASSERT_TRUE( 6 == form.GetRealizedTileCount() && form.GetTilesPerRow() >= 2 );
        ASSERT_TRUE( 3 == provider.requests.size() && 3 == form.GetThumbnailRequestCount() );
        ASSERT_TRUE( 1 == provider.CountRequests( "/a.png" ) && 1 == provider.CountRequests( "/b.txt" ) && 1 == provider.CountRequests( "/c.dat" ) );
        ASSERT_TRUE( 0 == provider.CountRequests( "/textures" ) && 96 == provider.requests[ 0 ].size );

        // a tile has the name, and the type while it has no thumbnail
        GUI::CWidget* tile = form.GetWidget( "Tile_3" );
        ASSERT_TRUE( GUCEF_NULL != tile && tile->IsVisible() && "a.png" == tile->GetChildWidget( "Name" )->GetProperty( "Text" ) );
        ASSERT_TRUE( "PNG file" == tile->GetChildWidget( "Kind" )->GetProperty( "Text" ) && tile->GetChildWidget( "Kind" )->IsVisible() && !tile->GetChildWidget( "Image" )->IsVisible() );
        ASSERT_TRUE( "textures/" == form.GetWidget( "Tile_2" )->GetChildWidget( "Name" )->GetProperty( "Text" ) );

        // the render goes on, nothing is asked twice
        context->RenderFrame( 16 );
        form.Update( 16 );
        ASSERT_TRUE( 3 == provider.requests.size() );

        // the answer comes later: the tile shows the picture
        provider.Answer( "/a.png", 96, true );
        ASSERT_TRUE( form.HasThumbnail( "/a.png" ) && !form.HasThumbnail( "/b.txt" ) );
        ASSERT_TRUE( tile->GetChildWidget( "Image" )->IsVisible() && !tile->GetChildWidget( "Kind" )->IsVisible() );
        provider.Answer( "/b.txt", 96, false );                      // nothing to make: the tile keeps its type
        ASSERT_FALSE( form.HasThumbnail( "/b.txt" ) );
        ASSERT_TRUE( form.GetWidget( "Tile_4" )->GetChildWidget( "Kind" )->IsVisible() );
        provider.Answer( "/c.dat", 48, true );                       // another size than the one asked for
        provider.Answer( "/unknown.png", 96, true );                 // a path that was not asked for
        ASSERT_FALSE( form.HasThumbnail( "/c.dat" ) || form.HasThumbnail( "/unknown.png" ) );
        ASSERT_TRUE( 3 == form.GetThumbnailRequestCount() );

        // another size: the thumbnails are asked for again
        form.SetThumbnailSize( 64 );
        ASSERT_TRUE( 64 == form.GetThumbnailSize() && !form.HasThumbnail( "/a.png" ) );
        ASSERT_TRUE( 6 == provider.requests.size() && 64 == provider.requests.back().size );
        form.SetThumbnailSize( 5 );
        ASSERT_TRUE( GUI::CContentBrowserForm::MIN_THUMBNAIL_SIZE == form.GetThumbnailSize() );
        form.SetThumbnailSize( 5000 );
        ASSERT_TRUE( GUI::CContentBrowserForm::MAX_THUMBNAIL_SIZE == form.GetThumbnailSize() );
        form.SetThumbnailSize( 64 );

        // leaving the folder gives up what was not answered
        provider.cancelled.clear();
        form.NavigateTo( "", "/textures" );
        ASSERT_TRUE( provider.cancelled.size() >= 1 );
        context->RenderFrame( 16 );
        form.Update( 0 );
        ASSERT_TRUE( 1 == provider.CountRequests( "/textures/rock.png" ) && 0 == provider.CountRequests( "/textures/detail" ) );

        // a provider that answers inside the request
        CTestThumbnailProvider quick;
        quick.answerAtOnce = true;
        form.SetThumbnailProvider( &quick );
        form.NavigateTo( "", "/meshes" );
        context->RenderFrame( 16 );
        form.Update( 0 );
        ASSERT_TRUE( form.HasThumbnail( "/meshes/tree.obj" ) && form.HasThumbnail( "/meshes/rock.obj" ) );
        form.SetThumbnailProvider( GUCEF_NULL );
        ASSERT_TRUE( GUCEF_NULL == form.GetThumbnailProvider() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser: A folder with many items makes the tiles that are in view only, and the ones that scroll into view when it scrolls" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CContentBrowserForm form( context );
        ASSERT_TRUE( form.Build() );
        ASSERT_TRUE( form.AddRoot( "Content", MakeContent( 400 ) ) );
        CTestThumbnailProvider provider;
        form.SetThumbnailProvider( &provider );
        ASSERT_TRUE( form.NavigateTo( "", "/big" ) && 400 == form.GetListedCount() );
        form.SetViewMode( GUI::CContentBrowserForm::VIEWMODE_THUMBNAILS );
        context->RenderFrame( 16 );
        form.Update( 0 );
        const UInt32 realized = form.GetRealizedTileCount();
        ASSERT_TRUE( realized > 3 && realized < 40 && provider.requests.size() == realized );
        ASSERT_TRUE( 1 == provider.CountRequests( "/big/f0000.png" ) && 0 == provider.CountRequests( "/big/f0399.png" ) );

        // scrolled to the end: the last items are there
        GUI::CScrollPanel* thumbs = GUI::CWidget::ToScrollPanel( form.GetWidget( "Thumbs" ) );
        context->RenderFrame( 16 );
        ASSERT_TRUE( GUCEF_NULL != thumbs && thumbs->GetContentHeight() > 5000 );
        thumbs->SetScrollPosition( thumbs->GetMaxScrollPosition() );
        context->RenderFrame( 16 );
        ASSERT_TRUE( 1 == provider.CountRequests( "/big/f0399.png" ) );
        ASSERT_TRUE( form.GetRealizedTileCount() < 40 && form.GetRealizedTileCount() > 3 );

        // the keys move through the tiles and bring the selected one into view
        thumbs->SetScrollPosition( 0 );
        context->RenderFrame( 16 );
        ClickWidget( context, form.GetWidget( "Tile_0" ) );
        ASSERT_TRUE( 1 == form.GetSelection().size() && 0 == form.GetSelection()[ 0 ] );
        PressKey( context, INPUT::KEYCODE_END );
        ASSERT_TRUE( 399 == form.GetSelection()[ 0 ] && thumbs->GetScrollPosition() > 5000 );
        PressKey( context, INPUT::KEYCODE_HOME );
        ASSERT_TRUE( 0 == form.GetSelection()[ 0 ] && 0 == thumbs->GetScrollPosition() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser: Tiles are selected by clicks with Ctrl and Shift and by the arrow keys, and opened by a double click or Enter" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CContentBrowserForm form( context );
        ASSERT_TRUE( form.Build() );
        ASSERT_TRUE( form.AddRoot( "Content", MakeContent() ) );
        form.SetViewMode( GUI::CContentBrowserForm::VIEWMODE_THUMBNAILS );
        context->RenderFrame( 16 );
        form.Update( 0 );
        CEventRecorder selection( &form, GUI::CContentBrowserForm::SelectionChangedEvent );
        CEventRecorder activated( &form, GUI::CContentBrowserForm::ItemActivatedEvent );

        ClickWidget( context, form.GetWidget( "Tile_3" ) );
        ASSERT_TRUE( 1 == selection.count && 1 == form.GetSelection().size() && 3 == form.GetSelection()[ 0 ] );
        context->RenderFrame( 500 );
        context->InjectKey( INPUT::KEYCODE_LCONTROL, true, INPUT::KEYMOD_CTRL );
        ClickWidget( context, form.GetWidget( "Tile_5" ) );
        context->InjectKey( INPUT::KEYCODE_LCONTROL, false, 0 );
        ASSERT_TRUE( 2 == form.GetSelection().size() && 3 == form.GetSelection()[ 0 ] && 5 == form.GetSelection()[ 1 ] );
        context->RenderFrame( 500 );
        context->InjectKey( INPUT::KEYCODE_LCONTROL, true, INPUT::KEYMOD_CTRL );
        ClickWidget( context, form.GetWidget( "Tile_3" ) );
        context->InjectKey( INPUT::KEYCODE_LCONTROL, false, 0 );
        ASSERT_TRUE( 1 == form.GetSelection().size() && 5 == form.GetSelection()[ 0 ] );
        context->RenderFrame( 500 );
        context->InjectKey( INPUT::KEYCODE_LSHIFT, true, INPUT::KEYMOD_SHIFT );
        ClickWidget( context, form.GetWidget( "Tile_1" ) );
        context->InjectKey( INPUT::KEYCODE_LSHIFT, false, 0 );
        ASSERT_TRUE( 3 == form.GetSelection().size() && 1 == form.GetSelection()[ 0 ] && 3 == form.GetSelection()[ 2 ] );
        context->RenderFrame( 500 );

        // the keys
        ClickWidget( context, form.GetWidget( "Tile_3" ) );
        PressKey( context, INPUT::KEYCODE_RIGHT );
        ASSERT_TRUE( 4 == form.GetSelection()[ 0 ] );
        PressKey( context, INPUT::KEYCODE_LEFT );
        PressKey( context, INPUT::KEYCODE_LEFT );
        ASSERT_TRUE( 2 == form.GetSelection()[ 0 ] );
        const UInt32 columns = form.GetTilesPerRow();
        PressKey( context, INPUT::KEYCODE_DOWN );
        ASSERT_TRUE( ( 2 + (Int32) columns < 5 ? 2 + (Int32) columns : 5 ) == form.GetSelection()[ 0 ] );
        PressKey( context, INPUT::KEYCODE_UP );
        ASSERT_TRUE( 2 == form.GetSelection()[ 0 ] );
        PressKey( context, INPUT::KEYCODE_END );
        ASSERT_TRUE( 5 == form.GetSelection()[ 0 ] );
        PressKey( context, INPUT::KEYCODE_RETURN );
        ASSERT_TRUE( 1 == activated.count && "/c.dat" == static_cast< CORE::TCloneableString* >( activated.data[ 0 ] )->GetData() );

        // a double click: on a file it activates it, on a folder it opens it
        context->RenderFrame( 500 );
        ClickWidget( context, form.GetWidget( "Tile_3" ) );
        ClickWidget( context, form.GetWidget( "Tile_3" ) );
        ASSERT_TRUE( 2 == activated.count && "/a.png" == static_cast< CORE::TCloneableString* >( activated.data[ 1 ] )->GetData() );
        context->RenderFrame( 500 );
        ClickWidget( context, form.GetWidget( "Tile_2" ) );
        ClickWidget( context, form.GetWidget( "Tile_2" ) );
        ASSERT_TRUE( "/textures" == form.GetCurrentDirectory() && 2 == activated.count );
        context->RenderFrame( 16 );
        form.Update( 0 );
        ASSERT_TRUE( 5 == form.GetRealizedTileCount() && form.GetSelection().empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser: The actions of the items are a context menu of the tiles and of the list: a right click selects the item and opens the menu, a choice is notified for the selection, folders and a browser without actions get no menu" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CContentBrowserForm form( context );
        ASSERT_TRUE( form.Build() );
        ASSERT_TRUE( form.AddRoot( "Content", MakeContent() ) );
        form.SetViewMode( GUI::CContentBrowserForm::VIEWMODE_THUMBNAILS );
        context->RenderFrame( 16 );
        form.Update( 0 );
        CEventRecorder chosen( &form, GUI::CContentBrowserForm::ItemActionEvent );

        // no actions: a right click selects, there is no menu
        GUI::CWidget* fileTile = form.GetWidget( "Tile_3" );
        GUI::CWidget* folderTile = form.GetWidget( "Tile_2" );
        ASSERT_TRUE( GUCEF_NULL != fileTile && GUCEF_NULL != folderTile );
        if ( GUCEF_NULL == fileTile || GUCEF_NULL == folderTile )
            return;
        context->FlushChanges();
        const GUI::CRect fileRect = fileTile->GetRect();
        const GUI::CRect folderRect = folderTile->GetRect();
        ClickAt( context, fileRect.left + fileRect.width / 2, fileRect.top + fileRect.height / 2, GUI::MOUSEBUTTON_RIGHT );
        ASSERT_TRUE( !form.IsItemActionsOpen() && GUCEF_NULL == context->GetPopup() );

        GUI::TContextMenuItemVector actions;
        actions.push_back( GUI::CContextMenuItem( "open", "Open", "Enter" ) );
        actions.push_back( GUI::CContextMenuItem::Separator() );
        actions.push_back( GUI::CContextMenuItem( "remove", "Remove", CORE::CString::Empty, false ) );
        form.SetItemActions( actions );
        ASSERT_TRUE( 3 == form.GetItemActions().size() );

        // a right click on a file: it is the selection and its menu opens; the first item is chosen with a click on it
        context->RenderFrame( 500 );
        ClickAt( context, fileRect.left + fileRect.width / 2, fileRect.top + fileRect.height / 2, GUI::MOUSEBUTTON_RIGHT );
        ASSERT_TRUE( 1 == form.GetSelection().size() && 3 == form.GetSelection()[ 0 ] && form.IsItemActionsOpen() );
        GUI::CPopupMenu* menu = GUI::CWidget::As< GUI::CPopupMenu >( context->GetPopup() );
        ASSERT_TRUE( GUCEF_NULL != menu && 3 == menu->GetItems().size() );
        if ( GUCEF_NULL == menu )
            return;
        context->FlushChanges();
        context->RenderFrame( 500 );
        const GUI::CRect menuRect = menu->GetRect();
        ClickAt( context, menuRect.left + 10, menuRect.top + menu->GetRowHeight() / 2 );
        ASSERT_TRUE( 1 == chosen.count && "open" == static_cast< CORE::TCloneableString* >( chosen.data[ 0 ] )->GetData() );
        ASSERT_TRUE( !form.IsItemActionsOpen() && 1 == form.GetSelectedPaths().size() && "/a.png" == form.GetSelectedPaths()[ 0 ] );

        // a disabled action is not chosen; a folder has no menu
        ASSERT_FALSE( form.ChooseItemAction( "remove" ) );
        ASSERT_FALSE( form.ChooseItemAction( "unknown" ) );
        context->RenderFrame( 500 );
        ClickAt( context, folderRect.left + folderRect.width / 2, folderRect.top + folderRect.height / 2, GUI::MOUSEBUTTON_RIGHT );
        ASSERT_TRUE( !form.IsItemActionsOpen() && 1 == chosen.count );

        // the list of the details view: its context menu has the same actions
        form.SetViewMode( GUI::CContentBrowserForm::VIEWMODE_DETAILS );
        context->RenderFrame( 16 );
        GUI::CGridView* grid = form.GetWidgetAs< GUI::CGridView >( "Items" );
        ASSERT_TRUE( GUCEF_NULL != grid );
        if ( GUCEF_NULL == grid )
            return;
        ASSERT_TRUE( grid->OpenContextMenu( 4, 0, 100, 100 ) );
        ASSERT_TRUE( form.IsItemActionsOpen() && 1 == form.GetSelection().size() && 4 == form.GetSelection()[ 0 ] );
        ASSERT_TRUE( grid->ChooseContextMenuItem( "open" ) );
        ASSERT_TRUE( 2 == chosen.count && "open" == static_cast< CORE::TCloneableString* >( chosen.data[ 1 ] )->GetData() && "/b.txt" == form.GetSelectedPaths()[ 0 ] );
        const GUI::TContextMenuItemVector withActions = grid->GetContextMenuItems();
        ASSERT_TRUE( withActions.size() > 5 && "open" == withActions[ 0 ].id && GUI::CGridView::ContextMenuExportCsvId == withActions.back().id );
        grid->CloseContextMenu();

        // a folder has none of the actions: the standard menu of the list only; switched off there is no menu at all
        ASSERT_TRUE( grid->OpenContextMenu( 0, 0, 100, 100 ) );
        ASSERT_TRUE( GUI::CGridView::ContextMenuCopyCellId == grid->GetContextMenuItems()[ 0 ].id );
        grid->CloseContextMenu();
        grid->SetProperty( "DefaultContextMenu", "false" );
        ASSERT_FALSE( grid->OpenContextMenu( 0, 0, 100, 100 ) );        // a folder
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser: A layout of the form saves and loads again: the new form browses the roots it is given, and the tiles are made again" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CContentBrowserForm first( context );
        ASSERT_TRUE( first.Build() );
        CORE::CDataNode layout;
        ASSERT_TRUE( first.SaveLayout( layout ) );

        GUI::CContentBrowserForm second( context );
        ASSERT_TRUE( second.AddRoot( "Content", MakeContent() ) );
        ASSERT_TRUE( second.LoadLayout( layout ) && second.Show() );
        ASSERT_TRUE( HasWidget( second, "Folders" ) && HasWidget( second, "Items" ) && HasWidget( second, "Thumbs" ) );
        ASSERT_TRUE( 6 == second.GetListedCount() && 6 == second.GetWidgetAs< GUI::CGridView >( "Items" )->GetRowCount() );
        context->RenderFrame( 16 );
        CEventRecorder selection( &second, GUI::CContentBrowserForm::SelectionChangedEvent );
        ClickRow( context, second.GetWidgetAs< GUI::CGridView >( "Items" ), 3 );
        ASSERT_TRUE( 1 == selection.count );
        CEventRecorder folderChanged( &second, GUI::CContentBrowserForm::FolderChangedEvent );
        DoubleClickRow( context, second.GetWidgetAs< GUI::CGridView >( "Items" ), 1 );
        ASSERT_TRUE( 1 == folderChanged.count && "/meshes" == second.GetCurrentDirectory() );

        // loaded again while it shows tiles: they are made again in the new widgets
        second.SetViewMode( GUI::CContentBrowserForm::VIEWMODE_THUMBNAILS );
        context->RenderFrame( 16 );
        second.Update( 0 );
        ASSERT_TRUE( 2 == second.GetRealizedTileCount() );
        ASSERT_TRUE( second.LoadLayout( layout ) );
        context->RenderFrame( 16 );
        second.Update( 0 );
        ASSERT_TRUE( 2 == second.GetRealizedTileCount() && "/meshes" == second.GetCurrentDirectory() );
        ASSERT_TRUE( second.GetWidget( "Thumbs" )->IsVisible() && !second.GetWidget( "Items" )->IsVisible() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser: An alternate root gets a switch in the tool bar, the switch and the functions go between the two views and remember the folder of the files, and the filter and the opening of a folder are notified" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CContentBrowserForm form( context );
        ASSERT_TRUE( form.Build() );
        ASSERT_TRUE( form.AddRoot( "Content", MakeContent() ) && form.AddRoot( "Grouped", MakeContent() ) );
        context->RenderFrame( 16 );
        form.Update( 0 );
        GUI::CWidget* viewSwitch = form.GetWidget( "ViewSwitch" );
        ASSERT_TRUE( GUCEF_NULL != viewSwitch && !viewSwitch->GetBoolProperty( GUI::EWidgetProperty_Visible ) );
        ASSERT_TRUE( form.GetAlternateRootName().IsNULLOrEmpty() && !form.IsAlternateViewActive() );
        ASSERT_FALSE( form.SetAlternateRoot( "Nothing", "Files", "Resources" ) );

        // the switch is there when there is an alternate root
        ASSERT_TRUE( form.SetAlternateRoot( "Grouped", "Files", "Resources" ) && "Grouped" == form.GetAlternateRootName() );
        context->RenderFrame( 16 );
        form.Update( 0 );
        ASSERT_TRUE( viewSwitch->GetBoolProperty( GUI::EWidgetProperty_Visible ) && !form.IsAlternateViewActive() );
        GUI::CCombobox* combobox = form.GetWidgetAs< GUI::CCombobox >( "ViewSwitch" );
        ASSERT_TRUE( GUCEF_NULL != combobox && 0 == combobox->GetSelectedIndex() );

        // to the alternate view and back: the folder of the files is where it was
        CEventRecorder switched( &form, GUI::CContentBrowserForm::ViewSwitchedEvent );
        ASSERT_TRUE( form.NavigateTo( "Content", "/textures" ) && "Content" == form.GetCurrentRootName() );
        form.SetAlternateViewActive( true );
        ASSERT_TRUE( form.IsAlternateViewActive() && "Grouped" == form.GetCurrentRootName() && "/" == form.GetCurrentDirectory() && 1 == combobox->GetSelectedIndex() );
        ASSERT_TRUE( 0 == switched.count );
        form.SetAlternateViewActive( false );
        ASSERT_TRUE( !form.IsAlternateViewActive() && "Content" == form.GetCurrentRootName() && "/textures" == form.GetCurrentDirectory() && 0 == combobox->GetSelectedIndex() );

        // the person's choice with the switch is notified; going to the root another way moves the switch
        combobox->ChangeValueByUser( GUI::EWidgetProperty_SelectedIndex, "1" );
        ASSERT_TRUE( 1 == switched.count && form.IsAlternateViewActive() && "Grouped" == form.GetCurrentRootName() );
        combobox->ChangeValueByUser( GUI::EWidgetProperty_SelectedIndex, "0" );
        ASSERT_TRUE( 2 == switched.count && !form.IsAlternateViewActive() && "/textures" == form.GetCurrentDirectory() );
        ASSERT_TRUE( form.NavigateTo( "Grouped", "/" ) && 1 == combobox->GetSelectedIndex() && form.IsAlternateViewActive() );
        ASSERT_TRUE( 2 == switched.count );

        // the filter line and the opening of a folder tell the application
        CEventRecorder filterChanged( &form, GUI::CContentBrowserForm::FilterChangedEvent );
        form.SetFilter( "rock" );
        ASSERT_TRUE( 1 == filterChanged.count );
        form.SetFilter( "rock" );
        ASSERT_TRUE( 1 == filterChanged.count );
        form.SetFilter( CORE::CString::Empty );
        ASSERT_TRUE( 2 == filterChanged.count );
        form.NavigateTo( "", "/" );
        context->RenderFrame( 16 );
        GUI::CGridView* grid = form.GetWidgetAs< GUI::CGridView >( "Items" );
        CEventRecorder folderActivated( &form, GUI::CContentBrowserForm::FolderActivatedEvent );
        CEventRecorder fileActivated( &form, GUI::CContentBrowserForm::ItemActivatedEvent );
        DoubleClickRow( context, grid, 2 );
        ASSERT_TRUE( 1 == folderActivated.count && 0 == fileActivated.count && "/textures" == static_cast< CORE::TCloneableString* >( folderActivated.data[ 0 ] )->GetData() );
        ASSERT_TRUE( "/textures" == form.GetCurrentDirectory() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser: A root with an order of its own lists its folders by rank in the list and in the tree, and the alternate view gives the tree and the list the room for long names" )
    try
    {
        class COrderOfTheTest : public GUI::CIContentItemOrder
        {
            public:
            virtual Int32 GetRank( const CORE::CString& path, bool isDirectory ) const
            {
                return isDirectory ? ( "/textures" == path ? 1 : ( "/meshes" == path ? 2 : ( "/empty" == path ? 3 : 0 ) ) ) : 0;
            }
        };
        COrderOfTheTest order;
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CContentBrowserForm form( context );
        ASSERT_TRUE( form.Build() );
        ASSERT_TRUE( form.AddRoot( "Content", MakeContent() ) && form.AddRoot( "Ordered", MakeContent() ) );
        ASSERT_FALSE( form.SetRootOrder( "Nothing", &order ) );
        ASSERT_TRUE( form.SetRootOrder( "Ordered", &order ) );
        context->RenderFrame( 16 );

        // by name in the root without an order, by rank in the root with one; the files stay behind the folders, by name
        ASSERT_TRUE( form.NavigateTo( "Content", "/" ) );
        CORE::CString::StringVector names = form.GetListedNames();
        ASSERT_TRUE( 6 == names.size() && "empty/" == names[ 0 ] && "meshes/" == names[ 1 ] && "textures/" == names[ 2 ] && "a.png" == names[ 3 ] );
        ASSERT_TRUE( form.NavigateTo( "Ordered", "/" ) );
        names = form.GetListedNames();
        ASSERT_TRUE( 6 == names.size() && "textures/" == names[ 0 ] && "meshes/" == names[ 1 ] && "empty/" == names[ 2 ] && "a.png" == names[ 3 ] );
        // the tree of the root has the same order
        form.GoBack();
        form.NavigateTo( "Ordered", "/" );
        context->RenderFrame( 16 );
        const CORE::CString::StringVector tree = TreeItems( form );
        size_t texturesAt = tree.size(), emptyAt = tree.size();
        for ( size_t i=0; i<tree.size(); ++i )
        {
            if ( tree[ i ].HasSubstr( "textures" ) >= 0 && texturesAt == tree.size() && tree[ i ].HasSubstr( "detail" ) < 0 ) texturesAt = i;
            if ( tree[ i ].HasSubstr( "empty" ) >= 0 ) emptyAt = i;
        }
        ASSERT_TRUE( texturesAt < emptyAt && emptyAt < tree.size() );

        // the alternate view: the tree has more room than in the files view
        ASSERT_TRUE( form.SetAlternateRoot( "Ordered", "Files", "Resources" ) );
        form.NavigateTo( "Content", "/" );
        context->RenderFrame( 16 );
        form.Update( 0 );
        context->RenderFrame( 16 );
        const Int32 filesTree = form.GetWidget( "Folders" )->GetRect().width;
        form.SetAlternateViewActive( true );
        context->RenderFrame( 16 );
        form.Update( 0 );
        context->RenderFrame( 16 );
        const Int32 alternateTree = form.GetWidget( "Folders" )->GetRect().width;
        ASSERT_TRUE( alternateTree > filesTree + 20 );
        form.SetAlternateViewActive( false );
        context->RenderFrame( 16 );
        form.Update( 0 );
        context->RenderFrame( 16 );
        ASSERT_TRUE( form.GetWidget( "Folders" )->GetRect().width == filesTree );

        // a share of the width of its own for the tree (a narrow panel of a tree of joints), clamped; 0 is the default again
        ASSERT_TRUE( 0.0f == form.GetFolderShare() );
        form.SetFolderShare( 0.5f );
        context->RenderFrame( 16 );
        form.Update( 0 );
        context->RenderFrame( 16 );
        ASSERT_TRUE( 0.5f == form.GetFolderShare() && form.GetWidget( "Folders" )->GetRect().width > filesTree + 20 );
        ASSERT_TRUE( form.GetWidget( "Items" )->GetRect().left >= form.GetWidget( "Folders" )->GetRect().left + form.GetWidget( "Folders" )->GetRect().width );
        form.SetFolderShare( 2.0f );
        ASSERT_TRUE( 0.9f == form.GetFolderShare() );
        form.SetFolderShare( 0.0f );
        context->RenderFrame( 16 );
        form.Update( 0 );
        context->RenderFrame( 16 );
        ASSERT_TRUE( 0.0f == form.GetFolderShare() && form.GetWidget( "Folders" )->GetRect().width == filesTree );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser decorations: An item has the state fields, compares and copies with them, and starts without state" )
    try
    {
        GUI::CContentBrowserForm::TItem plain;
        ASSERT_TRUE( 0 == plain.flags && plain.badgeIconName.IsNULLOrEmpty() && plain.badgeText.IsNULLOrEmpty() && plain.statusText.IsNULLOrEmpty() && !plain.decorated );
        GUI::CContentBrowserForm::TItem other;
        ASSERT_TRUE( plain == other && !( plain != other ) );
        GUI::CContentBrowserForm::TItem copy = plain;
        ASSERT_TRUE( copy == plain );
        copy.flags = GUI::CIContentItemDecorator::ITEMFLAG_BROWSABLE | GUI::CIContentItemDecorator::ITEMFLAG_ACCENT;
        ASSERT_TRUE( copy != plain );
        copy = plain;
        copy.badgeIconName = "check";
        ASSERT_TRUE( copy != plain );
        copy = plain;
        copy.badgeText = "Open";
        ASSERT_TRUE( copy != plain );
        copy = plain;
        copy.statusText = "Pack";
        ASSERT_TRUE( copy != plain );
        copy = plain;
        copy.decorated = true;
        ASSERT_TRUE( copy != plain );
        other = copy;
        ASSERT_TRUE( other == copy );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser decorations: Without a decorator the form is what it was, in both views, also after a decorator was set and taken away" )
    try
    {
        CPackScene never( 0, false );
        CPackScene once( 0, true );
        once.form.SetItemDecorator( GUCEF_NULL );
        once.Frame( 16 );
        ASSERT_TRUE( 0 == never.decorator.calls );
        ASSERT_TRUE( 4 == never.Grid()->GetColumnCount() && 4 == once.Grid()->GetColumnCount() );

        CORE::CString neverDetails, onceDetails;
        Describe( never.form.GetWidget( "Items" ), neverDetails );
        Describe( once.form.GetWidget( "Items" ), onceDetails );
        ASSERT_TRUE( neverDetails == onceDetails );
        ASSERT_TRUE( neverDetails.HasSubstr( "Decor" ) < 0 );
        ASSERT_TRUE( never.form.GetListedNames() == once.form.GetListedNames() );
        for ( UInt32 r=0; r<never.Grid()->GetRowCount(); ++r )
            ASSERT_TRUE( never.Grid()->GetRowCells( r ) == once.Grid()->GetRowCells( r ) );

        never.form.SetViewMode( GUI::CContentBrowserForm::VIEWMODE_THUMBNAILS );
        once.form.SetViewMode( GUI::CContentBrowserForm::VIEWMODE_THUMBNAILS );
        never.Frame( 16 );
        once.Frame( 16 );
        CORE::CString neverTiles, onceTiles;
        Describe( never.form.GetWidget( "Thumbs" ), neverTiles );
        Describe( once.form.GetWidget( "Thumbs" ), onceTiles );
        ASSERT_TRUE( neverTiles == onceTiles && neverTiles.HasSubstr( "Decor" ) < 0 && neverTiles.HasSubstr( "Tile_0" ) >= 0 );
        ASSERT_TRUE( 0 == never.decorator.calls && !never.form.IsSpinnerAnimating() && 0 == never.form.GetDecorationRequestCount() );
        ASSERT_TRUE( GUCEF_NULL == never.form.GetItemDecorator() && GUCEF_NULL == once.form.GetItemDecorator() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser decorations: The details ask the decorator for the rows in view only, again for rows that scroll into view, never twice for a row" )
    try
    {
        CPackScene scene( 500 );
        GUI::CGridView* grid = scene.Grid();
        ASSERT_TRUE( 507 == scene.form.GetListedCount() && GUCEF_NULL != grid );     // the folder, the 6 files and 500 more
        const Int32 visible = grid->GetVisibleRowCount();
        ASSERT_TRUE( visible > 3 );
        ASSERT_TRUE( scene.decorator.calls >= 1 && "/packs" == scene.decorator.lastFolder );
        const UInt32 firstAsked = (UInt32) scene.decorator.askedPaths.size();
        ASSERT_TRUE( firstAsked >= (UInt32) visible && firstAsked <= (UInt32) visible + 2 );
        for ( UInt32 i=0; i<firstAsked; ++i )
            ASSERT_TRUE( scene.decorator.askedPaths[ i ] == scene.form.GetListedItem( i ).path );   // the rows from the top, in order

        // nothing changed: nothing is asked
        const UInt32 calls = scene.decorator.calls;
        scene.Frame( 16 );
        scene.Frame( 16 );
        ASSERT_TRUE( calls == scene.decorator.calls );

        // the rows far below come into view: those are asked, the rows between are not
        grid->SetIntProperty( GUI::EWidgetProperty_ScrollPosition, 300 );
        scene.Frame( 16 );
        ASSERT_TRUE( scene.decorator.calls > calls );
        ASSERT_TRUE( 1 == scene.decorator.CountAsked( scene.form.GetListedItem( 301 ).path ) && 0 == scene.decorator.CountAsked( scene.form.GetListedItem( 150 ).path ) );
        ASSERT_TRUE( scene.decorator.askedPaths.size() < (size_t) ( 2 * visible + 6 ) );
        ASSERT_TRUE( scene.form.GetDecorationRequestCount() == (UInt32) scene.decorator.askedPaths.size() );

        // back at the top the rows are known: no new ask, and no row was asked twice
        grid->SetIntProperty( GUI::EWidgetProperty_ScrollPosition, 0 );
        scene.Frame( 16 );
        ASSERT_TRUE( scene.decorator.askedPaths.size() < (size_t) ( 2 * visible + 6 ) );
        for ( UInt32 i=0; i<scene.decorator.askedPaths.size(); ++i )
            ASSERT_TRUE( 1 == scene.decorator.CountAsked( scene.decorator.askedPaths[ i ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser decorations: The thumbnail view asks for the tiles in view only, and again for tiles that scroll into view" )
    try
    {
        CPackScene scene( 500 );
        scene.form.SetThumbnailSize( 64 );
        const size_t askedByDetails = scene.decorator.askedPaths.size();
        scene.form.SetViewMode( GUI::CContentBrowserForm::VIEWMODE_THUMBNAILS );
        scene.Frame( 16 );
        const UInt32 realized = scene.form.GetRealizedTileCount();
        ASSERT_TRUE( realized > 0 && realized < 200 );
        ASSERT_TRUE( scene.decorator.askedPaths.size() > 0 && scene.decorator.askedPaths.size() <= askedByDetails + (size_t) realized );
        ASSERT_TRUE( 0 == scene.decorator.CountAsked( scene.form.GetListedItem( 400 ).path ) );
        const size_t before = scene.decorator.askedPaths.size();
        ASSERT_TRUE( before < askedByDetails + (size_t) realized + 1 );

        GUI::CScrollPanel* thumbs = GUI::CWidget::ToScrollPanel( scene.form.GetWidget( "Thumbs" ) );
        thumbs->SetScrollPosition( 40 * scene.form.GetTilesPerRow() * 20 );
        scene.Frame( 16 );
        ASSERT_TRUE( scene.decorator.askedPaths.size() > before && scene.decorator.askedPaths.size() < before + (size_t) realized + 4 );
        for ( UInt32 i=0; i<scene.decorator.askedPaths.size(); ++i )
            ASSERT_TRUE( 1 == scene.decorator.CountAsked( scene.decorator.askedPaths[ i ] ) );
        ASSERT_TRUE( 0 == scene.decorator.CountAsked( scene.form.GetListedItem( 506 ).path ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser decorations: A file the decorator does not list is left out after RefreshFilter, a folder never, and it is back without the decorator" )
    try
    {
        CPackScene scene( 0 );
        const UInt32 all = scene.form.GetListedCount();
        ASSERT_TRUE( all > 2 && "b_open.zip" == scene.form.GetListedItem( 2 ).name );
        scene.decorator.unlistedName = "b_open.zip";
        scene.Frame( 16 );
        ASSERT_TRUE( all == scene.form.GetListedCount() );
        scene.form.RefreshFilter();
        scene.Frame( 16 );
        ASSERT_TRUE( all - 1 == scene.form.GetListedCount() && "b_open.zip" != scene.form.GetListedItem( 2 ).name );
        // everything has this in its path: the folders stay
        scene.decorator.unlistedName = "/";
        scene.form.RefreshFilter();
        scene.Frame( 16 );
        ASSERT_TRUE( 1 == scene.form.GetListedCount() && scene.form.GetListedItem( 0 ).isDirectory );
        scene.form.SetItemDecorator( GUCEF_NULL );
        scene.form.RefreshFilter();
        scene.Frame( 16 );
        ASSERT_TRUE( all == scene.form.GetListedCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser decorations: ItemsChangedEvent makes the form ask for the items in view again, in one ask per frame however many changes came" )
    try
    {
        CPackScene scene( 0 );
        scene.decorator.Spec( "b_open.zip" ).flags = GUI::CIContentItemDecorator::ITEMFLAG_BROWSABLE;
        scene.decorator.Changed();
        scene.Frame( 16 );
        GUI::CGridView* grid = scene.Grid();
        const UInt32 askedBefore = scene.form.GetDecorationRequestCount();
        const UInt32 callsBefore = scene.decorator.calls;
        ASSERT_TRUE( IsShown( DetailsDecor( grid, 2, "Chevron" ) ) );       // the folder "sub/" is row 0, a_ is row 1, b_open is row 2

        // the state of the item changes: the chevron goes, the spinner comes; three notifications, one ask
        scene.decorator.Spec( "b_open.zip" ).flags = GUI::CIContentItemDecorator::ITEMFLAG_BUSY;
        scene.decorator.Changed();
        scene.decorator.Changed();
        scene.decorator.Changed();
        ASSERT_TRUE( callsBefore == scene.decorator.calls );                 // not asked until the frame
        scene.Frame( 16 );
        ASSERT_TRUE( callsBefore + 1 == scene.decorator.calls );
        ASSERT_TRUE( scene.form.GetDecorationRequestCount() > askedBefore );
        ASSERT_TRUE( !IsShown( DetailsDecor( grid, 2, "Chevron" ) ) && IsShown( DetailsDecor( grid, 2, "Spinner" ) ) );
        ASSERT_TRUE( 0 != ( scene.form.GetListedItem( 2 ).flags & GUI::CIContentItemDecorator::ITEMFLAG_BUSY ) );

        // a decorator that is not the form's own does not reach it any more
        scene.form.SetItemDecorator( GUCEF_NULL );
        const UInt32 calls = scene.decorator.calls;
        scene.decorator.Changed();
        scene.Frame( 16 );
        ASSERT_TRUE( calls == scene.decorator.calls );
        ASSERT_TRUE( 0 == scene.form.GetListedItem( 2 ).flags );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser decorations: Details rows show the chevron, the accent, the spinner, the warning, the badge, the label and the status as the flags say" )
    try
    {
        CPackScene scene( 0 );
        CTestItemDecorator& d = scene.decorator;
        const UInt32 browsable = GUI::CIContentItemDecorator::ITEMFLAG_BROWSABLE;
        d.Spec( "a_remarkably_long_descriptive_name_of_the_kind_that_big_games_ship_in_their_packs.zip" ).flags = browsable;
        d.Spec( "a_remarkably_long_descriptive_name_of_the_kind_that_big_games_ship_in_their_packs.zip" ).badgeText = "Local";
        d.Spec( "b_open.zip" ).flags = browsable | GUI::CIContentItemDecorator::ITEMFLAG_ACCENT;
        d.Spec( "b_open.zip" ).status = "Open on the server";
        d.Spec( "c_busy.zip" ).flags = browsable | GUI::CIContentItemDecorator::ITEMFLAG_BUSY;
        d.Spec( "d_broken.zip" ).flags = browsable | GUI::CIContentItemDecorator::ITEMFLAG_ERROR;
        d.Spec( "d_broken.zip" ).status = "the archive is damaged";
        d.Spec( "d_broken.zip" ).badgeIcon = GUI::CIContentItemDecorator::BadgeCheck;
        d.Spec( "e_checked.zip" ).badgeIcon = GUI::CIContentItemDecorator::BadgeCheck;
        d.Spec( "e_checked.zip" ).badgeText = "Converted";
        d.Changed();
        scene.Frame( 16 );
        scene.Frame( 16 );
        GUI::CGridView* grid = scene.Grid();
        ASSERT_TRUE( 6 == grid->GetColumnCount() && 7 == grid->GetRowCount() );
        const Int32 plain = 6;      // rows: sub/, a_, b_, c_, d_, e_, plain.png

        // a plain file has nothing over it; a pack that can be browsed has the chevron, in grey
        ASSERT_TRUE( !IsShown( DetailsDecor( grid, plain, "Chevron" ) ) && !IsShown( DetailsDecor( grid, plain, "Spinner" ) ) && !IsShown( DetailsDecor( grid, plain, "Warning" ) ) && !IsShown( DetailsDecor( grid, plain, "Badge" ) ) );
        ASSERT_TRUE( IsShown( DetailsDecor( grid, 1, "Chevron" ) ) && CommandCount( DetailsDecor( grid, 1, "Chevron" ) ) > 0 );
        ASSERT_FALSE( IsShown( DetailsDecor( grid, 1, "Spinner" ) ) );

        // accent: the chevron is drawn in the accent colour, the other one is not
        ASSERT_TRUE( IsShown( DetailsDecor( grid, 2, "Chevron" ) ) );
        ASSERT_TRUE( FirstColour( DetailsDecor( grid, 2, "Chevron" ) ).b == 255 && FirstColour( DetailsDecor( grid, 2, "Chevron" ) ) != FirstColour( DetailsDecor( grid, 1, "Chevron" ) ) );

        // busy: the spinner replaces the chevron
        ASSERT_TRUE( IsShown( DetailsDecor( grid, 3, "Spinner" ) ) && !IsShown( DetailsDecor( grid, 3, "Chevron" ) ) && CommandCount( DetailsDecor( grid, 3, "Spinner" ) ) > 0 );

        // failed: the warning over the icon in the place of the badge, with the chevron still there
        ASSERT_TRUE( IsShown( DetailsDecor( grid, 4, "Warning" ) ) && IsShown( DetailsDecor( grid, 4, "Chevron" ) ) && !IsShown( DetailsDecor( grid, 4, "Badge" ) ) );

        // the badge, and its text in the label column, which is cut with an ellipsis when it does not fit
        ASSERT_TRUE( IsShown( DetailsDecor( grid, 5, "Badge" ) ) && CommandCount( DetailsDecor( grid, 5, "Badge" ) ) > 0 && !IsShown( DetailsDecor( grid, 5, "Chevron" ) ) );
        ASSERT_TRUE( "Converted" == grid->GetText( 4, 5 ) && "Local" == grid->GetText( 4, 1 ) && grid->GetText( 4, plain ).IsNULLOrEmpty() );

        // the status is the tooltip of the row, after the whole name when the name is cut
        GUI::CRect cell;
        ASSERT_TRUE( grid->GetCellRect( 2, 1, cell ) && "Open on the server" == grid->GetTooltipAt( cell.left + 3, cell.top + 3 ) );
        ASSERT_TRUE( grid->GetCellRect( 4, 1, cell ) && "the archive is damaged" == grid->GetTooltipAt( cell.left + 3, cell.top + 3 ) );
        ASSERT_TRUE( grid->GetCellRect( plain, 1, cell ) && grid->GetTooltipAt( cell.left + 3, cell.top + 3 ).IsNULLOrEmpty() );
        ASSERT_TRUE( grid->GetCellRect( 4, 0, cell ) );
        ASSERT_TRUE( grid->GetTooltipAt( cell.left + 3, cell.top + 3 ).HasSubstr( "the archive is damaged" ) >= 0 );

        // sorting by the columns of the decorations changes nothing; by the name still does
        const CORE::CString::StringVector names = scene.form.GetListedNames();
        ASSERT_TRUE( grid->GetCellRect( 0, 4, cell ) );
        ClickAt( scene.context, grid->GetRect().left + cell.left + 3, grid->GetRect().top + 4 );
        ASSERT_TRUE( names == scene.form.GetListedNames() );
        ASSERT_TRUE( grid->GetCellRect( 0, 0, cell ) );
        ClickAt( scene.context, grid->GetRect().left + cell.left + 3, grid->GetRect().top + 4 );
        ASSERT_TRUE( names != scene.form.GetListedNames() );        // the name column sorts the other way round
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser decorations: Tiles show the chevron in the corner, the spinner, the warning over the icon, the badge, the label under the thumbnail and the status in the tooltip" )
    try
    {
        CPackScene scene( 0 );
        CTestItemDecorator& d = scene.decorator;
        const UInt32 browsable = GUI::CIContentItemDecorator::ITEMFLAG_BROWSABLE;
        d.Spec( "a_remarkably_long_descriptive_name_of_the_kind_that_big_games_ship_in_their_packs.zip" ).flags = browsable;
        d.Spec( "a_remarkably_long_descriptive_name_of_the_kind_that_big_games_ship_in_their_packs.zip" ).badgeText = "A label that is far too long for a tile of this size";
        d.Spec( "b_open.zip" ).flags = browsable | GUI::CIContentItemDecorator::ITEMFLAG_ACCENT;
        d.Spec( "b_open.zip" ).status = "Open on the server";
        d.Spec( "c_busy.zip" ).flags = GUI::CIContentItemDecorator::ITEMFLAG_BUSY;
        d.Spec( "d_broken.zip" ).flags = browsable | GUI::CIContentItemDecorator::ITEMFLAG_ERROR;
        d.Spec( "d_broken.zip" ).badgeIcon = GUI::CIContentItemDecorator::BadgeCircle;
        d.Spec( "e_checked.zip" ).badgeIcon = "pack_glyph";
        d.Changed();
        scene.form.SetThumbnailSize( 64 );
        scene.form.SetViewMode( GUI::CContentBrowserForm::VIEWMODE_THUMBNAILS );
        scene.Frame( 16 );
        scene.Frame( 16 );

        // the tiles are a line higher, for the label
        GUI::CWidget* tile1 = scene.form.GetWidget( "Thumbs" )->GetChildWidget( "Tile_1" );
        ASSERT_TRUE( GUCEF_NULL != tile1 );
        ASSERT_TRUE( !IsShown( TileDecor( scene.form, 6, "Chevron" ) ) && !IsShown( TileDecor( scene.form, 6, "Spinner" ) ) && !IsShown( TileDecor( scene.form, 6, "Warning" ) ) &&
                     !IsShown( TileDecor( scene.form, 6, "Badge" ) ) && !IsShown( TileDecor( scene.form, 6, "BadgeText" ) ) );
        ASSERT_TRUE( IsShown( TileDecor( scene.form, 1, "Chevron" ) ) && IsShown( TileDecor( scene.form, 1, "BadgeText" ) ) );
        ASSERT_TRUE( "A label that is far too long for a tile of this size" == TileDecor( scene.form, 1, "BadgeText" )->GetProperty( GUI::EWidgetProperty_Text ) &&
                     "Ellipsis" == TileDecor( scene.form, 1, "BadgeText" )->GetProperty( GUI::EWidgetProperty_TextOverflow ) );
        ASSERT_TRUE( IsShown( TileDecor( scene.form, 2, "Chevron" ) ) && FirstColour( TileDecor( scene.form, 2, "Chevron" ) ).b == 255 && FirstColour( TileDecor( scene.form, 2, "Chevron" ) ) != FirstColour( TileDecor( scene.form, 1, "Chevron" ) ) );
        ASSERT_TRUE( scene.form.GetWidget( "Thumbs" )->GetChildWidget( "Tile_2" )->GetProperty( GUI::EWidgetProperty_Tooltip ).HasSubstr( "Open on the server" ) >= 0 );
        ASSERT_TRUE( IsShown( TileDecor( scene.form, 3, "Spinner" ) ) && !IsShown( TileDecor( scene.form, 3, "Chevron" ) ) );
        ASSERT_TRUE( IsShown( TileDecor( scene.form, 4, "Warning" ) ) && IsShown( TileDecor( scene.form, 4, "Chevron" ) ) && IsShown( TileDecor( scene.form, 4, "Badge" ) ) );
        ASSERT_TRUE( IsShown( TileDecor( scene.form, 5, "Badge" ) ) && CommandCount( TileDecor( scene.form, 5, "Badge" ) ) > 0 );
        ASSERT_TRUE( scene.form.GetWidget( "Thumbs" )->GetChildWidget( "Tile_5" )->GetChildWidget( "Decor" )->GetChildWidget( "Badge" ) == TileDecor( scene.form, 5, "Badge" ) );

        // the corners are apart: the chevron at the bottom right of the picture, the warning at the top left
        ASSERT_TRUE( TileDecor( scene.form, 4, "Warning" )->GetProperty( GUI::EWidgetProperty_Position ) != TileDecor( scene.form, 4, "Chevron" )->GetProperty( GUI::EWidgetProperty_Position ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser decorations: The spinner turns on the frames of the context, and only while an item in view is busy" )
    try
    {
        CPackScene scene( 500 );
        CTestItemDecorator& d = scene.decorator;
        GUI::CGridView* grid = scene.Grid();
        d.Spec( "c_busy.zip" ).flags = GUI::CIContentItemDecorator::ITEMFLAG_BUSY;
        d.Spec( "z0400.dat" ).flags = GUI::CIContentItemDecorator::ITEMFLAG_BUSY;
        d.Changed();
        scene.Frame( 0 );

        // a busy item is in view: the spinner turns, one step in 90 ms, and the drawing follows
        ASSERT_TRUE( scene.form.IsSpinnerAnimating() && 0 == scene.form.GetSpinnerFrame() && 0 == scene.form.GetSpinnerTimeInMs() );
        const CORE::CString frame0 = CommandsOf( DetailsDecor( grid, 3, "Spinner" ) );
        ASSERT_TRUE( !frame0.IsNULLOrEmpty() );
        scene.Frame( 100 );
        ASSERT_TRUE( 1 == scene.form.GetSpinnerFrame() && 100 == scene.form.GetSpinnerTimeInMs() );
        const CORE::CString frame1 = CommandsOf( DetailsDecor( grid, 3, "Spinner" ) );
        ASSERT_TRUE( frame1 != frame0 );
        scene.Frame( 20 );
        ASSERT_TRUE( 1 == scene.form.GetSpinnerFrame() && 120 == scene.form.GetSpinnerTimeInMs() );
        ASSERT_TRUE( frame1 == CommandsOf( DetailsDecor( grid, 3, "Spinner" ) ) );          // inside a step the drawing stays
        scene.Frame( 1000 );
        ASSERT_TRUE( scene.form.GetSpinnerFrame() < (UInt32) GUI::CContentBrowserForm::SPINNER_FRAME_COUNT );

        // scrolled away from the busy item: nothing turns any more, the time stands still
        grid->SetIntProperty( GUI::EWidgetProperty_ScrollPosition, 100 );
        scene.Frame( 16 );
        ASSERT_FALSE( scene.form.IsSpinnerAnimating() );
        const UInt32 time = scene.form.GetSpinnerTimeInMs();
        const UInt32 frame = scene.form.GetSpinnerFrame();
        scene.Frame( 500 );
        scene.Frame( 500 );
        ASSERT_TRUE( time == scene.form.GetSpinnerTimeInMs() && frame == scene.form.GetSpinnerFrame() && !scene.form.IsSpinnerAnimating() );

        // the other busy item comes into view: it turns again
        grid->SetIntProperty( GUI::EWidgetProperty_ScrollPosition, 395 );
        scene.Frame( 16 );
        ASSERT_TRUE( scene.form.IsSpinnerAnimating() );

        // and when it is not busy any more
        d.Spec( "z0400.dat" ).flags = 0;
        d.Changed();
        scene.Frame( 16 );
        ASSERT_FALSE( scene.form.IsSpinnerAnimating() );

        // the thumbnail view has the same rule
        grid->SetIntProperty( GUI::EWidgetProperty_ScrollPosition, 0 );
        scene.form.SetThumbnailSize( 64 );
        scene.form.SetViewMode( GUI::CContentBrowserForm::VIEWMODE_THUMBNAILS );
        scene.Frame( 16 );
        ASSERT_TRUE( scene.form.IsSpinnerAnimating() );
        const CORE::CString tile0 = CommandsOf( TileDecor( scene.form, 3, "Spinner" ) );
        ASSERT_TRUE( !tile0.IsNULLOrEmpty() );
        scene.Frame( 100 );
        ASSERT_TRUE( CommandsOf( TileDecor( scene.form, 3, "Spinner" ) ) != tile0 );
        d.Spec( "c_busy.zip" ).flags = 0;
        d.Changed();
        scene.Frame( 16 );
        ASSERT_FALSE( scene.form.IsSpinnerAnimating() );
        ASSERT_FALSE( IsShown( TileDecor( scene.form, 3, "Spinner" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser decorations: Rows with long names, a badge and a chevron lint clean in both views" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateLayoutLintContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != context );
        context->RegisterImage( "pack_glyph", MakeSolidImage( 8, 8, 120, 120, 220, 255 ) );
        GUI::CWidget* screen = MakeScreen( context );
        GUI::CContentBrowserForm form( context );
        CTestItemDecorator decorator;
        form.Build( screen );
        form.AddRoot( "Content", MakePackContent( 20 ) );
        form.SetItemDecorator( &decorator );
        const CORE::CString longName = "a_remarkably_long_descriptive_name_of_the_kind_that_big_games_ship_in_their_packs.zip";
        decorator.Spec( longName ).flags = GUI::CIContentItemDecorator::ITEMFLAG_BROWSABLE | GUI::CIContentItemDecorator::ITEMFLAG_ACCENT;
        decorator.Spec( longName ).badgeIcon = GUI::CIContentItemDecorator::BadgeCheck;
        decorator.Spec( longName ).badgeText = "Converted for this site";
        decorator.Spec( longName ).status = "Open on the server";
        decorator.Spec( "b_open.zip" ).flags = GUI::CIContentItemDecorator::ITEMFLAG_BUSY;
        decorator.Spec( "c_busy.zip" ).flags = GUI::CIContentItemDecorator::ITEMFLAG_BROWSABLE | GUI::CIContentItemDecorator::ITEMFLAG_ERROR;
        decorator.Spec( "c_busy.zip" ).badgeIcon = "pack_glyph";
        form.NavigateTo( "Content", "/packs" );
        for ( UInt32 pass=0; pass<2; ++pass )
        {
            context->RenderFrame( 16 );
            form.Update( 0 );
            context->RenderFrame( 16 );
            ASSERT_TRUE( pass > 0 || ( GUCEF_NULL != DetailsDecor( form.GetWidgetAs< GUI::CGridView >( "Items" ), 1, "Chevron" ) && IsShown( DetailsDecor( form.GetWidgetAs< GUI::CGridView >( "Items" ), 1, "Chevron" ) ) ) );
            ASSERT_TRUE( pass == 0 || IsShown( TileDecor( form, 1, "Chevron" ) ) );

            GUI::TLayoutLintFindingVector findings;
            GUI::CLayoutLint lint;
            lint.Run( *context, GUI::CLayoutLintOptions(), findings );
            UInt32 aboutDecorations = 0;
            for ( size_t i=0; i<findings.size(); ++i )
            {
                if ( findings[ i ].widgetPath.HasSubstr( "Decor" ) >= 0 || findings[ i ].otherPath.HasSubstr( "Decor" ) >= 0 )
                {
                    ++aboutDecorations;
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ContentBrowser decorations lint: " << findings[ i ].Describe() );
                }
            }
            ASSERT_TRUE( 0 == aboutDecorations );
            form.SetThumbnailSize( 64 );
            form.SetViewMode( GUI::CContentBrowserForm::VIEWMODE_THUMBNAILS );
        }
        form.SetItemDecorator( GUCEF_NULL );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser columns: In a narrow pane Modified, then Size, then Type leave the details, Name keeps its minimum and the labels of the decorations stay whole; the columns come back in a wider pane" )
    try
    {
        CPackScene scene( 0, true, 9 );
        CTestItemDecorator& d = scene.decorator;
        const UInt32 browsable = GUI::CIContentItemDecorator::ITEMFLAG_BROWSABLE;
        static const char* const labels[] = { "Not converted", "opening...", "failed", "Ogre, cached", "Outdated" };
        static const char* const files[] = { "a_remarkably_long_descriptive_name_of_the_kind_that_big_games_ship_in_their_packs.zip", "b_open.zip", "c_busy.zip", "d_broken.zip", "e_checked.zip" };
        for ( UInt32 f=0; f<5; ++f )
        {
            d.Spec( files[ f ] ).flags = browsable;
            d.Spec( files[ f ] ).badgeText = labels[ f ];
        }
        d.Spec( "plain.png" ).badgeText = "Ogre";
        d.Changed();
        GUI::CGridView* grid = scene.Grid();
        const UInt32 widthsToTry[] = { 900, 620, 450, 380, 300 };
        UInt32 shownBefore = 99;
        Int32 shownAt450 = 0;
        for ( UInt32 w=0; w<5; ++w )
        {
            grid->SetProperty( GUI::EWidgetProperty_Size, "0," + CORE::UInt32ToString( widthsToTry[ w ] ) + " 0,300" );
            scene.Frame( 16 );
            scene.Frame( 16 );
            ASSERT_TRUE( (Int32) widthsToTry[ w ] == grid->GetRect().width );
            ASSERT_TRUE( 6 == grid->GetColumnCount() );

            // the columns leave in the order Modified, Size, Type: a column that is gone means the ones that go before it are gone
            const bool type = !grid->IsColumnHidden( 1 );
            const bool size = !grid->IsColumnHidden( 2 );
            const bool modified = !grid->IsColumnHidden( 3 );
            ASSERT_TRUE( !modified || size );
            ASSERT_TRUE( !size || type );
            ASSERT_TRUE( !grid->IsColumnHidden( 0 ) && !grid->IsColumnHidden( 4 ) && !grid->IsColumnHidden( 5 ) );
            const UInt32 shown = ( type ? 1 : 0 ) + ( size ? 1 : 0 ) + ( modified ? 1 : 0 );
            ASSERT_TRUE( shown <= shownBefore );        // narrower: never more columns
            shownBefore = shown;
            if ( 450 == widthsToTry[ w ] )
                shownAt450 = (Int32) shown;

            // the name keeps its minimum, the label its longest word, whole; what is shown fits the pane
            ASSERT_TRUE( grid->GetColumnWidth( 0 ) >= scene.form.GetNameMinimumWidth() );
            Int32 longest = 0;
            for ( UInt32 l=0; l<5; ++l )
            {
                Int32 textWidth = 0, textHeight = 0;
                scene.context->MeasureText( grid->GetPropertyRef( GUI::EWidgetProperty_Font ), labels[ l ], 0, textWidth, textHeight );
                if ( textWidth > longest )
                    longest = textWidth;
                ASSERT_TRUE( labels[ l ] == grid->GetText( 4, (Int32) l + 1 ) );
            }
            ASSERT_TRUE( grid->GetColumnWidth( 4 ) >= longest + (Int32) GUI::CGridView::CELL_PADDING_LEFT + (Int32) GUI::CGridView::CELL_PADDING_RIGHT );
            ASSERT_TRUE( grid->GetColumnLayout().GetContentWidth() <= grid->GetRect().width );
        }

        // wide: every column; at 450 px the room is short for the dates at least; the narrowest has lost more than 450 px did
        grid->SetProperty( GUI::EWidgetProperty_Size, "0,900 0,300" );
        scene.Frame( 16 );
        scene.Frame( 16 );
        ASSERT_TRUE( !grid->IsColumnHidden( 1 ) && !grid->IsColumnHidden( 2 ) && !grid->IsColumnHidden( 3 ) );
        ASSERT_TRUE( shownAt450 < 3 );
        grid->SetProperty( GUI::EWidgetProperty_Size, "0,450 0,300" );
        scene.Frame( 16 );
        scene.Frame( 16 );
        ASSERT_TRUE( grid->IsColumnHidden( 3 ) );       // Modified is the first to go
        // the decorations follow the columns: the chevron of a pack is in the last column, which is still there
        ASSERT_TRUE( IsShown( DetailsDecor( grid, 1, "Chevron" ) ) );
        grid->SetProperty( GUI::EWidgetProperty_Size, "0,900 0,300" );
        scene.Frame( 16 );
        scene.Frame( 16 );
        ASSERT_TRUE( !grid->IsColumnHidden( 1 ) && !grid->IsColumnHidden( 2 ) && !grid->IsColumnHidden( 3 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser columns: Without a decorator the columns are shared by their weights at normal widths, as before; in a narrow pane the dates leave first" )
    try
    {
        CPackScene scene( 0, false, 9 );
        GUI::CGridView* grid = scene.Grid();
        grid->SetProperty( GUI::EWidgetProperty_Size, "0,900 0,300" );
        scene.Frame( 16 );
        scene.Frame( 16 );
        ASSERT_TRUE( 4 == grid->GetColumnCount() && 900 == grid->GetRect().width );
        Int32 total = 0;
        for ( UInt32 c=0; c<4; ++c )
        {
            ASSERT_TRUE( !grid->IsColumnHidden( c ) );
            total += grid->GetColumnWidth( c );
        }
        const Int32 weights[] = { 46, 22, 12, 20 };
        Int32 used = 0;
        for ( UInt32 c=0; c<3; ++c )
        {
            ASSERT_TRUE( weights[ c ] * total / 100 == grid->GetColumnWidth( c ) );
            used += grid->GetColumnWidth( c );
        }
        ASSERT_TRUE( total - used == grid->GetColumnWidth( 3 ) );

        grid->SetProperty( GUI::EWidgetProperty_Size, "0,200 0,300" );
        scene.Frame( 16 );
        scene.Frame( 16 );
        ASSERT_TRUE( grid->IsColumnHidden( 3 ) && !grid->IsColumnHidden( 0 ) );
        ASSERT_TRUE( grid->GetColumnWidth( 0 ) >= scene.form.GetNameMinimumWidth() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser columns: A narrow details view with decorated rows lints clean" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateLayoutLintContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != context );
        GUI::CWidget* screen = MakeScreen( context );
        GUI::CContentBrowserForm form( context );
        CTestItemDecorator decorator;
        form.Build( screen );
        form.AddRoot( "Content", MakePackContent( 20 ) );
        form.SetItemDecorator( &decorator );
        decorator.Spec( "b_open.zip" ).flags = GUI::CIContentItemDecorator::ITEMFLAG_BROWSABLE;
        decorator.Spec( "b_open.zip" ).badgeText = "Not converted";
        form.NavigateTo( "Content", "/packs" );
        GUI::CGridView* grid = form.GetWidgetAs< GUI::CGridView >( "Items" );
        ASSERT_TRUE( GUCEF_NULL != grid );
        grid->SetProperty( GUI::EWidgetProperty_Size, "0,450 0,300" );
        for ( UInt32 pass=0; pass<3; ++pass )
        {
            context->RenderFrame( 16 );
            form.Update( 0 );
            context->RenderFrame( 16 );
            GUI::TLayoutLintFindingVector findings;
            GUI::CLayoutLint lint;
            lint.Run( *context, GUI::CLayoutLintOptions(), findings );
            UInt32 aboutDetails = 0;
            for ( size_t i=0; i<findings.size(); ++i )
            {
                if ( findings[ i ].widgetPath.HasSubstr( "Items" ) >= 0 || findings[ i ].otherPath.HasSubstr( "Items" ) >= 0 )
                {
                    ++aboutDetails;
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ContentBrowser columns lint: " << findings[ i ].Describe() );
                }
            }
            ASSERT_TRUE( 0 == aboutDetails );
        }
        form.SetItemDecorator( GUCEF_NULL );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Content browser decorations: The segments of the path carry the icon the decorator names, and the breadcrumb bar draws it" )
    try
    {
        CPackScene scene( 0 );
        scene.form.NavigateTo( "Content", "/packs/sub" );
        GUI::CBreadcrumbBar::TItemVector items = scene.form.GetBreadcrumbItems();
        ASSERT_TRUE( 3 == items.size() && "Content" == items[ 0 ].text && "/" == items[ 0 ].id && "packs" == items[ 1 ].text && "/packs" == items[ 1 ].id && "sub" == items[ 2 ].text && "/packs/sub" == items[ 2 ].id );
        ASSERT_TRUE( items[ 0 ].iconName.IsNULLOrEmpty() && items[ 1 ].iconName.IsNULLOrEmpty() && items[ 2 ].iconName.IsNULLOrEmpty() );
        scene.decorator.segmentIconPath = "/packs";
        items = scene.form.GetBreadcrumbItems();
        ASSERT_TRUE( items[ 0 ].iconName.IsNULLOrEmpty() && "pack_glyph" == items[ 1 ].iconName && items[ 2 ].iconName.IsNULLOrEmpty() );

        // without a decorator there is no icon
        scene.form.SetItemDecorator( GUCEF_NULL );
        items = scene.form.GetBreadcrumbItems();
        ASSERT_TRUE( 3 == items.size() && items[ 1 ].iconName.IsNULLOrEmpty() );

        // the bar draws the icon before the text and makes room for it
        GUI::CWidget* screen = MakeScreen( scene.context );
        GUI::CBreadcrumbBar* bar = GUI::CWidget::As< GUI::CBreadcrumbBar >( scene.context->CreateWidget( "BreadcrumbBar", "Crumbs", screen ) );
        ASSERT_TRUE( GUCEF_NULL != bar );
        bar->SetProperty( "Size", "0,400 0,28" );
        scene.form.SetItemDecorator( &scene.decorator );
        items = scene.form.GetBreadcrumbItems();
        bar->SetItems( items );
        bar->Layout( 400, 28 );
        const Int32 withIcon = bar->GetItemRect( 1 ).width;
        GUI::CBreadcrumbBar::TItemVector without = items;
        without[ 1 ].iconName.Clear();
        bar->SetItems( without );
        bar->Layout( 400, 28 );
        ASSERT_TRUE( withIcon > bar->GetItemRect( 1 ).width );
        bar->SetItems( items );
        bar->Layout( 400, 28 );
        UInt32 images = 0;
        for ( size_t i=0; i<bar->GetCommands().size(); ++i )
            if ( GUI::CDrawSurface::COMMAND_IMAGE == bar->GetCommands()[ i ].type && "pack_glyph" == bar->GetCommands()[ i ].image )
                ++images;
        ASSERT_TRUE( 1 == images );
        scene.form.SetItemDecorator( GUCEF_NULL );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END


    RunFormRenderTests( "content browser", &BuildContentScene );
    RunFormLintBaseline( "ContentBrowser", &BuildContentScene );
    RunFormLintBaseline( "ContentBrowserHost448", &BuildContentHost448Scene );
    RunFormLintBaseline( "ContentBrowserHost280", &BuildContentHost280Scene );
    RunFormLintBaseline( "ContentBrowserDecoratedDetails", &BuildDecoratedDetailsScene );
    RunFormLintBaseline( "ContentBrowserDecoratedTiles", &BuildDecoratedThumbnailsScene );
}

/*-------------------------------------------------------------------------*/
