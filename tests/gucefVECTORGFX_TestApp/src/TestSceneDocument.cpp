/*
 *  gucefVECTORGFX_TestApp: Tests of the document of a scene: operations, history and storage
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestBoardModel.h"

#include "TestPixelHelpers.h"

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "TestSceneDocument.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::VECTORGFX;

namespace {

CSceneElement
MakeShape( CSceneDocument& document, Float64 x, Float64 y, UInt64 parentId = 0 )
{
    CSceneElement element( document.MakeElementId(), CBoardElementType::ShapeRectangle );
    if ( 0 != parentId )
        element.SetProperty( CSceneProperties::Parent, CSceneValue::FromText( CSceneId::ToText( parentId ) ) );
    element.SetProperty( CSceneProperties::Order, CSceneValue::FromText( document.MakeOrderAtEnd( parentId ) ) );
    element.SetProperty( CSceneProperties::Position, CSceneValue::FromPair( x, y ) );
    return element;
}

/*-------------------------------------------------------------------------*/

/** One change of a kind that the random number chooses */
CSceneOperation
MakeRandomChange( CSceneDocument& document, TestPixels::CRandom& random )
{
    GUCEF::vector< UInt64 > ids;
    document.GetElementIds( ids );
    const UInt32 kind = random.Next() % 8;
    if ( ids.empty() || kind < 2 )
        return CSceneOperation::MakeCreate( MakeShape( document, random.Next() % 100, random.Next() % 100, ids.empty() || kind < 1 ? 0 : ids[ random.Next() % ids.size() ] ) );
    const UInt64 id = ids[ random.Next() % ids.size() ];
    switch ( kind )
    {
        case 2:  return CSceneOperation::MakeDelete( id );
        case 3:  return CSceneOperation::MakeSet( id, CSceneProperties::Position, CSceneValue::FromPair( random.Next() % 100, random.Next() % 100 ) );
        case 4:  return CSceneOperation::MakeSet( id, CSceneProperties::Text, CSceneValue::FromText( CORE::ToString( random.Next() % 100 ) ) );
        case 5:  return CSceneOperation::MakeSet( id, CSceneProperties::Text, CSceneValue() );
        case 6:
        {
            const UInt64 parent = ids[ random.Next() % ids.size() ];
            return CSceneOperation::MakeSet( id, CSceneProperties::Parent, CSceneValue::FromText( CSceneId::ToText( parent ) ) );
        }
        default:
        {
            CSceneOperation batch = CSceneOperation::MakeBatch( "two" );
            const CSceneElement made = MakeShape( document, 1, 2 );
            batch.GetOperations().push_back( CSceneOperation::MakeCreate( made ) );
            batch.GetOperations().push_back( CSceneOperation::MakeSet( made.GetId(), CSceneProperties::Fill, CSceneValue::FromText( "#123456" ) ) );
            return batch;
        }
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSceneDocumentTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.SceneDocument" );

    GUCEF_TESTFW_TESTCASE( "Scene: every change can be undone and done again" )
    try
    {
        for ( UInt32 seed=1; seed<=20; ++seed )
        {
            TestPixels::CRandom random( seed );
            CSceneDocument document;
            CSceneUndoStack history;
            GUCEF::vector< CSceneDocument* > steps;
            CORE::CString reason;
            steps.push_back( GUCEF_NEW CSceneDocument() );
            for ( UInt32 i=0; i<60; ++i )
            {
                CSceneOperation applied;
                CSceneDocument before;
                before.CopyFrom( document );
                if ( !document.Apply( MakeRandomChange( document, random ), applied, reason ) )
                {
                    // a circle of parents, for example; nothing changed
                    ASSERT_TRUE( before.IsEqual( document ) && !reason.IsNULLOrEmpty() );
                    continue;
                }
                history.Record( applied );
                steps.push_back( GUCEF_NEW CSceneDocument() );
                steps.back()->CopyFrom( document );
            }
            for ( size_t i=steps.size() - 1; i>0; --i )
                ASSERT_TRUE( history.Undo( document ) && steps[ i-1 ]->IsEqual( document ) );
            ASSERT_FALSE( history.CanUndo() );
            for ( size_t i=1; i<steps.size(); ++i )
                ASSERT_TRUE( history.Redo( document ) && steps[ i ]->IsEqual( document ) );
            ASSERT_FALSE( history.CanRedo() );
            for ( size_t i=0; i<steps.size(); ++i )
                GUCEF_DELETE steps[ i ];
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Scene: changes of two authors in any order give one document" )
    try
    {
        for ( UInt32 seed=1; seed<=40; ++seed )
        {
            TestPixels::CRandom random( seed * 7919 );
            CSceneDocument documents[ 2 ];
            documents[ 0 ].SetClientId( 1 );
            documents[ 1 ].SetClientId( 2 );
            CORE::CString reason;
            // a common start
            for ( UInt32 i=0; i<8; ++i )
            {
                CSceneOperation applied;
                CSceneOperation merged;
                ASSERT_TRUE( documents[ 0 ].Apply( CSceneOperation::MakeCreate( MakeShape( documents[ 0 ], i, i ) ), applied, reason ) && documents[ 1 ].ApplyRemote( applied, merged, reason ) );
            }
            ASSERT_TRUE( documents[ 0 ].IsEqual( documents[ 1 ] ) );
            TSceneOperationVector sent[ 2 ];
            for ( UInt32 author=0; author<2; ++author )
            {
                for ( UInt32 i=0; i<25; ++i )
                {
                    CSceneOperation applied;
                    if ( documents[ author ].Apply( MakeRandomChange( documents[ author ], random ), applied, reason ) )
                        sent[ author ].push_back( applied );
                }
            }
            // each gets the changes of the other one mixed up
            for ( UInt32 author=0; author<2; ++author )
            {
                TSceneOperationVector& operations = sent[ 1 - author ];
                TSceneOperationVector shuffled( operations );
                for ( size_t i=shuffled.size(); i>1; --i )
                    std::swap( shuffled[ i-1 ], shuffled[ random.Next() % i ] );
                for ( size_t i=0; i<shuffled.size(); ++i )
                {
                    CSceneOperation merged;
                    ASSERT_TRUE( documents[ author ].ApplyRemote( shuffled[ i ], merged, reason ) );
                }
            }
            ASSERT_TRUE( documents[ 0 ].IsEqual( documents[ 1 ] ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Scene: ids of two authors differ and are 64 bits as text" )
    try
    {
        CSceneDocument a;
        CSceneDocument b;
        a.SetClientId( 1 );
        b.SetClientId( 2 );
        const UInt64 idA = a.MakeElementId();
        const UInt64 idB = b.MakeElementId();
        UInt64 read = 0;
        ASSERT_TRUE( idA != idB && 1 == CSceneId::GetClientId( idA ) && 2 == CSceneId::GetClientId( idB ) );
        ASSERT_TRUE( 16 == CSceneId::ToText( idA ).Length() && CSceneId::FromText( CSceneId::ToText( idA ), read ) && read == idA && !CSceneId::FromText( "12", read ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Scene: order keys always find room between two others" )
    try
    {
        CORE::CString low = CSceneOrderKey::Between( CORE::CString(), CORE::CString() );
        CORE::CString high = CSceneOrderKey::Between( low, CORE::CString() );
        TestPixels::CRandom random( 99 );
        for ( UInt32 i=0; i<500; ++i )
        {
            const CORE::CString middle = CSceneOrderKey::Between( low, high );
            ASSERT_TRUE( CSceneOrderKey::IsValid( middle ) && CSceneOrderKey::Compare( low, 1, middle, 1 ) < 0 && CSceneOrderKey::Compare( middle, 1, high, 1 ) < 0 );
            if ( random.Next() % 2 )
                low = middle;
            else
                high = middle;
        }
        for ( UInt32 i=0; i<200; ++i )
        {
            const CORE::CString before = CSceneOrderKey::Between( CORE::CString(), low );
            ASSERT_TRUE( CSceneOrderKey::Compare( before, 1, low, 1 ) < 0 );
            low = before;
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Scene: nobody can make a circle of parents" )
    try
    {
        CSceneDocument document;
        CORE::CString reason;
        CSceneOperation applied;
        const CSceneElement a = MakeShape( document, 10, 10 );
        ASSERT_TRUE( document.Apply( CSceneOperation::MakeCreate( a ), applied, reason ) );
        const CSceneElement b = MakeShape( document, 5, 5, a.GetId() );
        ASSERT_TRUE( document.Apply( CSceneOperation::MakeCreate( b ), applied, reason ) );
        ASSERT_FALSE( document.Apply( CSceneOperation::MakeSet( a.GetId(), CSceneProperties::Parent, CSceneValue::FromText( CSceneId::ToText( b.GetId() ) ) ), applied, reason ) );
        Float64 x = 0.0;
        Float64 y = 0.0;
        ASSERT_TRUE( document.GetAbsolutePosition( b.GetId(), x, y ) && 15.0 == x && 15.0 == y );
        ASSERT_TRUE( document.Apply( CSceneOperation::MakeDelete( a.GetId() ), applied, reason ) && 0 == document.GetElementCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Scene: the viewport keeps the place under the pointer and uses fixed steps" )
    try
    {
        CSceneViewport viewport;
        viewport.SetViewSize( 800, 600 );
        viewport.SetOrigin( -10.0, 20.0 );
        Float64 beforeX = 0.0;
        Float64 beforeY = 0.0;
        viewport.ToScene( 300.0, 200.0, beforeX, beforeY );
        for ( UInt32 i=0; i<9; ++i )
        {
            viewport.ZoomAround( 300.0, 200.0, i % 3 ? 1 : -2 );
            Float64 x = 0.0;
            Float64 y = 0.0;
            viewport.ToScene( 300.0, 200.0, x, y );
            ASSERT_TRUE( fabs( x - beforeX ) < 1e-9 && fabs( y - beforeY ) < 1e-9 );
            ASSERT_TRUE( viewport.GetZoom() == CSceneViewport::GetZoomStep( CSceneViewport::FindZoomStep( viewport.GetZoom() ) ) );
        }
        viewport.ZoomAround( 0.0, 0.0, 1000 );
        ASSERT_TRUE( viewport.GetZoom() <= CSceneViewport::MaxZoom );
        viewport.Fit( CSceneRect::Make( 100.0, 100.0, 4000.0, 1000.0 ), 24.0 );
        ASSERT_TRUE( viewport.GetVisibleRect().Contains( CSceneRect::Make( 100.0, 100.0, 4000.0, 1000.0 ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Scene: a file keeps elements, zones and members that nobody knows" )
    if ( !LoadJsonCodec() )
        GUCEF_TESTFW_SKIP( "the JSON codec plugin is not available" );
    try
    {
        CTestBoard rig;
        const UInt64 a = rig.Add( "step", 1.5, -2.25, "A \"title\" with \xC3\xA9" );
        rig.AddRow( "check", a, "above", "one" );
        rig.AddRow( "tag", a, "from another version", "two" );
        const UInt64 b = rig.Add( "choice", 1e6 + 1.0 / 3.0, 0 );
        const UInt64 c = rig.Add( "step", 0, 500 );
        rig.Connect( a, b );
        rig.Connect( b, c );
        CSceneElement unknown( rig.document.MakeElementId(), "aTypeThatNobodyHas" );
        CORE::CDataNode data( "data" );
        data.SetAttribute( "number", 5 );
        data.AddChild( "inner" )->SetAttribute( "text", CORE::CString( "x" ) );
        unknown.SetProperty( "something", CSceneValue::FromNode( data ) );
        unknown.SetProperty( "flag", CSceneValue::FromBoolean( true ) );
        unknown.SetProperty( "ratio", CSceneValue::FromNumber( 0.1 ) );
        CORE::CString reason;
        ASSERT_TRUE( rig.board->ApplyFromApplication( CSceneOperation::MakeCreate( unknown ), reason ) );

        CORE::CDataNode node;
        CORE::CString text;
        ASSERT_TRUE( CSceneStorage::ToNode( rig.document, node ) && CSceneStorage::ToJson( node, text ) );
        // members of a newer version at the document and at an element
        CORE::CDataNode* list = node.FindChild( "elements" );
        ASSERT_TRUE( GUCEF_NULL != list );
        node.SetAttribute( "fromTheFuture", CORE::CString( "kept" ) );
        (*list->Begin())->SetAttribute( "alsoNew", CORE::CString( "kept too" ) );
        ASSERT_TRUE( CSceneStorage::ToJson( node, text ) );
        CORE::CDataNode parsed;
        CSceneDocument loaded;
        ASSERT_TRUE( CSceneStorage::FromJson( text, parsed ) && CSceneStorage::FromNode( parsed, loaded, reason ) );
        ASSERT_TRUE( loaded.GetElementCount() == rig.document.GetElementCount() );
        CORE::CDataNode again;
        CORE::CString textAgain;
        ASSERT_TRUE( CSceneStorage::ToNode( loaded, again ) && CSceneStorage::ToJson( again, textAgain ) );
        ASSERT_TRUE( text == textAgain && text.HasSubstr( "fromTheFuture" ) >= 0 && text.HasSubstr( "kept too" ) >= 0 && text.HasSubstr( "from another version" ) >= 0 );
        CSceneDocument third;
        ASSERT_TRUE( CSceneStorage::FromNode( again, third, reason ) && third.IsEqual( loaded ) );
        ASSERT_TRUE( *loaded.FindElement( unknown.GetId() )->FindProperty( "ratio" ) == CSceneValue::FromNumber( 0.1 ) );

        // over the VFS
        const CORE::CString folder = CORE::RelativePath( "$TEMPDIR$" );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.MountArchive( "boardtest", folder, VFS::CVFS::FileSystemArchiveTypeName, "boardtest", true, false, folder ) );
        const CORE::CString path = "boardtest/gucefVECTORGFX_TestApp." + CSceneStorage::FileExtension;
        CSceneDocument fromFile;
        ASSERT_TRUE( CSceneStorage::Save( path, rig.document ) && CSceneStorage::Load( path, fromFile, reason ) && fromFile.IsEqual( rig.document ) );
        ASSERT_TRUE( vfs.DeleteFile( path, true ) );
        vfs.UnmountArchiveByName( "boardtest" );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
