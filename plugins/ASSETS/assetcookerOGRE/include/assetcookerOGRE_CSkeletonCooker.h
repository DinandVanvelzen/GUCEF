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

#ifndef GUCEF_ASSETCOOKER_OGRE_CSKELETONCOOKER_H
#define GUCEF_ASSETCOOKER_OGRE_CSKELETONCOOKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreSkeleton.h"

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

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
 *  Builds the Ogre skeleton of a skin of the intermediate (OGRECOMMON::CSkeletonPlan gives its bones and clips) and writes it
 *  as .skeleton (SkeletonSerializer, the newest version of 14.6.3, little endian)
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CSkeletonCooker
{
    public:

    CSkeletonCooker( const ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report );

    ~CSkeletonCooker();

    /** The key tolerance of the plan, before Build(): 0, the default, keeps every key (OGRECOMMON::CSkeletonPlan::SetKeyTolerance()) */
    void SetKeyTolerance( Float32 tolerance );

    /** Builds the skeleton of the skin under the resource name, in the resource group of the cooker */
    bool Build( UInt32 skinIndex, const CORE::CString& resourceName );

    const Ogre::SkeletonPtr& GetSkeleton( void ) const;

    bool Save( const CORE::CString& vfsPath ) const;

    /** Takes the skeleton out of the skeleton manager */
    void Destroy( void );

    /** Lets go of the skeleton without taking it out of the manager: its new owner removes it (an in-memory build) */
    void Keep( void );

    private:

    CSkeletonCooker( const CSkeletonCooker& src );              /**< not implemented */
    CSkeletonCooker& operator=( const CSkeletonCooker& src );   /**< not implemented */

    private:

    const ASSETCONVERTER::CAssetScene& m_scene;
    ASSETCONVERTER::CConversionReport& m_report;
    Ogre::SkeletonPtr m_skeleton;
    Float32 m_keyTolerance;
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

#endif /* GUCEF_ASSETCOOKER_OGRE_CSKELETONCOOKER_H ? */
