/*
 *  gucefPRODMANGUI_TestApp: GUCEF test application for the gucefPRODMANGUI module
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

#ifndef GUCEF_PRODMANGUI_TESTAPP_TESTPMGUIFIXTURES_H
#define GUCEF_PRODMANGUI_TESTAPP_TESTPMGUIFIXTURES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_PRODMANGUI_TESTAPP_TESTCOMMON_H
#include "gucefPRODMANGUI_TestCommon.h"
#define GUCEF_PRODMANGUI_TESTAPP_TESTCOMMON_H
#endif /* GUCEF_PRODMANGUI_TESTAPP_TESTCOMMON_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What the tests of the forms share: a fake action sink, a fake clock, recorders of events, statuses made by hand and a context to build forms in */
namespace PmGuiTest {

using namespace GUCEF;

/** An action sink that records what it is asked and answers as it is told */
class CFakeActionSink : public PRODMANGUI::CIProductActionSink
{
    public:

    GUCEF::vector< CORE::CString > productIds;
    GUCEF::vector< PRODMAN::CProductStatus::TProductAction > actions;
    GUCEF::vector< CORE::CString > folderProducts;
    GUCEF::vector< CORE::CString > folders;
    bool accept;
    bool acceptFolder;
    CORE::CString refuseReason;

    CFakeActionSink( void ) : PRODMANGUI::CIProductActionSink(), productIds(), actions(), folderProducts(), folders(), accept( true ), acceptFolder( true ), refuseReason( "the fake sink refuses" ) {}

    UInt32 GetCallCount( void ) const { return (UInt32) actions.size(); }

