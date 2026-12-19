/*
 *  assetpluginUNREAL: decides which Chaos outfit and cloth assets of a character are worn and which skeletal meshes they replace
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITSELECTION_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITSELECTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The outfits of a character in an archive of packages: which ChaosOutfitAsset and ChaosClothAsset packages are worn
 *  and which skeletal meshes are their sources.
 *  - An outfit is worn when a wardrobe item of the character puts it on: the package of the item's principal asset is
 *    the package of the outfit. When no wardrobe item names an outfit, every outfit asset is worn, and the cloth assets
 *    only when the character has no outfit asset (an outfit asset is made from its cloth assets).
 *  - The skeletal meshes that an outfit's package imports, that the Dataflow graph of an outfit imports, and, once an
 *    outfit is worn, that any Dataflow graph of the character imports, are sources of the outfits: they are converted
 *    through the outfit asset, not as garments of their own.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealOutfitSelection
{
    public:

    CUnrealOutfitSelection( void );

    void Clear( void );

    /**
     *  Adds an outfit or cloth asset of the character.
     *  @param className ChaosOutfitAsset or ChaosClothAsset
     *  @param dataflowPackage the package of its Dataflow graph, empty for none or one embedded in the package
     *  @param importedSkeletalMeshes the skeletal mesh packages the package of the asset imports
     *  @return the index of the outfit
     */
    UInt32 AddOutfit( const CORE::CString& packageName, const CORE::CString& className, const CORE::CString& dataflowPackage, const CORE::CString::StringVector& importedSkeletalMeshes );

    /** The object path of what a wardrobe item of the character puts on ("/Game/Path/Package.Object") */
    void AddWardrobePrincipal( const CORE::CString& objectPath );

    /** A Dataflow graph package of the archive with the skeletal mesh packages it imports; 'isOfCharacter' when it is content of the character */
    void AddDataflowGraph( const CORE::CString& packageName, const CORE::CString::StringVector& skeletalMeshPackages, bool isOfCharacter );

    /** Decides what is worn and what the sources are, from what was added */
    void Select( void );

    UInt32 GetOutfitCount( void ) const;

    /** Whether the outfit is worn; false before Select() */
    bool IsWorn( UInt32 outfit ) const;

    /** Whether any outfit is worn */
    bool IsAnyWorn( void ) const;

    /** Whether the skeletal mesh package is a source of the outfits (only when an outfit is worn) */
    bool IsOutfitSource( const CORE::CString& skeletalMeshPackage ) const;

    private:

    typedef GUCEF::map< CORE::CString, CORE::CString::StringVector > TSourceMap;

    CORE::CString::StringVector m_packages;
    CORE::CString::StringVector m_classes;
    CORE::CString::StringVector m_dataflows;
    GUCEF::vector< CORE::CString::StringVector > m_imports;
    CORE::CString::StringSet m_principalPackages;
    TSourceMap m_graphs;
    CORE::CString::StringSet m_characterGraphs;
    GUCEF::vector< bool > m_worn;
    CORE::CString::StringSet m_sources;
    bool m_isAnyWorn;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITSELECTION_H ? */
