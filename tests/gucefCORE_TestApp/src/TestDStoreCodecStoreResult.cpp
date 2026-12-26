/*
 *  gucefCORE_TestApp: GUCEF test application for the CORE module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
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

#include "TestDStoreCodecStoreResult.h"

#ifndef GUCEF_CORE_TESTAPP_TESTWRITELIMITEDACCESS_H
#include "TestWriteLimitedAccess.h"
#define GUCEF_CORE_TESTAPP_TESTWRITELIMITEDACCESS_H
#endif /* GUCEF_CORE_TESTAPP_TESTWRITELIMITEDACCESS_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

using namespace GUCEF;
using namespace CORETEST;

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

static bool
StoreLimited( TConformanceCodecPtr codec, const CORE::CDataNode& tree, UInt32 capacity, bool failsAtClose, bool withWriter )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    CTestWriteLimitedAccess output( buffer, capacity, failsAtClose );
    if ( !withWriter )
        return codec->StoreDataTree( &tree, &output );

    CORE::CDocumentStreamWriterPtr writer = codec->CreateDocumentWriter( output );
    if ( writer.IsNULL() )
        return false;
    const bool isAccepted = writer->WriteNode( tree );
    return writer->Close() && isAccepted;
}

/*-------------------------------------------------------------------------*/

void
PerformDStoreCodecStoreResultTests( TConformanceCodecPtr codec, const CORE::CDataNode& tree )
{GUCEF_TRACE;

    UInt32 fullSize = 0;

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "Store result: " ) + codec->GetTypeName() + ", a document that is written" ).C_String() )
        try
        {
            CORE::CDynamicBuffer buffer;
            CORE::CDynamicBufferAccess output( buffer );
            ASSERT_TRUE( codec->StoreDataTree( &tree, &output ) );
            fullSize = buffer.GetDataSize();
            ASSERT_TRUE( fullSize > 0 );
            ASSERT_TRUE( StoreLimited( codec, tree, fullSize, false, false ) );
            ASSERT_TRUE( StoreLimited( codec, tree, fullSize, true, false ) );
            ASSERT_TRUE( StoreLimited( codec, tree, fullSize, false, true ) );
            ASSERT_TRUE( StoreLimited( codec, tree, fullSize, true, true ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "Store result: " ) + codec->GetTypeName() + ", an output that gets full" ).C_String() )
        try
        {
            for ( UInt32 capacity=0; capacity<fullSize; ++capacity )
            {
                ASSERT_FALSE( StoreLimited( codec, tree, capacity, false, false ) );
                ASSERT_FALSE( StoreLimited( codec, tree, capacity, false, true ) );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "Store result: " ) + codec->GetTypeName() + ", a loss that shows at the close" ).C_String() )
        try
        {
            // every write claims to succeed: only the output itself tells of the loss
            ASSERT_TRUE( fullSize > 0 );
            ASSERT_FALSE( StoreLimited( codec, tree, fullSize-1, true, false ) );
            ASSERT_FALSE( StoreLimited( codec, tree, fullSize-1, true, true ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "Store result: " ) + codec->GetTypeName() + ", a file" ).C_String() )
        try
        {
            const CORE::CString path = CORE::CombinePath( CORE::TempDir(), TESTFW::UniqueTestName( "gucefCORE_TestApp_StoreResult" ) + ".tmp" );
            ASSERT_TRUE( codec->StoreDataTree( &tree, path ) );
            ASSERT_TRUE( CORE::FileSize( path ) == fullSize );
            CORE::DeleteFile( path );

            #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
            // every write to this device fails for want of space, the small document at the latest when the file is closed
            ASSERT_FALSE( codec->StoreDataTree( &tree, CORE::CString( "/dev/full" ) ) );
            #endif
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformDStoreCodecStoreResultTests( TConformanceCodecPtr codec )
{GUCEF_TRACE;

    CORE::CDataNode tree( "document" );
    tree.SetAttribute( "name", CORE::CString( "value" ) );
    CORE::CDataNode* child = tree.AddChild( "part" );
    child->SetAttribute( "first", CORE::CString( "1" ) );
    child->SetAttribute( "second", CORE::CString( "a longer text" ) );
    PerformDStoreCodecStoreResultTests( codec, tree );
}

/*-------------------------------------------------------------------------*/

void
PerformDStoreCodecStoreRefusedTests( TConformanceCodecPtr codec )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( ( CORE::CString( "Store result: " ) + codec->GetTypeName() + ", a codec that cannot write" ).C_String() )
        try
        {
            CORE::CDataNode tree( "document" );
            tree.SetAttribute( "name", CORE::CString( "value" ) );
            CORE::CDynamicBuffer buffer;
            CORE::CDynamicBufferAccess output( buffer );
            ASSERT_FALSE( codec->StoreDataTree( &tree, &output ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

