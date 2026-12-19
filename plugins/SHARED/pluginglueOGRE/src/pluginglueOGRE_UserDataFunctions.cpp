/*
 *  pluginglueOGRE: reads the user data of scene nodes as the DotScene loader stores it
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

#include <stdlib.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H
#include "pluginglueOGRE_UserDataFunctions.h"
#define GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
GetUserDataText( const Ogre::UserObjectBindings& bindings, const Ogre::String& key, CORE::CString& text )
{GUCEF_TRACE;

    const Ogre::Any& value = bindings.getUserAny( key );
    if ( !value.has_value() )
        return false;
    if ( const Ogre::String* s = Ogre::any_cast< Ogre::String >( &value ) )
    {
        text = s->c_str();
        return true;
    }
    if ( const bool* b = Ogre::any_cast< bool >( &value ) )
    {
        text = *b ? "true" : "false";
        return true;
    }
    if ( const int* i = Ogre::any_cast< int >( &value ) )
    {
        text = CORE::ToString( (Int32) *i );
        return true;
    }
    if ( const Ogre::Real* r = Ogre::any_cast< Ogre::Real >( &value ) )
    {
        text = CORE::ToString( (Float64) *r );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
GetUserDataFlag( const Ogre::UserObjectBindings& bindings, const Ogre::String& key, bool defaultValue )
{GUCEF_TRACE;

    const Ogre::Any& value = bindings.getUserAny( key );
    if ( !value.has_value() )
        return defaultValue;
    if ( const bool* b = Ogre::any_cast< bool >( &value ) )
        return *b;
    if ( const int* i = Ogre::any_cast< int >( &value ) )
        return 0 != *i;
    if ( const Ogre::Real* r = Ogre::any_cast< Ogre::Real >( &value ) )
        return 0.0f != *r;
    if ( const Ogre::String* s = Ogre::any_cast< Ogre::String >( &value ) )
    {
        const CORE::CString text = CORE::CString( s->c_str() ).Trim( true ).Trim( false ).Lowercase();
        if ( "true" == text || "1" == text || "yes" == text )
            return true;
        if ( "false" == text || "0" == text || "no" == text )
            return false;
    }
    return defaultValue;
}

/*-------------------------------------------------------------------------*/

bool
GetUserDataNumbers( const Ogre::UserObjectBindings& bindings, const Ogre::String& key, Float32* values, UInt32 count )
{GUCEF_TRACE;

    if ( GUCEF_NULL == values || 0 == count )
        return false;
    const Ogre::Any& value = bindings.getUserAny( key );
    if ( !value.has_value() )
        return false;
    if ( 1 == count )
    {
        if ( const Ogre::Real* r = Ogre::any_cast< Ogre::Real >( &value ) )
        {
            values[ 0 ] = (Float32) *r;
            return true;
        }
        if ( const int* i = Ogre::any_cast< int >( &value ) )
        {
            values[ 0 ] = (Float32) *i;
            return true;
        }
    }
    const Ogre::String* s = Ogre::any_cast< Ogre::String >( &value );
    if ( GUCEF_NULL == s )
        return false;
    const CORE::CString text = CORE::CString( s->c_str() ).ReplaceChar( ',', ' ' );
    const CORE::CString::StringVector elements = text.ParseElements( ' ', false );
    if ( elements.size() < count )
        return false;
    Float32 parsed[ 16 ];
    if ( count > 16 )
        return false;
    for ( UInt32 n=0; n<count; ++n )
    {
        const CORE::CString& element = elements[ n ];
        char* end = GUCEF_NULL;
        const double number = strtod( element.C_String(), &end );
        if ( end == element.C_String() || '\0' != *end )
            return false;
        parsed[ n ] = (Float32) number;
    }
    for ( UInt32 n=0; n<count; ++n )
        values[ n ] = parsed[ n ];
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
