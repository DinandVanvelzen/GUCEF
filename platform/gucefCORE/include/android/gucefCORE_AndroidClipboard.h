/*
 *  gucefCORE: GUCEF module providing O/S abstraction and generic solutions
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

#ifndef GUCEF_CORE_ANDROIDCLIPBOARD_H
#define GUCEF_CORE_ANDROIDCLIPBOARD_H

/* The Android side of StringToClipboard() and StringFromClipboard() of DVOSWRAP.h */

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID )

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace CORE {

/** Puts the UTF-8 text on the clipboard of the system through the activity, replacing what was there. False when no activity is attached or the system refuses */
bool AndroidClipboardSetUtf8( const char* utf8Text, UInt32 byteCount );

/** Copies the UTF-8 text of the clipboard into the buffer (zero terminated, cut off at size-1 bytes), skipping the first offset bytes of the text. False when there is no text */
bool AndroidClipboardGetUtf8( char* dest, UInt32 size, UInt32 offset, UInt32& bytesWritten );

}; /* namespace CORE */
}; /* namespace GUCEF */

#endif /* GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ? */

#endif /* GUCEF_CORE_ANDROIDCLIPBOARD_H ? */
