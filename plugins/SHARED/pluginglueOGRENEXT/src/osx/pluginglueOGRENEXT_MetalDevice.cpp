/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include "pluginglueOGRENEXT_MetalDevice.h"

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )

#include <string.h>
#include <objc/objc.h>
#include <objc/runtime.h>
#include <objc/message.h>

/*
 *  Metal has an Objective-C interface only. It is reached here with the C interface of the Objective-C runtime, so that
 *  the module keeps to C++ sources.
 */
extern "C" id MTLCreateSystemDefaultDevice( void );
extern "C" id MTLCopyAllDevices( void );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** MTLReadWriteTextureTier1 */
static const unsigned long ReadWriteTextureTier1 = 1;

/*-------------------------------------------------------------------------*/

static id
Send( id target, const char* selector )
{
    return ( (id (*)( id, SEL )) objc_msgSend )( target, sel_registerName( selector ) );
}

/*-------------------------------------------------------------------------*/

static unsigned long
SendForCount( id target, const char* selector )
{
    return ( (unsigned long (*)( id, SEL )) objc_msgSend )( target, sel_registerName( selector ) );
}

/*-------------------------------------------------------------------------*/

static const char*
NameOfDevice( id device )
{
    id name = Send( device, "name" );
    if ( nil == name )
        return GUCEF_NULL;
    return ( (const char* (*)( id, SEL )) objc_msgSend )( name, sel_registerName( "UTF8String" ) );
}

/*-------------------------------------------------------------------------*/

static bool
IsOfFirstTier( id device )
{
    return ReadWriteTextureTier1 == SendForCount( device, "readWriteTextureSupport" );
}

/*-------------------------------------------------------------------------*/

bool
MetalHasReadWriteTexturesOfAllFormats( const char* deviceName )
{
    // the objects that the calls return belong to a pool that has to exist for them
    id pool = Send( Send( (id) objc_getClass( "NSAutoreleasePool" ), "alloc" ), "init" );

    bool hasAllFormats = true;
    bool found = false;
    id devices = MTLCopyAllDevices();
    if ( nil != devices && GUCEF_NULL != deviceName )
    {
        const unsigned long count = SendForCount( devices, "count" );
        for ( unsigned long i=0; i<count && !found; ++i )
        {
            id device = ( (id (*)( id, SEL, unsigned long )) objc_msgSend )( devices, sel_registerName( "objectAtIndex:" ), i );
            const char* name = NameOfDevice( device );
            if ( nil != device && GUCEF_NULL != name && 0 == strcmp( name, deviceName ) )
            {
                hasAllFormats = !IsOfFirstTier( device );
                found = true;
            }
        }
    }
    if ( !found )
    {
        id device = MTLCreateSystemDefaultDevice();
        if ( nil != device )
        {
            hasAllFormats = !IsOfFirstTier( device );
            Send( device, "release" );
        }
    }
    if ( nil != devices )
        Send( devices, "release" );
    if ( nil != pool )
        Send( pool, "drain" );
    return hasAllFormats;
}

/*-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ? */
