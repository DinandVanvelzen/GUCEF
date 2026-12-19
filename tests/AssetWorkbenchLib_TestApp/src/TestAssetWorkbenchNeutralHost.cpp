/*
 *  AssetWorkbenchLib_TestApp: Test application for the asset workbench library (AssetWorkbenchLib)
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

#include <stdexcept>

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"

#include "TestAssetWorkbenchSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
SetUpWorkbenchTests( void )
{GUCEF_TRACE;

    VFS::CVfsGlobal::Instance();
    IMAGE::CImageGlobal::Instance();
    GUI::CGuiGlobal::Instance();

    // no engine and no window: only the plugins of the VFS and of the data of the workbench
    LoadCommonTestPlugins();
    return true;
}

/*-------------------------------------------------------------------------*/

void
TearDownWorkbenchTests( void )
{GUCEF_TRACE;

    UnloadTestGuiPlugins();
}

/*-------------------------------------------------------------------------*/

GUI::TWindowContextPtr
GetMainTestWindow( void )
{GUCEF_TRACE;

    return GUI::TWindowContextPtr();
}

/*-------------------------------------------------------------------------*/

void
ReleaseMainTestWindow( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

ASSETWORKBENCH::CIWorkbenchStageBackend&
GetTestBackend( void )
{GUCEF_TRACE;

    throw std::runtime_error( "The neutral test application has no stage backend that renders" );
}

/*-------------------------------------------------------------------------*/

GUI::TGuiContextPtr
CreateWorkbenchContext( void )
{GUCEF_TRACE;

    return GUI::TGuiContextPtr();
}

/*-------------------------------------------------------------------------*/
