/*
 *  inputdriverDIRECTINPUT8: GUCEF input driver for DirectInput 8 and XInput devices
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

#ifndef GUCEF_INPUT_DI8_DIRECTINPUTHEADERS_H
#define GUCEF_INPUT_DI8_DIRECTINPUTHEADERS_H

/*
 *  The DirectInput 8 headers of the Windows SDK with the version they are used at. The driver uses the ANSI forms of
 *  the interfaces (IDirectInput8A, DIDEVICEINSTANCEA) whatever the character set of the build.
 */

#ifndef DIRECTINPUT_VERSION
#define DIRECTINPUT_VERSION 0x0800
#endif

#include <windows.h>
#include <dinput.h>

#endif /* GUCEF_INPUT_DI8_DIRECTINPUTHEADERS_H ? */