    virtual bool Invoke( const CORE::CString& productId, PRODMAN::CProductStatus::TProductAction action, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE
    {
        productIds.push_back( productId );
        actions.push_back( action );
        if ( !accept )
            reason = refuseReason;
        return accept;
    }

    virtual bool OpenFolder( const CORE::CString& productId, const CORE::CString& folder, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE
    {
        folderProducts.push_back( productId );
        folders.push_back( folder );
        if ( !acceptFolder )
            reason = refuseReason;
        return acceptFolder;
    }
};

/** A clock the test sets */
class CFakeClock : public CORE::CIMonotonicClock
{
    public:

    CFakeClock( void ) : CORE::CIMonotonicClock(), m_now( 1000 ) {}

    virtual UInt64 GetMonotonicTimeInMs( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_now; }

    void Advance( UInt64 milliseconds ) { m_now += milliseconds; }

    private:

    UInt64 m_now;
};

/** Records the events of the forms that carry an action (CProductActionEventData) */
class CActionLog : public CORE::CObserver
{
    public:

    typedef CORE::CTEventHandlerFunctor< CActionLog > TEventCallback;

    GUCEF::vector< CORE::CString > productIds;
    GUCEF::vector< PRODMAN::CProductStatus::TProductAction > actions;
    GUCEF::vector< CORE::CString > reasons;

    CActionLog( CORE::CNotifier* notifier, const CORE::CEvent& id )
        : CORE::CObserver(), productIds(), actions(), reasons()
    {
        TEventCallback callback( this, &CActionLog::OnEvent );
        SubscribeTo( notifier, id, callback );
    }

    virtual ~CActionLog() { UnsubscribeAllFromObserver(); }

    UInt32 GetCount( void ) const { return (UInt32) actions.size(); }

    void OnEvent( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData )
    {
        const PRODMANGUI::CProductActionEventData* data = CORE::CICloneable::CloneableAs< PRODMANGUI::CProductActionEventData >( eventData );
        if ( GUCEF_NULL != data )
        {
            productIds.push_back( data->GetProductId() );
            actions.push_back( data->GetAction() );
            reasons.push_back( data->GetReason() );
        }
    }
};

/** Records the events that carry a string (the id of a product) */
class CStringLog : public CORE::CObserver
{
    public:

    typedef CORE::CTEventHandlerFunctor< CStringLog > TEventCallback;

    GUCEF::vector< CORE::CString > values;

    CStringLog( CORE::CNotifier* notifier, const CORE::CEvent& id )
        : CORE::CObserver(), values()
    {
        TEventCallback callback( this, &CStringLog::OnEvent );
        SubscribeTo( notifier, id, callback );
    }

    virtual ~CStringLog() { UnsubscribeAllFromObserver(); }

    UInt32 GetCount( void ) const { return (UInt32) values.size(); }

    CORE::CString GetLast( void ) const { return values.empty() ? CORE::CString::Empty : values.back(); }

    void OnEvent( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData )
    {
        values.push_back( GUCEF_NULL != eventData ? static_cast< CORE::TCloneableString* >( eventData )->GetData() : CORE::CString::Empty );
    }
};

/** A content feed that serves the icon paths it is given */
class CFakeContentFeed : public PRODMAN::CIContentFeed
{
    public:

    CFakeContentFeed( void ) : PRODMAN::CIContentFeed(), m_art(), m_revision( 1 ) {}

    void SetIcon( const CORE::CString& productId, const CORE::CString& iconPath )
    {
        PRODMAN::CContentProductArt art;
        art.SetProductId( productId );
        art.SetIconPath( iconPath );
        m_art[ productId ] = art;
        ++m_revision;
        NotifyObservers( ContentChangedEvent );
    }

    virtual const CORE::CString& GetFeedId( void ) const GUCEF_VIRTUAL_OVERRIDE { static const CORE::CString feedId = "fake"; return feedId; }
    virtual TContentSource GetContentSource( void ) const GUCEF_VIRTUAL_OVERRIDE { return CONTENTSOURCE_PLAIN; }
    virtual UInt64 GetRevision( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_revision; }
    virtual void GetProducts( PRODMAN::CContentProductArt::TVector& products ) const GUCEF_VIRTUAL_OVERRIDE
    {
        for ( GUCEF::map< CORE::CString, PRODMAN::CContentProductArt >::const_iterator i = m_art.begin(); i != m_art.end(); ++i )
            products.push_back( (*i).second );
    }
    virtual bool GetProductArt( const CORE::CString& productId, PRODMAN::CContentProductArt& art ) const GUCEF_VIRTUAL_OVERRIDE
    {
        GUCEF::map< CORE::CString, PRODMAN::CContentProductArt >::const_iterator i = m_art.find( productId );
        if ( i == m_art.end() )
            return false;
        art = (*i).second;
        return true;
    }
    virtual bool GetHeroImage( const CORE::CString& productId, UInt32 panelWidth, UInt32 panelHeight, PRODMAN::CContentHeroImage& hero ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual void GetNews( const PRODMAN::CContentSelectionRequest& request, PRODMAN::CResolvedNewsItem::TVector& items ) const GUCEF_VIRTUAL_OVERRIDE {}
    virtual void RequestRefresh( void ) GUCEF_VIRTUAL_OVERRIDE {}
    virtual void Update( UInt64 nowMonotonicMs, UInt64 nowUtcMs ) GUCEF_VIRTUAL_OVERRIDE {}

    private:

    GUCEF::map< CORE::CString, PRODMAN::CContentProductArt > m_art;
    UInt64 m_revision;
};

/** The action mask of the actions */
UInt32 Mask( PRODMAN::CProductStatus::TProductAction first );
UInt32 Mask( PRODMAN::CProductStatus::TProductAction first, PRODMAN::CProductStatus::TProductAction second );
UInt32 Mask( PRODMAN::CProductStatus::TProductAction first, PRODMAN::CProductStatus::TProductAction second, PRODMAN::CProductStatus::TProductAction third );

/** A status of a product in a state with the actions of the mask */
PRODMAN::CProductStatus MakeStatus( const CORE::CString& productId, const CORE::CString& name, PRODMAN::CProductStatus::TProductState state, UInt32 actionMask = 0 );

/** A status as a transfer reports: bytes, rate and time left */
PRODMAN::CProductStatus MakeTransfer( const CORE::CString& productId, const CORE::CString& name, PRODMAN::CProductStatus::TProductState state, UInt64 bytesDone, UInt64 bytesTotal, Float64 bytesPerSecond, Int64 etaMs );

/** A null driver context with the dark theme, and what the forms need to live in it */
class CFormFixture
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    UInt32 widgetsBefore;

    CFormFixture( void );

    ~CFormFixture();

    /** Lays out and draws a frame, so what the forms changed is in place */
    void Settle( void );

    /** The number of widgets the context owns now */
    UInt32 WidgetCount( void ) const;

    private:

    CFormFixture( const CFormFixture& src );
    CFormFixture& operator=( const CFormFixture& src );
};

/** The colour at a pixel of a frame */
GUI::CColour PixelOf( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y );

/** Whether the colours are the same give or take the tolerance per channel */
bool SameColour( const GUI::CColour& first, const GUI::CColour& second, Int32 tolerance );

/** How many different colours the pixels of a rectangle of a frame have, up to 64 */
UInt32 CountColours( const IMAGE::TPixelMapPtr& pixels, const GUI::CRect& rect );

} /* namespace PmGuiTest */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANGUI_TESTAPP_TESTPMGUIFIXTURES_H ? */
