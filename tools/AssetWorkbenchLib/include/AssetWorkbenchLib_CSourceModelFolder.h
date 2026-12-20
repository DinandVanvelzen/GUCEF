/*
 *  AssetWorkbenchLib: the files that go with source models that are shown without a conversion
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

#ifndef ASSETWORKBENCHLIB_CSOURCEMODELFOLDER_H
#define ASSETWORKBENCHLIB_CSOURCEMODELFOLDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The folder of this process for the files that go with source models that are shown without a conversion: the pictures that are
 *  inside a model file, and the textures that the cooker makes for the model. It is a folder of its own in the folder for temporary
 *  files, mounted in the VFS with write access at the first use, and removed when the process ends.
 *  The functions may be called on any thread.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CSourceModelFolder
{
    public:

    /**
     *  The VFS folder for the pictures inside the models of a folder of the VFS: the same one for the same folder.
     *  Empty when there is no place to write
     */
    static CORE::CString GetPictureFolder( const CORE::CString& sourceVfsFolder );

    /** The VFS folder that has a folder with textures per built model, named as the model. Empty when there is no place to write */
    static CORE::CString GetTextureRoot( void );

    /** Removes the textures of the built model with this name */
    static void RemoveTextures( const CORE::CString& builtName );

    private:

    CSourceModelFolder( void );     /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSOURCEMODELFOLDER_H ? */
