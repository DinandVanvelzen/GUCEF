/*
 *  assetpluginUNREAL: the packages of the archive of a character that the character takes in through references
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDEFERREDPACKAGES_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDEFERREDPACKAGES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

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
 *  The packages of an archive of a character whose use is decided when the character is made. A texture, a static mesh (hair cards),
 *  a material, a material function or a physics asset of the archive is not converted for itself: it is taken in through the references of
 *  the assets that use it (a material to its textures, a groom to its cards). Once the character is made, a package that a
 *  reference of the scene leads to is converted where it is used; one that no reference leads to is skipped, by name, with that reason.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealDeferredPackages
{
    public:

    CUnrealDeferredPackages( void );

    /** Whether the assets of the class are taken into a character by the references of the assets that use them */
    static bool IsReferenceDriven( const CORE::CString& className );

    /**
     *  @param packageFile the VFS path of the package, as the references of the scene name it
     *  @param unreadableNote the reason the data of the package cannot be read at all (Oodle compressed data without the tool), empty when it can
     */
    void Add( const CORE::CString& className, const CORE::CString& objectName, const CORE::CString& packageFile, const CORE::CString& unreadableNote );

    UInt32 GetCount( void ) const;

    /**
     *  The skips of the packages that no reference of the scene leads to, and one information per class that counts the packages in use.
     *  @return the number of packages in use
     */
    UInt32 Report( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& subject, ASSETCONVERTER::CConversionReport& report ) const;

    private:

    class SPackage
    {
        public:

        CORE::CString className;
        CORE::CString objectName;
        CORE::CString packageFile;
        CORE::CString unreadableNote;

        SPackage( void )
            : className()
            , objectName()
            , packageFile()
            , unreadableNote()
        {}
    };

    typedef GUCEF::vector< SPackage > TPackageVector;

    TPackageVector m_packages;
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDEFERREDPACKAGES_H ? */
