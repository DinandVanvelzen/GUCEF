/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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

#ifndef GUCEF_ASSETCOOKER_OGRE_CCOOKEDASSETNAMES_H
#define GUCEF_ASSETCOOKER_OGRE_CCOOKEDASSETNAMES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_MACROS_H
#include "assetcookerOGRE_macros.h"
#define GUCEF_ASSETCOOKER_OGRE_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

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
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CCookedAssetNames
{
    public:

    /** The folder of the cooked files of an asset, the one that holds its meshes: <resource path>/<asset path without extension> */
    static CORE::CString MeshFolderOf( const CORE::CString& resourcePath, const CORE::CString& assetVfsPath );

    /** The resource name of the scene of an asset: <folder>/<stem>.scene; empty for an empty asset path */
    static CORE::CString SceneOf( const CORE::CString& resourcePath, const CORE::CString& assetVfsPath );

    /**
     *  The resource name of a mesh of an asset: <folder>/<mesh name>.mesh; the stem of the asset path when 'meshName' is empty
     *  (the mesh of a single mesh asset); empty for an empty asset path
     */
    static CORE::CString MeshOf( const CORE::CString& resourcePath, const CORE::CString& assetVfsPath, const CORE::CString& meshName );

    /**
     *  The resource name of the foliage definition of an asset: <folder>/<stem>.gupfoliage.<codec>, the name CFoliageCook gives the
     *  definition of the grass types and foliage types of that asset; empty for an empty asset path. A grass map of a terrain
     *  names the grass type asset it grows with this
     */
    static CORE::CString FoliageOf( const CORE::CString& resourcePath, const CORE::CString& assetVfsPath, const CORE::CString& codec );

    private:

    CCookedAssetNames( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_CCOOKEDASSETNAMES_H ? */
