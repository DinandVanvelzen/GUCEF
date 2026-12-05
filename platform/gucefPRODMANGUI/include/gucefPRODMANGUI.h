/*
 *  gucefPRODMANGUI: GUCEF module providing the product forms of a launcher and updater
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

#ifndef GUCEF_PRODMANGUI_H
#define GUCEF_PRODMANGUI_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMANGUI_MACROS_H
#include "gucefPRODMANGUI_macros.h"
#define GUCEF_PRODMANGUI_MACROS_H
#endif /* GUCEF_PRODMANGUI_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  This is the main include header for the gucefPRODMANGUI library, part of the GUCEF platform: prebaked gucefGUI forms
 *  for the products of a launcher or the self update of an application, on top of gucefPRODMAN: the primary button of a
 *  product, its status line, the list of products with their children, the one line update banner, and the queue model of
 *  the installs and updates for the transfer queue form of gucefGUI.
 */
#ifdef __cplusplus

#include "gucefPRODMANGUI_CPRODMANGuiGlobal.h"
#include "gucefPRODMANGUI_CProductTexts.h"
#include "gucefPRODMANGUI_CAccentColour.h"
#include "gucefPRODMANGUI_CIProductActionSink.h"
#include "gucefPRODMANGUI_CProductManagerActionSink.h"
#include "gucefPRODMANGUI_CProductActionEventData.h"
#include "gucefPRODMANGUI_CProductActionView.h"
#include "gucefPRODMANGUI_CUpdateQueueModel.h"
#include "gucefPRODMANGUI_CProductActionForm.h"
#include "gucefPRODMANGUI_CProductStatusBarForm.h"
#include "gucefPRODMANGUI_CProductListForm.h"
#include "gucefPRODMANGUI_CUpdateBannerForm.h"

#endif /* __cplusplus ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMANGUI_H ? */
