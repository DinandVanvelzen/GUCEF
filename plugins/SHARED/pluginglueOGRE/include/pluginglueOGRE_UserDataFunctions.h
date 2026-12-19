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

#ifndef GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H
#define GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#include "OgreUserObjectBindings.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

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

/*
 *  The DotScene loader stores a user data property as an Ogre::Any of bool, int, Real or Ogre::String by its type
 *  attribute. These functions read a value of any of those kinds: a text holds a number, a list of numbers separated by
 *  spaces or commas, or a flag ("true", "false", "1", "0").
 */

/** The flag under 'key'; 'defaultValue' when it is not there or not a flag */
GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP bool
GetUserDataFlag( const Ogre::UserObjectBindings& bindings, const Ogre::String& key, bool defaultValue );

/** The 'count' numbers under 'key' into 'values'; false and 'values' unchanged when it is not there or holds fewer numbers */
GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP bool
GetUserDataNumbers( const Ogre::UserObjectBindings& bindings, const Ogre::String& key, Float32* values, UInt32 count );

/** The text under 'key'; a number or flag as its text; false when it is not there */
GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP bool
GetUserDataText( const Ogre::UserObjectBindings& bindings, const Ogre::String& key, CORE::CString& text );

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_USERDATAFUNCTIONS_H ? */
