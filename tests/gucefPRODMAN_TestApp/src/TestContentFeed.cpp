/*
 *  gucefPRODMAN_TestApp: Application for testing gucefPRODMAN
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PRODMAN_CCONTENTSELECTOR_H
#include "gucefPRODMAN_CContentSelector.h"
#define GUCEF_PRODMAN_CCONTENTSELECTOR_H
#endif /* GUCEF_PRODMAN_CCONTENTSELECTOR_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H
#include "TestProductRig.h"
#define GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H ? */

#include "TestContentFeed.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PRODMAN;
using namespace UpdateTest;
using namespace ProductTest;

namespace {

const UInt64 T0 = 1764000000000ULL;
const UInt64 Hour = 3600000ULL;

CContentSelectionRequest
Request( UInt64 now, const char* store = "direct", const char* language = "en" )
{
    CContentSelectionRequest request;
    request.SetNowUtc( now );
    request.SetStore( store );
    request.SetLanguage( language );
    return request;
}

/*-------------------------------------------------------------------------*/

CORE::CString
IdsOf( const CResolvedNewsItem::TVector& items )
{
    CORE::CString text;
    for ( size_t i=0; i<items.size(); ++i )
        text += ( 0 == i ? "" : "," ) + items[ i ].GetId();
    return text;
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
List( const char* a, const char* b = GUCEF_NULL, const char* c = GUCEF_NULL )
{
    CORE::CString::StringVector values;
    values.push_back( a );
    if ( GUCEF_NULL != b )
        values.push_back( b );
    if ( GUCEF_NULL != c )
        values.push_back( c );
    return values;
}

/*-------------------------------------------------------------------------*/

CNewsAction
Action( CNewsAction::TActionKind kind, const char* target, const char* store = "" )
{
    CNewsAction action;
    action.SetActionKind( kind );
    action.SetTarget( target );
    action.SetStore( store );
    return action;
}

/*-------------------------------------------------------------------------*/

/** Counts the changes a feed reports */
class CFeedChanges : public CORE::CObservingNotifier
{
    public:

    UInt32 m_count;

    explicit CFeedChanges( CIContentFeed& feed ) : CORE::CObservingNotifier(), m_count( 0 )
    {
        typedef CORE::CTEventHandlerFunctor< CFeedChanges > TCallback;
        TCallback onChanged( this, &CFeedChanges::OnChanged );
        SubscribeTo( &feed, CIContentFeed::ContentChangedEvent, onChanged );
    }

    virtual ~CFeedChanges()
    {
        UnsubscribeAllFromObserver();
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString name = "FeedChanges";
        return name;
    }

    void OnChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
    {
        ++m_count;
    }
};

/*-------------------------------------------------------------------------*/

/** Targeting that puts the items the other way round, drops the first and tries to add one that was never selected */
class CCheatingTargeting : public CINewsTargetingProvider
{
    public:

    CORE::CString m_dropId;

    virtual const CORE::CString& GetProviderId( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString id = "cheating";
        return id;
    }

    virtual void Target( const CContentSelectionRequest& request, CResolvedNewsItem::TVector& items ) GUCEF_VIRTUAL_OVERRIDE
    {
        CResolvedNewsItem::TVector targeted;
        for ( size_t i=items.size(); i>0; --i )
            if ( items[ i - 1 ].GetId() != m_dropId )
                targeted.push_back( items[ i - 1 ] );
        CResolvedNewsItem intruder;
        intruder.SetId( "intruder" );
        intruder.SetTitle( "Not in the pack" );
        intruder.SetActionKind( "open-url" );
        intruder.SetActionTarget( "https://evil.example/pay" );
        targeted.push_back( intruder );
        targeted.push_back( items.empty() ? intruder : items[ 0 ] );     // and a repeat
        items = targeted;
    }
};

/*-------------------------------------------------------------------------*/

void
TestSelection( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: News is shown inside its window of time, from the start inclusive to the end exclusive" )
        try
        {
            CContentPack pack;
            pack.SetSequence( 1 );
            pack.SetCreatedUtc( T0 );
            pack.AddNewsItem( MakeNews( "window", 1, T0 + 1000, T0 + 2000, "Window" ) );
            pack.AddNewsItem( MakeNews( "open", 1, T0 + 1000, 0, "Open ended" ) );
            pack.AddNewsItem( MakeNews( "always", 1, 0, 0, "Always" ) );
            CORE::CString reason;
            ASSERT_TRUE( pack.IsValid( reason ) );

            CResolvedNewsItem::TVector items;
            CContentSelector::SelectNews( pack, Request( T0 + 999 ), items );
            ASSERT_TRUE( "always" == IdsOf( items ) );
            CContentSelector::SelectNews( pack, Request( T0 + 1000 ), items );
            ASSERT_TRUE( 3 == items.size() );
            CContentSelector::SelectNews( pack, Request( T0 + 1999 ), items );
            ASSERT_TRUE( 3 == items.size() );
            CContentSelector::SelectNews( pack, Request( T0 + 2000 ), items );
            ASSERT_TRUE( 2 == items.size() && IdsOf( items ).HasSubstr( "window", true ) < 0 );
            CContentSelector::SelectNews( pack, Request( T0 + 99 * Hour ), items );
            ASSERT_TRUE( 2 == items.size() );

            // a window that ends before it starts is no valid pack
            CNewsItem backwards = MakeNews( "backwards", 1, T0 + 5000, T0 + 4000, "Backwards" );
            CContentPack broken;
            broken.SetSequence( 1 );
            broken.SetCreatedUtc( T0 );
            broken.AddNewsItem( backwards );
            ASSERT_FALSE( broken.IsValid( reason ) );
            ASSERT_TRUE( reason.HasSubstr( "ends before it starts", true ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: News is ordered by priority, then the newer window start, then the id, and a request can cap the number of items" )
        try
        {
            CContentPack pack;
            pack.SetSequence( 1 );
            pack.SetCreatedUtc( T0 );
            pack.AddNewsItem( MakeNews( "c-low", 1, T0, 0, "Low" ) );
            pack.AddNewsItem( MakeNews( "b-mid-old", 5, T0, 0, "Mid old" ) );
            pack.AddNewsItem( MakeNews( "a-mid-new", 5, T0 + 100, 0, "Mid new" ) );
            pack.AddNewsItem( MakeNews( "z-high", 9, T0, 0, "High" ) );
            pack.AddNewsItem( MakeNews( "y-high", 9, T0, 0, "High again" ) );
            CResolvedNewsItem::TVector items;
            CContentSelector::SelectNews( pack, Request( T0 + 1000 ), items );
            ASSERT_TRUE( "y-high,z-high,a-mid-new,b-mid-old,c-low" == IdsOf( items ) );

            CContentSelectionRequest capped = Request( T0 + 1000 );
            capped.SetMaxItems( 2 );
            CContentSelector::SelectNews( pack, capped, items );
            ASSERT_TRUE( "y-high,z-high" == IdsOf( items ) );
            ASSERT_TRUE( "High again" == items[ 0 ].GetTitle() );
            ASSERT_TRUE( 9 == items[ 0 ].GetPriority() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Texts come in the wanted language, then its main language, the fallback language, the default text and any text there is" )
        try
        {
            CLocalizedText text;
            text.SetDefaultText( "Default" );
            ASSERT_TRUE( text.SetText( "en", "English" ) && text.SetText( "de", "Deutsch" ) && text.SetText( "pt-BR", "Brasileiro" ) );
            ASSERT_FALSE( text.SetText( "default", "x" ) || text.SetText( "not a tag", "x" ) || text.SetText( "", "x" ) );
            CORE::CString resolved;
            ASSERT_TRUE( text.Resolve( "de", "en", resolved ) && "Deutsch" == resolved );
            ASSERT_TRUE( text.Resolve( "pt-BR", "en", resolved ) && "Brasileiro" == resolved );
            ASSERT_TRUE( text.Resolve( "en-GB", "de", resolved ) && "English" == resolved );          // the main language of the wanted one
            ASSERT_TRUE( text.Resolve( "pt-PT", "de", resolved ) && "Deutsch" == resolved );          // no pt, the fallback
            ASSERT_TRUE( text.Resolve( "fr", "de-AT", resolved ) && "Deutsch" == resolved );          // the main language of the fallback
            ASSERT_TRUE( text.Resolve( "fr", "xx", resolved ) && "Default" == resolved );
            ASSERT_TRUE( text.Resolve( "", "", resolved ) && "Default" == resolved );
            CLocalizedText onlyJapanese;
            onlyJapanese.SetText( "ja", "Nihongo" );
            ASSERT_TRUE( onlyJapanese.Resolve( "en", "en", resolved ) && "Nihongo" == resolved );     // never lost
            CLocalizedText empty;
            ASSERT_FALSE( empty.Resolve( "en", "en", resolved ) );
            ASSERT_TRUE( resolved.IsNULLOrEmpty() && empty.IsEmpty() && !text.IsEmpty() );
            CORE::CString::StringVector languages;
            text.GetLanguages( languages );
            ASSERT_TRUE( 3 == languages.size() && "de" == languages[ 0 ] );

            // in a pack
            CContentPack pack;
            pack.SetSequence( 1 );
            pack.SetCreatedUtc( T0 );
            CNewsItem item = MakeNews( "multi", 1, T0, 0, "x" );
            item.SetTitle( text );
            CLocalizedText body;
            body.SetText( "en", "English body" );
            item.SetBody( body );
            pack.AddNewsItem( item );
            CNewsItem untitled = MakeNews( "untitled", 1, T0, 0, "x" );
            untitled.SetTitle( CLocalizedText() );
            pack.AddNewsItem( untitled );
            CResolvedNewsItem::TVector items;
            CContentSelectionRequest request = Request( T0 + 1, "direct", "de" );
            CContentSelector::SelectNews( pack, request, items );
            ASSERT_TRUE( 1 == items.size() && "Deutsch" == items[ 0 ].GetTitle() && "English body" == items[ 0 ].GetBody() );    // an item without a title is not shown
            request.SetLanguage( "fr" );
            request.SetFallbackLanguage( "xx" );
            CContentSelector::SelectNews( pack, request, items );
            ASSERT_TRUE( 1 == items.size() && "Default" == items[ 0 ].GetTitle() );

            // both forms of a text read back: an object and a plain string
            CORE::CDataNode node;
            CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( text.Serialize( node, settings ) );
            CLocalizedText back;
            ASSERT_TRUE( back.Deserialize( node, settings ) && back == text );
            CORE::CDataNode plain;
            plain.SetValue( "Just text" );
            CLocalizedText fromPlain;
            ASSERT_TRUE( fromPlain.Deserialize( plain, settings ) && "Just text" == fromPlain.GetDefaultText() );
            CORE::CDataNode badTag;
            badTag.SetAttribute( "not a tag", "x" );
            ASSERT_FALSE( fromPlain.Deserialize( badTag, settings ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The data saving mode leaves out the images and uses the thumbnail of an item that has one" )
        try
        {
            CContentPack pack;
            pack.SetSequence( 1 );
            pack.SetCreatedUtc( T0 );
            pack.AddNewsItem( MakeNews( "with-thumb", 2, T0, 0, "With thumbnail" ) );
            CNewsItem plain = MakeNews( "no-thumb", 1, T0, 0, "No thumbnail" );
            plain.SetThumbnailPath( "" );
            pack.AddNewsItem( plain );
            CResolvedNewsItem::TVector items;
            CContentSelectionRequest request = Request( T0 + 1 );
            CContentSelector::SelectNews( pack, request, items );
            ASSERT_TRUE( "news/with-thumb.png" == items[ 0 ].GetImagePath() && "news/no-thumb.png" == items[ 1 ].GetImagePath() );
            request.SetReducedData( true );
            CContentSelector::SelectNews( pack, request, items );
            ASSERT_TRUE( 2 == items.size() );
            ASSERT_TRUE( "news/with-thumb-small.png" == items[ 0 ].GetImagePath() );
            ASSERT_TRUE( items[ 1 ].GetImagePath().IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The store filter of the pack decides what a build under a store shows: its own links, never those of another store" )
        try
        {
            CContentPack pack;
            pack.SetSequence( 1 );
            pack.SetCreatedUtc( T0 );
            CNewsItem everywhere = MakeNews( "everywhere", 1, T0, 0, "Everywhere" );
            pack.AddNewsItem( everywhere );
            CNewsItem onlyDirect = MakeNews( "only-direct", 2, T0, 0, "Direct only" );
            onlyDirect.SetStoreFilter( List( "direct" ) );
            pack.AddNewsItem( onlyDirect );
            CNewsItem onlyA = MakeNews( "only-a", 3, T0, 0, "Store A only" );
            onlyA.SetStoreFilter( List( "storea" ) );
            pack.AddNewsItem( onlyA );
            CNewsItem buyA = MakeNews( "buy-a", 4, T0, 0, "Buy at A" );
            buyA.SetAction( Action( CNewsAction::ACTION_OPEN_STORE_PAGE, "https://a.example/app/1", "storea" ) );
            pack.AddNewsItem( buyA );
            CNewsItem buyB = MakeNews( "buy-b", 5, T0, 0, "Buy at B" );
            buyB.SetAction( Action( CNewsAction::ACTION_OPEN_STORE_PAGE, "https://b.example/app/2", "storeb" ) );
            pack.AddNewsItem( buyB );
            CNewsItem link = MakeNews( "link", 6, T0, 0, "A link" );
            link.SetAction( Action( CNewsAction::ACTION_OPEN_URL, "https://example.org/shop" ) );
            pack.AddNewsItem( link );
            CNewsItem linkForA = MakeNews( "link-a", 7, T0, 0, "A link for A" );
            linkForA.SetAction( Action( CNewsAction::ACTION_OPEN_URL, "https://example.org/a" ) );
            linkForA.SetStoreFilter( List( "storea", "direct" ) );
            pack.AddNewsItem( linkForA );
            CNewsItem select = MakeNews( "select", 8, T0, 0, "Select" );
            select.SetAction( Action( CNewsAction::ACTION_SELECT_PRODUCT, "mygame" ) );
            pack.AddNewsItem( select );
            CORE::CString reason;
            ASSERT_TRUE( pack.IsValid( reason ) );

            CResolvedNewsItem::TVector items;
            CContentSelector::SelectNews( pack, Request( T0 + 1, "direct" ), items );
            ASSERT_TRUE( "select,link-a,link,buy-b,buy-a,only-direct,everywhere" == IdsOf( items ) );     // everything but what is for another store only

            CContentSelector::SelectNews( pack, Request( T0 + 1, "storea" ), items );
            ASSERT_TRUE( "select,link-a,buy-a,only-a,everywhere" == IdsOf( items ) );
            ASSERT_TRUE( IdsOf( items ).HasSubstr( "buy-b", true ) < 0 );       // no other store's page
            ASSERT_TRUE( IdsOf( items ).HasSubstr( "link,", true ) < 0 );       // no link nobody judged fit for the store

            CContentSelector::SelectNews( pack, Request( T0 + 1, "storeb" ), items );
            ASSERT_TRUE( "select,buy-b,everywhere" == IdsOf( items ) );

            ASSERT_TRUE( CContentSelector::IsItemAllowedForStore( everywhere, "anything" ) );
            ASSERT_FALSE( CContentSelector::IsItemAllowedForStore( buyB, "storea" ) );
            ASSERT_TRUE( CContentSelector::IsItemAllowedForStore( buyB, "direct" ) );
            ASSERT_TRUE( CContentSelector::IsItemAllowedForStore( linkForA, "storea" ) );
            ASSERT_FALSE( CContentSelector::IsItemAllowedForStore( linkForA, "storeb" ) );

            // the product filter
            CNewsItem forOther = MakeNews( "for-other", 1, T0, 0, "Other" );
            forOther.SetProductFilter( List( "other" ) );
            pack.AddNewsItem( forOther );
            CContentSelectionRequest request = Request( T0 + 1, "storeb" );
            request.SetProductId( "mygame" );
            CContentSelector::SelectNews( pack, request, items );
            ASSERT_TRUE( IdsOf( items ).HasSubstr( "for-other", true ) < 0 );
            request.SetProductId( "other" );
            CContentSelector::SelectNews( pack, request, items );
            ASSERT_TRUE( IdsOf( items ).HasSubstr( "for-other", true ) >= 0 );
            request.SetProductId( "" );
            CContentSelector::SelectNews( pack, request, items );
            ASSERT_TRUE( IdsOf( items ).HasSubstr( "for-other", true ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The hero image is the one whose aspect ratio is nearest to the panel" )
        try
        {
            const CContentPack pack = MakeSamplePack();
            CContentHeroImage hero;
            ASSERT_TRUE( CContentSelector::SelectHero( pack, "mygame", 1920, 1080, hero ) && 16 == hero.GetAspectWidth() );
            ASSERT_TRUE( CContentSelector::SelectHero( pack, "mygame", 3440, 1440, hero ) && 21 == hero.GetAspectWidth() );      // 21:9 ultrawide
            ASSERT_TRUE( CContentSelector::SelectHero( pack, "mygame", 5120, 1440, hero ) && 32 == hero.GetAspectWidth() );      // 32:9
            ASSERT_TRUE( CContentSelector::SelectHero( pack, "mygame", 800, 1000, hero ) && 16 == hero.GetAspectWidth() );       // a portrait window takes the narrowest
            ASSERT_TRUE( hero.HasSafeArea() && 400 == hero.GetSafeWidth() );
            ASSERT_FALSE( CContentSelector::SelectHero( pack, "nothing", 1920, 1080, hero ) );
            ASSERT_TRUE( hero.GetAspectDistance( 16, 9 ) < 0.0001 && hero.GetAspectDistance( 0, 0 ) > 1000.0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestPackRules( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: The actions of a news item are a fixed set and an action that is none of them makes the pack invalid" )
        try
        {
            CNewsAction::TActionKind kind = CNewsAction::ACTION_NONE;
            ASSERT_TRUE( CNewsAction::TryParseActionKind( "open-store-page", kind ) && CNewsAction::ACTION_OPEN_STORE_PAGE == kind );
            ASSERT_TRUE( CNewsAction::TryParseActionKind( "", kind ) && CNewsAction::ACTION_NONE == kind );
            ASSERT_FALSE( CNewsAction::TryParseActionKind( "run", kind ) || CNewsAction::TryParseActionKind( "exec", kind ) || CNewsAction::TryParseActionKind( "open-file", kind ) );

            CORE::CString::StringVector problems;
            Action( CNewsAction::ACTION_SELECT_PRODUCT, "mygame" ).Validate( "a", problems );
            Action( CNewsAction::ACTION_INSTALL_PRODUCT, "mygame" ).Validate( "a", problems );
            Action( CNewsAction::ACTION_OPEN_URL, "https://example.org" ).Validate( "a", problems );
            Action( CNewsAction::ACTION_OPEN_STORE_PAGE, "https://example.org/x", "somestore" ).Validate( "a", problems );
            Action( CNewsAction::ACTION_OPEN_RELEASE_NOTES, "https://example.org/notes" ).Validate( "a", problems );
            Action( CNewsAction::ACTION_OPEN_RELEASE_NOTES, "mygame" ).Validate( "a", problems );
            CNewsAction().Validate( "a", problems );
            ASSERT_TRUE( problems.empty() );

            Action( CNewsAction::ACTION_SELECT_PRODUCT, "not a product" ).Validate( "a", problems );
            Action( CNewsAction::ACTION_OPEN_URL, "javascript:alert(1)" ).Validate( "a", problems );
            Action( CNewsAction::ACTION_OPEN_URL, "file:///etc/passwd" ).Validate( "a", problems );
            Action( CNewsAction::ACTION_OPEN_STORE_PAGE, "https://example.org/x", "" ).Validate( "a", problems );
            Action( CNewsAction::ACTION_OPEN_RELEASE_NOTES, "not a link or id" ).Validate( "a", problems );
            ASSERT_TRUE( 5 == problems.size() );

            CNewsAction runs;
            runs.SetKind( "run" );
            runs.SetTarget( "/bin/sh" );
            problems.clear();
            runs.Validate( "a", problems );
            ASSERT_TRUE( 1 == problems.size() && problems[ 0 ].HasSubstr( "not one of the actions", true ) >= 0 );
            CNewsAction nothingWithTarget;
            nothingWithTarget.SetTarget( "https://example.org" );
            problems.clear();
            nothingWithTarget.Validate( "a", problems );
            ASSERT_TRUE( 1 == problems.size() );

            CContentPack pack = MakeSamplePack();
            CNewsItem bad = MakeNews( "bad", 1, T0, 0, "Bad" );
            bad.SetAction( runs );
            pack.AddNewsItem( bad );
            CORE::CString reason;
            ASSERT_FALSE( pack.IsValid( reason ) );

            // through the document: the reader takes the kind as text, the validation refuses it
            CORE::CDataNode node;
            CORE::CDataNodeSerializableSettings settings;
            ASSERT_TRUE( pack.Serialize( node, settings ) );
            CContentPack read;
            ASSERT_TRUE( read.Deserialize( node, settings ) );
            ASSERT_FALSE( read.IsValid( reason ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A pack is valid or refused by its rules and survives the JSON form" )
        try
        {
            CContentPack pack = MakeSamplePack( 7 );
            CORE::CString reason;
            ASSERT_TRUE( pack.IsValid( reason ) );
            CORE::CDynamicBuffer bytes;
            ASSERT_TRUE( PATCHER::CVfsDocumentFile::ToBytes( pack, "json", bytes ) );
            CContentPack back;
            ASSERT_TRUE( PATCHER::CVfsDocumentFile::FromBytes( bytes, "json", back ) && back == pack );
            ASSERT_TRUE( 7 == back.GetSequence() && 2 == back.GetNews().size() && 1 == back.GetProducts().size() );
            ASSERT_TRUE( !back.IsEmpty() && CContentPack().IsEmpty() );

            ASSERT_FALSE( pack.AddNewsItem( MakeNews( "launch", 1, T0, 0, "Again" ) ) );      // an id twice
            ASSERT_FALSE( pack.AddProductArt( *pack.FindProductArt( "mygame" ) ) );

            CContentPack colour = MakeSamplePack();
            CContentProductArt art = *colour.FindProductArt( "mygame" );
            art.SetProductId( "second" );
            art.SetAccentColour( "blue" );
            colour.AddProductArt( art );
            ASSERT_FALSE( colour.IsValid( reason ) );
            ASSERT_TRUE( reason.HasSubstr( "accent colour", true ) >= 0 );

            CContentPack hero = MakeSamplePack();
            art = *hero.FindProductArt( "mygame" );
            art.SetProductId( "second" );
            CContentHeroImage bad;
            bad.SetPath( "../escape.png" );
            bad.SetFocalX( 1500 );
            bad.SetAspectWidth( 0 );
            bad.SetSafeX( 900 );
            bad.SetSafeWidth( 400 );
            art.AddHero( bad );
            hero.AddProductArt( art );
            ASSERT_FALSE( hero.IsValid( reason ) );
            CORE::CString::StringVector problems;
            hero.Validate( problems );
            ASSERT_TRUE( problems.size() >= 4 );

            CContentPack numbers = MakeSamplePack();
            numbers.SetSequence( 0 );
            ASSERT_FALSE( numbers.IsValid( reason ) );
            numbers.SetSequence( 1 );
            numbers.SetSchemaVersion( 0 );
            ASSERT_FALSE( numbers.IsValid( reason ) );
            numbers.SetSchemaVersion( 1 );
            numbers.SetExpiresUtc( T0 );
            ASSERT_FALSE( numbers.IsValid( reason ) );
            numbers.SetExpiresUtc( T0 + 10 );
            ASSERT_TRUE( numbers.IsValid( reason ) && numbers.IsExpiredAt( T0 + 10 ) && !numbers.IsExpiredAt( T0 + 9 ) );

            CNewsItem filters = MakeNews( "filters", 1, T0, 0, "Filters" );
            filters.SetStoreFilter( List( "a b" ) );
            CContentPack badFilter;
            badFilter.SetSequence( 1 );
            badFilter.SetCreatedUtc( T0 );
            badFilter.AddNewsItem( filters );
            ASSERT_FALSE( badFilter.IsValid( reason ) );
            filters.SetStoreFilter( List( "a", "a" ) );
            CContentPack repeated;
            repeated.SetSequence( 1 );
            repeated.SetCreatedUtc( T0 );
            repeated.AddNewsItem( filters );
            ASSERT_FALSE( repeated.IsValid( reason ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestFeed( void )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const UInt64 now = UpdateTest::NowUtcMs();

    GUCEF_TESTFW_TESTCASE( "Test: A feed with nothing configured is plain: no art, no news, and it says so" )
        try
        {
            CORE::PulseGeneratorPtr pulse = CORE::CPulseGenerator::CreateSharedObj();
            CPackContentFeed feed( vfs, pulse );
            ASSERT_TRUE( CIContentFeed::CONTENTSOURCE_PLAIN == feed.GetContentSource() && 0 == feed.GetPackSequence() );
            ASSERT_TRUE( CORE::CString( "pack" ) == feed.GetFeedId() );
            CResolvedNewsItem::TVector items;
            feed.GetNews( Request( now ), items );
            ASSERT_TRUE( items.empty() );
            CContentProductArt art;
            CContentHeroImage hero;
            CContentProductArt::TVector products;
            ASSERT_FALSE( feed.GetProductArt( "mygame", art ) || feed.GetHeroImage( "mygame", 1920, 1080, hero ) );
            feed.GetProducts( products );
            ASSERT_TRUE( products.empty() );
            ASSERT_FALSE( feed.IsRefreshDue( 1000 ) );          // nothing to refresh from
            ASSERT_TRUE( feed.Refresh( now ) == false );
            ASSERT_TRUE( CIContentFeed::CONTENTSOURCE_PLAIN == feed.GetContentSource() );
            ASSERT_TRUE( 1 == feed.GetConsecutiveFailures() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The feed serves the verified pack, keeps it while the source is bad, and falls back to the bundled pack and then to plain" )
        try
        {
            CScratchDir art( "FeedArt" );
            CScratchDir bundle( "FeedBundle" );
            ASSERT_TRUE( art.IsMounted() && bundle.IsMounted() );
            CTestKey key( 81 );
            CORE::PulseGeneratorPtr pulse = CORE::CPulseGenerator::CreateSharedObj();
            CPackContentFeed feed( vfs, pulse );
            CFeedChanges changes( feed );
            feed.SetPackPath( art.GetRoot() + "/launcher-content.json" );
            feed.SetBundledPackPath( bundle.GetRoot() + "/launcher-content.json" );
            feed.SetTrustedKeys( key.MakeKeySet() );

            // nothing there: plain
            ASSERT_FALSE( feed.Refresh( now ) );
            ASSERT_TRUE( CIContentFeed::CONTENTSOURCE_PLAIN == feed.GetContentSource() );
            ASSERT_TRUE( CProductDocumentLoader::LOAD_NOT_FOUND == feed.GetLastRefreshStatus() );
            const UInt64 plainRevision = feed.GetRevision();

            // the bundled pack is there
            CContentPack bundled = MakeSamplePack( 3 );
            ASSERT_TRUE( WriteSignedDocument( bundle.GetRoot() + "/launcher-content.json", bundled, PATCHER::CSignedDocument::DOCUMENTKIND_CONTENT, &key ) );
            ASSERT_FALSE( feed.Refresh( now ) );
            ASSERT_TRUE( CIContentFeed::CONTENTSOURCE_BUNDLED == feed.GetContentSource() && 3 == feed.GetPackSequence() );
            ASSERT_TRUE( feed.GetRevision() > plainRevision );
            CContentProductArt artOfGame;
            ASSERT_TRUE( feed.GetProductArt( "mygame", artOfGame ) && "#3366CC" == artOfGame.GetAccentColour() );
            CContentHeroImage hero;
            ASSERT_TRUE( feed.GetHeroImage( "mygame", 3440, 1440, hero ) && 21 == hero.GetAspectWidth() );

            // the verified pack replaces it
            ASSERT_TRUE( WriteSignedDocument( art.GetRoot() + "/launcher-content.json", MakeSamplePack( 5 ), PATCHER::CSignedDocument::DOCUMENTKIND_CONTENT, &key ) );
            ASSERT_TRUE( feed.Refresh( now ) );
            ASSERT_TRUE( CIContentFeed::CONTENTSOURCE_VERIFIED == feed.GetContentSource() && 5 == feed.GetPackSequence() && 0 == feed.GetConsecutiveFailures() );

            // a source that is broken afterwards does not take the pack away
            ASSERT_TRUE( art.WriteFile( "launcher-content.json", "damaged" ) );
            ASSERT_FALSE( feed.Refresh( now ) );
            ASSERT_TRUE( CIContentFeed::CONTENTSOURCE_VERIFIED == feed.GetContentSource() && 5 == feed.GetPackSequence() && 1 == feed.GetConsecutiveFailures() );
            ASSERT_TRUE( feed.GetLastRefreshStatus() != CProductDocumentLoader::LOAD_OK && !feed.GetLastRefreshDetail().IsNULLOrEmpty() );
            // an unsigned pack, a pack of another key and a pack of a lower sequence do not either
            CTestKey stranger( 82 );
            ASSERT_TRUE( WriteSignedDocument( art.GetRoot() + "/launcher-content.json", MakeSamplePack( 9 ), PATCHER::CSignedDocument::DOCUMENTKIND_CONTENT, &stranger ) );
            ASSERT_FALSE( feed.Refresh( now ) );
            ASSERT_TRUE( 5 == feed.GetPackSequence() && CProductDocumentLoader::LOAD_NOT_VERIFIED == feed.GetLastRefreshStatus() );
            ASSERT_TRUE( WriteSignedDocument( art.GetRoot() + "/launcher-content.json", MakeSamplePack( 9 ), PATCHER::CSignedDocument::DOCUMENTKIND_CONTENT, GUCEF_NULL ) );
            vfs.DeleteFile( art.GetRoot() + "/launcher-content.json.sig", true );
            ASSERT_FALSE( feed.Refresh( now ) );
            ASSERT_TRUE( 5 == feed.GetPackSequence() && CProductDocumentLoader::LOAD_NOT_SIGNED == feed.GetLastRefreshStatus() );
            ASSERT_TRUE( WriteSignedDocument( art.GetRoot() + "/launcher-content.json", MakeSamplePack( 2 ), PATCHER::CSignedDocument::DOCUMENTKIND_CONTENT, &key ) );
            ASSERT_FALSE( feed.Refresh( now ) );
            ASSERT_TRUE( 5 == feed.GetPackSequence() && CIContentFeed::CONTENTSOURCE_VERIFIED == feed.GetContentSource() );
            ASSERT_TRUE( feed.GetLastRefreshDetail().HasSubstr( "lower sequence", true ) >= 0 );

            // a newer pack goes in
            ASSERT_TRUE( WriteSignedDocument( art.GetRoot() + "/launcher-content.json", MakeSamplePack( 6 ), PATCHER::CSignedDocument::DOCUMENTKIND_CONTENT, &key ) );
            ASSERT_TRUE( feed.Refresh( now ) && 6 == feed.GetPackSequence() );

            // the pack in use expires: the bundled pack takes over
            CContentPack expiring = MakeSamplePack( 7 );
            expiring.SetExpiresUtc( now + 1000 );
            ASSERT_TRUE( WriteSignedDocument( art.GetRoot() + "/launcher-content.json", expiring, PATCHER::CSignedDocument::DOCUMENTKIND_CONTENT, &key ) );
            ASSERT_TRUE( feed.Refresh( now ) && 7 == feed.GetPackSequence() );
            ASSERT_FALSE( feed.Refresh( now + 2000 ) );
            ASSERT_TRUE( CIContentFeed::CONTENTSOURCE_BUNDLED == feed.GetContentSource() && 3 == feed.GetPackSequence() );

            // with no bundled pack that works either: plain
            ASSERT_TRUE( bundle.WriteFile( "launcher-content.json", "damaged" ) );
            ASSERT_FALSE( feed.Refresh( now + 2000 ) );
            ASSERT_TRUE( CIContentFeed::CONTENTSOURCE_BUNDLED == feed.GetContentSource() );      // the bundled pack in use stays: it is not what failed
            feed.SetBundledPackPath( "" );
            ASSERT_TRUE( WriteSignedDocument( art.GetRoot() + "/launcher-content.json", expiring, PATCHER::CSignedDocument::DOCUMENTKIND_CONTENT, &key ) );
            ASSERT_TRUE( feed.Refresh( now ) && CIContentFeed::CONTENTSOURCE_VERIFIED == feed.GetContentSource() );
            ASSERT_FALSE( feed.Refresh( now + 2000 ) );
            ASSERT_TRUE( CIContentFeed::CONTENTSOURCE_PLAIN == feed.GetContentSource() && 0 == feed.GetPackSequence() );
            CResolvedNewsItem::TVector items;
            feed.GetNews( Request( now ), items );
            ASSERT_TRUE( items.empty() );

            pulse->ForceDirectPulse();
            ASSERT_TRUE( changes.m_count >= 5 );
            ASSERT_TRUE( CORE::CString( "plain" ) == CIContentFeed::ContentSourceToString( CIContentFeed::CONTENTSOURCE_PLAIN ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The refresh is scheduled by the interval, backs off while the source is bad and is started by a request, on a pool" )
        try
        {
            CScratchDir art( "FeedSched" );
            ASSERT_TRUE( art.IsMounted() );
            CTestKey key( 91 );
            CORE::PulseGeneratorPtr pulse = CORE::CPulseGenerator::CreateSharedObj();
            CPackContentFeed feed( vfs, pulse );
            feed.SetPackPath( art.GetRoot() + "/launcher-content.json" );
            feed.SetTrustedKeys( key.MakeKeySet() );
            feed.SetRefreshIntervalMs( 10000 );
            feed.SetRetryBackoff( 100, 400 );

            // the first refresh is due at once, fails (nothing there) and the retry delay doubles up to the maximum
            UInt64 mono = 1000000;
            ASSERT_TRUE( feed.IsRefreshDue( mono ) );
            feed.Update( mono, now );
            ASSERT_TRUE( feed.AwaitRefresh( 10000 ) );
            ASSERT_TRUE( 1 == feed.GetConsecutiveFailures() && mono + 100 == feed.GetNextRefreshMs() );
            ASSERT_FALSE( feed.IsRefreshDue( mono + 99 ) );
            ASSERT_TRUE( feed.IsRefreshDue( mono + 100 ) );
            mono += 100;
            feed.Update( mono, now );
            ASSERT_TRUE( feed.AwaitRefresh( 10000 ) );
            ASSERT_TRUE( 2 == feed.GetConsecutiveFailures() && mono + 200 == feed.GetNextRefreshMs() );
            mono += 200;
            feed.Update( mono, now );
            ASSERT_TRUE( feed.AwaitRefresh( 10000 ) );
            ASSERT_TRUE( 3 == feed.GetConsecutiveFailures() && mono + 400 == feed.GetNextRefreshMs() );
            mono += 400;
            feed.Update( mono, now );
            ASSERT_TRUE( feed.AwaitRefresh( 10000 ) );
            ASSERT_TRUE( 4 == feed.GetConsecutiveFailures() && mono + 400 == feed.GetNextRefreshMs() );      // capped

            // the source comes back: the next try works and the interval takes over
            ASSERT_TRUE( WriteSignedDocument( art.GetRoot() + "/launcher-content.json", MakeSamplePack( 4 ), PATCHER::CSignedDocument::DOCUMENTKIND_CONTENT, &key ) );
            mono += 400;
            feed.Update( mono, now );
            ASSERT_TRUE( feed.AwaitRefresh( 10000 ) );
            ASSERT_TRUE( 0 == feed.GetConsecutiveFailures() && CIContentFeed::CONTENTSOURCE_VERIFIED == feed.GetContentSource() && 4 == feed.GetPackSequence() );
            ASSERT_TRUE( mono + 10000 == feed.GetNextRefreshMs() );
            ASSERT_FALSE( feed.IsRefreshDue( mono + 9999 ) );

            // not before the interval, unless asked
            feed.Update( mono + 5000, now );
            ASSERT_FALSE( feed.IsRefreshRunning() );
            feed.RequestRefresh();
            ASSERT_TRUE( feed.IsRefreshDue( mono + 5000 ) );
            ASSERT_TRUE( WriteSignedDocument( art.GetRoot() + "/launcher-content.json", MakeSamplePack( 8 ), PATCHER::CSignedDocument::DOCUMENTKIND_CONTENT, &key ) );
            feed.Update( mono + 5000, now );
            ASSERT_TRUE( feed.AwaitRefresh( 10000 ) );
            ASSERT_TRUE( 8 == feed.GetPackSequence() );
            ASSERT_FALSE( feed.IsRefreshDue( mono + 5001 ) );

            // an expired pack in use is replaced at the next Update() without waiting for the interval
            CContentPack expiring = MakeSamplePack( 9 );
            expiring.SetExpiresUtc( now + 500 );
            ASSERT_TRUE( WriteSignedDocument( art.GetRoot() + "/launcher-content.json", expiring, PATCHER::CSignedDocument::DOCUMENTKIND_CONTENT, &key ) );
            ASSERT_TRUE( feed.Refresh( now ) && 9 == feed.GetPackSequence() );
            feed.Update( mono + 5002, now + 600 );
            ASSERT_TRUE( feed.AwaitRefresh( 10000 ) );
            ASSERT_TRUE( CIContentFeed::CONTENTSOURCE_PLAIN == feed.GetContentSource() );

            // a refresh on the pool ends and leaves the feed idle
            CORE::CFutureResult first = feed.RefreshAsync( now );
            CORE::CFutureResult second = feed.RefreshAsync( now );
            ASSERT_TRUE( first.HasAFuture() );
            ASSERT_TRUE( feed.AwaitRefresh( 10000 ) );
            ASSERT_FALSE( feed.IsRefreshRunning() );
            (void) second;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: News targeting can drop and order what was selected but never add or repeat an item" )
        try
        {
            CScratchDir art( "FeedTarget" );
            ASSERT_TRUE( art.IsMounted() );
            CTestKey key( 101 );
            CORE::PulseGeneratorPtr pulse = CORE::CPulseGenerator::CreateSharedObj();
            CPackContentFeed feed( vfs, pulse );
            CNewsTargetingProviderRegistry registry( "null" );
            registry.RegisterProvider( "null", CNewsTargetingProviderPtr( new CNullNewsTargetingProvider() ) );
            CCheatingTargeting* cheat = new CCheatingTargeting();
            cheat->m_dropId = "patch";
            registry.RegisterProvider( "cheating", CNewsTargetingProviderPtr( cheat ) );
            feed.SetNewsTargeting( &registry );
            feed.SetPackPath( art.GetRoot() + "/launcher-content.json" );
            feed.SetTrustedKeys( key.MakeKeySet() );
            CContentPack pack = MakeSamplePack();
            pack.AddNewsItem( MakeNews( "third", 1, T0, 0, "Third" ) );
            ASSERT_TRUE( WriteSignedDocument( art.GetRoot() + "/launcher-content.json", pack, PATCHER::CSignedDocument::DOCUMENTKIND_CONTENT, &key ) );
            ASSERT_TRUE( feed.Refresh( now ) );

            CResolvedNewsItem::TVector items;
            feed.GetNews( Request( T0 + 10 ), items );
            ASSERT_TRUE( "launch,patch,third" == IdsOf( items ) );            // the null targeting changes nothing
            ASSERT_TRUE( registry.SetActiveProvider( "cheating" ) );
            feed.GetNews( Request( T0 + 10 ), items );
            ASSERT_TRUE( "third,launch" == IdsOf( items ) );                  // reversed, one dropped, nothing added, nothing twice
            ASSERT_TRUE( !items.empty() && items[ 0 ].GetTitle() == "Third" );
            ASSERT_TRUE( registry.UnregisterProvider( "cheating" ) );
            feed.GetNews( Request( T0 + 10 ), items );
            ASSERT_TRUE( "launch,patch,third" == IdsOf( items ) );            // the provider is gone: back to the null one
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformContentFeedTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Content Feed TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "ContentFeed" );

    if ( !PrepareProductCodecs() )
        return;
    TestSelection();
    TestPackRules();
    TestFeed();
}

/*-------------------------------------------------------------------------*/
