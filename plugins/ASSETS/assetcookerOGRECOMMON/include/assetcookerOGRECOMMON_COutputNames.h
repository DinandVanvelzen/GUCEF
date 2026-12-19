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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H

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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALNAMEREGISTRY_H
#include "assetcookerOGRECOMMON_CMaterialNameRegistry.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALNAMEREGISTRY_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CMATERIALNAMEREGISTRY_H ? */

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
 *  The stable names of the cooked files and resources of one asset. Every file name is a path relative to the root of
 *  the resource group that loads the cooked files (for a store: its cooked area) and is also the Ogre resource name, so
 *  a game adds that root as one recursive resource location and finds everything by these names:
 *
 *    <resource path>/<asset path without extension>/<mesh>.mesh, <skin>.skeleton, <stem>.material, <stem>.scene,
 *    <prefab>.scene, <stem>.collision.json, <stem>.collision.bin
 *
 *  where the resource path is the folder of the cooked files of the pack below that root (for a store "<site>/<pack>",
 *  so the cooked files are at the same path below the cooked area as their originals below the original area). Packs
 *  never collide (their folders differ), assets of a pack never collide (the pipeline gives every asset an intermediate
 *  of its own stem), and within an asset every file name is made unique (letter case ignored, as file systems may) by
 *  appending _2, _3, ... in the order the names are asked for, which follows the order of the intermediate and is
 *  therefore stable. Characters that scripts, XML or file systems do not take become '_'.
 *
 *  The names of the script objects (materials, particle templates) are identifiers made from the path of the place they
 *  are defined below the pack and their name (MakeScriptName(): "Species/Gribble.zip/Worm" and "skin" give
 *  "species_gribble_worm_skin"); the registry of the pack (CMaterialNameRegistry) gives a name that another source holds
 *  already a suffix. Names of two packs can meet: the store reports that when it registers the pack index.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP COutputNames
{
    public:

    /**
     *  'resourcePath': the folder of the cooked files of the pack below the root of the resource group that loads them (the
     *  files name each other by paths relative to that root); 'variantFolder': the folder of the target and profile below the
     *  folder of the pack when a run cooks several, part of the script names; 'registry': the script names of the pack, which
     *  makes the script names unique in the pack (without one they are unique in the asset)
     */
    COutputNames( const CORE::CString& resourcePath, const CORE::CString& variantFolder, const CORE::CString& assetPath, CMaterialNameRegistry* registry );

    /** <resource path>/<asset path without extension>: the folder of the files of the asset, relative to the root of the resource group */
    const CORE::CString& GetAssetFolder( void ) const;

    /** The file name of the asset without folder and extension */
    const CORE::CString& GetAssetStem( void ) const;

    /** The extension of the scene files of the line, "scene" until set: files that name the cooked scene of an asset use it. Before any cook step */
    void SetSceneExtension( const CORE::CString& extension );

    const CORE::CString& GetSceneExtension( void ) const;

    /** <asset folder>/<name>.<extension>, unique among the files of the asset */
    CORE::CString MakeFileName( const CORE::CString& name, const CORE::CString& extension, const CORE::CString& fallback );

    /**
     *  The name of a script object (a material, a particle system template) of the asset: MakeScriptName() of the place it is
     *  defined ("<variant folder>/<asset path without extension>") and its name ('fallback' when it has none); 'key' tells the
     *  objects of the asset apart ("material:3"), so two objects with one name get two script names
     */
    CORE::CString MakeMaterialName( const CORE::CString& name, const CORE::CString& fallback, const CORE::CString& key );

    /**
     *  The script name of an object 'name' defined at 'path': the parts of the path without their extension ("Gribble.zip" gives
     *  "gribble") and the name, each made an identifier (MakeIdentifier()), joined by '_'. Species/Gribble.zip/Worm/skin gives
     *  "species_gribble_worm_skin"
     */
    static CORE::CString MakeScriptName( const CORE::CString& path, const CORE::CString& name );

    /** The path below the output folder of a resource name, which starts with the resource path ("site/Pack/a/b.mesh" with "site/Pack" gives "a/b.mesh"); a name that does not start with it is that path itself */
    static CORE::CString ToOutputPath( const CORE::CString& name, const CORE::CString& resourcePath );

    /** The resource name of a path below the output folder: the resource path and the path */
    static CORE::CString ToResourceName( const CORE::CString& outputPath, const CORE::CString& resourcePath );

    /** Lower case; every run of characters other than ASCII letters and digits becomes one '_', none at the start or the end */
    static CORE::CString MakeIdentifier( const CORE::CString& text );

    /** A name made safe for scripts, XML and file systems; 'fallback' when nothing is left */
    static CORE::CString Sanitize( const CORE::CString& name, const CORE::CString& fallback );

    /** The file stem of the scene file that a prefab is cooked to (the cook of the asset and the cooks that name the file share this rule); empty for a prefab without a name */
    static CORE::CString PrefabSceneStem( const CORE::CString& prefabName );

    /** Sanitizes every part of a path ('/' separated) */
    static CORE::CString SanitizePath( const CORE::CString& path );

    /** Makes 'name' unique in 'used' (letter case ignored) and adds it */
    static CORE::CString MakeUnique( const CORE::CString& name, const CORE::CString& extension, CORE::CString::StringSet& used );

    private:

    CORE::CString m_folder;
    CORE::CString m_stem;
    CORE::CString m_scriptPath;
    CORE::CString m_sourcePath;
    CORE::CString m_sceneExtension;
    CMaterialNameRegistry* m_registry;
    CORE::CString::StringSet m_files;
    CORE::CString::StringSet m_materials;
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

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_COUTPUTNAMES_H ? */
