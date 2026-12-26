/*
 *  assetcookerOGRECOMMON: what the cookers of the Ogre lines share: names, script writers and tables without Ogre itself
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The resource names the cooker gives the files of another asset of the same pack, by the VFS path of that asset
 *  (COutputNames rules): <resource path>/<asset path without extension>/<stem>.scene and .mesh. A file that refers to
 *  a mesh asset it does not cook itself (the instance batches of a level) names its cooked scene with these.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CCookedAssetNames
{
    public:

    /** The folder of the cooked files of an asset, the one that holds its meshes: <resource path>/<asset path without extension> */
    static CORE::CString MeshFolderOf( const CORE::CString& resourcePath, const CORE::CString& assetVfsPath );

    /**
     *  The resource name of the scene of an asset: <folder>/<stem>.<extension>, the extension of the scene files of the cooker
     *  (DotScene "scene", the SceneFormat of OgreNext "scene.json", canonical "gupscene.json"); empty for an empty asset path
     */
    static CORE::CString SceneOf( const CORE::CString& resourcePath, const CORE::CString& assetVfsPath, const CORE::CString& extension = "scene" );

    /**
     *  The resource name of the canonical gucefSCENE file of an asset: <folder>/<stem>.gupscene.json (or .gupscene when codec is empty)
     */
    static CORE::CString GupSceneOf( const CORE::CString& resourcePath, const CORE::CString& assetVfsPath, const CORE::CString& codec = "json" );

    /**
     *  The resource name of a mesh of an asset: <folder>/<mesh name>.mesh; the stem of the asset path when 'meshName' is empty
     *  (the mesh of a single mesh asset); empty for an empty asset path
     */
    static CORE::CString MeshOf( const CORE::CString& resourcePath, const CORE::CString& assetVfsPath, const CORE::CString& meshName );

    /**
     *  The resource name of a data file the cook of an asset writes for the asset as a whole: <folder>/<stem>.<fileExtension>.<codec>
     *  (the foliage definition of a grass type asset, for one, which the grass map of a terrain names); empty for an empty asset path
     */
    static CORE::CString DataFileOf( const CORE::CString& resourcePath, const CORE::CString& assetVfsPath, const CORE::CString& fileExtension, const CORE::CString& codec );

    private:

    CCookedAssetNames( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CCOOKEDASSETNAMES_H ? */
