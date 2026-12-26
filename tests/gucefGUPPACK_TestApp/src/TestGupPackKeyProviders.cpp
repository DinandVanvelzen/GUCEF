/*
 *  gucefGUPPACK_TestApp: Tests of the registry of key providers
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

#include <string.h>

#ifndef GUCEF_GUPPACK_IGUPPACKKEYPROVIDER_H
#include "gucefGUPPACK_IGupPackKeyProvider.h"
#define GUCEF_GUPPACK_IGUPPACKKEYPROVIDER_H
#endif /* GUCEF_GUPPACK_IGUPPACKKEYPROVIDER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKKEYPROVIDERREGISTRY_H
#include "gucefGUPPACK_CGupPackKeyProviderRegistry.h"
#define GUCEF_GUPPACK_CGUPPACKKEYPROVIDERREGISTRY_H
#endif /* GUCEF_GUPPACK_CGUPPACKKEYPROVIDERREGISTRY_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#include "gucefGUPPACK_CGupPackGlobal.h"
#define GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#endif /* GUCEF_GUPPACK_CGUPPACKGLOBAL_H ? */

#include "TestGupPackKeyProviders.h"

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

/** Gives a content key of one repeated byte */
class CTestKeyProvider : public GUPPACK::IGupPackKeyProvider
{
    public:

    explicit CTestKeyProvider( UInt8 value ) : m_value( value ) {}

    virtual bool GetContentKey( const UInt8*, const UInt8*, UInt32, UInt8* contentKey32 ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        memset( contentKey32, m_value, 32 );
        return true;
    }

    private:

    UInt8 m_value;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGupPackKeyProviderTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUPPACK.KeyProviders" );

    GUCEF_TESTFW_TESTCASE( "Key providers: found by name, the last registration of a name is used, removing it gives the one before it back" )
    try
    {
        GUPPACK::CGupPackKeyProviderRegistry& registry = GUPPACK::CGupPackKeyProviderRegistry::Instance();
        ASSERT_TRUE( &registry == &GUPPACK::CGupPackGlobal::Instance().GetKeyProviderRegistry() );
        CTestKeyProvider first( 1 );
        CTestKeyProvider second( 2 );
        ASSERT_TRUE( GUCEF_NULL == registry.Find( "release" ) );
        registry.Register( "release", &first );
        ASSERT_TRUE( &first == registry.Find( "release" ) && GUCEF_NULL == registry.Find( "other" ) );
        registry.Register( "release", &second );
        ASSERT_TRUE( &second == registry.Find( "release" ) );
        ASSERT_TRUE( registry.Unregister( "release", &second ) && &first == registry.Find( "release" ) );
        ASSERT_FALSE( registry.Unregister( "release", &second ) || registry.Unregister( "other", &first ) );
        ASSERT_TRUE( registry.Unregister( "release", &first ) && GUCEF_NULL == registry.Find( "release" ) );
        registry.Register( "a", &first );
        registry.Clear();
        ASSERT_TRUE( GUCEF_NULL == registry.Find( "a" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
